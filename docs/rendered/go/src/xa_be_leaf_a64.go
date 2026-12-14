// [Alien pure view (go) | 88 fns, 0 structs | 0 effectful]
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

// Allowed GPR mask: x0..x17 always, x19..x27 when cs-p; never x18 (platform), x28 (TC), x29/x30, sp.
func xaBeA64LeafGmask(csP any) any {
	return (262143 | func() any { if alTruthy(csP) { return 267911168 }; return 0 }())
}

// Allowed FPR mask: the AAPCS64 volatile d0..d7 and d16..d31 (d8..d15 strictly forbidden).
func xaBeA64LeafFmask() any {
	return 4294902015
}

// NZCV bits a condition code observes (4-bit form of `xa-be-a64-leaf-cc-mask`), -1 for an unsupported code.
func xaBeA64LeafCc4(cc any) any {
	m := xaBeA64LeafCcMask(cc)
	if (m < 0) {
		return -1
	} else {
		return alShr(m, 20)
	}
}

// True when GPR read r is defined in g (x31 only where zr-p: the encoding field means XZR, never SP).
func xaBeA64LeafGreadP(r any, g any, zrP any) any {
	return alOr(
		alAnd(zrP, func() any { return alEqual(r, 31) }),
		func() any {
			return (numberp(r) && (r >= 0) && (r <= 30) && (!((g & alWrap(alShl(1, r))) == 0)))
		},
	)
}

// True when every GPR read of ins at positions ps is defined.
func xaBeA64LeafGreadsP(ins any, ps any, g any, zrP any) any {
	return alOr(
		(ps == nil),
		func() any {
			return alAnd(
				xaBeA64LeafGreadP(nth(alHead(ps), ins), g, zrP),
				func() any {
					return xaBeA64LeafGreadsP(ins, alTail(ps), g, zrP)
				},
			)
		},
	)
}

// True when every FPR read of ins at positions ps is an allowed, defined register.
func xaBeA64LeafFreadsOkP(ins any, ps any, f any) any {
	return alOr(
		(ps == nil),
		func() any {
			return func() any {
				r := nth(alHead(ps), ins)
				return alAnd(
					numberp(r),
					func() any {
						return alAnd(
							(r >= 0),
							func() any {
								return alAnd(
									(r <= 31),
									func() any {
										return alAnd(
											(!((f & alWrap(alShl(1, r))) == 0)),
											func() any {
												return alAnd(
													(!((xaBeA64LeafFmask() & alWrap(alShl(1, r))) == 0)),
													func() any {
														return xaBeA64LeafFreadsOkP(ins, alTail(ps), f)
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
			}()
		},
	)
}

// One checked transfer: exact arity, reads defined (gr GPR positions, fr FPR positions), condition code at cc-pos
// reading only defined NZCV bits, then the writes: wk 'g (GPR at position 1, allowed by amask), 'f (FPR at 1),
// 'gg (GPRs at 1 and 2, distinct), or nil; flags-def sets NZCV bits. Returns the new state or 'fail.
func xaBeA64LeafXfer(ins any, s any, arity any, gr any, fr any, zrP any, wk any, ccPos any, flagsDef any, amask any) any {
	g := alVecRef(s, 0)
	f := alVecRef(s, 1)
	n := alVecRef(s, 2)
	cc := func() any { if alTruthy(ccPos) { return xaBeA64LeafCc4(nth(ccPos, ins)) }; return 0 }()
	d1 := nth(1, ins)
	d2 := nth(2, ins)
	gok := xaBeA64LeafGwOkP(d1, amask)
	if ((xaListLen(ins) == arity) &&
		(cc >= 0) &&
		((cc & n) == cc) &&
		alTruthy(xaBeA64LeafGreadsP(ins, gr, g, zrP)) &&
		alTruthy(xaBeA64LeafFreadsOkP(ins, fr, f)) &&
		alTruthy(func() any {
			if (wk == nil) {
				return true
			} else if alEq(wk, alSym("g")) {
				return gok
			} else if alEq(wk, alSym("f")) {
				return (numberp(d1) &&
					(d1 >= 0) &&
					(d1 <= 31) &&
					(!((xaBeA64LeafFmask() & alWrap(alShl(1, d1))) == 0)))
			} else {
				return alAnd(
					gok,
					func() any {
						return alAnd(xaBeA64LeafGwOkP(d2, amask), func() any { return (!(alEqual(d1, d2))) })
					},
				)
			}
		}())) {
		return []any{
			func() any {
				if alEq(wk, alSym("g")) {
					return (g | alWrap(alShl(1, d1)))
				} else if alEq(wk, alSym("gg")) {
					return ((g | alWrap(alShl(1, d1))) | alWrap(alShl(1, d2)))
				} else {
					return g
				}
			}(),
			func() any { if alEq(wk, alSym("f")) { return (f | alWrap(alShl(1, d1))) }; return f }(),
			(n | flagsDef),
		}
	} else {
		return alSym("fail")
	}
}

// True when r is an allowed GPR destination under amask.
func xaBeA64LeafGwOkP(r any, amask any) any {
	return (numberp(r) && (r >= 0) && (r <= 30) && (!((amask & alWrap(alShl(1, r))) == 0)))
}

// True when base register r of a memory form is an allowed, defined GPR (never sp / x29 / xzr).
func xaBeA64LeafBaseOkP(r any, s any, amask any) any {
	return alAnd(
		xaBeA64LeafGwOkP(r, amask),
		func() any {
			return xaBeA64LeafGreadP(r, alVecRef(s, 0), nil)
		},
	)
}

// Transfer of ins under the leaf allowlist (register-only integer / scalar FP forms of `xa-be-a64-leaf-mins`, plus
// sdiv/udiv, plus private negative `[x29, #off]` RA spills and Wave 4A-3 read-only `[x29, #16+slot]` caller-stack
// loads when carried in mode mo `#(mem-p spill-lo spill-hi stk-desc)`, plus foreign memory when mem-p); 'fail closes.
func xaBeA64LeafUMins(ins any, s any, amask any, mo any) any {
	memP := func() any { if vecp(mo) { return alVecRef(mo, 0) }; return mo }()
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("lbl"):
		return s
	case alSym("nop"), alSym("ret"):
		return xaBeA64LeafXfer(ins, s, 1, nil, nil, nil, nil, nil, 0, amask)
	case alSym("b"):
		return xaBeA64LeafXfer(ins, s, 2, nil, nil, nil, nil, nil, 0, amask)
	case alSym("bcond"), alSym("bcond-far"):
		return xaBeA64LeafXfer(ins, s, 3, nil, nil, nil, nil, 1, 0, amask)
	case alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"):
		return xaBeA64LeafXfer(ins, s, 3, []any{1}, nil, nil, nil, nil, 0, amask)
	case alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"):
		return xaBeA64LeafXfer(ins, s, 4, []any{1}, nil, nil, nil, nil, 0, amask)
	case alSym("movz"), alSym("movn"):
		return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
	case alSym("movk"):
		return xaBeA64LeafXfer(ins, s, 4, []any{1}, nil, nil, alSym("g"), nil, 0, amask)
	case alSym("mov-rr"), alSym("neg-r"), alSym("mvn-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"):
		return xaBeA64LeafXfer(ins, s, 3, []any{2}, nil, nil, alSym("g"), nil, 0, amask)
	case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("ror-i32"), alSym("ror-i64"):
		return xaBeA64LeafXfer(ins, s, 4, []any{2}, nil, nil, alSym("g"), nil, 0, amask)
	case alSym("ubfm"), alSym("sbfm"):
		return xaBeA64LeafXfer(ins, s, 5, []any{2}, nil, nil, alSym("g"), nil, 0, amask)
	case alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"):
		return xaBeA64LeafXfer(ins, s, 5, []any{2}, nil, true, alSym("g"), nil, 0, amask)
	case alSym("add-r"), alSym("sub-r"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("orn-r"), alSym("eor-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"):
		return xaBeA64LeafXfer(ins, s, 4, []any{2, 3}, nil, true, alSym("g"), nil, 0, amask)
	case alSym("sdiv"), alSym("udiv"):
		return xaBeA64LeafXfer(
			ins,
			s,
			func() any { if alTruthy(xaBeLeafDivTagP(nth(4, ins))) { return 5 }; return 4 }(),
			[]any{2, 3},
			nil,
			true,
			alSym("g"),
			nil,
			0,
			amask,
		)
	case alSym("madd"), alSym("msub"):
		return xaBeA64LeafXfer(ins, s, 5, []any{2, 3, 4}, nil, true, alSym("g"), nil, 0, amask)
	case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"):
		return xaBeA64LeafXfer(ins, s, 5, []any{2, 3}, nil, true, alSym("g"), nil, 0, amask)
	case alSym("adds-r"), alSym("subs-r"):
		return xaBeA64LeafXfer(ins, s, 4, []any{2, 3}, nil, true, alSym("g"), nil, 15, amask)
	case alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"):
		return xaBeA64LeafXfer(ins, s, 4, []any{2}, nil, nil, alSym("g"), nil, 15, amask)
	case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"):
		return xaBeA64LeafXfer(ins, s, 3, []any{1}, nil, nil, nil, nil, 15, amask)
	case alSym("tst-bm"), alSym("tst-bm0"):
		return xaBeA64LeafXfer(ins, s, 4, []any{1}, nil, nil, nil, nil, 15, amask)
	case alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("tst-r"):
		return xaBeA64LeafXfer(ins, s, 3, []any{1, 2}, nil, true, nil, nil, 15, amask)
	case alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		return xaBeA64LeafXfer(ins, s, 4, []any{1, 2}, nil, true, nil, nil, 15, amask)
	case alSym("ccmp-i"):
		return xaBeA64LeafXfer(ins, s, 5, []any{1}, nil, true, nil, 4, 15, amask)
	case alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"):
		return xaBeA64LeafXfer(ins, s, 5, []any{2, 3}, nil, true, alSym("g"), 4, 0, amask)
	case alSym("cset"):
		return xaBeA64LeafXfer(ins, s, 3, nil, nil, nil, alSym("g"), 2, 0, amask)
	case alSym("adr-ldr-x"):
		if alEqual(nth(2, ins), "rt_val_t") {
			return xaBeA64LeafXfer(ins, s, 3, nil, nil, nil, alSym("g"), nil, 0, amask)
		} else {
			return alSym("fail")
		}
	case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"):
		return xaBeA64LeafXfer(ins, s, 4, nil, []any{2, 3}, nil, alSym("f"), nil, 0, amask)
	case alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmov-dd"), alSym("fcvt-ds"), alSym("fcvt-sd"):
		return xaBeA64LeafXfer(ins, s, 3, nil, []any{2}, nil, alSym("f"), nil, 0, amask)
	case alSym("fmadd-d"), alSym("fmsub-d"):
		return xaBeA64LeafXfer(ins, s, 5, nil, []any{2, 3, 4}, nil, alSym("f"), nil, 0, amask)
	case alSym("fmov-dx"), alSym("scvtf-dx"):
		return xaBeA64LeafXfer(ins, s, 3, []any{2}, nil, true, alSym("f"), nil, 0, amask)
	case alSym("fmov-xd"):
		return xaBeA64LeafXfer(ins, s, 3, nil, []any{2}, nil, alSym("g"), nil, 0, amask)
	case alSym("fcmp-d"):
		return xaBeA64LeafXfer(ins, s, 3, nil, []any{1, 2}, nil, nil, nil, 15, amask)
	case alSym("fcsel-d"):
		return xaBeA64LeafXfer(ins, s, 5, nil, []any{2, 3}, nil, alSym("f"), 4, 0, amask)
	default:
		fpx := xaBeA64LeafFpXfer(ins, s, amask, mo)
		if (!(alEq(fpx, alSym("none")))) {
			return fpx
		} else if alTruthy(memP) {
			return xaBeA64LeafUMem(ins, s, amask)
		} else {
			return alSym("fail")
		}
	}
}

// Handle `[x29, #off]` private RA spill slots (negative, inside `[lo, hi)`) and Wave 4A-3 read-only caller-stack loads
// `[x29, #16 + slot]` (positive, declared in `stk-desc`); returns `'none` when ins does not use base x29.
func xaBeA64LeafFpXfer(ins any, s any, amask any, mo any) any {
	op := alHead(ins)
	if (!(vecp(mo) && (xaListLen(ins) == 4) && alEqual(nth(2, ins), 29) && numberp(nth(3, ins)))) {
		return alSym("none")
	} else {
		off := nth(3, ins)
		if (off < 0) {
			if (((off & 7) == 0) && (off >= alVecRef(mo, 1)) && (alWrap((off + 8)) <= alVecRef(mo, 2))) {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("ldur-x"):
					return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
				case alSym("stur-x"):
					return xaBeA64LeafXfer(ins, s, 4, []any{1}, nil, true, nil, nil, 0, amask)
				case alSym("ldur-d"):
					return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("f"), nil, 0, amask)
				case alSym("stur-d"):
					return xaBeA64LeafXfer(ins, s, 4, nil, []any{1}, nil, nil, nil, 0, amask)
				default:
					return alSym("fail")
				}
			} else {
				return alSym("fail")
			}
		} else if ((off >= 16) && (alLen(mo) > 3) && pairp(alVecRef(mo, 3))) {
			e := xaBeLeafStkEntry(alVecRef(mo, 3), off)
			if ((e == nil) ||
				alEq(nth(3, e), alSym("dead")) ||
				(!(alTruthy(xaBeA64LeafScaledOkP(off, nth(2, e)))))) {
				return alSym("fail")
			} else {
				tg := nth(1, e)
				h := nth(3, e)
				if alEqual(tg, "raw-f64") {
					if (pairp(h) && alEq(alHead(h), alSym("mem"))) {
						if (alEq(op, alSym("ldr-x")) && alEqual(nth(1, ins), 16)) {
							return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
						} else {
							return alSym("fail")
						}
					} else if alEq(op, alSym("ldr-d")) {
						return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("f"), nil, 0, amask)
					} else {
						return alSym("fail")
					}
				} else if (alEqual(tg, "raw-i32") && alEq(op, alSym("ldrsw-x"))) {
					return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
				} else if (alEqual(tg, "raw-u32") && alEq(op, alSym("ldr-w"))) {
					return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
				} else if (alEqual(tg, "raw-bool") && alEq(op, alSym("ldr-b"))) {
					return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
				} else if (alTruthy(member(
						tg,
						[]any{"raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-ptr56"},
					)) &&
					alEq(op, alSym("ldr-x"))) {
					return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
				} else {
					return alSym("fail")
				}
			}
		} else {
			return alSym("fail")
		}
	}
}

// Byte width of a scaled / unscaled load or store opcode, or 0.
func xaBeA64LeafLdstSize(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("str-x"), alSym("ldur-x"), alSym("stur-x"), alSym("ldr-d"), alSym("str-d"), alSym("ldur-d"), alSym("stur-d"), alSym("ldr-rx"), alSym("str-rx"), alSym("ldr-rd"), alSym("str-rd"):
		return 8
	case alSym("ldr-w"), alSym("str-w"), alSym("ldrsw-x"), alSym("ldur-w"), alSym("stur-w"), alSym("ldursw-x"), alSym("ldr-s"), alSym("str-s"), alSym("ldur-s"), alSym("stur-s"), alSym("ldr-rw"), alSym("str-rw"), alSym("ldrsw-rx"), alSym("ldr-rs"), alSym("str-rs"):
		return 4
	case alSym("ldr-h"), alSym("str-h"), alSym("ldrsh-x"), alSym("ldur-h"), alSym("stur-h"), alSym("ldursh-x"), alSym("ldr-rh"), alSym("str-rh"), alSym("ldrsh-rx"):
		return 2
	case alSym("ldr-b"), alSym("str-b"), alSym("ldrsb-x"), alSym("ldur-b"), alSym("stur-b"), alSym("ldursb-x"), alSym("ldr-rb"), alSym("str-rb"), alSym("ldrsb-rx"):
		return 1
	default:
		return 0
	}
}

// Foreign-memory half of the catalogue: scaled unsigned-offset, unscaled simm9 and register-offset GPR / D / S loads
// and stores, ldp-off / stp-off pair copies, with the base an allowed defined GPR (never sp / x29 / xzr).
func xaBeA64LeafUMem(ins any, s any, amask any) any {
	op := alHead(ins)
	sz := xaBeA64LeafLdstSize(op)
	off := nth(3, ins)
	if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("ldr-x"),
			alSym("ldr-w"),
			alSym("ldrsw-x"),
			alSym("ldr-h"),
			alSym("ldrsh-x"),
			alSym("ldr-b"),
			alSym("ldrsb-x"),
		},
	)) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) && alTruthy(xaBeA64LeafScaledOkP(off, sz))) {
			return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("ldur-x"),
			alSym("ldur-w"),
			alSym("ldursw-x"),
			alSym("ldur-h"),
			alSym("ldursh-x"),
			alSym("ldur-b"),
			alSym("ldursb-x"),
		},
	)) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) && alTruthy(xaBeA64LeafSimm9P(off))) {
			return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("g"), nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("str-x"), alSym("str-w"), alSym("str-h"), alSym("str-b")})) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) && alTruthy(xaBeA64LeafScaledOkP(off, sz))) {
			return xaBeA64LeafXfer(ins, s, 4, []any{1}, nil, true, nil, nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("stur-x"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b")})) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) && alTruthy(xaBeA64LeafSimm9P(off))) {
			return xaBeA64LeafXfer(ins, s, 4, []any{1}, nil, true, nil, nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("ldr-d"), alSym("ldr-s"), alSym("ldur-d"), alSym("ldur-s")})) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) &&
			alTruthy(func() any { if alTruthy(xaBeX64LeafInP(op, []any{alSym("ldr-d"), alSym("ldr-s")})) { return xaBeA64LeafScaledOkP(off, sz) }; return xaBeA64LeafSimm9P(off) }())) {
			return xaBeA64LeafXfer(ins, s, 4, nil, nil, nil, alSym("f"), nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("str-d"), alSym("str-s"), alSym("stur-d"), alSym("stur-s")})) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) &&
			alTruthy(func() any { if alTruthy(xaBeX64LeafInP(op, []any{alSym("str-d"), alSym("str-s")})) { return xaBeA64LeafScaledOkP(off, sz) }; return xaBeA64LeafSimm9P(off) }())) {
			return xaBeA64LeafXfer(ins, s, 4, nil, []any{1}, nil, nil, nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("ldr-rx"),
			alSym("ldr-rw"),
			alSym("ldr-rh"),
			alSym("ldr-rb"),
			alSym("ldrsw-rx"),
			alSym("ldrsh-rx"),
			alSym("ldrsb-rx"),
		},
	)) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) &&
			alTruthy(xaBeA64LeafBaseOkP(nth(3, ins), s, amask)) &&
			alTruthy(xaBeX64LeafInP(nth(4, ins), []any{0, 1}))) {
			return xaBeA64LeafXfer(ins, s, 5, nil, nil, nil, alSym("g"), nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb")})) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) &&
			alTruthy(xaBeA64LeafBaseOkP(nth(3, ins), s, amask)) &&
			alTruthy(xaBeX64LeafInP(nth(4, ins), []any{0, 1}))) {
			return xaBeA64LeafXfer(ins, s, 5, []any{1}, nil, true, nil, nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("ldr-rd"), alSym("ldr-rs")})) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) &&
			alTruthy(xaBeA64LeafBaseOkP(nth(3, ins), s, amask)) &&
			alTruthy(xaBeX64LeafInP(nth(4, ins), []any{0, 1}))) {
			return xaBeA64LeafXfer(ins, s, 5, nil, nil, nil, alSym("f"), nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("str-rd"), alSym("str-rs")})) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(2, ins), s, amask)) &&
			alTruthy(xaBeA64LeafBaseOkP(nth(3, ins), s, amask)) &&
			alTruthy(xaBeX64LeafInP(nth(4, ins), []any{0, 1}))) {
			return xaBeA64LeafXfer(ins, s, 5, nil, []any{1}, nil, nil, nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alEq(op, alSym("ldp-off")) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(3, ins), s, amask)) && alTruthy(xaBeA64LeafImm7P(nth(4, ins)))) {
			return xaBeA64LeafXfer(ins, s, 5, nil, nil, nil, alSym("gg"), nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else if alEq(op, alSym("stp-off")) {
		if (alTruthy(xaBeA64LeafBaseOkP(nth(3, ins), s, amask)) && alTruthy(xaBeA64LeafImm7P(nth(4, ins)))) {
			return xaBeA64LeafXfer(ins, s, 5, []any{1, 2}, nil, true, nil, nil, 0, amask)
		} else {
			return alSym("fail")
		}
	} else {
		return alSym("fail")
	}
}

// True when off is an aligned scaled unsigned imm12 byte offset for an access of sz bytes.
func xaBeA64LeafScaledOkP(off any, sz any) any {
	return (numberp(off) &&
		(sz > 0) &&
		(off >= 0) &&
		(alMod(off, sz) == 0) &&
		(off <= alWrap((4095 * sz))))
}

// True when off fits the unscaled simm9 range [-256, 255].
func xaBeA64LeafSimm9P(off any) any {
	return (numberp(off) && (off >= -256) && (off <= 255))
}

// True when k fits a pair simm7 (scaled by 8): [-64, 63].
func xaBeA64LeafImm7P(k any) any {
	return (numberp(k) && (k >= -64) && (k <= 63))
}

// True when two split states are equal component by component.
func xaBeA64LeafStEqP(a any, b any) any {
	return ((alVecRef(a, 0) == alVecRef(b, 0)) &&
		(alVecRef(a, 1) == alVecRef(b, 1)) &&
		(alVecRef(a, 2) == alVecRef(b, 2)))
}

// Join two states by intersection (a value or flag is defined only when defined on every incoming path).
func xaBeA64LeafMeet(a any, b any) any {
	return []any{
		(alVecRef(a, 0) & alVecRef(b, 0)),
		(alVecRef(a, 1) & alVecRef(b, 1)),
		(alVecRef(a, 2) & alVecRef(b, 2)),
	}
}

// Prove every reachable instruction (worklist of (pc . state), seen: pc -> joined state). A branch to bail is an
// exit; any other branch must name a clone label; `ret` needs the return register defined (d0 for an `f64`
// clone, x0 otherwise); a reachable fall-off fails. Returns seen or 'fail.
func xaBeA64LeafUWalk(code any, labels any, wl any, seen any, retTy any, bail any, amask any, memP any) any {
	if (wl == nil) {
		return seen
	} else {
		pc := alHead(alHead(wl))
		incoming := alTail(alHead(wl))
		old := alGet(seen, pc)
		s := func() any { if (old == nil) { return incoming }; return xaBeA64LeafMeet(old, incoming) }()
		if ((pc == nil) || (pc >= alLen(code))) {
			return alSym("fail")
		} else if ((!(old == nil)) && alTruthy(xaBeA64LeafStEqP(s, old))) {
			return xaBeA64LeafUWalk(code, labels, alTail(wl), seen, retTy, bail, amask, memP)
		} else {
			ins := alAt(code, pc)
			op := alHead(ins)
			bp := xaBeA64LeafBranchPos(op)
			lbl := func() any { if alTruthy(bp) { return nth(bp, ins) }; return nil }()
			bailP := alAnd(bp, func() any { return alEqual(lbl, bail) })
			next := xaBeA64LeafUMins(ins, s, amask, memP)
			target := func() any { if (alTruthy(bp) && (!alTruthy(bailP))) { return alGet(labels, lbl) }; return nil }()
			seen1 := alPut(seen, pc, s)
			if (alEq(next, alSym("fail")) || (alTruthy(bp) && (!alTruthy(bailP)) && (target == nil))) {
				return alSym("fail")
			} else if alEq(op, alSym("ret")) {
				if alTruthy(func() any { if alEqual(retTy, "f64") { return xaBeA64LeafFreadsOkP([]any{alSym("ret"), 0}, []any{1}, alVecRef(s, 1)) }; return xaBeA64LeafGreadP(0, alVecRef(s, 0), nil) }()) {
					return xaBeA64LeafUWalk(code, labels, alTail(wl), seen1, retTy, bail, amask, memP)
				} else {
					return alSym("fail")
				}
			} else {
				return xaBeA64LeafUWalk(
					code,
					labels,
					func() any {
						fall := func() any { if alEq(op, alSym("b")) { return alTail(wl) }; return alCons(alCons(alWrap((pc + 1)), next), alTail(wl)) }()
						if (alTruthy(bp) && (!alTruthy(bailP))) {
							return alCons(alCons(target, next), fall)
						} else {
							return fall
						}
					}(),
					seen1,
					retTy,
					bail,
					amask,
					memP,
				)
			}
		}
	}
}

// Copy the swept (reachable) instructions with private index labels; far branch forms become near (the clone is
// capped at 2048 instructions), a branch to the bailout label keeps it.
func xaBeA64LeafUEmit(code any, i any, labels any, seen any, pfx any, bail any, acc any) any {
	if (i >= alLen(code)) {
		return reverse(acc)
	} else {
		ins := alAt(code, i)
		op := alHead(ins)
		pos := xaBeA64LeafBranchPos(op)
		raw := func() any { if alTruthy(pos) { return nth(pos, ins) }; return nil }()
		l := func() any {
			if (pos == nil) {
				return nil
			} else if alEqual(raw, bail) {
				return bail
			} else {
				return xaBeA64LeafLabel(pfx, alGet(labels, raw))
			}
		}()
		a := func() any {
			if (!(alHas(seen, i))) {
				return acc
			} else if alEq(op, alSym("lbl")) {
				return alCons([]any{alSym("lbl"), xaBeA64LeafLabel(pfx, i)}, acc)
			} else if alEq(op, alSym("b")) {
				return alCons([]any{alSym("b"), l}, acc)
			} else if alTruthy(xaBeA64InListP(
				op,
				[]any{
					alSym("bcond"),
					alSym("bcond-far"),
					alSym("cbz"),
					alSym("cbnz"),
					alSym("cbz-far"),
					alSym("cbnz-far"),
				},
			)) {
				return alCons([]any{
					func() any {
						__xar_case_k := op
						switch __xar_case_k {
						case alSym("bcond-far"):
							return alSym("bcond")
						case alSym("cbz-far"):
							return alSym("cbz")
						case alSym("cbnz-far"):
							return alSym("cbnz")
						default:
							return op
						}
					}(),
					nth(1, ins),
					l,
				}, acc)
			} else if (!(pos == nil)) {
				return alCons([]any{
					func() any { if alTruthy(xaBeA64InListP(op, []any{alSym("tbz"), alSym("tbz-far")})) { return alSym("tbz") }; return alSym("tbnz") }(),
					nth(1, ins),
					nth(2, ins),
					l,
				}, acc)
			} else {
				return alCons(ins, acc)
			}
		}()
		return xaBeA64LeafUEmit(code, alWrap((i + 1)), labels, seen, pfx, bail, a)
	}
}

// GPRs instruction ins writes (position 1 for every GPR-writing catalogue form, positions 1 and 2 for ldp-off).
func xaBeA64LeafGw(ins any) any {
	op := alHead(ins)
	if alEq(op, alSym("ldp-off")) {
		return []any{nth(1, ins), nth(2, ins)}
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("movz"),
			alSym("movn"),
			alSym("movk"),
			alSym("mov-rr"),
			alSym("neg-r"),
			alSym("mvn-r"),
			alSym("clz"),
			alSym("rbit"),
			alSym("rev"),
			alSym("rev32"),
			alSym("add-i"),
			alSym("sub-i"),
			alSym("add-i12"),
			alSym("sub-i12"),
			alSym("ror-i32"),
			alSym("ror-i64"),
			alSym("ubfm"),
			alSym("sbfm"),
			alSym("and-bm"),
			alSym("orr-bm"),
			alSym("eor-bm"),
			alSym("and-bm0"),
			alSym("orr-bm0"),
			alSym("eor-bm0"),
			alSym("add-r"),
			alSym("sub-r"),
			alSym("and-r"),
			alSym("bic-r"),
			alSym("orr-r"),
			alSym("orn-r"),
			alSym("eor-r"),
			alSym("mul"),
			alSym("smulh"),
			alSym("umulh"),
			alSym("lslv"),
			alSym("lsrv"),
			alSym("asrv"),
			alSym("rorv"),
			alSym("rorv32"),
			alSym("sdiv"),
			alSym("udiv"),
			alSym("madd"),
			alSym("msub"),
			alSym("add-r-lsl"),
			alSym("add-r-lsr"),
			alSym("add-r-asr"),
			alSym("sub-r-lsl"),
			alSym("sub-r-lsr"),
			alSym("sub-r-asr"),
			alSym("and-r-lsl"),
			alSym("and-r-lsr"),
			alSym("and-r-asr"),
			alSym("orr-r-lsl"),
			alSym("orr-r-lsr"),
			alSym("orr-r-asr"),
			alSym("eor-r-lsl"),
			alSym("eor-r-lsr"),
			alSym("eor-r-asr"),
			alSym("adds-r"),
			alSym("subs-r"),
			alSym("adds-i"),
			alSym("subs-i"),
			alSym("adds-i12"),
			alSym("subs-i12"),
			alSym("csel"),
			alSym("csinc"),
			alSym("csinv"),
			alSym("csneg"),
			alSym("cset"),
			alSym("adr-ldr-x"),
			alSym("fmov-xd"),
			alSym("ldr-x"),
			alSym("ldr-w"),
			alSym("ldrsw-x"),
			alSym("ldr-h"),
			alSym("ldrsh-x"),
			alSym("ldr-b"),
			alSym("ldrsb-x"),
			alSym("ldur-x"),
			alSym("ldur-w"),
			alSym("ldursw-x"),
			alSym("ldur-h"),
			alSym("ldursh-x"),
			alSym("ldur-b"),
			alSym("ldursb-x"),
			alSym("ldr-rx"),
			alSym("ldr-rw"),
			alSym("ldr-rh"),
			alSym("ldr-rb"),
			alSym("ldrsw-rx"),
			alSym("ldrsh-rx"),
			alSym("ldrsb-rx"),
		},
	)) {
		return []any{nth(1, ins)}
	} else {
		return nil
	}
}

// Union mask of the GPRs written by xs.
func xaBeA64LeafGwMask(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeA64LeafGwMask(alTail(xs), xaBeA64LeafOrRegs(xaBeA64LeafGw(alHead(xs)), acc))
	}
}

func xaBeA64LeafOrRegs(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeA64LeafOrRegs(
			alTail(rs),
			func() any { if numberp(alHead(rs)) { return (acc | alWrap(alShl(1, alHead(rs)))) }; return acc }(),
		)
	}
}

// Strip the RA-emitted frame of a framed AArch64 clone body: `stp-pre 29 30 31 -2; mov-rr 29 31; [sub-i 31 31 S];
// [stur-x 31 29 -8]` at entry and `mov-rr 31 29; ldp-post 29 30 31 2; ret` -> `ret` at every exit. Scans actual
// negative `[x29, #off]` spill accesses to compute `#(body h spill-bytes)` (`h = 8`, `spill-bytes = -8 - min-neg`
// when negative slots exist, else `h = 0, spill-bytes = 0`), or `'fail`.
func xaBeA64LeafRaUnframe(xs any) any {
	if (!(pairp(xs) && alEqual(alHead(xs), []any{alSym("stp-pre"), 29, 30, 31, -2}))) {
		return []any{xs, 0, 0}
	} else if (!(pairp(alTail(xs)) && alEqual(nth(1, xs), []any{alSym("mov-rr"), 29, 31}))) {
		return alSym("fail")
	} else {
		r1 := alTail(alTail(xs))
		s := func() any {
			if (pairp(r1) &&
				pairp(alHead(r1)) &&
				alEq(alHead(alHead(r1)), alSym("sub-i")) &&
				alEqual(nth(1, alHead(r1)), 31) &&
				alEqual(nth(2, alHead(r1)), 31) &&
				numberp(nth(3, alHead(r1)))) {
				return nth(3, alHead(r1))
			} else {
				return 0
			}
		}()
		r2 := func() any { if (s > 0) { return alTail(r1) }; return r1 }()
		r3 := func() any { if (pairp(r2) && alEqual(alHead(r2), []any{alSym("stur-x"), 31, 29, -8})) { return alTail(r2) }; return r2 }()
		body := xaBeA64LeafUnframeExits(r3, nil)
		mneg := xaBeA64LeafMinNegFp(body, 0)
		if ((!((s & 15) == 0)) || (s > 2048) || alEq(mneg, alSym("bad"))) {
			return alSym("fail")
		} else if (mneg < 0) {
			return []any{body, 8, alWrap((-8 - mneg))}
		} else {
			return []any{body, 0, 0}
		}
	}
}

// Replace every `mov-rr 31 29; ldp-post 29 30 31 2; ret` exit with plain `(ret)`.
func xaBeA64LeafUnframeExits(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(xs), []any{alSym("mov-rr"), 31, 29}) &&
		pairp(alTail(xs)) &&
		alEqual(nth(1, xs), []any{alSym("ldp-post"), 29, 30, 31, 2}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(nth(2, xs), []any{alSym("ret")})) {
		return xaBeA64LeafUnframeExits(alTail(alTail(alTail(xs))), alCons([]any{alSym("ret")}, acc))
	} else {
		return xaBeA64LeafUnframeExits(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Minimum negative `[x29, #off]` offset used in xs (0 if none, `'bad` on misaligned or header slot `-8`).
func xaBeA64LeafMinNegFp(xs any, mn any) any {
	if (xs == nil) {
		return mn
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if (alTruthy(xaBeX64LeafInP(op, []any{alSym("ldur-x"), alSym("stur-x"), alSym("ldur-d"), alSym("stur-d")})) &&
			alEqual(nth(2, ins), 29) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) < 0)) {
			off := nth(3, ins)
			if ((!((off & 7) == 0)) || (off > -16) || (off < -256)) {
				return alSym("bad")
			} else {
				return xaBeA64LeafMinNegFp(alTail(xs), func() any { if (off < mn) { return off }; return mn }())
			}
		} else {
			return xaBeA64LeafMinNegFp(alTail(xs), mn)
		}
	}
}

// Remap ONLY negative private `[x29, #off]` RA spill slots by `delta`; positive `[x29, #16+slot]` loads stay intact.
func xaBeA64LeafRemapSpills(xs any, delta any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		return xaBeA64LeafRemapSpills(
			alTail(xs),
			delta,
			alCons(func() any {
				if (alTruthy(xaBeX64LeafInP(op, []any{alSym("ldur-x"), alSym("stur-x"), alSym("ldur-d"), alSym("stur-d")})) &&
					alEqual(nth(2, ins), 29) &&
					numberp(nth(3, ins)) &&
					(nth(3, ins) < 0)) {
					return []any{op, nth(1, ins), 29, alWrap((nth(3, ins) + delta))}
				} else {
					return ins
				}
			}(), acc),
		)
	}
}

// True when AArch64 MIR list xs references private slot `[x29, #off]`.
func xaBeA64LeafUsesFpOffP(xs any, off any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		return alAnd(
			xaBeX64LeafInP(op, []any{alSym("ldur-x"), alSym("stur-x"), alSym("ldur-d"), alSym("stur-d")}),
			func() any {
				return (alEqual(nth(2, ins), 29) && alEqual(nth(3, ins), off))
			},
		)
	}()) {
		return true
	} else {
		return xaBeA64LeafUsesFpOffP(alTail(xs), off)
	}
}

// AArch64 MIR clone of a unified leaf body with optional RA spill unframing and Wave 4A-3 `stk-desc`:
// returns `#(body tier used-cs spill h)` or nil.
func xaBeA64LeafCloneUEx(ir any, flbl any, cSym any, fixr any, ngpr any, nfpr any, retTy any, csP any, memP any, spillP any, stkDesc any) any {
	bail := xaBeLeafBailLbl(cSym)
	stkP := pairp(stkDesc)
	rest0 := func() any { if (pairp(ir) && alEqual(alHead(ir), []any{alSym("lbl"), flbl})) { return xaBeA64LeafStripDbg(alTail(ir), nil) }; return alSym("fail") }()
	bodyRaw := func() any { if (alEq(rest0, alSym("fail")) || (xaListLen(rest0) > 2048)) { return alSym("fail") }; return xaBeA64LeafStripMv(xaBeA64LeafStackTail(rest0), nil) }()
	uf := func() any {
		if alEq(bodyRaw, alSym("fail")) {
			return alSym("fail")
		} else if (alTruthy(spillP) || alTruthy(stkP)) {
			return xaBeA64LeafRaUnframe(bodyRaw)
		} else {
			return []any{bodyRaw, 0, 0}
		}
	}()
	rest := func() any { if alEq(uf, alSym("fail")) { return alSym("fail") }; return alVecRef(uf, 0) }()
	if alEq(rest, alSym("fail")) {
		return nil
	} else {
		body := xaBeA64LeafStripHead(rest, fixr, nil)
		labels := xaBeA64LeafLabels(
			body,
			0,
			map[any]any{},
			alPut(alPut(map[any]any{}, alStr(flbl), true), bail, true),
		)
		code := xaAirListToVec(body)
		amask := xaBeA64LeafGmask(csP)
		mo := func() any {
			if ((alVecRef(uf, 2) > 0) || alTruthy(stkP)) {
				return []any{
					memP,
					alWrap((0 - alWrap((alVecRef(uf, 1) + alVecRef(uf, 2))))),
					alWrap((0 - alVecRef(uf, 1))),
					stkDesc,
				}
			} else {
				return memP
			}
		}()
		init := []any{alWrap((alWrap(alShl(1, ngpr)) - 1)), alWrap((alWrap(alShl(1, nfpr)) - 1)), 0}
		seen := func() any { if alEq(labels, alSym("fail")) { return alSym("fail") }; return xaBeA64LeafUWalk(code, labels, []any{alCons(0, init)}, map[any]any{}, retTy, bail, amask, mo) }()
		if alEq(seen, alSym("fail")) {
			return nil
		} else {
			out := xaBeA64LeafUEmit(
				code,
				0,
				labels,
				seen,
				alCat(".Llf_a64_", alStr(alLen(cSym)), "_", cSym, "_"),
				bail,
				[]any{[]any{alSym("lbl"), alCat(".Lleaf_a64_", cSym)}},
			)
			mneg := func() any { if alTruthy(stkP) { return xaBeA64LeafMinNegFp(out, 0) }; return 0 }()
			spill1 := func() any {
				if (!alTruthy(stkP)) {
					return alVecRef(uf, 2)
				} else if (numberp(mneg) && (mneg < 0)) {
					return alWrap((-8 - mneg))
				} else {
					return 0
				}
			}()
			h1 := func() any {
				if (!alTruthy(stkP)) {
					return alVecRef(uf, 1)
				} else if (numberp(mneg) && (mneg < 0)) {
					return 8
				} else {
					return 0
				}
			}()
			if (alEq(mneg, alSym("bad")) || ((!alTruthy(spillP)) && (spill1 > 0))) {
				return nil
			} else {
				return []any{
					out,
					func() any { if (xaBeA64LeafBailRefs(out, bail, 0) > 0) { return 2 }; return 1 }(),
					xaBeLeafUsedCs([]any{19, 20, 21, 22, 23, 24, 25, 26, 27}, xaBeA64LeafGwMask(out, 0), nil),
					spill1,
					h1,
				}
			}
		}
	}
}

// Number of branches to the bailout label left in an AArch64 swept stream.
func xaBeA64LeafBailRefs(xs any, bail any, n any) any {
	if (xs == nil) {
		return n
	} else if alEqual(xaBeLeafMirBrLbl(alHead(xs), "aarch64"), bail) {
		return xaBeA64LeafBailRefs(alTail(xs), bail, alWrap((n + 1)))
	} else {
		return xaBeA64LeafBailRefs(alTail(xs), bail, n)
	}
}

// True when AArch64 MIR ins may write GPR r (unknown opcodes write everything).
func xaBeA64LeafWritesP(ins any, r any) any {
	op := alHead(ins)
	if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("lbl"),
			alSym("nop"),
			alSym("ret"),
			alSym("b"),
			alSym("bcond"),
			alSym("cbz"),
			alSym("cbnz"),
			alSym("tbz"),
			alSym("tbnz"),
			alSym("cmp-i"),
			alSym("cmn-i"),
			alSym("cmp-i12"),
			alSym("cmn-i12"),
			alSym("tst-bm"),
			alSym("tst-bm0"),
			alSym("cmp-r"),
			alSym("cmp-r-asr63"),
			alSym("tst-r"),
			alSym("cmp-r-lsl"),
			alSym("cmp-r-lsr"),
			alSym("cmp-r-asr"),
			alSym("tst-r-lsl"),
			alSym("tst-r-lsr"),
			alSym("tst-r-asr"),
			alSym("ccmp-i"),
			alSym("fcmp-d"),
			alSym("str-x"),
			alSym("str-w"),
			alSym("str-h"),
			alSym("str-b"),
			alSym("stur-x"),
			alSym("stur-w"),
			alSym("stur-h"),
			alSym("stur-b"),
			alSym("str-d"),
			alSym("str-s"),
			alSym("stur-d"),
			alSym("stur-s"),
			alSym("str-rx"),
			alSym("str-rw"),
			alSym("str-rh"),
			alSym("str-rb"),
			alSym("str-rd"),
			alSym("str-rs"),
			alSym("stp-off"),
			alSym("fadd-d"),
			alSym("fsub-d"),
			alSym("fmul-d"),
			alSym("fdiv-d"),
			alSym("fsqrt-d"),
			alSym("frintm-d"),
			alSym("frintp-d"),
			alSym("frintz-d"),
			alSym("fmov-dd"),
			alSym("fcvt-ds"),
			alSym("fcvt-sd"),
			alSym("fmadd-d"),
			alSym("fmsub-d"),
			alSym("fmov-dx"),
			alSym("scvtf-dx"),
			alSym("fcsel-d"),
			alSym("ldr-d"),
			alSym("ldr-s"),
			alSym("ldur-d"),
			alSym("ldur-s"),
			alSym("ldr-rd"),
			alSym("ldr-rs"),
		},
	)) {
		return nil
	} else if pairp(xaBeA64LeafGw(ins)) {
		return xaBeX64LeafInP(r, xaBeA64LeafGw(ins))
	} else {
		return true
	}
}

// The 64-bit word the materialization chain ending at index p leaves in cur: a `movz` / `movn` followed by `movk`
// writes evaluated exactly in program order (each `movk` replaces its whole halfword, so `movz x2, #1; movk x2, #0`
// is 0; Sol R1 B1), or the decoded logical immediate of `orr cur, xzr, #bitmask`. nil when the chain is broken by any
// other write to cur, a label, or the clone entry.
func xaBeA64LeafImmWord(code any, p any, cur any, ks any) any {
	if (p < 0) {
		return nil
	} else {
		ins := alVecRef(code, p)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return nil
		} else if (!(alTruthy(xaBeA64LeafWritesP(ins, cur)))) {
			return xaBeA64LeafImmWord(code, alWrap((p - 1)), cur, ks)
		} else if (alEq(op, alSym("movk")) && alEqual(nth(1, ins), cur) && alTruthy(xaBeA64LeafHwOkP(ins))) {
			return xaBeA64LeafImmWord(code, alWrap((p - 1)), cur, alCons(ins, ks))
		} else if (alTruthy(xaBeX64LeafInP(op, []any{alSym("movz"), alSym("movn")})) &&
			alEqual(nth(1, ins), cur) &&
			alTruthy(xaBeA64LeafHwOkP(ins))) {
			return xaBeA64LeafMovkApply(
				ks,
				func() any {
					v := (nth(2, ins) * xaBeLeafIvPow2(alWrap((16 * nth(3, ins)))))
					if alEq(op, alSym("movz")) {
						return v
					} else {
						return (xaBeLeafIvUmax() - v)
					}
				}(),
			)
		} else if ((ks == nil) &&
			alTruthy(xaBeX64LeafInP(op, []any{alSym("orr-bm"), alSym("orr-bm0")})) &&
			alEqual(nth(1, ins), cur) &&
			alEqual(nth(2, ins), 31)) {
			return xaBeA64LeafBmWord(
				func() any { if alEq(op, alSym("orr-bm")) { return 1 }; return 0 }(),
				nth(3, ins),
				nth(4, ins),
			)
		} else {
			return nil
		}
	}
}

func xaBeA64LeafHwOkP(ins any) any {
	return ((xaListLen(ins) == 4) &&
		numberp(nth(2, ins)) &&
		(nth(2, ins) >= 0) &&
		(nth(2, ins) <= 65535) &&
		numberp(nth(3, ins)) &&
		(nth(3, ins) >= 0) &&
		(nth(3, ins) <= 3))
}

func xaBeA64LeafMovkApply(ks any, v any) any {
	if (ks == nil) {
		return v
	} else {
		sc := xaBeLeafIvPow2(alWrap((16 * nth(3, alHead(ks)))))
		old := alMod(xaBeLeafIvFdiv(v, sc), 65536)
		return xaBeA64LeafMovkApply(alTail(ks), ((v - (old * sc)) + (nth(2, alHead(ks)) * sc)))
	}
}

// Decoded 64-bit AArch64 logical immediate (DecodeBitMasks with sf = 1) of fields n, immr, imms, or nil when reserved.
func xaBeA64LeafBmWord(n any, immr any, imms any) any {
	if (!(numberp(immr) && numberp(imms) && (immr >= 0) && (immr <= 63) && (imms >= 0) && (imms <= 63))) {
		return nil
	} else {
		len_2 := xaBeA64LeafHibit((alWrap(alShl(n, 6)) | (imms ^ 63)), 6)
		if (len_2 < 1) {
			return nil
		} else {
			es := alWrap(alShl(1, len_2))
			lv := alWrap((es - 1))
			sv := (imms & lv)
			r := (immr & lv)
			if (sv == lv) {
				return nil
			} else {
				w := (xaBeLeafIvPow2(alWrap((sv + 1))) - 1)
				m := (xaBeLeafIvPow2(es) - 1)
				e := alMod((xaBeLeafIvFdiv(w, xaBeLeafIvPow2(r)) + (w * xaBeLeafIvPow2(alWrap((es - r))))), (m + 1))
				return xaBeA64LeafBmRep(e, es, 0, 0)
			}
		}
	}
}

func xaBeA64LeafHibit(v any, k any) any {
	if (k < 0) {
		return -1
	} else if (!((v & alWrap(alShl(1, k))) == 0)) {
		return k
	} else {
		return xaBeA64LeafHibit(v, alWrap((k - 1)))
	}
}

func xaBeA64LeafBmRep(e any, es any, sh any, acc any) any {
	if (sh >= 64) {
		return acc
	} else {
		return xaBeA64LeafBmRep(e, es, alWrap((sh + es)), (acc + (e * xaBeLeafIvPow2(sh))))
	}
}

// True when x names an ordinary AArch64 GPR x0..x30 (register 31 is SP or XZR by encoding: never a chain link).
func xaBeA64LeafGprP(x any) any {
	return (numberp(x) && (x >= 0) && (x <= 30))
}

// Inverse AArch64 condition code ("" for unknown).
func xaBeA64LeafInvCc(cc any) any {
	if alEqual(cc, "eq") {
		return "ne"
	} else if alEqual(cc, "ne") {
		return "eq"
	} else if alEqual(cc, "gt") {
		return "le"
	} else if alEqual(cc, "le") {
		return "gt"
	} else if alEqual(cc, "ge") {
		return "lt"
	} else if alEqual(cc, "lt") {
		return "ge"
	} else if alEqual(cc, "hi") {
		return "ls"
	} else if alEqual(cc, "ls") {
		return "hi"
	} else if alEqual(cc, "hs") {
		return "lo"
	} else if alEqual(cc, "lo") {
		return "hs"
	} else if alEqual(cc, "cs") {
		return "cc"
	} else if alEqual(cc, "cc") {
		return "cs"
	} else {
		return ""
	}
}

// True when AArch64 ordinary GPRs a and b (x0..x30, never reg 31 SP/XZR) hold the same value just after index p:
// equal, or a straight-line `mov-rr a b` / `mov-rr b a` reached with zero intervening labels or writes to either.
func xaBeA64LeafSameValP(code any, p any, a any, b any) any {
	if (!(alTruthy(xaBeA64LeafGprP(a)) && alTruthy(xaBeA64LeafGprP(b)))) {
		return nil
	} else if alEqual(a, b) {
		return true
	} else if (p < 0) {
		return nil
	} else {
		ins := alVecRef(code, p)
		if alEq(alHead(ins), alSym("lbl")) {
			return nil
		} else if (alEqual(ins, []any{alSym("mov-rr"), a, b}) || alEqual(ins, []any{alSym("mov-rr"), b, a})) {
			return true
		} else if (alTruthy(xaBeA64LeafWritesP(ins, a)) || alTruthy(xaBeA64LeafWritesP(ins, b))) {
			return nil
		} else {
			return xaBeA64LeafSameValP(code, alWrap((p - 1)), a, b)
		}
	}
}

// True when no instruction in index range [lo, hi) writes AArch64 GPR r.
func xaBeA64LeafNoWriteIn(code any, lo any, hi any, r any) any {
	if (lo >= hi) {
		return true
	} else if alTruthy(xaBeA64LeafWritesP(alVecRef(code, lo), r)) {
		return nil
	} else {
		return xaBeA64LeafNoWriteIn(code, alWrap((lo + 1)), hi, r)
	}
}

// Reaching straight-line NZCV-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
// branches, or NZCV writers, or nil.
func xaBeA64LeafReachNzcvAny(code any, p any) any {
	return xaBeA64LeafRnaLoop(code, alWrap((p - 1)))
}

func xaBeA64LeafRnaLoop(code any, q any) any {
	if (q < 0) {
		return nil
	} else {
		ins := alVecRef(code, q)
		op := alHead(ins)
		if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("ret")) ||
			(!(xaBeLeafMirBrLbl(ins, "aarch64") == nil))) {
			return nil
		} else if alTruthy(xaBeA64LeafNzcvMayWriteP(ins)) {
			return alCons(q, ins)
		} else {
			return xaBeA64LeafRnaLoop(code, alWrap((q - 1)))
		}
	}
}

// True when 4-bit NZCV immediate `nzcv` (N=8, Z=4, C=2, V=1) satisfies AArch64 condition code `cc`.
func xaBeA64LeafNzcvSatP(nzcv any, cc any) any {
	n := (!((nzcv & 8) == 0))
	z := (!((nzcv & 4) == 0))
	c := (!((nzcv & 2) == 0))
	v := (!((nzcv & 1) == 0))
	if alEqual(cc, "eq") {
		return z
	} else if alEqual(cc, "ne") {
		return (!alTruthy(z))
	} else if alEqual(cc, "le") {
		return alOr(z, func() any { return (!(alEq(n, v))) })
	} else if alEqual(cc, "gt") {
		return ((!alTruthy(z)) && alEq(n, v))
	} else if alEqual(cc, "lt") {
		return (!(alEq(n, v)))
	} else if alEqual(cc, "ge") {
		return alEq(n, v)
	} else if alEqual(cc, "ls") {
		return alOr((!alTruthy(c)), func() any { return z })
	} else if alEqual(cc, "hi") {
		return alAnd(c, func() any { return (!alTruthy(z)) })
	} else if (alEqual(cc, "lo") || alEqual(cc, "cc")) {
		return (!alTruthy(c))
	} else if (alEqual(cc, "hs") || alEqual(cc, "cs")) {
		return c
	} else {
		return nil
	}
}

// Extract the tested ordinary GPR (x0..x30, never reg 31 SP/XZR) of an AArch64 compare instruction `ti` (or nil).
func xaBeA64LeafCmpReg(ti any) any {
	op := func() any { if pairp(ti) { return alHead(ti) }; return nil }()
	r := func() any {
		if alTruthy(xaBeX64LeafInP(
			op,
			[]any{alSym("cmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("ccmp-i")},
		)) {
			return nth(1, ti)
		} else if (alEq(op, alSym("cmp-r")) && alEqual(nth(2, ti), 31)) {
			return nth(1, ti)
		} else if (alEq(op, alSym("cmp-r")) && alEqual(nth(1, ti), 31)) {
			return nth(2, ti)
		} else {
			return nil
		}
	}()
	if alTruthy(xaBeA64LeafGprP(r)) {
		return r
	} else {
		return nil
	}
}

// True when reaching NZCV chain ending before `p` under condition `cc` (satisfied when `taken-p`, else falsified)
// proves 64-bit `cur != 0` at `p`: handles direct `cmp-i`/`cmn-i`/`cmp-r xzr` (with straight-line copy alias via
// `same-val-p`) AND peephole-fused `ccmp-i` chains (`cmp x0, #0; ccmp x1, #0, #4, gt; b.le exit` -> on fallthrough,
// `nzcv=4` satisfies `"le"`, proving BOTH `x1 > 0` AND `gt` held on `cmp x0, #0` -> `x0 > 0`).
func xaBeA64LeafNzAtP(code any, p any, cc any, takenP any, cur any, fuel any) any {
	if (fuel <= 0) {
		return nil
	} else {
		rf := xaBeA64LeafReachNzcvAny(code, p)
		q := func() any { if alTruthy(rf) { return alHead(rf) }; return -1 }()
		ti := func() any { if alTruthy(rf) { return alTail(rf) }; return nil }()
		op := func() any { if alTruthy(ti) { return alHead(ti) }; return nil }()
		if (ti == nil) {
			return nil
		} else if (alEq(op, alSym("ccmp-i")) &&
			(xaListLen(ti) == 5) &&
			alTruthy(xaBeA64LeafGprP(nth(1, ti))) &&
			numberp(nth(2, ti)) &&
			(nth(2, ti) >= 0) &&
			(nth(2, ti) <= 31) &&
			numberp(nth(3, ti)) &&
			(nth(3, ti) >= 0) &&
			(nth(3, ti) <= 15) &&
			stringp(nth(4, ti))) {
			r2 := nth(1, ti)
			imm2 := nth(2, ti)
			nzcv := nth(3, ti)
			cc1 := nth(4, ti)
			sat := xaBeA64LeafNzcvSatP(nzcv, cc)
			if (alTruthy(xaBeX64LeafInP(
					cc,
					[]any{"eq", "ne", "le", "gt", "lt", "ge", "ls", "hi", "lo", "cc", "hs", "cs"},
				)) &&
				alEq(sat, (!alTruthy(takenP)))) {
				return alOr(
					alAnd(
						xaBeA64LeafNoWriteIn(code, alWrap((q + 1)), p, r2),
						func() any {
							return alAnd(
								xaBeA64LeafNzBcondP([]any{alSym("cmp-i"), r2, imm2}, cc, takenP, r2),
								func() any {
									return xaBeA64LeafSameValP(code, alWrap((p - 1)), r2, cur)
								},
							)
						},
					),
					func() any {
						return alAnd(
							xaBeA64LeafNoWriteIn(code, alWrap((q + 1)), p, cur),
							func() any {
								return xaBeA64LeafNzAtP(code, q, cc1, true, cur, alWrap((fuel - 1)))
							},
						)
					},
				)
			} else {
				return nil
			}
		} else {
			tr := xaBeA64LeafCmpReg(ti)
			return alAnd(
				tr,
				func() any {
					return alAnd(
						xaBeA64LeafNoWriteIn(code, alWrap((q + 1)), p, tr),
						func() any {
							return alAnd(
								xaBeA64LeafNzBcondP(ti, cc, takenP, tr),
								func() any {
									return xaBeA64LeafSameValP(code, alWrap((p - 1)), tr, cur)
								},
							)
						},
					)
				},
			)
		}
	}
}

// True when AArch64 `test-ins` feeding `bcond cc` (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`:
// `cmp-i`/`cmp-i12`/`cmp-r cur xzr`, `cmn-i`/`cmn-i12` (comparing against negative immediate), or `cmp-r xzr cur`.
func xaBeA64LeafNzBcondP(testIns any, cc any, takenP any, cur any) any {
	if (testIns == nil) {
		return nil
	} else {
		ecc := func() any { if alTruthy(takenP) { return cc }; return xaBeA64LeafInvCc(cc) }()
		op := alHead(testIns)
		if ((alEq(op, alSym("cmp-i")) &&
				alEqual(nth(1, testIns), cur) &&
				numberp(nth(2, testIns)) &&
				(nth(2, testIns) >= 0) &&
				(nth(2, testIns) <= 4095)) ||
			(alEq(op, alSym("cmp-i12")) &&
				alEqual(nth(1, testIns), cur) &&
				numberp(nth(2, testIns)) &&
				(nth(2, testIns) >= 1) &&
				(nth(2, testIns) <= 4095)) ||
			(alEq(op, alSym("cmp-r")) && alEqual(nth(1, testIns), cur) && alEqual(nth(2, testIns), 31))) {
			c := func() any {
				if alEq(op, alSym("cmp-r")) {
					return 0
				} else if alEq(op, alSym("cmp-i12")) {
					return alWrap((nth(2, testIns) * 4096))
				} else {
					return nth(2, testIns)
				}
			}()
			if alEqual(ecc, "ne") {
				return (c == 0)
			} else if (alEqual(ecc, "gt") || alEqual(ecc, "hi")) {
				return (c >= 0)
			} else if (alEqual(ecc, "ge") || alEqual(ecc, "hs") || alEqual(ecc, "cs")) {
				return (c >= 1)
			} else if alEqual(ecc, "lt") {
				return (c == 0)
			} else {
				return nil
			}
		} else if (alTruthy(xaBeX64LeafInP(op, []any{alSym("cmn-i"), alSym("cmn-i12")})) &&
			alEqual(nth(1, testIns), cur) &&
			numberp(nth(2, testIns)) &&
			(nth(2, testIns) >= 1) &&
			(nth(2, testIns) <= 4095)) {
			return (alEqual(ecc, "le") || alEqual(ecc, "lt"))
		} else if (alEq(op, alSym("cmp-r")) && alEqual(nth(1, testIns), 31) && alEqual(nth(2, testIns), cur)) {
			return xaBeX64LeafInP(ecc, []any{"ne", "gt", "lt", "lo", "cc"})
		} else {
			return nil
		}
	}
}

// W1/W2 backward walk for the divisor of ONE AArch64 MIR division under that division's own witness w (Section 3.4
// (a)/(d); Sol R2-H1). W1 `('w1 . u)`: every path must reach a materialization whose exact 64-bit word is u (a
// `movz`/`movn` + `movk` chain or an `orr` bitmask with xzr; copy links only), never a zero test. W2: every path must
// reach a zero or ordered nonzero test whose nonzero edge leads to the division (`cbz`/`cbnz`, `tbz`/`tbnz` bit 63,
// or reaching `cmp-i`/`cmn-i`/`cmp-r xzr`/`ccmp-i` chain + `bcond`, with straight-line copy alias), never a constant.
// True when AArch64 instruction ins writes private frame slot `[x29 + off]` (or an unknown x29/sp store).
func xaBeA64LeafSlotWrittenP(ins any, off any) any {
	op := alHead(ins)
	return alAnd(
		xaBeX64LeafInP(
			op,
			[]any{
				alSym("stur-x"),
				alSym("stur-w"),
				alSym("stur-h"),
				alSym("stur-b"),
				alSym("stur-d"),
				alSym("stur-s"),
				alSym("str-x"),
				alSym("str-w"),
				alSym("str-h"),
				alSym("str-b"),
				alSym("str-d"),
				alSym("str-s"),
				alSym("stp-off"),
			},
		),
		func() any {
			return ((alEqual(nth(2, ins), 29) &&
					numberp(nth(3, ins)) &&
					(nth(3, ins) < alWrap((off + 8))) &&
					(off < alWrap((nth(3, ins) + 8)))) ||
				(!(alTruthy(xaBeX64LeafInP(op, []any{alSym("stur-x"), alSym("stur-d")})))))
		},
	)
}

func xaBeA64LeafWwalk(code any, preds any, p any, cur any, sarP any, w any, zin any, seen any, fuel any) any {
	if ((p < 0) || (fuel <= 0)) {
		return nil
	} else {
		ins := alVecRef(code, p)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			l := nth(1, ins)
			prev := func() any { if alHas(seen, l) { return alGet(seen, l) }; return nil }()
			st := alCons(cur, sarP)
			if alTruthy(member(st, prev)) {
				return true
			} else if ((p == 0) || ((!(alHas(preds, l))) && (xaBeLeafMirFallPred(code, p, "aarch64") < 0))) {
				return nil
			} else {
				return xaBeA64LeafWpreds(
					code,
					preds,
					func() any { if alHas(preds, l) { return alGet(preds, l) }; return nil }(),
					xaBeLeafMirFallPred(code, p, "aarch64"),
					cur,
					sarP,
					w,
					zin,
					alPut(seen, l, alCons(st, prev)),
					alWrap((fuel - 1)),
				)
			}
		} else if (cur < 0) {
			if (alEq(op, alSym("stur-x")) &&
				alEqual(nth(2, ins), 29) &&
				alEqual(nth(3, ins), cur) &&
				alTruthy(xaBeA64LeafGprP(nth(1, ins)))) {
				return xaBeA64LeafWwalk(
					code,
					preds,
					alWrap((p - 1)),
					nth(1, ins),
					sarP,
					w,
					zin,
					seen,
					alWrap((fuel - 1)),
				)
			} else if alTruthy(xaBeA64LeafSlotWrittenP(ins, cur)) {
				return nil
			} else {
				return xaBeA64LeafWwalk(code, preds, alWrap((p - 1)), cur, sarP, w, zin, seen, alWrap((fuel - 1)))
			}
		} else if (alTruthy(xaBeLeafW2P(w)) &&
			alEq(op, alSym("cbz")) &&
			alTruthy(xaBeA64LeafSameValP(code, alWrap((p - 1)), nth(1, ins), cur))) {
			return true
		} else if (alTruthy(xaBeLeafW2P(w)) &&
			alEq(op, alSym("tbz")) &&
			alEqual(nth(2, ins), 63) &&
			alTruthy(xaBeA64LeafSameValP(code, alWrap((p - 1)), nth(1, ins), cur))) {
			return true
		} else if (alTruthy(xaBeLeafW2P(w)) &&
			alEq(op, alSym("bcond")) &&
			alTruthy(xaBeA64LeafNzAtP(code, p, nth(1, ins), nil, cur, 8))) {
			return true
		} else if (alEq(op, alSym("cbnz")) && alEqual(nth(1, ins), cur)) {
			return nil
		} else if (!(alTruthy(xaBeA64LeafWritesP(ins, cur)))) {
			return xaBeA64LeafWwalk(code, preds, alWrap((p - 1)), cur, sarP, w, zin, seen, alWrap((fuel - 1)))
		} else if (alEq(op, alSym("mov-rr")) && alTruthy(xaBeA64LeafGprP(nth(2, ins)))) {
			return xaBeA64LeafWwalk(
				code,
				preds,
				alWrap((p - 1)),
				nth(2, ins),
				sarP,
				w,
				zin,
				seen,
				alWrap((fuel - 1)),
			)
		} else if (alEq(op, alSym("ldur-x")) &&
			alEqual(nth(2, ins), 29) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) < 0)) {
			return xaBeA64LeafWwalk(
				code,
				preds,
				alWrap((p - 1)),
				nth(3, ins),
				sarP,
				w,
				zin,
				seen,
				alWrap((fuel - 1)),
			)
		} else if (alEq(op, alSym("sbfm")) &&
			alEqual(nth(3, ins), 3) &&
			alEqual(nth(4, ins), 63) &&
			(!alTruthy(sarP)) &&
			alTruthy(xaBeLeafSarOkP(w)) &&
			alTruthy(xaBeA64LeafGprP(nth(2, ins))) &&
			alTruthy(xaBeA64LeafZwalk(code, preds, alWrap((p - 1)), nth(2, ins), zin, map[any]any{}, 256))) {
			return xaBeA64LeafWwalk(
				code,
				preds,
				alWrap((p - 1)),
				nth(2, ins),
				true,
				w,
				zin,
				seen,
				alWrap((fuel - 1)),
			)
		} else if alTruthy(sarP) {
			return nil
		} else if alTruthy(xaBeX64LeafInP(
			op,
			[]any{alSym("movz"), alSym("movn"), alSym("movk"), alSym("orr-bm"), alSym("orr-bm0")},
		)) {
			return xaBeLeafW1WordOkP(xaBeA64LeafImmWord(code, p, cur, nil), w)
		} else {
			return nil
		}
	}
}

// Every predecessor of a label must reach a witness: under W2 a `cbnz cur`, `tbnz cur #63`, or reaching nonzero
// `bcond` / `ccmp-i` chain edge is one; a `cbz cur` or zero-test `b.eq` edge into the label is rejected; other
// branches (and, under W1, every zero-test edge) and the fallthrough continue the walk.
func xaBeA64LeafWpreds(code any, preds any, js any, fp any, cur any, sarP any, w any, zin any, seen any, fuel any) any {
	if (js == nil) {
		if (fp >= 0) {
			return xaBeA64LeafWwalk(code, preds, fp, cur, sarP, w, zin, seen, fuel)
		} else {
			return true
		}
	} else {
		j := alHead(js)
		b := alVecRef(code, j)
		rf := func() any { if ((cur >= 0) && alEq(alHead(b), alSym("bcond"))) { return xaBeA64LeafReachNzcvAny(code, j) }; return nil }()
		ti := func() any { if alTruthy(rf) { return alTail(rf) }; return nil }()
		return alAnd(
			func() any {
				if ((cur >= 0) &&
					alTruthy(xaBeLeafW2P(w)) &&
					alEq(alHead(b), alSym("cbnz")) &&
					alTruthy(xaBeA64LeafSameValP(code, alWrap((j - 1)), nth(1, b), cur))) {
					return true
				} else if ((cur >= 0) &&
					alTruthy(xaBeLeafW2P(w)) &&
					alEq(alHead(b), alSym("tbnz")) &&
					alEqual(nth(2, b), 63) &&
					alTruthy(xaBeA64LeafSameValP(code, alWrap((j - 1)), nth(1, b), cur))) {
					return true
				} else if ((cur >= 0) &&
					alTruthy(xaBeLeafW2P(w)) &&
					alEq(alHead(b), alSym("bcond")) &&
					alTruthy(xaBeA64LeafNzAtP(code, j, nth(1, b), true, cur, 8))) {
					return true
				} else if ((cur >= 0) && alEq(alHead(b), alSym("cbz")) && alEqual(nth(1, b), cur)) {
					return nil
				} else if ((cur >= 0) &&
					alEq(alHead(b), alSym("bcond")) &&
					alEqual(nth(1, b), "eq") &&
					((ti == nil) ||
						alEq(alHead(ti), alSym("ccmp-i")) ||
						alEqual(ti, []any{alSym("cmp-i"), cur, 0}) ||
						alEqual(ti, []any{alSym("cmp-r"), cur, 31}) ||
						alEqual(ti, []any{alSym("cmp-r"), 31, cur}))) {
					return nil
				} else {
					return xaBeA64LeafWwalk(code, preds, alWrap((j - 1)), cur, sarP, w, zin, seen, fuel)
				}
			}(),
			func() any {
				return xaBeA64LeafWpreds(code, preds, alTail(js), fp, cur, sarP, w, zin, seen, fuel)
			},
		)
	}
}

// MIR low3-zero proof for the AArch64 `asr #3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero
// just after index p on EVERY path. Seeds: the clone entry (index 0, never a branch target) holds a tagged word in exactly
// the entry registers zin (packed by `lsl #3`), `lsl #sh` (`ubfm d, s, (imms + 1) mod 64, imms`) with sh = 63 - imms >= 3,
// and a materialized word divisible by 8. Transfers: `mov-rr`, `lsl` by a smaller count, `neg`, `and` with a Z operand or a
// bitmask divisible by 8, `add`/`sub` of an immediate divisible by 8 (any `add-i12`/`sub-i12`), `add`/`sub`/`orr`/`eor` of Z
// operands (a shifted second operand counts as Z for a shift >= 3), `mul` with a Z factor. Anything else fails closed.
func xaBeA64LeafZwalk(code any, preds any, p any, r any, zin any, seen any, fuel any) any {
	if ((p < 0) || (fuel <= 0) || (!alTruthy(xaBeA64LeafGprP(r)))) {
		return nil
	} else {
		ins := alVecRef(code, p)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			l := nth(1, ins)
			prev := func() any { if alHas(seen, l) { return alGet(seen, l) }; return nil }()
			fp := xaBeLeafMirFallPred(code, p, "aarch64")
			if alTruthy(member(r, prev)) {
				return true
			} else if (p == 0) {
				return alAnd((!(alHas(preds, l))), func() any { return xaBeX64LeafInP(r, zin) })
			} else if ((!(alHas(preds, l))) && (fp < 0)) {
				return nil
			} else {
				return xaBeA64LeafZpreds(
					code,
					preds,
					func() any { if alHas(preds, l) { return alGet(preds, l) }; return nil }(),
					fp,
					r,
					zin,
					alPut(seen, l, alCons(r, prev)),
					alWrap((fuel - 1)),
				)
			}
		} else if (!(alTruthy(xaBeA64LeafWritesP(ins, r)))) {
			return xaBeA64LeafZwalk(code, preds, alWrap((p - 1)), r, zin, seen, alWrap((fuel - 1)))
		} else if (!(alEqual(nth(1, ins), r))) {
			return nil
		} else {
			return xaBeA64LeafZdef(code, preds, p, ins, op, r, zin, seen, alWrap((fuel - 1)), alShr(fuel, 1))
		}
	}
}

func xaBeA64LeafZpreds(code any, preds any, js any, fp any, r any, zin any, seen any, fuel any) any {
	if (js == nil) {
		return alOr((fp < 0), func() any { return xaBeA64LeafZwalk(code, preds, fp, r, zin, seen, fuel) })
	} else {
		return alAnd(
			xaBeA64LeafZwalk(code, preds, alHead(js), r, zin, seen, fuel),
			func() any {
				return xaBeA64LeafZpreds(code, preds, alTail(js), fp, r, zin, seen, fuel)
			},
		)
	}
}

// Low3-zero transfer of the AArch64 instruction ins at index p writing r (its destination); a binary operation splits
// the fuel h between its two operand walks.
func xaBeA64LeafZdef(code any, preds any, p any, ins any, op any, r any, zin any, seen any, f1 any, h any) any {
	a := nth(2, ins)
	b := nth(3, ins)
	q := alWrap((p - 1))
	if alEq(op, alSym("mov-rr")) {
		return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1)
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{alSym("movz"), alSym("movn"), alSym("movk"), alSym("orr-bm"), alSym("orr-bm0")},
	)) {
		v := xaBeA64LeafImmWord(code, p, r, nil)
		return (numberp(v) && (alMod(v, 8) == 0))
	} else if alEq(op, alSym("ubfm")) {
		return alAnd(
			numberp(b),
			func() any {
				return alAnd(
					numberp(nth(4, ins)),
					func() any {
						return alAnd(
							(b == (alWrap((nth(4, ins) + 1)) & 63)),
							func() any {
								return alOr(
									(alWrap((63 - nth(4, ins))) >= 3),
									func() any {
										return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1)
									},
								)
							},
						)
					},
				)
			},
		)
	} else if alEq(op, alSym("neg-r")) {
		return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1)
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("and-bm"), alSym("and-bm0")})) {
		v := xaBeA64LeafBmWord(
			func() any { if alEq(op, alSym("and-bm")) { return 1 }; return 0 }(),
			b,
			nth(4, ins),
		)
		return alOr(
			(numberp(v) && (alMod(v, 8) == 0)),
			func() any {
				return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("add-i"), alSym("sub-i")})) {
		return alAnd(
			numberp(b),
			func() any {
				return alAnd(
					(alMod(b, 8) == 0),
					func() any {
						return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1)
					},
				)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("add-i12"), alSym("sub-i12")})) {
		return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1)
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("and-r"), alSym("mul")})) {
		return alOr(
			xaBeA64LeafZwalk(code, preds, q, a, zin, seen, h),
			func() any {
				return xaBeA64LeafZwalk(code, preds, q, b, zin, seen, h)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("add-r"), alSym("sub-r"), alSym("orr-r"), alSym("eor-r")})) {
		return alAnd(
			xaBeA64LeafZwalk(code, preds, q, a, zin, seen, h),
			func() any {
				return xaBeA64LeafZwalk(code, preds, q, b, zin, seen, h)
			},
		)
	} else if alEq(op, alSym("csel")) {
		return alAnd(
			alOr(alEqual(a, 31), func() any { return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, h) }),
			func() any {
				return alOr(alEqual(b, 31), func() any { return xaBeA64LeafZwalk(code, preds, q, b, zin, seen, h) })
			},
		)
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{alSym("add-r-lsl"), alSym("sub-r-lsl"), alSym("orr-r-lsl"), alSym("eor-r-lsl")},
	)) {
		return alAnd(
			numberp(nth(4, ins)),
			func() any {
				return alAnd(
					xaBeA64LeafZwalk(code, preds, q, a, zin, seen, h),
					func() any {
						return alOr(
							(nth(4, ins) >= 3),
							func() any {
								return xaBeA64LeafZwalk(code, preds, q, b, zin, seen, h)
							},
						)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Operand binding (Section 3.4 (a); Sol R2-H1): true when register r holds, just after index p on EVERY path, the value
// of the AIR operand location loc recorded in the division's identity tag: `(imm . u)` a materialization of the exact
// word u reached through `mov-rr` copies; `(gpr . g)` a `mov-rr` copy chain that reads g, or copies its value into g, at a
// point after which g is never rewritten on the way to the division. Any other write of the chain, a revisited label, or
// the entry fails.
func xaBeA64LeafBindP(code any, preds any, p any, r any, loc any) any {
	return alAnd(
		pairp(loc),
		func() any {
			return alAnd(
				xaBeX64LeafInP(alHead(loc), []any{alSym("imm"), alSym("gpr")}),
				func() any {
					return alAnd(
						numberp(alTail(loc)),
						func() any {
							return alAnd(
								xaBeA64LeafGprP(r),
								func() any {
									return xaBeA64LeafBwalk(code, preds, p, r, loc, nil, map[any]any{}, 512)
								},
							)
						},
					)
				},
			)
		},
	)
}

func xaBeA64LeafBwalk(code any, preds any, p any, cur any, loc any, dirty any, seen any, fuel any) any {
	if (alEq(alHead(loc), alSym("gpr")) && alEqual(cur, alTail(loc)) && (!alTruthy(dirty))) {
		return true
	} else if ((p < 0) || (fuel <= 0)) {
		return nil
	} else {
		ins := alVecRef(code, p)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			l := nth(1, ins)
			fp := xaBeLeafMirFallPred(code, p, "aarch64")
			if (alHas(seen, l) || (p == 0) || ((!(alHas(preds, l))) && (fp < 0))) {
				return nil
			} else {
				return xaBeA64LeafBpreds(
					code,
					preds,
					func() any { if alHas(preds, l) { return alGet(preds, l) }; return nil }(),
					fp,
					cur,
					loc,
					dirty,
					alPut(seen, l, true),
					alWrap((fuel - 1)),
				)
			}
		} else if ((!alTruthy(dirty)) &&
			alEq(alHead(loc), alSym("gpr")) &&
			alEqual(ins, []any{alSym("mov-rr"), alTail(loc), cur})) {
			return true
		} else if (!(alTruthy(xaBeA64LeafWritesP(ins, cur)))) {
			return xaBeA64LeafBwalk(
				code,
				preds,
				alWrap((p - 1)),
				cur,
				loc,
				alOr(
					dirty,
					func() any {
						return alAnd(
							alEq(alHead(loc), alSym("gpr")),
							func() any {
								return xaBeA64LeafWritesP(ins, alTail(loc))
							},
						)
					},
				),
				seen,
				alWrap((fuel - 1)),
			)
		} else if (alEq(op, alSym("mov-rr")) && alTruthy(xaBeA64LeafGprP(nth(2, ins)))) {
			return xaBeA64LeafBwalk(
				code,
				preds,
				alWrap((p - 1)),
				nth(2, ins),
				loc,
				dirty,
				seen,
				alWrap((fuel - 1)),
			)
		} else if (alEq(alHead(loc), alSym("imm")) &&
			alTruthy(xaBeX64LeafInP(
				op,
				[]any{alSym("movz"), alSym("movn"), alSym("movk"), alSym("orr-bm"), alSym("orr-bm0")},
			))) {
			v := xaBeA64LeafImmWord(code, p, cur, nil)
			return (numberp(v) && (v == alTail(loc)))
		} else {
			return nil
		}
	}
}

func xaBeA64LeafBpreds(code any, preds any, js any, fp any, cur any, loc any, dirty any, seen any, fuel any) any {
	if (js == nil) {
		return alOr(
			(fp < 0),
			func() any {
				return xaBeA64LeafBwalk(code, preds, fp, cur, loc, dirty, seen, fuel)
			},
		)
	} else {
		return alAnd(
			xaBeA64LeafBwalk(code, preds, alHead(js), cur, loc, dirty, seen, fuel),
			func() any {
				return xaBeA64LeafBpreds(code, preds, alTail(js), fp, cur, loc, dirty, seen, fuel)
			},
		)
	}
}

// Check every sdiv/udiv of the swept AArch64 clone (Sol R2-H1) against the validator's per-division witness table wits
// (`(name kind . val)` records), with zin the tagged entry registers: every division must carry the identity tag
// `(xa-div name aloc bloc)` and name a distinct AIR division whose own record is W1 or W2 (never `'none`); its dividend
// and divisor registers must be bound to that division's AIR operand locations; and the divisor must satisfy exactly
// that witness. `udiv32` and `bl rt_div_zero` never pass the allowlist.
func xaBeA64LeafDivOkP(body any, wits any, zin any) any {
	code := xaAirListToVec(body)
	return xaBeA64LeafDivScan(
		code,
		xaBeLeafMirPreds(code, 0, "aarch64", map[any]any{}),
		0,
		wits,
		zin,
		map[any]any{},
	)
}

func xaBeA64LeafDivScan(code any, preds any, i any, wits any, zin any, done any) any {
	if (i >= alLen(code)) {
		return true
	} else {
		ins := alVecRef(code, i)
		if alEq(alHead(ins), alSym("udiv32")) {
			return nil
		} else if alTruthy(xaBeX64LeafInP(alHead(ins), []any{alSym("sdiv"), alSym("udiv")})) {
			tag := func() any { if (xaListLen(ins) == 5) { return nth(4, ins) }; return nil }()
			nm := func() any { if alTruthy(xaBeLeafDivTagP(tag)) { return nth(1, tag) }; return nil }()
			w := func() any { if (alTruthy(nm) && (!(alHas(done, nm)))) { return xaBeLeafWitOf(wits, nm) }; return nil }()
			return alAnd(
				w,
				func() any {
					return alAnd(
						xaBeA64LeafGprP(nth(2, ins)),
						func() any {
							return alAnd(
								xaBeA64LeafGprP(nth(3, ins)),
								func() any {
									return alAnd(
										xaBeA64LeafBindP(code, preds, alWrap((i - 1)), nth(2, ins), nth(2, tag)),
										func() any {
											return alAnd(
												xaBeA64LeafBindP(code, preds, alWrap((i - 1)), nth(3, ins), nth(3, tag)),
												func() any {
													return alAnd(
														xaBeA64LeafWwalk(code, preds, alWrap((i - 1)), nth(3, ins), nil, w, zin, map[any]any{}, 512),
														func() any {
															return xaBeA64LeafDivScan(code, preds, alWrap((i + 1)), wits, zin, alPut(done, nm, true))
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
		} else {
			return xaBeA64LeafDivScan(code, preds, alWrap((i + 1)), wits, zin, done)
		}
	}
}

// Raw-argument registers `(kind . reg)` of params on AArch64: x0..x7 and d0..d7 in classification order.
func xaBeA64LeafArgRegs(params any, gi any, fi any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else if alEqual(xaBeX64ParamFty(alHead(params)), "f64") {
		return xaBeA64LeafArgRegs(alTail(params), gi, alWrap((fi + 1)), alCons(alCons(alSym("f"), fi), acc))
	} else {
		return xaBeA64LeafArgRegs(alTail(params), alWrap((gi + 1)), fi, alCons(alCons(alSym("g"), gi), acc))
	}
}

// Callee-saved pair stores (store-p) or loads via [x29, #-16*(i+1)]: `stp/ldp <cs_2i>, <cs_2i+1>`, the trailing odd
// register paired with xzr (MIR register 31).
func xaBeA64LeafCsPairs(cs any, storeP any, off any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else {
		r2 := func() any { if pairp(alTail(cs)) { return alHead(alTail(cs)) }; return 31 }()
		return xaBeA64LeafCsPairs(
			func() any { if pairp(alTail(cs)) { return alTail(alTail(cs)) }; return nil }(),
			storeP,
			alWrap((off - 16)),
			alCons([]any{
				func() any { if alTruthy(storeP) { return alSym("stp-off") }; return alSym("ldp-off") }(),
				alHead(cs),
				r2,
				29,
				alDiv(alWrap((off - 16)), 8),
			}, acc),
		)
	}
}

// Raw-argument slot stores (`stur-x`/`stur-d`) or reloads (`ldur-x`/`ldur-d`) via [x29, #off].
func xaBeA64LeafSlotMoves(saves any, storeP any, acc any) any {
	if (saves == nil) {
		return reverse(acc)
	} else {
		s := alHead(saves)
		gP := alEq(nth(0, s), alSym("g"))
		return xaBeA64LeafSlotMoves(
			alTail(saves),
			storeP,
			alCons([]any{
				func() any {
					if (alTruthy(storeP) && alTruthy(gP)) {
						return alSym("stur-x")
					} else if alTruthy(storeP) {
						return alSym("stur-d")
					} else if alTruthy(gP) {
						return alSym("ldur-x")
					} else {
						return alSym("ldur-d")
					}
				}(),
				nth(1, s),
				29,
				nth(2, s),
			}, acc),
		)
	}
}

// Framed prologue: allocate first when N > 0 (omit redundant `sub sp, sp, #0`), then save every callee-saved pair
// and the Tier-2 raw arguments above the new sp.
func xaBeA64LeafPrologue(d any) any {
	n := xaBeLeafDescN(d)
	return xaAppendFast(
		func() any {
			if (n > 0) {
				return []any{
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, n},
				}
			} else {
				return []any{[]any{alSym("stp-pre"), 29, 30, 31, -2}, []any{alSym("mov-rr"), 29, 31}}
			}
		}(),
		xaAppendFast(
			xaBeA64LeafCsPairs(xaBeLeafDescCs(d), true, 0, nil),
			func() any { if alTruthy(xaBeLeafDescRawP(d)) { return xaBeA64LeafSlotMoves(xaBeLeafDescSaves(d), true, nil) }; return nil }(),
		),
	)
}

// Framed epilogue ending in tail: `ldp <cs>` pairs, `mov sp, x29; ldp x29, x30, [sp], #16; tail`.
func xaBeA64LeafEpilogue(d any, tail any) any {
	return xaAppendFast(
		xaBeA64LeafCsPairs(xaBeLeafDescCs(d), nil, 0, nil),
		[]any{[]any{alSym("mov-rr"), 31, 29}, []any{alSym("ldp-post"), 29, 30, 31, 2}, tail},
	)
}

// Tier-2 bailout stub: restore the raw arguments (all above sp), the epilogue, `b xa_lf_slow_<c-sym>`.
func xaBeA64LeafBailStub(d any, cSym any) any {
	return alCons([]any{alSym("lbl"), xaBeLeafBailLbl(cSym)}, xaAppendFast(
		xaBeA64LeafSlotMoves(xaBeLeafDescSaves(d), nil, nil),
		xaBeA64LeafEpilogue(d, []any{alSym("b"), xaBeLeafSlowLbl(cSym)}),
	))
}

// Replace every `ret` of a framed clone body with the epilogue.
func xaBeA64LeafFrameRets(body any, d any, acc any) any {
	if (body == nil) {
		return reverse(acc)
	} else if (alTruthy(xaBeLeafDescFramedP(d)) && alEqual(alHead(body), []any{alSym("ret")})) {
		return xaBeA64LeafFrameRets(
			alTail(body),
			d,
			xaRevPrepend(xaBeA64LeafEpilogue(d, []any{alSym("ret")}), acc),
		)
	} else {
		return xaBeA64LeafFrameRets(alTail(body), d, alCons(alHead(body), acc))
	}
}

// The complete `xa_lf_fast_<c-sym>` body (label, prologue, raw-entry packing, clone, Tier-2 stub).
func xaBeA64LeafFastBody(cSym any, body any, d any, tier any, pack any) any {
	return alCons([]any{alSym("lbl"), xaBeLeafFastLbl(cSym)}, xaAppendFast(
		func() any { if alTruthy(xaBeLeafDescFramedP(d)) { return xaBeA64LeafPrologue(d) }; return nil }(),
		xaAppendFast(
			pack,
			xaAppendFast(
				xaBeA64LeafFrameRets(body, d, nil),
				func() any { if (tier == 2) { return xaBeA64LeafBailStub(d, cSym) }; return nil }(),
			),
		),
	))
}

// Final-stream structural check: exact prologue; every `ret` / `b xa_lf_slow_<c-sym>` right after the exact
// epilogue; bailout label defined iff Tier 2; branches resolve; every restore reads above sp (all [x29, #-off]).
func xaBeA64LeafFinalOkP(fast any, d any, tier any, cSym any) any {
	code := xaAirListToVec(fast)
	lbls := xaBeLeafMirLabels(code, 0, alSym("lbl"), map[any]any{})
	slow := xaBeLeafSlowLbl(cSym)
	epiN := alWrap((alShr(alWrap((xaListLen(xaBeLeafDescCs(d)) + 1)), 1) + 2))
	return alAnd(
		alEqual(alVecRef(code, 0), []any{alSym("lbl"), xaBeLeafFastLbl(cSym)}),
		func() any {
			return alAnd(
				xaBeLeafMirCapOkP(fast, 0),
				func() any {
					return alAnd(
						xaBeLeafPrefixEqP(
							code,
							1,
							func() any { if alTruthy(xaBeLeafDescFramedP(d)) { return xaBeA64LeafPrologue(d) }; return nil }(),
						),
						func() any {
							return alAnd(
								func() any { if (tier == 2) { return alHas(lbls, xaBeLeafBailLbl(cSym)) }; return (!(alHas(lbls, xaBeLeafBailLbl(cSym)))) }(),
								func() any {
									return xaBeA64LeafFinalScan(code, 0, lbls, d, epiN, slow)
								},
							)
						},
					)
				},
			)
		},
	)
}

func xaBeA64LeafFinalScan(code any, i any, lbls any, d any, epiN any, slow any) any {
	if (i >= alLen(code)) {
		return true
	} else {
		ins := alVecRef(code, i)
		l := xaBeLeafMirBrLbl(ins, "aarch64")
		tailP := (alEq(alHead(ins), alSym("ret")) || (alEq(alHead(ins), alSym("b")) && alEqual(l, slow)))
		return alAnd(
			((l == nil) || alHas(lbls, l) || (alEqual(l, slow) && alEq(alHead(ins), alSym("b")))),
			func() any {
				return alAnd(
					func() any {
						if (alTruthy(xaBeLeafDescFramedP(d)) && alTruthy(tailP)) {
							return alAnd(
								(i >= epiN),
								func() any {
									return xaBeLeafPrefixEqP(code, alWrap((i - epiN)), xaBeA64LeafEpilogue(d, ins))
								},
							)
						} else {
							return (!(alEq(alHead(ins), alSym("b")) && alEqual(l, slow)))
						}
					}(),
					func() any {
						return xaBeA64LeafFinalScan(code, alWrap((i + 1)), lbls, d, epiN, slow)
					},
				)
			},
		)
	}
}

// Wave 4A-3 `"leaf-c-abi"` entry parameter split on AArch64 driven by `xa-be-a64-classify-args`:
// returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
func xaBeA64LeafCabiSplit(params any, clsList any, tags any, locMap any, vmap any, liveM any, regPairs any, stkLoads any) any {
	if ((params == nil) || (clsList == nil) || (tags == nil)) {
		return []any{reverse(regPairs), reverse(stkLoads)}
	} else {
		p := alHead(params)
		e := alHead(clsList)
		tg := alHead(tags)
		cls := nth(1, e)
		slot := nth(2, e)
		sz := nth(3, e)
		vh := xaAirRaVmapGet(vmap, xaAirVParamName(p))
		vid := func() any { if (vh == nil) { return -1 }; return vh }()
		loc := func() any { if ((vid >= 0) && alHas(liveM, vid)) { return xaBeA64RaLoc(locMap, vid) }; return nil }()
		if alEqual(cls, "gpr") {
			return xaBeA64LeafCabiSplit(
				alTail(params),
				alTail(clsList),
				alTail(tags),
				locMap,
				vmap,
				liveM,
				func() any { if (loc == nil) { return regPairs }; return alCons(alCons(loc, nth(slot, []any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"})), regPairs) }(),
				stkLoads,
			)
		} else if alEqual(cls, "fpr") {
			return xaBeA64LeafCabiSplit(
				alTail(params),
				alTail(clsList),
				alTail(tags),
				locMap,
				vmap,
				liveM,
				func() any { if (loc == nil) { return regPairs }; return alCons(alCons(loc, nth(slot, []any{"d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"})), regPairs) }(),
				stkLoads,
			)
		} else if alEqual(cls, "stack") {
			return xaBeA64LeafCabiSplit(
				alTail(params),
				alTail(clsList),
				alTail(tags),
				locMap,
				vmap,
				liveM,
				regPairs,
				func() any { if (loc == nil) { return stkLoads }; return alCons([]any{slot, sz, tg, loc}, stkLoads) }(),
			)
		} else {
			panic(alCat("A64 leaf-c-abi: unexpected arg class: ", alStr(cls)))
		}
	}
}

// Emit read-only per-tag caller-stack loads `[x29, #16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.8).
func xaBeA64LeafCabiLoadStk(stkLoads any, fr any, st any) any {
	if (stkLoads == nil) {
		return st
	} else {
		it := alHead(stkLoads)
		slot := nth(0, it)
		tg := nth(2, it)
		xloc := xaBeA64ResolveLoc(nth(3, it), fr)
		disp := alWrap((16 + slot))
		gprP := alEq(alHead(xloc), alSym("gpr"))
		fprP := alEq(alHead(xloc), alSym("fpr"))
		r := func() any { if alTruthy(gprP) { return alTail(xloc) }; return 16 }()
		st1 := func() any {
			if alEqual(tg, "raw-f64") {
				if alTruthy(fprP) {
					return xaBeA64Emit([]any{alSym("ldr-d"), alTail(xloc), 29, disp}, st)
				} else {
					__th_1 := st
					__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 29, disp}, __th_1)
					return xaBeA64StoreGpr(xloc, 16, __th_2)
				}
			} else if alEqual(tg, "raw-i32") {
				s0 := func() any {
					__th_1 := st
					__th_2 := xaBeA64Emit([]any{alSym("ldrsw-x"), r, 29, disp}, __th_1)
					return xaBeA64Emit([]any{alSym("ubfm"), r, r, 61, 60}, __th_2)
				}()
				if alTruthy(gprP) {
					return s0
				} else {
					return xaBeA64StoreGpr(xloc, 16, s0)
				}
			} else if alEqual(tg, "raw-u32") {
				s0 := func() any {
					__th_1 := st
					__th_2 := xaBeA64Emit([]any{alSym("ldr-w"), r, 29, disp}, __th_1)
					return xaBeA64Emit([]any{alSym("ubfm"), r, r, 61, 60}, __th_2)
				}()
				if alTruthy(gprP) {
					return s0
				} else {
					return xaBeA64StoreGpr(xloc, 16, s0)
				}
			} else if alEqual(tg, "raw-bool") {
				s0 := func() any {
					__th_1 := st
					__th_2 := xaBeA64Emit([]any{alSym("ldr-b"), r, 29, disp}, __th_1)
					__th_3 := xaBeA64Emit([]any{alSym("tst-bm"), r, 0, 7}, __th_2)
					return xaBeA64Emit([]any{alSym("cset"), r, "ne"}, __th_3)
				}()
				if alTruthy(gprP) {
					return s0
				} else {
					return xaBeA64StoreGpr(xloc, 16, s0)
				}
			} else if (alEqual(tg, "raw-u64-mod") || alEqual(tg, "raw-ptr56")) {
				s0 := xaBeA64Emit([]any{alSym("ldr-x"), r, 29, disp}, st)
				if alTruthy(gprP) {
					return s0
				} else {
					return xaBeA64StoreGpr(xloc, 16, s0)
				}
			} else {
				s0 := func() any {
					__th_1 := st
					__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), r, 29, disp}, __th_1)
					return xaBeA64Emit([]any{alSym("ubfm"), r, r, 61, 60}, __th_2)
				}()
				if alTruthy(gprP) {
					return s0
				} else {
					return xaBeA64StoreGpr(xloc, 16, s0)
				}
			}
		}()
		return xaBeA64LeafCabiLoadStk(alTail(stkLoads), fr, st1)
	}
}

// Emit AArch64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[x29, #16 + slot]` loads.
func xaBeA64EmitEntryParamsLeafCAbi(airFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, plan any, st any) any {
	params := xaAirFnParams(airFn)
	liveM := xaBeA64FrLiveM(fr)
	sp := xaBeA64LeafCabiSplit(
		params,
		alVecRef(plan, 1),
		alVecRef(plan, 2),
		locMap,
		vmap,
		liveM,
		nil,
		nil,
	)
	regPairs := xaAppendFast(nth(0, sp), xaBeA64CloSelfPairs(cloSelfVids, locMap, liveM, nil))
	movs := xaBeA64ResolveParcopyFast(regPairs)
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("A64 leaf-c-abi parcopy error: ", nth(1, movs)))
	} else {
		__th_1 := st
		__th_2 := xaBeA64EmitParcopyMovs(movs, fr, __th_1)
		return xaBeA64LeafCabiLoadStk(nth(1, sp), fr, __th_2)
	}
}

// Build the initial AArch64 caller-stack descriptor `(disp tag sz home)` from exact RA locations
// (`'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)`; never erased to `'reg`).
func xaBeA64LeafParamHomes(airFn any, plan any, locMap any, vmap any, fr any) any {
	return xaBeA64LeafParamHomesLoop(
		xaAirFnParams(airFn),
		alVecRef(plan, 1),
		alVecRef(plan, 2),
		locMap,
		vmap,
		xaBeA64FrLiveM(fr),
		fr,
		nil,
	)
}

func xaBeA64LeafParamHomesLoop(params any, clsList any, tags any, locMap any, vmap any, liveM any, fr any, acc any) any {
	if ((params == nil) || (clsList == nil) || (tags == nil)) {
		return reverse(acc)
	} else {
		e := alHead(clsList)
		tg := alHead(tags)
		if (!(alEqual(nth(1, e), "stack"))) {
			return xaBeA64LeafParamHomesLoop(
				alTail(params),
				alTail(clsList),
				alTail(tags),
				locMap,
				vmap,
				liveM,
				fr,
				acc,
			)
		} else {
			vh := xaAirRaVmapGet(vmap, xaAirVParamName(alHead(params)))
			vid := func() any { if (vh == nil) { return -1 }; return vh }()
			loc := func() any { if ((vid >= 0) && alHas(liveM, vid)) { return xaBeA64RaLoc(locMap, vid) }; return nil }()
			xloc := func() any { if (loc == nil) { return nil }; return xaBeA64ResolveLoc(loc, fr) }()
			home := func() any {
				if (xloc == nil) {
					return alSym("dead")
				} else if alEq(alHead(xloc), alSym("mem")) {
					return alCons(alSym("mem"), alTail(xloc))
				} else if alEq(alHead(xloc), alSym("gpr")) {
					return alCons(alSym("gpr"), alTail(xloc))
				} else if alEq(alHead(xloc), alSym("fpr")) {
					return alCons(alSym("fpr"), alTail(xloc))
				} else {
					return alSym("bad")
				}
			}()
			return xaBeA64LeafParamHomesLoop(
				alTail(params),
				alTail(clsList),
				alTail(tags),
				locMap,
				vmap,
				liveM,
				fr,
				alCons([]any{alWrap((16 + nth(2, e))), tg, nth(3, e), home}, acc),
			)
		}
	}
}

// Raw-argument register list `(kind . reg)` for AArch64 Tier-2 `arg_save`, driven by `cls-list` (skips `"stack"`).
func xaBeA64LeafArgRegsCls(clsList any, acc any) any {
	if (clsList == nil) {
		return reverse(acc)
	} else {
		e := alHead(clsList)
		cls := nth(1, e)
		slot := nth(2, e)
		return xaBeA64LeafArgRegsCls(
			alTail(clsList),
			func() any {
				if alEqual(cls, "gpr") {
					return alCons(alCons(alSym("g"), slot), acc)
				} else if alEqual(cls, "fpr") {
					return alCons(alCons(alSym("f"), slot), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Register-passed tagged fixnum GPRs from `cls-list` and `tags` on AArch64 (skips `"fpr"` and `"stack"`).
func xaBeA64LeafFixRegsCls(clsList any, tags any, acc any) any {
	if ((clsList == nil) || (tags == nil)) {
		return acc
	} else {
		e := alHead(clsList)
		tg := alHead(tags)
		return xaBeA64LeafFixRegsCls(
			alTail(clsList),
			alTail(tags),
			func() any {
				if (alEqual(nth(1, e), "gpr") &&
					alTruthy(member(
						tg,
						[]any{"tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"},
					))) {
					return alCons(nth(2, e), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Classifier-driven AArch64 `c-sym` entry checks (register GPRs and read-only `[sp, #slot]` stack args) onto
// reversed `acc`, branching to `slow` before touching any C argument register or `sp`.
func xaBeA64LeafCheckCls(clsList any, tags any, slow any, acc any) any {
	if ((clsList == nil) || (tags == nil)) {
		return acc
	} else {
		e := alHead(clsList)
		cls := nth(1, e)
		slot := nth(2, e)
		tg := alHead(tags)
		a1 := func() any {
			if alEqual(cls, "gpr") {
				if alEqual(tg, "tagged-61-signed") {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("sbfm"), 9, slot, 0, 60}, __th_1)
					__th_3 := alCons([]any{alSym("cmp-r"), slot, 9}, __th_2)
					return alCons([]any{alSym("bcond"), "ne", slow}, __th_3)
				} else if (alEqual(tg, "tagged-60-unsigned") || alEqual(tg, "tagged-56-ptr") || alEqual(tg, "raw-ptr56")) {
					__th_1 := acc
					__th_2 := alCons([]any{
						alSym("ubfm"),
						9,
						slot,
						func() any { if alEqual(tg, "tagged-60-unsigned") { return 60 }; return 56 }(),
						63,
					}, __th_1)
					return alCons([]any{alSym("cbnz"), 9, slow}, __th_2)
				} else {
					return acc
				}
			} else if alEqual(cls, "stack") {
				if alEqual(tg, "tagged-61-signed") {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("ldr-x"), 9, 31, slot}, __th_1)
					__th_3 := alCons([]any{alSym("sbfm"), 10, 9, 0, 60}, __th_2)
					__th_4 := alCons([]any{alSym("cmp-r"), 9, 10}, __th_3)
					return alCons([]any{alSym("bcond"), "ne", slow}, __th_4)
				} else if (alEqual(tg, "tagged-60-unsigned") || alEqual(tg, "tagged-56-ptr") || alEqual(tg, "raw-ptr56")) {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("ldr-x"), 9, 31, slot}, __th_1)
					__th_3 := alCons([]any{
						alSym("ubfm"),
						9,
						9,
						func() any { if alEqual(tg, "tagged-60-unsigned") { return 60 }; return 56 }(),
						63,
					}, __th_2)
					return alCons([]any{alSym("cbnz"), 9, slow}, __th_3)
				} else {
					return acc
				}
			} else {
				return acc
			}
		}()
		return xaBeA64LeafCheckCls(alTail(clsList), alTail(tags), slow, a1)
	}
}

// Classifier-driven in-place register tagging on AArch64 (tags `"gpr"` regs in place; `"fpr"` and `"stack"` untouched).
func xaBeA64LeafTagCls(clsList any, tags any, acc any) any {
	if ((clsList == nil) || (tags == nil)) {
		return acc
	} else {
		e := alHead(clsList)
		tg := alHead(tags)
		a1 := func() any {
			if (!(alEqual(nth(1, e), "gpr"))) {
				return acc
			} else {
				i := nth(2, e)
				if (alEqual(tg, "tagged-61-signed") ||
					alEqual(tg, "tagged-60-unsigned") ||
					alEqual(tg, "tagged-56-ptr")) {
					return alCons([]any{alSym("ubfm"), i, i, 61, 60}, acc)
				} else if (alEqual(tg, "raw-u64-mod") || alEqual(tg, "raw-ptr56")) {
					return acc
				} else if alEqual(tg, "raw-i32") {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("sbfm"), i, i, 0, 31}, __th_1)
					return alCons([]any{alSym("ubfm"), i, i, 61, 60}, __th_2)
				} else if alEqual(tg, "raw-u32") {
					return alCons([]any{alSym("ubfm"), i, i, 61, 31}, acc)
				} else if alEqual(tg, "raw-bool") {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("tst-bm"), i, 0, 7}, __th_1)
					return alCons([]any{alSym("cset"), i, "ne"}, __th_2)
				} else {
					return acc
				}
			}
		}()
		return xaBeA64LeafTagCls(alTail(clsList), alTail(tags), a1)
	}
}

// Framed AArch64 RA target: x0..x15 first, then x19..x27 as allocatable scratch (the template saves the ones used).
func xaBeA64LeafRaTgtCs() any {
	return xaAirRaMkTarget(
		"aarch64",
		nil,
		nil,
		[]any{
			"x0",
			"x1",
			"x2",
			"x3",
			"x4",
			"x5",
			"x6",
			"x7",
			"x8",
			"x9",
			"x10",
			"x11",
			"x12",
			"x13",
			"x14",
			"x15",
			"x19",
			"x20",
			"x21",
			"x22",
			"x23",
			"x24",
			"x25",
			"x26",
			"x27",
		},
		[]any{
			"d0",
			"d1",
			"d2",
			"d3",
			"d4",
			"d5",
			"d6",
			"d7",
			"d16",
			"d17",
			"d18",
			"d19",
			"d20",
			"d21",
			"d22",
			"d23",
			"d24",
			"d25",
			"d26",
			"d27",
			"d28",
			"d29",
		},
		nil,
		[]any{"x18", "x28", "x29", "x30", "sp", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"},
		[]any{"x16", "x17"},
		16,
		[]any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"},
		[]any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"},
	)
}

// Compile lfn for AArch64 under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: `(cons ir homes)` or nil.
func xaBeA64LeafUCompilePlan(lfn any, flbl any, cSym any, raTgt any, plan any) any {
	fm := alPut(map[any]any{}, xaAirFnName(lfn), []any{flbl, ""})
	cr := xaBeA64CompileFnWithTgtSvNhr(
		xaBeLeafNojtFn(lfn, true),
		fm,
		xaBeLeafCtxDataMap(cSym, plan),
		xaCmodNew(),
		nil,
		true,
		raTgt,
		map[any]any{},
		nil,
	)
	if (alTruthy(xaAirErrP(cr)) || (!(xaCmodXcmdata(nth(1, alTail(cr))) == nil))) {
		return nil
	} else {
		meta := nth(2, alTail(cr))
		homes := func() any { if (pairp(meta) && (xaListLen(meta) > 4)) { return nth(4, meta) }; return nil }()
		return alCons(nth(0, alTail(cr)), homes)
	}
}

// Clone + independent MIR checks: division witness proof FIRST (proving zero divide-by-zero), then prefix
// classification for Tier 2 (verified non-trapping sdiv/udiv stay replayable in PRE).
// Returns `#(body tier used-cs spill h stk-desc div-ok)` with every division identity tag stripped, or nil.
func xaBeA64LeafUCloneCheckedEx(irH any, flbl any, cSym any, fixr any, ngpr any, nfpr any, retTy any, csP any, memP any, spillP any, wits any) any {
	ir := func() any { if pairp(irH) { return alHead(irH) }; return nil }()
	homes := func() any { if pairp(irH) { return alTail(irH) }; return nil }()
	r := func() any { if (ir == nil) { return nil }; return xaBeA64LeafCloneUEx(ir, flbl, cSym, fixr, ngpr, nfpr, retTy, csP, memP, spillP, homes) }()
	divOk := alAnd((!(r == nil)), func() any { return xaBeA64LeafDivOkP(alVecRef(r, 0), wits, fixr) })
	if (alTruthy(divOk) &&
		(pairp(homes) ||
			(alVecRef(r, 1) == 1) ||
			alTruthy(xaBeLeafPrefixOkEx2P(
				xaAirListToVec(alVecRef(r, 0)),
				"aarch64",
				xaBeLeafBailLbl(cSym),
				nil,
				-256,
				0,
				nil,
				true,
			)))) {
		return []any{
			xaBeLeafStripDivTags(alVecRef(r, 0), nil),
			alVecRef(r, 1),
			alVecRef(r, 2),
			alVecRef(r, 3),
			alVecRef(r, 4),
			homes,
			true,
		}
	} else {
		return nil
	}
}

// Unified AArch64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
// signatures up to 16 total parameters via `xa-be-a64-classify-args`.
func xaBeA64LeafUSigP(ps any, rt any) any {
	return alAnd(
		xaBeX64LeafInP(rt, []any{"i64", "int", "u64", "i32", "u32", "bool", "void", "f64"}),
		func() any {
			return alAnd(
				xaBeLeafCParamsOkP(ps),
				func() any {
					return alOr(xaBeA64LeafSigOk2(ps, "i64", 0, 0), func() any { return (xaListLen(ps) <= 16) })
				},
			)
		},
	)
}

// Unified AArch64 leaf of export d for target td (Linux, Android, Apple Darwin/iOS): `#(leaf-clone fast desc tier tags cls-list)` or nil.
func xaBeA64LeafUTryTd(d any, flbl any, idx any, td any) any {
	r := xaBeA64LeafUTryTdOpt(d, flbl, idx, td, true)
	if ((alHead(r) == nil) && alTruthy(alTail(r))) {
		return alHead(xaBeA64LeafUTryTdOpt(d, flbl, idx, td, nil))
	} else {
		return alHead(r)
	}
}

// One driver attempt with the untagging passes enabled only when untag-p: `(clone-or-nil . retry-p)`, retry-p true
// when the unified clone carries untagging steps (`xa-be-leaf-unbox-air-wits-mod-data-opt`), so any backend decline of
// such a clone is retried without the untagging passes.
func xaBeA64LeafUTryTdOpt(d any, flbl any, idx any, td any, untagP any) any {
	hit := func() any { if (idx == nil) { return nil }; return alGet(idx, flbl) }()
	cSym := xaFfiExpCSym(d)
	ps := xaFfiExpParams(d)
	rt := alStr(xaFfiExpRet(d))
	ok := alAnd(
		pairp(hit),
		func() any {
			return alAnd(
				xaBeA64LeafUSigP(ps, rt),
				func() any {
					return alEqual(stringDowncase(alStr(xaAirFnName(alHead(hit)))), stringDowncase(alStr(xaFfiExpAlienFn(d))))
				},
			)
		},
	)
	clsList := func() any { if alTruthy(ok) { return xaBeA64ClassifyArgs(ps, td, 0) }; return nil }()
	hasStkP := alAnd(ok, func() any { return xaBeLeafClsHasStackP(clsList) })
	u := func() any {
		if (alTruthy(ok) && ((!alTruthy(hasStkP)) || (xaListLen(ps) <= 16))) {
			return xaBeLeafUnboxAirWitsModDataOpt(
				alHead(hit),
				func() any { if alTruthy(xaBeLeafFnHasCallsP(alHead(hit))) { return xaBeLeafIdxFnMap(idx) }; return nil }(),
				ps,
				rt,
				xaBeLeafIdxModData(idx),
				untagP,
			)
		} else {
			return nil
		}
	}()
	return alCons(func() any {
		if (u == nil) {
			return nil
		} else {
			lfn := nth(0, u)
			tags := nth(1, u)
			wits := nth(2, u)
			fplan := []any{
				alSym("leaf-c-abi"),
				clsList,
				tags,
				func() any { if (td == nil) { return xaTgtLookup("aarch64-linux") }; return td }(),
			}
			plan := func() any { if alTruthy(hasStkP) { return fplan }; return nil }()
			eps := xaBeLeafEntryParams(ps, tags)
			fixr := func() any { if alTruthy(hasStkP) { return xaBeA64LeafFixRegsCls(clsList, tags, nil) }; return xaBeA64LeafFixRegs(eps, 0, nil) }()
			rc := func() any { if alTruthy(hasStkP) { return xaBeLeafClsRegCounts(clsList, 0, 0) }; return xaBeLeafCountRegs(ps, 0, 0) }()
			rty := xaBeLeafCloneRetTy(lfn)
			memP := xaBeLeafMemOkP(lfn, tags)
			r0 := xaBeA64LeafUCloneCheckedEx(
				xaBeA64LeafUCompilePlan(lfn, flbl, cSym, xaBeA64LeafRaTgt(), plan),
				flbl,
				cSym,
				fixr,
				alHead(rc),
				alTail(rc),
				rty,
				nil,
				memP,
				nil,
				wits,
			)
			r1 := func() any {
				if (r0 == nil) {
					return xaBeA64LeafUCloneCheckedEx(
						xaBeA64LeafUCompilePlan(lfn, flbl, cSym, xaBeA64LeafRaTgtCs(), fplan),
						flbl,
						cSym,
						fixr,
						alHead(rc),
						alTail(rc),
						rty,
						true,
						memP,
						true,
						wits,
					)
				} else {
					return r0
				}
			}()
			r := func() any {
				if (r1 == nil) {
					return xaBeA64LeafUCloneCheckedEx(
						xaBeA64LeafUCompilePlan(lfn, flbl, cSym, xaBeA64LeafRaTgt(), fplan),
						flbl,
						cSym,
						fixr,
						alHead(rc),
						alTail(rc),
						rty,
						nil,
						memP,
						true,
						wits,
					)
				} else {
					return r1
				}
			}()
			if (r == nil) {
				return nil
			} else {
				return xaBeA64LeafUAssemble(
					cSym,
					ps,
					r,
					tags,
					func() any { if alTruthy(hasStkP) { return clsList }; return nil }(),
				)
			}
		}
	}(), alAnd(pairp(u), func() any { return nth(3, u) }))
}

// Build the AArch64 descriptor, remap negative spills, verify caller-stack prefix rules, and check the final stream.
func xaBeA64LeafUAssemble(cSym any, ps any, r any, tags any, stkCls any) any {
	tier := alVecRef(r, 1)
	rawP := (tier == 2)
	hasStkP := (!(stkCls == nil))
	eps := xaBeLeafEntryParams(ps, tags)
	args := func() any { if alTruthy(hasStkP) { return xaBeA64LeafArgRegsCls(stkCls, nil) }; return xaBeA64LeafArgRegs(ps, 0, 0, nil) }()
	cs := alVecRef(r, 2)
	spill := alVecRef(r, 3)
	h := alVecRef(r, 4)
	desc := xaBeA64LeafMkDescEx(cs, rawP, args, spill, hasStkP)
	csBytes := alWrap((16 * alShr(alWrap((xaListLen(cs) + 1)), 1)))
	ns := xaListLen(xaBeLeafDescSaves(desc))
	delta := alWrap((h - alWrap((csBytes + alWrap((8 * ns))))))
	body0 := alVecRef(r, 0)
	body1 := func() any { if (spill > 0) { return xaBeA64LeafRemapSpills(body0, delta, nil) }; return body0 }()
	stkDesc := func() any {
		if alTruthy(hasStkP) {
			return xaBeLeafRemapStkDescBodyEx(
				alVecRef(r, 5),
				delta,
				body0,
				"aarch64",
				16,
				func() any { if alTruthy(rawP) { return xaBeLeafBailLbl(cSym) }; return nil }(),
			)
		} else {
			return nil
		}
	}()
	flo := alWrap((0 - xaBeLeafDescN(desc)))
	fhi := alWrap((0 - alWrap((csBytes + alWrap((8 * ns))))))
	divOk := alAnd((alLen(r) > 6), func() any { return alVecRef(r, 6) })
	stkOk := alOr(
		(!alTruthy(hasStkP)),
		func() any {
			return alAnd(
				xaBeLeafDescFramedP(desc),
				func() any {
					return alAnd(
						xaBeLeafStkDescMatchesClsP(stkDesc, stkCls, tags),
						func() any {
							return xaBeLeafPrefixOkEx2P(
								xaAirListToVec(body1),
								"aarch64",
								func() any { if alTruthy(rawP) { return xaBeLeafBailLbl(cSym) }; return nil }(),
								stkDesc,
								flo,
								fhi,
								nil,
								divOk,
							)
						},
					)
				},
			)
		},
	)
	pack := func() any {
		if (!alTruthy(rawP)) {
			return nil
		} else if alTruthy(hasStkP) {
			return reverse(xaBeA64LeafTagCls(stkCls, tags, nil))
		} else {
			return reverse(xaBeA64LeafTagArgs(eps, 0, nil))
		}
	}()
	fast := xaBeA64LeafFastBody(cSym, body1, desc, tier, pack)
	if (alTruthy(stkOk) &&
		alTruthy(xaBeLeafDescOkP(desc, tier)) &&
		alTruthy(xaBeA64LeafFinalOkP(fast, desc, tier, cSym)) &&
		(alWrap((0 - xaBeLeafDescN(desc))) >= -256)) {
		return []any{alSym("leaf-clone"), fast, desc, tier, tags, stkCls}
	} else {
		return nil
	}
}

// Three-symbol AArch64 leaf (Section 3.6): `c-sym` (acquire loads of the lifecycle globals and the per-tag entry
// checks branching to `xa_lf_slow_<c-sym>` before touching any argument register; Tier 1 then packs), the fast body,
// and the general trampoline relabelled `xa_lf_slow_<c-sym>`.
func xaBeA64LeafEmitTramp3(cSym any, params0 any, cl any, general any) any {
	tags := alVecRef(cl, 4)
	stkCls := func() any { if (alLen(cl) > 5) { return alVecRef(cl, 5) }; return nil }()
	params := xaBeLeafEntryParams(params0, tags)
	slow := xaBeLeafSlowLbl(cSym)
	guards := func() any {
		__th_1 := []any{[]any{alSym("lbl"), cSym}}
		__th_2 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_init_state"}, __th_1)
		__th_3 := alCons([]any{alSym("ldar-x"), 9, 9}, __th_2)
		__th_4 := alCons([]any{alSym("cmp-i"), 9, 1}, __th_3)
		__th_5 := alCons([]any{alSym("bcond"), "ne", slow}, __th_4)
		__th_6 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_err_active"}, __th_5)
		__th_7 := alCons([]any{alSym("ldar-x"), 9, 9}, __th_6)
		__th_8 := alCons([]any{alSym("cbnz"), 9, slow}, __th_7)
		__th_9 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_init_errbuf"}, __th_8)
		__th_10 := alCons([]any{alSym("ldar-b"), 9, 9}, __th_9)
		return alCons([]any{alSym("cbnz"), 9, slow}, __th_10)
	}()
	chk := func() any { if (!(stkCls == nil)) { return xaBeA64LeafCheckCls(stkCls, tags, slow, guards) }; return xaBeA64LeafCheckArgs(params, 0, slow, guards) }()
	entry := func() any {
		if alTruthy(xaBeLeafDescRawP(alVecRef(cl, 2))) {
			return chk
		} else if (!(stkCls == nil)) {
			return xaBeA64LeafTagCls(stkCls, tags, chk)
		} else {
			return xaBeA64LeafTagArgs(params, 0, chk)
		}
	}()
	return xaRevPrepend(
		entry,
		xaAppendFast(alVecRef(cl, 1), alCons([]any{alSym("lbl"), slow}, alTail(general))),
	)
}

// Build the AArch64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
// frameless 1-instruction tail branch for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
// local
func xaBeA64LeafZcFastBody(cSym any, rtZcSym any, nparams any) any {
	if (nparams <= 6) {
		return []any{[]any{alSym("lbl"), xaBeLeafFastLbl(cSym)}, []any{alSym("b"), rtZcSym}}
	} else {
		d := xaBeLeafMkDesc("aarch64", "aapcs64", true, nil, nil, 96, nil)
		return alCons([]any{alSym("lbl"), xaBeLeafFastLbl(cSym)}, xaAppendFast(
			xaBeA64LeafPrologue(d),
			xaAppendFast(
				[]any{
					[]any{alSym("stp-off"), 0, 1, 31, 0},
					[]any{alSym("stp-off"), 2, 3, 31, 2},
					[]any{alSym("stp-off"), 4, 5, 31, 4},
					[]any{alSym("stp-off"), 6, 7, 31, 6},
					[]any{alSym("ldp-off"), 9, 10, 29, 2},
					[]any{alSym("ldp-off"), 11, 12, 29, 4},
					[]any{alSym("stp-off"), 9, 10, 31, 8},
					[]any{alSym("stp-off"), 11, 12, 31, 10},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("bl"), rtZcSym},
				},
				xaBeA64LeafEpilogue(d, []any{alSym("ret")}),
			),
		))
	}
}

// Emit the 3-symbol TC-free AArch64 leaf trampoline (Linux/Android/Apple) for a zero-copy crypto forwarder export `d`,
// or keep `general` unchanged when `d` does not match.
// local
func xaBeA64LeafZcTrampTry(d any, flbl any, idx any, general any) any {
	m := xaBeLeafZcCryptoMatch(d, flbl, idx)
	if (m == nil) {
		return general
	} else {
		cSym := xaFfiExpCSym(d)
		slow := xaBeLeafSlowLbl(cSym)
		guards := func() any {
			__th_1 := []any{[]any{alSym("lbl"), cSym}}
			__th_2 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_init_state"}, __th_1)
			__th_3 := alCons([]any{alSym("ldar-x"), 9, 9}, __th_2)
			__th_4 := alCons([]any{alSym("cmp-i"), 9, 1}, __th_3)
			__th_5 := alCons([]any{alSym("bcond"), "ne", slow}, __th_4)
			__th_6 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_err_active"}, __th_5)
			__th_7 := alCons([]any{alSym("ldar-x"), 9, 9}, __th_6)
			__th_8 := alCons([]any{alSym("cbnz"), 9, slow}, __th_7)
			__th_9 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_init_errbuf"}, __th_8)
			__th_10 := alCons([]any{alSym("ldar-b"), 9, 9}, __th_9)
			return alCons([]any{alSym("cbnz"), 9, slow}, __th_10)
		}()
		fast := xaBeA64LeafZcFastBody(cSym, alHead(m), alTail(m))
		return xaRevPrepend(guards, xaAppendFast(fast, alCons([]any{alSym("lbl"), slow}, alTail(general))))
	}
}

// Target-aware AArch64 leaf dispatcher (Wave 4A-3: passes td to `xa-be-a64-classify-args` for Apple packed slots).
func xaBeA64LeafTramp3TryTd(d any, flbl any, idx any, general any, td any) any {
	ok := (pairp(general) && alEqual(alHead(general), []any{alSym("lbl"), xaFfiExpCSym(d)}))
	u := func() any { if (pairp(general) && alEqual(alHead(general), []any{alSym("lbl"), xaFfiExpCSym(d)})) { return xaBeA64LeafUTryTd(d, flbl, idx, td) }; return nil }()
	if (!(u == nil)) {
		return xaBeA64LeafEmitTramp3(xaFfiExpCSym(d), xaFfiExpParams(d), u, general)
	} else if alTruthy(ok) {
		return xaBeA64LeafZcTrampTry(d, flbl, idx, general)
	} else {
		return general
	}
}

