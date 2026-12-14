// [Alien pure view (go) | 270 fns, 0 structs | 0 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Element kind name string for packed vector kind tag ('f64 'f32 'i64 'i32 'u8).
func xaAirH2lTvecKindStr(ek any) any {
	if alEq(ek, alSym("f64")) {
		return "f64-vec"
	} else if alEq(ek, alSym("f32")) {
		return "f32-vec"
	} else if alEq(ek, alSym("i64")) {
		return "i64-vec"
	} else if alEq(ek, alSym("i32")) {
		return "i32-vec"
	} else if alEq(ek, alSym("u8")) {
		return "u8-vec"
	} else {
		return nil
	}
}

// Packed vector runtime subtag for element kind tag ('f64 'f32 'i64 'i32 'u8).
func xaAirH2lTvecSubtag(ek any) any {
	if alEq(ek, alSym("f64")) {
		return 56
	} else if alEq(ek, alSym("f32")) {
		return 88
	} else if alEq(ek, alSym("i64")) {
		return 136
	} else if alEq(ek, alSym("i32")) {
		return 184
	} else if alEq(ek, alSym("u8")) {
		return 248
	} else {
		return 0
	}
}

// Packed vector element byte stride for element kind tag ('f64 'f32 'i64 'i32 'u8).
func xaAirH2lTvecScale(ek any) any {
	if (alEq(ek, alSym("f64")) || alEq(ek, alSym("i64"))) {
		return 8
	} else if (alEq(ek, alSym("f32")) || alEq(ek, alSym("i32"))) {
		return 4
	} else {
		return 1
	}
}

// Packed vector raw AIR element type string for element kind tag ('f64 'f32 'i64 'i32 'u8).
func xaAirH2lTvecEty(ek any) any {
	if alEq(ek, alSym("f64")) {
		return "f64"
	} else if alEq(ek, alSym("f32")) {
		return "f32"
	} else if alEq(ek, alSym("i64")) {
		return "i64"
	} else if alEq(ek, alSym("i32")) {
		return "i32"
	} else {
		return "i8"
	}
}

// True when element kind tag produces a boxed/unboxed f64 result ('f64 or 'f32).
func xaAirH2lTvecFloatP(ek any) any {
	return (alEq(ek, alSym("f64")) || alEq(ek, alSym("f32")))
}

// Packed vector kind tag for certified affine FBIP setter routine name, else nil.
func xaAirH2lPackedSetKind(cname any) any {
	if alEqual(cname, "rt_fbip_i64_vec_set") {
		return alSym("i64")
	} else if alEqual(cname, "rt_fbip_f64_vec_set") {
		return alSym("f64")
	} else if alEqual(cname, "rt_fbip_i32_vec_set") {
		return alSym("i32")
	} else if alEqual(cname, "rt_fbip_f32_vec_set") {
		return alSym("f32")
	} else if alEqual(cname, "rt_fbip_u8_vec_set") {
		return alSym("u8")
	} else {
		return nil
	}
}

// Packed vector kind name for explicit `rt_b_*_vec_len` routine name, else nil.
func xaAirH2lTvecLenKind(cname any) any {
	if alEqual(cname, "rt_b_i64_vec_len") {
		return "i64-vec"
	} else if alEqual(cname, "rt_b_f64_vec_len") {
		return "f64-vec"
	} else if alEqual(cname, "rt_b_i32_vec_len") {
		return "i32-vec"
	} else if alEqual(cname, "rt_b_f32_vec_len") {
		return "f32-vec"
	} else if alEqual(cname, "rt_b_u8_vec_len") {
		return "u8-vec"
	} else {
		return nil
	}
}

// Typed element read lowered by `xa-air-h2l-emit-tvec-ref`: 'f64/'f32/'i64/'i32/'u8 for an explicit
// typed vector reader or `at` on a vector of known typed-vector kind, else nil.
func xaAirH2lTvecRefKind(cname any, args any, origArgs any, dsts any, attrs any, kmap any, valtbl any) any {
	if (!((alEqual(cname, "rt_b_at") ||
			alEqual(cname, "rt_b_f64_vec_ref") ||
			alEqual(cname, "rt_b_i64_vec_ref") ||
			alEqual(cname, "rt_b_i32_vec_ref") ||
			alEqual(cname, "rt_b_f32_vec_ref") ||
			alEqual(cname, "rt_b_u8_vec_ref")) &&
		(xaListLen(args) == 3) &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		(!(nth(0, alHead(dsts)) == nil)) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val"))) {
		return nil
	} else if alEqual(cname, "rt_b_f64_vec_ref") {
		return alSym("f64")
	} else if alEqual(cname, "rt_b_f32_vec_ref") {
		return alSym("f32")
	} else if alEqual(cname, "rt_b_i64_vec_ref") {
		return alSym("i64")
	} else if alEqual(cname, "rt_b_i32_vec_ref") {
		return alSym("i32")
	} else if alEqual(cname, "rt_b_u8_vec_ref") {
		return alSym("u8")
	} else {
		ak1h := xaAirVGetAttr(attrs, "k1")
		ak1 := func() any { if (ak1h == nil) { return nil }; return alTail(ak1h) }()
		if alTruthy(xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "f64-vec")) {
			return alSym("f64")
		} else if alTruthy(xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "f32-vec")) {
			return alSym("f32")
		} else if alTruthy(xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "i64-vec")) {
			return alSym("i64")
		} else if alTruthy(xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "i32-vec")) {
			return alSym("i32")
		} else if alTruthy(xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "u8-vec")) {
			return alSym("u8")
		} else {
			return nil
		}
	}
}

// True for 8-byte lanes (f64/i64 and boxed `vec` slots): a tagged fixnum index's raw bits (`i << 3`) are already the
// lane's byte offset, so the read indexes with scale 1 and needs no untagging `l.sar`.
func xaAirH2lTvecBitsIdxP(ek any) any {
	return (xaAirH2lTvecScale(ek) == 8)
}

// Emit the raw element load (constant offset or indexed SIB) for a packed typed vector read; an 8-byte lane takes
// `ui-op` as the tagged index bits (byte offset, scale 1), narrower lanes the untagged index.
// local
func xaAirH2lTvecLoadRaw(ek any, xOp any, uiOp any, constK any, st any) any {
	ety := xaAirH2lTvecEty(ek)
	sc := xaAirH2lTvecScale(ek)
	if (!(constK == nil)) {
		return xaAirH2lEmitFresh(
			ety,
			"l.load",
			[]any{
				[]any{alSym("imm-type"), ety},
				xOp,
				[]any{alSym("imm-i"), alWrap((11 + alWrap((sc * constK))))},
			},
			st,
		)
	} else {
		return xaAirH2lEmitFresh(
			ety,
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), ety},
				xOp,
				uiOp,
				[]any{alSym("imm-i"), func() any { if (sc == 8) { return 1 }; return sc }()},
				[]any{alSym("imm-i"), 11},
			},
			st,
		)
	}
}

// Lower an element read of a packed typed vector inline: fixnum index, unsigned bounds check
// against count at +3, raw element load at +11. Float elements ('f64/'f32) join unboxed into
// `f64-unbox-map`; narrow integers ('i32/'u8) sign/zero-extend directly to fixnums without an
// overflow branch.
func xaAirH2lEmitTvecRef(ek any, rtn any, xOp any, iOp any, known any, constK any, knownFix any, inb any, dst any, facts any, attrs any, st any) any {
	if (alTruthy(inb) &&
		alTruthy(known) &&
		(!(constK == nil)) &&
		((!(alEq(ek, alSym("i64")))) || alTruthy(xaSbHasP(dst, xaAirH2lStElideu64(st))))) {
		er := xaAirH2lTvecLoadRaw(ek, xOp, nil, constK, st)
		if alEq(ek, alSym("i64")) {
			return xaWordU64PutMap(dst, alHead(er), true, alTail(er))
		} else if alEq(ek, alSym("f64")) {
			return alTail(xaAirH2lBoxF64To(alHead(er), dst, facts, attrs, alTail(er)))
		} else if alEq(ek, alSym("f32")) {
			wr := xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", []any{[]any{alSym("var"), alHead(er)}}, alTail(er))
			return alTail(xaAirH2lBoxF64To(alHead(wr), dst, facts, attrs, alTail(wr)))
		} else {
			extop := func() any { if alEq(ek, alSym("u8")) { return "l.zext" }; return "l.sext" }()
			xr := xaAirH2lEmitFresh(
				"i64",
				extop,
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(er)}},
				alTail(er),
			)
			sr := xaAirH2lEmitFresh(
				"i64",
				"l.shl",
				[]any{[]any{alSym("var"), alHead(xr)}, []any{alSym("imm-i"), 3}},
				alTail(xr),
			)
			return xaAirH2lEmitDst(
				dst,
				"val",
				"l.fix.word",
				[]any{[]any{alSym("var"), alHead(sr)}},
				[]any{[]any{"tag0", true}},
				alTail(sr),
			)
		}
	} else {
		return xaAirH2lEmitTvecRefChk(ek, rtn, xOp, iOp, known, constK, knownFix, inb, dst, facts, attrs, st)
	}
}

// Finish the checked element read once the raw lane value `er` has been loaded.
// local
func xaAirH2lTvecRefFinish(ek any, rtn any, xOp any, iOp any, er any, sblk any, jblk any, src any, dst any, facts any, attrs any, st any) any {
	if alTruthy(xaAirH2lTvecFloatP(ek)) {
		fr := func() any { if alEq(ek, alSym("f32")) { return xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", []any{[]any{alSym("var"), alHead(er)}}, st) }; return alCons(alHead(er), st) }()
		st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fr)}, src), alTail(fr))
		st5 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st4)
		svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, xOp, iOp}, st5)
		uvr := xaAirH2lEmitFresh(
			"f64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_f64_unbox"}, []any{alSym("var"), alHead(svr)}},
			alTail(svr),
		)
		st6 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(uvr)}, src), alTail(uvr))
		fvr := xaAirH2lFreshVal(st6)
		st7 := xaAirH2lOpenBlk(jblk, []any{[]any{alHead(fvr), "f64", nil}}, nil, alTail(fvr))
		return alTail(xaAirH2lBoxF64To(alHead(fvr), dst, facts, attrs, st7))
	} else if (alEq(ek, alSym("i32")) || alEq(ek, alSym("u8"))) {
		extop := func() any { if alEq(ek, alSym("u8")) { return "l.zext" }; return "l.sext" }()
		xr := xaAirH2lEmitFresh(
			"i64",
			extop,
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(er)}},
			st,
		)
		sxr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(xr)}, []any{alSym("imm-i"), 3}},
			alTail(xr),
		)
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sxr)}},
			[]any{[]any{"tag0", true}},
			alTail(sxr),
		)
		st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
		st6 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st5)
		svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, xOp, iOp}, st6)
		st7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st7)
	} else {
		sxv := xaAirH2lFreshVal(st)
		ovv := xaAirH2lFreshVal(alTail(sxv))
		s1 := xaAirH2lEmit(
			[]any{[]any{alHead(sxv), "i64"}, []any{alHead(ovv), "b1"}},
			"l.mul.ovf",
			[]any{[]any{alSym("var"), alHead(er)}, []any{alSym("imm-i"), 8}},
			nil,
			alTail(ovv),
		)
		bro := xaAirH2lFreshBlk(s1)
		st4 := func() any {
			__th_1 := alTail(bro)
			__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ovv), sblk, nil, alHead(bro), nil, src), __th_1)
			return xaAirH2lOpenBlk(alHead(bro), nil, nil, __th_2)
		}()
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sxv)}},
			[]any{[]any{"tag0", true}},
			st4,
		)
		st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
		st6 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st5)
		svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, xOp, iOp}, st6)
		st7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st7)
	}
}

// Emit the checked form of a typed element read (`xa-air-h2l-emit-tvec-ref`), skipping the bounds comparison when
// `inb` proves the constant index in range; a read whose every failing check raises takes the call-free trap form.
func xaAirH2lEmitTvecRefChk(ek any, rtn any, xOp any, iOp any, known any, constK any, knownFix any, inb any, dst any, facts any, attrs any, st any) any {
	if alTruthy(xaAirH2lTvecTrapP(ek, rtn, known, attrs, dst, st)) {
		return xaAirH2lEmitTvecRefTrap(ek, rtn, xOp, iOp, known, constK, knownFix, inb, dst, facts, attrs, st)
	} else {
		return xaAirH2lEmitTvecRefJoin(ek, rtn, xOp, iOp, known, constK, knownFix, inb, dst, facts, attrs, st)
	}
}

// True when every failing check of a typed element read raises (an explicit `rt_b_*_vec_ref`, or `at` on a proven
// receiver) and no lane needs a returning call: an i64 lane outside the fixnum range boxes through `rtn` unless
// `fxuse` proves an `h.fx.*` consumer or `elide-u64` elides the box for a `u64` consumer.
// local
func xaAirH2lTvecTrapP(ek any, rtn any, known any, attrs any, dst any, st any) any {
	return alAnd(
		alOr(
			(!(alEq(ek, alSym("i64")))),
			func() any {
				return alOr(
					(!(xaAirVGetAttr(attrs, "fxuse") == nil)),
					func() any {
						return xaSbHasP(dst, xaAirH2lStElideu64(st))
					},
				)
			},
		),
		func() any {
			return alOr(known, func() any { return (!(alEqual(rtn, "rt_b_at"))) })
		},
	)
}

// Typed element read whose slow path only raises: a bad index reaches the shared `bounds` trap (the readers' own
// error), a negative one is rebased in a cold block, and a wrong receiver re-runs `rtn` in a never-returning block.
// An `inb` of `'var` (a variable index the vector shape facts proved within `[0, count)`) drops only the bounds
// comparison: the receiver and fixnum index checks stay.
func xaAirH2lEmitTvecRefTrap(ek any, rtn any, xOp any, iOp any, known any, constK any, knownFix any, inb any, dst any, facts any, attrs any, st any) any {
	src := xaAirH2lStSrc(st)
	brg := xaAirH2lFreshBlk(st)
	gblk := alHead(brg)
	bce := alOr(
		alAnd(inb, func() any { return (!(constK == nil)) }),
		func() any {
			return alAnd(alEq(inb, alSym("var")), func() any { return knownFix })
		},
	)
	brt := func() any { if alTruthy(bce) { return alCons(nil, alTail(brg)) }; return xaAirH2lEnsureTypeTrapBlk("bounds", src, alTail(brg)) }()
	tblk := alHead(brt)
	st1 := func() any { if alTruthy(known) { return alTail(brt) }; return xaAirH2lEmitSubtagGuard(xOp, xaAirH2lTvecSubtag(ek), gblk, src, alTail(brt)) }()
	st2 := func() any { if ((!(constK == nil)) || alTruthy(knownFix)) { return st1 }; return xaAirH2lEmitFixGuard(iOp, tblk, src, st1) }()
	cr := func() any {
		if ((constK == nil) && alEq(inb, alSym("var"))) {
			return xaAirH2lTvecVidxInb(ek, iOp, src, st2)
		} else if (constK == nil) {
			return xaAirH2lTvecVidxChk(ek, xOp, iOp, tblk, src, st2)
		} else if (!alTruthy(inb)) {
			return xaAirH2lTvecCidxChk(constK, xOp, tblk, src, st2)
		} else if alTruthy(known) {
			return nil
		} else {
			brl := xaAirH2lFreshBlk(st2)
			return alCons(alHead(brl), alCons(nil, xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(brl), nil, src), alTail(brl))))
		}
	}()
	st3 := func() any {
		if (cr == nil) {
			return st2
		} else {
			s0 := func() any { if alTruthy(bce) { return alTail(alTail(cr)) }; return xaAirH2lFinishLocalTrapBlk("bounds", tblk, src, alTail(alTail(cr))) }()
			s1 := func() any { if alTruthy(known) { return s0 }; return xaAirH2lTvecEmitTrapBlk(gblk, rtn, xOp, iOp, src, s0) }()
			return xaAirH2lOpenBlk(
				alHead(cr),
				func() any { if (nth(1, cr) == nil) { return nil }; return []any{[]any{nth(1, cr), "i64", nil}} }(),
				nil,
				s1,
			)
		}
	}()
	uiOp := func() any { if ((!(cr == nil)) && (!(nth(1, cr) == nil))) { return []any{alSym("var"), nth(1, cr)} }; return nil }()
	er := xaAirH2lTvecLoadRaw(ek, xOp, uiOp, constK, st3)
	return xaAirH2lTvecRefFinishTr(ek, er, dst, facts, attrs, alTail(er))
}

// Bounds check of a variable fixnum index: below the count, or negative and rebased by `+ n` in a cold block, it
// enters the load block, else the `bounds` trap `tblk`. An 8-byte lane compares the tagged bits against `n << 3` and
// passes them on as the byte offset. Leaves no block open; returns `(load-blk index-param . st)`.
// local
func xaAirH2lTvecVidxChk(ek any, xOp any, iOp any, tblk any, src any, st any) any {
	bitsP := xaAirH2lTvecBitsIdxP(ek)
	wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{iOp}, st)
	sr := func() any {
		if alTruthy(bitsP) {
			return wir
		} else {
			return xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 3}},
				alTail(wir),
			)
		}
	}()
	lr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 3}},
		alTail(sr),
	)
	l8r := func() any {
		if alTruthy(bitsP) {
			return xaAirH2lEmitFresh(
				"i64",
				"l.shl",
				[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), 3}},
				alTail(lr),
			)
		} else {
			return lr
		}
	}()
	cr := xaAirH2lEmitFresh(
		"b1",
		"l.ult",
		[]any{[]any{alSym("var"), alHead(sr)}, []any{alSym("var"), alHead(l8r)}},
		alTail(l8r),
	)
	brl := xaAirH2lFreshBlk(alTail(cr))
	brn := xaAirH2lFreshBlk(alTail(brl))
	st1 := func() any {
		__th_1 := alTail(brn)
		__th_2 := xaAirH2lCloseBlk(
			xaAirH2lBrTerm(alHead(cr), alHead(brl), []any{alHead(sr)}, alHead(brn), nil, src),
			__th_1,
		)
		return xaAirH2lOpenBlk(alHead(brn), nil, []any{"cold"}, __th_2)
	}()
	ur := func() any {
		if alTruthy(bitsP) {
			return xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 3}},
				st1,
			)
		} else {
			return alCons(alHead(sr), st1)
		}
	}()
	ar := xaAirH2lEmitFresh(
		"i64",
		"l.add",
		[]any{[]any{alSym("var"), alHead(ur)}, []any{alSym("var"), alHead(lr)}},
		alTail(ur),
	)
	c2r := xaAirH2lEmitFresh(
		"b1",
		"l.ult",
		[]any{[]any{alSym("var"), alHead(ar)}, []any{alSym("var"), alHead(lr)}},
		alTail(ar),
	)
	pxr := func() any {
		if alTruthy(bitsP) {
			return xaAirH2lEmitFresh(
				"i64",
				"l.shl",
				[]any{[]any{alSym("var"), alHead(ar)}, []any{alSym("imm-i"), 3}},
				alTail(c2r),
			)
		} else {
			return alCons(alHead(ar), alTail(c2r))
		}
	}()
	st2 := xaAirH2lCloseBlk(
		xaAirH2lBrTerm(alHead(c2r), alHead(brl), []any{alHead(pxr)}, tblk, nil, src),
		alTail(pxr),
	)
	pr := xaAirH2lFreshVal(st2)
	return alCons(alHead(brl), alCons(alHead(pr), alTail(pr)))
}

// Variable fixnum index proven within `[0, count)`: enter the load block with no comparison, passing the tagged bits
// for an 8-byte lane (already the byte offset) or the untagged index otherwise. Leaves no block open; returns
// `(load-blk index-param . st)` like `xa-air-h2l-tvec-vidx-chk`.
// local
func xaAirH2lTvecVidxInb(ek any, iOp any, src any, st any) any {
	wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{iOp}, st)
	sr := func() any {
		if alTruthy(xaAirH2lTvecBitsIdxP(ek)) {
			return wir
		} else {
			return xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 3}},
				alTail(wir),
			)
		}
	}()
	brl := xaAirH2lFreshBlk(alTail(sr))
	st1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(brl), []any{alHead(sr)}, src), alTail(brl))
	pr := xaAirH2lFreshVal(st1)
	return alCons(alHead(brl), alCons(alHead(pr), alTail(pr)))
}

// Bounds check of a constant non-negative index (past the count it branches to `tblk`). Leaves no block open;
// returns `(load-blk nil . st)`.
// local
func xaAirH2lTvecCidxChk(constK any, xOp any, tblk any, src any, st any) any {
	lr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 3}},
		st,
	)
	cr := xaAirH2lEmitFresh(
		"b1",
		"l.ult",
		[]any{[]any{alSym("imm-i"), constK}, []any{alSym("var"), alHead(lr)}},
		alTail(lr),
	)
	brl := xaAirH2lFreshBlk(alTail(cr))
	return alCons(alHead(brl), alCons(nil, xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(cr), alHead(brl), nil, tblk, nil, src), alTail(brl))))
}

// Cold block `tblk` of a failed receiver guard: `rtn` on the original operands raises the exact type error.
// local
func xaAirH2lTvecEmitTrapBlk(tblk any, rtn any, xOp any, iOp any, src any, st any) any {
	return xaAirH2lCloseTrapCall(rtn, xOp, iOp, src, xaAirH2lOpenBlk(tblk, nil, []any{"cold"}, st))
}

// Close the open cold block with `rtn x i`, a runtime reader call on operands it rejects (it raises and never
// returns), then `unreachable`. Shared by the typed-vector and string reads.
func xaAirH2lCloseTrapCall(rtn any, xOp any, iOp any, src any, st any) any {
	cr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, xOp, iOp}, st)
	return xaAirH2lCloseBlk(xaAirMkTerm("unreachable", nil, src, nil), alTail(cr))
}

// Finish a trap-form read in its load block: floats join the unboxed-f64 map, i32/u8 lanes become `tag0`
// fixnums directly in `dst`, and fixnum-consumed i64 lanes check 61-bit range with `l.mul.ovf` and trap `int`.
// local
func xaAirH2lTvecRefFinishTr(ek any, er any, dst any, facts any, attrs any, st any) any {
	if alEq(ek, alSym("f64")) {
		return alTail(xaAirH2lBoxF64To(alHead(er), dst, facts, attrs, st))
	} else if alEq(ek, alSym("f32")) {
		wr := xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", []any{[]any{alSym("var"), alHead(er)}}, st)
		return alTail(xaAirH2lBoxF64To(alHead(wr), dst, facts, attrs, alTail(wr)))
	} else if (alEq(ek, alSym("i64")) && alTruthy(xaSbHasP(dst, xaAirH2lStElideu64(st)))) {
		return xaWordU64PutMap(dst, alHead(er), true, st)
	} else if alEq(ek, alSym("i64")) {
		src := xaAirH2lStSrc(st)
		brt := xaAirH2lEnsureTypeTrapBlk("int", src, st)
		itblk := alHead(brt)
		sxv := xaAirH2lFreshVal(alTail(brt))
		ovv := xaAirH2lFreshVal(alTail(sxv))
		s1 := xaAirH2lEmit(
			[]any{[]any{alHead(sxv), "i64"}, []any{alHead(ovv), "b1"}},
			"l.mul.ovf",
			[]any{[]any{alSym("var"), alHead(er)}, []any{alSym("imm-i"), 8}},
			nil,
			alTail(ovv),
		)
		bro := xaAirH2lFreshBlk(s1)
		s2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ovv), itblk, nil, alHead(bro), nil, src), alTail(bro))
		s3 := xaAirH2lFinishLocalTrapBlk("int", itblk, src, s2)
		s4 := xaAirH2lOpenBlk(alHead(bro), nil, nil, s3)
		s5 := xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sxv)}},
			[]any{[]any{"tag0", true}},
			s4,
		)
		return xaAirH2lStSetKinds(s5, xaSbPut(dst, "fix", xaAirH2lStKmap(s5)), xaAirH2lStDkmap(s5))
	} else {
		xr := xaAirH2lEmitFresh(
			"i64",
			func() any { if alEq(ek, alSym("u8")) { return "l.zext" }; return "l.sext" }(),
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(er)}},
			st,
		)
		sr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(xr)}, []any{alSym("imm-i"), 3}},
			alTail(xr),
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sr)}},
			[]any{[]any{"tag0", true}},
			alTail(sr),
		)
	}
}

// Checked typed element read whose slow path may return (an i64 lane, or `at` on an unproven receiver): every
// failing check calls `rtn` in one cold block that rejoins the fast path's result.
func xaAirH2lEmitTvecRefJoin(ek any, rtn any, xOp any, iOp any, known any, constK any, knownFix any, inb any, dst any, facts any, attrs any, st any) any {
	src := xaAirH2lStSrc(st)
	brs := xaAirH2lFreshBlk(st)
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	st1 := func() any { if alTruthy(known) { return alTail(brj) }; return xaAirH2lEmitSubtagGuard(xOp, xaAirH2lTvecSubtag(ek), sblk, src, alTail(brj)) }()
	st2 := func() any { if ((!(constK == nil)) || alTruthy(knownFix)) { return st1 }; return xaAirH2lEmitFixGuard(iOp, sblk, src, st1) }()
	bitsP := alAnd((constK == nil), func() any { return xaAirH2lTvecBitsIdxP(ek) })
	uir := func() any {
		if (!(constK == nil)) {
			return alCons([]any{alSym("imm-i"), constK}, st2)
		} else {
			wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{iOp}, st2)
			sr := func() any {
				if alTruthy(bitsP) {
					return wir
				} else {
					return xaAirH2lEmitFresh(
						"i64",
						"l.sar",
						[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 3}},
						alTail(wir),
					)
				}
			}()
			return alCons([]any{alSym("var"), alHead(sr)}, alTail(sr))
		}
	}()
	uiOp := alHead(uir)
	bce := alOr(
		alAnd(inb, func() any { return (!(constK == nil)) }),
		func() any {
			return alEq(inb, alSym("var"))
		},
	)
	st3 := func() any {
		if alTruthy(bce) {
			return alTail(uir)
		} else {
			lr0 := xaAirH2lEmitFresh(
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 3}},
				alTail(uir),
			)
			lr := func() any {
				if alTruthy(bitsP) {
					return xaAirH2lEmitFresh(
						"i64",
						"l.shl",
						[]any{[]any{alSym("var"), alHead(lr0)}, []any{alSym("imm-i"), 3}},
						alTail(lr0),
					)
				} else {
					return lr0
				}
			}()
			bndr := xaAirH2lEmitFresh("b1", "l.ult", []any{uiOp, []any{alSym("var"), alHead(lr)}}, alTail(lr))
			brf := xaAirH2lFreshBlk(alTail(bndr))
			__th_1 := alTail(brf)
			__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(bndr), alHead(brf), nil, sblk, nil, src), __th_1)
			return xaAirH2lOpenBlk(alHead(brf), nil, nil, __th_2)
		}
	}()
	er := xaAirH2lTvecLoadRaw(ek, xOp, uiOp, constK, st3)
	return xaAirH2lTvecRefFinish(ek, rtn, xOp, iOp, er, sblk, jblk, src, dst, facts, attrs, alTail(er))
}

// Unbox/validate lane value `x` for packed setter of kind `ek` and emit `l.storex`. For 8-byte lanes (`f64`/`i64`),
// `i-var` holds the tagged fixnum bits (byte offset, scale 1) matching `xa-air-h2l-tvec-load-raw`.
// local
func xaAirH2lEmitPackedSetStore(ek any, v any, iVar any, x any, knownX any, fail any, src any, st any) any {
	ty := xaAirH2lTvecEty(ek)
	sc0 := xaAirH2lTvecScale(ek)
	sc := func() any { if (sc0 == 8) { return 1 }; return sc0 }()
	if alTruthy(xaAirH2lTvecFloatP(ek)) {
		fr := xaAirH2lUnboxF64Chk(x, knownX, fail, src, st)
		lane := func() any { if alEq(ek, alSym("f32")) { return xaAirH2lEmitFresh("f32", "l.cvt.f32.f64", []any{[]any{alSym("var"), alHead(fr)}}, alTail(fr)) }; return fr }()
		return xaAirH2lEmitFacts(
			nil,
			"l.storex",
			[]any{
				[]any{alSym("imm-type"), ty},
				v,
				[]any{alSym("var"), iVar},
				[]any{alSym("imm-i"), sc},
				[]any{alSym("imm-i"), 11},
				[]any{alSym("var"), alHead(lane)},
			},
			nil,
			nil,
			alTail(lane),
		)
	} else if (alEq(ek, alSym("i64")) &&
		alEq(xaAirVOpTag(x), alSym("var")) &&
		alTruthy(xaSbHasP(xaAirVOpArg1(x), xaAirH2lStElideu64(st))) &&
		(!(xaWordU64LookupSigned(x, st) == nil))) {
		return xaAirH2lEmitFacts(
			nil,
			"l.storex",
			[]any{
				[]any{alSym("imm-type"), ty},
				v,
				[]any{alSym("var"), iVar},
				[]any{alSym("imm-i"), sc},
				[]any{alSym("imm-i"), 11},
				[]any{alSym("var"), xaWordU64LookupSigned(x, st)},
			},
			nil,
			nil,
			st,
		)
	} else {
		s6 := func() any { if alTruthy(knownX) { return st }; return xaAirH2lEmitFixGuard(x, fail, src, st) }()
		xw := xaAirH2lEmitFresh("i64", "l.val.bits", []any{x}, s6)
		raw := xaAirH2lEmitFresh(
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(xw)}, []any{alSym("imm-i"), 3}},
			alTail(xw),
		)
		lane := func() any {
			if alEq(ek, alSym("u8")) {
				ok := xaAirH2lGuard(
					"l.ule",
					[]any{[]any{alSym("var"), alHead(raw)}, []any{alSym("imm-i"), 255}},
					fail,
					src,
					alTail(raw),
				)
				return xaAirH2lEmitFresh(
					"i8",
					"l.trunc",
					[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), alHead(raw)}},
					ok,
				)
			} else if alEq(ek, alSym("i32")) {
				__th_1 := xaAirH2lGuard(
					"l.ge",
					[]any{[]any{alSym("var"), alHead(raw)}, []any{alSym("imm-i"), -2147483648}},
					fail,
					src,
					alTail(raw),
				)
				__th_2 := xaAirH2lGuard(
					"l.le",
					[]any{[]any{alSym("var"), alHead(raw)}, []any{alSym("imm-i"), 2147483647}},
					fail,
					src,
					__th_1,
				)
				return xaAirH2lEmitFresh(
					"i32",
					"l.trunc",
					[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), alHead(raw)}},
					__th_2,
				)
			} else {
				return raw
			}
		}()
		return xaAirH2lEmitFacts(
			nil,
			"l.storex",
			[]any{
				[]any{alSym("imm-type"), ty},
				v,
				[]any{alSym("var"), iVar},
				[]any{alSym("imm-i"), sc},
				[]any{alSym("imm-i"), 11},
				[]any{alSym("var"), alHead(lane)},
			},
			nil,
			nil,
			alTail(lane),
		)
	}
}

// Inline certified affine packed vector setters (`rt_fbip_{i64,f64,i32,f32,u8}_vec_set`).
// Checks sandbox != 2, subtag (skipped if `known-v`), in-place ownership via `rt_w1d_vec_writable` (the nursery or
// current arena, or old space outside arenas: the exact test the FBIP routines apply, so large vectors stay inline;
// expanded inline on x86-64, zero privileged TC slot reads in user AIR!), non-negative in-bounds fixnum index, and raw
// lane value (consuming `f64-unbox-map` directly for f64/f32 so box allocation is elided). For 8-byte lanes (`i64`/`f64`),
// checks the tagged fixnum bits directly against `len << 3` and stores with scale 1, sharing the exact bounds expression
// and byte offset with `i64-vec-ref`/`f64-vec-ref`. Cold slow path re-boxes elided f64 if needed and delegates to the
// full FBIP routine for frozen/sandboxed/negative-index/fixnum-to-f64/error cases.
func xaAirH2lEmitPackedSet(ek any, args any, knownV any, knownI any, knownX any, dst any, st any) any {
	v := nth(1, args)
	idx := nth(2, args)
	x := nth(3, args)
	uvX := func() any { if alTruthy(xaAirH2lTvecFloatP(ek)) { return xaAirH2lLookupUnboxedF64(x, st) }; return nil }()
	u64X := func() any {
		if (alEq(ek, alSym("i64")) &&
			alEq(xaAirVOpTag(x), alSym("var")) &&
			alTruthy(xaSbHasP(xaAirVOpArg1(x), xaAirH2lStElideu64(st)))) {
			return xaWordU64LookupSigned(x, st)
		} else {
			return nil
		}
	}()
	bitsP := xaAirH2lTvecBitsIdxP(ek)
	src := xaAirH2lStSrc(st)
	slow := xaAirH2lFreshBlk(st)
	fail := alHead(slow)
	join := xaAirH2lFreshBlk(alTail(slow))
	sb := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		alTail(join),
	)
	s0 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(sb)}, []any{alSym("imm-i"), 2}},
		fail,
		src,
		alTail(sb),
	)
	s1 := func() any { if alTruthy(knownV) { return s0 }; return xaAirH2lEmitSubtagGuard(v, xaAirH2lTvecSubtag(ek), fail, src, s0) }()
	vw := xaAirH2lEmitFresh("i64", "l.val.bits", []any{v}, s1)
	obj := xaAirH2lEmitFresh(
		"i64",
		"l.sub",
		[]any{[]any{alSym("var"), alHead(vw)}, []any{alSym("imm-i"), 5}},
		alTail(vw),
	)
	owner := xaAirH2lEmitFresh(
		"i64",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_w1d_vec_writable"}, []any{alSym("var"), alHead(obj)}},
		alTail(obj),
	)
	s3 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(owner)}, []any{alSym("imm-i"), 0}},
		fail,
		src,
		alTail(owner),
	)
	s4 := func() any { if alTruthy(knownI) { return s3 }; return xaAirH2lEmitFixGuard(idx, fail, src, s3) }()
	iw := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idx}, s4)
	i := func() any {
		if alTruthy(bitsP) {
			return iw
		} else {
			return xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(iw)}, []any{alSym("imm-i"), 3}},
				alTail(iw),
			)
		}
	}()
	lenr0 := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, v, []any{alSym("imm-i"), 3}},
		alTail(i),
	)
	lenr := func() any {
		if alTruthy(bitsP) {
			return xaAirH2lEmitFresh(
				"i64",
				"l.shl",
				[]any{[]any{alSym("var"), alHead(lenr0)}, []any{alSym("imm-i"), 3}},
				alTail(lenr0),
			)
		} else {
			return lenr0
		}
	}()
	s5 := xaAirH2lGuard(
		"l.ult",
		[]any{[]any{alSym("var"), alHead(i)}, []any{alSym("var"), alHead(lenr)}},
		fail,
		src,
		alTail(lenr),
	)
	s7 := xaAirH2lEmitPackedSetStore(
		ek,
		v,
		alHead(i),
		x,
		alOr(knownX, func() any { return (!(uvX == nil)) }),
		fail,
		src,
		s5,
	)
	s8 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{xaAirVOpArg1(v)}, src), s7)
	s9 := xaAirH2lOpenBlk(fail, nil, []any{"cold"}, s8)
	ret := func() any {
		if (!(uvX == nil)) {
			bx := xaAirH2lBoxF64To(uvX, nil, nil, nil, s9)
			return xaAirH2lEmitFresh(
				"val",
				"call.rt",
				[]any{nth(0, args), v, idx, []any{alSym("var"), alHead(bx)}},
				alTail(bx),
			)
		} else if (!(u64X == nil)) {
			bx := xaAirH2lEmitFresh(
				"val",
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_w1d_i64_to_val"}, []any{alSym("var"), u64X}},
				s9,
			)
			return xaAirH2lEmitFresh(
				"val",
				"call.rt",
				[]any{nth(0, args), v, idx, []any{alSym("var"), alHead(bx)}},
				alTail(bx),
			)
		} else {
			return xaAirH2lEmitFresh("val", "call.rt", args, s9)
		}
	}()
	s10 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(ret)}, src), alTail(ret))
	return xaAirH2lOpenBlk(alHead(join), []any{[]any{dst, "val", nil}}, nil, s10)
}

// Reserved data-kinds key of the certificate table (a leading space keeps it apart from every legal data name).
func xaAirWproofTblKey() any {
	return " wproof"
}

// Certificate table (function name -> entry) that `data-kinds` carries, or nil when the module has none.
func xaAirWproofTbl(dk any) any {
	if (dk == nil) {
		return nil
	} else {
		return xaSbGetVal(xaAirWproofTblKey(), dk)
	}
}

// Name of the guard-free twin of function `nm`.
func xaAirWproofTwinName(nm any) any {
	return alCat("__air_u_", nm)
}

// True for a worker symbol only a certified direct call may name: a twin (`__air_u_`) or an unchecked f64 worker.
func xaAirWproofWorkerSymP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alOr(stringEqAt(s, 0, "__air_u_"), func() any { return stringEqAt(s, 0, "__air_lamu_") })
		},
	)
}

// Checked same-rep partner of worker symbol `s` (a twin's `<name>`, the raw-only `__air_lam_<name>_f64` of an
// unchecked f64 worker), else nil.
func xaAirWproofPartner(s any) any {
	if (!stringp(s)) {
		return nil
	} else if alTruthy(stringEqAt(s, 0, "__air_u_")) {
		return alSub(s, 8, alLen(s))
	} else if alTruthy(stringEqAt(s, 0, "__air_lamu_")) {
		return alCat("__air_lam_", alSub(s, 11, alLen(s)))
	} else {
		return nil
	}
}

// True when `n` is a canonical constant `K` the schema and the Pillar C arithmetic bound both accept.
func xaAirWproofKOkP(n any) any {
	return xaAirLinOkP(n)
}

// True when `c` is a peer coefficient `1 <= C <= 2^16`.
func xaAirWproofCOkP(c any) any {
	return alAnd(xaAirLinOkP(c), func() any { return ((c >= 1) && (c <= 65536)) })
}

// Insert `(k . c)` into the index-sorted term list `ts` (merging an equal index, dropping a zero sum); `acc` holds
// the passed smaller terms in reverse.
func xaAirWproofInsTerm(k any, c any, ts any, acc any) any {
	if (ts == nil) {
		return xaRevPrepend(acc, []any{alCons(k, c)})
	} else if (alHead(alHead(ts)) == k) {
		nc := (c + alTail(alHead(ts)))
		if (nc == 0) {
			return xaRevPrepend(acc, alTail(ts))
		} else {
			return xaRevPrepend(acc, alCons(alCons(k, nc), alTail(ts)))
		}
	} else if (k < alHead(alHead(ts))) {
		return xaRevPrepend(acc, alCons(alCons(k, c), ts))
	} else {
		return xaAirWproofInsTerm(k, c, alTail(ts), alCons(alHead(ts), acc))
	}
}

// Terms `ts` renamed through `ren` (root -> index; nil keeps indices) and sorted, or 'bad for an unmapped root or a
// coefficient outside the Pillar C bound.
func xaAirWproofCanonLoop(ts any, ren any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		k0 := alHead(alHead(ts))
		k := func() any { if (ren == nil) { return k0 }; return xaSbGetVal(k0, ren) }()
		c := alTail(alHead(ts))
		if ((!numberp(k)) || (!alTruthy(xaAirLinOkP(c)))) {
			return alSym("bad")
		} else {
			return xaAirWproofCanonLoop(alTail(ts), ren, xaAirWproofInsTerm(k, c, acc, nil))
		}
	}
}

// Pillar C canonical form of normal form `e` (`(c0 . ((root . c) ...))`) after renaming roots through the peer map
// `ren` and sorting the terms by index: nil when a root has no peer or a constant or coefficient leaves the
// xa-air-lin-ok-p bound. Two facts are equal exactly when their canonical forms are `equal`.
func xaAirWproofLinCanon(e any, ren any) any {
	if ((e == nil) || (!alTruthy(xaAirLinOkP(alHead(e))))) {
		return nil
	} else {
		ts := xaAirWproofCanonLoop(alTail(e), ren, nil)
		if alEq(ts, alSym("bad")) {
			return nil
		} else {
			return alCons(alHead(e), ts)
		}
	}
}

// Coefficient of `root` in the Pillar C term list `ts`, 0 when absent.
func xaAirWproofCoef(root any, ts any) any {
	if (ts == nil) {
		return 0
	} else if alEqual(alHead(alHead(ts)), root) {
		return alTail(alHead(ts))
	} else {
		return xaAirWproofCoef(root, alTail(ts))
	}
}

// Peer terms of `len(r) = sign*(rest)` for the solved position `i`: each other root of `ts` mapped to its argument
// position through `pos` with coefficient `sign*c` (which must be a valid peer coefficient), sorted; 'bad otherwise.
func xaAirWproofSolveTerms(ts any, r any, sign any, pos any, i any, acc any) any {
	if (ts == nil) {
		return acc
	} else if alEqual(alHead(alHead(ts)), r) {
		return xaAirWproofSolveTerms(alTail(ts), r, sign, pos, i, acc)
	} else {
		j := xaSbGetVal(alHead(alHead(ts)), pos)
		c := (sign * alTail(alHead(ts)))
		if ((!numberp(j)) || (j == i) || (!alTruthy(xaAirWproofCOkP(c)))) {
			return alSym("bad")
		} else {
			return xaAirWproofSolveTerms(alTail(ts), r, sign, pos, i, xaAirWproofInsTerm(j, c, acc, nil))
		}
	}
}

// Fact `(i . (K . terms))` the exact relation `d = 0` (a normal form over length roots) gives the parameter at
// position `i` whose argument root is `r`, peers mapped through `pos` (root -> first position): solvable only when
// `r` has coefficient +-1, every peer coefficient is in `1 .. 2^16`, at most 4 peers, and `K >= 0` without peers.
func xaAirWproofSolveAt(d any, r any, i any, pos any) any {
	a := xaAirWproofCoef(r, alTail(d))
	if (!((a == 1) || (a == -1))) {
		return nil
	} else {
		sign := func() any { if (a == 1) { return -1 }; return 1 }()
		k := (sign * alHead(d))
		cn := xaAirWproofSolveTerms(alTail(d), r, sign, pos, i, nil)
		if alEq(cn, alSym("bad")) {
			return nil
		} else if (!alTruthy(xaAirWproofKOkP(k))) {
			return nil
		} else if ((cn == nil) && (k < 0)) {
			return nil
		} else if (xaListLen(cn) > 4) {
			return nil
		} else {
			return alCons(i, alCons(k, cn))
		}
	}
}

// Member test of a canonical `(I . canon)` fact in `fs`.
func xaAirWproofFactMemP(f any, fs any) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alHead(fs), f) {
		return true
	} else {
		return xaAirWproofFactMemP(f, alTail(fs))
	}
}

// Facts of `a` that `b` also holds, in `a`'s order.
func xaAirWproofFactsAnd(a any, b any, acc any) any {
	if (a == nil) {
		return reverse(acc)
	} else if alTruthy(xaAirWproofFactMemP(alHead(a), b)) {
		return xaAirWproofFactsAnd(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaAirWproofFactsAnd(alTail(a), b, acc)
	}
}

// True when every fact of `need` is in `have`.
func xaAirWproofFactsSubP(need any, have any) any {
	if (need == nil) {
		return true
	} else if alTruthy(xaAirWproofFactMemP(alHead(need), have)) {
		return xaAirWproofFactsSubP(alTail(need), have)
	} else {
		return nil
	}
}

// `fs` with each fact of `xs` it lacks appended (at most 16 facts are kept).
func xaAirWproofFactsUnion(fs any, xs any) any {
	if ((xs == nil) || (xaListLen(fs) >= 16)) {
		return fs
	} else if alTruthy(xaAirWproofFactMemP(alHead(xs), fs)) {
		return xaAirWproofFactsUnion(fs, alTail(xs))
	} else {
		return xaAirWproofFactsUnion(xaAppendFast(fs, []any{alHead(xs)}), alTail(xs))
	}
}

// Map from each argument root of `roots` (a list, position order) to its first position.
func xaAirWproofPosMap(roots any, i any, acc any) any {
	if (roots == nil) {
		return acc
	} else if (stringp(alHead(roots)) && (!(alTruthy(xaSbHasP(alHead(roots), acc))))) {
		return xaAirWproofPosMap(alTail(roots), alWrap((i + 1)), xaSbPut(alHead(roots), i, acc))
	} else {
		return xaAirWproofPosMap(alTail(roots), alWrap((i + 1)), acc)
	}
}

// Facts the relation `d = 0` gives every argument position `i..` of `rs` (remaining roots), consed onto `acc`.
func xaAirWproofSolveRel(d any, rs any, i any, pos any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		f := func() any { if stringp(alHead(rs)) { return xaAirWproofSolveAt(d, alHead(rs), i, pos) }; return nil }()
		return xaAirWproofSolveRel(
			d,
			alTail(rs),
			alWrap((i + 1)),
			pos,
			func() any { if ((f == nil) || alTruthy(xaAirWproofFactMemP(f, acc))) { return acc }; return alCons(f, acc) }(),
		)
	}
}

// Facts every relation of `rels` gives the argument roots `roots` of one site.
func xaAirWproofSolveRels(rels any, roots any, pos any, acc any) any {
	if (rels == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofSolveRels(
			alTail(rels),
			roots,
			pos,
			xaAirWproofSolveRel(alHead(rels), roots, 0, pos, acc),
		)
	}
}

// True when the relations `d1 = 0` and `d2 = 0` are the same equation (`d1 = d2` or `d1 = -d2` exactly).
func xaAirWproofRelEqP(d1 any, d2 any) any {
	if ((d1 == nil) || (d2 == nil)) {
		return nil
	} else {
		a := xaAirLinSub(d1, d2, 0)
		b := xaAirLinSub(d1, xaAirLinSub(alCons(0, nil), d2, 0), 0)
		return ((pairp(a) && (alHead(a) == 0) && (alTail(a) == nil)) ||
			(pairp(b) && (alHead(b) == 0) && (alTail(b) == nil)))
	}
}

// Member test of relation `d` in `ds` (as the same equation).
func xaAirWproofRelMemP(d any, ds any) any {
	if (ds == nil) {
		return nil
	} else if alTruthy(xaAirWproofRelEqP(d, alHead(ds))) {
		return true
	} else {
		return xaAirWproofRelMemP(d, alTail(ds))
	}
}

// Relations of `a` that `b` also holds.
func xaAirWproofRelsAnd(a any, b any, acc any) any {
	if (a == nil) {
		return reverse(acc)
	} else if alTruthy(xaAirWproofRelMemP(alHead(a), b)) {
		return xaAirWproofRelsAnd(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaAirWproofRelsAnd(alTail(a), b, acc)
	}
}

// `a` with each relation of `xs` it lacks appended, keeping at most 16 relations.
func xaAirWproofRelsUnion(a any, xs any) any {
	if ((xs == nil) || (xaListLen(a) >= 16)) {
		return a
	} else if ((alHead(xs) == nil) ||
		(alTail(alHead(xs)) == nil) ||
		alTruthy(xaAirWproofRelMemP(alHead(xs), a))) {
		return xaAirWproofRelsUnion(a, alTail(xs))
	} else {
		return xaAirWproofRelsUnion(xaAppendFast(a, []any{alHead(xs)}), alTail(xs))
	}
}

// Named fact of canonical form `cn`: `("len-lin" K (C peer) ...)`, peers named through parameter list `ps`, or
// `("shape" S)` for a `shape` fact.
func xaAirWproofNamedFact(cn any, ps any) any {
	if alTruthy(xaAirWproofShapeP(cn)) {
		return []any{"shape", nth(1, cn)}
	} else {
		return alCons("len-lin", alCons(alHead(cn), xaAirWproofNamedTerms(alTail(cn), ps, nil)))
	}
}

// `(C name)` peer terms of canonical terms `ts`, named through parameter list `ps`.
func xaAirWproofNamedTerms(ts any, ps any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofNamedTerms(
			alTail(ts),
			ps,
			alCons([]any{alTail(alHead(ts)), xaAirVParamName(nth(alHead(alHead(ts)), ps))}, acc),
		)
	}
}

// Refine/check substitution of the instructions `i..n-1` (`h.refine` and `h.check` results map to their source).
func xaAirWproofSubstInsts(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		src := func() any {
			if (alEqual(op, "h.refine") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return xaAirVOpArg1(alHead(args))
			} else if (alEqual(op, "h.check") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
				return xaAirVOpArg1(nth(1, args))
			} else {
				return nil
			}
		}()
		return xaAirWproofSubstInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (stringp(src) && pairp(dsts) && (alTail(dsts) == nil)) { return xaSbPut(alHead(alHead(dsts)), src, acc) }; return acc }(),
		)
	}
}

// Length-read map of the instructions `i..n-1`: result name -> `(root . kind)` by H2L's own read classification.
func xaAirWproofLenofInsts(insts any, i any, n any, subst any, valtbl any, blocks any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		desc := xaAirH2lVsDesc(alStr(xaAirInstOp(ins)), ins, subst, valtbl, blocks)
		kt := func() any { if (desc == nil) { return nil }; return xaAirH2lVsTagKt(alHead(desc)) }()
		return xaAirWproofLenofInsts(
			insts,
			alWrap((i + 1)),
			n,
			subst,
			valtbl,
			blocks,
			func() any { if (kt == nil) { return acc }; return xaSbPut(alHead(alHead(xaAirInstDsts(ins))), alCons(nth(1, desc), kt), acc) }(),
		)
	}
}

// `subst` over every block of `blocks` from index `b` (no length-read scan).
// local
func xaAirWproofScanSubstBlks(blocks any, b any, nb any, subst any) any {
	if (b >= nb) {
		return subst
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirWproofScanSubstBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirWproofSubstInsts(insts, 0, alLen(insts), subst),
		)
	}
}

// `lenof` over every block of `blocks` from index `b` using precomputed substitution `subst`.
// local
func xaAirWproofScanLenofBlks(blocks any, b any, nb any, valtbl any, subst any, lenof any) any {
	if (b >= nb) {
		return lenof
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirWproofScanLenofBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			valtbl,
			subst,
			xaAirWproofLenofInsts(insts, 0, alLen(insts), subst, valtbl, blocks, lenof),
		)
	}
}

// Analysis record `(vec fn blocks valtbl subst lenof preds rpo idom ctx ws succs dag-rnv)` of an AIR-H function; the
// substitution, length map, dense successor vector, and DAG rank vector are computed once before any query.
func xaAirWproofHInfo(fn any) any {
	return xaAirWproofHInfoOpts(fn, true, true)
}

// Exact Pillar C normal form of AIR-H operand `op` in the function of analysis record `fi`, or nil.
func xaAirWproofHEval(fi any, op any) any {
	return xaAirLinEvalStk(
		[]any{[]any{1, op, 0}},
		0,
		nil,
		0,
		alVecRef(fi, 3),
		alVecRef(fi, 2),
		alVecRef(fi, 1),
		alVecRef(fi, 4),
	)
}

// True for a runtime routine that writes no heap memory a witness depends on (the ACR poll `rt_acr_poll` only yields).
func xaAirWproofSafeRtP(cn any) any {
	return alOr(
		alEqual(cn, "rt_b_len"),
		func() any {
			return alOr(
				xaAirH2lVsTlenRtP(cn),
				func() any {
					return alOr(
						alEqual(cn, "rt_b_add"),
						func() any {
							return alOr(
								alEqual(cn, "rt_b_sub"),
								func() any {
									return alOr(
										alEqual(cn, "rt_b_mul"),
										func() any {
											return alOr(
												alEqual(cn, "rt_b_num_eq"),
												func() any {
													return alOr(
														alEqual(cn, "rt_b_lt"),
														func() any {
															return alOr(
																alEqual(cn, "rt_b_le"),
																func() any {
																	return alOr(
																		alEqual(cn, "rt_b_gt"),
																		func() any {
																			return alOr(
																				alEqual(cn, "rt_b_ge"),
																				func() any {
																					return alOr(
																						alEqual(cn, "rt_b_at"),
																						func() any {
																							return alOr(
																								xaAirH2lVsTrefRtP(cn),
																								func() any {
																									return alOr(
																										xaAirWproofMakeRtP(cn),
																										func() any {
																											return (alEqual(cn, "rt_add2") ||
																												alEqual(cn, "rt_sub2") ||
																												alEqual(cn, "rt_mul2") ||
																												alEqual(cn, "rt_b_vec_ref") ||
																												alEqual(cn, "rt_b_f64_add") ||
																												alEqual(cn, "rt_b_f64_sub") ||
																												alEqual(cn, "rt_b_f64_mul") ||
																												alEqual(cn, "rt_b_f64_div") ||
																												alEqual(cn, "rt_acr_poll"))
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

// True for a packed or plain vector constructor routine whose result has exactly its first argument's length.
func xaAirWproofMakeRtP(cn any) any {
	return (alEqual(cn, "rt_b_f64_vec_make") ||
		alEqual(cn, "rt_b_i64_vec_make") ||
		alEqual(cn, "rt_b_f32_vec_make") ||
		alEqual(cn, "rt_b_i32_vec_make") ||
		alEqual(cn, "rt_b_u8_vec_make"))
}

// True when AIR-H or AIR-L instruction `ins` cannot invalidate a length relation: no direct, closure or unknown
// runtime call, no FBIP reuse, and no heap `write` in its op-table effect mask.
func xaAirWproofSafeInstP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	info := xaAirOpInfo(op)
	if alEqual(op, "call.rt") {
		return alAnd(
			pairp(args),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
					func() any {
						return xaAirWproofSafeRtP(alStr(xaAirVOpArg1(alHead(args))))
					},
				)
			},
		)
	} else if (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.clo") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "h.mv.call")) {
		return nil
	} else if (info == nil) {
		return nil
	} else if (!(numberp(nth(4, info)))) {
		return nil
	} else {
		return ((nth(4, info) & 2) == 0)
	}
}

// True when instructions `i..n-1` are all kill-free.
func xaAirWproofSafeInstsP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirWproofSafeInstP(alVecRef(insts, i))) {
		return xaAirWproofSafeInstsP(insts, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Relations that `br` condition `c-op` having value `truth` establishes on AIR-H: a true `h.num.eq A B` gives the
// exact `eval(A) - eval(B) = 0` when both sides normalize (exact promoting arithmetic only; `h.fx.*`, `h.eq` and
// ordered comparisons give none).
func xaAirWproofHCondRels(fi any, cOp any, truth any) any {
	ins := func() any { if (alTruthy(truth) && alEq(xaAirVOpTag(cOp), alSym("var"))) { return xaAirH2lVsDefInst(xaAirVOpArg1(cOp), alVecRef(fi, 2), alVecRef(fi, 1)) }; return nil }()
	if ((ins == nil) ||
		(!(alEqual(alStr(xaAirInstOp(ins)), "h.num.eq"))) ||
		(!(xaListLen(xaAirInstArgs(ins)) == 2))) {
		return nil
	} else {
		ea := xaAirWproofHEval(fi, nth(0, xaAirInstArgs(ins)))
		eb := func() any { if (ea == nil) { return nil }; return xaAirWproofHEval(fi, nth(1, xaAirInstArgs(ins))) }()
		d := func() any { if (eb == nil) { return nil }; return xaAirLinSub(ea, eb, 0) }()
		if (pairp(d) && pairp(alTail(d))) {
			return []any{d}
		} else {
			return nil
		}
	}
}

// Truth value the edge from `br` terminator arguments `targs` into the block named `bname` gives the condition:
// 't on the true target only, 'f on the false target only, else nil.
func xaAirWproofEdgeTruth(targs any, bname any) any {
	if ((!(xaListLen(targs) == 3)) ||
		(!(alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")))) ||
		(!(alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref"))))) {
		return nil
	} else {
		tn := nth(1, nth(1, targs))
		fname := nth(1, nth(2, targs))
		if (alEqual(tn, bname) && (!(alEqual(fname, bname)))) {
			return true
		} else if (alEqual(fname, bname) && (!(alEqual(tn, bname)))) {
			return alSym("f")
		} else {
			return nil
		}
	}
}

// Relations the edge from block `p` into block `x` establishes (its `br` condition), read by the AIR-L patterns when
// `lvl` is set and by the AIR-H `h.num.eq` reader otherwise; none unless every witness origin of the condition (its
// length reads and their operands) reaches the branch kill-free, so a length read before a kill is never current.
func xaAirWproofEdgeRels(fi any, p any, x any, lvl any) any {
	blocks := alVecRef(fi, 1)
	term := xaAirBlkTerm(alVecRef(blocks, p))
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	tr := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) { return xaAirWproofEdgeTruth(targs, xaAirBlkName(alVecRef(blocks, x))) }; return nil }()
	rs := func() any {
		if (tr == nil) {
			return nil
		} else if alTruthy(lvl) {
			return xaAirWproofLCondRels(fi, nth(0, targs), alEq(tr, true))
		} else {
			return xaAirWproofHCondRels(fi, nth(0, targs), alEq(tr, true))
		}
	}()
	if (pairp(rs) && alTruthy(xaAirWproofOpsKfP(fi, lvl, []any{nth(0, targs)}, p, -1))) {
		return rs
	} else {
		return nil
	}
}

// Entry relations of block `x` from its predecessors `ps` given the entry relations `ins` (block -> list) of the
// blocks already walked; 'none when a predecessor is not walked yet (a back edge), else the intersection over every
// predecessor edge of `in(p)` plus the relation its branch establishes, both dropped when `p` holds a kill (the
// compared lengths may change before the branch).
func xaAirWproofPredsRels(fi any, ps any, x any, ins any, lvl any, acc any, first any) any {
	if (ps == nil) {
		return acc
	} else {
		p := alHead(ps)
		if (!(alHas(ins, p))) {
			return alSym("none")
		} else {
			blk := alVecRef(alVecRef(fi, 1), p)
			insts := xaAirBlkInsts(blk)
			safe := xaAirWproofSafeInstsP(insts, 0, alLen(insts))
			out := func() any { if alTruthy(safe) { return xaAirWproofRelsUnion(alGet(ins, p), xaAirWproofEdgeRels(fi, p, x, lvl)) }; return nil }()
			return xaAirWproofPredsRels(
				fi,
				alTail(ps),
				x,
				ins,
				lvl,
				func() any { if alTruthy(first) { return out }; return xaAirWproofRelsAnd(acc, out, nil) }(),
				nil,
			)
		}
	}
}

// Forward dataflow over the reverse postorder `rpo`: entry relations of every reached block (`in`, block -> list);
// the entry block and a block entered by an unwalked back edge start with none.
func xaAirWproofRelsWalk(fi any, rpo any, lvl any, ins any) any {
	if (rpo == nil) {
		return ins
	} else {
		x := alHead(rpo)
		ps := alGet(alVecRef(fi, 5), x)
		r := func() any { if ((x == 0) || (ps == nil)) { return nil }; return xaAirWproofPredsRels(fi, ps, x, ins, lvl, nil, true) }()
		return xaAirWproofRelsWalk(
			fi,
			alTail(rpo),
			lvl,
			alPut(ins, x, func() any { if alEq(r, alSym("none")) { return nil }; return r }()),
		)
	}
}

// W1 relation of the value `r` an AIR-H constructor defines: `len(r) = eval(N)` for `*-vec-make N fill`, `len(r) = k`
// for a `k`-element `h.vec.new`; nil otherwise.
func xaAirWproofHCtorRel(fi any, r any) any {
	ins := xaAirH2lVsDefInst(r, alVecRef(fi, 2), alVecRef(fi, 1))
	op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if alEqual(op, "h.vec.new") {
		return alCons((0 - xaListLen(args)), []any{alCons(r, 1)})
	} else if (alEqual(op, "call.rt") &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		alTruthy(xaAirWproofMakeRtP(alStr(xaAirVOpArg1(alHead(args)))))) {
		en := xaAirWproofHEval(fi, nth(1, args))
		if (en == nil) {
			return nil
		} else {
			return xaAirLinSub(alCons(0, []any{alCons(r, 1)}), en, 0)
		}
	} else {
		return nil
	}
}

// W1 relations of every argument root of `roots` whose constructor and length operands reach the site before
// instruction `i` of block `b` kill-free.
func xaAirWproofCtorRels(fi any, roots any, lvl any, b any, i any, acc any) any {
	if (roots == nil) {
		return acc
	} else {
		d0 := func() any {
			if (!stringp(alHead(roots))) {
				return nil
			} else if alTruthy(lvl) {
				return xaAirWproofLCtorRel(fi, alHead(roots))
			} else {
				return xaAirWproofHCtorRel(fi, alHead(roots))
			}
		}()
		d := func() any {
			if (pairp(d0) &&
				alTruthy(xaAirWproofOpsKfP(fi, lvl, []any{[]any{alSym("var"), alHead(roots)}}, b, i))) {
				return d0
			} else {
				return nil
			}
		}()
		return xaAirWproofCtorRels(
			fi,
			alTail(roots),
			lvl,
			b,
			i,
			func() any { if (d == nil) { return acc }; return xaAirWproofRelsUnion(acc, []any{d}) }(),
		)
	}
}

// Argument roots of call operands `args` (position order): the substituted SSA name of a `var`, else nil.
func xaAirWproofArgRoots(args any, subst any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofArgRoots(alTail(args), subst, alCons(xaAirH2lVsRoot(alHead(args), subst), acc))
	}
}

// W1/W2 facts at the call in block `b` before instruction `i` (`-1` for terminator), skipping `shape-raw` when
// `need-shape-p` is nil (the callee has no struct shape needs).
// local
func xaAirWproofSiteFactsOpt(fi any, b any, i any, args any, ins any, lvl any, needShapeP any) any {
	insts := xaAirBlkInsts(alVecRef(alVecRef(fi, 1), b))
	upto := func() any { if (i < 0) { return alLen(insts) }; return i }()
	roots := xaAirWproofArgRoots(args, alVecRef(fi, 3), nil)
	pos := xaAirWproofPosMap(roots, 0, map[any]any{})
	r0 := func() any { if alTruthy(xaAirWproofSafeInstsP(insts, 0, upto)) { return alGet(ins, b) }; return nil }()
	rels := xaAirWproofCtorRels(fi, roots, lvl, b, i, r0)
	base := xaAirWproofSolveRels(rels, roots, pos, nil)
	if alTruthy(needShapeP) {
		return xaAirWproofShapeRaw(fi, roots, lvl, b, i, 0, base)
	} else {
		return base
	}
}

// W1/W2 facts at the call in block `b` whose instructions before position `i` (all of them for a terminator, `i` =
// -1) must be kill-free, with argument operands `args`, given the entry relations `ins` of the walk: the solved
// `len-lin` facts and, per argument, the raw `shape` atoms its constructor and dominating guards establish.
func xaAirWproofSiteFacts(fi any, b any, i any, args any, ins any, lvl any) any {
	return xaAirWproofSiteFactsOpt(fi, b, i, args, ins, lvl, true)
}

// Scan `insts[i..n)` collecting module call sites and witness-source bitmask (1: `h.num.eq`, 2: len ctor, 4: callee in `nm`).
// local
func xaAirWproofInstSitesFl(insts any, i int64, n int64, b int64, names any, nm any, acc any, fl int64) any {
	if (i >= n) {
		return alCons(acc, fl)
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		cn := func() any { if (alEqual(op, "call") || alEqual(op, "call.u")) { return xaAirVCalleeName(args) }; return nil }()
		hit := alAnd(
			stringp(cn),
			func() any {
				return alAnd(
					xaSbHasP(cn, names),
					func() any {
						return alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))
					},
				)
			},
		)
		f1 := func() any {
			if alEqual(op, "h.num.eq") {
				return (fl | 1)
			} else if (alEqual(op, "h.vec.new") ||
				(alEqual(op, "call.rt") &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
					alTruthy(xaAirWproofMakeRtP(alStr(xaAirVOpArg1(alHead(args))))))) {
				return (fl | 2)
			} else {
				return fl
			}
		}()
		f2 := func() any { if (alTruthy(hit) && ((f1 & 4) == 0) && (!(alGet(nm, cn) == nil))) { return (f1 | 4) }; return f1 }()
		return xaAirWproofInstSitesFl(
			insts,
			alWrap((i + 1)),
			n,
			b,
			names,
			nm,
			func() any { if alTruthy(hit) { return alCons([]any{b, i, cn, alTail(args)}, acc) }; return acc }(),
			f2,
		)
	}
}

// Scan blocks `b..nb-1` collecting `(sites . flags)` in one pass for `xa-air-wproof-fn-sites`.
// local
func xaAirWproofBlkSitesFl(blocks any, b int64, nb int64, names any, nm any, acc any, fl int64) any {
	if (b >= nb) {
		return alCons(reverse(acc), fl)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirWproofInstSitesFl(insts, 0, alLen(insts), b, names, nm, acc, fl)
		a1 := alHead(r)
		f1 := alTail(r)
		term := xaAirBlkTerm(blk)
		top := func() any {
			if (term == nil) {
				return ""
			} else {
				o := xaAirTermOp(term)
				if stringp(o) {
					return o
				} else {
					return alStr(o)
				}
			}
		}()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		cn := func() any { if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) { return xaAirVCalleeName(targs) }; return nil }()
		hit := alAnd(
			stringp(cn),
			func() any {
				return alAnd(
					xaSbHasP(cn, names),
					func() any {
						return alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))
					},
				)
			},
		)
		f2 := func() any { if (alTruthy(hit) && ((f1 & 4) == 0) && (!(alGet(nm, cn) == nil))) { return (f1 | 4) }; return f1 }()
		return xaAirWproofBlkSitesFl(
			blocks,
			alWrap((b + 1)),
			nb,
			names,
			nm,
			func() any { if alTruthy(hit) { return alCons([]any{b, -1, cn, alTail(targs)}, a1) }; return a1 }(),
			f2,
		)
	}
}

// Attach nil facts to every site in `ss` when the caller has neither W1/W2 length sources nor any shape-needing callee.
// local
func xaAirWproofNilSites(ss any, acc any) any {
	if (ss == nil) {
		return reverse(acc)
	} else {
		s := alHead(ss)
		return xaAirWproofNilSites(
			alTail(ss),
			alCons([]any{alVecRef(s, 0), alVecRef(s, 1), alVecRef(s, 2), alVecRef(s, 3), nil}, acc),
		)
	}
}

// Sites of one function with their W1/W2 facts: `(vec b i callee args facts)`; `nm` maps a callee to the `shape`
// facts its struct guards need (xa-air-wproof-shape-needs).
func xaAirWproofFnSites(fn any, names any, nm any) any {
	blocks := xaAirFnBlocks(fn)
	sr := xaAirWproofBlkSitesFl(blocks, 0, alLen(blocks), names, nm, nil, 0)
	ss := alHead(sr)
	fl := alTail(sr)
	if (ss == nil) {
		return nil
	} else if (fl == 0) {
		return xaAirWproofNilSites(ss, nil)
	} else {
		hasEq := (!((fl & 1) == 0))
		hasLen := (!((fl & 3) == 0))
		hasSh := (!((fl & 4) == 0))
		fi := xaAirWproofHInfoOpts(fn, hasEq, hasSh)
		ins := func() any { if alTruthy(hasEq) { return xaAirWproofRelsWalk(fi, alVecRef(fi, 6), nil, map[any]any{}) }; return map[any]any{} }()
		return xaAirWproofSitesFactsFl(fi, ss, ins, nm, hasLen, nil)
	}
}

// Attach the W1/W2 facts of each site of `ss`, skipping length solving when `has-len` is nil and skipping `shape-raw`
// when the callee declares no struct shape needs in `nm`.
// local
func xaAirWproofSitesFactsFl(fi any, ss any, ins any, nm any, hasLen any, acc any) any {
	if (ss == nil) {
		return reverse(acc)
	} else {
		s := alHead(ss)
		cneeds := alGet(nm, alVecRef(s, 2))
		fs := func() any {
			if alTruthy(hasLen) {
				return xaAirWproofSiteFactsOpt(
					fi,
					alVecRef(s, 0),
					alVecRef(s, 1),
					alVecRef(s, 3),
					ins,
					nil,
					(!(cneeds == nil)),
				)
			} else if (cneeds == nil) {
				return nil
			} else {
				return xaAirWproofShapeRaw(
					fi,
					xaAirWproofArgRoots(alVecRef(s, 3), alVecRef(fi, 3), nil),
					nil,
					alVecRef(s, 0),
					alVecRef(s, 1),
					0,
					nil,
				)
			}
		}()
		return xaAirWproofSitesFactsFl(
			fi,
			alTail(ss),
			ins,
			nm,
			hasLen,
			alCons([]any{
				alVecRef(s, 0),
				alVecRef(s, 1),
				alVecRef(s, 2),
				alVecRef(s, 3),
				func() any { if (cneeds == nil) { return fs }; return xaAirWproofFactsUnion(fs, xaAirWproofShapeUp(cneeds, fs, nil)) }(),
			}, acc),
		)
	}
}

// Candidate entry facts per callee: the intersection of the facts of every site that witnesses at least one, over
// the site lists `sl` (`(caller . sites)`), into `em` (callee -> facts).
func xaAirWproofEntryFacts(sl any, em any) any {
	if (sl == nil) {
		return em
	} else {
		return xaAirWproofEntryFacts(alTail(sl), xaAirWproofEntrySites(alTail(alHead(sl)), em))
	}
}

// Fold the sites `ss` of one caller into the candidate entry-fact map `em`.
func xaAirWproofEntrySites(ss any, em any) any {
	if (ss == nil) {
		return em
	} else {
		s := alHead(ss)
		f := alVecRef(s, 2)
		fs := xaAirWproofCooked(alVecRef(s, 4), nil)
		cur := alGet(em, f)
		return xaAirWproofEntrySites(
			alTail(ss),
			func() any {
				if (fs == nil) {
					return em
				} else if (cur == nil) {
					return alPut(em, f, alCons(alSym("set"), fs))
				} else {
					return alPut(em, f, alCons(alSym("set"), xaAirWproofFactsAnd(alTail(cur), fs, nil)))
				}
			}(),
		)
	}
}

// True when argument `j` of every edge into block 0 (the loop back edges of a self-tail-recursive body) is the
// block-0 parameter `pn` itself, so an entry fact on it holds on every iteration.
func xaAirWproofBackIdP(blocks any, b any, nb any, bname any, j any, pn any) any {
	if (b >= nb) {
		return true
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		eds := func() any { if (term == nil) { return nil }; return xaAirWproofEdgesTo(xaAirTermArgs(term), bname, nil) }()
		if alTruthy(xaAirWproofArgsIdP(eds, j, pn)) {
			return xaAirWproofBackIdP(blocks, alWrap((b + 1)), nb, bname, j, pn)
		} else {
			return nil
		}
	}
}

// Argument lists of the `blk-ref` operands of `ops` (switch arms included) that target the block named `bname`.
func xaAirWproofEdgesTo(ops any, bname any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		o := alHead(ops)
		if (alEq(xaAirVOpTag(o), alSym("blk-ref")) && alEqual(nth(1, o), bname)) {
			return xaAirWproofEdgesTo(alTail(ops), bname, alCons(nth(2, o), acc))
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaAirWproofEdgesTo(alCons(nth(2, o), alTail(ops)), bname, acc)
		} else {
			return xaAirWproofEdgesTo(alTail(ops), bname, acc)
		}
	}
}

// True when argument `j` of every argument list of `eds` is the variable `pn`.
func xaAirWproofArgsIdP(eds any, j any, pn any) any {
	if (eds == nil) {
		return true
	} else if ((j < xaListLen(alHead(eds))) &&
		alEq(xaAirVOpTag(nth(j, alHead(eds))), alSym("var")) &&
		alEqual(xaAirVOpArg1(nth(j, alHead(eds))), pn)) {
		return xaAirWproofArgsIdP(alTail(eds), j, pn)
	} else {
		return nil
	}
}

// True when fact `(I . (K . terms))` (or a `shape` fact on `I`) fits callee `fn`: every named position is a `val`
// entry parameter that each back edge into block 0 passes unchanged.
func xaAirWproofFactFitsP(f any, fn any) any {
	return xaAirWproofIdxsFitP(
		func() any { if alTruthy(xaAirWproofShapeP(alTail(f))) { return []any{alHead(f)} }; return alCons(alHead(f), xaAirWproofTermIdxs(alTail(alTail(f)), nil)) }(),
		fn,
	)
}

// Indices of canonical terms `ts`.
func xaAirWproofTermIdxs(ts any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofTermIdxs(alTail(ts), alCons(alHead(alHead(ts)), acc))
	}
}

// True when every index of `js` names a `val` block-0 parameter of `fn` that block 0's back edges keep.
func xaAirWproofIdxsFitP(js any, fn any) any {
	if (js == nil) {
		return true
	} else {
		blocks := xaAirFnBlocks(fn)
		b0 := alVecRef(blocks, 0)
		ps := xaAirBlkParams(b0)
		j := alHead(js)
		p := func() any { if (j < xaListLen(ps)) { return nth(j, ps) }; return nil }()
		return alAnd(
			(!(p == nil)),
			func() any {
				return alAnd(
					(xaListLen(ps) == xaListLen(xaAirFnParams(fn))),
					func() any {
						return alAnd(
							alEqual(alStr(xaAirVParamType(p)), "val"),
							func() any {
								return alAnd(
									alEqual(xaAirVParamName(p), xaAirVParamName(nth(j, xaAirFnParams(fn)))),
									func() any {
										return alAnd(
											xaAirWproofBackIdP(blocks, 0, alLen(blocks), xaAirBlkName(b0), j, xaAirVParamName(p)),
											func() any {
												return xaAirWproofIdxsFitP(alTail(js), fn)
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

// Facts of `fs` that fit callee `fn`.
func xaAirWproofFitFacts(fs any, fn any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if alTruthy(xaAirWproofFactFitsP(alHead(fs), fn)) {
		return xaAirWproofFitFacts(alTail(fs), fn, alCons(alHead(fs), acc))
	} else {
		return xaAirWproofFitFacts(alTail(fs), fn, acc)
	}
}

// Twin of AIR-H function `fn` with entry facts `efs`: `__air_u_<name>`, the same body, parameters and reps, no external
// entry attributes, the `ipa-owner` of `<name>` (backtraces) and `(wproof-body twin (entry (I . canon) ...))`.
func xaAirWproofMkTwin(fn any, efs any) any {
	attrs := xaAirIpaTwinAttrs(xaAirFnAttrs(fn))
	return xaAirMkFn(
		xaAirWproofTwinName(xaAirFnName(fn)),
		xaAirFnParams(fn),
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		xaAirFnBlocks(fn),
		xaAirFnValtbl(fn),
		xaAirFnValord(fn),
		xaAirFnBlkidx(fn),
		alCons([]any{"wproof-body", []any{"twin", alCons("entry", efs)}}, alCons([]any{"ipa-owner", xaAirIpaOriginName(fn)}, attrs)),
	)
}

// Entry facts `(I . canon)` of a twin function (its `wproof-body` attribute), nil for any other function.
func xaAirWproofTwinFacts(fn any) any {
	a := xaAirVGetAttr(xaAirFnAttrs(fn), "wproof-body")
	if (pairp(a) && pairp(alTail(a)) && alEqual(alHead(alTail(a)), "twin") && pairp(alTail(alTail(a)))) {
		return alTail(nth(1, alTail(a)))
	} else {
		return nil
	}
}

// Total instruction count of a lowered function (the twin trial metric).
func xaAirWproofNinsts(fn any) any {
	return xaAirWproofNinstsLoop(xaAirFnBlocks(fn), 0, 0)
}

// Instruction count of blocks `b..`.
func xaAirWproofNinstsLoop(blocks any, b any, acc any) any {
	if (b >= alLen(blocks)) {
		return acc
	} else {
		return xaAirWproofNinstsLoop(
			blocks,
			alWrap((b + 1)),
			alWrap((acc + alLen(xaAirBlkInsts(alVecRef(blocks, b))))),
		)
	}
}

// Table entry `(vec role fp facts sites owner)`: `role` 'twin, 'base or 'seen, `fp` the pinned AIR-H text (nil when
// nothing relies on the body), `facts` a twin's entry facts, `sites` (`"b:i"` -> `(target wits)`), `owner` the twin
// of a base or the base of a twin.
func xaAirWproofEntry(role any, fn any, facts any, sites any, owner any) any {
	return []any{
		role,
		func() any { if (alEq(role, alSym("twin")) || pairp(sites) || stringp(owner)) { return xaAirPrintFn(fn) }; return nil }(),
		facts,
		sites,
		owner,
	}
}

// True when the guard-free twin of callee `fn` (entry facts `efs`) lowers to fewer AIR-L instructions than `fn` (after
// the AIR-L cleanup core when a `shape` fact folds guard branches, whose dead blocks only that cleanup removes).
func xaAirWproofTrialP(fn any, efs any, dk any) any {
	tw := xaAirWproofMkTwin(fn, efs)
	tbl := xaSbPut(
		xaAirFnName(tw),
		xaAirWproofEntry(alSym("twin"), tw, efs, nil, xaAirFnName(fn)),
		xaSbPut(xaAirFnName(fn), xaAirWproofEntry(alSym("seen"), fn, nil, nil, nil), map[any]any{}),
	)
	dk1 := xaSbPut(xaAirWproofTblKey(), tbl, dk)
	sh := xaAirWproofAnyShapeP(efs)
	l0 := xaAirH2lFnWithData(fn, dk1)
	l1 := xaAirH2lFnWithData(tw, dk1)
	if alTruthy(sh) {
		return (xaAirWproofNinsts(xaAirOptLFnCore(l1)) < xaAirWproofNinsts(xaAirOptLFnCore(l0)))
	} else {
		return (xaAirWproofNinsts(l1) < xaAirWproofNinsts(l0))
	}
}

// True for a twin candidate: an `-O2` (`loop-opt`) function with a loop header or a direct user call (a recursion),
// the kernels whose repeated checks a certified entry fact can remove (straight-line leaves and `-O1` code keep a
// single checked body).
func xaAirWproofLoopKernelP(fn any) any {
	return alAnd(
		xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"),
		func() any {
			return xaAirWproofHasLoopP(xaAirFnBlocks(fn), 0)
		},
	)
}

// True when a block of `blocks` from index `b` carries the `loop-header` attribute or a direct `call`.
func xaAirWproofHasLoopP(blocks any, b any) any {
	if (b >= alLen(blocks)) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "loop-header")) {
		return true
	} else if alTruthy(xaAirWproofHasCallP(xaAirBlkInsts(alVecRef(blocks, b)), 0)) {
		return true
	} else {
		return xaAirWproofHasLoopP(blocks, alWrap((b + 1)))
	}
}

// True when an instruction of `insts` from index `i` is a direct `call`.
func xaAirWproofHasCallP(insts any, i any) any {
	if (i >= alLen(insts)) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), "call") {
		return true
	} else {
		return xaAirWproofHasCallP(insts, alWrap((i + 1)))
	}
}

// Twins worth building: callee -> entry facts, for each loop-kernel candidate of `ks` whose fitting facts are
// non-empty, whose twin name is free, and whose trial removes code.
func xaAirWproofPickTwins(ks any, em any, fm any, dk any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		f := alHead(ks)
		fn := alGet(fm, f)
		efs := func() any {
			if ((fn == nil) ||
				alTruthy(xaSbHasP(xaAirWproofTwinName(f), fm)) ||
				(!alTruthy(xaAirWproofLoopKernelP(fn)))) {
				return nil
			} else {
				return xaAirWproofFitFacts(alTail(alGet(em, f)), fn, nil)
			}
		}()
		return xaAirWproofPickTwins(
			alTail(ks),
			em,
			fm,
			dk,
			func() any { if (pairp(efs) && alTruthy(xaAirWproofTrialP(fn, efs, dk))) { return alPut(acc, f, efs) }; return acc }(),
		)
	}
}

// W3 facts a twin body with entry facts `gefs` forwards at a site: for each entry fact of a caller parameter passed
// unchanged at callee position `I`, the same relation with every caller peer mapped to the callee position that
// receives it (`pos`), and a `shape` fact as it is; a fact whose peer reaches no position is not forwarded.
func xaAirWproofW3Facts(gefs any, cps any, roots any, pos any, acc any) any {
	if (gefs == nil) {
		return acc
	} else {
		gf := alHead(gefs)
		pn := xaAirVParamName(nth(alHead(gf), cps))
		i := func() any { if stringp(pn) { return xaSbGetVal(pn, pos) }; return nil }()
		sh := xaAirWproofShapeP(alTail(gf))
		ren := func() any { if (numberp(i) && (!alTruthy(sh))) { return xaAirWproofPeerRen(alTail(alTail(gf)), cps, pos, map[any]any{}) }; return nil }()
		cn := func() any { if (ren == nil) { return nil }; return xaAirWproofLinCanon(alCons(alHead(alTail(gf)), alTail(alTail(gf))), ren) }()
		f := func() any {
			if (alTruthy(sh) && numberp(i)) {
				return alCons(i, alTail(gf))
			} else if (pairp(cn) && alTruthy(xaAirWproofTermIdxFreeP(alTail(cn), i))) {
				return alCons(i, cn)
			} else {
				return nil
			}
		}()
		return xaAirWproofW3Facts(
			alTail(gefs),
			cps,
			roots,
			pos,
			func() any { if ((f == nil) || alTruthy(xaAirWproofFactMemP(f, acc))) { return acc }; return alCons(f, acc) }(),
		)
	}
}

// Peer renaming (caller parameter index -> callee position) of canonical terms `ts`, nil when a peer is not passed.
func xaAirWproofPeerRen(ts any, cps any, pos any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		pn := xaAirVParamName(nth(alHead(alHead(ts)), cps))
		j := func() any { if stringp(pn) { return xaSbGetVal(pn, pos) }; return nil }()
		if numberp(j) {
			return xaAirWproofPeerRen(alTail(ts), cps, pos, alPut(acc, alHead(alHead(ts)), j))
		} else {
			return nil
		}
	}
}

// True when no term of `ts` names position `i`.
func xaAirWproofTermIdxFreeP(ts any, i any) any {
	if (ts == nil) {
		return true
	} else if (alHead(alHead(ts)) == i) {
		return nil
	} else {
		return xaAirWproofTermIdxFreeP(alTail(ts), i)
	}
}

// Site key of block `b` and instruction index `i` (-1 for the terminator).
func xaAirWproofSiteKey(b any, i any) any {
	return alCat(alStr(b), alCat(":", alStr(i)))
}

// True when `fs` already holds at least one raw `("shape" "*" ...)` site atom set.
// local
func xaAirWproofHasRawShapeP(fs any) any {
	if (fs == nil) {
		return nil
	} else if (alTruthy(xaAirWproofShapeP(alTail(alHead(fs)))) && alEqual(nth(1, alTail(alHead(fs))), "*")) {
		return true
	} else {
		return xaAirWproofHasRawShapeP(alTail(fs))
	}
}

// True when any site in `ss` calls a callee present in twin map `tw`.
// local
func xaAirWproofSitesHitTwP(ss any, tw any) any {
	if (ss == nil) {
		return nil
	} else if alHas(tw, alVecRef(alHead(ss), 2)) {
		return true
	} else {
		return xaAirWproofSitesHitTwP(alTail(ss), tw)
	}
}

// Retargeted sites of one body: map `"b:i"` -> `(twin wits)` for each site of `ss` whose callee has a twin
// (`tw`: callee -> entry facts) and whose witnessed facts (W1/W2, plus the W3 facts of a twin body with entry facts
// `gefs` and parameters `cps`, only when the entry reaches the site kill-free in the twin's record `fi`) contain every entry fact of that
// twin, a `shape` entry fact by containment of its atoms.
func xaAirWproofRetarget(ss any, tw any, gefs any, cps any, subst any, fi any, acc any) any {
	return xaAirWproofRetargetFnOpt(ss, tw, gefs, cps, subst, fi, nil, acc)
}

// `xa-air-wproof-retarget` with lazy `shape-raw` fallback via `fn` if a W3 twin carries a shape fact for a non-`nm` callee.
// local
func xaAirWproofRetargetFnOpt(ss any, tw any, gefs any, cps any, subst any, fi any, fn any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		s := alHead(ss)
		efs := alGet(tw, alVecRef(s, 2))
		if (efs == nil) {
			return xaAirWproofRetargetFnOpt(alTail(ss), tw, gefs, cps, subst, fi, fn, acc)
		} else {
			roots := xaAirWproofArgRoots(alVecRef(s, 3), subst, nil)
			w3 := func() any {
				if ((gefs == nil) ||
					(!(alTruthy(xaAirWproofKfP(fi, map[any]any{}, 0, -1, alVecRef(s, 0), alVecRef(s, 1)))))) {
					return nil
				} else {
					return xaAirWproofW3Facts(gefs, cps, roots, xaAirWproofPosMap(roots, 0, map[any]any{}), nil)
				}
			}()
			sfs0 := alVecRef(s, 4)
			sfs := func() any {
				if ((!(fn == nil)) &&
					alTruthy(xaAirWproofAnyShapeP(efs)) &&
					(!alTruthy(xaAirWproofHasRawShapeP(sfs0)))) {
					return xaAirWproofShapeRaw(
						func() any { if (fi == nil) { return xaAirWproofHInfo(fn) }; return fi }(),
						roots,
						nil,
						alVecRef(s, 0),
						alVecRef(s, 1),
						0,
						sfs0,
					)
				} else {
					return sfs0
				}
			}()
			sfs1 := func() any { if ((gefs == nil) && alTruthy(xaAirWproofAnyShapeP(efs))) { return xaAirWproofFactsUnion(sfs, xaAirWproofShapeUp(efs, sfs, nil)) }; return sfs }()
			have0 := xaAirWproofFactsUnion(sfs1, w3)
			have := xaAirWproofFactsUnion(have0, xaAirWproofShapeUp(efs, have0, nil))
			return xaAirWproofRetargetFnOpt(
				alTail(ss),
				tw,
				gefs,
				cps,
				subst,
				fi,
				fn,
				func() any { if alTruthy(xaAirWproofFactsSubP(efs, have)) { return alPut(acc, xaAirWproofSiteKey(alVecRef(s, 0), alVecRef(s, 1)), []any{xaAirWproofTwinName(alVecRef(s, 2)), xaAirWproofWits(efs, sfs1, nil)}) }; return acc }(),
			)
		}
	}
}

// Witness entries `(I KIND FACT)` of entry facts `efs` (`w12` when a constructor or guard proved it, else `w3`).
func xaAirWproofWits(efs any, w12 any, acc any) any {
	if (efs == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofWits(
			alTail(efs),
			w12,
			alCons([]any{
				alHead(alHead(efs)),
				func() any { if alTruthy(xaAirWproofFactMemP(alHead(efs), w12)) { return "w12" }; return "w3" }(),
				alTail(alHead(efs)),
			}, acc),
		)
	}
}

// Retarget maps of every body: base `f` -> map, and twin `__air_u_f` -> map for the twins in `tw`, skipping callers with
// no call targeting `tw`.
func xaAirWproofAllSites(sl any, fm any, tw any, acc any) any {
	if (sl == nil) {
		return acc
	} else {
		f := alHead(alHead(sl))
		ss := alTail(alHead(sl))
		if (!(alTruthy(xaAirWproofSitesHitTwP(ss, tw)))) {
			return xaAirWproofAllSites(alTail(sl), fm, tw, acc)
		} else {
			fn := alGet(fm, f)
			subst := xaAirWproofSubstOf(fn)
			gefs := alGet(tw, f)
			bm := xaAirWproofRetargetFnOpt(ss, tw, nil, nil, subst, nil, fn, map[any]any{})
			a1 := func() any { if (alLen(bm) > 0) { return alPut(acc, f, bm) }; return acc }()
			return xaAirWproofAllSites(
				alTail(sl),
				fm,
				tw,
				func() any {
					if (gefs == nil) {
						return a1
					} else {
						tm := xaAirWproofRetargetFnOpt(
							ss,
							tw,
							gefs,
							xaAirFnParams(fn),
							subst,
							xaAirWproofHInfo(fn),
							fn,
							map[any]any{},
						)
						if (alLen(tm) > 0) {
							return alPut(a1, xaAirWproofTwinName(f), tm)
						} else {
							return a1
						}
					}
				}(),
			)
		}
	}
}

// Refine/check substitution of AIR-H or AIR-L function `fn`, extended with its copy parameters
// (xa-air-wproof-param-alias).
func xaAirWproofSubstOf(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	s0 := xaAirWproofScanSubstBlks(blocks, 0, nb, map[any]any{})
	return xaAirWproofParamAlias(blocks, 1, nb, xaAirWproofLEdges(blocks, 0, nb, map[any]any{}), s0)
}

// `subst` extended, for blocks `b..nb-1` in order, with every parameter that each incoming edge binds to one same
// root (edges passing the parameter itself, the back edges of a loop that keeps it, are ignored): such a parameter
// always holds that root's value (a `body_0` copy of an entry parameter, say).
func xaAirWproofParamAlias(blocks any, b any, nb any, eds any, subst any) any {
	if (b >= nb) {
		return subst
	} else {
		blk := alVecRef(blocks, b)
		es := xaSbGetVal(xaAirBlkName(blk), eds)
		return xaAirWproofParamAlias(
			blocks,
			alWrap((b + 1)),
			nb,
			eds,
			func() any { if (es == nil) { return subst }; return xaAirWproofAliasPs(xaAirBlkParams(blk), 0, es, subst) }(),
		)
	}
}

// Alias the parameters `ps` (position `j` on) whose incoming arguments over edges `es` resolve to one root.
func xaAirWproofAliasPs(ps any, j any, es any, subst any) any {
	if (ps == nil) {
		return subst
	} else {
		pn := xaAirVParamName(alHead(ps))
		r := func() any { if stringp(pn) { return xaAirWproofAliasRoot(es, j, pn, subst, nil) }; return nil }()
		return xaAirWproofAliasPs(
			alTail(ps),
			alWrap((j + 1)),
			es,
			func() any { if stringp(r) { return xaSbPut(pn, r, subst) }; return subst }(),
		)
	}
}

// The one root argument `j` of every edge of `es` resolves to (ignoring edges that pass `pn` itself), else nil.
func xaAirWproofAliasRoot(es any, j any, pn any, subst any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		args := alTail(alHead(es))
		a := func() any { if (j < xaListLen(args)) { return nth(j, args) }; return nil }()
		r := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0) }; return nil }()
		if (!stringp(r)) {
			return nil
		} else if alEqual(r, pn) {
			return xaAirWproofAliasRoot(alTail(es), j, pn, subst, acc)
		} else if ((acc == nil) || alEqual(r, acc)) {
			return xaAirWproofAliasRoot(alTail(es), j, pn, subst, r)
		} else {
			return nil
		}
	}
}

// Twins (callee names) that retargeted sites of the bodies `ks` (`sm`: body -> retarget map) enter, added to `acc`.
func xaAirWproofTargets(ks any, sm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		m := alGet(sm, alHead(ks))
		return xaAirWproofTargets(
			alTail(ks),
			sm,
			func() any { if (m == nil) { return acc }; return xaAirWproofMapTargets(mapKeys(m), m, acc) }(),
		)
	}
}

// Twin targets of the retarget map `m` (keys `ks`), added to `acc`.
func xaAirWproofMapTargets(ks any, m any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirWproofMapTargets(alTail(ks), m, alPut(acc, alHead(alGet(m, alHead(ks))), true))
	}
}

// Least set of live twins: those a checked body enters, then those a live twin's body enters, until stable.
func xaAirWproofLive(baseKs any, sm any, live any) any {
	nl := xaAirWproofTargets(
		xaAirWproofLiveBodies(mapKeys(live), nil),
		sm,
		xaAirWproofTargets(baseKs, sm, map[any]any{}),
	)
	if (alLen(nl) == alLen(live)) {
		return live
	} else {
		return xaAirWproofLive(baseKs, sm, nl)
	}
}

// Twin names of `ks` as body keys.
func xaAirWproofLiveBodies(ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirWproofLiveBodies(alTail(ks), alCons(alHead(ks), acc))
	}
}

// Output function list (the live twins after every original function) and certificate table over `fns`.
func xaAirWproofAssemble(fns any, tw any, sm any, live any, accf any, tbl any) any {
	if (fns == nil) {
		return alCons(xaAppendFast(reverse(accf), xaAirWproofTwinsOf(reverse(accf), tw, live, nil)), tbl)
	} else {
		fn := alHead(fns)
		f := xaAirFnName(fn)
		tn := xaAirWproofTwinName(f)
		hasTw := xaSbHasP(tn, live)
		bs := alGet(sm, f)
		role := func() any { if (alTruthy(hasTw) || ((!(bs == nil)) && (alLen(bs) > 0))) { return alSym("base") }; return alSym("seen") }()
		t1 := xaSbPut(
			f,
			xaAirWproofEntry(
				role,
				fn,
				nil,
				func() any { if ((!(bs == nil)) && (alLen(bs) > 0)) { return bs }; return nil }(),
				func() any { if alTruthy(hasTw) { return tn }; return nil }(),
			),
			tbl,
		)
		if (!alTruthy(hasTw)) {
			return xaAirWproofAssemble(alTail(fns), tw, sm, live, alCons(fn, accf), t1)
		} else {
			twn := xaAirWproofMkTwin(fn, alGet(tw, f))
			ts := alGet(sm, tn)
			return xaAirWproofAssemble(
				alTail(fns),
				tw,
				sm,
				live,
				alCons(fn, accf),
				xaSbPut(
					tn,
					xaAirWproofEntry(
						alSym("twin"),
						twn,
						alGet(tw, f),
						func() any { if ((!(ts == nil)) && (alLen(ts) > 0)) { return ts }; return nil }(),
						f,
					),
					t1,
				),
			)
		}
	}
}

// Candidate entry facts (callee -> `('set . facts)`) of callees without a twin, from the sites of the caller bodies
// in `sl` that have a twin in `tw` (facts witnessed there by W1/W2 or forwarded by W3).
func xaAirWproofW3Cands(sl any, fm any, tw any, em any, nm any) any {
	if (sl == nil) {
		return em
	} else {
		g := alHead(alHead(sl))
		gefs := alGet(tw, g)
		fn := alGet(fm, g)
		return xaAirWproofW3Cands(
			alTail(sl),
			fm,
			tw,
			func() any {
				if (gefs == nil) {
					return em
				} else {
					return xaAirWproofW3CandSites(
						alTail(alHead(sl)),
						tw,
						gefs,
						xaAirFnParams(fn),
						xaAirWproofHInfo(fn),
						em,
						nm,
					)
				}
			}(),
			nm,
		)
	}
}

// Fold the sites `ss` of one twin body (entry facts `gefs`, parameters `cps`, analysis record `fi`) into the W3
// candidate map `em`; W3 counts only at a site the entry reaches kill-free, and `shape` facts are matched against the
// callee's needs (`nm`).
func xaAirWproofW3CandSites(ss any, tw any, gefs any, cps any, fi any, em any, nm any) any {
	if (ss == nil) {
		return em
	} else {
		s := alHead(ss)
		f := alVecRef(s, 2)
		roots := xaAirWproofArgRoots(alVecRef(s, 3), alVecRef(fi, 3), nil)
		w3 := func() any { if alTruthy(xaAirWproofKfP(fi, map[any]any{}, 0, -1, alVecRef(s, 0), alVecRef(s, 1))) { return xaAirWproofW3Facts(gefs, cps, roots, xaAirWproofPosMap(roots, 0, map[any]any{}), nil) }; return nil }()
		h0 := xaAirWproofFactsUnion(alVecRef(s, 4), w3)
		have := func() any { if (alGet(tw, f) == nil) { return xaAirWproofCooked(xaAirWproofFactsUnion(h0, xaAirWproofShapeUp(alGet(nm, f), h0, nil)), nil) }; return nil }()
		cur := alGet(em, f)
		return xaAirWproofW3CandSites(
			alTail(ss),
			tw,
			gefs,
			cps,
			fi,
			func() any {
				if (have == nil) {
					return em
				} else if (cur == nil) {
					return alPut(em, f, alCons(alSym("set"), have))
				} else {
					return alPut(em, f, alCons(alSym("set"), xaAirWproofFactsAnd(alTail(cur), have, nil)))
				}
			}(),
			nm,
		)
	}
}

// Live twins of the bases among `fns`, in module order (appended after every original function, so lifted-lambda
// numbering and `-g` names of the original functions do not move).
func xaAirWproofTwinsOf(fns any, tw any, live any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else if alTruthy(xaSbHasP(xaAirWproofTwinName(xaAirFnName(alHead(fns))), live)) {
		return xaAirWproofTwinsOf(
			alTail(fns),
			tw,
			live,
			alCons(xaAirWproofMkTwin(alHead(fns), alGet(tw, xaAirFnName(alHead(fns)))), acc),
		)
	} else {
		return xaAirWproofTwinsOf(alTail(fns), tw, live, acc)
	}
}

// Site lists `(caller . sites-with-facts)` of every function of `fns` (module function names `names`, callee `shape`
// needs `nm`).
func xaAirWproofSiteLists(fns any, names any, nm any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofSiteLists(
			alTail(fns),
			names,
			nm,
			alCons(alCons(xaAirFnName(alHead(fns)), xaAirWproofFnSites(alHead(fns), names, nm)), acc),
		)
	}
}

// Mark an optimized AIR-H function final (`h-final`), so the per-function pipeline lowers exactly the certified text.
func xaAirWproofMarkFinal(fn any) any {
	if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final")) {
		return fn
	} else {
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
			alCons("h-final", xaAirFnAttrs(fn)),
		)
	}
}

// Optimize and finalize the functions of one task `(fns . data-kinds)` in order.
func xaAirWproofFinalChunk(task any) any {
	return xaAirWproofFinalLoop(alHead(task), alTail(task), nil)
}

// Final AIR-H of each function of `fns` (`xa-air-opt-h-fn-dk`, then `h-final`), in order.
func xaAirWproofFinalLoop(fns any, dk any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofFinalLoop(
			alTail(fns),
			dk,
			alCons(xaAirWproofMarkFinal(xaAirOptHFnDk(alHead(fns), dk)), acc),
		)
	}
}

// W3 rounds starting from Stage-A `sl-w` and `tw0`, computing site lists only for twins not already in `sl-w`.
// When `k` hits 0, still populate `sl` for any twins newly picked in the final round so their call sites retarget.
// local
func xaAirWproofW3RoundsInc(sl any, slM any, fm any, dk any, tw any, k any, nm any) any {
	sl1 := xaAirWproofSlAddTwins(mapKeys(tw), fm, nm, slM, sl)
	if (k <= 0) {
		return alCons(tw, sl1)
	} else {
		slM1 := xaAirWproofSlKeys(sl1, map[any]any{})
		em := xaAirWproofW3Cands(sl1, fm, tw, map[any]any{}, nm)
		ntw := func() any { if (alLen(em) == 0) { return tw }; return xaAirWproofPickTwins(mapKeys(em), em, fm, dk, tw) }()
		if (alLen(ntw) == alLen(tw)) {
			return alCons(tw, sl1)
		} else {
			return xaAirWproofW3RoundsInc(sl1, slM1, fm, dk, ntw, alWrap((k - 1)), nm)
		}
	}
}

// Two-stage lazy certifier: finalizes only potential witness callers and struct-guard functions first, then only
// candidate loop-kernel callees in `em`, reusing Stage-A `nm`, `sl-w`, and `tw0` if any twin survives trial.
// local
func xaAirWproofCertifyCore(fns any, dataKinds any, keepFin any) any {
	fm0 := xaAirWproofFnMapU(fns, map[any]any{})
	sfsM := xaAirWproofStructSet(fns, map[any]any{})
	hasSt := (alLen(sfsM) > 0)
	sp := xaAirWproofStageASplit(fns, fm0, sfsM, hasSt, nil, nil, nil)
	stg := nth(0, sp)
	wcs := nth(1, sp)
	sfs := nth(2, sp)
	if (wcs == nil) {
		return alCons(fns, dataKinds)
	} else {
		finM0 := xaAirWproofFinalHMap(stg, dataKinds, map[any]any{})
		nm := func() any { if (sfs == nil) { return map[any]any{} }; return xaAirWproofNeedsMap(xaAirWproofLookupFns(sfs, finM0, nil), map[any]any{}) }()
		slW := xaAirWproofSiteLists(xaAirWproofLookupFns(wcs, finM0, nil), fm0, nm, nil)
		em := xaAirWproofEntryFacts(slW, map[any]any{})
		if (alLen(em) == 0) {
			return alCons(func() any { if alTruthy(keepFin) { return xaAirWproofMergeFinal(fns, finM0, nil) }; return fns }(), dataKinds)
		} else {
			eks := xaAirWproofFreeKeys(mapKeys(em), fm0, nil)
			pc := xaAirWproofPickCands(eks, fm0, finM0, nil)
			finM1 := func() any { if (pc == nil) { return finM0 }; return xaAirWproofFinalHMap(pc, dataKinds, finM0) }()
			tw0 := xaAirWproofPickTwins(eks, em, finM1, dataKinds, map[any]any{})
			if (alLen(tw0) == 0) {
				return alCons(func() any { if alTruthy(keepFin) { return xaAirWproofMergeFinal(fns, finM1, nil) }; return fns }(), dataKinds)
			} else {
				rest := xaAirWproofUnfinalized(fns, finM1, nil)
				finM2 := func() any { if (rest == nil) { return finM1 }; return xaAirWproofFinalHMap(rest, dataKinds, finM1) }()
				fns1 := xaAirWproofMergeFinal(fns, finM2, nil)
				wr := xaAirWproofW3RoundsInc(slW, xaAirWproofSlKeys(slW, map[any]any{}), finM2, dataKinds, tw0, 4, nm)
				tw := alHead(wr)
				sl := xaAirWproofSlAddExtraShape(fns1, finM2, nm, tw, sfsM, alTail(wr))
				sm := xaAirWproofAllSites(sl, finM2, tw, map[any]any{})
				live := xaAirWproofLive(mapKeys(finM2), sm, map[any]any{})
				if (alLen(live) == 0) {
					return alCons(func() any { if alTruthy(keepFin) { return fns1 }; return fns }(), dataKinds)
				} else {
					r := xaAirWproofAssemble(fns1, tw, sm, live, nil, map[any]any{})
					return alCons(alHead(r), xaSbPut(xaAirWproofTblKey(), alTail(r), dataKinds))
				}
			}
		}
	}
}

// Module-wide certifier on final AIR-H, run before any chunk split, slice split or LPT partition: `(fns . data-kinds)`
// with the live twins inserted and the certificate table under the reserved data-kinds key. A module without a
// certifiable site, or whose analysis keeps no twin, comes back unchanged (byte identity).
func xaAirWproofCertifyFns(fns any, dataKinds any) any {
	return xaAirWproofCertifyCore(fns, dataKinds, nil)
}

// Optimizing-pipeline certifier: identical to xa-air-wproof-certify-fns, except when no twin survives it retains any
// already-finalized `h-final` functions so the caller skips re-running `xa-air-opt-h-fn-dk` on them.
func xaAirWproofCertifyFnsOpt(fns any, dataKinds any) any {
	return xaAirWproofCertifyCore(fns, dataKinds, true)
}

// True for a W13-C claim fact the gate strips from parameters (`len-lin`, `shape`, the internal `cert` wrapper).
func xaAirWproofClaimP(f any) any {
	return alAnd(
		pairp(f),
		func() any {
			return func() any {
				h := alStr(alHead(f))
				return (alEqual(h, "len-lin") || alEqual(h, "shape") || alEqual(h, "cert"))
			}()
		},
	)
}

// True when some parameter of `ps` carries a claim fact.
func xaAirWproofParamsClaimP(ps any) any {
	if (ps == nil) {
		return nil
	} else if alTruthy(xaAirWproofFactsClaimP(xaAirVParamFacts(alHead(ps)))) {
		return true
	} else {
		return xaAirWproofParamsClaimP(alTail(ps))
	}
}

// True when the fact list `fs` holds a claim fact.
func xaAirWproofFactsClaimP(fs any) any {
	if (fs == nil) {
		return nil
	} else if alTruthy(xaAirWproofClaimP(alHead(fs))) {
		return true
	} else {
		return xaAirWproofFactsClaimP(alTail(fs))
	}
}

// Fact list `fs` without claim facts.
func xaAirWproofStripFacts(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if alTruthy(xaAirWproofClaimP(alHead(fs))) {
		return xaAirWproofStripFacts(alTail(fs), acc)
	} else {
		return xaAirWproofStripFacts(alTail(fs), alCons(alHead(fs), acc))
	}
}

// Parameters `ps` (index `i` on) without claim facts, each `(I . canon)` of `efs` at its index added as a
// `("cert" FACT)` wrapper named through the parameter list `all`.
func xaAirWproofReparam(ps any, i any, efs any, all any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		fs0 := xaAirWproofStripFacts(xaAirVParamFacts(p), nil)
		fs := xaAirWproofCertFacts(efs, i, all, fs0)
		return xaAirWproofReparam(
			alTail(ps),
			alWrap((i + 1)),
			efs,
			all,
			alCons(func() any { if (fs == nil) { return []any{nth(0, p), nth(1, p)} }; return []any{nth(0, p), nth(1, p), fs} }(), acc),
		)
	}
}

// Fact list `fs` plus the `cert` wrapper of every entry fact of `efs` on parameter index `i`.
func xaAirWproofCertFacts(efs any, i any, all any, fs any) any {
	if (efs == nil) {
		return fs
	} else if (alHead(alHead(efs)) == i) {
		return xaAirWproofCertFacts(
			alTail(efs),
			i,
			all,
			xaAppendFast(fs, []any{[]any{"cert", xaAirWproofNamedFact(alTail(alHead(efs)), all)}}),
		)
	} else {
		return xaAirWproofCertFacts(alTail(efs), i, all, fs)
	}
}

// Attribute list `attrs` without the internal `h-final` marker.
func xaAirWproofDropFinal(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if alEqual(alStr(alHead(attrs)), "h-final") {
		return xaAirWproofDropFinal(alTail(attrs), acc)
	} else {
		return xaAirWproofDropFinal(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// `fn` with parameter claims removed (and `efs` seeded as `cert` facts on the function and block-0 parameters) and
// without `h-final`; `fn` itself when nothing changes.
func xaAirWproofReshape(fn any, efs any) any {
	attrs := xaAirFnAttrs(fn)
	hf := xaAirVHasAttrP(attrs, "h-final")
	blocks := xaAirFnBlocks(fn)
	b0 := func() any { if (alLen(blocks) > 0) { return alVecRef(blocks, 0) }; return nil }()
	cp := alOr(
		pairp(efs),
		func() any {
			return alOr(
				xaAirWproofParamsClaimP(xaAirFnParams(fn)),
				func() any {
					return alAnd((!(b0 == nil)), func() any { return xaAirWproofParamsClaimP(xaAirBlkParams(b0)) })
				},
			)
		},
	)
	if (!(alTruthy(hf) || alTruthy(cp))) {
		return fn
	} else {
		ps := xaAirFnParams(fn)
		nps := func() any { if alTruthy(cp) { return xaAirWproofReparam(ps, 0, efs, ps, nil) }; return ps }()
		nb0 := func() any {
			if ((!alTruthy(cp)) || (b0 == nil)) {
				return b0
			} else {
				return xaAirMkBlk(
					xaAirBlkId(b0),
					xaAirBlkName(b0),
					xaAirWproofReparam(xaAirBlkParams(b0), 0, efs, ps, nil),
					xaAirBlkInsts(b0),
					xaAirBlkTerm(b0),
					xaAirBlkAttrs(b0),
				)
			}
		}()
		nblocks := func() any { if alEq(nb0, b0) { return blocks }; return xaAirWproofVecWith(blocks, 0, nb0) }()
		return xaAirMkFn(
			xaAirFnName(fn),
			nps,
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			nblocks,
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			xaAirWproofDropFinal(attrs, nil),
		)
	}
}

// Parameters `ps` without W13-C claim facts (C-F2: no `cert`, `len-lin` or `shape` fact reaches AIR-L); `ps` itself
// when none carries one.
func xaAirWproofStripPs(ps any) any {
	if alTruthy(xaAirWproofParamsClaimP(ps)) {
		return xaAirWproofReparam(ps, 0, nil, ps, nil)
	} else {
		return ps
	}
}

// Raw H2L blocks `(name params insts term attrs)` with claim facts (C-F2) stripped from their parameters and from
// their instructions' facts.
func xaAirWproofStripRaw(blks any) any {
	if alTruthy(xaAirWproofRawClaimP(blks)) {
		return xaAirWproofStripRawLoop(blks, nil)
	} else {
		return blks
	}
}

// True when a raw block of `blks` has a parameter or an instruction with a claim fact.
func xaAirWproofRawClaimP(blks any) any {
	if (blks == nil) {
		return nil
	} else if (alTruthy(xaAirWproofParamsClaimP(nth(1, alHead(blks)))) ||
		alTruthy(xaAirWproofInstsClaimP(nth(2, alHead(blks))))) {
		return true
	} else {
		return xaAirWproofRawClaimP(alTail(blks))
	}
}

// True when an instruction of the list `xs` carries a claim fact.
func xaAirWproofInstsClaimP(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaAirWproofFactsClaimP(xaAirInstFacts(alHead(xs)))) {
		return true
	} else {
		return xaAirWproofInstsClaimP(alTail(xs))
	}
}

// Instruction list `xs` with claim facts removed from every instruction.
func xaAirWproofStripInsts(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		return xaAirWproofStripInsts(
			alTail(xs),
			alCons(func() any {
				if alTruthy(xaAirWproofFactsClaimP(xaAirInstFacts(x))) {
					return xaAirMkInst(
						xaAirInstDsts(x),
						xaAirInstOp(x),
						xaAirInstArgs(x),
						xaAirWproofStripFacts(xaAirInstFacts(x), nil),
						xaAirInstSrc(x),
						xaAirInstAttrs(x),
					)
				} else {
					return x
				}
			}(), acc),
		)
	}
}

// Strip loop of xa-air-wproof-strip-raw.
func xaAirWproofStripRawLoop(blks any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		b := alHead(blks)
		return xaAirWproofStripRawLoop(
			alTail(blks),
			alCons([]any{
				nth(0, b),
				xaAirWproofStripPs(nth(1, b)),
				func() any { if alTruthy(xaAirWproofInstsClaimP(nth(2, b))) { return xaAirWproofStripInsts(nth(2, b), nil) }; return nth(2, b) }(),
				nth(3, b),
				nth(4, b),
			}, acc),
		)
	}
}

// Copy of vector `v` with slot `i` replaced by `x`.
func xaAirWproofVecWith(v any, i any, x any) any {
	return xaAirListToVec(xaAirWproofVecWithLoop(v, alWrap((alLen(v) - 1)), i, x, nil))
}

// Slots `0..k` of `v` as a list, slot `i` replaced by `x`.
func xaAirWproofVecWithLoop(v any, k any, i any, x any, acc any) any {
	if (k < 0) {
		return acc
	} else {
		return xaAirWproofVecWithLoop(
			v,
			alWrap((k - 1)),
			i,
			x,
			alCons(func() any { if (k == i) { return x }; return alVecRef(v, k) }(), acc),
		)
	}
}

// True when a call or tailcall of `fn` names a twin of `tbl` or, with `bases`, a function the table gave a twin.
func xaAirWproofRefsCertP(fn any, tbl any, bases any) any {
	blocks := xaAirFnBlocks(fn)
	return xaAirWproofRefsBlks(blocks, 0, alLen(blocks), tbl, bases)
}

// Scan of blocks `b..nb-1` for `xa-air-wproof-refs-cert-p`.
func xaAirWproofRefsBlks(blocks any, b any, nb any, tbl any, bases any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		insts := xaAirBlkInsts(blk)
		return alOr(
			alAnd(
				(!(term == nil)),
				func() any {
					return xaAirWproofCertCalleeP(xaAirVCalleeName(xaAirTermArgs(term)), tbl, bases)
				},
			),
			func() any {
				return alOr(
					xaAirWproofRefsInsts(insts, 0, alLen(insts), tbl, bases),
					func() any {
						return xaAirWproofRefsBlks(blocks, alWrap((b + 1)), nb, tbl, bases)
					},
				)
			},
		)
	}
}

// Scan of instructions `i..n-1` for `xa-air-wproof-refs-cert-p`.
func xaAirWproofRefsInsts(insts any, i any, n any, tbl any, bases any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		isv := vecp(ins)
		o0 := func() any { if alTruthy(isv) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
		o := func() any { if stringp(o0) { return o0 }; return alStr(o0) }()
		if ((alEqual(o, "call") || alEqual(o, "call.u")) &&
			alTruthy(xaAirWproofCertCalleeP(
				xaAirVCalleeName(func() any { if alTruthy(isv) { return alVecRef(ins, 3) }; return xaAirInstArgs(ins) }()),
				tbl,
				bases,
			))) {
			return true
		} else {
			return xaAirWproofRefsInsts(insts, alWrap((i + 1)), n, tbl, bases)
		}
	}
}

// True when callee name `cn` is a twin of the table `tbl` or, with `bases`, a base the table gave a twin. A user
// function whose name merely looks like a worker (`__air_u_x`) is an ordinary table entry and neither.
func xaAirWproofCertCalleeP(cn any, tbl any, bases any) any {
	if ((!stringp(cn)) ||
		((bases == nil) &&
			(!((alLen(cn) >= 8) && (alAt(cn, 0) == 95) && alTruthy(stringEqAt(cn, 0, "__air_u_")))))) {
		return nil
	} else {
		e := xaSbGetVal(cn, tbl)
		return alAnd(
			(!(e == nil)),
			func() any {
				return alOr(
					alEq(alVecRef(e, 0), alSym("twin")),
					func() any {
						return alAnd(
							bases,
							func() any {
								return (alEq(alVecRef(e, 0), alSym("base")) && stringp(alVecRef(e, 4)))
							},
						)
					},
				)
			},
		)
	}
}

// First step of the H2L funnel (xa-air-h2l-fn-with-data): with no certificate table every claim is inert and no site
// is retargeted; with an entry whose pinned text differs from `fn`, or with no entry while `fn` calls a certified
// function or a twin (or a body certified with no retargeted site now names a twin), compilation stops (`wproof: <fn>
// changed after certification`); otherwise a twin gets its entry facts as `cert` facts and its certified struct
// guards folded (xa-air-l-worker-drop-guards), and every certified site of `fn` is retargeted with its clause.
func xaAirWproofGate(fn any, dataMap any) any {
	tbl := xaAirWproofTbl(dataMap)
	if (tbl == nil) {
		return xaAirWproofReshape(fn, nil)
	} else {
		nm := xaAirFnName(fn)
		e := xaSbGetVal(nm, tbl)
		if (((e == nil) && alTruthy(xaAirWproofRefsCertP(fn, tbl, true))) ||
			((!(e == nil)) && stringp(alVecRef(e, 1)) && (!(alEqual(alVecRef(e, 1), xaAirPrintFn(fn))))) ||
			((!(e == nil)) &&
				alEq(alVecRef(e, 0), alSym("seen")) &&
				alTruthy(xaAirWproofRefsCertP(fn, tbl, nil)))) {
			panic(alCat("wproof: ", alCat(nm, " changed after certification")))
		} else if (e == nil) {
			return xaAirWproofReshape(fn, nil)
		} else {
			twP := alEq(alVecRef(e, 0), alSym("twin"))
			f0 := xaAirWproofReshape(fn, func() any { if alTruthy(twP) { return alVecRef(e, 2) }; return nil }())
			f1 := func() any { if alTruthy(twP) { return xaAirLWorkerDropGuards(f0) }; return f0 }()
			if (alVecRef(e, 3) == nil) {
				return f1
			} else {
				return xaAirWproofRetargetFn(f1, alVecRef(e, 3))
			}
		}
	}
}

// `fn` with every site of the retarget map `sm` calling its twin and carrying the `(wproof ID (ops ...) (wit ...))`
// clause (an in-memory `wproof` attribute; no parser accepts it), and the function attribute `(wproof-calls T ...)`
// naming those twins, so AIR-L revalidation knows which callees are workers.
func xaAirWproofRetargetFn(fn any, sm any) any {
	blocks := xaAirFnBlocks(fn)
	return xaAirMkFn(
		xaAirFnName(fn),
		xaAirFnParams(fn),
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		xaAirListToVec(xaAirWproofRtBlks(blocks, 0, alLen(blocks), xaAirFnName(fn), sm, nil)),
		xaAirFnValtbl(fn),
		xaAirFnValord(fn),
		xaAirFnBlkidx(fn),
		alCons(alCons("wproof-calls", mapKeys(xaAirWproofMapTargets(mapKeys(sm), sm, map[any]any{}))), xaAirFnAttrs(fn)),
	)
}

// Retargeted copies of blocks `b..nb-1`.
func xaAirWproofRtBlks(blocks any, b any, nb any, fname any, sm any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		te := func() any { if (term == nil) { return nil }; return alGet(sm, xaAirWproofSiteKey(b, -1)) }()
		nterm := func() any {
			if (te == nil) {
				return term
			} else {
				return xaAirMkTerm(
					xaAirTermOp(term),
					xaAirWproofRtArgs(xaAirTermArgs(term), te),
					xaAirTermSrc(term),
					xaAppendFast(
						xaAirTermAttrs(term),
						[]any{xaAirWproofClause(fname, xaAirWproofSiteKey(b, -1), xaAirTermArgs(term), te)},
					),
				)
			}
		}()
		return xaAirWproofRtBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			fname,
			sm,
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirListToVec(xaAirWproofRtInsts(insts, 0, alLen(insts), b, fname, sm, nil)),
				nterm,
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Retargeted copies of instructions `i..n-1` of block `b`.
func xaAirWproofRtInsts(insts any, i any, n any, b any, fname any, sm any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(insts, i)
		k := xaAirWproofSiteKey(b, i)
		se := alGet(sm, k)
		return xaAirWproofRtInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			fname,
			sm,
			alCons(func() any {
				if (se == nil) {
					return ins
				} else {
					return xaAirMkInst(
						xaAirInstDsts(ins),
						xaAirInstOp(ins),
						xaAirWproofRtArgs(xaAirInstArgs(ins), se),
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAppendFast(xaAirInstAttrs(ins), []any{xaAirWproofClause(fname, k, xaAirInstArgs(ins), se)}),
					)
				}
			}(), acc),
		)
	}
}

// Call operands `args` with the callee replaced by the twin of site entry `se`.
func xaAirWproofRtArgs(args any, se any) any {
	return alCons([]any{xaAirVOpTag(alHead(args)), alHead(se)}, alTail(args))
}

// The `("wproof" (ID ("ops" V ...) ("wit" (I KIND FACT) ...)))` attribute of a retargeted site.
func xaAirWproofClause(fname any, key any, args any, se any) any {
	return []any{
		"wproof",
		[]any{
			alCat(fname, alCat("@", key)),
			alCons("ops", xaAirWproofOpNames(alTail(args), nil)),
			alCons("wit", nth(1, se)),
		},
	}
}

// SSA names of the `var` operands of `args` (nil for any other operand).
func xaAirWproofOpNames(args any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofOpNames(
			alTail(args),
			alCons(func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("var")) { return xaAirVOpArg1(alHead(args)) }; return nil }(), acc),
		)
	}
}

// `(C name)` peer terms of a named `len-lin` fact as a Pillar C term list over parameter names, starting from `ts`.
func xaAirWproofSeedTerms(xs any, ts any) any {
	if alEq(ts, alSym("bad")) {
		return alSym("bad")
	} else if (xs == nil) {
		return ts
	} else if (!(pairp(alHead(xs)) && numberp(nth(0, alHead(xs))) && stringp(nth(1, alHead(xs))))) {
		return alSym("bad")
	} else {
		return xaAirWproofSeedTerms(
			alTail(xs),
			xaAirLinAddTerm(nth(1, alHead(xs)), (0 - nth(0, alHead(xs))), ts, nil),
		)
	}
}

// H2L consumer of a certified entry fact (`(cert FACT)` on parameter `pn`): seeds the H2L-local Pillar C bound state
// exactly as a true `h.num.eq` guard does (both differences through xa-air-lin-record-ge), and an exact length for a
// peer-free fact; anything else leaves `ml` unchanged.
func xaAirWproofSeedCert(pn any, f any, ml any) any {
	if (!(pairp(f) &&
		alEqual(alHead(f), "len-lin") &&
		pairp(alTail(f)) &&
		numberp(nth(1, f)) &&
		stringp(pn))) {
		return ml
	} else {
		k := nth(1, f)
		ts := xaAirWproofSeedTerms(alTail(alTail(f)), []any{alCons(pn, 1)})
		d1 := func() any { if alEq(ts, alSym("bad")) { return nil }; return alCons((0 - k), ts) }()
		d2 := func() any { if (d1 == nil) { return nil }; return xaAirLinSub(alCons(0, nil), d1, 0) }()
		ml1 := func() any { if (d2 == nil) { return ml }; return xaAirLinRecordGe(d2, xaAirLinRecordGe(d1, ml)) }()
		if ((alTail(alTail(f)) == nil) && (k >= 0) && alTruthy(xaAirLinOkP(k))) {
			return xaAirH2lVsSetExact(pn, "gen", k, xaAirH2lVsRaise(pn, k, ml1))
		} else {
			return ml1
		}
	}
}

// Value paired with `k` in the association list `al`, else nil.
func xaAirWproofAssoc(k any, al any) any {
	if (al == nil) {
		return nil
	} else if alEqual(alHead(alHead(al)), k) {
		return alTail(alHead(al))
	} else {
		return xaAirWproofAssoc(k, alTail(al))
	}
}

// Record `len(p) >= len(q) + c` (`c >= 1`) under ` lin+:q` for the offset-aware bound of xa-air-wproof-lin-add-off.
func xaAirWproofLinPutOff(p any, q any, c any, ml any) any {
	if ((p == nil) || (q == nil) || alEqual(p, q) || (!alTruthy(xaAirLinOkP(c))) || (c < 1)) {
		return ml
	} else {
		k := alCat(" lin+:", q)
		cur := xaSbGetVal(k, ml)
		old := xaAirWproofAssoc(p, cur)
		if ((numberp(old) && (old >= c)) || (xaListLen(cur) >= 16)) {
			return ml
		} else {
			return xaSbPut(k, alCons(alCons(p, c), cur), ml)
		}
	}
}

// Offset-aware bound of `d = x + k` (`1 <= k <= 1024`, either operand order): for every `s` with `x < len(s)` and
// every recorded `len(p) >= len(s) + c` with `c >= k`, record `d < len(p)`; the sum neither wraps nor goes negative.
func xaAirWproofLinAddOff(op any, ins any, subst any, valtbl any, blocks any, ml any) any {
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	if (!((alEqual(op, "h.fx.add") || alEqual(op, "h.add")) &&
		(xaListLen(args) == 2) &&
		pairp(dsts) &&
		(alTail(dsts) == nil))) {
		return ml
	} else {
		kb := xaAirH2lBceConst(nth(1, args), valtbl, blocks)
		k := func() any { if (kb == nil) { return xaAirH2lBceConst(nth(0, args), valtbl, blocks) }; return kb }()
		x := func() any { if (kb == nil) { return nth(1, args) }; return nth(0, args) }()
		xr := xaAirH2lVsRoot(x, subst)
		bs := func() any { if (xr == nil) { return nil }; return xaSbGetVal(alCat("B|", xr), ml) }()
		if ((k == nil) ||
			(k < 1) ||
			(k > 1024) ||
			(bs == nil) ||
			(xaSbGetVal(alCat("Z|", alHead(alHead(dsts))), ml) == nil)) {
			return ml
		} else {
			return xaAirWproofOffUb(alHead(alHead(dsts)), k, bs, ml)
		}
	}
}

// Record `d < len(p)` for each `len(p) >= len(s) + c` (`c >= k`) of every `s` of `bs`.
func xaAirWproofOffUb(d any, k any, bs any, ml any) any {
	if (bs == nil) {
		return ml
	} else {
		return xaAirWproofOffUb(
			d,
			k,
			alTail(bs),
			xaAirWproofOffUbOne(d, k, xaSbGetVal(alCat(" lin+:", alHead(bs)), ml), ml),
		)
	}
}

// Record `d < len(p)` for each `(p . c)` of `ents` with `c >= k`.
func xaAirWproofOffUbOne(d any, k any, ents any, ml any) any {
	if (ents == nil) {
		return ml
	} else if (alTail(alHead(ents)) >= k) {
		return xaAirWproofOffUbOne(d, k, alTail(ents), xaAirH2lBceAddUb(d, alHead(alHead(ents)), ml))
	} else {
		return xaAirWproofOffUbOne(d, k, alTail(ents), ml)
	}
}

// Vector-family header subtags (plain vector and the packed families), whose count word sits at +3.
func xaAirWproofVecSubtagP(k any) any {
	return (numberp(k) && ((k == 104) || (k == 56) || (k == 88) || (k == 136) || (k == 184) || (k == 248)))
}

// Block-parameter definitions (name -> `(block . position)`) of blocks `b..nb-1` using in-place `!map`.
// !unique: acc: !map, -> !map
func xaAirWproofLPdefs(blocks any, b any, nb any, acc map[any]any) map[any]any {
	if (b >= nb) {
		return acc
	} else {
		return xaAirWproofLPdefs(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirWproofLPdefPs(xaAirBlkParams(alVecRef(blocks, b)), b, 0, acc),
		)
	}
}

// Definitions of the parameters `ps` (position `j` on) of block `b`.
// !unique: acc: !map, -> !map
func xaAirWproofLPdefPs(ps any, b any, j any, acc map[any]any) map[any]any {
	if (ps == nil) {
		return acc
	} else {
		return xaAirWproofLPdefPs(
			alTail(ps),
			b,
			alWrap((j + 1)),
			alPut(acc, xaAirVParamName(alHead(ps)), alCons(b, j)),
		)
	}
}

// Incoming edges (block name -> list of `(pred . args)`) of blocks `b..nb-1` using in-place `!map`.
// !unique: acc: !map, -> !map
func xaAirWproofLEdges(blocks any, b any, nb any, acc map[any]any) map[any]any {
	if (b >= nb) {
		return acc
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirWproofLEdges(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if (term == nil) { return acc }; return xaAirWproofLEdgeOps(xaAirTermArgs(term), b, acc) }(),
		)
	}
}

// Record the `blk-ref` operands of `ops` (switch arms included) as incoming edges from block `b`.
// !unique: acc: !map, -> !map
func xaAirWproofLEdgeOps(ops any, b any, acc map[any]any) map[any]any {
	if (ops == nil) {
		return acc
	} else {
		o := alHead(ops)
		if alEq(xaAirVOpTag(o), alSym("blk-ref")) {
			k := nth(1, o)
			return xaAirWproofLEdgeOps(alTail(ops), b, alPut(acc, k, alCons(alCons(b, nth(2, o)), alGet(acc, k))))
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaAirWproofLEdgeOps(alCons(nth(2, o), alTail(ops)), b, acc)
		} else {
			return xaAirWproofLEdgeOps(alTail(ops), b, acc)
		}
	}
}

// AIR-L analysis record: as xa-air-wproof-h-info, with slot 4 holding `(pdefs . edges)` instead of a length map.
func xaAirWproofLInfo(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	cr := xaAirOptBlksPri(blocks, xaAirFnBlkidx(fn))
	preds := nth(0, cr)
	rpo := nth(1, cr)
	sm := xaAirWproofSuccsV(preds, 0, nb, xaAirMkVecFill(nb, nil))
	dagRnv := func() any {
		if (nb <= xaAirOptDenseCap()) {
			rnv := xaAirOptRpoRank(rpo, nb)
			if alTruthy(xaAirWproofDagP(sm, rnv, 0, nb)) {
				return rnv
			} else {
				return nil
			}
		} else {
			return nil
		}
	}()
	return []any{
		fn,
		blocks,
		xaAirFnValtbl(fn),
		xaAirWproofSubstOf(fn),
		alCons(xaAirWproofLPdefs(blocks, 0, nb, map[any]any{}), xaAirWproofLEdges(blocks, 0, nb, map[any]any{})),
		preds,
		rpo,
		nth(2, cr),
		-1,
		map[any]any{},
		sm,
		dagRnv,
	}
}

// Copy of AIR-L analysis record `fi` whose context block (slot 8, where a value word is used) is `b`.
func xaAirWproofFiAt(fi any, b any) any {
	return []any{
		alVecRef(fi, 0),
		alVecRef(fi, 1),
		alVecRef(fi, 2),
		alVecRef(fi, 3),
		alVecRef(fi, 4),
		alVecRef(fi, 5),
		alVecRef(fi, 6),
		alVecRef(fi, 7),
		b,
		alVecRef(fi, 9),
		func() any { if (alLen(fi) > 10) { return alVecRef(fi, 10) }; return nil }(),
		func() any { if (alLen(fi) > 11) { return alVecRef(fi, 11) }; return nil }(),
	}
}

// Copy of AIR-L analysis record `fi` with the worker set (slot 9) `ws`.
func xaAirWproofFiWs(fi any, ws any) any {
	return []any{
		alVecRef(fi, 0),
		alVecRef(fi, 1),
		alVecRef(fi, 2),
		alVecRef(fi, 3),
		alVecRef(fi, 4),
		alVecRef(fi, 5),
		alVecRef(fi, 6),
		alVecRef(fi, 7),
		alVecRef(fi, 8),
		ws,
		func() any { if (alLen(fi) > 10) { return alVecRef(fi, 10) }; return nil }(),
		func() any { if (alLen(fi) > 11) { return alVecRef(fi, 11) }; return nil }(),
	}
}

// True when the value `v` is a fixnum on entry to block `b`: some block on its dominator chain is entered only
// through the true edge of `l.eq (l.and W 7) 0` where `W` is `v`'s value word (or an `l.or` of it with another word).
func xaAirWproofLTag0P(fi any, v any, b any, steps any) any {
	if ((!numberp(b)) || (b < 0) || (steps <= 0)) {
		return nil
	} else {
		ps := alGet(alVecRef(fi, 5), b)
		if (pairp(ps) && (alTail(ps) == nil) && alTruthy(xaAirWproofLTag0EdgeP(fi, alHead(ps), b, v))) {
			return true
		} else if (b == 0) {
			return nil
		} else {
			d := alGet(alVecRef(fi, 7), b)
			if ((d == nil) || (d == b)) {
				return nil
			} else {
				return xaAirWproofLTag0P(fi, v, d, alWrap((steps - 1)))
			}
		}
	}
}

// True when the edge `p -> b` is the true edge of a fixnum tag test of `v`'s value word.
func xaAirWproofLTag0EdgeP(fi any, p any, b any, v any) any {
	term := xaAirBlkTerm(alVecRef(alVecRef(fi, 1), p))
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	tr := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) { return xaAirWproofEdgeTruth(targs, xaAirBlkName(alVecRef(alVecRef(fi, 1), b))) }; return nil }()
	c := func() any { if alEq(tr, true) { return xaAirWproofLDef(fi, nth(0, targs)) }; return nil }()
	ca := func() any { if (c == nil) { return nil }; return xaAirInstArgs(c) }()
	a := func() any {
		if ((!(c == nil)) &&
			alEqual(alStr(xaAirInstOp(c)), "l.eq") &&
			(xaListLen(ca) == 2) &&
			alTruthy(xaAirWproofImmP(nth(1, ca), 0))) {
			return xaAirWproofLDef(fi, nth(0, ca))
		} else {
			return nil
		}
	}()
	w := func() any {
		if ((!(a == nil)) &&
			alEqual(alStr(xaAirInstOp(a)), "l.and") &&
			alTruthy(xaAirWproofImmP(nth(1, xaAirInstArgs(a)), 7))) {
			return xaAirWproofLDef(fi, nth(0, xaAirInstArgs(a)))
		} else {
			return nil
		}
	}()
	vr := xaAirH2lVsRoot(v, alVecRef(fi, 3))
	if (w == nil) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(w)), "l.val.bits") {
		return alEqual(xaAirH2lVsRoot(alHead(xaAirInstArgs(w)), alVecRef(fi, 3)), vr)
	} else if alEqual(alStr(xaAirInstOp(w)), "l.or") {
		return xaAirWproofLBitsOfP(fi, xaAirInstArgs(w), vr)
	} else {
		return nil
	}
}

// True when one of the operands `ops` is the value word of root `vr`.
func xaAirWproofLBitsOfP(fi any, ops any, vr any) any {
	if (ops == nil) {
		return nil
	} else if alTruthy(func() any {
		d := xaAirWproofLDef(fi, alHead(ops))
		return ((!(d == nil)) &&
			alEqual(alStr(xaAirInstOp(d)), "l.val.bits") &&
			alEqual(xaAirH2lVsRoot(alHead(xaAirInstArgs(d)), alVecRef(fi, 3)), vr))
	}()) {
		return true
	} else {
		return xaAirWproofLBitsOfP(fi, alTail(ops), vr)
	}
}

// Defining instruction of the root of AIR-L operand `op`, or nil (parameters, immediates).
func xaAirWproofLDef(fi any, op any) any {
	r := xaAirH2lVsRoot(op, alVecRef(fi, 3))
	if (r == nil) {
		return nil
	} else {
		return xaAirH2lVsDefInst(r, alVecRef(fi, 2), alVecRef(fi, 1))
	}
}

// Call target of `call.rt` instruction `ins`, else nil.
func xaAirWproofRtName(ins any) any {
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if ((!(ins == nil)) &&
		alEqual(alStr(xaAirInstOp(ins)), "call.rt") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
		return alStr(xaAirVOpArg1(alHead(args)))
	} else {
		return nil
	}
}

// True for an immediate operand `(i k)` with value `k`.
func xaAirWproofImmP(op any, k any) any {
	return (alEq(xaAirVOpTag(op), alSym("imm-i")) && numberp(xaAirVOpArg1(op)) && (xaAirVOpArg1(op) == k))
}

// Index of the block that defines root `r` of an AIR-L value, else -1.
func xaAirWproofLDefBlk(fi any, r any) any {
	ve := xaAirVValEntry(r, alVecRef(fi, 2))
	vb := func() any { if pairp(ve) { return nth(3, ve) }; return nil }()
	if numberp(vb) {
		return vb
	} else {
		return -1
	}
}

// True when the value `x` is proven a vector-family object on entry to block `b`: some block on its dominator chain
// is entered only through the true edge of `l.eq (l.and (l.load X -5) 248) SUB` with a vector subtag `SUB`.
func xaAirWproofLVecP(fi any, x any, b any, steps any) any {
	if ((b < 0) || (steps <= 0)) {
		return nil
	} else {
		ps := alGet(alVecRef(fi, 5), b)
		hit := alAnd(
			pairp(ps),
			func() any {
				return alAnd((alTail(ps) == nil), func() any { return xaAirWproofLSubtagEdgeP(fi, alHead(ps), b, x) })
			},
		)
		if alTruthy(hit) {
			return true
		} else if (b == 0) {
			return nil
		} else {
			d := alGet(alVecRef(fi, 7), b)
			if ((d == nil) || (d == b)) {
				return nil
			} else {
				return xaAirWproofLVecP(fi, x, d, alWrap((steps - 1)))
			}
		}
	}
}

// True when root `x` carries a compiler-proven vector-family kind fact (a parameter or value fact H2L and the
// closed-world analysis maintain; no AIR-L pass weakens it), so its count word at +3 is its length.
func xaAirWproofLVecKindP(fi any, x any) any {
	fs := xaAirVValFacts(x, alVecRef(fi, 2))
	return alOr(
		xaAirH2lBceMemFactP([]any{"kind", "vec"}, fs),
		func() any {
			return alOr(
				xaAirH2lBceMemFactP([]any{"kind", "f64-vec"}, fs),
				func() any {
					return alOr(
						xaAirH2lBceMemFactP([]any{"kind", "i64-vec"}, fs),
						func() any {
							return alOr(
								xaAirH2lBceMemFactP([]any{"kind", "f32-vec"}, fs),
								func() any {
									return alOr(
										xaAirH2lBceMemFactP([]any{"kind", "i32-vec"}, fs),
										func() any {
											return xaAirH2lBceMemFactP([]any{"kind", "u8-vec"}, fs)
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

// True when the edge `p -> b` is the true edge of a vector subtag test of `x`.
func xaAirWproofLSubtagEdgeP(fi any, p any, b any, x any) any {
	term := xaAirBlkTerm(alVecRef(alVecRef(fi, 1), p))
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	tr := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) { return xaAirWproofEdgeTruth(targs, xaAirBlkName(alVecRef(alVecRef(fi, 1), b))) }; return nil }()
	c := func() any { if alEq(tr, true) { return xaAirWproofLDef(fi, nth(0, targs)) }; return nil }()
	ca := func() any { if (c == nil) { return nil }; return xaAirInstArgs(c) }()
	a := func() any {
		if ((!(c == nil)) &&
			alEqual(alStr(xaAirInstOp(c)), "l.eq") &&
			(xaListLen(ca) == 2) &&
			alEq(xaAirVOpTag(nth(1, ca)), alSym("imm-i")) &&
			alTruthy(xaAirWproofVecSubtagP(xaAirVOpArg1(nth(1, ca))))) {
			return xaAirWproofLDef(fi, nth(0, ca))
		} else {
			return nil
		}
	}()
	h := func() any {
		if ((!(a == nil)) &&
			alEqual(alStr(xaAirInstOp(a)), "l.and") &&
			alTruthy(xaAirWproofImmP(nth(1, xaAirInstArgs(a)), 248))) {
			return xaAirWproofLDef(fi, nth(0, xaAirInstArgs(a)))
		} else {
			return nil
		}
	}()
	return alAnd(
		(!(h == nil)),
		func() any {
			return alAnd(
				alEqual(alStr(xaAirInstOp(h)), "l.load"),
				func() any {
					return alAnd(
						(xaListLen(xaAirInstArgs(h)) == 3),
						func() any {
							return alAnd(
								xaAirWproofImmP(nth(2, xaAirInstArgs(h)), -5),
								func() any {
									return alEqual(xaAirH2lVsRoot(nth(1, xaAirInstArgs(h)), alVecRef(fi, 3)), x)
								},
							)
						},
					)
				},
			)
		},
	)
}

// True when AIR-L value operand `op` is a fixnum by construction: a length routine result, an integer constant, an
// `l.fix.word`, a value H2L tagged `fix`, or a join parameter every incoming argument of which is one of those.
func xaAirWproofLFixP(fi any, op any) any {
	ins := xaAirWproofLDef(fi, op)
	r := xaAirH2lVsRoot(op, alVecRef(fi, 3))
	if (!(ins == nil)) {
		return xaAirWproofLFixDefP(ins)
	} else {
		pd := func() any { if (r == nil) { return nil }; return xaSbGetVal(r, alHead(alVecRef(fi, 4))) }()
		eds := func() any { if (pd == nil) { return nil }; return xaSbGetVal(xaAirBlkName(alVecRef(alVecRef(fi, 1), alHead(pd))), alTail(alVecRef(fi, 4))) }()
		return alAnd(
			pairp(eds),
			func() any {
				return alAnd((!(alHead(pd) == 0)), func() any { return xaAirWproofLFixEdsP(fi, eds, alTail(pd)) })
			},
		)
	}
}

// True when argument `j` of every incoming edge of `eds` has a fixnum-producing definition.
func xaAirWproofLFixEdsP(fi any, eds any, j any) any {
	if (eds == nil) {
		return true
	} else if alTruthy(func() any {
		args := alTail(alHead(eds))
		return alAnd(
			(j < xaListLen(args)),
			func() any {
				return func() any {
					d := xaAirWproofLDef(fi, nth(j, args))
					return alAnd((!(d == nil)), func() any { return xaAirWproofLFixDefP(d) })
				}()
			},
		)
	}()) {
		return xaAirWproofLFixEdsP(fi, alTail(eds), j)
	} else {
		return nil
	}
}

// True when AIR-L instruction `ins` always defines a fixnum (see xa-air-wproof-l-fix-p).
func xaAirWproofLFixDefP(ins any) any {
	o := alStr(xaAirInstOp(ins))
	cn := xaAirWproofRtName(ins)
	return alOr(
		alEqual(o, "l.fix.word"),
		func() any {
			return alOr(
				(alEqual(o, "h.const") && alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins))), alSym("imm-i"))),
				func() any {
					return alOr(
						alAnd(
							stringp(cn),
							func() any {
								return alOr(alEqual(cn, "rt_b_len"), func() any { return xaAirH2lVsTlenRtP(cn) })
							},
						),
						func() any {
							return xaAirVHasFactP(xaAirInstFacts(ins), "fix")
						},
					)
				},
			)
		},
	)
}

// True when block `b` (where the result of the checked `l.{add,sub,mul}.ovf` instruction `ovf` is used) is dominated
// by that operation's no-overflow (false) flag edge: some block on `b`'s dominator chain is entered only through it.
func xaAirWproofLNoovfP(fi any, ovf any, b any) any {
	fl := nth(1, xaAirInstDsts(ovf))
	return alAnd(pairp(fl), func() any { return xaAirWproofLNoovfAt(fi, alHead(fl), b, 64) })
}

// Dominator walk of xa-air-wproof-l-noovf-p for flag name `flag` from block `b`.
func xaAirWproofLNoovfAt(fi any, flag any, b any, steps any) any {
	if ((!numberp(b)) || (b < 0) || (steps <= 0)) {
		return nil
	} else {
		ps := alGet(alVecRef(fi, 5), b)
		if (pairp(ps) && (alTail(ps) == nil) && alTruthy(xaAirWproofLFalseEdgeP(fi, alHead(ps), b, flag))) {
			return true
		} else if (b == 0) {
			return nil
		} else {
			d := alGet(alVecRef(fi, 7), b)
			if ((d == nil) || (d == b)) {
				return nil
			} else {
				return xaAirWproofLNoovfAt(fi, flag, d, alWrap((steps - 1)))
			}
		}
	}
}

// True when the edge `p -> b` is the false edge of a `br` on the variable `flag`.
func xaAirWproofLFalseEdgeP(fi any, p any, b any, flag any) any {
	term := xaAirBlkTerm(alVecRef(alVecRef(fi, 1), p))
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	return ((!(term == nil)) &&
		alEqual(alStr(xaAirTermOp(term)), "br") &&
		alEq(xaAirWproofEdgeTruth(targs, xaAirBlkName(alVecRef(alVecRef(fi, 1), b))), alSym("f")) &&
		alEq(xaAirVOpTag(nth(0, targs)), alSym("var")) &&
		alEqual(xaAirVOpArg1(nth(0, targs)), flag))
}

// Linear sum `ea + s*eb` of two normal forms (`s` = 1 or -1), nil past the Pillar C bound.
func xaAirWproofNfAdd(ea any, eb any, s any) any {
	if ((ea == nil) || (eb == nil)) {
		return nil
	} else if (s == 1) {
		return xaAirLinSub(ea, xaAirLinSub(alCons(0, nil), eb, 0), 0)
	} else {
		return xaAirLinSub(ea, eb, 0)
	}
}

// Normal form `k * e`, nil past the bound.
func xaAirWproofNfScale(e any, k any, acc any) any {
	if (e == nil) {
		return nil
	} else {
		return xaAirWproofNfScaleTs(alTail(e), k, (k * alHead(e)), nil)
	}
}

// Scale loop of xa-air-wproof-nf-scale over terms `ts`.
func xaAirWproofNfScaleTs(ts any, k any, c0 any, acc any) any {
	if (!alTruthy(xaAirLinOkP(c0))) {
		return nil
	} else if (ts == nil) {
		return alCons(c0, reverse(acc))
	} else if (!(alTruthy(xaAirLinOkP((k * alTail(alHead(ts))))))) {
		return nil
	} else {
		return xaAirWproofNfScaleTs(
			alTail(ts),
			k,
			c0,
			alCons(alCons(alHead(alHead(ts)), (k * alTail(alHead(ts)))), acc),
		)
	}
}

// Exact normal form of the AIR-L `val` operand `op` (a fixnum value over length roots), or nil; `fuel` bounds the
// definition chain (joins evaluate every incoming argument and must agree).
func xaAirWproofLEval(fi any, op any, fuel any) any {
	r := xaAirH2lVsRoot(op, alVecRef(fi, 3))
	ins := func() any { if ((r == nil) || (fuel <= 0)) { return nil }; return xaAirH2lVsDefInst(r, alVecRef(fi, 2), alVecRef(fi, 1)) }()
	o := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	cn := xaAirWproofRtName(ins)
	if ((r == nil) || (fuel <= 0)) {
		return nil
	} else if (ins == nil) {
		return xaAirWproofLEvalParam(fi, r, fuel)
	} else if (alEqual(o, "h.const") &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) &&
		alTruthy(xaAirLinOkP(xaAirVOpArg1(alHead(args))))) {
		return alCons(xaAirVOpArg1(alHead(args)), nil)
	} else if (stringp(cn) &&
		(alEqual(cn, "rt_b_len") || alTruthy(xaAirH2lVsTlenRtP(cn))) &&
		(xaListLen(args) == 2)) {
		x := xaAirH2lVsRoot(nth(1, args), alVecRef(fi, 3))
		if (x == nil) {
			return nil
		} else {
			return alCons(0, []any{alCons(x, 1)})
		}
	} else if (stringp(cn) && (xaListLen(args) == 3) && (alEqual(cn, "rt_add2") || alEqual(cn, "rt_b_add"))) {
		return xaAirWproofNfAdd(
			xaAirWproofLEv(fi, nth(1, args), fuel),
			xaAirWproofLEv(fi, nth(2, args), fuel),
			1,
		)
	} else if (stringp(cn) && (xaListLen(args) == 3) && (alEqual(cn, "rt_sub2") || alEqual(cn, "rt_b_sub"))) {
		return xaAirWproofNfAdd(
			xaAirWproofLEv(fi, nth(1, args), fuel),
			xaAirWproofLEv(fi, nth(2, args), fuel),
			-1,
		)
	} else if (stringp(cn) && (xaListLen(args) == 3) && (alEqual(cn, "rt_mul2") || alEqual(cn, "rt_b_mul"))) {
		return xaAirWproofLEvalMul(fi, nth(1, args), nth(2, args), fuel)
	} else if (alEqual(o, "h.refine") && pairp(args)) {
		return xaAirWproofLEv(fi, alHead(args), fuel)
	} else if alEqual(o, "l.fix.word") {
		e := xaAirWproofLIeval(
			xaAirWproofFiAt(fi, xaAirWproofLDefBlk(fi, r)),
			alHead(args),
			alWrap((fuel - 1)),
		)
		if (pairp(e) && (alHead(e) == 8)) {
			return alTail(e)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Sub-evaluation step of xa-air-wproof-l-eval with one unit of fuel spent (keeps the walk tail-call shaped).
func xaAirWproofLEv(fi any, op any, fuel any) any {
	return xaAirWproofLEval(fi, op, alWrap((fuel - 1)))
}

// Sub-evaluation step of xa-air-wproof-l-ieval with one unit of fuel spent.
func xaAirWproofLIev(fi any, op any, fuel any) any {
	return xaAirWproofLIeval(fi, op, alWrap((fuel - 1)))
}

// Normal form of a multiplication by an integer constant (either operand order), or nil.
func xaAirWproofLEvalMul(fi any, a any, b any, fuel any) any {
	ea := xaAirWproofLEval(fi, a, alWrap((fuel - 1)))
	eb := xaAirWproofLEval(fi, b, alWrap((fuel - 1)))
	if ((ea == nil) || (eb == nil)) {
		return nil
	} else if (alTail(ea) == nil) {
		return xaAirWproofNfScale(eb, alHead(ea), nil)
	} else if (alTail(eb) == nil) {
		return xaAirWproofNfScale(ea, alHead(eb), nil)
	} else {
		return nil
	}
}

// Normal form of block parameter `r`: every incoming edge's argument at its position evaluates to one equal form.
func xaAirWproofLEvalParam(fi any, r any, fuel any) any {
	pd := xaSbGetVal(r, alHead(alVecRef(fi, 4)))
	eds := func() any { if (pd == nil) { return nil }; return xaSbGetVal(xaAirBlkName(alVecRef(alVecRef(fi, 1), alHead(pd))), alTail(alVecRef(fi, 4))) }()
	if ((eds == nil) || (alHead(pd) == 0)) {
		return nil
	} else {
		return xaAirWproofLEvalEds(fi, eds, alTail(pd), fuel, nil, true)
	}
}

// Common normal form of argument `j` over incoming edges `eds`, or nil when one differs or does not evaluate.
func xaAirWproofLEvalEds(fi any, eds any, j any, fuel any, acc any, first any) any {
	if (eds == nil) {
		return acc
	} else {
		args := alTail(alHead(eds))
		e := func() any { if (j < xaListLen(args)) { return xaAirWproofLEval(fi, nth(j, args), alWrap((fuel - 1))) }; return nil }()
		if (e == nil) {
			return nil
		} else if (alTruthy(first) || alEqual(e, acc)) {
			return xaAirWproofLEvalEds(fi, alTail(eds), j, fuel, e, nil)
		} else if alTruthy(func() any {
			d := xaAirLinSub(e, acc, 0)
			return (pairp(d) && (alHead(d) == 0) && (alTail(d) == nil))
		}()) {
			return xaAirWproofLEvalEds(fi, alTail(eds), j, fuel, acc, nil)
		} else {
			return nil
		}
	}
}

// `(scale . form)` of the raw AIR-L `i64` operand `op`, whose value is `scale * form` (scale 8 for fixnum value words,
// 1 for raw counts), or nil. A checked `*.ovf` result counts only where its no-overflow edge dominates the context
// block (slot 8), and `l.shl 3` only over a small form that cannot wrap.
func xaAirWproofLIeval(fi any, op any, fuel any) any {
	ins := func() any { if (fuel <= 0) { return nil }; return xaAirWproofLDef(fi, op) }()
	o := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if (ins == nil) {
		return nil
	} else if ((alEqual(o, "l.add.ovf") || alEqual(o, "l.sub.ovf") || alEqual(o, "l.mul.ovf")) &&
		(!(alTruthy(xaAirWproofLNoovfP(fi, ins, alVecRef(fi, 8)))))) {
		return nil
	} else if alEqual(o, "l.val.bits") {
		if (alTruthy(xaAirWproofLFixP(fi, alHead(args))) ||
			alTruthy(xaAirWproofLTag0P(fi, alHead(args), alVecRef(fi, 8), 64))) {
			e := xaAirWproofLEval(fi, alHead(args), alWrap((fuel - 1)))
			if (e == nil) {
				return nil
			} else {
				return alCons(8, e)
			}
		} else {
			return nil
		}
	} else if (alEqual(o, "l.load") && (xaListLen(args) == 3) && alTruthy(xaAirWproofImmP(nth(2, args), 3))) {
		x := xaAirH2lVsRoot(nth(1, args), alVecRef(fi, 3))
		if ((!(x == nil)) &&
			(alTruthy(xaAirWproofLVecKindP(fi, x)) ||
				alTruthy(xaAirWproofLVecP(fi, x, xaAirWproofLDefBlk(fi, alHead(alHead(xaAirInstDsts(ins)))), 64)))) {
			return alCons(1, alCons(0, []any{alCons(x, 1)}))
		} else {
			return nil
		}
	} else if (alEqual(o, "l.shl") && alTruthy(xaAirWproofImmP(nth(1, args), 3))) {
		e := xaAirWproofLIev(fi, alHead(args), fuel)
		if (pairp(e) && (alHead(e) == 1) && alTruthy(xaAirWproofSmallNfP(alTail(e)))) {
			return alCons(8, alTail(e))
		} else {
			return nil
		}
	} else if (alEqual(o, "l.sar") && alTruthy(xaAirWproofImmP(nth(1, args), 3))) {
		e := xaAirWproofLIev(fi, alHead(args), fuel)
		if (pairp(e) && (alHead(e) == 8)) {
			return alCons(1, alTail(e))
		} else {
			return nil
		}
	} else if (alEqual(o, "l.add.ovf") || alEqual(o, "l.sub.ovf") || alEqual(o, "l.add")) {
		return xaAirWproofLIevalAdd(fi, o, args, fuel)
	} else if alEqual(o, "l.mul.ovf") {
		return xaAirWproofLIevalMul(fi, args, fuel)
	} else {
		return nil
	}
}

// `(scale . form)` of an AIR-L integer add or subtract: both operands at one scale, or an immediate (either order for
// an add) divisible by the scale; a wrapping `l.add` only over small length forms (no `i64` wrap is possible).
func xaAirWproofLIevalAdd(fi any, o any, args0 any, fuel any) any {
	args := func() any { if ((!(alEqual(o, "l.sub.ovf"))) && alEq(xaAirVOpTag(nth(0, args0)), alSym("imm-i"))) { return []any{nth(1, args0), nth(0, args0)} }; return args0 }()
	ea := xaAirWproofLIeval(fi, nth(0, args), alWrap((fuel - 1)))
	b := nth(1, args)
	eb := func() any {
		if (ea == nil) {
			return nil
		} else if alEq(xaAirVOpTag(b), alSym("imm-i")) {
			m := xaAirVOpArg1(b)
			if (numberp(m) &&
				(alMod(m, alHead(ea)) == 0) &&
				alTruthy(xaAirLinOkP(alWrap(alDiv(m, alHead(ea)))))) {
				return alCons(alHead(ea), alCons(alWrap(alDiv(m, alHead(ea))), nil))
			} else {
				return nil
			}
		} else {
			return xaAirWproofLIeval(fi, b, alWrap((fuel - 1)))
		}
	}()
	s := func() any { if alEqual(o, "l.sub.ovf") { return -1 }; return 1 }()
	sum := func() any { if ((eb == nil) || (!(alHead(ea) == alHead(eb)))) { return nil }; return xaAirWproofNfAdd(alTail(ea), alTail(eb), s) }()
	if (sum == nil) {
		return nil
	} else if (alEqual(o, "l.add") && (!alTruthy(xaAirWproofSmallNfP(sum)))) {
		return nil
	} else {
		return alCons(alHead(ea), sum)
	}
}

// `(scale . form)` of a checked AIR-L multiply by an immediate (either order): `m * scale * form`, at scale 8 when that
// factor is a multiple of 8, else at scale 1.
func xaAirWproofLIevalMul(fi any, args any, fuel any) any {
	a := nth(0, args)
	b := nth(1, args)
	immA := alEq(xaAirVOpTag(a), alSym("imm-i"))
	m := func() any {
		if alTruthy(immA) {
			return xaAirVOpArg1(a)
		} else if alEq(xaAirVOpTag(b), alSym("imm-i")) {
			return xaAirVOpArg1(b)
		} else {
			return nil
		}
	}()
	e := func() any { if numberp(m) { return xaAirWproofLIev(fi, func() any { if alTruthy(immA) { return b }; return a }(), fuel) }; return nil }()
	f := func() any { if (e == nil) { return 0 }; return (m * alHead(e)) }()
	if ((e == nil) || (!alTruthy(xaAirLinOkP(f)))) {
		return nil
	} else if (alMod(f, 8) == 0) {
		x := xaAirWproofNfScale(alTail(e), alWrap(alDiv(f, 8)), nil)
		if (x == nil) {
			return nil
		} else {
			return alCons(8, x)
		}
	} else {
		x := xaAirWproofNfScale(alTail(e), f, nil)
		if (x == nil) {
			return nil
		} else {
			return alCons(1, x)
		}
	}
}

// True for a normal form whose raw `i64` sum of two or `l.shl 3` scaling cannot wrap: at most 4 terms, coefficient
// magnitudes summing to at most 1024, and a Pillar C bounded constant (lengths stay below 2^48, value below 2^59).
func xaAirWproofSmallNfP(e any) any {
	return alAnd(
		(xaListLen(alTail(e)) <= 4),
		func() any {
			return alAnd(xaAirLinOkP(alHead(e)), func() any { return (xaAirWproofSmallTsP(alTail(e), 0) <= 1024) })
		},
	)
}

// Sum of the coefficient magnitudes of `ts` (from `acc`).
func xaAirWproofSmallTsP(ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xaAirWproofSmallTsP(
			alTail(ts),
			(acc + func() any { if (alTail(alHead(ts)) < 0) { return (0 - alTail(alHead(ts))) }; return alTail(alHead(ts)) }()),
		)
	}
}

// Relations the AIR-L condition `c-op` having value `truth` establishes (the H2L lowering patterns of `h.num.eq`).
func xaAirWproofLCondRels(fi any, cOp any, truth any) any {
	ins := xaAirWproofLDef(fi, cOp)
	r := func() any { if (ins == nil) { return xaAirH2lVsRoot(cOp, alVecRef(fi, 3)) }; return nil }()
	if ((ins == nil) && stringp(r)) {
		return xaAirWproofLJoinRels(fi, r, truth)
	} else {
		return xaAirWproofLCmpRels(fi, ins, truth)
	}
}

// Relations of a `b1` join parameter `r`: those every incoming argument establishes with value `truth`.
func xaAirWproofLJoinRels(fi any, r any, truth any) any {
	pd := xaSbGetVal(r, alHead(alVecRef(fi, 4)))
	eds := func() any { if (pd == nil) { return nil }; return xaSbGetVal(xaAirBlkName(alVecRef(alVecRef(fi, 1), alHead(pd))), alTail(alVecRef(fi, 4))) }()
	if (eds == nil) {
		return nil
	} else {
		return xaAirWproofLJoinEds(fi, eds, alTail(pd), truth, nil, true)
	}
}

// Intersection over incoming edges `eds` of the relations their argument `j` establishes.
func xaAirWproofLJoinEds(fi any, eds any, j any, truth any, acc any, first any) any {
	if (eds == nil) {
		return acc
	} else {
		args := alTail(alHead(eds))
		rs := func() any { if (j < xaListLen(args)) { return xaAirWproofLCmpRels(fi, xaAirWproofLDef(fi, nth(j, args)), truth) }; return nil }()
		if (rs == nil) {
			return nil
		} else {
			return xaAirWproofLJoinEds(
				fi,
				alTail(eds),
				j,
				truth,
				func() any { if alTruthy(first) { return rs }; return xaAirWproofRelsAnd(acc, rs, nil) }(),
				nil,
			)
		}
	}
}

// Relations of one AIR-L comparison instruction `ins` with value `truth`.
func xaAirWproofLCmpRels(fi0 any, ins any, truth any) any {
	fi := func() any { if (ins == nil) { return fi0 }; return xaAirWproofFiAt(fi0, xaAirWproofLDefBlk(fi0, alHead(alHead(xaAirInstDsts(ins))))) }()
	o := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	a := func() any { if (xaListLen(args) == 2) { return xaAirWproofLDef(fi, nth(0, args)) }; return nil }()
	b := func() any { if (xaListLen(args) == 2) { return xaAirWproofLDef(fi, nth(1, args)) }; return nil }()
	if (!(xaListLen(args) == 2)) {
		return nil
	} else if (alEqual(o, "l.eq") &&
		alTruthy(truth) &&
		(!(a == nil)) &&
		(!(b == nil)) &&
		alEqual(alStr(xaAirInstOp(a)), "l.val.bits") &&
		alEqual(alStr(xaAirInstOp(b)), "l.val.bits")) {
		return xaAirWproofLDiffRel(
			xaAirWproofLEval(fi, alHead(xaAirInstArgs(a)), 32),
			xaAirWproofLEval(fi, alHead(xaAirInstArgs(b)), 32),
		)
	} else if (alEqual(o, "l.eq") && alTruthy(truth)) {
		ea := xaAirWproofLIeval(fi, nth(0, args), 32)
		eb := xaAirWproofLIeval(fi, nth(1, args), 32)
		if (pairp(ea) && pairp(eb) && (alHead(ea) == alHead(eb))) {
			return xaAirWproofLDiffRel(alTail(ea), alTail(eb))
		} else {
			return nil
		}
	} else if (((alEqual(o, "l.ne") && alTruthy(truth)) || (alEqual(o, "l.eq") && (!alTruthy(truth)))) &&
		alTruthy(xaAirWproofImmP(nth(1, args), 7)) &&
		(!(a == nil)) &&
		alEqual(alStr(xaAirInstOp(a)), "l.val.bits")) {
		q := xaAirWproofLDef(fi, alHead(xaAirInstArgs(a)))
		qa := func() any { if (q == nil) { return nil }; return xaAirInstArgs(q) }()
		if (alEqual(xaAirWproofRtName(q), "rt_b_num_eq") && (xaListLen(qa) == 3)) {
			return xaAirWproofLDiffRel(xaAirWproofLEval(fi, nth(1, qa), 32), xaAirWproofLEval(fi, nth(2, qa), 32))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// `(list ea - eb)` when both forms exist and the difference has a length term, else nil.
func xaAirWproofLDiffRel(ea any, eb any) any {
	d := func() any { if ((ea == nil) || (eb == nil)) { return nil }; return xaAirLinSub(ea, eb, 0) }()
	if (pairp(d) && pairp(alTail(d))) {
		return []any{d}
	} else {
		return nil
	}
}

// W1 relation of the AIR-L value `r` defined by a surviving `*-vec-make N fill` (`len(r) = eval(N)`), or by the
// lowered `h.vec.new` (a plain vector `l.alloc` with subtag 104 whose count word holds `k`: `len(r) = k`), else nil.
func xaAirWproofLCtorRel(fi any, r any) any {
	ins := xaAirH2lVsDefInst(r, alVecRef(fi, 2), alVecRef(fi, 1))
	cn := xaAirWproofRtName(ins)
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	k := func() any { if ((!(ins == nil)) && alEqual(alStr(xaAirInstOp(ins)), "l.tag")) { return xaAirWproofVecCount(xaAirWproofObjAtoms(fi, r)) }; return nil }()
	if numberp(k) {
		return alCons((0 - k), []any{alCons(r, 1)})
	} else if (stringp(cn) && alTruthy(xaAirWproofMakeRtP(cn)) && (xaListLen(args) == 3)) {
		en := xaAirWproofLEval(fi, nth(1, args), 32)
		if (en == nil) {
			return nil
		} else {
			return xaAirLinSub(alCons(0, []any{alCons(r, 1)}), en, 0)
		}
	} else {
		return nil
	}
}

// `(t . clause)` of the `wproof` attribute in an instruction or terminator attribute list, else nil.
func xaAirWproofClauseOf(attrs any) any {
	return xaAirVGetAttr(attrs, "wproof")
}

// Attribute list `attrs` without its `wproof` clause.
func xaAirWproofDropClause(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(attrs)) && alEqual(alStr(alHead(alHead(attrs))), "wproof")) {
		return xaAirWproofDropClause(alTail(attrs), acc)
	} else {
		return xaAirWproofDropClause(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// Entry facts `(I . canon)` that the witness list `wits` (`(I KIND FACT)`) claims.
func xaAirWproofWitFacts(wits any, acc any) any {
	if (wits == nil) {
		return reverse(acc)
	} else {
		w := alHead(wits)
		if (pairp(w) &&
			numberp(nth(0, w)) &&
			pairp(alTail(w)) &&
			pairp(alTail(alTail(w))) &&
			pairp(nth(2, w))) {
			return xaAirWproofWitFacts(alTail(wits), alCons(alCons(nth(0, w), nth(2, w)), acc))
		} else {
			return xaAirWproofWitFacts(alTail(wits), alCons(alSym("bad"), acc))
		}
	}
}

// True when the site in block `b` (instruction `i`, -1 for the terminator) of the AIR-L function of record `fi`, with
// call operands `args` and `wproof` clause `cl`, re-derives every claimed fact from the final AIR-L: W1/W2 relations
// through xa-air-wproof-site-facts (a `shape` fact by containment of its atoms), and W3 only from the entry facts of a
// `(wproof-body twin ...)` function whose parameters block 0 never rebinds and whose entry reaches the site kill-free.
func xaAirWproofLSiteOkP(fi any, b any, i any, args any, cl any, ins any) any {
	wits := func() any { if (pairp(cl) && pairp(alTail(cl)) && pairp(nth(2, cl))) { return alTail(nth(2, cl)) }; return nil }()
	need := xaAirWproofWitFacts(wits, nil)
	fn := alVecRef(fi, 0)
	if ((need == nil) || alTruthy(xaAirWproofFactMemP(alSym("bad"), need))) {
		return nil
	} else {
		w12 := xaAirWproofSiteFacts(fi, b, i, args, ins, true)
		gefs := xaAirWproofFitFacts(xaAirWproofTwinFacts(fn), fn, nil)
		roots := func() any { if (gefs == nil) { return nil }; return xaAirWproofArgRoots(args, alVecRef(fi, 3), nil) }()
		w3 := func() any {
			if ((gefs == nil) || (!(alTruthy(xaAirWproofKfP(fi, map[any]any{}, 0, -1, b, i))))) {
				return nil
			} else {
				return xaAirWproofW3Facts(
					gefs,
					xaAirFnParams(fn),
					roots,
					xaAirWproofPosMap(roots, 0, map[any]any{}),
					nil,
				)
			}
		}()
		have := xaAirWproofFactsUnion(w12, w3)
		return xaAirWproofFactsSubP(need, xaAirWproofFactsUnion(have, xaAirWproofShapeUp(need, have, nil)))
	}
}

// Checked operands, callee and attributes of one AIR-L call site `(callee-op args attrs)`: unchanged when its clause
// re-derives (operand names refreshed in `ops`), else demoted to the checked same-rep partner without a clause;
// `strict` collects an error instead of demoting. Returns `(vec args attrs err)`.
func xaAirWproofLSite(fi any, b any, i any, args any, attrs any, ins any, strict any) any {
	cn := xaAirVCalleeName(args)
	cl := xaAirWproofClauseOf(attrs)
	fname := xaAirFnName(alVecRef(fi, 0))
	ok := alAnd(
		pairp(cl),
		func() any {
			return xaAirWproofLSiteOkP(fi, b, i, alTail(args), alTail(cl), ins)
		},
	)
	pt := xaAirWproofPartner(cn)
	if alTruthy(ok) {
		return []any{
			args,
			xaAppendFast(
				xaAirWproofDropClause(attrs, nil),
				[]any{
					[]any{
						"wproof",
						[]any{
							alHead(alTail(cl)),
							alCons("ops", xaAirWproofOpNames(alTail(args), nil)),
							nth(2, alTail(cl)),
						},
					},
				},
			),
			nil,
		}
	} else if alTruthy(strict) {
		return []any{
			args,
			attrs,
			alCat("[AIR verify] ", alCat(fname, alCat(": call of worker ", alCat(cn, " without a valid (wproof ...) witness (C-U1/C-U2)")))),
		}
	} else if (pt == nil) {
		panic(alCat("wproof: no same-rep demotion target for ", fname))
	} else {
		return []any{
			alCons([]any{xaAirVOpTag(alHead(args)), pt}, alTail(args)),
			xaAirWproofDropClause(attrs, nil),
			nil,
		}
	}
}

// True when operands `args` of opcode `op` are a direct call of a worker in `ws` (the twins the gate retargeted this
// function to, plus every module twin for the backstop); a merely worker-named user function is never a worker.
func xaAirWproofWorkerCallP(op any, args any, ws any) any {
	return alAnd(
		(alEqual(op, "call") ||
			alEqual(op, "call.u") ||
			alEqual(op, "tailcall") ||
			alEqual(op, "tailcall.u")),
		func() any {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd(
						alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
						func() any {
							return xaSbHasP(xaAirVCalleeName(args), ws)
						},
					)
				},
			)
		},
	)
}

// Worker set of function `fn`: the targets its `wproof-calls` attribute names, added to `acc`.
func xaAirWproofFnWorkers(fn any, acc any) any {
	return xaAirWproofNamesSet(xaAirWproofCallsOf(fn), acc)
}

// Names of the `wproof-calls` attribute of `fn`.
func xaAirWproofCallsOf(fn any) any {
	return xaAirWproofAttrTail(xaAirFnAttrs(fn), "wproof-calls")
}

// Tail (after the key) of the first list attribute `(key ...)` of `attrs`, else nil.
func xaAirWproofAttrTail(attrs any, k any) any {
	if (attrs == nil) {
		return nil
	} else if (pairp(alHead(attrs)) && alEqual(alStr(alHead(alHead(attrs))), k)) {
		return alTail(alHead(attrs))
	} else {
		return xaAirWproofAttrTail(alTail(attrs), k)
	}
}

// Set `acc` with every string of `xs` added.
func xaAirWproofNamesSet(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirWproofNamesSet(
			alTail(xs),
			func() any { if stringp(alHead(xs)) { return xaSbPut(alHead(xs), true, acc) }; return acc }(),
		)
	}
}

// True when some instruction or terminator of `fn` calls a worker of `ws` or carries a `wproof` clause.
func xaAirWproofLHasSitesP(fn any, ws any) any {
	blocks := xaAirFnBlocks(fn)
	return xaAirWproofLHasBlks(blocks, 0, alLen(blocks), ws)
}

// Scan of blocks `b..nb-1` for xa-air-wproof-l-has-sites-p.
func xaAirWproofLHasBlks(blocks any, b any, nb any, ws any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		insts := xaAirBlkInsts(blk)
		return alOr(
			alAnd(
				(!(term == nil)),
				func() any {
					return alOr(
						xaAirWproofWorkerCallP(alStr(xaAirTermOp(term)), xaAirTermArgs(term), ws),
						func() any {
							return pairp(xaAirWproofClauseOf(xaAirTermAttrs(term)))
						},
					)
				},
			),
			func() any {
				return alOr(
					xaAirWproofLHasInsts(insts, 0, alLen(insts), ws),
					func() any {
						return xaAirWproofLHasBlks(blocks, alWrap((b + 1)), nb, ws)
					},
				)
			},
		)
	}
}

// Scan of instructions `i..n-1` for xa-air-wproof-l-has-sites-p.
func xaAirWproofLHasInsts(insts any, i any, n any, ws any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		ins := alVecRef(insts, i)
		return alOr(
			xaAirWproofWorkerCallP(alStr(xaAirInstOp(ins)), xaAirInstArgs(ins), ws),
			func() any {
				return pairp(xaAirWproofClauseOf(xaAirInstAttrs(ins)))
			},
		)
	}()) {
		return true
	} else {
		return xaAirWproofLHasInsts(insts, alWrap((i + 1)), n, ws)
	}
}

// Checked copies of instructions `i..n-1` of block `b`: `(insts . errs)`.
func xaAirWproofLInsts(fi any, insts any, i any, n any, b any, ins any, strict any, acc any, errs any) any {
	if (i >= n) {
		return alCons(reverse(acc), errs)
	} else {
		x := alVecRef(insts, i)
		op := alStr(xaAirInstOp(x))
		args := xaAirInstArgs(x)
		site := alOr(
			xaAirWproofWorkerCallP(op, args, alVecRef(fi, 9)),
			func() any {
				return pairp(xaAirWproofClauseOf(xaAirInstAttrs(x)))
			},
		)
		r := func() any { if alTruthy(site) { return xaAirWproofLSite(fi, b, i, args, xaAirInstAttrs(x), ins, strict) }; return nil }()
		return xaAirWproofLInsts(
			fi,
			insts,
			alWrap((i + 1)),
			n,
			b,
			ins,
			strict,
			alCons(func() any {
				if (r == nil) {
					return x
				} else {
					return xaAirMkInst(
						xaAirInstDsts(x),
						xaAirInstOp(x),
						alVecRef(r, 0),
						xaAirInstFacts(x),
						xaAirInstSrc(x),
						alVecRef(r, 1),
					)
				}
			}(), acc),
			func() any { if ((!(r == nil)) && stringp(alVecRef(r, 2))) { return alCons(alVecRef(r, 2), errs) }; return errs }(),
		)
	}
}

// Checked copies of blocks `b..nb-1`: `(blocks . errs)`.
func xaAirWproofLBlks(fi any, b any, nb any, ins any, strict any, acc any, errs any) any {
	if (b >= nb) {
		return alCons(reverse(acc), errs)
	} else {
		blk := alVecRef(alVecRef(fi, 1), b)
		insts := xaAirBlkInsts(blk)
		ir := xaAirWproofLInsts(fi, insts, 0, alLen(insts), b, ins, strict, nil, errs)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		tsite := alAnd(
			(!(term == nil)),
			func() any {
				return alOr(
					xaAirWproofWorkerCallP(top, xaAirTermArgs(term), alVecRef(fi, 9)),
					func() any {
						return pairp(xaAirWproofClauseOf(xaAirTermAttrs(term)))
					},
				)
			},
		)
		tr := func() any { if alTruthy(tsite) { return xaAirWproofLSite(fi, b, -1, xaAirTermArgs(term), xaAirTermAttrs(term), ins, strict) }; return nil }()
		nterm := func() any { if (tr == nil) { return term }; return xaAirMkTerm(xaAirTermOp(term), alVecRef(tr, 0), xaAirTermSrc(term), alVecRef(tr, 1)) }()
		return xaAirWproofLBlks(
			fi,
			alWrap((b + 1)),
			nb,
			ins,
			strict,
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirListToVec(alHead(ir)),
				nterm,
				xaAirBlkAttrs(blk),
			), acc),
			func() any { if ((!(tr == nil)) && stringp(alVecRef(tr, 2))) { return alCons(alVecRef(tr, 2), alTail(ir)) }; return alTail(ir) }(),
		)
	}
}

// `(fn' . errs)` after re-deriving every `wproof` site of AIR-L function `fn` whose callee is in the worker set `ws`
// or that carries a clause (demoting, or with `strict` reporting).
func xaAirWproofLRun(fn any, strict any, ws any) any {
	if (!(alTruthy(xaAirWproofLHasSitesP(fn, ws)))) {
		return alCons(fn, nil)
	} else {
		fi := xaAirWproofFiWs(xaAirWproofLInfo(fn), ws)
		ins := xaAirWproofRelsWalk(fi, alVecRef(fi, 6), true, map[any]any{})
		r := xaAirWproofLBlks(fi, 0, alLen(alVecRef(fi, 1)), ins, strict, nil, nil)
		return alCons(xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			xaAirListToVec(alHead(r)),
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			xaAirFnAttrs(fn),
		), alTail(r))
	}
}

// AIR-L revalidation, the last step of `xa-air-opt-l-fn`: a `wproof` site whose witness no longer re-derives is
// demoted to its checked same-rep partner (`<name>` for `__air_u_<name>`); a function without sites is unchanged.
func xaAirWproofLCheck(lfn any) any {
	return alHead(xaAirWproofLRun(lfn, nil, xaAirWproofFnWorkers(lfn, map[any]any{})))
}

// Symbol operands of `ops` naming a worker of `ws` outside the callee position (C-U2), as errors consed onto `acc`.
func xaAirWproofU2Ops(ops any, fname any, ws any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		o := alHead(ops)
		return xaAirWproofU2Ops(
			alTail(ops),
			fname,
			ws,
			func() any {
				if (pairp(o) &&
					(alEq(alHead(o), alSym("imm-sym")) || alEq(alHead(o), alSym("imm-str"))) &&
					alTruthy(xaSbHasP(alStr(nth(1, o)), ws))) {
					return alCons(alCat("[AIR verify] ", alCat(fname, alCat(": worker ", alCat(alStr(nth(1, o)), " referenced outside a direct call (C-U2)")))), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// C-U2 errors of blocks `b..nb-1`: a worker of `ws` named by any operand other than a direct call's callee.
func xaAirWproofU2Blks(blocks any, b any, nb any, fname any, ws any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		a1 := func() any {
			if (term == nil) {
				return acc
			} else {
				return xaAirWproofU2Ops(
					func() any { if alTruthy(xaAirWproofWorkerCallP(alStr(xaAirTermOp(term)), xaAirTermArgs(term), ws)) { return alTail(xaAirTermArgs(term)) }; return xaAirTermArgs(term) }(),
					fname,
					ws,
					acc,
				)
			}
		}()
		return xaAirWproofU2Blks(
			blocks,
			alWrap((b + 1)),
			nb,
			fname,
			ws,
			xaAirWproofU2Insts(xaAirBlkInsts(blk), 0, fname, ws, a1),
		)
	}
}

// C-U2 errors of instructions `i..`.
func xaAirWproofU2Insts(insts any, i any, fname any, ws any, acc any) any {
	if (i >= alLen(insts)) {
		return acc
	} else {
		x := alVecRef(insts, i)
		args := xaAirInstArgs(x)
		return xaAirWproofU2Insts(
			insts,
			alWrap((i + 1)),
			fname,
			ws,
			xaAirWproofU2Ops(
				func() any { if alTruthy(xaAirWproofWorkerCallP(alStr(xaAirInstOp(x)), args, ws)) { return alTail(args) }; return args }(),
				fname,
				ws,
				acc,
			),
		)
	}
}

// Verifier backstop over a module's functions `fns` (C-U1, C-U2, C-F1..C-F3, C-N1) given the module's twins `tm`:
// every call of a worker (a module twin or a target the function's `wproof-calls` names) must re-derive its `wproof`
// clause (rejecting instead of demoting), no operand names a worker outside a direct call, and the claim facts obey
// xa-air-wproof-fact-errs; errors are consed onto `errs`.
func xaAirWproofVerifyFns(fns any, tm any, errs any) any {
	if (fns == nil) {
		return errs
	} else {
		fn := alHead(fns)
		blocks := xaAirFnBlocks(fn)
		fname := alStr(xaAirFnName(fn))
		ws := xaAirWproofFnWorkers(fn, tm)
		e1 := func() any { if (vecp(blocks) && alTruthy(xaAirWproofLHasSitesP(fn, ws))) { return xaAppendFast(alTail(xaAirWproofLRun(fn, true, ws)), errs) }; return errs }()
		e2 := func() any { if vecp(blocks) { return xaAirWproofU2Blks(blocks, 0, alLen(blocks), fname, ws, e1) }; return e1 }()
		e3 := func() any { if alTruthy(xaAirWproofCertLeftP(xaAirFnParams(fn))) { return alCons(alCat("[AIR verify] ", alCat(fname, ": internal (cert ...) fact on a parameter (C-F2)")), e2) }; return e2 }()
		e4 := func() any { if vecp(blocks) { return xaAirWproofFactErrs(fn, fname, e3) }; return e3 }()
		return xaAirWproofVerifyFns(alTail(fns), tm, e4)
	}
}

// Map of every twin of `fns` (name -> its `wproof-body` entry facts).
func xaAirWproofTwinMap(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		efs := xaAirWproofTwinFacts(alHead(fns))
		return xaAirWproofTwinMap(
			alTail(fns),
			func() any { if (efs == nil) { return acc }; return xaSbPut(xaAirFnName(alHead(fns)), efs, acc) }(),
		)
	}
}

// Errors for the sites among `ops`-carrying instructions `xs` (instructions or terminators as `(op args attrs)`)
// whose clause facts differ from the entry list of the twin they enter (`tm`).
func xaAirWproofXchk(xs any, tm any, fname any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		x := alHead(xs)
		cl := xaAirWproofClauseOf(nth(2, x))
		cn := xaAirVCalleeName(nth(1, x))
		want := func() any { if stringp(cn) { return xaSbGetVal(cn, tm) }; return nil }()
		have := func() any { if (pairp(cl) && pairp(alTail(cl)) && pairp(alTail(alTail(cl))) && pairp(nth(2, alTail(cl)))) { return xaAirWproofWitFacts(alTail(nth(2, alTail(cl))), nil) }; return nil }()
		return xaAirWproofXchk(
			alTail(xs),
			tm,
			fname,
			func() any {
				if (pairp(cl) &&
					pairp(want) &&
					(!(alTruthy(xaAirWproofFactsSubP(want, have)) && alTruthy(xaAirWproofFactsSubP(have, want))))) {
					return alCons(alCat("[AIR verify] ", alCat(fname, alCat(": wproof site of ", alCat(cn, " does not match its twin entry facts")))), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// `(op args attrs)` triples of every instruction and terminator of blocks `b..nb-1`.
func xaAirWproofTriples(blocks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		a1 := func() any { if (term == nil) { return acc }; return alCons([]any{xaAirTermOp(term), xaAirTermArgs(term), xaAirTermAttrs(term)}, acc) }()
		return xaAirWproofTriples(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirWproofTriplesInsts(xaAirBlkInsts(blk), 0, a1),
		)
	}
}

// Triples of instructions `i..`.
func xaAirWproofTriplesInsts(insts any, i any, acc any) any {
	if (i >= alLen(insts)) {
		return acc
	} else {
		x := alVecRef(insts, i)
		return xaAirWproofTriplesInsts(
			insts,
			alWrap((i + 1)),
			alCons([]any{xaAirInstOp(x), xaAirInstArgs(x), xaAirInstAttrs(x)}, acc),
		)
	}
}

// Module backstop: xa-air-wproof-verify-fns over `fns`, plus every `wproof` site's facts against the entry list of the
// twin it enters (a twin whose entry list claims a fact one of its sites does not witness is rejected).
func xaAirWproofVerifyMod(fns any, errs any) any {
	tm := xaAirWproofTwinMap(fns, map[any]any{})
	return xaAirWproofVerifyXmod(fns, tm, xaAirWproofVerifyFns(fns, tm, errs))
}

// Cross-check loop of xa-air-wproof-verify-mod.
func xaAirWproofVerifyXmod(fns any, tm any, errs any) any {
	if ((fns == nil) || (alLen(tm) == 0)) {
		return errs
	} else {
		blocks := xaAirFnBlocks(alHead(fns))
		return xaAirWproofVerifyXmod(
			alTail(fns),
			tm,
			func() any {
				if vecp(blocks) {
					return xaAirWproofXchk(
						xaAirWproofTriples(blocks, 0, alLen(blocks), nil),
						tm,
						alStr(xaAirFnName(alHead(fns))),
						errs,
					)
				} else {
					return errs
				}
			}(),
		)
	}
}

// True when a parameter of `ps` carries an internal `cert` wrapper.
func xaAirWproofCertLeftP(ps any) any {
	if (ps == nil) {
		return nil
	} else if alTruthy(xaAirWproofCertInP(xaAirVParamFacts(alHead(ps)))) {
		return true
	} else {
		return xaAirWproofCertLeftP(alTail(ps))
	}
}

// True when the fact list `fs` holds a `cert` wrapper.
func xaAirWproofCertInP(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) && alEqual(alStr(alHead(alHead(fs))), "cert")) {
		return true
	} else {
		return xaAirWproofCertInP(alTail(fs))
	}
}

// True when instruction `i` of `insts` cannot kill a witness whose operand chain holds the roots of `own`: a safe
// instruction (xa-air-wproof-safe-inst-p), or a store into a still-unescaped fresh allocation outside that chain.
func xaAirWproofKfInstP(fi any, own any, insts any, i any) any {
	ins := alVecRef(insts, i)
	args := xaAirInstArgs(ins)
	b := func() any { if (alEqual(alStr(xaAirInstOp(ins)), "l.store") && pairp(args) && pairp(alTail(args))) { return xaAirH2lVsRoot(nth(1, args), alVecRef(fi, 3)) }; return nil }()
	ve := func() any { if ((b == nil) || alHas(own, b)) { return nil }; return xaAirVValEntry(b, alVecRef(fi, 2)) }()
	d := func() any { if pairp(ve) { return xaAirH2lVsDefInst(b, alVecRef(fi, 2), alVecRef(fi, 1)) }; return nil }()
	o := func() any { if (d == nil) { return "" }; return alStr(xaAirInstOp(d)) }()
	return alOr(
		xaAirWproofSafeInstP(ins),
		func() any {
			return alAnd(
				(alEqual(o, "l.alloc") || alEqual(o, "l.alloc.fill")),
				func() any {
					return alAnd(
						xaAirWproofDstsHaveP(xaAirInstDsts(d), b),
						func() any {
							return alAnd(
								alEq(xaAirBlkInsts(alVecRef(alVecRef(fi, 1), nth(3, ve))), insts),
								func() any {
									return alAnd(
										(nth(4, ve) < i),
										func() any {
											return xaAirWproofNoescP(fi, b, insts, alWrap((nth(4, ve) + 1)), i)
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

// True when instructions `k..i` of `insts` use the allocation `b` only as an `l.store` base: no tag, call, stored
// value, address arithmetic or other alias of it exists yet, so a store into it cannot reach a witnessed value.
func xaAirWproofNoescP(fi any, b any, insts any, k any, i any) any {
	x := func() any { if (k > i) { return nil }; return alVecRef(insts, k) }()
	as := func() any { if (x == nil) { return nil }; return xaAirInstArgs(x) }()
	st := ((!(x == nil)) && alEqual(alStr(xaAirInstOp(x)), "l.store") && pairp(as) && pairp(alTail(as)))
	if (x == nil) {
		return true
	} else if alTruthy(xaAirWproofEscP(
		func() any { if alTruthy(st) { return alCons(alHead(as), alTail(alTail(as))) }; return as }(),
		b,
		alVecRef(fi, 3),
	)) {
		return nil
	} else {
		return xaAirWproofNoescP(fi, b, insts, alWrap((k + 1)), i)
	}
}

// True when an operand of `ops` (nested lists included) is a variable whose root is `b`.
func xaAirWproofEscP(ops any, b any, subst any) any {
	if (!pairp(ops)) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alEqual(xaAirH2lVsRoot(alHead(ops), subst), b)) {
		return true
	} else if (pairp(alHead(ops)) && (!(alEq(xaAirVOpTag(alHead(ops)), alSym("var"))))) {
		return xaAirWproofEscP(append(alHead(ops), alTail(ops)), b, subst)
	} else {
		return xaAirWproofEscP(alTail(ops), b, subst)
	}
}

// True when instructions `i..n-1` of `insts` are kill-free for the chain `own`.
func xaAirWproofKfInstsP(fi any, own any, insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirWproofKfInstP(fi, own, insts, i)) {
		return xaAirWproofKfInstsP(fi, own, insts, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Adds block `x` as a successor of each predecessor in `ps` inside dense `!vec` `sm`.
// local
// !unique: sm: !vec, -> !vec
func xaAirWproofSuccAddV(ps any, x int64, sm []any) []any {
	if (ps == nil) {
		return sm
	} else {
		p := alHead(ps)
		return xaAirWproofSuccAddV(alTail(ps), x, vecSet(sm, p, alCons(x, alVecRef(sm, p))))
	}
}

// Builds a dense successor vector (length `nb`) once from predecessor map `preds`.
// local
// !unique: sm: !vec, -> !vec
func xaAirWproofSuccsV(preds any, b int64, nb int64, sm []any) []any {
	if (b >= nb) {
		return sm
	} else {
		return xaAirWproofSuccsV(preds, alWrap((b + 1)), nb, xaAirWproofSuccAddV(alGet(preds, b), b, sm))
	}
}

// Dense `!i64-vec` forward reachability marking `seen` on push so each block enters `work` at most once.
// local
// !unique: seen: !i64-vec
func xaAirWproofReachVPush(ns any, work any, nbr []any, seen []int64, acc any) any {
	if pairp(ns) {
		y := alHead(ns)
		if (alVecRef(seen, y) == 0) {
			return xaAirWproofReachVPush(alTail(ns), alCons(y, work), nbr, i64VecSet(seen, y, 1), alCons(y, acc))
		} else {
			return xaAirWproofReachVPush(alTail(ns), work, nbr, seen, acc)
		}
	} else if (work == nil) {
		return alCons(seen, acc)
	} else {
		return xaAirWproofReachVPush(alVecRef(nbr, alHead(work)), alTail(work), nbr, seen, acc)
	}
}

// Dense `!i64-vec` forward reachability from `work` through neighbor vector `nbr`; returns `(seen-vec . visited-list)`.
// local
// !unique: seen: !i64-vec
func xaAirWproofReachV(work any, nbr []any, seen []int64, acc any) any {
	return xaAirWproofReachVPush(work, nil, nbr, seen, acc)
}

// Dense `!i64-vec` backward reachability marking `seen` on push through predecessor map `nbr`.
// local
// !unique: seen: !i64-vec, -> !i64-vec
func xaAirWproofReachMPush(ns any, work any, nbr any, seen []int64) []int64 {
	if pairp(ns) {
		y := alHead(ns)
		if (alVecRef(seen, y) == 0) {
			return xaAirWproofReachMPush(alTail(ns), alCons(y, work), nbr, i64VecSet(seen, y, 1))
		} else {
			return xaAirWproofReachMPush(alTail(ns), work, nbr, seen)
		}
	} else if (work == nil) {
		return seen
	} else {
		return xaAirWproofReachMPush(alGet(nbr, alHead(work)), alTail(work), nbr, seen)
	}
}

// Dense `!i64-vec` backward reachability from `work` through predecessor map `nbr`.
// local
// !unique: seen: !i64-vec, -> !i64-vec
func xaAirWproofReachM(work any, nbr any, seen []int64) []int64 {
	return xaAirWproofReachMPush(work, nil, nbr, seen)
}

// True when every block of `ks` that can also reach the target (dense `bk` vector) is kill-free as a whole.
// local
func xaAirWproofMidKfV(fi any, own any, ks any, bk []int64) any {
	if (ks == nil) {
		return true
	} else if ((!(alVecRef(bk, alHead(ks)) == 0)) &&
		alTruthy(func() any {
			is := xaAirBlkInsts(alVecRef(alVecRef(fi, 1), alHead(ks)))
			return (!(alTruthy(xaAirWproofKfInstsP(fi, own, is, 0, alLen(is)))))
		}())) {
		return nil
	} else {
		return xaAirWproofMidKfV(fi, own, alTail(ks), bk)
	}
}

// True when no instruction that may kill a witness with chain `own` lies on any path from just after instruction `j`
// of block `q` (-1: the block start) to just before instruction `upto` of block `p` (-1: its terminator); false when
// no such path exists. Blocks on a path through a cycle are checked whole.
func xaAirWproofKfP(fi any, own any, q any, j any, p any, upto any) any {
	blocks := alVecRef(fi, 1)
	nb := alLen(blocks)
	qis := xaAirBlkInsts(alVecRef(blocks, q))
	pis := xaAirBlkInsts(alVecRef(blocks, p))
	pn := func() any { if (upto < 0) { return alLen(pis) }; return upto }()
	direct := ((q == p) && (j < pn))
	if (alTruthy(direct) && (!(alTruthy(xaAirWproofKfInstsP(fi, own, qis, alWrap((j + 1)), pn))))) {
		return nil
	} else {
		dr := func() any { if (alLen(fi) > 11) { return alVecRef(fi, 11) }; return nil }()
		if ((!(dr == nil)) && (alVecRef(dr, q) >= 0) && (alVecRef(dr, q) >= alVecRef(dr, p))) {
			return direct
		} else {
			sm := func() any { if ((alLen(fi) > 10) && vecp(alVecRef(fi, 10))) { return alVecRef(fi, 10) }; return xaAirWproofSuccsV(alVecRef(fi, 5), 0, nb, xaAirMkVecFill(nb, nil)) }()
			qsuccs := alVecRef(sm, q)
			if (qsuccs == nil) {
				return direct
			} else {
				fwr := xaAirWproofReachV(qsuccs, sm, i64VecMake(nb, 0), nil)
				around := (!(alVecRef(alHead(fwr), p) == 0))
				if (!alTruthy(around)) {
					return direct
				} else {
					return alAnd(
						xaAirWproofKfInstsP(fi, own, qis, alWrap((j + 1)), alLen(qis)),
						func() any {
							return alAnd(
								xaAirWproofKfInstsP(fi, own, pis, 0, pn),
								func() any {
									return xaAirWproofMidKfV(
										fi,
										own,
										alTail(fwr),
										xaAirWproofReachM(alGet(alVecRef(fi, 5), p), alVecRef(fi, 5), i64VecMake(nb, 0)),
									)
								},
							)
						},
					)
				}
			}
		}
	}
}

// `(positions . own)` of the witness origins in the operand chains of `ops`: the `(b . i)` of every defining
// non-`h.const` instruction (through refine/check substitution, operands and AIR-L join arguments), `own` the roots
// seen; `l.tag X 5` owns `X` without walking its construction stores. 'bad past `fuel` or for an unknown position.
func xaAirWproofAnchors(fi any, lvl any, ops any, fuel any, own any, acc any) any {
	if (ops == nil) {
		return alCons(acc, own)
	} else if (fuel <= 0) {
		return alSym("bad")
	} else {
		r := func() any { if alEq(xaAirVOpTag(alHead(ops)), alSym("var")) { return xaAirH2lVsRoot(alHead(ops), alVecRef(fi, 3)) }; return nil }()
		if ((r == nil) || alHas(own, r)) {
			return xaAirWproofAnchors(fi, lvl, alTail(ops), fuel, own, acc)
		} else {
			ins := xaAirH2lVsDefInst(r, alVecRef(fi, 2), alVecRef(fi, 1))
			o := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
			pos := func() any { if ((ins == nil) || alEqual(o, "h.const")) { return nil }; return xaAirWproofDefPos(fi, r) }()
			tagX := func() any { if alEqual(o, "l.tag") { return xaAirH2lVsRoot(alHead(xaAirInstArgs(ins)), alVecRef(fi, 3)) }; return nil }()
			more := func() any {
				if stringp(tagX) {
					return nil
				} else if (!(ins == nil)) {
					return xaAirInstArgs(ins)
				} else if alTruthy(lvl) {
					return xaAirWproofJoinArgs(fi, r)
				} else {
					return nil
				}
			}()
			if ((!(ins == nil)) && (!(alEqual(o, "h.const"))) && (pos == nil)) {
				return alSym("bad")
			} else {
				return xaAirWproofAnchors(
					fi,
					lvl,
					xaAppendFast(more, alTail(ops)),
					alWrap((fuel - 1)),
					alPut(func() any { if stringp(tagX) { return alPut(own, tagX, true) }; return own }(), r, true),
					func() any { if (pos == nil) { return acc }; return alCons(pos, acc) }(),
				)
			}
		}
	}
}

// Incoming arguments of AIR-L join parameter `r` over every edge (none for an entry or unknown parameter).
func xaAirWproofJoinArgs(fi any, r any) any {
	pd := xaSbGetVal(r, alHead(alVecRef(fi, 4)))
	eds := func() any { if ((pd == nil) || (alHead(pd) == 0)) { return nil }; return xaSbGetVal(xaAirBlkName(alVecRef(alVecRef(fi, 1), alHead(pd))), alTail(alVecRef(fi, 4))) }()
	return xaAirWproofNthArgs(eds, alTail(pd), nil)
}

// Argument `j` of each edge `(pred . args)` of `eds`.
func xaAirWproofNthArgs(eds any, j any, acc any) any {
	if (eds == nil) {
		return acc
	} else if (j < xaListLen(alTail(alHead(eds)))) {
		return xaAirWproofNthArgs(alTail(eds), j, alCons(nth(j, alTail(alHead(eds))), acc))
	} else {
		return xaAirWproofNthArgs(alTail(eds), j, acc)
	}
}

// `(b . i)` of the instruction defining root `r`, else nil (O(1) via `valtbl` index with scan fallback).
func xaAirWproofDefPos(fi any, r any) any {
	ve := xaAirVValEntry(r, alVecRef(fi, 2))
	blocks := alVecRef(fi, 1)
	b := func() any { if (pairp(ve) && numberp(nth(3, ve))) { return nth(3, ve) }; return -1 }()
	if ((b < 0) || (b >= alLen(blocks))) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		vi := func() any { if pairp(ve) { return nth(3, func() any { if pairp(ve) { return alTail(ve) }; return nil }()) }; return nil }()
		if (numberp(vi) &&
			(vi >= 0) &&
			(vi < alLen(insts)) &&
			alTruthy(xaAirWproofDstsHaveP(xaAirInstDsts(alVecRef(insts, vi)), r))) {
			return alCons(b, vi)
		} else {
			i := xaAirWproofDstIdx(insts, 0, r)
			if (i < 0) {
				return nil
			} else {
				return alCons(b, i)
			}
		}
	}
}

// Index of the instruction of `insts` (from `i`) that defines `r`, else -1.
func xaAirWproofDstIdx(insts any, i any, r any) any {
	if (i >= alLen(insts)) {
		return -1
	} else if alTruthy(xaAirWproofDstsHaveP(xaAirInstDsts(alVecRef(insts, i)), r)) {
		return i
	} else {
		return xaAirWproofDstIdx(insts, alWrap((i + 1)), r)
	}
}

// True when the destination list `ds` names `r`.
func xaAirWproofDstsHaveP(ds any, r any) any {
	if (ds == nil) {
		return nil
	} else if (pairp(alHead(ds)) && alEqual(alHead(alHead(ds)), r)) {
		return true
	} else {
		return xaAirWproofDstsHaveP(alTail(ds), r)
	}
}

// True when every witness origin of the operand chains of `ops` reaches the point before instruction `i` of block `b`
// (-1: its terminator) along kill-free paths only.
func xaAirWproofOpsKfP(fi any, lvl any, ops any, b any, i any) any {
	a := xaAirWproofAnchors(fi, lvl, ops, 64, map[any]any{}, nil)
	return alAnd(
		(!(alEq(a, alSym("bad")))),
		func() any {
			return xaAirWproofPossKfP(fi, alTail(a), alHead(a), b, i)
		},
	)
}

// True when each origin `(q . j)` of `as` reaches the target kill-free.
func xaAirWproofPossKfP(fi any, own any, as any, b any, i any) any {
	if (as == nil) {
		return true
	} else if alTruthy(xaAirWproofKfP(fi, own, alHead(alHead(as)), alTail(alHead(as)), b, i)) {
		return xaAirWproofPossKfP(fi, own, alTail(as), b, i)
	} else {
		return nil
	}
}

// True for a canonical `shape` fact (the other canonical facts are `len-lin` forms `(K . terms)`).
func xaAirWproofShapeP(cn any) any {
	return (pairp(cn) && alEqual(alHead(cn), "shape"))
}

// True when one fact `(I . canon)` of `fs` is a `shape` fact.
func xaAirWproofAnyShapeP(fs any) any {
	if (fs == nil) {
		return nil
	} else if alTruthy(xaAirWproofShapeP(alTail(alHead(fs)))) {
		return true
	} else {
		return xaAirWproofAnyShapeP(alTail(fs))
	}
}

// Facts of `fs` without the raw `("shape" "*" ...)` site atom sets.
func xaAirWproofCooked(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if (alTruthy(xaAirWproofShapeP(alTail(alHead(fs)))) && alEqual(nth(1, alTail(alHead(fs))), "*")) {
		return xaAirWproofCooked(alTail(fs), acc)
	} else {
		return xaAirWproofCooked(alTail(fs), alCons(alHead(fs), acc))
	}
}

// Atom `"w:O:K:V"` of the word at tagged offset `o`.
func xaAirWproofWAtom(o any, k any, v any) any {
	return alCat("w:", alCat(alStr(o), alCat(":", alCat(k, alCat(":", v)))))
}

// Struct symbol a constant operand names (`h.const (sym S)`, through `l.val.bits` on AIR-L), else nil.
func xaAirWproofSymOf(fi any, op any) any {
	d := func() any { if alEq(xaAirVOpTag(op), alSym("var")) { return xaAirWproofLDef(fi, op) }; return nil }()
	o := func() any { if (d == nil) { return "" }; return alStr(xaAirInstOp(d)) }()
	a := func() any { if (d == nil) { return nil }; return alHead(xaAirInstArgs(d)) }()
	if (alEqual(o, "h.const") && alEq(xaAirVOpTag(a), alSym("imm-sym"))) {
		return alStr(xaAirVOpArg1(a))
	} else if alEqual(o, "l.val.bits") {
		return xaAirWproofSymOf(fi, a)
	} else {
		return nil
	}
}

// Integer a constant operand names (an immediate or `h.const (i K)`), else nil.
func xaAirWproofIntOf(fi any, op any) any {
	d := func() any { if alEq(xaAirVOpTag(op), alSym("var")) { return xaAirWproofLDef(fi, op) }; return nil }()
	a := func() any { if ((!(d == nil)) && alEqual(alStr(xaAirInstOp(d)), "h.const")) { return alHead(xaAirInstArgs(d)) }; return op }()
	if (alEq(xaAirVOpTag(a), alSym("imm-i")) && numberp(xaAirVOpArg1(a))) {
		return xaAirVOpArg1(a)
	} else {
		return nil
	}
}

// Layout atoms the constructor of root `r` establishes: an AIR-H `h.vec.new` (a struct is a vector whose slot 0 is its
// symbol) or a fresh `l.alloc` that `l.tag X 5` tags, with its header word and the constant words stored into it
// before tagging; nil otherwise.
func xaAirWproofObjAtoms(fi any, r any) any {
	ins := xaAirH2lVsDefInst(r, alVecRef(fi, 2), alVecRef(fi, 1))
	o := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if alEqual(o, "h.vec.new") {
		s := func() any { if pairp(args) { return xaAirWproofSymOf(fi, alHead(args)) }; return nil }()
		return alCons("tag5", alCons("sub:104", alCons(xaAirWproofWAtom(3, "i", alStr(xaListLen(args))), func() any { if stringp(s) { return []any{xaAirWproofWAtom(11, "s", s)} }; return nil }())))
	} else if (alEqual(o, "l.tag") && (xaListLen(args) == 2) && alTruthy(xaAirWproofImmP(nth(1, args), 5))) {
		return xaAirWproofAllocAtoms(fi, r, alHead(args))
	} else {
		return nil
	}
}

// Atoms of the tagged allocation `xop` that `l.tag` defines as `r`: the `l.alloc (i SIZE) (i HDR)` in the same block
// and every store into it between the allocation and the tag; nil when the pointer escapes before the tag.
func xaAirWproofAllocAtoms(fi any, r any, xop any) any {
	x := func() any { if alEq(xaAirVOpTag(xop), alSym("var")) { return xaAirVOpArg1(xop) }; return nil }()
	ap := func() any { if (x == nil) { return nil }; return xaAirWproofDefPos(fi, x) }()
	tp := xaAirWproofDefPos(fi, r)
	insts := func() any { if (ap == nil) { return nil }; return xaAirBlkInsts(alVecRef(alVecRef(fi, 1), alHead(ap))) }()
	a := func() any { if (ap == nil) { return nil }; return alVecRef(insts, alTail(ap)) }()
	aa := func() any { if (a == nil) { return nil }; return xaAirInstArgs(a) }()
	if ((a == nil) ||
		(tp == nil) ||
		(!(alHead(ap) == alHead(tp))) ||
		(!(alEqual(alStr(xaAirInstOp(a)), "l.alloc"))) ||
		(!(xaListLen(aa) == 2)) ||
		(!(alEq(xaAirVOpTag(nth(1, aa)), alSym("imm-i"))))) {
		return nil
	} else {
		h := xaAirVOpArg1(nth(1, aa))
		return xaAirWproofStoreAtoms(
			fi,
			insts,
			alWrap((alTail(ap) + 1)),
			alTail(tp),
			x,
			[]any{"tag5", alCat("sub:", alStr((h & 248))), alCat("hsz:", alStr(alShr(h, 8)))},
		)
	}
}

// Atoms `acc` updated by the instructions `i..n-1` before the tag of allocation `x`: a constant store at a fixed
// offset sets that word's atom, any other store there clears it, and any other use of `x` (an escape) gives nil.
func xaAirWproofStoreAtoms(fi any, insts any, i any, n any, x any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		st := (alEqual(alStr(xaAirInstOp(ins)), "l.store") &&
			(xaListLen(args) == 4) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, args)), x))
		if (alTruthy(st) && alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i"))) {
			o := alWrap((xaAirVOpArg1(nth(2, args)) - 5))
			kept := xaAirWproofDropPfx(acc, alCat("w:", alCat(alStr(o), ":")), nil)
			iv := xaAirWproofIntOf(fi, nth(3, args))
			sv := xaAirWproofSymOf(fi, nth(3, args))
			at := func() any {
				if (numberp(iv) && alEq(xaAirVOpTag(nth(3, args)), alSym("imm-i"))) {
					return xaAirWproofWAtom(o, "i", alStr(iv))
				} else if stringp(sv) {
					return xaAirWproofWAtom(o, "s", sv)
				} else {
					return nil
				}
			}()
			return xaAirWproofStoreAtoms(
				fi,
				insts,
				alWrap((i + 1)),
				n,
				x,
				func() any { if (at == nil) { return kept }; return alCons(at, kept) }(),
			)
		} else if alTruthy(xaAirWproofUsesP(args, x)) {
			return nil
		} else {
			return xaAirWproofStoreAtoms(fi, insts, alWrap((i + 1)), n, x, acc)
		}
	}
}

// Atoms of `as` that do not start with `pfx`.
func xaAirWproofDropPfx(as any, pfx any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else if alTruthy(stringEqAt(alHead(as), 0, pfx)) {
		return xaAirWproofDropPfx(alTail(as), pfx, acc)
	} else {
		return xaAirWproofDropPfx(alTail(as), pfx, alCons(alHead(as), acc))
	}
}

// True when an operand of `args` is the variable `x`.
func xaAirWproofUsesP(args any, x any) any {
	if (args == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(args)), x)) {
		return true
	} else {
		return xaAirWproofUsesP(alTail(args), x)
	}
}

// Element count `k` of a plain vector whose atoms `as` hold subtag 104 and the count word `w:3:i:k`, else nil.
func xaAirWproofVecCount(as any) any {
	c := xaAirWproofAtomTail(as, "w:3:i:")
	n := func() any { if (stringp(c) && alTruthy(xaAirWproofAtomMemP("sub:104", as))) { return alInt(c) }; return nil }()
	if (numberp(n) && (!f64p(n)) && (n >= 0) && alTruthy(xaAirLinOkP(n))) {
		return n
	} else {
		return nil
	}
}

// Tail after `pfx` of the first atom of `as` starting with it, else nil.
func xaAirWproofAtomTail(as any, pfx any) any {
	if (as == nil) {
		return nil
	} else if alTruthy(stringEqAt(alHead(as), 0, pfx)) {
		return alSub(alHead(as), alLen(pfx), alLen(alHead(as)))
	} else {
		return xaAirWproofAtomTail(alTail(as), pfx)
	}
}

// Member test of atom `a` in `as`.
func xaAirWproofAtomMemP(a any, as any) any {
	if (as == nil) {
		return nil
	} else if alEqual(alHead(as), a) {
		return true
	} else {
		return xaAirWproofAtomMemP(a, alTail(as))
	}
}

// True when every atom of `as` is in `bs`.
func xaAirWproofAtomsSubP(as any, bs any) any {
	if (as == nil) {
		return true
	} else if alTruthy(xaAirWproofAtomMemP(alHead(as), bs)) {
		return xaAirWproofAtomsSubP(alTail(as), bs)
	} else {
		return nil
	}
}

// `acc` with every atom of `as` it lacks appended.
func xaAirWproofAtomsUnion(acc any, as any) any {
	if (as == nil) {
		return acc
	} else if alTruthy(xaAirWproofAtomMemP(alHead(as), acc)) {
		return xaAirWproofAtomsUnion(acc, alTail(as))
	} else {
		return xaAirWproofAtomsUnion(xaAppendFast(acc, []any{alHead(as)}), alTail(as))
	}
}

// Atoms of branch condition `c-op` on root `r` when true (AIR-H and AIR-L guards: `h.is` kinds, the tag, header subtag
// and size tests, the vector count, a slot word against a struct symbol); nil otherwise. `h.is (kind vec)` also admits
// raw structs (subtags 120, 152), so as a witness (`wit`) it gives only `tag5`; to fold or as a need it adds `sub:104`.
func xaAirWproofCondAtoms(fi any, cOp any, r any, wit any) any {
	ins := xaAirWproofLDef(fi, cOp)
	o := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if (!(xaListLen(args) == 2)) {
		return nil
	} else if alEqual(o, "h.is") {
		k := func() any { if alEq(xaAirVOpTag(nth(0, args)), alSym("imm-kind")) { return alStr(xaAirVOpArg1(nth(0, args))) }; return "" }()
		if (!(alEqual(xaAirH2lVsRoot(nth(1, args), alVecRef(fi, 3)), r))) {
			return nil
		} else if alEqual(k, "vec") {
			if alTruthy(wit) {
				return []any{"tag5"}
			} else {
				return []any{"tag5", "sub:104"}
			}
		} else if alEqual(k, "raw-f64-struct") {
			return []any{"tag5", "sub:120"}
		} else {
			return nil
		}
	} else if (alEqual(o, "l.eq") || alEqual(o, "h.fx.eq") || alEqual(o, "h.eq")) {
		a := xaAirWproofEqAtom(fi, nth(0, args), nth(1, args), r)
		if stringp(a) {
			return []any{a}
		} else if stringp(xaAirWproofEqAtom(fi, nth(1, args), nth(0, args), r)) {
			return []any{xaAirWproofEqAtom(fi, nth(1, args), nth(0, args), r)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Atom of the equality `probe = konst` on root `r` (see xa-air-wproof-cond-atoms), else nil.
func xaAirWproofEqAtom(fi any, probe any, konst any, r any) any {
	pr := xaAirWproofProbe(fi, probe, r)
	k := func() any { if (pr == nil) { return nil }; return xaAirWproofIntOf(fi, konst) }()
	sy := func() any { if (pr == nil) { return nil }; return xaAirWproofSymOf(fi, konst) }()
	if (pr == nil) {
		return nil
	} else if (alEqual(alHead(pr), "tag") && numberp(k) && (k == 5)) {
		return "tag5"
	} else if (alEqual(alHead(pr), "sub") && numberp(k)) {
		return alCat("sub:", alStr(k))
	} else if (alEqual(alHead(pr), "hsz") && numberp(k)) {
		return alCat("hsz:", alStr(k))
	} else if (alEqual(alHead(pr), "cnt8") && numberp(k) && ((k & 7) == 0)) {
		return xaAirWproofWAtom(3, "i", alStr(alShr(k, 3)))
	} else if (alEqual(alHead(pr), "cnt") && numberp(k)) {
		return xaAirWproofWAtom(3, "i", alStr(k))
	} else if (alEqual(alHead(pr), "w") && stringp(sy)) {
		return xaAirWproofWAtom(nth(1, pr), "s", sy)
	} else {
		return nil
	}
}

// Probe shape of operand `op` on root `r`: `("tag")`, `("sub")`, `("hsz")`, `("cnt8")`, `("cnt")` or `("w" O)`.
func xaAirWproofProbe(fi any, op any, r any) any {
	d := xaAirWproofLDef(fi, op)
	o := func() any { if (d == nil) { return "" }; return alStr(xaAirInstOp(d)) }()
	as := func() any { if (d == nil) { return nil }; return xaAirInstArgs(d) }()
	h := func() any { if (xaListLen(as) == 2) { return xaAirWproofLDef(fi, nth(0, as)) }; return nil }()
	ho := func() any { if (h == nil) { return "" }; return alStr(xaAirInstOp(h)) }()
	if (d == nil) {
		return nil
	} else if (alEqual(o, "h.vec.len") && alEqual(xaAirH2lVsRoot(alHead(as), alVecRef(fi, 3)), r)) {
		return []any{"cnt"}
	} else if (alEqual(o, "h.vec.ref") &&
		(xaListLen(as) == 2) &&
		alEqual(xaAirH2lVsRoot(alHead(as), alVecRef(fi, 3)), r) &&
		alEqual(xaAirWproofIntOf(fi, nth(1, as)), 0)) {
		return []any{"w", 11}
	} else if alEqual(o, "l.load") {
		if alTruthy(xaAirWproofLoadOfP(fi, d, r)) {
			return []any{"w", xaAirVOpArg1(nth(2, as))}
		} else {
			return nil
		}
	} else if alEqual(o, "l.val.bits") {
		q := xaAirWproofLDef(fi, alHead(as))
		if ((!(q == nil)) && alTruthy(xaAirWproofLoadOfP(fi, q, r))) {
			return []any{"w", xaAirVOpArg1(nth(2, xaAirInstArgs(q)))}
		} else {
			return nil
		}
	} else if (h == nil) {
		return nil
	} else if (alEqual(o, "l.and") &&
		alTruthy(xaAirWproofImmP(nth(1, as), 7)) &&
		alEqual(ho, "l.val.bits") &&
		alEqual(xaAirH2lVsRoot(alHead(xaAirInstArgs(h)), alVecRef(fi, 3)), r)) {
		return []any{"tag"}
	} else if (!(alEqual(ho, "l.load") && alTruthy(xaAirWproofLoadOfP(fi, h, r)))) {
		return nil
	} else if (alEqual(o, "l.and") &&
		alTruthy(xaAirWproofImmP(nth(1, as), 248)) &&
		alTruthy(xaAirWproofImmP(nth(2, xaAirInstArgs(h)), -5))) {
		return []any{"sub"}
	} else if (alEqual(o, "l.shr") &&
		alTruthy(xaAirWproofImmP(nth(1, as), 8)) &&
		alTruthy(xaAirWproofImmP(nth(2, xaAirInstArgs(h)), -5))) {
		return []any{"hsz"}
	} else if (alEqual(o, "l.shl") &&
		alTruthy(xaAirWproofImmP(nth(1, as), 3)) &&
		alTruthy(xaAirWproofImmP(nth(2, xaAirInstArgs(h)), 3))) {
		return []any{"cnt8"}
	} else {
		return nil
	}
}

