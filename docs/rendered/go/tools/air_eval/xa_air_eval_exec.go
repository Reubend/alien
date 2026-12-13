// [Alien pure view (go) | 88 fns, 0 structs | 5 effectful]
package alien

import alMath "math"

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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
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
func alList(xs ...any) []any { return xs }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alQuasiquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }
func alF64Floor(x float64) float64 { return alMath.Floor(x) }
func alF64Ceil(x float64) float64 { return alMath.Ceil(x) }
func alF64Trunc(x float64) float64 { return alMath.Trunc(x) }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Binds the arena stack, dead/arena generation sets and memory captured from `st` for the
// `xaire-call-rt*` runtime-routine groups (expects `st` in scope).
// macro
func xaireWithRtCtx(body ...any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("astk"), alList(alSym("xaire-st-astk"), alSym("st"))), alList(alSym("dgen"), alList(alSym("xaire-st-dgen"), alSym("st"))), alList(alSym("agen"), alList(alSym("xaire-st-agen"), alSym("st"))), alList(alSym("mem"), alList(alSym("xaire-st-mem"), alSym("st")))), alUnquoteSplice(body)))
}

// Box the result of a pure float builtin using AIR's independent integer reference implementations.
// local
// !caps: !try
func xaireCallRtFpx(rname string, vals XaaeAnyList, st XaaeState) any {
	return xaireWithRtCtx(
		func() any {
			__xar_case_k := rname
			switch __xar_case_k {
			case "rt_b_f16_bits_to_f32":
				return xaireReqArity(
					1,
					rname,
					vals,
					xaireOkStar(
						(h(xaireDerefMem(alHead(vals), dgen, mem)))(),
						func() any {
							if (!alTruthy(integerp(h))) {
								return xaireTrap("type", "f16-bits->f32 expects an integer")
							} else if ((h < -9223372036854775808) || (h > 9223372036854775807)) {
								return xaireTrap("overflow", "f16-bits->f32 expects an integer in i64 range")
							} else {
								return alValues(true, []any{xaireWrapArena(xaireBits32ToF64(xaireF16WidenBits(xaireUwrap(h, 16))), astk)})
							}
						}(),
					),
				)
			case "rt_b_f32_to_f16_bits":
				return xaireReqArity(
					1,
					rname,
					vals,
					xaireOkStar(
						(a(xaireRtUnboxF64(alHead(vals), dgen, mem)))(),
						alValues(true, []any{xaireF16NarrowBits(xaireF64ToBits32(a))}),
					),
				)
			default:
				return xaireReqArity(
					3,
					rname,
					vals,
					xaireOkStar(
						(a(xaireRtUnboxF64(alHead(vals), dgen, mem)))(
							b(xaireRtUnboxF64(nth(1, vals), dgen, mem)),
							c(xaireRtUnboxF64(nth(2, vals), dgen, mem)),
						),
						func() any {
							f := func() any { if alEqual(rname, "rt_b_f32_fma") { return xaireF32Fma(xaireRoundF32(a), xaireRoundF32(b), xaireRoundF32(c)) }; return xaireF64Fma(a, b, c) }()
							return alValues(true, []any{xaireWrapArena(f, astk)})
						}(),
					),
				)
			}
		}(),
	)
}

// Runtime routine fallback for call.rt / tailcall.rt: list accessors, text, futures, f64 boxing and
// f64 arithmetic here, then the `xaire-call-rt-num-str` -> `-conv` -> `-map` groups for other names.
// !caps: !try
func xaireCallRt(rname string, vals XaaeAnyList, st XaaeState) any {
	return xaireWithRtCtx(
		func() any {
			__xar_case_k := rname
			switch __xar_case_k {
			case "rt_b_car", "rt_b_cdr", "rt_b_caar", "rt_b_cadr", "rt_b_cdar", "rt_b_cddr":
				return xaireRtAccessor(rname, vals, dgen, mem)
			case "rt_b_len", "rt_b_at", "rt_b_elt":
				return xaireRtSequence(rname, vals, dgen, mem, st)
			case "rt_b_member", "rt_b_assoc":
				return xaireReqArity(
					2,
					rname,
					vals,
					xaireRtListSearch(alHead(vals), nth(1, vals), alEqual(rname, "rt_b_assoc"), dgen, mem),
				)
			case "rt_b_append":
				return xaireRtAppendLoop(alHead(vals), alTail(vals), nil, dgen, mem, astk)
			case "rt_b_map_keys", "rt_b_map_del", "rt_b_map_from_pairs", "rt_b_map_merge":
				return xaireRtMapOp(rname, vals, dgen, agen, mem, astk)
			case "rt_b_str", "rt_b_number_to_string", "rt_b_symbol_to_string", "rt_b_format_sexp", "rt_b_format_program", "rt_b_parse_lisp", "rt_b_sha256", "rt_b_hmac_sha256":
				return xaireRtTextOp(rname, vals, dgen, agen, mem, astk)
			case "rt_b_future":
				return xaireReqArity(
					1,
					"rt_b_future",
					vals,
					xaireOkStar(
						(dc(xaireDeref(nth(0, vals), dgen)))(),
						func() any { if alTruthy(xaireTagHeadP(dc, alSym("xaire-clo"))) { return alValues(true, []any{xaireWrapArena(xaireMkFut(nth(0, vals)), astk)}) }; return xaireTrap("type", "rt_b_future expects closure") }(),
					),
				)
			case "rt_b_futurep", "rt_b_strbufp":
				return xaireReqArity(
					1,
					rname,
					vals,
					func() any {
						kind := func() any { if alEqual(rname, "rt_b_strbufp") { return "strbuf" }; return "future" }()
						return xaireOkStar(
							(res(xaireValIsKindP(alHead(vals), kind, dgen, mem)))(),
							alValues(true, []any{func() any { if alTruthy(res) { return true }; return nil }()}),
						)
					}(),
				)
			case "rt_cons_slow", "rt_b_cons":
				return xaireReqArity(
					2,
					rname,
					vals,
					alValues(true, []any{xaireWrapArena(alCons(nth(0, vals), nth(1, vals)), astk)}),
				)
			case "rt_f64_box":
				return xaireReqArity(
					1,
					"rt_f64_box",
					vals,
					func() any {
						fv := xaireUnwrapF64(nth(0, vals))
						if f64p(fv) {
							return alValues(true, []any{xaireWrapArena(fv, astk)})
						} else {
							return xaireTrap("type", "rt_f64_box expects f64")
						}
					}(),
				)
			case "rt_f64_unbox":
				return xaireReqArity(
					1,
					"rt_f64_unbox",
					vals,
					xaireOkStar(
						(fv(xaireRtUnboxF64(nth(0, vals), dgen, mem)))(),
						alValues(true, []any{xaireMkF64(fv)}),
					),
				)
			case "rt_b_f64_vec_sum_u", "rt_b_f64_vec_dot_u":
				bname := func() any { if alEqual(rname, "rt_b_f64_vec_sum_u") { return "rt_b_f64_vec_sum" }; return "rt_b_f64_vec_dot" }()
				return xaireOkStar(
					(rs(xaireCallPackedRt(bname, xairePackedRtSpec(bname), vals, st)))(),
					xaireOkStar(
						(fv(xaireRtUnboxF64(alHead(rs), dgen, mem)))(),
						alValues(true, []any{xaireMkF64(fv)}),
					),
				)
			case "rt_b_f64_vec_axpy_u", "rt_fbip_f64_vec_axpy_u", "rt_b_f64_vec_scale_u":
				scaleP := alEqual(rname, "rt_b_f64_vec_scale_u")
				bname := func() any { if alTruthy(scaleP) { return "rt_b_f64_vec_scale" }; return "rt_b_f64_vec_axpy" }()
				fv := func() any { if (xaireListLen(vals) == func() any { if alTruthy(scaleP) { return 2 }; return 3 }()) { return xaireUnwrapF64(nth(func() any { if alTruthy(scaleP) { return 1 }; return 0 }(), vals)) }; return nil }()
				if (!f64p(fv)) {
					return xaireTrap("type", alCat(rname, " expects its operands and an f64 scalar"))
				} else {
					bv := xaireWrapArena(fv, astk)
					return xaireCallPackedRt(
						bname,
						xairePackedRtSpec(bname),
						func() any { if alTruthy(scaleP) { return []any{alHead(vals), bv} }; return alCons(bv, alTail(vals)) }(),
						st,
					)
				}
			case "rt_val_to_i64", "rt_val_to_raw_i64":
				return xaireReqArity(
					1,
					rname,
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if (!numberp(dv)) {
								return xaireTrap("type", alCat(rname, " expects integer"))
							} else if ((dv < -9223372036854775808) || (dv > 9223372036854775807)) {
								return xaireTrap(
									"overflow",
									func() any { if alEqual(rname, "rt_val_to_raw_i64") { return "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)" }; return "rt_val_to_i64 integer out of i64 range" }(),
								)
							} else {
								return alValues(true, []any{xaireMkI64(dv)})
							}
						}(),
					),
				)
			case "rt_i64_to_val", "rt_w1d_i64_to_val":
				return xaireReqArity(
					1,
					rname,
					vals,
					func() any {
						iv := xaireUnwrapInt(nth(0, vals))
						if numberp(iv) {
							return alValues(true, []any{func() any { if alTruthy(xaireFixnumP(iv)) { return iv }; return xaireWrapArena(iv, astk) }()})
						} else {
							return xaireTrap("type", alCat(rname, " expects i64"))
						}
					}(),
				)
			case "rt_u64_to_val", "rt_w1d_u64_to_val":
				return xaireReqArity(
					1,
					rname,
					vals,
					func() any {
						iv := xaireUnwrapInt(nth(0, vals))
						if numberp(iv) {
							u := xaireUwrap(iv, 64)
							return alValues(true, []any{func() any { if alTruthy(xaireFixnumP(u)) { return u }; return xaireWrapArena(u, astk) }()})
						} else {
							return xaireTrap("type", alCat(rname, " expects i64"))
						}
					}(),
				)
			case "rt_w1d_val_to_low_u64":
				return xaireReqArity(
					1,
					"rt_w1d_val_to_low_u64",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any { if (numberp(dv) && (!f64p(dv))) { return alValues(true, []any{xaireMkI64(xaireI64Wrap(dv))}) }; return xaireTrap("type", "Expected integer") }(),
					),
				)
			case "rt_w1d_in_nursery", "rt_w1d_strbuf_writable", "rt_w1d_vec_writable":
				return xaireReqArity(1, rname, vals, alValues(true, []any{xaireMkI64(0)}))
			case "rt_b_f64_add", "rt_b_f64_sub", "rt_b_f64_mul", "rt_b_f64_div":
				return xaireReqArity(
					2,
					rname,
					vals,
					xaireOkStar(
						(fa(xaireRtUnboxF64(nth(0, vals), dgen, mem)))(fb(xaireRtUnboxF64(nth(1, vals), dgen, mem))),
						func() any {
							r := func() any {
								__xar_case_k_2 := rname
								switch __xar_case_k_2 {
								case "rt_b_f64_add":
									return (fa + fb)
								case "rt_b_f64_sub":
									return (fa - fb)
								case "rt_b_f64_mul":
									return (fa * fb)
								default:
									return (fa / fb)
								}
							}()
							return alValues(true, []any{xaireWrapArena(r, astk)})
						}(),
					),
				)
			case "rt_b_f64_fma", "rt_b_f32_fma", "rt_b_f16_bits_to_f32", "rt_b_f32_to_f16_bits":
				return xaireCallRtFpx(rname, vals, st)
			case "rt_b_f64_sqrt", "rt_b_f64_floor", "rt_b_f64_ceil", "rt_b_f64_trunc":
				return xaireReqArity(
					1,
					rname,
					vals,
					xaireOkStar(
						(fa(xaireRtUnboxF64(nth(0, vals), dgen, mem)))(),
						func() any {
							r := func() any {
								__xar_case_k_2 := rname
								switch __xar_case_k_2 {
								case "rt_b_f64_sqrt":
									return f64sqrt(fa)
								case "rt_b_f64_floor":
									return alF64Floor(fa)
								case "rt_b_f64_ceil":
									return alF64Ceil(fa)
								default:
									return alF64Trunc(fa)
								}
							}()
							return alValues(true, []any{xaireWrapArena(r, astk)})
						}(),
					),
				)
			case "rt_b_f64_lt", "rt_b_f64_gt", "rt_b_f64_eq":
				return xaireReqArity(
					2,
					rname,
					vals,
					xaireOkStar(
						(fa(xaireRtUnboxF64(nth(0, vals), dgen, mem)))(fb(xaireRtUnboxF64(nth(1, vals), dgen, mem))),
						func() any {
							res := func() any {
								__xar_case_k_2 := rname
								switch __xar_case_k_2 {
								case "rt_b_f64_lt":
									return (fa < fb)
								case "rt_b_f64_gt":
									return (fa > fb)
								default:
									return (fa == fb)
								}
							}()
							return alValues(true, []any{func() any { if alTruthy(res) { return true }; return nil }()})
						}(),
					),
				)
			default:
				return xaireCallRtNumStr(rname, vals, st)
			}
		}(),
	)
}

// Runtime routines for generic arithmetic/comparison, equality, vectors and string access,
// falling through to `xaire-call-rt-conv` for unmatched names.
// local
// !caps: !try
func xaireCallRtNumStr(rname string, vals XaaeAnyList, st XaaeState) any {
	return xaireWithRtCtx(
		func() any {
			__xar_case_k := rname
			switch __xar_case_k {
			case "rt_add2", "rt_sub2", "rt_mul2", "rt_div2", "rt_mod2", "rt_b_add", "rt_b_sub", "rt_b_mul":
				return xaireRtNumBinop(rname, vals, dgen, astk, mem)
			case "rt_add2_fold", "rt_sub2_fold", "rt_mul2_fold":
				return xaireRtNumBinop(xaireRtFoldBase(rname), vals, dgen, astk, mem)
			case "rt_b_lt", "rt_b_le", "rt_b_gt", "rt_b_ge", "rt_b_num_eq":
				return xaireRtNumCmp(rname, vals, dgen, mem)
			case "rt_b_equal":
				return xaireReqArity(
					2,
					"rt_b_equal",
					vals,
					xaireOkStar(
						(eqr(xaireDeepEqualWl([]any{alCons(nth(0, vals), nth(1, vals))}, dgen, mem)))(),
						alValues(true, []any{func() any { if alTruthy(eqr) { return true }; return nil }()}),
					),
				)
			case "rt_b_numberp":
				return xaireReqArity(
					1,
					"rt_b_numberp",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						alValues(true, []any{func() any { if ((!alTruthy(xaireRawP(dv))) && numberp(dv)) { return true }; return nil }()}),
					),
				)
			case "rt_b_vec":
				return alValues(true, []any{xaireWrapArena(xaireListToVec(vals), astk)})
			case "rt_b_vec_make":
				return xaireReqArity(
					2,
					"rt_b_vec_make",
					vals,
					xaireOkStar(
						(dn(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						xairePackedApply("rt_b_vec_make", vecMake, []any{dn, nth(1, vals)}, astk, mem),
					),
				)
			case "rt_b_list_to_vec":
				return xaireReqArity(
					1,
					"rt_b_list_to_vec",
					vals,
					xaireOkStar(
						(elems(xaireFlattenApplyTail(nth(0, vals), dgen, mem, nil)))(),
						func() any { if (xaireListLen(elems) > 33554432) { return xaireTrap("bounds", "rt_b_list_to_vec: vector size out of range") }; return alValues(true, []any{xaireWrapArena(xaireListToVec(elems), astk)}) }(),
					),
				)
			case "rt_b_vec_len", "rt_b_length":
				return xaireReqArity(
					1,
					rname,
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							vlen := xaireVecLenVal(dv, mem)
							if (!(vlen == nil)) {
								return alValues(true, []any{vlen})
							} else if (alEqual(rname, "rt_b_length") && stringp(dv)) {
								return alValues(true, []any{alLen(dv)})
							} else if alEqual(rname, "rt_b_length") {
								return xaireRtListLength(dv, dgen, mem, 0)
							} else {
								return xaireTrap("type", "rt_b_vec_len expects vec or struct")
							}
						}(),
					),
				)
			case "rt_b_vec_ref":
				return xaireReqArity(
					2,
					"rt_b_vec_ref",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(rv(xaireVecRefVal(dv, nth(1, vals), "rt_b_vec_ref", mem, astk))),
						alValues(true, []any{rv}),
					),
				)
			case "rt_b_vec_set", "rt_fbip_vec_set":
				return xaireReqArity(
					3,
					rname,
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if vecp(dv) {
								return xaireOkStar(
									(idx(xaireResolveIdx(nth(1, vals), alLen(dv), rname)))(),
									alValues(true, []any{xaireWrapArena(vecSet(dv, idx, nth(2, vals)), astk)}),
								)
							} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
								fs := nth(2, dv)
								return xaireOkStar(
									(idx(xaireResolveIdx(nth(1, vals), xaireListLen(fs), rname)))(),
									alValues(true, []any{xaireWrapArena(xaireMkStruct(nth(1, dv), xaireListSet(fs, idx, nth(2, vals))), astk)}),
								)
							} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) &&
								(nth(2, dv) == 5) &&
								alEqual(xaireHrefHdrKind(nth(1, dv), mem), 104)) {
								addr := nth(1, dv)
								vlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
								return xaireOkStar(
									(idx(xaireResolveIdx(nth(1, vals), vlen, rname)))(),
									func() any {
										nv := xaireListToVec(xaireHrefVecToList(mem, addr, 0, vlen, nil))
										return alValues(true, []any{xaireWrapArena(vecSet(nv, idx, nth(2, vals)), astk)})
									}(),
								)
							} else {
								return xaireTrap("type", alCat(rname, " expects vec or struct"))
							}
						}(),
					),
				)
			case "rt_b_vecx_append", "rt_b_vecx_push", "rt_b_vecx_sub", "rt_b_vecx_take", "rt_b_vecx_drop", "rt_b_vecx_tail":
				return xaireRtVecx(rname, vals, st)
			case "rt_b_string_eq_at":
				return xaireRtStringEqAt(vals, dgen, mem)
			case "rt_b_string_join":
				return xaireRtStringJoin(vals, dgen, mem, astk)
			case "rt_b_string_length":
				return xaireReqArity(
					1,
					"rt_b_string_length",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any { if stringp(dv) { return alValues(true, []any{alLen(dv)}) }; return xaireTrap("type", "rt_b_string_length expects string") }(),
					),
				)
			case "rt_b_string_find":
				return xaireRtStringFind(vals, dgen)
			case "rt_b_char_code_at":
				return xaireReqArity(
					2,
					"rt_b_char_code_at",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if (!stringp(dv)) {
								return xaireTrap("type", "rt_b_char_code_at expects string")
							} else {
								return xaireOkStar(
									(idx(xaireResolveIdx(nth(1, vals), alLen(dv), "rt_b_char_code_at")))(),
									alValues(true, []any{alAt(dv, idx)}),
								)
							}
						}(),
					),
				)
			case "rt_b_string_ref":
				return xaireReqArity(
					2,
					"rt_b_string_ref",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if (!stringp(dv)) {
								return xaireTrap("type", "rt_b_string_ref expects string")
							} else {
								return xaireOkStar(
									(iv(xaireReqFixnum(nth(1, vals), dgen, "rt_b_string_ref")))(idx(xaireResolveIdx(iv, alLen(dv), "rt_b_string_ref"))),
									alValues(true, []any{xaireWrapArena(stringRef(dv, idx), astk)}),
								)
							}
						}(),
					),
				)
			case "rt_b_char_code":
				return xaireReqArity(
					1,
					"rt_b_char_code",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any { if (!stringp(dv)) { return xaireTrap("type", "rt_b_char_code expects string") }; return alValues(true, []any{func() any { if (alLen(dv) == 0) { return 0 }; return charCode(dv) }()}) }(),
					),
				)
			case "rt_b_substring":
				return xaireReqArity(
					3,
					"rt_b_substring",
					vals,
					xaireOkStar(
						(ds(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if (!stringp(ds)) {
								return xaireTrap("type", "rt_b_substring expects string")
							} else {
								return xaireOkStar(
									(s0(xaireReqFixnum(nth(1, vals), dgen, "rt_b_substring")))(e0(xaireReqFixnum(nth(2, vals), dgen, "rt_b_substring"))),
									func() any {
										slen := alLen(ds)
										si := xaireClampStrIdx(s0, slen)
										ei := xaireClampStrIdx(e0, slen)
										return alValues(true, []any{xaireWrapArena(func() any { if (ei <= si) { return "" }; return alSub(ds, si, ei) }(), astk)})
									}(),
								)
							}
						}(),
					),
				)
			case "rt_b_string_downcase":
				return xaireReqArity(
					1,
					"rt_b_string_downcase",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any { if stringp(dv) { return alValues(true, []any{xaireWrapArena(stringDowncase(dv), astk)}) }; return xaireTrap("type", "rt_b_string_downcase expects string") }(),
					),
				)
			case "rt_b_bytes_ascii_upcase", "rt_b_bytes_ascii_downcase":
				return xaireReqArity(
					1,
					rname,
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if (!stringp(dv)) {
								return xaireTrap("type", "Expected string")
							} else if alEqual(rname, "rt_b_bytes_ascii_upcase") {
								return alValues(true, []any{xaireWrapArena(bytesAsciiUpcase(dv), astk)})
							} else {
								return alValues(true, []any{xaireWrapArena(bytesAsciiDowncase(dv), astk)})
							}
						}(),
					),
				)
			case "rt_b_string_to_number":
				return xaireReqArity(
					1,
					"rt_b_string_to_number",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if (!stringp(dv)) {
								return xaireTrap("type", "rt_b_string_to_number expects string")
							} else {
								iv := alInt(dv)
								return alValues(true, []any{func() any { if alTruthy(xaireFixnumP(iv)) { return iv }; return xaireWrapArena(iv, astk) }()})
							}
						}(),
					),
				)
			case "rt_b_string_to_symbol":
				return xaireReqArity(
					1,
					"rt_b_string_to_symbol",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any { if stringp(dv) { return alValues(true, []any{alSym(dv)}) }; return xaireTrap("type", "rt_b_string_to_symbol expects string") }(),
					),
				)
			default:
				return xaireCallRtConv(rname, vals, st)
			}
		}(),
	)
}

// Runtime routines for symbol/int/f64 conversions, list `nth`/`reverse`, string append and map
// construction/length, falling through to `xaire-call-rt-map`.
// local
// !caps: !try
func xaireCallRtConv(rname string, vals XaaeAnyList, st XaaeState) any {
	return xaireWithRtCtx(
		func() any {
			__xar_case_k := rname
			switch __xar_case_k {
			case "rt_b_sym":
				return xaireReqArity(
					1,
					"rt_b_sym",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if ((!(dv == nil)) && symbolp(dv)) {
								return alValues(true, []any{dv})
							} else if stringp(dv) {
								return alValues(true, []any{alSym(dv)})
							} else if alTruthy(slicep(dv)) {
								return alValues(true, []any{alSym(sliceToString(dv))})
							} else {
								return xaireTrap("type", "rt_b_sym expects symbol, string, or slice")
							}
						}(),
					),
				)
			case "rt_b_int":
				return xaireReqArity(
					1,
					"rt_b_int",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if alTruthy(xaireRawP(dv)) {
								return xaireTrap("type", "rt_b_int expects number, f64, or string")
							} else if (numberp(dv) && (!f64p(dv))) {
								return alValues(true, []any{func() any { if alTruthy(xaireFixnumP(dv)) { return dv }; return xaireWrapArena(dv, astk) }()})
							} else if stringp(dv) {
								iv := alInt(dv)
								return alValues(true, []any{func() any { if alTruthy(xaireFixnumP(iv)) { return iv }; return xaireWrapArena(iv, astk) }()})
							} else if f64p(dv) {
								return xaireRtF64ToInt(dv, astk)
							} else {
								return xaireTrap("type", "rt_b_int expects number, f64, or string")
							}
						}(),
					),
				)
			case "rt_b_f64":
				return xaireReqArity(
					1,
					"rt_b_f64",
					vals,
					xaireOkStar(
						(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if alTruthy(xaireRawP(dv)) {
								return xaireTrap("type", "rt_b_f64 expects number or string")
							} else if f64p(dv) {
								return alValues(true, []any{xaireWrapArena(dv, astk)})
							} else if (numberp(dv) || stringp(dv)) {
								return alValues(true, []any{xaireWrapArena(f64_2(dv), astk)})
							} else {
								return xaireTrap("type", "rt_b_f64 expects number or string")
							}
						}(),
					),
				)
			case "rt_b_f64_to_int":
				return xaireReqArity(
					1,
					"rt_b_f64_to_int",
					vals,
					xaireOkStar((fv(xaireRtUnboxF64(nth(0, vals), dgen, mem)))(), xaireRtF64ToInt(fv, astk)),
				)
			case "rt_b_f64_to_str":
				return xaireReqArity(
					1,
					"rt_b_f64_to_str",
					vals,
					xaireOkStar(
						(dv(xaireDerefLiveHref(nth(0, vals), dgen, agen)))(),
						func() any {
							okf, fv := xaireRtUnboxF64(dv, dgen, mem)
							if alTruthy(okf) {
								return alValues(true, []any{xaireWrapArena(alStr(fv), astk)})
							} else if (alTruthy(xaireTagHeadP(fv, alSym("trap"))) && alEqual(nth(1, fv), "type")) {
								return xaireTrap("type", "Expected integer")
							} else {
								return alValues(nil, fv)
							}
						}(),
					),
				)
			case "rt_f64_to_str_raw":
				return xaireReqArity(
					1,
					"rt_f64_to_str_raw",
					vals,
					func() any {
						fv := xaireUnwrapF64(nth(0, vals))
						if f64p(fv) {
							return alValues(true, []any{xaireWrapArena(alStr(fv), astk)})
						} else {
							return xaireTrap("type", "rt_f64_to_str_raw expects f64")
						}
					}(),
				)
			case "rt_b_nth":
				return xaireReqArity(
					2,
					"rt_b_nth",
					vals,
					xaireOkStar(
						(idx(xaireReqFixnum(nth(0, vals), dgen, "rt_b_nth")))(),
						func() any { if (idx < 0) { return alValues(true, []any{nil}) }; return xaireRtNthLoop(idx, nth(1, vals), dgen, mem) }(),
					),
				)
			case "rt_b_reverse":
				return xaireReqArity(
					1,
					"rt_b_reverse",
					vals,
					xaireOkStar(
						(revl(xaireRtReverseLoop(nth(0, vals), nil, dgen, mem)))(),
						alValues(true, []any{xaireWrapArena(revl, astk)}),
					),
				)
			case "rt_str_append2", "rt_b_string_append":
				if (alEqual(rname, "rt_str_append2") && (!(xaireListLen(vals) == 2))) {
					return xaireTrap("arity", "rt_str_append2 expects 2 args")
				} else {
					return xaireOkStar(
						(dvals(xaireDerefList(vals, dgen, nil)))(),
						func() any { if alTruthy(xaireAllStrsP(dvals)) { return alValues(true, []any{xaireWrapArena(bytesConcat(dvals), astk)}) }; return xaireTrap("type", alCat(rname, " expects strings")) }(),
					)
				}
			case "rt_b_make_map":
				return xaireReqArity(
					0,
					"rt_b_make_map",
					vals,
					alValues(true, []any{xaireWrapArena(map[any]any{}, astk)}),
				)
			case "rt_b_map_len":
				return xaireReqArity(
					1,
					"rt_b_map_len",
					vals,
					xaireOkStar(
						(dm(xaireDerefLiveHref(nth(0, vals), dgen, agen)))(),
						func() any {
							if mapp(dm) {
								return alValues(true, []any{xaireMapCount(dm)})
							} else if (alTruthy(xaireTagHeadP(dm, alSym("xaire-href"))) &&
								(nth(2, dm) == 5) &&
								alEqual(xaireHrefHdrKind(nth(1, dm), mem), 168)) {
								return alValues(true, []any{xaireUnwrapInt(xaireMemLoad(mem, (nth(1, dm) + 8), "i64"))})
							} else {
								return xaireTrap("type", "Expected map")
							}
						}(),
					),
				)
			default:
				return xaireCallRtMap(rname, vals, st)
			}
		}(),
	)
}

// Runtime routines for map get/has/put, FBIP reverse, string ranges and `rt_b_put`, then the
// fixnum, packed-vector and byte-op fallbacks or an unknown-routine trap.
// local
// !caps: !try
func xaireCallRtMap(rname string, vals XaaeAnyList, st XaaeState) any {
	return xaireWithRtCtx(
		func() any {
			__xar_case_k := rname
			switch __xar_case_k {
			case "rt_w1d_hash_seed":
				return xaireReqArity(0, "rt_w1d_hash_seed", vals, alValues(true, []any{xaireMkI64(0)}))
			case "rt_b_map_get", "rt_b_map_get_sym_raw", "rt_b_map_get_raw":
				return xaireReqArity(
					2,
					rname,
					vals,
					xaireOkStar(
						(dm(xaireDerefMem(nth(0, vals), dgen, mem)))(
							_err(xaireCheckNoDeadWl([]any{nth(1, vals)}, dgen, agen)),
							dk(xaireDerefMem(nth(1, vals), dgen, mem)),
						),
						func() any { if mapp(dm) { return alValues(true, []any{xaireMapGetKey(dm, dk, mem)}) }; return xaireTrap("type", alCat(rname, " expects map")) }(),
					),
				)
			case "rt_b_map_has", "rt_b_map_has_sym_raw", "rt_b_map_has_raw":
				return xaireReqArity(
					2,
					rname,
					vals,
					xaireOkStar(
						(dm(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if (!mapp(dm)) {
								return xaireTrap("type", alCat(rname, " expects map"))
							} else {
								return xaireOkStar(
									(_err(xaireCheckNoDeadWl([]any{nth(1, vals)}, dgen, agen)))(dk(xaireDerefMem(nth(1, vals), dgen, mem))),
									alValues(true, []any{func() any { if alHas(dm, xaireMapKey(dk, mem)) { return true }; return nil }()}),
								)
							}
						}(),
					),
				)
			case "rt_b_map_put", "rt_fbip_map_put":
				return xaireReqArity(
					3,
					rname,
					vals,
					xaireOkStar(
						(dm(xaireDerefMem(nth(0, vals), dgen, mem)))(
							_err(xaireCheckNoDeadWl([]any{nth(1, vals)}, dgen, agen)),
							dk(xaireDerefMem(nth(1, vals), dgen, mem)),
						),
						func() any { if mapp(dm) { return alValues(true, []any{xaireWrapArena(xaireMapPutKey(dm, dk, nth(2, vals), mem), astk)}) }; return xaireTrap("type", alCat(rname, " expects map")) }(),
					),
				)
			case "rt_fbip_reverse":
				if ((xaireListLen(vals) < 1) || (xaireListLen(vals) > 2)) {
					return xaireTrap("arity", "rt_fbip_reverse expects 1 or 2 args")
				} else {
					tail := func() any { if (xaireListLen(vals) >= 2) { return nth(1, vals) }; return nil }()
					return xaireOkStar(
						(revl(xaireRevAppendDeref(nth(0, vals), tail, dgen, mem)))(),
						alValues(true, []any{xaireWrapArena(revl, astk)}),
					)
				}
			case "rt_slice_chk", "rt_str_range_to_str", "rt_str_range_to_sym":
				return xaireReqArity(
					3,
					rname,
					vals,
					xaireOkStar(
						(rinfo(xaireCheckStrRange(nth(0, vals), nth(1, vals), nth(2, vals), dgen, rname)))(),
						func() any {
							__xar_case_k_2 := rname
							switch __xar_case_k_2 {
							case "rt_slice_chk":
								return alValues(true, []any{nil})
							case "rt_str_range_to_str":
								return alValues(true, []any{xaireWrapArena(alSub(nth(0, rinfo), nth(1, rinfo), nth(2, rinfo)), astk)})
							default:
								return alValues(true, []any{alSym(alSub(nth(0, rinfo), nth(1, rinfo), nth(2, rinfo)))})
							}
						}(),
					),
				)
			case "rt_map_get_str_range":
				return xaireReqArity(
					4,
					"rt_map_get_str_range",
					vals,
					xaireOkStar(
						(dm(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if (!mapp(dm)) {
								return xaireTrap("type", "rt_map_get_str_range expects map")
							} else {
								return xaireOkStar(
									(rinfo(xaireCheckStrRange(nth(1, vals), nth(2, vals), nth(3, vals), dgen, rname)))(),
									alValues(true, []any{xaireMkvVal(alGet(dm, alSub(nth(0, rinfo), nth(1, rinfo), nth(2, rinfo))))}),
								)
							}
						}(),
					),
				)
			case "rt_str_range_eq":
				return xaireReqArity(
					4,
					"rt_str_range_eq",
					vals,
					xaireOkStar(
						(rinfo(xaireCheckStrRange(nth(0, vals), nth(1, vals), nth(2, vals), dgen, rname)))(d4(xaireDeref(nth(3, vals), dgen))),
						func() any {
							if (stringp(d4) || alTruthy(slicep(d4))) {
								s4 := func() any { if alTruthy(slicep(d4)) { return sliceToString(d4) }; return d4 }()
								return alValues(true, []any{func() any { if alEqual(alSub(nth(0, rinfo), nth(1, rinfo), nth(2, rinfo)), s4) { return true }; return nil }()})
							} else {
								return alValues(true, []any{nil})
							}
						}(),
					),
				)
			case "rt_b_put":
				return xaireReqArity(
					3,
					"rt_b_put",
					vals,
					xaireOkStar(
						(coll(xaireDerefMem(nth(0, vals), dgen, mem)))(),
						func() any {
							if mapp(coll) {
								return xaireOkStar(
									(_err(xaireCheckNoDeadWl([]any{nth(1, vals)}, dgen, agen)))(dk(xaireDerefMem(nth(1, vals), dgen, mem))),
									alValues(true, []any{xaireWrapArena(xaireMapPutKey(coll, dk, nth(2, vals), mem), astk)}),
								)
							} else if vecp(coll) {
								return xaireOkStar(
									(idx(xaireResolveIdx(nth(1, vals), alLen(coll), "rt_b_put")))(),
									alValues(true, []any{xaireWrapArena(vecSet(coll, idx, nth(2, vals)), astk)}),
								)
							} else if (i64Vecp(coll) || f64Vecp(coll) || f32Vecp(coll) || i32Vecp(coll) || u8Vecp(coll)) {
								return xaireCallPackedRt(rname, alCons(3, put), vals, st)
							} else {
								return xaireTrap("type", "rt_b_put expects map or vec")
							}
						}(),
					),
				)
			default:
				if alTruthy(stringEqAt(rname, 0, "rt_b_fx")) {
					op := xaireRtFxName(rname)
					if (op == nil) {
						return xaireTrap("user", alCat("unknown runtime routine: ", rname))
					} else {
						return xaireRtFx(op, vals, dgen)
					}
				} else {
					pspec := xairePackedRtSpec(rname)
					if (!(pspec == nil)) {
						return xaireCallPackedRt(rname, pspec, vals, st)
					} else {
						bspec := xaireByteOp(rname)
						if (bspec == nil) {
							return xaireTrap("user", alCat("unknown runtime routine: ", rname))
						} else {
							return xaireCallByteOp(bspec, vals, st)
						}
					}
				}
			}
		}(),
	)
}

// Checks that every element in a list is a host string for string concatenation routines.
func xaireAllStrsP(xs XaaeAnyList) bool {
	return xaireListEvery(
		func(x any) bool {
			return stringp(x)
		},
		xs,
	)
}

// Dereferences every element of a list against `dead-gens`, trapping immediately on any dead arena object.
func xaireDerefList(xs XaaeAnyList, deadGens XaaeGenSet, acc XaaeAnyList) (bool, any) {
	if (xs == nil) {
		return true, reverse(acc)
	} else {
		ok, dv := xaireDeref(alHead(xs), deadGens)
		if (ok == nil) {
			return nil, dv
		} else {
			return xaireDerefList(alTail(xs), deadGens, alCons(dv, acc))
		}
	}
}

// Check integer index (raw i64 or val int) and support negative indexing
func xaireResolveIdx(iv any, lenN int64, opname string) any {
	idx := xaireUnwrapStrictInt(iv)
	if (idx == nil) {
		return alValues(nil, []any{alSym("trap"), "type", alCat(opname, ": index must be integer")})
	} else {
		idx1 := func() any { if (idx < 0) { return (lenN + idx) }; return idx }()
		if ((idx1 < 0) || (idx1 >= lenN)) {
			return alValues(nil, []any{
				alSym("trap"),
				"bounds",
				alCat(opname, ": index ", alCat(alStr(idx), alCat(" out of bounds [0..", alCat(alStr(lenN), ")")))),
			})
		} else {
			return alValues(true, idx1)
		}
	}
}

// Evaluate generic AIR-H arithmetic with the same integer/f64 split as native code.
func xaireEvalHNumOp(op string, a any, b any, astk XaaeArenaStack) any {
	if (f64p(a) && f64p(b) && (!(alEqual(op, "h.mod")))) {
		return alValues(true, xaireBoxedF64Binop(op, a, b, astk))
	} else if ((!numberp(a)) || (!numberp(b))) {
		return alValues(nil, []any{alSym("trap"), "type", alCat(op, ": expected integer operands")})
	} else if alEqual(op, "h.add") {
		r := (a + b)
		return alValues(true, func() any { if alTruthy(xaireFixnumP(r)) { return r }; return xaireWrapArena(r, astk) }())
	} else if alEqual(op, "h.sub") {
		r := (a - b)
		return alValues(true, func() any { if alTruthy(xaireFixnumP(r)) { return r }; return xaireWrapArena(r, astk) }())
	} else if alEqual(op, "h.mul") {
		r := (a * b)
		return alValues(true, func() any { if alTruthy(xaireFixnumP(r)) { return r }; return xaireWrapArena(r, astk) }())
	} else if alEqual(op, "h.div") {
		if (b == 0) {
			return alValues(nil, []any{alSym("trap"), "div0", "h.div division by zero"})
		} else {
			r := alDiv(a, b)
			return alValues(true, func() any { if alTruthy(xaireFixnumP(r)) { return r }; return xaireWrapArena(r, astk) }())
		}
	} else if alEqual(op, "h.mod") {
		if (b == 0) {
			return alValues(nil, []any{alSym("trap"), "div0", "h.mod division by zero"})
		} else {
			r := alMod(a, b)
			return alValues(true, func() any { if alTruthy(xaireFixnumP(r)) { return r }; return xaireWrapArena(r, astk) }())
		}
	} else {
		return alValues(nil, []any{alSym("trap"), "user", alCat("unknown h num op ", op)})
	}
}

// Evaluates 61-bit wrapping fixnum arithmetic and bitwise/shift-mod-64 ops (`h.fx.*`), trapping on non-fixnums or div0.
func xaireEvalHFxOp(op string, a any, b any) any {
	if ((!alTruthy(xaireFixnumP(a))) || (!alTruthy(xaireFixnumP(b)))) {
		return alValues(nil, []any{alSym("trap"), "type", alCat(op, ": expected fixnum operands")})
	} else if alEqual(op, "h.fx.add") {
		return alValues(true, xaireFxWrap((a + b)))
	} else if alEqual(op, "h.fx.sub") {
		return alValues(true, xaireFxWrap((a - b)))
	} else if alEqual(op, "h.fx.mul") {
		return alValues(true, xaireFxWrap((a * b)))
	} else if alEqual(op, "h.fx.div") {
		if (b == 0) {
			return alValues(nil, []any{alSym("trap"), "div0", "h.fx.div division by zero"})
		} else {
			return alValues(true, xaireFxWrap(alDiv(a, b)))
		}
	} else if alEqual(op, "h.fx.mod") {
		if (b == 0) {
			return alValues(nil, []any{alSym("trap"), "div0", "h.fx.mod division by zero"})
		} else {
			return alValues(true, xaireFxWrap(alMod(a, b)))
		}
	} else if alEqual(op, "h.fx.and") {
		return alValues(true, (a & b))
	} else if alEqual(op, "h.fx.or") {
		return alValues(true, (a | b))
	} else if alEqual(op, "h.fx.xor") {
		return alValues(true, (a ^ b))
	} else if alEqual(op, "h.fx.shl") {
		return alValues(true, alWrap(alShl(a, (b & 63))))
	} else if alEqual(op, "h.fx.shr") {
		return alValues(true, alShr(a, (b & 63)))
	} else {
		return alValues(nil, []any{alSym("trap"), "user", alCat("unknown h.fx op ", op)})
	}
}

// Evaluate AIR-H identity, deep equality, and fixnum or generic numeric comparisons.
func xaireEvalHCmp(op string, a any, b any, deadGens XaaeGenSet, mem XaaeMemMap) any {
	__xar_case_k := op
	switch __xar_case_k {
	case "h.eq", "h.ne":
		same := func() any {
			if (alTruthy(xaireTagHeadP(a, alSym("xaire-href"))) &&
				alTruthy(xaireTagHeadP(b, alSym("xaire-href")))) {
				return ((nth(1, a) == nth(1, b)) && (nth(2, a) == nth(2, b)))
			} else {
				return alEq(a, b)
			}
		}()
		return alValues(true, xaireMkB1(func() any { if alEqual(op, "h.eq") { return same }; return (!alTruthy(same)) }()))
	case "h.equal":
		return xaireOkStar(
			(eqr(xaireDeepEqualWl([]any{alCons(a, b)}, deadGens, mem)))(),
			alValues(true, xaireMkB1(eqr)),
		)
	case "h.fx.eq", "h.fx.lt", "h.fx.le", "h.fx.gt", "h.fx.ge":
		if ((!alTruthy(xaireFixnumP(a))) || (!alTruthy(xaireFixnumP(b)))) {
			return xaireTrap("type", alCat(op, ": expected fixnum operands"))
		} else {
			return alValues(true, xaireMkB1(
				func() any {
					__xar_case_k_2 := op
					switch __xar_case_k_2 {
					case "h.fx.eq":
						return (a == b)
					case "h.fx.lt":
						return (a < b)
					case "h.fx.le":
						return (a <= b)
					case "h.fx.gt":
						return (a > b)
					default:
						return (a >= b)
					}
				}(),
			))
		}
	default:
		return xaireOkStar(
			(aa(xaireDerefMem(a, deadGens, mem)))(bb(xaireDerefMem(b, deadGens, mem))),
			func() any {
				if (numberp(aa) && numberp(bb)) {
					return alValues(true, xaireMkB1(
						func() any {
							__xar_case_k_2 := op
							switch __xar_case_k_2 {
							case "h.num.eq":
								return (aa == bb)
							case "h.lt":
								return (aa < bb)
							case "h.le":
								return (aa <= bb)
							case "h.gt":
								return (aa > bb)
							case "h.ge":
								return (aa >= bb)
							default:
								return nil
							}
						}(),
					))
				} else if ((alEqual(op, "h.num.eq") || alEqual(op, "h.lt") || alEqual(op, "h.gt")) &&
					f64p(aa) &&
					f64p(bb)) {
					return alValues(true, xaireMkB1(xaireBoxedF64Cmp(op, aa, bb)))
				} else {
					return xaireTrap("type", alCat(op, ": expected integer operands"))
				}
			}(),
		)
	}
}

// Evaluates width-masked AIR-L binary integer ops, including `l.sdiv`/`l.srem` INT64_MIN/-1
// edge cases, 128-bit high-half multiplies (`l.mulh`/`l.umulh`), and `l.rotr32`.
func xaireEvalLInt2(op string, a any, b any, w int64) any {
	wty := func() any { if (w == 64) { return "i64" }; return alCat("i", alStr(w)) }()
	__xar_case_k := op
	switch __xar_case_k {
	case "l.add":
		return alValues(true, xaireMkIntTyped((a + b), wty))
	case "l.sub":
		return alValues(true, xaireMkIntTyped((a - b), wty))
	case "l.mul":
		return alValues(true, xaireMkIntTyped((a * b), wty))
	case "l.and":
		return alValues(true, xaireMkIntTyped(xaireU64And(a, b), wty))
	case "l.or":
		return alValues(true, xaireMkIntTyped(xaireU64Or(a, b), wty))
	case "l.xor":
		return alValues(true, xaireMkIntTyped(xaireU64Xor(a, b), wty))
	case "l.shl":
		return alValues(true, xaireMkI64(xaireIntWrap((xaireUwrap(a, w) * xairePow2(alMod(b, 64))), w)))
	case "l.shr":
		return alValues(true, xaireMkI64(xaireIntWrap(alDiv(xaireUwrap(a, w), xairePow2(alMod(b, 64))), w)))
	case "l.sar":
		return alValues(true, xaireMkI64(xaireIntWrap(alDiv(xaireIntWrap(a, w), xairePow2(alMod(b, 64))), w)))
	case "l.sdiv", "l.srem":
		sa := xaireIntWrap(a, w)
		sb := xaireIntWrap(b, w)
		wmin := (0 - xairePow2((w - 1)))
		if (sb == 0) {
			return xaireTrap("div0", alCat(op, " division by zero"))
		} else if ((sa == wmin) && (sb == -1)) {
			return alValues(true, xaireMkI64(func() any { if alEqual(op, "l.sdiv") { return wmin }; return 0 }()))
		} else {
			return alValues(true, xaireMkI64(
				xaireIntWrap(
					func() any { if alEqual(op, "l.sdiv") { return xaireTruncDiv(sa, sb) }; return xaireTruncRem(sa, sb) }(),
					w,
				),
			))
		}
	case "l.udiv", "l.urem":
		ua := xaireUwrap(a, w)
		ub := xaireUwrap(b, w)
		if (ub == 0) {
			return xaireTrap("div0", alCat(op, " division by zero"))
		} else {
			return alValues(true, xaireMkI64(
				xaireIntWrap(
					func() any { if alEqual(op, "l.udiv") { return alDiv(ua, ub) }; return alMod(ua, ub) }(),
					w,
				),
			))
		}
	case "l.mulh":
		return alValues(true, xaireMkI64(xaireI64Wrap(alDiv((xaireI64Wrap(a) * xaireI64Wrap(b)), xaireU64Mod()))))
	case "l.umulh":
		return alValues(true, xaireMkI64(xaireI64Wrap(alDiv((xaireUwrap(a, 64) * xaireUwrap(b, 64)), xaireU64Mod()))))
	case "l.rotr32":
		return alValues(true, xaireMkI64(xaireRotr32(a, b, w)))
	default:
		return xaireTrap("user", alCat("unknown l int2 op ", op))
	}
}

// Maps a host boxed tag-5 value (vec, struct, map, f64, typed vecs, etc.) to its Alien heap header subtag byte.
func xaireHostTag5Subtag(dv any) any {
	if vecp(dv) {
		return 104
	} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
		ki := xaireKindInfo(nth(1, dv))
		if (ki == nil) {
			return 104
		} else {
			return nth(0, ki)
		}
	} else if mapp(dv) {
		return 168
	} else if f64p(dv) {
		return 216
	} else if alTruthy(slicep(dv)) {
		return 200
	} else if alTruthy(strbufp(dv)) {
		return 208
	} else if f64Vecp(dv) {
		return 56
	} else if f32Vecp(dv) {
		return 88
	} else if i64Vecp(dv) {
		return 136
	} else if i32Vecp(dv) {
		return 184
	} else if u8Vecp(dv) {
		return 248
	} else if alTruthy(pidp(dv)) {
		return 72
	} else if (alTruthy(futurep(dv)) || alTruthy(xaireTagHeadP(dv, alSym("xaire-fut")))) {
		return 176
	} else {
		return nil
	}
}

// Fast-path `l.load*` over host-represented boxed values (pairs, closures, f64, vecs, strings, maps, headers at -5).
func xaireHostLoadShortcut(op string, mty any, base any, off any, dgen XaaeGenSet) (any, any) {
	if (!(alEqual(op, "l.load") || alEqual(op, "l.load.imm") || alEqual(op, "l.load.vol"))) {
		return nil, nil
	} else {
		okd, dv := xaireDeref(base, dgen)
		if (okd == nil) {
			return alSym("err"), dv
		} else if (pairp(dv) && (!alTruthy(xaireRawP(dv))) && (!alTruthy(xaireSpecialValP(dv)))) {
			if (off == 7) {
				return true, alHead(dv)
			} else if (off == 15) {
				return true, alTail(dv)
			} else {
				return nil, nil
			}
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-clo"))) {
			if ((off >= 36) && (alMod((off - 36), 8) == 0)) {
				idx := alDiv((off - 36), 8)
				caps := nth(2, dv)
				if ((idx >= 0) && (idx < xaireListLen(caps))) {
					return true, nth(idx, caps)
				} else {
					return nil, nil
				}
			} else {
				return nil, nil
			}
		} else if (f64p(dv) && (off == 3)) {
			return true, xaireMkF64(dv)
		} else if (vecp(dv) && (off == 3)) {
			return true, xaireMkI64(alLen(dv))
		} else if (vecp(dv) && (off >= 11) && (alMod((off - 11), 8) == 0)) {
			idx := alDiv((off - 11), 8)
			if ((idx >= 0) && (idx < alLen(dv))) {
				return true, alVecRef(dv, idx)
			} else {
				return nil, nil
			}
		} else if (i64Vecp(dv) && (off == 3)) {
			return true, xaireMkI64(alLen(dv))
		} else if (i64Vecp(dv) && alEqual(mty, "i64") && (off >= 11) && (alMod((off - 11), 8) == 0)) {
			idx := alDiv((off - 11), 8)
			if ((idx >= 0) && (idx < alLen(dv))) {
				return true, xaireMkI64(alVecRef(dv, idx))
			} else {
				return nil, nil
			}
		} else if (f64Vecp(dv) && (off == 3)) {
			return true, xaireMkI64(alLen(dv))
		} else if (f64Vecp(dv) && alEqual(mty, "f64") && (off >= 11) && (alMod((off - 11), 8) == 0)) {
			idx := alDiv((off - 11), 8)
			if ((idx >= 0) && (idx < alLen(dv))) {
				return true, xaireMkF64(alVecRef(dv, idx))
			} else {
				return nil, nil
			}
		} else if (f32Vecp(dv) && (off == 3)) {
			return true, xaireMkI64(alLen(dv))
		} else if (i32Vecp(dv) && (off == 3)) {
			return true, xaireMkI64(alLen(dv))
		} else if (u8Vecp(dv) && (off == 3)) {
			return true, xaireMkI64(alLen(dv))
		} else if (stringp(dv) && (off == 6)) {
			return true, xaireMkI64(alLen(dv))
		} else if (stringp(dv) && alEqual(mty, "i8") && (off >= 14)) {
			idx := (off - 14)
			if ((idx >= 0) && (idx < alLen(dv))) {
				return true, xaireMkIntTyped(alAt(dv, idx), "i8")
			} else if (idx == alLen(dv)) {
				return true, xaireMkIntTyped(0, "i8")
			} else {
				return nil, nil
			}
		} else if (stringp(dv) && alEqual(mty, "i64") && (off >= 14) && ((off - 14) < alLen(dv))) {
			return true, xaireMkI64(xaireStrWord(dv, (off - 14), 0, 1, 0))
		} else if (stringp(dv) && (alEqual(mty, "i16") || alEqual(mty, "i32") || alEqual(mty, "i64"))) {
			word := xaireHostStrLoad(dv, (off + 2), xaireTypeBytes(mty), 0, 0)
			if (word == nil) {
				return nil, nil
			} else {
				return true, xaireMkIntTyped(word, mty)
			}
		} else if (stringp(dv) &&
			(alEqual(mty, "f64") || alEqual(mty, "f32")) &&
			(off >= 14) &&
			(((off - 14) + func() any { if alEqual(mty, "f64") { return 8 }; return 4 }()) <= alLen(dv))) {
			return true, xaireMkF64(func() any { if alEqual(mty, "f64") { return bytesF64At(dv, (off - 14)) }; return bytesF32At(dv, (off - 14)) }())
		} else if (mapp(dv) && (off == 3)) {
			return true, xaireMkI64(xaireMapCount(dv))
		} else if (mapp(dv) && (off == 11)) {
			if (xaireMapCount(dv) == 0) {
				return true, nil
			} else {
				return true, []any{alSym("xaire-hamt-fallback")}
			}
		} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-hamt-fallback"))) && (off == 3)) {
			return true, xaireMkI64(4294967296)
		} else if ((alEq(dv, true) || ((!(dv == nil)) && symbolp(dv))) && alEqual(mty, "val") && (off == 5)) {
			return true, func() any { if alEq(dv, true) { return "t" }; return stringDowncase(alStr(dv)) }()
		} else if ((!(dv == nil)) && symbolp(dv) && (off == 13)) {
			return true, xaireMkI64(0)
		} else if (off == -5) {
			st5 := xaireHostTag5Subtag(dv)
			if (st5 == nil) {
				return nil, nil
			} else {
				totb := func() any {
					if vecp(dv) {
						return (16 + (alLen(dv) * 8))
					} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
						if alEqual(nth(1, dv), "vec") {
							return (16 + (xaireListLen(nth(2, dv)) * 8))
						} else {
							return ((1 + xaireListLen(nth(2, dv))) * 8)
						}
					} else {
						return 16
					}
				}()
				return true, xaireMkI64(((totb * 256) + st5))
			}
		} else {
			return nil, nil
		}
	}
}

// Byte at object offset `o` of a host string's heap image (header word, length word, payload, NUL terminator), or nil
// outside the object.
// local
func xaireHostStrByte(s string, o int64) any {
	n := alLen(s)
	if ((o < 0) || (o > (16 + n))) {
		return nil
	} else if (o < 8) {
		return alMod(alDiv(((((n + 24) - alMod((n + 24), 8)) * 256) + 16), xairePow2((8 * o))), 256)
	} else if (o < 16) {
		return alMod(alDiv(n, xairePow2((8 * (o - 8)))), 256)
	} else if (o < (16 + n)) {
		return alAt(s, (o - 16))
	} else {
		return 0
	}
}

// Little-endian `w`-byte word at object offset `o` of a host string's heap image (the unaligned word loads read the
// length word and payload), or nil when any byte lies outside the object.
// local
func xaireHostStrLoad(s string, o int64, w int64, k int64, acc any) any {
	if (k >= w) {
		return acc
	} else {
		b := xaireHostStrByte(s, (o + k))
		if (b == nil) {
			return nil
		} else {
			return xaireHostStrLoad(s, o, w, (k + 1), (acc + (b * xairePow2((8 * k)))))
		}
	}
}

// Fast-path indexed `l.loadx` over host vectors (scale 8, disp 11) and strings (i8 payload bytes; i16, i32 and i64
// words anywhere in the string object; f64 and f32 payload floats, f32 held widened like every interpreted f32).
func xaireHostLoadxShortcut(base any, idx any, scale any, disp any, mty any, dgen XaaeGenSet) any {
	okd, dv := xaireDeref(base, dgen)
	if (okd == nil) {
		return alValues(alSym("err"), dv)
	} else if (vecp(dv) &&
		alEqual(mty, "val") &&
		(scale == 8) &&
		(disp == 11) &&
		(idx >= 0) &&
		(idx < alLen(dv))) {
		return alValues(true, alVecRef(dv, idx))
	} else if (i64Vecp(dv) &&
		alEqual(mty, "i64") &&
		(scale == 8) &&
		(disp == 11) &&
		(idx >= 0) &&
		(idx < alLen(dv))) {
		return alValues(true, xaireMkI64(alVecRef(dv, idx)))
	} else if (f64Vecp(dv) &&
		alEqual(mty, "f64") &&
		(scale == 8) &&
		(disp == 11) &&
		(idx >= 0) &&
		(idx < alLen(dv))) {
		return alValues(true, xaireMkF64(alVecRef(dv, idx)))
	} else if (stringp(dv) &&
		alEqual(mty, "i8") &&
		(scale == 1) &&
		((idx + (disp - 14)) >= 0) &&
		((idx + (disp - 14)) <= alLen(dv))) {
		p := (idx + (disp - 14))
		return alValues(true, xaireMkIntTyped(func() any { if (p < alLen(dv)) { return alAt(dv, p) }; return 0 }(), "i8"))
	} else if (stringp(dv) && (alEqual(mty, "i16") || alEqual(mty, "i32") || alEqual(mty, "i64"))) {
		word := xaireHostStrLoad(dv, ((idx * scale) + (disp + 2)), xaireTypeBytes(mty), 0, 0)
		if (word == nil) {
			return alValues(alSym("err"), []any{alSym("trap"), "bounds", alCat("l.loadx ", alStr(mty), " outside the string object")})
		} else {
			return alValues(true, xaireMkIntTyped(word, mty))
		}
	} else if (stringp(dv) && (alEqual(mty, "f64") || alEqual(mty, "f32"))) {
		p := (((idx * scale) + disp) - 14)
		if ((p < 0) || ((p + func() any { if alEqual(mty, "f64") { return 8 }; return 4 }()) > alLen(dv))) {
			return alValues(alSym("err"), []any{alSym("trap"), "bounds", alCat("l.loadx ", alStr(mty), " outside the string payload")})
		} else {
			return alValues(true, xaireMkF64(func() any { if alEqual(mty, "f64") { return bytesF64At(dv, p) }; return bytesF32At(dv, p) }()))
		}
	} else {
		return alValues(nil, nil)
	}
}

// Evaluates 64-bit overflow- and carry/borrow-flagging ops (`l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`, `l.add.c`, `l.sub.c`).
func xaireEvalLOvf(op string, a any, b any) any {
	sa := xaireI64Wrap(a)
	sb := xaireI64Wrap(b)
	if alEqual(op, "l.add.ovf") {
		sum := (sa + sb)
		res := xaireI64Wrap(sum)
		return alValues(true, []any{xaireMkI64(res), xaireMkB1((!(sum == res)))})
	} else if alEqual(op, "l.sub.ovf") {
		diff := (sa - sb)
		res := xaireI64Wrap(diff)
		return alValues(true, []any{xaireMkI64(res), xaireMkB1((!(diff == res)))})
	} else if alEqual(op, "l.mul.ovf") {
		prod := (sa * sb)
		res := xaireI64Wrap(prod)
		return alValues(true, []any{xaireMkI64(res), xaireMkB1((!(prod == res)))})
	} else if alEqual(op, "l.add.c") {
		ua := xaireUwrap(a, 64)
		ub := xaireUwrap(b, 64)
		usum := (ua + ub)
		carry := (usum >= xaireU64Mod())
		return alValues(true, []any{xaireMkI64(xaireI64Wrap(usum)), xaireMkB1(carry)})
	} else if alEqual(op, "l.sub.c") {
		ua := xaireUwrap(a, 64)
		ub := xaireUwrap(b, 64)
		borrow := (ua < ub)
		return alValues(true, []any{xaireMkI64(xaireI64Wrap((ua - ub))), xaireMkB1(borrow)})
	} else {
		return alValues(nil, []any{alSym("trap"), "user", alCat("unknown ovf op ", op)})
	}
}

// Evaluates signed and unsigned 64-bit AIR-L integer comparisons (`l.eq`..`l.uge`) returning a `b1`.
func xaireEvalLCmp(op string, a any, b any) any {
	sa := xaireI64Wrap(a)
	sb := xaireI64Wrap(b)
	ua := xaireUwrap(a, 64)
	ub := xaireUwrap(b, 64)
	return xaireMkB1(
		func() any {
			if alEqual(op, "l.eq") {
				return (ua == ub)
			} else if alEqual(op, "l.ne") {
				return (!(ua == ub))
			} else if alEqual(op, "l.lt") {
				return (sa < sb)
			} else if alEqual(op, "l.le") {
				return (sa <= sb)
			} else if alEqual(op, "l.gt") {
				return (sa > sb)
			} else if alEqual(op, "l.ge") {
				return (sa >= sb)
			} else if alEqual(op, "l.ult") {
				return (ua < ub)
			} else if alEqual(op, "l.ule") {
				return (ua <= ub)
			} else if alEqual(op, "l.ugt") {
				return (ua > ub)
			} else if alEqual(op, "l.uge") {
				return (ua >= ub)
			} else {
				return nil
			}
		}(),
	)
}

// Evaluates AIR-L scalar IEEE-754 f64/f32 arithmetic, sqrt, exact FMA, and float/int conversions with INT64_MIN sentinel.
func xaireEvalLFloat(op string, args XaaeAnyList, d0ty any) any {
	isF32 := alEqual(d0ty, "f32")
	__xar_case_k := op
	switch __xar_case_k {
	case "l.fadd", "l.fsub", "l.fmul", "l.fdiv":
		return xaireReqMinArity(
			2,
			op,
			args,
			xaireOkStar(
				(a(xaireReqF64(nth(0, args), op)))(b(xaireReqF64(nth(1, args), op))),
				func() any {
					r := func() any {
						__xar_case_k_2 := op
						switch __xar_case_k_2 {
						case "l.fadd":
							return (a + b)
						case "l.fsub":
							return (a - b)
						case "l.fmul":
							return (a * b)
						default:
							return (a / b)
						}
					}()
					return alValues(true, xaireMkF64(func() any { if alTruthy(isF32) { return xaireRoundF32(r) }; return r }()))
				}(),
			),
		)
	case "l.fmin", "l.fmax":
		return xaireReqMinArity(
			2,
			op,
			args,
			xaireOkStar(
				(a(xaireReqF64(nth(0, args), op)))(b(xaireReqF64(nth(1, args), op))),
				alValues(true, xaireMkF64(func() any { if alTruthy(xaireFcmp(func() any { if alEqual(op, "l.fmin") { return "olt" }; return "ogt" }(), a, b)) { return a }; return b }())),
			),
		)
	case "l.fsqrt":
		return xaireReqMinArity(
			1,
			"l.fsqrt",
			args,
			xaireOkStar(
				(a(xaireReqF64(nth(0, args), op)))(),
				func() any {
					r := f64sqrt(a)
					return alValues(true, xaireMkF64(func() any { if alTruthy(isF32) { return xaireRoundF32(r) }; return r }()))
				}(),
			),
		)
	case "l.ffloor", "l.fceil", "l.ftrunc":
		return xaireReqMinArity(
			1,
			op,
			args,
			xaireOkStar(
				(a(xaireReqF64(nth(0, args), op)))(),
				func() any {
					r := func() any {
						__xar_case_k_2 := op
						switch __xar_case_k_2 {
						case "l.ffloor":
							return alF64Floor(a)
						case "l.fceil":
							return alF64Ceil(a)
						default:
							return alF64Trunc(a)
						}
					}()
					return alValues(true, xaireMkF64(r))
				}(),
			),
		)
	case "l.fma":
		return xaireReqMinArity(
			3,
			"l.fma",
			args,
			xaireOkStar(
				(a(xaireReqF64(nth(0, args), op)))(
					b(xaireReqF64(nth(1, args), op)),
					c(xaireReqF64(nth(2, args), op)),
				),
				alValues(true, xaireMkF64(func() any { if alTruthy(isF32) { return xaireF32Fma(a, b, c) }; return xaireF64Fma(a, b, c) }())),
			),
		)
	case "l.fmsub":
		return xaireReqMinArity(
			3,
			"l.fmsub",
			args,
			xaireOkStar(
				(a(xaireReqF64(nth(0, args), op)))(
					b(xaireReqF64(nth(1, args), op)),
					c(xaireReqF64(nth(2, args), op)),
				),
				func() any {
					nb := xaireF64NegBits(b)
					return alValues(true, xaireMkF64(func() any { if alTruthy(isF32) { return xaireF32Fma(a, nb, c) }; return xaireF64Fma(a, nb, c) }()))
				}(),
			),
		)
	case "l.f16.widen":
		return xaireReqMinArity(
			1,
			op,
			args,
			xaireOkStar(
				(h(xaireReqInt(alHead(args), op)))(),
				alValues(true, xaireMkF64(xaireBits32ToF64(xaireF16WidenBits(xaireUwrap(h, 16))))),
			),
		)
	case "l.f16.narrow":
		return xaireReqMinArity(
			1,
			op,
			args,
			xaireOkStar(
				(f(xaireReqF64(alHead(args), op)))(),
				alValues(true, xaireMkI64(xaireF16NarrowBits(xaireF64ToBits32(f)))),
			),
		)
	case "l.cvt.i64.f64":
		return xaireReqMinArity(
			1,
			"l.cvt.i64.f64",
			args,
			xaireOkStar(
				(a(xaireReqF64(nth(0, args), op)))(),
				alValues(true, xaireMkI64(xaireCvtF64ToI64(a))),
			),
		)
	case "l.cvt.f64.i64":
		return xaireReqMinArity(
			1,
			"l.cvt.f64.i64",
			args,
			xaireOkStar(
				(a(xaireReqInt(nth(0, args), op)))(),
				alValues(true, xaireMkF64(f64_2(xaireI64Wrap(a)))),
			),
		)
	case "l.cvt.f32.f64":
		return xaireReqMinArity(
			1,
			"l.cvt.f32.f64",
			args,
			xaireOkStar((a(xaireReqF64(nth(0, args), op)))(), alValues(true, xaireMkF64(xaireRoundF32(a)))),
		)
	case "l.cvt.f64.f32":
		return xaireReqMinArity(
			1,
			"l.cvt.f64.f32",
			args,
			xaireOkStar((a(xaireReqF64(nth(0, args), op)))(), alValues(true, xaireMkF64(a))),
		)
	default:
		return xaireTrap("user", alCat("unknown float op ", op))
	}
}

// SIMD helpers (float lanes stored as raw bits u64/u32)
// Decodes a raw binary32 or binary64 SIMD lane bit pattern into a host f64.
func xaireSimdLaneToF64(ety string, bits any) float64 {
	if alEqual(ety, "f32") {
		return xaireBits32ToF64(bits)
	} else {
		return xaireBitsToF64(bits)
	}
}

// Encodes a host f64 into a raw binary32 or binary64 SIMD lane bit pattern.
func xaireSimdF64ToLane(ety string, fv float64) any {
	if alEqual(ety, "f32") {
		return xaireF64ToBits32(fv)
	} else {
		return xaireF64ToBits(fv)
	}
}

// Computes single-lane SIMD addition with binary32/binary64 float rounding or width-masked integer wrap.
func xaireSimdLaneAdd(ety string, a any, b any) any {
	if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
		fa := xaireSimdLaneToF64(ety, a)
		fb := xaireSimdLaneToF64(ety, b)
		return xaireSimdF64ToLane(
			ety,
			func() any {
				r := (fa + fb)
				if alEqual(ety, "f32") {
					return xaireRoundF32(r)
				} else {
					return r
				}
			}(),
		)
	} else {
		return xaireIntWrap((a + b), xaireTypeBits(ety))
	}
}

// Computes single-lane SIMD subtraction with binary32/binary64 float rounding or width-masked integer wrap.
func xaireSimdLaneSub(ety string, a any, b any) any {
	if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
		fa := xaireSimdLaneToF64(ety, a)
		fb := xaireSimdLaneToF64(ety, b)
		return xaireSimdF64ToLane(
			ety,
			func() any {
				r := (fa - fb)
				if alEqual(ety, "f32") {
					return xaireRoundF32(r)
				} else {
					return r
				}
			}(),
		)
	} else {
		return xaireIntWrap((a - b), xaireTypeBits(ety))
	}
}

// Computes single-lane SIMD multiplication with binary32/binary64 float rounding or width-masked integer wrap.
func xaireSimdLaneMul(ety string, a any, b any) any {
	if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
		fa := xaireSimdLaneToF64(ety, a)
		fb := xaireSimdLaneToF64(ety, b)
		return xaireSimdF64ToLane(
			ety,
			func() any {
				r := (fa * fb)
				if alEqual(ety, "f32") {
					return xaireRoundF32(r)
				} else {
					return r
				}
			}(),
		)
	} else {
		return xaireIntWrap((a * b), xaireTypeBits(ety))
	}
}

// Computes single-lane SIMD fused multiply-add using exact single-rounding FMA for floats or wrapped int math.
func xaireSimdLaneFma(ety string, a any, b any, c any) any {
	if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
		fa := xaireSimdLaneToF64(ety, a)
		fb := xaireSimdLaneToF64(ety, b)
		fc := xaireSimdLaneToF64(ety, c)
		return xaireSimdF64ToLane(
			ety,
			func() any { if alEqual(ety, "f32") { return xaireF32Fma(fa, fb, fc) }; return xaireF64Fma(fa, fb, fc) }(),
		)
	} else {
		return xaireIntWrap(((a * b) + c), xaireTypeBits(ety))
	}
}

// Computes single-lane SIMD equality mask (all-ones bitmask on equal non-NaN lanes, 0 otherwise).
func xaireSimdLaneCmpeq(ety string, a any, b any) any {
	if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
		fa := xaireSimdLaneToF64(ety, a)
		fb := xaireSimdLaneToF64(ety, b)
		eqp := ((fa == fa) && (fb == fb) && (fa == fb))
		if alTruthy(eqp) {
			if alEqual(ety, "f32") {
				return 4294967295
			} else {
				return alBigInt("18446744073709551615")
			}
		} else {
			return 0
		}
	} else if (a == b) {
		return -1
	} else {
		return 0
	}
}

// Computes single-lane SIMD signed greater-than mask (all-ones bitmask on ordered a > b, 0 otherwise).
func xaireSimdLaneCmpgt(ety string, a any, b any) any {
	if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
		fa := xaireSimdLaneToF64(ety, a)
		fb := xaireSimdLaneToF64(ety, b)
		gtp := ((fa == fa) && (fb == fb) && (fa > fb))
		if alTruthy(gtp) {
			if alEqual(ety, "f32") {
				return 4294967295
			} else {
				return alBigInt("18446744073709551615")
			}
		} else {
			return 0
		}
	} else if (a > b) {
		return -1
	} else {
		return 0
	}
}

// Computes single-lane SIMD min (`min-p = t`: a < b ? a : b) or max (`min-p = nil`: a > b ? a : b), matching SSE min/max.
func xaireSimdLaneMinmax(ety string, a any, b any, minP bool) any {
	if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
		fa := xaireSimdLaneToF64(ety, a)
		fb := xaireSimdLaneToF64(ety, b)
		takeA := alAnd(
			(fa == fa),
			func() any {
				return alAnd(
					(fb == fb),
					func() any {
						return func() any { if alTruthy(minP) { return (fa < fb) }; return (fa > fb) }()
					},
				)
			},
		)
		if alTruthy(takeA) {
			return a
		} else {
			return b
		}
	} else if alTruthy(minP) {
		if (a < b) {
			return a
		} else {
			return b
		}
	} else {
		if (a > b) {
			return a
		} else {
			return b
		}
	}
}

// Applies a binary lane op (`v.add`, `v.mul`, `v.min`, `v.max`, `v.cmpeq`, `v.cmpgt`) pairwise across two SIMD lane lists.
func xaireSimdMap2(op string, ety string, xs XaaeAnyList, ys XaaeAnyList, acc XaaeAnyList) XaaeAnyList {
	if ((xs == nil) || (ys == nil)) {
		return reverse(acc)
	} else {
		a := alHead(xs)
		b := alHead(ys)
		r := func() any {
			if alEqual(op, "v.add") {
				return xaireSimdLaneAdd(ety, a, b)
			} else if alEqual(op, "v.sub") {
				return xaireSimdLaneSub(ety, a, b)
			} else if alEqual(op, "v.mul") {
				return xaireSimdLaneMul(ety, a, b)
			} else if alEqual(op, "v.min") {
				return xaireSimdLaneMinmax(ety, a, b, true)
			} else if alEqual(op, "v.max") {
				return xaireSimdLaneMinmax(ety, a, b, nil)
			} else if alEqual(op, "v.cmpgt") {
				return xaireSimdLaneCmpgt(ety, a, b)
			} else {
				return xaireSimdLaneCmpeq(ety, a, b)
			}
		}()
		return xaireSimdMap2(op, ety, alTail(xs), alTail(ys), alCons(r, acc))
	}
}

// Lane-wise `v.div` (xs[i] / ys[i]) or `v.sqrt` (sqrt of xs[i]) over f64 bit-pattern lanes, with the host IEEE-754
// `f64/` and `f64sqrt` that scalar `l.fdiv` / `l.fsqrt` use (so every lane is bit-identical to the scalar op).
func xaireSimdFdivSqrtLoop(op string, xs XaaeAnyList, ys XaaeAnyList, acc XaaeAnyList) XaaeAnyList {
	if ((xs == nil) || (ys == nil)) {
		return reverse(acc)
	} else {
		a := xaireSimdLaneToF64("f64", alHead(xs))
		r := func() any { if alEqual(op, "v.div") { return (a / xaireSimdLaneToF64("f64", alHead(ys))) }; return f64sqrt(a) }()
		return xaireSimdFdivSqrtLoop(op, alTail(xs), alTail(ys), alCons(xaireSimdF64ToLane("f64", r), acc))
	}
}

// Applies bitwise `v.or`/`v.and`/`v.xor` lane-wise on integer or raw float bit patterns.
func xaireSimdBitLoop(op any, ety any, xs any, ys any, acc any) any {
	if ((xs == nil) || (ys == nil)) {
		return reverse(acc)
	} else {
		k := func() any {
			if alEqual(op, "v.and") {
				return 0
			} else if alEqual(op, "v.or") {
				return 1
			} else {
				return 2
			}
		}()
		r := func() any {
			if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
				return xaireU64Binop(alHead(xs), alHead(ys), k)
			} else {
				w := xaireTypeBits(ety)
				return xaireIntWrap(xaireU64Binop(xaireUwrap(alHead(xs), w), xaireUwrap(alHead(ys), w), k), w)
			}
		}()
		return xaireSimdBitLoop(op, ety, alTail(xs), alTail(ys), alCons(r, acc))
	}
}

// Widens the n low lanes for `v.widen`: f32 bit patterns to f64 bit patterns, i32 lanes (already sign-wrapped) to i64.
func xaireSimdWidenLoop(sety any, dety any, xs any, n any, acc any) any {
	if ((n <= 0) || (xs == nil)) {
		return reverse(acc)
	} else {
		return xaireSimdWidenLoop(
			sety,
			dety,
			alTail(xs),
			(n - 1),
			alCons(func() any { if alEqual(dety, "f64") { return xaireSimdF64ToLane("f64", xaireSimdLaneToF64(sety, alHead(xs))) }; return alHead(xs) }(), acc),
		)
	}
}

// Drops the first k lanes of a lane list.
func xaireSimdDrop(xs any, k any) any {
	if ((k <= 0) || (xs == nil)) {
		return xs
	} else {
		return xaireSimdDrop(alTail(xs), (k - 1))
	}
}

// Takes the first n lanes of a lane list.
func xaireSimdTake(xs any, n any, acc any) any {
	if ((n <= 0) || (xs == nil)) {
		return reverse(acc)
	} else {
		return xaireSimdTake(alTail(xs), (n - 1), alCons(alHead(xs), acc))
	}
}

// Applies `xaire-simd-lane-fma` element-wise across three SIMD lane lists for `v.fma`.
func xaireSimdMap3(ety string, xs XaaeAnyList, ys XaaeAnyList, zs XaaeAnyList, acc XaaeAnyList) XaaeAnyList {
	if ((xs == nil) || (ys == nil) || (zs == nil)) {
		return reverse(acc)
	} else {
		return xaireSimdMap3(
			ety,
			alTail(xs),
			alTail(ys),
			alTail(zs),
			alCons(xaireSimdLaneFma(ety, alHead(xs), alHead(ys), alHead(zs)), acc),
		)
	}
}

// Builds a lane list of length n filled with a single broadcast scalar value.
func xaireSimdBcastLoop[A any](n int64, v A, acc []A) []A {
	if (n <= 0) {
		return acc
	} else {
		return xaireSimdBcastLoop((n - 1), v, alCons(v, acc))
	}
}

// Loads n contiguous little-endian SIMD lanes from virtual memory (keeping float lanes as raw bits).
func xaireSimdLoadLoop(mem XaaeMemMap, addr any, ety string, eb int64, i int64, n int64, acc XaaeAnyList) XaaeAnyList {
	if (i >= n) {
		return reverse(acc)
	} else {
		raw := func() any {
			if alEqual(ety, "f64") {
				return xaireReadBytesLeLoop(mem, (addr + (i * eb)), 0, 8, 0)
			} else if alEqual(ety, "f32") {
				return xaireReadBytesLeLoop(mem, (addr + (i * eb)), 0, 4, 0)
			} else {
				return xaireUnwrapInt(xaireMemLoad(mem, (addr + (i * eb)), ety))
			}
		}()
		return xaireSimdLoadLoop(mem, addr, ety, eb, alWrap((i + 1)), n, alCons(raw, acc))
	}
}

// Stores SIMD lane values contiguously into virtual memory in little-endian element order.
func xaireSimdStoreLoop(mem XaaeMemMap, addr any, ety string, eb int64, elems XaaeAnyList, i int64) XaaeMemMap {
	if (elems == nil) {
		return mem
	} else {
		nm := func() any {
			if alEqual(ety, "f64") {
				return xaireWriteBytesLeLoop(mem, (addr + (i * eb)), alHead(elems), 0, 8)
			} else if alEqual(ety, "f32") {
				return xaireWriteBytesLeLoop(mem, (addr + (i * eb)), alHead(elems), 0, 4)
			} else {
				return xaireMemStore(mem, (addr + (i * eb)), ety, xaireMkI64(alHead(elems)))
			}
		}()
		return xaireSimdStoreLoop(nm, addr, ety, eb, alTail(elems), alWrap((i + 1)))
	}
}

// Packs the sign/MSB bit of each SIMD lane into an integer bitmask for `v.movemask`.
func xaireSimdMovemaskLoop(ety string, elems XaaeAnyList, bit any, acc any) any {
	if (elems == nil) {
		return acc
	} else {
		el := alHead(elems)
		msb := func() any {
			if alEqual(ety, "f64") {
				return (xaireUwrap(el, 64) >= xaireI64Half())
			} else if alEqual(ety, "f32") {
				return (xaireUwrap(el, 32) >= 2147483648)
			} else {
				return (xaireIntWrap(el, xaireTypeBits(ety)) < 0)
			}
		}()
		return xaireSimdMovemaskLoop(
			ety,
			alTail(elems),
			(bit * 2),
			func() any { if alTruthy(msb) { return (acc + bit) }; return acc }(),
		)
	}
}

// Verifies that a SIMD vector value matches an optional explicit `(vec ETY LANES)` type operand.
func xaireSimdVecMatchesMtyP(v0 XaaeAnyList, mty any) bool {
	return ((mty == nil) ||
		(pairp(mty) &&
			alEq(alHead(mty), alSym("vec")) &&
			alEqual(nth(1, mty), nth(1, v0)) &&
			(nth(2, mty) == xaireListLen(nth(2, v0)))))
}

// Checks whether a horizontal `v.reduce` reduction operator is valid for integer or float lanes.
func xaireSimdReduceOpOkP(rop string, isFl bool) bool {
	if (alEqual(rop, "add") || alEqual(rop, "mul") || alEqual(rop, "min") || alEqual(rop, "max")) {
		return true
	} else if (alEqual(rop, "and") || alEqual(rop, "or") || alEqual(rop, "xor")) {
		return (!alTruthy(isFl))
	} else {
		return nil
	}
}

// Horizontally reduces SIMD lanes via add, mul, min, max, and, or, or xor for `v.reduce`.
// Float add/mul accumulate in f64 (one final f32 rounding in the caller), and float min/max propagate NaN from any lane.
func xaireSimdReduceLoop(rop string, ety string, elems XaaeAnyList, acc any) any {
	if (elems == nil) {
		return acc
	} else {
		raw := alHead(elems)
		isFl := (alEqual(ety, "f64") || alEqual(ety, "f32"))
		x := func() any { if alTruthy(isFl) { return xaireSimdLaneToF64(ety, raw) }; return raw }()
		nxt := func() any {
			if alEqual(rop, "mul") {
				if alTruthy(isFl) {
					return (acc * x)
				} else {
					return xaireIntWrap((acc * x), xaireTypeBits(ety))
				}
			} else if alEqual(rop, "min") {
				if alTruthy(isFl) {
					if (!(acc == acc)) {
						return acc
					} else if (!(x == x)) {
						return x
					} else if (x < acc) {
						return x
					} else {
						return acc
					}
				} else if (x < acc) {
					return x
				} else {
					return acc
				}
			} else if alEqual(rop, "max") {
				if alTruthy(isFl) {
					if (!(acc == acc)) {
						return acc
					} else if (!(x == x)) {
						return x
					} else if (x > acc) {
						return x
					} else {
						return acc
					}
				} else if (x > acc) {
					return x
				} else {
					return acc
				}
			} else if alEqual(rop, "and") {
				return xaireIntWrap(xaireU64And(acc, x), xaireTypeBits(ety))
			} else if alEqual(rop, "or") {
				return xaireIntWrap(xaireU64Or(acc, x), xaireTypeBits(ety))
			} else if alEqual(rop, "xor") {
				return xaireIntWrap(xaireU64Xor(acc, x), xaireTypeBits(ety))
			} else {
				if alTruthy(isFl) {
					return (acc + x)
				} else {
					return xaireIntWrap((acc + x), xaireTypeBits(ety))
				}
			}
		}()
		return xaireSimdReduceLoop(rop, ety, alTail(elems), nxt)
	}
}

// Models baseline x86-64 ISA capabilities reported by `l.cpu.has` (avx2, fma, the vectorizer's `avx2-fma` select, sse2,
// sse4.2, lzcnt, tzcnt, popcnt, bmi1/2).
func xaireCpuHasP(feat string) bool {
	f := stringDowncase(feat)
	return (alEqual(f, "avx2") ||
		alEqual(f, "fma") ||
		alEqual(f, "avx2-fma") ||
		alEqual(f, "sse2") ||
		alEqual(f, "sse4.2") ||
		alEqual(f, "lzcnt") ||
		alEqual(f, "tzcnt") ||
		alEqual(f, "popcnt") ||
		alEqual(f, "bmi1") ||
		alEqual(f, "bmi2"))
}

// Separates an optional leading `imm-type` operand from the remaining instruction operands.
func xaireExtractMtyAndRest(args XaaeAnyList, defaultTy any) struct{ Head any; Tail XaaeAnyList } {
	if (pairp(args) && alEq(alHead(alHead(args)), alSym("imm-type"))) {
		return struct{ Head any; Tail XaaeAnyList }{Head: nth(1, alHead(args)), Tail: alTail(args)}
	} else {
		return struct{ Head any; Tail XaaeAnyList }{Head: defaultTy, Tail: args}
	}
}

// Performs width- and representation-exact equality comparison for atomic `l.cas` (bitwise for floats, width-masked for ints).
func xaireCasEqP(mty any, cur any, expv any) bool {
	if alEqual(mty, "val") {
		if (alTruthy(xaireTagHeadP(cur, alSym("xaire-href"))) &&
			alTruthy(xaireTagHeadP(expv, alSym("xaire-href")))) {
			return ((nth(1, cur) == nth(1, expv)) && (nth(2, cur) == nth(2, expv)))
		} else {
			return alEq(cur, expv)
		}
	} else if alEqual(mty, "f64") {
		fc := xaireUnwrapF64(cur)
		fe := xaireUnwrapF64(expv)
		return (f64p(fc) && f64p(fe) && (xaireF64ToBits(fc) == xaireF64ToBits(fe)))
	} else if alEqual(mty, "f32") {
		fc := xaireUnwrapF64(cur)
		fe := xaireUnwrapF64(expv)
		return (f64p(fc) && f64p(fe) && (xaireF64ToBits32(fc) == xaireF64ToBits32(fe)))
	} else if alEqual(mty, "b1") {
		return alEqual(xaireB1TrueP(cur), xaireB1TrueP(expv))
	} else {
		w := xaireTypeBits(mty)
		ic := xaireUnwrapInt(cur)
		ie := xaireUnwrapInt(expv)
		return (numberp(ic) && numberp(ie) && (xaireUwrap(ic, w) == xaireUwrap(ie, w)))
	}
}

// Binds instruction result values `rvals` to `dsts`, checks facts, and advances the interpreter PC by 1.
// local
func xaireFinishVals(st XaaeState, dsts XaaeAnyList, rvals XaaeAnyList, facts XaaeAnyList) any {
	fn := xaireStFn(st)
	return xaireOkStar(
		(nenv(
			xaireBindDstsLoop(
				dsts,
				rvals,
				xaireStEnv(st),
				facts,
				xaireStChkf(st),
				xaireStDgen(st),
				xaireStMem(st),
				alAt(fn, 1),
			),
		))(),
		alValues(true, xaireStWithPc(st, fn, xaireStBlk(st), alWrap((xaireStPc(st) + 1)), nenv)),
	)
}

// Binds a single instruction result value `res` to `dsts`, checks facts, and advances the interpreter PC by 1.
// local
func xaireFinish1(st XaaeState, dsts XaaeAnyList, res any, facts XaaeAnyList) any {
	return xaireFinishVals(st, dsts, []any{res}, facts)
}

// Binds instruction results against updated memory `nm` and commits the new memory/heap/TC/fuel state.
// local
func xaireFinishMem(st XaaeState, dsts XaaeAnyList, rvals XaaeAnyList, facts XaaeAnyList, agen XaaeIntMap, nm XaaeMemMap, hp int64, tc XaaeMemMap, fcost int64, asize XaaeIntMap) any {
	fn := xaireStFn(st)
	return xaireOkStar(
		(nenv(
			xaireBindDstsLoop(
				dsts,
				rvals,
				xaireStEnv(st),
				facts,
				xaireStChkf(st),
				xaireStDgen(st),
				nm,
				alAt(fn, 1),
			),
		))(),
		alValues(true, xaireStWithMem(st, alWrap((xaireStPc(st) + 1)), nenv, agen, nm, hp, tc, fcost, asize)),
	)
}

// Resolves a base pointer and byte offset into a live effective address, optionally enforcing atomic alignment `align-w`.
// local
func xaireResolveMemAddr(baseV any, offV any, op string, dgen XaaeGenSet, agen XaaeIntMap, alignW any) any {
	return xaireOkStar(
		(baddr(xaireBaseAddr(baseV, dgen, agen)))(
			off(xaireReqInt(offV, op)),
			eff(xaireCheckAddrLive((baddr + off), dgen, agen)),
		),
		func() any { if (alTruthy(alignW) && (!(alMod(eff, alignW) == 0))) { return xaireTrap("bounds", alCat(op, ": unaligned atomic access")) }; return alValues(true, eff) }(),
	)
}

// Binds the operands, destination type and interpreter state fields shared by the AIR-L memory
// handlers `xaire-eval-l-mem` and `xaire-eval-l-mem-atomic` (expects `inst` and `st` in scope).
// macro
func xaireWithLmemCtx(body ...any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("op"), alList(alSym("nth"), 2, alSym("inst"))), alList(alSym("args"), alList(alSym("nth"), 3, alSym("inst"))), alList(alSym("dsts"), alList(alSym("nth"), 1, alSym("inst"))), alList(alSym("facts"), alList(alSym("nth"), 4, alSym("inst"))), alList(alSym("d0ty"), alList(alSym("if"), alList(alSym("pairp"), alSym("dsts")), alList(alSym("nth"), 1, alList(alSym("car"), alSym("dsts"))), "i64")), alList(alSym("fn"), alList(alSym("xaire-st-fn"), alSym("st"))), alList(alSym("pc"), alList(alSym("xaire-st-pc"), alSym("st"))), alList(alSym("env"), alList(alSym("xaire-st-env"), alSym("st"))), alList(alSym("vt"), alList(alSym("at"), alSym("fn"), 6)), alList(alSym("dgen"), alList(alSym("xaire-st-dgen"), alSym("st"))), alList(alSym("agen"), alList(alSym("xaire-st-agen"), alSym("st"))), alList(alSym("asize"), alList(alSym("xaire-st-asize"), alSym("st"))), alList(alSym("mem"), alList(alSym("xaire-st-mem"), alSym("st"))), alList(alSym("hp"), alList(alSym("xaire-st-hp"), alSym("st"))), alList(alSym("tc"), alList(alSym("xaire-st-tc"), alSym("st"))), alList(alSym("mdata"), alList(alSym("xaire-st-data"), alSym("st")))), alUnquoteSplice(body)))
}

// Executes AIR-L heap allocation, tagging, `l.addr` and plain/atomic loads and stores (incl. indexed),
// delegating atomics, memcpy/memset and TC slot ops to `xaire-eval-l-mem-atomic`.
func xaireEvalLMem(inst XaaeAnyList, st XaaeState) any {
	return xaireWithLmemCtx(
		func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case "l.alloc", "l.alloc.fill":
				need := func() any { if alEqual(op, "l.alloc.fill") { return 3 }; return 2 }()
				if (xaireListLen(args) < need) {
					return xaireTrap("arity", alCat(op, " missing args"))
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(args, env, mdata, vt)))(
							sz(xaireReqInt(nth(0, vals), op)),
							hdr(xaireReqInt(nth(1, vals), op)),
						),
						func() any {
							if (sz < 0) {
								return xaireTrap("bounds", "l.alloc negative size")
							} else {
								asz := func() any {
									a := (alDiv((sz + 7), 8) * 8)
									if (a < 8) {
										return 8
									} else {
										return a
									}
								}()
								fcost := func() any { if alEqual(op, "l.alloc.fill") { return (1 + alDiv(asz, 8)) }; return 1 }()
								if ((xaireStFuel(st) - fcost) < 0) {
									return xaireTrap("fuel", alCat(op, " fuel limit exhausted"))
								} else {
									base := hp
									m1 := xaireMemStore(mem, base, "i64", xaireMkI64(hdr))
									m2 := func() any { if alEqual(op, "l.alloc.fill") { return xaireAllocFillLoop(m1, base, 8, asz, nth(2, vals)) }; return m1 }()
									agen1 := func() any { if (xaireStAstk(st) == nil) { return agen }; return xaireRecordAllocGen(agen, base, 0, asz, alHead(alHead(xaireStAstk(st)))) }()
									return xaireFinishMem(
										st,
										dsts,
										[]any{xaireMkPtr(base)},
										facts,
										agen1,
										m2,
										(hp + asz),
										tc,
										fcost,
										alPut(asize, base, asz),
									)
								}
							}
						}(),
					)
				}
			case "l.tag":
				return xaireReqMinArity(
					2,
					"l.tag",
					args,
					xaireOkStar(
						(vals(xaireEvalOps(args, env, mdata, vt)))(addr(xaireBaseAddr(nth(0, vals), dgen, agen))),
						func() any {
							tg := xaireUnwrapInt(nth(1, vals))
							if ((tg == nil) || (tg < 0) || (tg > 7)) {
								return xaireTrap("bounds", "l.tag invalid tag")
							} else {
								return xaireFinish1(st, dsts, xaireMkHref(addr, tg), facts)
							}
						}(),
					),
				)
			case "l.addr":
				return xaireReqMinArity(
					1,
					"l.addr",
					args,
					xaireOkStar(
						(vals(xaireEvalOps(args, env, mdata, vt)))(dv(xaireDeref(nth(0, vals), dgen))),
						func() any {
							addr := func() any {
								if alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) {
									return nth(1, dv)
								} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-ptr"))) {
									p := nth(1, dv)
									return (p - alMod(p, 8))
								} else if (dv == nil) {
									return 0
								} else if alTruthy(xaireFixnumP(dv)) {
									return xaireUwrap((dv * 8), 64)
								} else {
									return 0
								}
							}()
							return xaireFinish1(st, dsts, xaireMkPtr(addr), facts)
						}(),
					),
				)
			case "l.load", "l.load.imm", "l.load.vol", "l.load.acq", "l.load.sc":
				mr := xaireExtractMtyAndRest(args, d0ty)
				mty := alHead(mr)
				rem := alTail(mr)
				if (xaireListLen(rem) < 2) {
					return xaireTrap("arity", alCat(op, " expects base and off"))
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(off(xaireReqInt(nth(1, vals), op))),
						func() any {
							okh, hres := xaireHostLoadShortcut(op, mty, nth(0, vals), off, dgen)
							if alEq(okh, alSym("err")) {
								return alValues(nil, hres)
							} else if (!(okh == nil)) {
								return xaireFinish1(st, dsts, hres, facts)
							} else {
								isAtom := (alEqual(op, "l.load.acq") || alEqual(op, "l.load.sc"))
								return xaireOkStar(
									(baddr(xaireBaseAddr(nth(0, vals), dgen, agen)))(eff(xaireCheckAddrLive((baddr + off), dgen, agen))),
									func() any { if (alTruthy(isAtom) && (!(alMod(eff, xaireTypeBytes(mty)) == 0))) { return xaireTrap("bounds", alCat(op, ": unaligned atomic access")) }; return xaireFinish1(st, dsts, xaireMemLoad(mem, eff, mty), facts) }(),
								)
							}
						}(),
					)
				}
			case "l.store", "l.store.vol", "l.store.rel", "l.store.sc", "l.store.wb":
				mr := xaireExtractMtyAndRest(
					args,
					func() any { if alEqual(op, "l.store.wb") { return "val" }; return nil }(),
				)
				mty0 := alHead(mr)
				rem := alTail(mr)
				if (xaireListLen(rem) < 3) {
					return xaireTrap("arity", alCat(op, " expects base, off, val"))
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(),
						func() any {
							mty := func() any { if (mty0 == nil) { return xaireOpValType(nth(2, rem), vt) }; return mty0 }()
							alignW := func() any { if (alEqual(op, "l.store.rel") || alEqual(op, "l.store.sc")) { return xaireTypeBytes(mty) }; return nil }()
							return xaireOkStar(
								(eff(xaireResolveMemAddr(nth(0, vals), nth(1, vals), op, dgen, agen, alignW)))(nm(xaireMemStoreSafe(mem, eff, mty, nth(2, vals), op))),
								alValues(true, xaireStWithMem(st, alWrap((pc + 1)), env, agen, nm, hp, tc, 1, asize)),
							)
						}(),
					)
				}
			case "l.loadx":
				mr := xaireExtractMtyAndRest(args, d0ty)
				mty := alHead(mr)
				rem := alTail(mr)
				if (xaireListLen(rem) < 2) {
					return xaireTrap("arity", "l.loadx expects base and idx")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(idx(xaireReqInt(nth(1, vals), op))),
						func() any {
							scale := func() any { if (xaireListLen(vals) >= 3) { return xaireUnwrapInt(nth(2, vals)) }; return 8 }()
							disp := func() any { if (xaireListLen(vals) >= 4) { return xaireUnwrapInt(nth(3, vals)) }; return 0 }()
							if ((scale == nil) || (disp == nil)) {
								return xaireTrap("type", "l.loadx scale/disp must be integer")
							} else {
								okh, hres := xaireHostLoadxShortcut(nth(0, vals), idx, scale, disp, mty, dgen)
								if alEq(okh, alSym("err")) {
									return alValues(nil, hres)
								} else if (!(okh == nil)) {
									return xaireFinish1(st, dsts, hres, facts)
								} else {
									return xaireOkStar(
										(baddr(xaireBaseAddr(nth(0, vals), dgen, agen)))(eff(xaireCheckAddrLive((baddr + ((idx * scale) + disp)), dgen, agen))),
										xaireFinish1(st, dsts, xaireMemLoad(mem, eff, mty), facts),
									)
								}
							}
						}(),
					)
				}
			case "l.storex":
				mr := xaireExtractMtyAndRest(args, nil)
				mty0 := alHead(mr)
				rem := alTail(mr)
				if (xaireListLen(rem) < 3) {
					return xaireTrap("arity", "l.storex expects base, idx, val")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(
							baddr(xaireBaseAddr(nth(0, vals), dgen, agen)),
							idx(xaireReqInt(nth(1, vals), op)),
						),
						func() any {
							nvals := xaireListLen(vals)
							scale := func() any { if (nvals >= 4) { return xaireUnwrapInt(nth(2, vals)) }; return 8 }()
							disp := func() any { if (nvals >= 5) { return xaireUnwrapInt(nth(3, vals)) }; return 0 }()
							sval := alHead(reverse(vals))
							mty := func() any { if (mty0 == nil) { return xaireOpValType(alHead(reverse(rem)), vt) }; return mty0 }()
							if ((scale == nil) || (disp == nil)) {
								return xaireTrap("type", "l.storex scale/disp must be integer")
							} else {
								return xaireOkStar(
									(eff(xaireCheckAddrLive((baddr + ((idx * scale) + disp)), dgen, agen)))(nm(xaireMemStoreSafe(mem, eff, mty, sval, op))),
									alValues(true, xaireStWithMem(st, alWrap((pc + 1)), env, agen, nm, hp, tc, 1, asize)),
								)
							}
						}(),
					)
				}
			default:
				return xaireEvalLMemAtomic(inst, st)
			}
		}(),
	)
}

// Executes AIR-L atomics (`l.cas`, `l.xchg`, `l.xadd`), fuel-charged `l.memcpy`/`l.memset`,
// and TC slot `l.tc.load`/`l.tc.store`, trapping on any other memory op.
// local
func xaireEvalLMemAtomic(inst XaaeAnyList, st XaaeState) any {
	return xaireWithLmemCtx(
		func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case "l.cas":
				mr := xaireExtractMtyAndRest(args, d0ty)
				mty := alHead(mr)
				rem := alTail(mr)
				if (xaireListLen(rem) < 4) {
					return xaireTrap("arity", "l.cas expects base, off, old, new")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(eff(xaireResolveMemAddr(nth(0, vals), nth(1, vals), op, dgen, agen, xaireTypeBytes(mty)))),
						func() any {
							cur := xaireMemLoad(mem, eff, mty)
							eqp := xaireCasEqP(mty, cur, nth(2, vals))
							return xaireOkStar(
								(nm(func() any { if alTruthy(eqp) { return xaireMemStoreSafe(mem, eff, mty, nth(3, vals), op) }; return alValues(true, mem) }()))(),
								func() any {
									res := func() any { if (xaireListLen(dsts) == 2) { return []any{cur, xaireMkB1(eqp)} }; return []any{cur} }()
									return xaireFinishMem(st, dsts, res, facts, agen, nm, hp, tc, 1, asize)
								}(),
							)
						}(),
					)
				}
			case "l.xchg", "l.xadd":
				mr := xaireExtractMtyAndRest(args, d0ty)
				mty := alHead(mr)
				rem := alTail(mr)
				if (xaireListLen(rem) < 3) {
					return xaireTrap("arity", alCat(op, " expects base, off, val"))
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(eff(xaireResolveMemAddr(nth(0, vals), nth(1, vals), op, dgen, agen, xaireTypeBytes(mty)))),
						func() any {
							cur := xaireMemLoad(mem, eff, mty)
							arg := nth(2, vals)
							return xaireOkStar(
								(newv(
									func() any {
										if alEqual(op, "l.xchg") {
											return alValues(true, arg)
										} else {
											return xaireOkStar(
												(ia(xaireReqInt(arg, op)))(),
												func() any {
													ic := xaireUnwrapInt(cur)
													return alValues(true, xaireMkIntTyped((func() any { if numberp(ic) { return ic }; return 0 }() + ia), mty))
												}(),
											)
										}
									}(),
								))(nm(xaireMemStoreSafe(mem, eff, mty, newv, op))),
								xaireFinishMem(st, dsts, []any{cur}, facts, agen, nm, hp, tc, 1, asize),
							)
						}(),
					)
				}
			case "l.memcpy", "l.memset":
				return xaireReqMinArity(
					3,
					op,
					args,
					xaireOkStar(
						(vals(xaireEvalOps(args, env, mdata, vt)))(
							daddr(xaireBaseAddr(nth(0, vals), dgen, agen)),
							arg1(func() any { if alEqual(op, "l.memcpy") { return xaireBaseAddr(nth(1, vals), dgen, agen) }; return xaireReqInt(nth(1, vals), op) }()),
							n(xaireReqInt(nth(2, vals), op)),
						),
						func() any {
							if (n < 0) {
								return xaireTrap("bounds", alCat(op, " negative length"))
							} else if ((xaireStFuel(st) - (1 + n)) < 0) {
								return xaireTrap("fuel", alCat(op, " fuel limit exhausted"))
							} else {
								nm := func() any { if alEqual(op, "l.memcpy") { return xaireMemcpy(mem, daddr, arg1, n) }; return xaireMemsetLoop(mem, daddr, arg1, 0, n) }()
								return alValues(true, xaireStWithMem(st, alWrap((pc + 1)), env, agen, nm, hp, tc, (1 + n), asize))
							}
						}(),
					),
				)
			case "l.tc.load":
				mr := xaireExtractMtyAndRest(args, d0ty)
				mty := alHead(mr)
				rem := alTail(mr)
				nrem := xaireListLen(rem)
				sname := func() any { if (pairp(rem) && pairp(alHead(rem))) { return nth(1, alHead(rem)) }; return "" }()
				sinfo := xaireTcSlotInfo(sname)
				qw := xaireTcSlotQwords(sname)
				if (sinfo == nil) {
					return xaireTrap("user", alCat("unknown TC slot: ", sname))
				} else if ((!(nrem == 1)) && (!(nrem == 2))) {
					return xaireTrap("arity", "l.tc.load expects slot [idx]")
				} else {
					return xaireOkStar(
						(ivals(xaireEvalOps(alTail(rem), env, mdata, vt)))(idx(func() any { if pairp(ivals) { return xaireReqInt(alHead(ivals), op) }; return alValues(true, 0) }())),
						func() any {
							if (pairp(ivals) && ((idx < 0) || (idx >= qw))) {
								return xaireTrap("bounds", alCat("l.tc.load index out of bounds for ", sname))
							} else {
								rawV := alGet(tc, (nth(0, sinfo) + (idx * 8)))
								res := func() any {
									if (!(rawV == nil)) {
										return rawV
									} else if alTruthy(nth(1, sinfo)) {
										return nil
									} else if alEqual(mty, "val") {
										return nil
									} else if alEqual(mty, "ptr") {
										return xaireMkPtr(0)
									} else if alEqual(mty, "f64") {
										return xaireMkF64(f64_2(0))
									} else {
										return xaireMkI64(0)
									}
								}()
								return xaireFinish1(st, dsts, res, facts)
							}
						}(),
					)
				}
			case "l.tc.store":
				mr := xaireExtractMtyAndRest(args, nil)
				rem := alTail(mr)
				sname := func() any { if (pairp(rem) && pairp(alHead(rem))) { return nth(1, alHead(rem)) }; return "" }()
				sinfo := xaireTcSlotInfo(sname)
				qw := xaireTcSlotQwords(sname)
				if (sinfo == nil) {
					return xaireTrap("user", alCat("unknown TC slot: ", sname))
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(alTail(rem), env, mdata, vt)))(),
						func() any {
							nvals := xaireListLen(vals)
							if ((nvals < 1) || (nvals > 2)) {
								return xaireTrap("arity", "l.tc.store expects slot [idx] val")
							} else {
								return xaireOkStar(
									(idx(func() any { if (nvals == 2) { return xaireReqInt(nth(0, vals), op) }; return alValues(true, 0) }()))(),
									func() any {
										if ((nvals == 2) && ((idx < 0) || (idx >= qw))) {
											return xaireTrap("bounds", alCat("l.tc.store index out of bounds for ", sname))
										} else {
											sv := func() any { if (nvals == 2) { return nth(1, vals) }; return nth(0, vals) }()
											ntc := alPut(tc, (nth(0, sinfo) + (idx * 8)), sv)
											return alValues(true, xaireStWithMem(st, alWrap((pc + 1)), env, agen, mem, hp, ntc, 1, asize))
										}
									}(),
								)
							}
						}(),
					)
				}
			default:
				return xaireTrap("user", alCat("unhandled mem op ", op))
			}
		}(),
	)
}

// Initializes payload slots (from offset 8 to limit) of an `l.alloc.fill` allocation with a repeated fill value.
func xaireAllocFillLoop(mem XaaeMemMap, base any, off any, limit any, v any) XaaeMemMap {
	if (off >= limit) {
		return mem
	} else {
		return xaireAllocFillLoop(xaireMemStore(mem, (base + off), "val", v), base, (off + 8), limit, v)
	}
}

// Binds the operands, destination type and interpreter state fields shared by the AIR-L SIMD
// handlers `xaire-eval-simd` and `xaire-eval-simd-lanes` (expects `inst` and `st` in scope).
// macro
func xaireWithSimdCtx(body ...any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("op"), alList(alSym("nth"), 2, alSym("inst"))), alList(alSym("args"), alList(alSym("nth"), 3, alSym("inst"))), alList(alSym("dsts"), alList(alSym("nth"), 1, alSym("inst"))), alList(alSym("facts"), alList(alSym("nth"), 4, alSym("inst"))), alList(alSym("d0ty"), alList(alSym("if"), alList(alSym("pairp"), alSym("dsts")), alList(alSym("nth"), 1, alList(alSym("car"), alSym("dsts"))), nil)), alList(alSym("fn"), alList(alSym("xaire-st-fn"), alSym("st"))), alList(alSym("blk"), alList(alSym("xaire-st-blk"), alSym("st"))), alList(alSym("pc"), alList(alSym("xaire-st-pc"), alSym("st"))), alList(alSym("env"), alList(alSym("xaire-st-env"), alSym("st"))), alList(alSym("vt"), alList(alSym("at"), alSym("fn"), 6)), alList(alSym("dgen"), alList(alSym("xaire-st-dgen"), alSym("st"))), alList(alSym("agen"), alList(alSym("xaire-st-agen"), alSym("st"))), alList(alSym("mem"), alList(alSym("xaire-st-mem"), alSym("st"))), alList(alSym("mdata"), alList(alSym("xaire-st-data"), alSym("st")))), alUnquoteSplice(body)))
}

// Sum a group of signed products exactly so the caller can wrap once at the specified output width.
// local
func xaireSdotSum(xs any, ys any, count any, acc any) any {
	if (count == 0) {
		return acc
	} else {
		return xaireSdotSum(alTail(xs), alTail(ys), alWrap((count - 1)), (acc + (alHead(xs) * alHead(ys))))
	}
}

// Walk the disjoint groups and accumulate modulo 2^32 in each output lane.
// local
func xaireSdotLanes(cs any, xs any, ys any, count any, out any) any {
	if (cs == nil) {
		return reverse(out)
	} else {
		return xaireSdotLanes(
			alTail(cs),
			xaireSimdDrop(xs, count),
			xaireSimdDrop(ys, count),
			count,
			alCons(xaireIntWrap(xaireSdotSum(xs, ys, count, alHead(cs)), 32), out),
		)
	}
}

// Check operand lane kinds and widths before interpreting the signed-dot groups.
// local
func xaireSdot(cs any, xs any, ys any) (any, any) {
	ety := nth(1, xs)
	count := func() any {
		if alEqual(ety, "i8") {
			return 4
		} else if alEqual(ety, "i16") {
			return 2
		} else {
			return 0
		}
	}()
	if ((count > 0) &&
		alTruthy(xaireTagHeadP(cs, alSym("xaire-vec"))) &&
		alTruthy(xaireTagHeadP(xs, alSym("xaire-vec"))) &&
		alTruthy(xaireTagHeadP(ys, alSym("xaire-vec"))) &&
		alEqual(nth(1, cs), "i32") &&
		alEqual(nth(1, ys), ety) &&
		(xaireListLen(nth(2, cs)) == 4) &&
		(xaireListLen(nth(2, xs)) == alWrap((count * 4))) &&
		(xaireListLen(nth(2, ys)) == alWrap((count * 4)))) {
		return true, xaireMkVec("i32", xaireSdotLanes(nth(2, cs), nth(2, xs), nth(2, ys), count, nil))
	} else {
		return xaireTrap("type", "v.sdot expects i32x4 and matching i8x16 or i16x8 operands")
	}
}

// Convert raw lane bits directly so host float conversion cannot alter a NaN payload.
// local
func xaireF16Lanes(widen bool, xs []any, n int64, out []any) []any {
	if (n == 0) {
		return reverse(out)
	} else {
		bits := func() any { if alTruthy(widen) { return xaireF16WidenBits(alHead(xs)) }; return xaireIntWrap(xaireF16NarrowBits(alHead(xs)), 16) }()
		return xaireF16Lanes(widen, alTail(xs), alWrap((n - 1)), alCons(bits, out))
	}
}

// Interpret both vector conversion shapes and reject invalid half selectors or lane types.
// local
func xaireEvalVF16(op string, args XaaeAnyList, env any, mdata any, vt any) any {
	return xaireReqMinArity(
		2,
		op,
		args,
		xaireOkStar(
			(xs(xaireEvalOps(args, env, mdata, vt)))(),
			func() any {
				lo := nth(0, xs)
				hi := nth(1, xs)
				if alEqual(op, "v.f16.widen") {
					return xaireOkStar(
						(half(xaireReqInt(hi, op)))(),
						func() any {
							if (alTruthy(xaireTagHeadP(lo, alSym("xaire-vec"))) &&
								alTruthy(xaireSimdVecMatchesMtyP(lo, []any{alSym("vec"), "i16", 8})) &&
								((half == 0) || (half == 1))) {
								return alValues(true, xaireMkVec("f32", xaireF16Lanes(true, xaireSimdDrop(nth(2, lo), (half * 4)), 4, nil)))
							} else {
								return xaireTrap("type", "v.f16.widen expects i16x8 and a half selector (0 or 1)")
							}
						}(),
					)
				} else if (alTruthy(xaireTagHeadP(lo, alSym("xaire-vec"))) &&
					alTruthy(xaireTagHeadP(hi, alSym("xaire-vec"))) &&
					alTruthy(xaireSimdVecMatchesMtyP(lo, []any{alSym("vec"), "f32", 4})) &&
					alTruthy(xaireSimdVecMatchesMtyP(hi, []any{alSym("vec"), "f32", 4}))) {
					return alValues(true, xaireMkVec("i16", xaireF16Lanes(nil, append(nth(2, lo), nth(2, hi)), 8, nil)))
				} else {
					return xaireTrap("type", "v.f16.narrow expects two f32x4 vectors")
				}
			}(),
		),
	)
}

// Executes AIR-L SIMD memory, elementwise, fused and dot operations, delegating lane operations to
// `xaire-eval-simd-lanes`.
func xaireEvalSimd(inst XaaeAnyList, st XaaeState) any {
	return xaireWithSimdCtx(
		func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case "v.load":
				mr := xaireExtractMtyAndRest(args, d0ty)
				vty := alHead(mr)
				rem := alTail(mr)
				if ((!(pairp(vty) && alEq(alHead(vty), alSym("vec")))) || (xaireListLen(rem) < 2)) {
					return xaireTrap("type", "v.load invalid vector type or args")
				} else {
					ety := nth(1, vty)
					lanes := nth(2, vty)
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(eff(xaireResolveMemAddr(nth(0, vals), nth(1, vals), op, dgen, agen, nil))),
						xaireFinish1(
							st,
							dsts,
							xaireMkVec(ety, xaireSimdLoadLoop(mem, eff, ety, xaireTypeBytes(ety), 0, lanes, nil)),
							facts,
						),
					)
				}
			case "v.store":
				mr := xaireExtractMtyAndRest(args, nil)
				rem := alTail(mr)
				if (xaireListLen(rem) < 3) {
					return xaireTrap("arity", "v.store expects base, off, vec")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(),
						func() any {
							vv := nth(2, vals)
							if (!(alTruthy(xaireTagHeadP(vv, alSym("xaire-vec"))))) {
								return xaireTrap("type", "v.store expects vector value")
							} else {
								return xaireOkStar(
									(eff(xaireResolveMemAddr(nth(0, vals), nth(1, vals), op, dgen, agen, nil)))(),
									func() any {
										ety := nth(1, vv)
										nm := xaireSimdStoreLoop(mem, eff, ety, xaireTypeBytes(ety), nth(2, vv), 0)
										return alValues(true, xaireStWithMem(
											st,
											alWrap((pc + 1)),
											env,
											agen,
											nm,
											alVecRef(st, 11),
											alVecRef(st, 12),
											1,
											alVecRef(st, 20),
										))
									}(),
								)
							}
						}(),
					)
				}
			case "v.broadcast":
				mr := xaireExtractMtyAndRest(args, d0ty)
				vty := alHead(mr)
				rem := alTail(mr)
				if ((!(pairp(vty) && alEq(alHead(vty), alSym("vec")))) || (xaireListLen(rem) < 1)) {
					return xaireTrap("type", "v.broadcast invalid vector type or args")
				} else {
					ety := nth(1, vty)
					lanes := nth(2, vty)
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(
							sv(
								func() any {
									if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
										return xaireOkStar(
											(fv(xaireReqF64(nth(0, vals), op)))(),
											alValues(true, xaireSimdF64ToLane(
												ety,
												func() any { if alEqual(ety, "f32") { return xaireRoundF32(fv) }; return fv }(),
											)),
										)
									} else {
										return xaireOkStar(
											(iv(xaireReqInt(nth(0, vals), op)))(),
											alValues(true, xaireIntWrap(iv, xaireTypeBits(ety))),
										)
									}
								}(),
							),
						),
						xaireFinish1(st, dsts, xaireMkVec(ety, xaireSimdBcastLoop(lanes, sv, nil)), facts),
					)
				}
			case "v.add", "v.sub", "v.mul", "v.min", "v.max", "v.cmpeq", "v.cmpgt", "v.or", "v.and", "v.xor":
				if (xaireListLen(args) < 2) {
					return xaireTrap("arity", alCat(op, " expects 2 vectors"))
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(args, env, mdata, vt)))(),
						func() any {
							v0 := nth(0, vals)
							v1 := nth(1, vals)
							if ((!(alTruthy(xaireTagHeadP(v0, alSym("xaire-vec"))))) ||
								(!(alTruthy(xaireTagHeadP(v1, alSym("xaire-vec"))))) ||
								(!(alEqual(nth(1, v0), nth(1, v1)))) ||
								(!(xaireListLen(nth(2, v0)) == xaireListLen(nth(2, v1))))) {
								return xaireTrap("type", alCat(op, " expects matching xaire-vec operands"))
							} else {
								ety := nth(1, v0)
								lanes := func() any { if (alEqual(op, "v.or") || alEqual(op, "v.and") || alEqual(op, "v.xor")) { return xaireSimdBitLoop(op, ety, nth(2, v0), nth(2, v1), nil) }; return xaireSimdMap2(op, ety, nth(2, v0), nth(2, v1), nil) }()
								return xaireFinish1(st, dsts, xaireMkVec(ety, lanes), facts)
							}
						}(),
					)
				}
			case "v.sdot":
				return xaireOkStar(
					(vs(xaireEvalOps(args, env, mdata, vt)))(v(xaireSdot(nth(0, vs), nth(1, vs), nth(2, vs)))),
					xaireFinish1(st, dsts, v, facts),
				)
			case "v.fma":
				if (xaireListLen(args) < 3) {
					return xaireTrap("arity", "v.fma expects 3 vectors")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(args, env, mdata, vt)))(),
						func() any {
							v0 := nth(0, vals)
							v1 := nth(1, vals)
							v2 := nth(2, vals)
							if ((!(alTruthy(xaireTagHeadP(v0, alSym("xaire-vec"))))) ||
								(!(alTruthy(xaireTagHeadP(v1, alSym("xaire-vec"))))) ||
								(!(alTruthy(xaireTagHeadP(v2, alSym("xaire-vec"))))) ||
								(!(alEqual(nth(1, v0), nth(1, v1)))) ||
								(!(alEqual(nth(1, v0), nth(1, v2)))) ||
								(!(xaireListLen(nth(2, v0)) == xaireListLen(nth(2, v1)))) ||
								(!(xaireListLen(nth(2, v0)) == xaireListLen(nth(2, v2))))) {
								return xaireTrap("type", "v.fma expects matching xaire-vec operands")
							} else {
								ety := nth(1, v0)
								return xaireFinish1(
									st,
									dsts,
									xaireMkVec(ety, xaireSimdMap3(ety, nth(2, v0), nth(2, v1), nth(2, v2), nil)),
									facts,
								)
							}
						}(),
					)
				}
			case "v.movemask":
				hasTy := (pairp(args) && alEq(alHead(alHead(args)), alSym("imm-type")))
				mty := func() any { if alTruthy(hasTy) { return nth(1, alHead(args)) }; return nil }()
				rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
				if (!(xaireListLen(rem) == 1)) {
					return xaireTrap("arity", "v.movemask expects exactly 1 vector")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(),
						func() any {
							v0 := nth(0, vals)
							if (!(alTruthy(xaireTagHeadP(v0, alSym("xaire-vec"))))) {
								return xaireTrap("type", "v.movemask expects xaire-vec")
							} else if (!(alTruthy(xaireSimdVecMatchesMtyP(v0, mty)))) {
								return xaireTrap("type", "v.movemask operand mismatches imm-type")
							} else {
								return xaireFinish1(st, dsts, xaireMkI64(xaireSimdMovemaskLoop(nth(1, v0), nth(2, v0), 1, 0)), facts)
							}
						}(),
					)
				}
			default:
				return xaireEvalSimdLanes(inst, st)
			}
		}(),
	)
}

// Executes the lane-wise SIMD ops `v.div`, `v.sqrt` (f64 lanes only), `v.reduce`, `v.widen`, `v.extract` and the
// no-op `v.zeroupper`, trapping on any other SIMD op.
// local
func xaireEvalSimdLanes(inst XaaeAnyList, st XaaeState) any {
	return xaireWithSimdCtx(
		func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case "v.f16.widen", "v.f16.narrow":
				return xaireOkStar((v(xaireEvalVF16(op, args, env, mdata, vt)))(), xaireFinish1(st, dsts, v, facts))
			case "v.div", "v.sqrt":
				n := func() any { if alEqual(op, "v.div") { return 2 }; return 1 }()
				if (!(xaireListLen(args) == n)) {
					return xaireTrap(
						"arity",
						alCat(op, func() any { if (n == 2) { return " expects 2 vectors" }; return " expects 1 vector" }()),
					)
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(args, env, mdata, vt)))(),
						func() any {
							v0 := nth(0, vals)
							v1 := nth(alWrap((n - 1)), vals)
							if ((!(alTruthy(xaireTagHeadP(v0, alSym("xaire-vec"))))) ||
								(!(alTruthy(xaireTagHeadP(v1, alSym("xaire-vec"))))) ||
								(!(alEqual(nth(1, v0), "f64"))) ||
								(!(alEqual(nth(1, v1), "f64"))) ||
								(!(xaireListLen(nth(2, v0)) == xaireListLen(nth(2, v1))))) {
								return xaireTrap("type", alCat(op, " expects matching f64 xaire-vec operands"))
							} else {
								return xaireFinish1(
									st,
									dsts,
									xaireMkVec("f64", xaireSimdFdivSqrtLoop(op, nth(2, v0), nth(2, v1), nil)),
									facts,
								)
							}
						}(),
					)
				}
			case "v.reduce":
				hasRop := (pairp(args) && alEq(alHead(alHead(args)), alSym("imm-sym")))
				rop := func() any { if alTruthy(hasRop) { return stringDowncase(nth(1, alHead(args))) }; return "add" }()
				rem0 := func() any { if alTruthy(hasRop) { return alTail(args) }; return args }()
				hasTy := (pairp(rem0) && alEq(alHead(alHead(rem0)), alSym("imm-type")))
				mty := func() any { if alTruthy(hasTy) { return nth(1, alHead(rem0)) }; return nil }()
				rem := func() any { if alTruthy(hasTy) { return alTail(rem0) }; return rem0 }()
				if (!(xaireListLen(rem) == 1)) {
					return xaireTrap("arity", "v.reduce expects exactly 1 vector")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(),
						func() any {
							v0 := nth(0, vals)
							if ((!(alTruthy(xaireTagHeadP(v0, alSym("xaire-vec"))))) || (nth(2, v0) == nil)) {
								return xaireTrap("type", "v.reduce expects non-empty xaire-vec")
							} else if (!(alTruthy(xaireSimdVecMatchesMtyP(v0, mty)))) {
								return xaireTrap("type", "v.reduce operand mismatches imm-type")
							} else {
								ety := nth(1, v0)
								es := nth(2, v0)
								isFl := (alEqual(ety, "f64") || alEqual(ety, "f32"))
								if (!(alTruthy(xaireSimdReduceOpOkP(rop, isFl)))) {
									return xaireTrap("type", alCat("v.reduce invalid reduction op ", rop))
								} else {
									init := func() any { if alTruthy(isFl) { return xaireSimdLaneToF64(ety, alHead(es)) }; return alHead(es) }()
									red0 := xaireSimdReduceLoop(rop, ety, alTail(es), init)
									red := func() any { if alEqual(ety, "f32") { return xaireRoundF32(red0) }; return red0 }()
									res := func() any { if alTruthy(isFl) { return xaireMkF64(red) }; return xaireMkIntTyped(red, ety) }()
									return xaireFinish1(st, dsts, res, facts)
								}
							}
						}(),
					)
				}
			case "v.widen":
				mr := xaireExtractMtyAndRest(args, d0ty)
				vty := alHead(mr)
				rem := alTail(mr)
				if ((!(pairp(vty) && alEq(alHead(vty), alSym("vec")))) || (!(xaireListLen(rem) == 1))) {
					return xaireTrap("type", "v.widen invalid vector type or args")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOps(rem, env, mdata, vt)))(),
						func() any {
							v0 := nth(0, vals)
							if ((!(alTruthy(xaireTagHeadP(v0, alSym("xaire-vec"))))) ||
								(xaireListLen(nth(2, v0)) < nth(2, vty))) {
								return xaireTrap("type", "v.widen expects a xaire-vec with enough lanes")
							} else {
								res := xaireMkVec(
									nth(1, vty),
									xaireSimdWidenLoop(nth(1, v0), nth(1, vty), nth(2, v0), nth(2, vty), nil),
								)
								return xaireFinish1(st, dsts, res, facts)
							}
						}(),
					)
				}
			case "v.extract":
				mr := xaireExtractMtyAndRest(args, d0ty)
				rty := alHead(mr)
				rem := alTail(mr)
				kOp := func() any { if (pairp(rem) && pairp(alTail(rem))) { return nth(1, rem) }; return nil }()
				k := func() any { if (pairp(kOp) && alEq(alHead(kOp), alSym("imm-i"))) { return nth(1, kOp) }; return -1 }()
				if ((rty == nil) || (k < 0) || (!(xaireListLen(rem) == 2))) {
					return xaireTrap("type", "v.extract expects a type, a vector and an immediate index")
				} else {
					return xaireOkStar(
						(vals(xaireEvalOpsLoop([]any{alHead(rem)}, env, mdata, vt, nil)))(),
						func() any {
							v0 := nth(0, vals)
							ety := func() any { if alTruthy(xaireTagHeadP(v0, alSym("xaire-vec"))) { return nth(1, v0) }; return nil }()
							es := func() any { if (ety == nil) { return nil }; return nth(2, v0) }()
							vecP := (pairp(rty) && alEq(alHead(rty), alSym("vec")))
							m := func() any { if alTruthy(vecP) { return nth(2, rty) }; return 1 }()
							first := (k * m)
							if ((ety == nil) || ((first + m) > xaireListLen(es))) {
								return xaireTrap("type", "v.extract lane or part out of range")
							} else {
								part := xaireSimdTake(xaireSimdDrop(es, first), m, nil)
								lane := alHead(part)
								res := func() any {
									if alTruthy(vecP) {
										return xaireMkVec(ety, part)
									} else if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
										return xaireMkF64(xaireSimdLaneToF64(ety, lane))
									} else {
										return xaireMkIntTyped(lane, ety)
									}
								}()
								return xaireFinish1(st, dsts, res, facts)
							}
						}(),
					)
				}
			case "v.zeroupper":
				return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), env))
			default:
				return xaireTrap("user", alCat("unknown simd op ", op))
			}
		}(),
	)
}

// Allocates a fresh mutable register-file `!vec` (for `nregs <= 48`) with slot 0 = nil, slot 1 = slot-map, slots 2..n-1 = unbound.
// !unique: -> (!vec any)
func xaireNewRegsMut(nregs int64, smap XaaeStrMap) []any {
	var v []any = vecMake(nregs, xaireMissingOperand) // !unique
	return alNarrow[[]any](alPut(alPut(v, 0, nil), 1, smap))
}

// Allocates an initial SSA environment: dense `vec` when `nregs` is in `2..48`, or empty `(map)` for large functions (`nregs == 0`).
func xaireNewRegs(nregs int64, smap any) XaaeEnvMap {
	if ((nregs >= 2) && (nregs <= 48)) {
		var v []any = vecMake(nregs, xaireMissingOperand) // !unique
		return alNarrow[XaaeEnvMap](alPut(alPut(v, 0, nil), 1, smap))
	} else {
		return map[any]any{}
	}
}

// Resets SSA slots `i..n-1` of a reused register-file `!vec` back to unbound in place (zero allocation).
// local
// !unique: v: (!vec any), -> (!vec any)
func xaireClearRegsLoop(v []any, i int64, n int64) []any {
	if (i >= n) {
		return v
	} else {
		return xaireClearRegsLoop(alPut(v, i, xaireMissingOperand), alWrap((i + 1)), n)
	}
}

// Clears MV-count slot 0 and SSA slots `2..n-1` in place for zero-allocation self-tailcall reuse.
// !unique: v: (!vec any), -> (!vec any)
func xaireClearRegs(v []any, n int64) []any {
	return xaireClearRegsLoop(alPut(v, 0, nil), 2, n)
}

// Copies elements `i..n-1` from an immutable register-file `vec` into a fresh mutable `!vec`.
// local
// !unique: dst: (!vec any), -> (!vec any)
func xaireThawRegsLoop(src []any, dst []any, i int64, n int64) []any {
	if (i >= n) {
		return dst
	} else {
		return xaireThawRegsLoop(src, alPut(dst, i, alAt(src, i)), alWrap((i + 1)), n)
	}
}

// Thaws a snapshot register-file `vec` into a fresh `!vec` for in-place execution in `xaire-step-loop-fast`.
// !unique: -> (!vec any)
func xaireThawRegs(env XaaeEnvMap) []any {
	n := alLen(env)
	return xaireThawRegsLoop(env, vecMake(n, xaireMissingOperand), 0, n)
}

// Interns an SSA name into `smap` at dense slot `nxt` (`>= 2`) if absent.
// local
func xaireSlotAdd(nm string, smap XaaeStrMap, nxt int64) (any, any) {
	if alHas(smap, nm) {
		return smap, nxt
	} else {
		return alPut(smap, nm, nxt), alWrap((nxt + 1))
	}
}

// Assigns dense register slots to every parameter in `params`.
// local
func xaireCollectParamsSlots(params XaaeAnyList, smap XaaeStrMap, nxt int64) (any, any) {
	if (params == nil) {
		return smap, nxt
	} else {
		m1, n1 := xaireSlotAdd(alHead(alHead(params)), smap, nxt)
		return xaireCollectParamsSlots(alTail(params), m1, n1)
	}
}

// Assigns dense register slots to every instruction destination in `dsts`.
// local
func xaireCollectDstsSlots(dsts XaaeAnyList, smap XaaeStrMap, nxt int64) (any, any) {
	if (dsts == nil) {
		return smap, nxt
	} else {
		m1, n1 := xaireSlotAdd(alHead(alHead(dsts)), smap, nxt)
		return xaireCollectDstsSlots(alTail(dsts), m1, n1)
	}
}

// Assigns dense register slots to all instruction destinations in a block, bailing out early once `nxt > 48`.
// local
func xaireCollectInstsSlots(insts XaaeAnyVec, i int64, n int64, smap XaaeStrMap, nxt int64) (any, any) {
	if ((i >= n) || (nxt > 48)) {
		return smap, nxt
	} else {
		m1, n1 := xaireCollectDstsSlots(nth(1, alAt(insts, i)), smap, nxt)
		return xaireCollectInstsSlots(insts, alWrap((i + 1)), n, m1, n1)
	}
}

// Walks blocks of a function assigning dense slots, bailing out immediately once `nxt > 48` (large function fallback).
// local
func xaireCollectBlksSlots(blks XaaeAnyList, smap XaaeStrMap, nxt int64) (any, any) {
	if ((blks == nil) || (nxt > 48)) {
		return smap, nxt
	} else {
		blk := alHead(blks)
		insts := nth(3, blk)
		m1, n1 := xaireCollectParamsSlots(nth(2, blk), smap, nxt)
		if (n1 > 48) {
			return m1, n1
		} else {
			m2, n2 := xaireCollectInstsSlots(insts, 0, alLen(insts), m1, n1)
			return xaireCollectBlksSlots(alTail(blks), m2, n2)
		}
	}
}

// Attaches pre-resolved dense slots onto every `'var` operand (recursing into `blk-ref` and `sw-arm` args).
// local
func xaireResolveOp(op any, smap XaaeStrMap) any {
	if (!pairp(op)) {
		return op
	} else {
		tag := alHead(op)
		if alEq(tag, alSym("var")) {
			nm := alHead(alTail(op))
			return []any{alSym("var"), nm, alMapGetOr(smap, nm, -1)}
		} else if alEq(tag, alSym("blk-ref")) {
			return []any{alSym("blk-ref"), alHead(alTail(op)), xaireResolveOps(nth(2, op), smap, nil)}
		} else if alEq(tag, alSym("sw-arm")) {
			return []any{alSym("sw-arm"), alHead(alTail(op)), xaireResolveOp(nth(2, op), smap)}
		} else {
			return op
		}
	}
}

// Maps `xaire-resolve-op` over an operand list, preserving order.
// local
func xaireResolveOps(ops XaaeAnyList, smap XaaeStrMap, acc XaaeAnyList) XaaeAnyList {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaireResolveOps(alTail(ops), smap, alCons(xaireResolveOp(alHead(ops), smap), acc))
	}
}

// Attaches dense slots onto every parameter entry `(nm ty facts)` -> `(nm ty facts slot)`.
// local
func xaireResolveParams(params XaaeAnyList, smap XaaeStrMap, acc XaaeAnyList) XaaeAnyList {
	if (params == nil) {
		return reverse(acc)
	} else {
		p := alHead(params)
		return xaireResolveParams(
			alTail(params),
			smap,
			alCons([]any{nth(0, p), nth(1, p), nth(2, p), alMapGetOr(smap, nth(0, p), -1)}, acc),
		)
	}
}

// Attaches dense slots onto every destination entry `(nm ty)` -> `(nm ty slot)`.
// local
func xaireResolveDsts(dsts XaaeAnyList, smap XaaeStrMap, acc XaaeAnyList) XaaeAnyList {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		d := alHead(dsts)
		return xaireResolveDsts(
			alTail(dsts),
			smap,
			alCons([]any{nth(0, d), nth(1, d), alMapGetOr(smap, nth(0, d), -1)}, acc),
		)
	}
}

// Collects the integer slot vector for a resolved parameter list.
// local
func xaireParamSlotsVec(params XaaeAnyList, acc XaaeAnyList) []any {
	if (params == nil) {
		return xaireListToVec(reverse(acc))
	} else {
		return xaireParamSlotsVec(alTail(params), alCons(nth(3, alHead(params)), acc))
	}
}

// Maps fast-path AIR-H and 64-bit AIR-L opcodes to dense integer jump-table tags (`0` = slow path).
// local
func xaireFopCode(tag any, dty any) int64 {
	__xar_case_k := tag
	switch __xar_case_k {
	case alSym("h.const"):
		return 1
	case alSym("h.add"):
		return 2
	case alSym("h.sub"):
		return 3
	case alSym("h.mul"):
		return 4
	case alSym("h.div"):
		return 5
	case alSym("h.mod"):
		return 6
	case alSym("h.lt"):
		return 7
	case alSym("h.le"):
		return 8
	case alSym("h.gt"):
		return 9
	case alSym("h.ge"):
		return 10
	case alSym("h.num.eq"):
		return 11
	case alSym("h.fx.add"):
		return 12
	case alSym("h.fx.sub"):
		return 13
	case alSym("h.fx.mul"):
		return 14
	case alSym("h.fx.and"):
		return 15
	case alSym("h.fx.or"):
		return 16
	case alSym("h.fx.xor"):
		return 17
	case alSym("h.fx.shl"):
		return 18
	case alSym("h.fx.shr"):
		return 19
	case alSym("h.fx.eq"):
		return 20
	case alSym("h.fx.lt"):
		return 21
	case alSym("h.fx.le"):
		return 22
	case alSym("h.fx.gt"):
		return 23
	case alSym("h.fx.ge"):
		return 24
	case alSym("h.eq"):
		return 25
	case alSym("h.ne"):
		return 26
	case alSym("h.null?"):
		return 27
	case alSym("l.add"):
		if alEqual(dty, "i64") {
			return 28
		} else {
			return 0
		}
	case alSym("l.sub"):
		if alEqual(dty, "i64") {
			return 29
		} else {
			return 0
		}
	case alSym("l.mul"):
		if alEqual(dty, "i64") {
			return 30
		} else {
			return 0
		}
	case alSym("l.eq"):
		return 31
	case alSym("l.ne"):
		return 32
	case alSym("l.lt"):
		return 33
	case alSym("l.le"):
		return 34
	case alSym("l.gt"):
		return 35
	case alSym("l.ge"):
		return 36
	default:
		return 0
	}
}

// Extracts a resolved `'var` slot (`>= 2`), or `-1` for non-var/unresolved operands.
// local
func xaireOpVarSlot(op any) int64 {
	if (pairp(op) && alEq(alHead(op), alSym("var")) && pairp(alTail(alTail(op)))) {
		return nth(2, op)
	} else {
		return -1
	}
}

// Extracts either a resolved `'var` slot (`>= 2`) or a pre-wrapped `imm-i` `(xaire-i64 val)` for AIR-L fast ops.
// local
func xaireLFastOpnd(op any) any {
	if pairp(op) {
		t0 := alHead(op)
		if (alEq(t0, alSym("var")) && pairp(alTail(alTail(op))) && (nth(2, op) >= 2)) {
			return nth(2, op)
		} else if alEq(t0, alSym("imm-i")) {
			return xaireMkI64(alHead(alTail(op)))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Pre-compiles one resolved instruction into `#(fop dslot a0 a1)` for `xaire-step-fast-inst`, or `nil` for slow fallback.
// local
func xaireCompileFinst(inst XaaeAnyList) any {
	dsts := alHead(alTail(inst))
	args := nth(3, inst)
	facts := nth(4, inst)
	if (!(pairp(dsts) && (alTail(dsts) == nil) && (facts == nil))) {
		return nil
	} else {
		d0 := alHead(dsts)
		dty := nth(1, d0)
		dsl := nth(2, d0)
		fop := xaireFopCode(alHead(inst), dty)
		if ((fop <= 0) || (dsl < 2)) {
			return nil
		} else if (fop == 1) {
			if (pairp(args) && (alTail(args) == nil)) {
				op0 := alHead(args)
				t0 := alHead(op0)
				if (alEq(t0, alSym("imm-i")) ||
					alEq(t0, alSym("imm-f")) ||
					alEq(t0, alSym("imm-str")) ||
					alEq(t0, alSym("imm-quote"))) {
					return []any{1, dsl, alHead(alTail(op0)), 0}
				} else if alEq(t0, alSym("imm-nil")) {
					return []any{1, dsl, nil, 0}
				} else if alEq(t0, alSym("imm-t")) {
					return []any{1, dsl, true, 0}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (fop == 27) {
			if (pairp(args) && (alTail(args) == nil)) {
				s0 := xaireOpVarSlot(alHead(args))
				if (s0 >= 2) {
					return []any{27, dsl, s0, 0}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (fop >= 28) {
			if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
				o0 := xaireLFastOpnd(alHead(args))
				o1 := xaireLFastOpnd(alHead(alTail(args)))
				if ((!(o0 == nil)) && (!(o1 == nil))) {
					return []any{fop, dsl, o0, o1}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
			s0 := xaireOpVarSlot(alHead(args))
			s1 := xaireOpVarSlot(alHead(alTail(args)))
			if ((s0 >= 2) && (s1 >= 2)) {
				return []any{fop, dsl, s0, s1}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Resolves all instructions of a block into `(values resolved-insts-vec finsts-vec)` using in-place `!vec` fills.
// local
// !unique: rvec: (!vec any), fvec: (!vec any)
func xaireCompileInstsLoop(src []any, i int64, n int64, smap XaaeStrMap, rvec []any, fvec []any) (any, any) {
	if (i >= n) {
		return rvec, fvec
	} else {
		ins := alAt(src, i)
		rins := []any{
			nth(0, ins),
			xaireResolveDsts(nth(1, ins), smap, nil),
			nth(2, ins),
			xaireResolveOps(nth(3, ins), smap, nil),
			nth(4, ins),
			nth(5, ins),
			nth(6, ins),
		}
		fi := xaireCompileFinst(rins)
		return xaireCompileInstsLoop(src, alWrap((i + 1)), n, smap, alPut(rvec, i, rins), alPut(fvec, i, fi))
	}
}

// Extracts a 0..3-element vector of resolved `'var` slot indices for fast edge/call binding, or `nil` on mismatch.
// local
func xaireEdgeArgSlots(aops XaaeAnyList, want int64) any {
	if (want == 0) {
		if (aops == nil) {
			return []any{}
		} else {
			return nil
		}
	} else if (want == 1) {
		if (pairp(aops) && (alTail(aops) == nil)) {
			s0 := xaireOpVarSlot(alHead(aops))
			if (s0 >= 2) {
				return []any{s0}
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (want == 2) {
		if (pairp(aops) && pairp(alTail(aops)) && (alTail(alTail(aops)) == nil)) {
			s0 := xaireOpVarSlot(alHead(aops))
			s1 := xaireOpVarSlot(alHead(alTail(aops)))
			if ((s0 >= 2) && (s1 >= 2)) {
				return []any{s0, s1}
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (want == 3) {
		if (pairp(aops) &&
			pairp(alTail(aops)) &&
			pairp(alTail(alTail(aops))) &&
			(alTail(alTail(alTail(aops))) == nil)) {
			s0 := xaireOpVarSlot(alHead(aops))
			s1 := xaireOpVarSlot(alHead(alTail(aops)))
			s2 := xaireOpVarSlot(nth(2, aops))
			if ((s0 >= 2) && (s1 >= 2) && (s2 >= 2)) {
				return []any{s0, s1, s2}
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Pre-compiles a block terminator (`br`, `jump`, `tailcall*`) with direct target block IDs and slot vectors, or `nil`.
// local
func xaireCompileFterm(fname string, term XaaeAnyList, bidMap XaaeStrMap, bpsMap XaaeStrMap) any {
	ttag := alHead(term)
	targs := nth(2, term)
	__xar_case_k := ttag
	switch __xar_case_k {
	case alSym("br"):
		if (pairp(targs) && pairp(alTail(targs)) && pairp(alTail(alTail(targs)))) {
			csl := xaireOpVarSlot(alHead(targs))
			bt := alHead(alTail(targs))
			bf := nth(2, targs)
			idt := alMapGetOr(bidMap, alHead(alTail(bt)), -1)
			idf := alMapGetOr(bidMap, alHead(alTail(bf)), -1)
			if ((csl >= 2) && (idt >= 0) && (idf >= 0)) {
				pst := alGet(bpsMap, alHead(alTail(bt)))
				psf := alGet(bpsMap, alHead(alTail(bf)))
				ast := xaireEdgeArgSlots(nth(2, bt), alLen(pst))
				asf := xaireEdgeArgSlots(nth(2, bf), alLen(psf))
				if ((!(ast == nil)) && (!(asf == nil))) {
					return []any{1, csl, idt, pst, ast, idf, psf, asf}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	case alSym("jump"):
		if ((func() any { if pairp(alTail(alTail(alTail(term)))) { return nth(3, term) }; return nil }() == nil) &&
			pairp(targs) &&
			alEq(alHead(alHead(targs)), alSym("blk-ref"))) {
			br := alHead(targs)
			id := alMapGetOr(bidMap, alHead(alTail(br)), -1)
			if (id >= 0) {
				ps := alGet(bpsMap, alHead(alTail(br)))
				as := xaireEdgeArgSlots(nth(2, br), alLen(ps))
				if (!(as == nil)) {
					return []any{2, id, ps, as}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	case alSym("tailcall"), alSym("tailcall.u"):
		if ((func() any { if pairp(alTail(alTail(alTail(term)))) { return nth(3, term) }; return nil }() == nil) &&
			pairp(targs) &&
			stringp(alHead(alTail(alHead(targs))))) {
			cname := alHead(alTail(alHead(targs)))
			ca := alTail(targs)
			na := xaireListLen(ca)
			as := func() any { if (na <= 3) { return xaireEdgeArgSlots(ca, na) }; return nil }()
			if (!(as == nil)) {
				if alEqual(cname, fname) {
					return []any{4, cname, as}
				} else {
					return []any{3, cname, as}
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Indexes parsed blocks by integer ID `0..nb-1` and pre-resolves each block's parameter slot vector.
// local
func xaireIndexBlksLoop(blks XaaeAnyList, bid int64, smap XaaeStrMap, bidMap XaaeStrMap, bpsMap XaaeStrMap) (any, any, any) {
	if (blks == nil) {
		return bidMap, bpsMap, bid
	} else {
		blk := alHead(blks)
		bn := nth(1, blk)
		rps := xaireResolveParams(nth(2, blk), smap, nil)
		return xaireIndexBlksLoop(
			alTail(blks),
			alWrap((bid + 1)),
			smap,
			alPut(bidMap, bn, bid),
			alPut(bpsMap, bn, xaireParamSlotsVec(rps, nil)),
		)
	}
}

// Finalizes all blocks of a function into 8-slot `blk` vectors stored in both `blk-map` and `blks-vec`.
// local
// !unique: bvec: (!vec any)
func xaireBuildBlksLoop(fname string, blks XaaeAnyList, bid int64, smap XaaeStrMap, bidMap XaaeStrMap, bpsMap XaaeStrMap, bmap XaaeStrMap, bvec []any) (any, any) {
	if (blks == nil) {
		return bmap, bvec
	} else {
		blk := alHead(blks)
		bn := nth(1, blk)
		rps := xaireResolveParams(nth(2, blk), smap, nil)
		insts := nth(3, blk)
		ni := alLen(insts)
		term0 := nth(4, blk)
		tattrs := func() any { if pairp(alTail(alTail(alTail(term0)))) { return nth(3, term0) }; return nil }()
		rterm := []any{nth(0, term0), nth(1, term0), xaireResolveOps(nth(2, term0), smap, nil), tattrs}
		fterm := xaireCompileFterm(fname, rterm, bidMap, bpsMap)
		rinsts, finsts := xaireCompileInstsLoop(insts, 0, ni, smap, vecMake(ni, nil), vecMake(ni, nil))
		bobj := []any{alSym("blk"), bn, rps, rinsts, rterm, finsts, fterm, alGet(bpsMap, bn)}
		return xaireBuildBlksLoop(
			fname,
			alTail(blks),
			alWrap((bid + 1)),
			smap,
			bidMap,
			bpsMap,
			alPut(bmap, bn, bobj),
			alPut(bvec, bid, bobj),
		)
	}
}

// Builds lightweight 8-slot `blk` vectors in `blk-map` for large functions (`> 48` SSA slots) with zero per-instruction pre-pass.
// local
func xaireBuildRawBlksLoop(blks XaaeAnyList, bmap XaaeStrMap) XaaeStrMap {
	if (blks == nil) {
		return bmap
	} else {
		blk := alHead(blks)
		bn := nth(1, blk)
		bobj := []any{alSym("blk"), bn, nth(2, blk), nth(3, blk), nth(4, blk), nil, nil, nil}
		return xaireBuildRawBlksLoop(alTail(blks), alPut(bmap, bn, bobj))
	}
}

// Compiles parsed function metadata and block list into a 13-slot `fn` vector: dense `!vec` slots + fast opcodes when
// `nregs <= 48`, or lightweight raw `blk` vectors (`nregs = 0`, string-map env) when `nregs > 48` with O(nb) cost.
func xaireCompileFn(fname string, fparams XaaeAnyList, rets XaaeAnyList, blks XaaeAnyList, entryBname string, valtypes XaaeStrMap, attrs XaaeAnyList) []any {
	sm0, n0 := xaireCollectParamsSlots(fparams, map[any]any{}, 2)
	smap, nregs := xaireCollectBlksSlots(blks, sm0, n0)
	if (nregs > 48) {
		bmap := xaireBuildRawBlksLoop(blks, map[any]any{})
		return []any{
			alSym("fn"),
			fname,
			fparams,
			rets,
			bmap,
			entryBname,
			valtypes,
			attrs,
			alGet(bmap, entryBname),
			0,
			nil,
			nil,
			nil,
		}
	} else {
		rfparams := xaireResolveParams(fparams, smap, nil)
		fpslots := xaireParamSlotsVec(rfparams, nil)
		bidMap, bpsMap, nb := xaireIndexBlksLoop(blks, 0, smap, map[any]any{}, map[any]any{})
		bmap, bvec := xaireBuildBlksLoop(fname, blks, 0, smap, bidMap, bpsMap, map[any]any{}, vecMake(nb, nil))
		return []any{
			alSym("fn"),
			fname,
			rfparams,
			rets,
			bmap,
			entryBname,
			valtypes,
			attrs,
			alGet(bmap, entryBname),
			nregs,
			smap,
			fpslots,
			bvec,
		}
	}
}

// Lazily compiles a parsed `fn` descriptor on first invocation (`slot 9 == -1`) and caches it in `fmap`.
func xaireEnsureFn(fn []any, fmap XaaeStrMap) (any, any) {
	if (alAt(fn, 9) >= 0) {
		return fn, fmap
	} else {
		cfn := xaireCompileFn(
			alAt(fn, 1),
			alAt(fn, 2),
			alAt(fn, 3),
			alAt(fn, 10),
			alAt(fn, 5),
			alAt(fn, 6),
			alAt(fn, 7),
		)
		return cfn, alPut(fmap, alAt(fn, 1), cfn)
	}
}

