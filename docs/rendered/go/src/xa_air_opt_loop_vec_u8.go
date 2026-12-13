// [Alien pure view (go) | 213 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Matches an `i8` load index as unit-stride `(cons 'zero nil)` or offset `(cons 'tag off)` / `(cons 'raw off)`.
func xaAirOptLvU8IdxOff(idx any, lp any, iv any, fx any) any {
	pn := alVecRef(iv, 1)
	pval := alVecRef(iv, 2)
	op := xaAirOptLoopDefOp(idx, fx)
	args := xaAirOptLoopDefArgs(idx, fx)
	if alTruthy(xaAirOptLoopUP(idx, pn, pval, fx)) {
		return alCons(alSym("zero"), nil)
	} else if (alTruthy(pval) &&
		alEqual(op, "l.sar") &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirOptLoopImm(nth(1, args)), 3) &&
		alEqual(xaAirOptLoopDefOp(nth(0, args), fx), "l.add")) {
		aa := xaAirOptLoopDefArgs(nth(0, args), fx)
		if (alTruthy(xaAirOptLoopXP(nth(0, aa), pn, true, fx)) &&
			alTruthy(xaAirOptLoopInvI64P(nth(1, aa), lp, fx))) {
			return alCons(alSym("tag"), nth(1, aa))
		} else if (alTruthy(xaAirOptLoopXP(nth(1, aa), pn, true, fx)) &&
			alTruthy(xaAirOptLoopInvI64P(nth(0, aa), lp, fx))) {
			return alCons(alSym("tag"), nth(0, aa))
		} else {
			return nil
		}
	} else if (alEqual(op, "l.add") && (xaListLen(args) == 2)) {
		if (alTruthy(xaAirOptLoopUP(nth(0, args), pn, pval, fx)) &&
			alTruthy(xaAirOptLoopInvI64P(nth(1, args), lp, fx))) {
			return alCons(alSym("raw"), nth(1, args))
		} else if (alTruthy(xaAirOptLoopUP(nth(1, args), pn, pval, fx)) &&
			alTruthy(xaAirOptLoopInvI64P(nth(0, args), lp, fx))) {
			return alCons(alSym("raw"), nth(0, args))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Matches `(l.loadx (type i8) base idx 1 11)` from invariant `u8-vec` with unit-stride or offset index.
func xaAirOptLvU8LoadxOff(a any, lp any, iv any, fx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(a)) { return xaAirOptLoopDef(nth(1, a), fx) }; return nil }()
	args := func() any { if ((!(ins == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.loadx")) { return xaAirInstArgs(ins) }; return nil }()
	io := func() any {
		if ((xaListLen(args) == 5) &&
			pairp(nth(0, args)) &&
			alEq(alHead(nth(0, args)), alSym("imm-type")) &&
			alEqual(alStr(nth(1, nth(0, args))), "i8") &&
			alEqual(xaAirOptLoopImm(nth(3, args)), 1) &&
			alEqual(xaAirOptLoopImm(nth(4, args)), 11) &&
			alTruthy(xaAirOptLicmVarP(nth(1, args))) &&
			alTruthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1, nth(1, args)), alVecRef(fx, 2)), "u8-vec")) &&
			alTruthy(xaAirOptLoopInvP(nth(1, args), lp, fx))) {
			return xaAirOptLvU8IdxOff(nth(2, args), lp, iv, fx)
		} else {
			return nil
		}
	}()
	if (io == nil) {
		return nil
	} else {
		return alCons(nth(1, args), io)
	}
}

// Matches `(l.zext i64 ld)` (untagged) or `(l.shl (l.zext i64 ld) 3)` (tagged) over `u8-vec`: `(base . off)` or nil.
func xaAirOptLvU8ZextOff(a any, tagP any, lp any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(a, fx)
	args := xaAirOptLoopDefArgs(a, fx)
	z := func() any {
		if (!alTruthy(tagP)) {
			return a
		} else if (alEqual(op, "l.shl") && (xaListLen(args) == 2) && alEqual(xaAirOptLoopImm(nth(1, args)), 3)) {
			return nth(0, args)
		} else {
			return nil
		}
	}()
	za := func() any { if ((!(z == nil)) && alEqual(xaAirOptLoopDefOp(z, fx), "l.zext")) { return xaAirOptLoopDefArgs(z, fx) }; return nil }()
	if (pairp(za) && (xaListLen(za) == 2)) {
		return xaAirOptLvU8LoadxOff(nth(1, za), lp, iv, fx)
	} else {
		return nil
	}
}

// Matches a signed byte `s8` or masked u7 (`b & m`, `0 <= m <= 127`) `u8-vec` operand: `(list kind base off mask)`.
func xaAirOptLvS8Term(a any, tagP any, lp any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(a, fx)
	args := xaAirOptLoopDefArgs(a, fx)
	bias := func() any { if alTruthy(tagP) { return 1024 }; return 128 }()
	a0 := func() any { if pairp(args) { return nth(0, args) }; return nil }()
	a1 := func() any { if (xaListLen(args) >= 2) { return nth(1, args) }; return nil }()
	k1 := func() any { if (a1 == nil) { return nil }; return xaAirOptLoopImm(a1) }()
	if ((!alTruthy(tagP)) && alEqual(op, "l.sar") && alEqual(k1, 3)) {
		return xaAirOptLvS8Term(a0, true, lp, iv, fx)
	} else if (alTruthy(tagP) && alEqual(op, "l.shl") && alEqual(k1, 3)) {
		return xaAirOptLvS8Term(a0, nil, lp, iv, fx)
	} else if (alEqual(op, "l.sub") && alEqual(k1, bias) && alEqual(xaAirOptLoopDefOp(a0, fx), "l.xor")) {
		xa := xaAirOptLoopDefArgs(a0, fx)
		y := func() any {
			if alEqual(xaAirOptLoopImm(nth(1, xa)), bias) {
				return nth(0, xa)
			} else if alEqual(xaAirOptLoopImm(nth(0, xa)), bias) {
				return nth(1, xa)
			} else {
				return nil
			}
		}()
		ld := func() any { if (y == nil) { return nil }; return xaAirOptLvU8ZextOff(y, tagP, lp, iv, fx) }()
		if (ld == nil) {
			return nil
		} else {
			return []any{alSym("s8"), alHead(ld), alTail(ld), nil}
		}
	} else if ((!alTruthy(tagP)) && alEqual(op, "l.sext") && (xaListLen(args) == 2)) {
		ld := xaAirOptLvU8LoadxOff(a1, lp, iv, fx)
		if (ld == nil) {
			return nil
		} else {
			return []any{alSym("s8"), alHead(ld), alTail(ld), nil}
		}
	} else if ((!alTruthy(tagP)) &&
		alEqual(op, "l.sar") &&
		alEqual(k1, 56) &&
		alEqual(xaAirOptLoopDefOp(a0, fx), "l.shl") &&
		alEqual(xaAirOptLoopImm(nth(1, xaAirOptLoopDefArgs(a0, fx))), 56)) {
		ld := xaAirOptLvU8ZextOff(nth(0, xaAirOptLoopDefArgs(a0, fx)), nil, lp, iv, fx)
		if (ld == nil) {
			return nil
		} else {
			return []any{alSym("s8"), alHead(ld), alTail(ld), nil}
		}
	} else if (alEqual(op, "l.and") && (xaListLen(args) == 2)) {
		k := func() any { if numberp(k1) { return k1 }; return xaAirOptLoopImm(a0) }()
		y := func() any { if numberp(k1) { return a0 }; return a1 }()
		m := func() any {
			if (!numberp(k)) {
				return -1
			} else if alTruthy(tagP) {
				if ((k & 7) == 0) {
					return alShr(k, 3)
				} else {
					return -1
				}
			} else {
				return k
			}
		}()
		ld := func() any { if ((m >= 0) && (m <= 127)) { return xaAirOptLvU8ZextOff(y, tagP, lp, iv, fx) }; return nil }()
		if (ld == nil) {
			return nil
		} else {
			return []any{alSym("mask"), alHead(ld), alTail(ld), m}
		}
	} else {
		return nil
	}
}

// Matches `l.mul` operands `ma` of a Family-4 dot loop as signed-byte / masked-u7 `v.sdot` terms.
func xaAirOptLvMatchU8Mul(ma any, k any, aval any, lp any, iv any, fx any) any {
	s0 := xaAirOptLvS8Term(nth(0, ma), nil, lp, iv, fx)
	s1 := func() any { if (s0 == nil) { return nil }; return xaAirOptLvS8Term(nth(1, ma), aval, lp, iv, fx) }()
	t0 := func() any { if (alTruthy(aval) && ((s0 == nil) || (s1 == nil))) { return xaAirOptLvS8Term(nth(0, ma), true, lp, iv, fx) }; return nil }()
	t1 := func() any { if (t0 == nil) { return nil }; return xaAirOptLvS8Term(nth(1, ma), nil, lp, iv, fx) }()
	if ((!(s0 == nil)) && (!(s1 == nil))) {
		return []any{alSym("u8sdot"), s0, s1, k, aval}
	} else if ((!(t0 == nil)) && (!(t1 == nil))) {
		return []any{alSym("u8sdot"), t0, t1, k, aval}
	} else {
		return nil
	}
}

// Emits overflow-free sum `(mo + hi)` and `(mo + lo)` bounds checks for an offset-indexed `u8-vec` term.
func xaAirOptLvU8ChkOff(mb any, os any, pr any, b0 any, lm1 any, iv any, lp any, fx any, am any, ms any) any {
	mo := xaAirOptLoopMat(alTail(os), lp, fx, am, ms, 0)
	if (mo == nil) {
		return nil
	} else {
		tagP := alEq(alHead(os), alSym("tag"))
		u0 := func() any { if ((!alTruthy(tagP)) && alTruthy(alVecRef(iv, 2))) { return xaAirOptLoopEmit(alTail(mo), "lv_u0", "i64", "l.sar", []any{b0, []any{alSym("imm-i"), 3}}, fx) }; return alCons(b0, alTail(mo)) }()
		loR := xaAirOptLoopEmit2(
			alTail(u0),
			"lv_ol",
			"i64",
			"lv_ov0",
			"b1",
			"l.add.ovf",
			[]any{alHead(mo), alHead(u0)},
			fx,
		)
		hiR := xaAirOptLoopEmit2(
			nth(2, loR),
			"lv_oh",
			"i64",
			"lv_ov1",
			"b1",
			"l.add.ovf",
			[]any{alHead(mo), func() any { if alTruthy(tagP) { return lm1 }; return alVecRef(pr, 3) }()},
			fx,
		)
		z0 := xaAirOptLoopEmit(
			nth(2, hiR),
			"lv_z0",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, nth(1, loR)},
			fx,
		)
		z1 := xaAirOptLoopEmit(
			alTail(z0),
			"lv_z1",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, nth(1, hiR)},
			fx,
		)
		zo := xaAirOptLoopEmit(alTail(z1), "lv_zo", "i64", "l.or", []any{alHead(z0), alHead(z1)}, fx)
		cOv := xaAirOptLoopEmit(
			alTail(zo),
			"lv_no",
			"b1",
			"l.eq",
			[]any{alHead(zo), []any{alSym("imm-i"), 0}},
			fx,
		)
		ilo := func() any {
			if alTruthy(tagP) {
				return xaAirOptLoopEmit(
					alTail(cOv),
					"lv_il",
					"i64",
					"l.sar",
					[]any{nth(0, loR), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return alCons(nth(0, loR), alTail(cOv))
			}
		}()
		ihi := func() any {
			if alTruthy(tagP) {
				return xaAirOptLoopEmit(
					alTail(ilo),
					"lv_ih",
					"i64",
					"l.sar",
					[]any{nth(0, hiR), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return alCons(nth(0, hiR), alTail(ilo))
			}
		}()
		cGe := xaAirOptLoopEmit(
			alTail(ihi),
			"lv_ge",
			"b1",
			"l.ge",
			[]any{alHead(ilo), []any{alSym("imm-i"), 0}},
			fx,
		)
		cLt := xaAirOptLvChkLen(mb, 3, alHead(ihi), alTail(cGe), fx)
		ob := func() any {
			if alTruthy(tagP) {
				return xaAirOptLoopEmit(
					alTail(cLt),
					"lv_ou",
					"i64",
					"l.sar",
					[]any{alHead(mo), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return alCons(alHead(mo), alTail(cLt))
			}
		}()
		boff := xaAirOptLoopEmit(
			alTail(ob),
			"lv_bo",
			"i64",
			"l.add",
			[]any{alHead(ob), []any{alSym("imm-i"), 11}},
			fx,
		)
		cs0 := []any{alHead(cOv), alHead(cGe), alHead(cLt)}
		if alTruthy(tagP) {
			al := xaAirOptLoopEmit(
				alTail(boff),
				"lv_oa",
				"i64",
				"l.and",
				[]any{alHead(mo), []any{alSym("imm-i"), 7}},
				fx,
			)
			cAl := xaAirOptLoopEmit(
				alTail(al),
				"lv_oc",
				"b1",
				"l.eq",
				[]any{alHead(al), []any{alSym("imm-i"), 0}},
				fx,
			)
			return []any{alHead(boff), alCons(alHead(cAl), cs0), alTail(cAl)}
		} else {
			return []any{alHead(boff), cs0, alTail(boff)}
		}
	}
}

// Materializes base, preheader bounds/overflow guards, byte offset and optional mask broadcast for one `v.sdot` term.
func xaAirOptLvU8ChkTerm(term any, pr any, b0 any, lm1 any, iv any, lp any, fx any, am any, ms any) any {
	mb := xaAirOptLoopMat(nth(1, term), lp, fx, am, ms, 0)
	os := nth(2, term)
	vbty := []any{alSym("vec"), "i8", 16}
	prep := func() any {
		if (mb == nil) {
			return nil
		} else if alEq(alHead(os), alSym("zero")) {
			cl := xaAirOptLvChkLen(alHead(mb), 3, alVecRef(pr, 3), alTail(mb), fx)
			return []any{nil, []any{alHead(cl)}, alTail(cl)}
		} else {
			return xaAirOptLvU8ChkOff(alHead(mb), os, pr, b0, lm1, iv, lp, fx, am, alTail(mb))
		}
	}()
	if (prep == nil) {
		return nil
	} else if alEq(alHead(term), alSym("mask")) {
		vm := xaAirOptLoopEmit(
			nth(2, prep),
			"lv_vm",
			vbty,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vbty}, []any{alSym("imm-i"), nth(3, term)}},
			fx,
		)
		return []any{alHead(mb), nth(0, prep), alHead(vm), nth(1, prep), alTail(vm)}
	} else {
		return []any{alHead(mb), nth(0, prep), nil, nth(1, prep), nth(2, prep)}
	}
}

// Checks `b0 >= 0`, `(b0 & 7) == 0`, and `tc <= max_tc`, then builds the 16-wide `v.sdot` loop: `(fn . vhdr)` or nil.
func xaAirOptLvEmitU8Sdot(fn any, fx any, lp any, iv any, spec any) any {
	dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
	am := alVecRef(dk, 2)
	pr := xaAirOptLvPreRange(lp, iv, fx, dk, 16)
	b0 := func() any { if (pr == nil) { return nil }; return xaAirOptLoopB0(iv, dk, alVecRef(pr, 4), fx) }()
	lm1 := func() any {
		if (b0 == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit(
				alTail(b0),
				"lv_lm",
				"i64",
				"l.sub",
				[]any{alVecRef(pr, 2), []any{alSym("imm-i"), 1}},
				fx,
			)
		}
	}()
	tc := func() any { if (lm1 == nil) { return nil }; return xaAirOptLoopEmit(alTail(lm1), "lv_tc", "i64", "l.sub", []any{alVecRef(pr, 2), alHead(b0)}, fx) }()
	cTc := func() any {
		if (tc == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit(
				alTail(tc),
				"lv_cm",
				"b1",
				"l.le",
				[]any{
					alHead(tc),
					[]any{
						alSym("imm-i"),
						func() any { if alTruthy(alVecRef(iv, 2)) { return 4194176 }; return 524272 }(),
					},
				},
				fx,
			)
		}
	}()
	cAl := func() any {
		if (cTc == nil) {
			return nil
		} else if alTruthy(alVecRef(iv, 2)) {
			ba := xaAirOptLoopEmit(
				alTail(cTc),
				"lv_ba",
				"i64",
				"l.and",
				[]any{alHead(b0), []any{alSym("imm-i"), 7}},
				fx,
			)
			return xaAirOptLoopEmit(
				alTail(ba),
				"lv_bc",
				"b1",
				"l.eq",
				[]any{alHead(ba), []any{alSym("imm-i"), 0}},
				fx,
			)
		} else {
			return alCons(nil, alTail(cTc))
		}
	}()
	ta := func() any { if (cAl == nil) { return nil }; return xaAirOptLvU8ChkTerm(alVecRef(spec, 1), pr, alHead(b0), alHead(lm1), iv, lp, fx, am, alTail(cAl)) }()
	tb := func() any { if (ta == nil) { return nil }; return xaAirOptLvU8ChkTerm(alVecRef(spec, 2), pr, alHead(b0), alHead(lm1), iv, lp, fx, am, nth(4, ta)) }()
	if (tb == nil) {
		return nil
	} else {
		vty := []any{alSym("vec"), "i32", 4}
		vz := xaAirOptLoopEmit(
			nth(4, tb),
			"lv_vz",
			vty,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-i"), 0}},
			fx,
		)
		cs0 := append(nth(3, ta), append(nth(3, tb), alCons(alHead(cTc), alVecRef(pr, 0))))
		all := xaAirOptLoopAll(
			func() any { if (alHead(cAl) == nil) { return cs0 }; return alCons(alHead(cAl), cs0) }(),
			alTail(vz),
			fx,
		)
		tk0 := alVecRef(alTail(all), 1)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), tk0)
		veNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_ve", 0, alVecRef(fx, 1), alPut(tk0, vbNm, true))
		tk1 := alPut(alPut(tk0, vbNm, true), veNm, true)
		vaN := xaAirOptLicmFresh("lv_va", "_", 0, alVecRef(fx, 2), tk1)
		vh := xaAirOptLvMkVhdr(
			lp,
			iv,
			fx,
			alVecRef(pr, 1),
			[]any{[]any{vaN, vty}},
			vbNm,
			veNm,
			alPut(tk1, vaN, true),
		)
		vbody := xaAirOptLvU8SdotBody(
			vbNm,
			nth(1, vh),
			nth(2, vh),
			nth(3, vh),
			nth(4, vh),
			ta,
			tb,
			iv,
			fx,
			nth(5, vh),
		)
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		dterm := xaAirMkTerm(
			"br",
			[]any{
				alHead(all),
				[]any{alSym("blk-ref"), nth(1, vh), append(dps, []any{alHead(vz)})},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		)
		return alCons(xaAirOptLoopAssemble(
			fn,
			fx,
			lp,
			map[any]any{},
			[]any{
				xaAirOptLoopDispBlk(dk, alTail(all), dterm),
				nth(0, vh),
				alHead(vbody),
				xaAirOptLvU8SdotExit(veNm, lp, spec, fx, alTail(vbody)),
			},
			alVecRef(dk, 0),
		), nth(1, vh))
	}
}

// Builds the 16-wide `v.sdot` loop body block: returns `(blk . taken)`.
func xaAirOptLvU8SdotBody(vbNm any, vhNm any, hvars any, evars any, xv any, ta any, tb any, iv any, fx any, taken any) any {
	vbty := []any{alSym("vec"), "i8", 16}
	vty := []any{alSym("vec"), "i32", 4}
	ms0 := xaAirOptLoopMs(taken)
	u := func() any { if alTruthy(alVecRef(iv, 2)) { return xaAirOptLoopEmit(ms0, "lv_vu", "i64", "l.sar", []any{xv, []any{alSym("imm-i"), 3}}, fx) }; return alCons(xv, ms0) }()
	oa := xaAirOptLoopEmit(
		alTail(u),
		"lv_oa",
		"i64",
		"l.add",
		[]any{
			alHead(u),
			func() any { if (nth(1, ta) == nil) { return []any{alSym("imm-i"), 11} }; return nth(1, ta) }(),
		},
		fx,
	)
	ob := func() any {
		if ((nth(1, ta) == nil) && (nth(1, tb) == nil)) {
			return oa
		} else {
			return xaAirOptLoopEmit(
				alTail(oa),
				"lv_ob",
				"i64",
				"l.add",
				[]any{
					alHead(u),
					func() any { if (nth(1, tb) == nil) { return []any{alSym("imm-i"), 11} }; return nth(1, tb) }(),
				},
				fx,
			)
		}
	}()
	la0 := xaAirOptLoopEmit(
		alTail(ob),
		"lv_la",
		vbty,
		"v.load",
		[]any{[]any{alSym("imm-type"), vbty}, nth(0, ta), alHead(oa)},
		fx,
	)
	la := func() any { if (nth(2, ta) == nil) { return la0 }; return xaAirOptLoopEmit(alTail(la0), "lv_ma", vbty, "v.and", []any{alHead(la0), nth(2, ta)}, fx) }()
	lb0 := xaAirOptLoopEmit(
		alTail(la),
		"lv_lb",
		vbty,
		"v.load",
		[]any{[]any{alSym("imm-type"), vbty}, nth(0, tb), alHead(ob)},
		fx,
	)
	lb := func() any { if (nth(2, tb) == nil) { return lb0 }; return xaAirOptLoopEmit(alTail(lb0), "lv_mb", vbty, "v.and", []any{alHead(lb0), nth(2, tb)}, fx) }()
	va2 := xaAirOptLoopEmit(
		alTail(lb),
		"lv_vd",
		vty,
		"v.sdot",
		[]any{nth(0, evars), alHead(la), alHead(lb)},
		fx,
	)
	in := xaAirOptLvStepIv(xv, iv, 16, alTail(va2), fx)
	blk := xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
		xaAirOptLoopJump(
			[]any{
				alSym("blk-ref"),
				vhNm,
				append(xaAirOptLvSetNth(hvars, alVecRef(iv, 0), alHead(in), 0, nil), []any{alHead(va2)}),
			},
		),
		nil,
	)
	return alCons(blk, alVecRef(alTail(in), 1))
}

// Builds the `v.sdot` horizontal reduction exit block jumping to the scalar remainder loop.
func xaAirOptLvU8SdotExit(veNm any, lp any, spec any, fx any, taken any) any {
	vty := []any{alSym("vec"), "i32", 4}
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	r := xaAirOptLoopNameVals(hps, fx, map[any]any{}, taken)
	eps0 := xaAirOptLoopRenParams(hps, alHead(r), nil)
	hvs := xaAirOptLoopParamVars(eps0, nil)
	vaN := xaAirOptLicmFresh("lv_ea", "_", 0, alVecRef(fx, 2), alTail(r))
	sm := xaAirOptLvRed4I32(
		[]any{alSym("var"), vaN},
		"l.add",
		xaAirOptLoopMs(alPut(alTail(r), vaN, true)),
		fx,
	)
	aidx := alVecRef(spec, 3)
	comb := xaAirOptLvAddAcc(alHead(sm), nth(aidx, hvs), alVecRef(spec, 4), alTail(sm), fx)
	return xaAirMkBlk(
		-1,
		veNm,
		append(eps0, []any{[]any{vaN, vty}}),
		xaAirListToVec(reverse(alVecRef(alTail(comb), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), alVecRef(lp, 5), xaAirOptLvSetNth(hvs, aidx, alHead(comb), 0, nil)}),
		nil,
	)
}

// True when `op` with `attrs` is a plain non-safepoint memory store that cannot allocate, move objects, or run GC.
func xaAirOptGvnStoreOnlyP(op any, attrs any) any {
	return ((!alTruthy(xaAirOptGvnSpecialAttrsP(attrs))) &&
		(alEqual(op, "l.store") || alEqual(op, "l.storex") || alEqual(op, "v.store")))
}

// True when GVN key `k` remains valid across a plain non-safepoint store.
// local
func xaAirOptGvnStoreKeepP(k any, valtbl any) any {
	if (!alTruthy(xaAirOptGvnKeyMemP(k))) {
		return true
	} else if ((alLen(k) > 17) && alTruthy(stringEqAt(k, 0, "l.load:var:6:i64:"))) {
		return xaAirOptLicmStrKindP(xaAirVValFacts(alSub(k, 17, alLen(k)), valtbl))
	} else if ((alLen(k) > 17) && alTruthy(stringEqAt(k, 0, "l.load:var:3:i64:"))) {
		return xaAirOptLicmPvecKindP(xaAirVValFacts(alSub(k, 17, alLen(k)), valtbl))
	} else {
		return nil
	}
}

// True when every key of `ks` survives a plain store, letting the caller reuse `av` without allocation.
// local
func xaAirOptGvnStoreAllP(ks any, valtbl any) any {
	if (ks == nil) {
		return true
	} else if alTruthy(xaAirOptGvnStoreKeepP(alHead(ks), valtbl)) {
		return xaAirOptGvnStoreAllP(alTail(ks), valtbl)
	} else {
		return nil
	}
}

// Rebuilds a GVN pmap keeping only keys that survive a plain non-safepoint store.
// local
func xaAirOptGvnStoreRebuild(ks any, src any, valtbl any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		keep := xaAirOptGvnStoreKeepP(k, valtbl)
		return xaAirOptGvnStoreRebuild(
			alTail(ks),
			src,
			valtbl,
			func() any { if alTruthy(keep) { return xaAirOptPmapPut(acc, k, alGet(src, k)) }; return acc }(),
		)
	}
}

// Handles a GVN barrier in `xa-air-opt-gvn-insts`.
func xaAirOptGvnOnBarrier(op any, attrs any, av any, vctx any, valtbl any) any {
	if ((!(vctx == nil)) && alTruthy(xaAirOptGvnStoreOnlyP(op, attrs))) {
		m := alVecRef(av, 0)
		ks := mapKeys(m)
		if alTruthy(xaAirOptGvnStoreAllP(ks, valtbl)) {
			return av
		} else {
			pm := xaAirOptGvnStoreRebuild(ks, m, valtbl, xaAirOptPmapEmpty())
			return []any{alVecRef(pm, 0), alVecRef(pm, 1), alVecRef(pm, 2), xaAirOptGvnAvSafe(av)}
		}
	} else {
		return xaAirOptGvnFilterPure(av)
	}
}

// Extracts `(root-var . delta)` when `ins` is `(= (d i64) (l.add/l.sub (var x) (imm-i k)))` with `x : i64`, flattening `add-m`.
// local
func xaAirOptLIdxAddEntry(op any, args any, addM any, valtbl any) any {
	if (!(pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil))) {
		return nil
	} else {
		a0 := nth(0, args)
		a1 := nth(1, args)
		t0 := xaAirVOpTag(a0)
		t1 := xaAirVOpTag(a1)
		pair := func() any {
			if (alEqual(op, "l.add") && alEq(t0, alSym("var")) && alEq(t1, alSym("imm-i"))) {
				return alCons(xaAirVOpArg1(a0), xaAirVOpArg1(a1))
			} else if (alEqual(op, "l.add") && alEq(t0, alSym("imm-i")) && alEq(t1, alSym("var"))) {
				return alCons(xaAirVOpArg1(a1), xaAirVOpArg1(a0))
			} else if (alEqual(op, "l.sub") && alEq(t0, alSym("var")) && alEq(t1, alSym("imm-i"))) {
				k := xaAirVOpArg1(a1)
				if (numberp(k) && (!f64p(k)) && alTruthy(xaAirLFixnumFits(k))) {
					return alCons(xaAirVOpArg1(a0), (0 - k))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if ((pair == nil) ||
			(!numberp(alTail(pair))) ||
			f64p(alTail(pair)) ||
			(!alTruthy(xaAirLFixnumFits(alTail(pair)))) ||
			(!(alTruthy(xaAirVTypeIsP(xaAirVValType(alHead(pair), valtbl), "i64"))))) {
			return nil
		} else {
			prev := alGet(addM, alHead(pair))
			if ((prev == nil) || alEq(alHead(prev), alSym("shl"))) {
				return pair
			} else {
				sum := (alTail(prev) + alTail(pair))
				if alTruthy(xaAirLFixnumFits(sum)) {
					return alCons(alHead(prev), sum)
				} else {
					return pair
				}
			}
		}
	}
}

// Returns native scaled-index byte scale `4` (`i32`, `k=2`) or `8` (`i64`/`val`/`ptr`/`f64`, `k=3`) for `(l.shl x k)`, else 0.
// local
func xaAirOptLIdxShlScale(tyop any, k int64) int64 {
	ts := alStr(xaAirVOpArg1(tyop))
	if ((k == 2) && alEqual(ts, "i32")) {
		return 4
	} else if ((k == 3) &&
		(alEqual(ts, "i64") || alEqual(ts, "val") || alEqual(ts, "ptr") || alEqual(ts, "f64"))) {
		return 8
	} else {
		return 0
	}
}

// Folds `(l.loadx (type T) base (l.add x k) sc [d])` into `(l.loadx (type T) base x sc (d + k*sc))` when disp is 0..
// local
func xaAirOptLIdxFoldLoadx(ins any, args any, addM any) any {
	n := xaListLen(args)
	if ((n < 4) ||
		(n > 5) ||
		(!(alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")))) ||
		(!(alEq(xaAirVOpTag(nth(2, args)), alSym("var")))) ||
		(!(alEq(xaAirVOpTag(nth(3, args)), alSym("imm-i"))))) {
		return nil
	} else {
		hit := alGet(addM, xaAirVOpArg1(nth(2, args)))
		sc := xaAirVOpArg1(nth(3, args))
		d := func() any {
			if (n == 4) {
				return 0
			} else if alEq(xaAirVOpTag(nth(4, args)), alSym("imm-i")) {
				return xaAirVOpArg1(nth(4, args))
			} else {
				return nil
			}
		}()
		if ((hit == nil) ||
			(d == nil) ||
			(!numberp(sc)) ||
			f64p(sc) ||
			(!alTruthy(xaAirLFixnumFits(sc))) ||
			(!numberp(d)) ||
			f64p(d)) {
			return nil
		} else if alEq(alHead(hit), alSym("shl")) {
			nsc := func() any { if (sc == 1) { return xaAirOptLIdxShlScale(nth(0, args), nth(2, hit)) }; return 0 }()
			if (nsc > 0) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"l.loadx",
					func() any {
						if (n == 5) {
							return []any{
								nth(0, args),
								nth(1, args),
								[]any{alSym("var"), nth(1, hit)},
								[]any{alSym("imm-i"), nsc},
								nth(4, args),
							}
						} else {
							return []any{nth(0, args), nth(1, args), []any{alSym("var"), nth(1, hit)}, []any{alSym("imm-i"), nsc}}
						}
					}(),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return nil
			}
		} else if (!((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8))) {
			return nil
		} else {
			nd := (d + (alTail(hit) * sc))
			if ((nd >= 0) && (nd <= 4095)) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"l.loadx",
					[]any{
						nth(0, args),
						nth(1, args),
						[]any{alSym("var"), alHead(hit)},
						nth(3, args),
						[]any{alSym("imm-i"), nd},
					},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return nil
			}
		}
	}
}

// Folds `(l.storex (type T) base (l.add x k) sc [d] val)` into `(l.storex (type T) base x sc (d + k*sc) val)`.
// local
func xaAirOptLIdxFoldStorex(ins any, args any, addM any) any {
	n := xaListLen(args)
	if ((n < 5) ||
		(n > 6) ||
		(!(alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")))) ||
		(!(alEq(xaAirVOpTag(nth(2, args)), alSym("var")))) ||
		(!(alEq(xaAirVOpTag(nth(3, args)), alSym("imm-i"))))) {
		return nil
	} else {
		hit := alGet(addM, xaAirVOpArg1(nth(2, args)))
		sc := xaAirVOpArg1(nth(3, args))
		d := func() any {
			if (n == 5) {
				return 0
			} else if alEq(xaAirVOpTag(nth(4, args)), alSym("imm-i")) {
				return xaAirVOpArg1(nth(4, args))
			} else {
				return nil
			}
		}()
		vop := func() any { if (n == 6) { return nth(5, args) }; return nth(4, args) }()
		if ((hit == nil) ||
			alEq(alHead(hit), alSym("shl")) ||
			(d == nil) ||
			(!numberp(sc)) ||
			f64p(sc) ||
			(!alTruthy(xaAirLFixnumFits(sc))) ||
			(!numberp(d)) ||
			f64p(d) ||
			(!((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8)))) {
			return nil
		} else {
			nd := (d + (alTail(hit) * sc))
			if ((nd >= 0) && (nd <= 4095)) {
				return xaAirMkInst(
					nil,
					"l.storex",
					[]any{
						nth(0, args),
						nth(1, args),
						[]any{alSym("var"), alHead(hit)},
						nth(3, args),
						[]any{alSym("imm-i"), nd},
						vop,
					},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return nil
			}
		}
	}
}

// Rewrites one block's indexed loads and stores without crossing any safepoint barrier.
// local
func xaAirOptLIdxInsts(insts []any, i int64, n int64, valtbl any, addM any, sar3M any, bsarM any, safeM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		dsts := xaAirInstDsts(ins)
		rw0 := func() any {
			if (alLen(addM) == 0) {
				return nil
			} else if alEqual(op, "l.loadx") {
				return xaAirOptLIdxFoldLoadx(ins, args, addM)
			} else if alEqual(op, "l.storex") {
				return xaAirOptLIdxFoldStorex(ins, args, addM)
			} else {
				return nil
			}
		}()
		sr := func() any { if ((rw0 == nil) && (alLen(sar3M) > 0) && (alEqual(op, "l.loadx") || alEqual(op, "l.storex"))) { return xaAirOptLIdxFoldSar3(ins, op, args, sar3M, bsarM, safeM, valtbl) }; return alCons(nil, bsarM) }()
		rw := func() any { if (rw0 == nil) { return alHead(sr) }; return rw0 }()
		bsar1 := alTail(sr)
		ins1 := func() any { if (rw == nil) { return ins }; return rw }()
		chg1 := alOr(chg, func() any { return (!(rw == nil)) })
		nacc := func() any {
			if alTruthy(chg) {
				return alCons(ins1, acc)
			} else if (!(rw == nil)) {
				return alCons(ins1, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		isBar := alOr(
			alEqual(op, "h.arena.exit"),
			func() any {
				return alAnd(
					xaAirOptGvnBarrierP(op, attrs),
					func() any {
						return (!(alTruthy(xaAirOptGvnStoreOnlyP(op, attrs))))
					},
				)
			},
		)
		nadd := func() any {
			if alTruthy(isBar) {
				return map[any]any{}
			} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
				pairp(dsts) &&
				(alTail(dsts) == nil) &&
				alEqual(xaAirVDstType(alHead(dsts)), "i64")) {
				e := xaAirOptLIdxAddEntry(op, args, addM, valtbl)
				if (e == nil) {
					return addM
				} else {
					return alPut(addM, xaAirVDstName(alHead(dsts)), e)
				}
			} else if (alEqual(op, "l.shl") &&
				(attrs == nil) &&
				pairp(dsts) &&
				(alTail(dsts) == nil) &&
				alEqual(xaAirVDstType(alHead(dsts)), "i64") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alTruthy(xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(nth(0, args)), valtbl), "i64")) &&
				alTruthy(func() any {
					k := xaAirVOpArg1(nth(1, args))
					return (numberp(k) && (!f64p(k)) && ((k == 2) || (k == 3)))
				}())) {
				return alPut(addM, xaAirVDstName(alHead(dsts)), []any{alSym("shl"), xaAirVOpArg1(nth(0, args)), xaAirVOpArg1(nth(1, args))})
			} else {
				return addM
			}
		}()
		nsar3 := func() any {
			if alTruthy(isBar) {
				return map[any]any{}
			} else if (alEqual(op, "l.sar") &&
				pairp(dsts) &&
				(alTail(dsts) == nil) &&
				alEqual(xaAirVDstType(alHead(dsts)), "i64")) {
				se := xaAirOptLIdxSar3Entry(args, addM, valtbl)
				if (se == nil) {
					return sar3M
				} else {
					return alPut(sar3M, xaAirVDstName(alHead(dsts)), se)
				}
			} else {
				return sar3M
			}
		}()
		nsafe := xaAirOptLIdxSafeTrack(op, args, dsts, safeM, valtbl)
		nbsar := func() any { if alTruthy(isBar) { return map[any]any{} }; return bsar1 }()
		return xaAirOptLIdxInsts(insts, alWrap((i + 1)), n, valtbl, nadd, nsar3, nbsar, nsafe, nacc, chg1)
	}
}

// Applies `xa-air-opt-l-idx-insts` and `xa-air-opt-l-sink-cmp-sel` across blocks `b..nb-1`, returning `(blocks . changed)`.
// local
func xaAirOptLIdxBlks(blocks []any, b int64, nb int64, valtbl any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r0 := xaAirOptLIdxInsts(
			insts,
			0,
			alLen(insts),
			valtbl,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			nil,
		)
		r1 := xaAirOptLSinkCmpSel(alHead(r0), 0, alLen(alHead(r0)), nil, nil)
		bchg := alOr(alTail(r0), func() any { return alTail(r1) })
		nblk := func() any {
			if alTruthy(bchg) {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r1),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirOptLIdxBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			valtbl,
			alCons(nblk, acc),
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Post-loop `-O2` pass folding intra-block `(l.add x k)` offsets directly into `l.loadx`/`l.storex` displacements.
func xaAirOptLIdxDispFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		r := xaAirOptLIdxBlks(blocks, 0, alLen(blocks), xaAirFnValtbl(fn), nil, nil)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, alHead(r), xaAirFnBlkidx(fn)))
		}
	}
}

// True when `insts[i..n)` contains an overflow-checked arithmetic op (`l.add.ovf`, `l.sub.ovf`.
// local
func xaAirOptLHasOvfP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i)))
		if (alEqual(op, "l.add.ovf") || alEqual(op, "l.sub.ovf") || alEqual(op, "l.mul.ovf")) {
			return true
		} else {
			return xaAirOptLHasOvfP(insts, alWrap((i + 1)), n)
		}
	}
}

// Canonical string representation of one scalar operand (`var` or `imm-i`) for intra-block CSE keys, else nil.
// local
func xaAirOptLOvfOpStr(opnd any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(opnd)
		return alCat("v", alStr(alLen(vn)), ":", vn)
	} else if alEq(tg, alSym("imm-i")) {
		return alCat("i:", alStr(xaAirVOpArg1(opnd)))
	} else if alEq(tg, alSym("imm-type")) {
		return alCat("t:", alStr(xaAirVOpArg1(opnd)))
	} else {
		return nil
	}
}

// Lexicographic `a > b` over strings in pure Stage-0 Lisp for canonicalizing commutative CSE keys.
// local
func xaAirOptLOvfStrGtLoop(a string, b string, i int64, na int64, nb int64) bool {
	if (i >= na) {
		return nil
	} else if (i >= nb) {
		return true
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca > cb) {
			return true
		} else if (ca < cb) {
			return nil
		} else {
			return xaAirOptLOvfStrGtLoop(a, b, alWrap((i + 1)), na, nb)
		}
	}
}

// Builds a canonical key for a 1- or 2-arg pure op, ordering commutative operands lexicographically.
// local
func xaAirOptLOvfKey(op any, args any, commP any) any {
	if (!pairp(args)) {
		return nil
	} else if (alTail(args) == nil) {
		s0 := xaAirOptLOvfOpStr(alHead(args))
		if (s0 == nil) {
			return nil
		} else {
			return alCat(op, "|", s0)
		}
	} else if (alTail(alTail(args)) == nil) {
		s0 := xaAirOptLOvfOpStr(nth(0, args))
		s1 := xaAirOptLOvfOpStr(nth(1, args))
		if ((s0 == nil) || (s1 == nil)) {
			return nil
		} else if (alTruthy(commP) && alTruthy(xaAirOptLOvfStrGtLoop(s0, s1, 0, alLen(s0), alLen(s1)))) {
			return alCat(op, "|", s1, "|", s0)
		} else {
			return alCat(op, "|", s0, "|", s1)
		}
	} else {
		return nil
	}
}

// Merges two small variable sets (maps `v -> t`) up to cap 48 for `l.and`/`l.or` idempotence tracking.
// local
func xaAirOptLOvfSetMerge(ks any, m any, cap_2 any) any {
	if ((ks == nil) || (alLen(m) >= cap_2)) {
		return m
	} else {
		return xaAirOptLOvfSetMerge(alTail(ks), alPut(m, alHead(ks), true), cap_2)
	}
}

// Returns the combined operand set of `(op va vb)` for associative/idempotent `l.and` or `l.or`.
// local
func xaAirOptLOvfChainSet(va any, vb any, cm any) any {
	sa := alGet(cm, va)
	sb := alGet(cm, vb)
	m0 := alPut(alPut(func() any { if (sa == nil) { return map[any]any{} }; return sa }(), va, true), vb, true)
	if (sb == nil) {
		return m0
	} else {
		return xaAirOptLOvfSetMerge(mapKeys(sb), m0, 48)
	}
}

// Checks whether `(l.and va vb)` or `(l.or va vb)` is redundant with a same-typed operand already folded into the chain.
// local
func xaAirOptLOvfIdemp(a0 any, a1 any, d0ty any, cm any, valtbl any) any {
	if (alEq(xaAirVOpTag(a0), alSym("var")) && alEq(xaAirVOpTag(a1), alSym("var"))) {
		va := xaAirVOpArg1(a0)
		vb := xaAirVOpArg1(a1)
		sa := alGet(cm, va)
		sb := alGet(cm, vb)
		r := func() any {
			if alEqual(va, vb) {
				return a0
			} else if ((!(sa == nil)) && alHas(sa, vb)) {
				return a0
			} else if ((!(sb == nil)) && alHas(sb, va)) {
				return a1
			} else {
				return nil
			}
		}()
		if ((!(r == nil)) && alTruthy(xaAirTypeEqP(d0ty, xaAirVValType(xaAirVOpArg1(r), valtbl)))) {
			return r
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Classifies pure 1-result ops eligible for intra-block CSE alongside `*.ovf` dispatch deduplication.
// local
func xaAirOptLOvfPureComm(op any) any {
	if (alEqual(op, "l.add") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne")) {
		return alSym("comm")
	} else if (alEqual(op, "l.zext") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.shl")) {
		return alSym("ord")
	} else {
		return nil
	}
}

// Deduplicates 2-result `*.ovf`, 1-result pure ops, and redundant `l.and`/`l.or` chain ops inside one block.
// local
func xaAirOptLOvfInsts(insts []any, i int64, n int64, valtbl any, subst any, ovfM any, pureM any, andM any, orM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			subst,
			chg,
		}
	} else {
		orig := alVecRef(insts, i)
		ins := func() any { if (alLen(subst) == 0) { return orig }; return xaAirOptSubstInst(orig, subst) }()
		subChg := (!(alEq(ins, orig)))
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		facts := xaAirInstFacts(ins)
		attrs := xaAirInstAttrs(ins)
		naccKeep := func() any {
			if alTruthy(chg) {
				return alCons(ins, acc)
			} else if alTruthy(subChg) {
				return alCons(ins, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		chgKeep := alOr(chg, func() any { return subChg })
		if (alEqual(op, "h.arena.exit") ||
			(alTruthy(xaAirOptGvnBarrierP(op, attrs)) && (!(alTruthy(xaAirOptGvnStoreOnlyP(op, attrs)))))) {
			return xaAirOptLOvfInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				subst,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				naccKeep,
				chgKeep,
			)
		} else if ((attrs == nil) &&
			(alEqual(op, "l.add.ovf") || alEqual(op, "l.sub.ovf") || alEqual(op, "l.mul.ovf")) &&
			pairp(dsts) &&
			pairp(alTail(dsts)) &&
			(alTail(alTail(dsts)) == nil)) {
			k := xaAirOptLOvfKey(op, args, (!(alEqual(op, "l.sub.ovf"))))
			hit := func() any { if (k == nil) { return nil }; return alGet(ovfM, k) }()
			d0 := xaAirVDstName(nth(0, dsts))
			d1 := xaAirVDstName(nth(1, dsts))
			if ((!(hit == nil)) && ((facts == nil) || alEqual(facts, nth(2, hit)))) {
				return xaAirOptLOvfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					alPut(alPut(subst, d0, []any{alSym("var"), nth(0, hit)}), d1, []any{alSym("var"), nth(1, hit)}),
					ovfM,
					pureM,
					andM,
					orM,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else {
				return xaAirOptLOvfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					subst,
					func() any { if ((k == nil) || (!(hit == nil))) { return ovfM }; return alPut(ovfM, k, []any{d0, d1, facts}) }(),
					pureM,
					andM,
					orM,
					naccKeep,
					chgKeep,
				)
			}
		} else if ((attrs == nil) && pairp(dsts) && (alTail(dsts) == nil)) {
			d0 := xaAirVDstName(alHead(dsts))
			d0ty := xaAirVDstType(alHead(dsts))
			isAnd := (alEqual(op, "l.and") && pairp(args) && pairp(alTail(args)))
			isOr := (alEqual(op, "l.or") && pairp(args) && pairp(alTail(args)))
			idemp := func() any {
				if (!(facts == nil)) {
					return nil
				} else if alTruthy(isAnd) {
					return xaAirOptLOvfIdemp(nth(0, args), nth(1, args), d0ty, andM, valtbl)
				} else if alTruthy(isOr) {
					return xaAirOptLOvfIdemp(nth(0, args), nth(1, args), d0ty, orM, valtbl)
				} else {
					return nil
				}
			}()
			pk := func() any { if (!(idemp == nil)) { return nil }; return xaAirOptLOvfPureComm(op) }()
			k0 := func() any { if (pk == nil) { return nil }; return xaAirOptLOvfKey(op, args, alEq(pk, alSym("comm"))) }()
			k := func() any { if (k0 == nil) { return nil }; return alCat(alStr(d0ty), "|", k0) }()
			hit := func() any { if (k == nil) { return nil }; return alGet(pureM, k) }()
			if (!(idemp == nil)) {
				return xaAirOptLOvfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					alPut(subst, d0, idemp),
					ovfM,
					pureM,
					andM,
					orM,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else if ((!(hit == nil)) &&
				alTruthy(xaAirTypeEqP(d0ty, nth(1, hit))) &&
				((facts == nil) || alEqual(facts, nth(2, hit)))) {
				return xaAirOptLOvfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					alPut(subst, d0, []any{alSym("var"), nth(0, hit)}),
					ovfM,
					pureM,
					andM,
					orM,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else {
				npure := func() any { if ((k == nil) || (!(hit == nil))) { return pureM }; return alPut(pureM, k, []any{d0, d0ty, facts}) }()
				vvSame := alAnd(
					alOr(isAnd, func() any { return isOr }),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(nth(0, args)), alSym("var")),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(nth(1, args)), alSym("var")),
									func() any {
										return alAnd(
											xaAirTypeEqP(d0ty, xaAirVValType(xaAirVOpArg1(nth(0, args)), valtbl)),
											func() any {
												return xaAirTypeEqP(d0ty, xaAirVValType(xaAirVOpArg1(nth(1, args)), valtbl))
											},
										)
									},
								)
							},
						)
					},
				)
				nand := func() any { if (alTruthy(isAnd) && alTruthy(vvSame)) { return alPut(andM, d0, xaAirOptLOvfChainSet(xaAirVOpArg1(nth(0, args)), xaAirVOpArg1(nth(1, args)), andM)) }; return andM }()
				nor := func() any { if (alTruthy(isOr) && alTruthy(vvSame)) { return alPut(orM, d0, xaAirOptLOvfChainSet(xaAirVOpArg1(nth(0, args)), xaAirVOpArg1(nth(1, args)), orM)) }; return orM }()
				return xaAirOptLOvfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					subst,
					ovfM,
					npure,
					nand,
					nor,
					naccKeep,
					chgKeep,
				)
			}
		} else {
			return xaAirOptLOvfInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				subst,
				ovfM,
				pureM,
				andM,
				orM,
				naccKeep,
				chgKeep,
			)
		}
	}
}

// Walks blocks `b..nb-1`, running `xa-air-opt-l-ovf-insts` on any block that contains a `*.ovf` instruction.
// local
func xaAirOptLOvfBlks(blocks []any, b int64, nb int64, valtbl any, gsubst any, acc any, chg any) any {
	if (b >= nb) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(),
			gsubst,
			chg,
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		if (!(alTruthy(xaAirOptLHasOvfP(insts, 0, ni)))) {
			return xaAirOptLOvfBlks(blocks, alWrap((b + 1)), nb, valtbl, gsubst, alCons(blk, acc), chg)
		} else {
			r := xaAirOptLOvfInsts(
				insts,
				0,
				ni,
				valtbl,
				gsubst,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
				nil,
			)
			nsubst := nth(1, r)
			term0 := xaAirBlkTerm(blk)
			nterm := func() any { if (alLen(nsubst) == 0) { return term0 }; return xaAirOptSubstTerm(term0, nsubst) }()
			bchg := alOr(nth(2, r), func() any { return (!(alEq(nterm, term0))) })
			nblk := func() any {
				if alTruthy(bchg) {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						nth(0, r),
						nterm,
						xaAirBlkAttrs(blk),
					)
				} else {
					return blk
				}
			}()
			return xaAirOptLOvfBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				valtbl,
				nsubst,
				alCons(nblk, acc),
				alOr(chg, func() any { return bchg }),
			)
		}
	}
}

// Post-loop `-O2` pass deduplicating 2-result `*.ovf` arithmetic and redundant `l.and`/`l.or` chains in dispatch blocks.
func xaAirOptLOvfCseFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		r := xaAirOptLOvfBlks(blocks, 0, nb, xaAirFnValtbl(fn), map[any]any{}, nil, nil)
		if (!(alTruthy(nth(2, r)))) {
			return fn
		} else {
			b1 := nth(0, r)
			gs := nth(1, r)
			b2 := func() any { if (alLen(gs) > 0) { return xaAirOptApplySubstBlks(b1, 0, nb, gs, nil) }; return b1 }()
			return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, b2, xaAirFnBlkidx(fn)))
		}
	}
}

// True when any block of `blocks[b..nb)` contains an `l.fcmp` instruction (fast gate.
// local
func xaAirOptLFabsHasFcmpP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirOptLFabsInstsFcmpP(insts, 0, alLen(insts))) {
			return true
		} else {
			return xaAirOptLFabsHasFcmpP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// True when `insts[i..n)` contains an `l.fcmp` instruction.
// local
func xaAirOptLFabsInstsFcmpP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else if alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i))), "l.fcmp") {
		return true
	} else {
		return xaAirOptLFabsInstsFcmpP(insts, alWrap((i + 1)), n)
	}
}

// True when `op` is a `var` defined by `(l.bitcast (type f64) (i 0))` (exact IEEE-754 +0.0).
// local
func xaAirOptLFabsZeroP(op any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else {
		ins := xaAirOptLKgfDef(xaAirVOpArg1(op), valtbl, blocks)
		return alAnd(
			(!(ins == nil)),
			func() any {
				return alAnd(
					alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.bitcast"),
					func() any {
						return func() any {
							as := xaAirInstArgs(ins)
							return (pairp(as) &&
								pairp(alTail(as)) &&
								(alTail(alTail(as)) == nil) &&
								alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
								alEqual(alStr(xaAirVOpArg1(nth(0, as))), "f64") &&
								alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
								alEqual(xaAirVOpArg1(nth(1, as)), 0))
						}()
					},
				)
			},
		)
	}
}

// Returns `(x-var z-var)` when `ins` is `(= (c b1) (l.fcmp (sym pred) (var x) (var z)))` with `z == +0.0`.
// local
func xaAirOptLFabsMatchCmp(ins any, pred any, valtbl any, blocks any) any {
	if ((ins == nil) || (!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fcmp")))) {
		return nil
	} else {
		as := xaAirInstArgs(ins)
		if (pairp(as) &&
			pairp(alTail(as)) &&
			pairp(alTail(alTail(as))) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), pred) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alTruthy(xaAirOptLFabsZeroP(nth(2, as), valtbl, blocks))) {
			return alCons(xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)))
		} else {
			return nil
		}
	}
}

// True when `ins` is `(= (nx f64) (l.fsub (var z) (var x)))`, returning `nx` or nil.
// local
func xaAirOptLFabsFsubDst(ins any, x any, z any) any {
	if ((ins == nil) || (!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fsub")))) {
		return nil
	} else {
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			pairp(as) &&
			pairp(alTail(as)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), z) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), x)) {
			return xaAirVDstName(alHead(ds))
		} else {
			return nil
		}
	}
}

// True when `ins` is `(= (nv val) (h.const nil))`, returning `nv` or nil.
// local
func xaAirOptLFabsNilDst(ins any) any {
	if ((ins == nil) || (!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "h.const")))) {
		return nil
	} else {
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-nil"))) {
			return xaAirVDstName(alHead(ds))
		} else {
			return nil
		}
	}
}

// Returns index where `xs` equals `(var vx)` and `ys` equals `(var vy)` with all other elements equal, else -1.
// local
func xaAirOptLFabsDiffPos(xs any, ys any, vx any, vy any, i int64, pos int64) int64 {
	if ((xs == nil) && (ys == nil)) {
		return pos
	} else if ((xs == nil) || (ys == nil)) {
		return -1
	} else if alEqual(alHead(xs), alHead(ys)) {
		return xaAirOptLFabsDiffPos(alTail(xs), alTail(ys), vx, vy, alWrap((i + 1)), pos)
	} else if ((pos < 0) &&
		alEqual(alHead(xs), []any{alSym("var"), vx}) &&
		alEqual(alHead(ys), []any{alSym("var"), vy})) {
		return xaAirOptLFabsDiffPos(alTail(xs), alTail(ys), vx, vy, alWrap((i + 1)), i)
	} else {
		return -1
	}
}

// Replaces element `pos` of list `xs` with `nv`.
// local
func xaAirOptLFabsSetNth(xs any, pos int64, nv any, i int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLFabsSetNth(
			alTail(xs),
			pos,
			nv,
			alWrap((i + 1)),
			alCons(func() any { if (i == pos) { return nv }; return alHead(xs) }(), acc),
		)
	}
}

// True when operand list `ops` references variable `vn` (directly, not inside blk-refs).
// local
func xaAirOptLFabsOpsHasP(ops any, vn any) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(ops)), vn)) {
		return true
	} else {
		return xaAirOptLFabsOpsHasP(alTail(ops), vn)
	}
}

// Collects target block parameter names that receive `vn` across `blk-ref` args in `ops`, or `'bad` on non-f64/other use.
// local
func xaAirOptLFabsBrefTargets(bargs any, params any, vn any, acc any) any {
	if ((bargs == nil) || (params == nil)) {
		return acc
	} else if (alEq(xaAirVOpTag(alHead(bargs)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(bargs)), vn)) {
		if alEqual(xaAirVParamType(alHead(params)), "f64") {
			return xaAirOptLFabsBrefTargets(
				alTail(bargs),
				alTail(params),
				vn,
				alCons(xaAirVParamName(alHead(params)), acc),
			)
		} else {
			return alSym("bad")
		}
	} else {
		return xaAirOptLFabsBrefTargets(alTail(bargs), alTail(params), vn, acc)
	}
}

// Walks `insts[i..n)` checking that every use of `vn` is an `l.fcmp` instruction.
// local
func xaAirOptLFabsInstsFcmpOnlyP(insts []any, i int64, n int64, vn any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		if (alTruthy(xaAirOptLFabsOpsHasP(xaAirInstArgs(ins), vn)) && (!(alEqual(op, "l.fcmp")))) {
			return nil
		} else {
			return xaAirOptLFabsInstsFcmpOnlyP(insts, alWrap((i + 1)), n, vn)
		}
	}
}

// Checks terminator uses of `vn` in block `blk`, pushing receiving `f64` block params onto `wl`, or returning `'bad`.
// local
func xaAirOptLFabsTermFlow(term any, vn any, blocks any, blkidx any, wl any) any {
	if (term == nil) {
		return wl
	} else {
		op := xaAirOptLicmOpstr(xaAirTermOp(term))
		args := xaAirTermArgs(term)
		if (alEqual(op, "jump") || alEqual(op, "br")) {
			return xaAirOptLFabsTermBrefs(args, vn, blocks, blkidx, wl)
		} else if alTruthy(xaAirOptLicmStrInP(vn, xaAirOptLicmTermVars(args, nil))) {
			return alSym("bad")
		} else {
			return wl
		}
	}
}

// Walks `blk-ref` operands of a `jump`/`br` terminator collecting `f64` params receiving `vn`.
// local
func xaAirOptLFabsTermBrefs(args any, vn any, blocks any, blkidx any, wl any) any {
	if (args == nil) {
		return wl
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref")) {
		tid := alGet(blkidx, xaAirVOpArg1(alHead(args)))
		tblk := func() any { if (tid == nil) { return nil }; return alVecRef(blocks, tid) }()
		r := func() any { if (tblk == nil) { return alSym("bad") }; return xaAirOptLFabsBrefTargets(xaAirVOpArg2(alHead(args)), xaAirBlkParams(tblk), vn, wl) }()
		if alEq(r, alSym("bad")) {
			return alSym("bad")
		} else {
			return xaAirOptLFabsTermBrefs(alTail(args), vn, blocks, blkidx, r)
		}
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(args)), vn)) {
		return alSym("bad")
	} else {
		return xaAirOptLFabsTermBrefs(alTail(args), vn, blocks, blkidx, wl)
	}
}

// Scans all blocks `b..nb-1` checking that `vn` only feeds `l.fcmp` and `f64` block params (returning new `wl` or `'bad`).
// local
func xaAirOptLFabsScanOne(blocks []any, b int64, nb int64, blkidx any, vn any, wl any) any {
	if (b >= nb) {
		return wl
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		if (!(alTruthy(xaAirOptLFabsInstsFcmpOnlyP(insts, 0, alLen(insts), vn)))) {
			return alSym("bad")
		} else {
			wl1 := xaAirOptLFabsTermFlow(xaAirBlkTerm(blk), vn, blocks, blkidx, wl)
			if alEq(wl1, alSym("bad")) {
				return alSym("bad")
			} else {
				return xaAirOptLFabsScanOne(blocks, alWrap((b + 1)), nb, blkidx, vn, wl1)
			}
		}
	}
}

// True when `vn` (and every `f64` block parameter it flows into) is ONLY ever used by `l.fcmp` (bit-exact for -0.0 & -NaN).
// local
func xaAirOptLFabsFcmpOnlyP(wl any, seen any, blocks any, blkidx any, fuel int64) any {
	if (wl == nil) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else if alHas(seen, alHead(wl)) {
		return xaAirOptLFabsFcmpOnlyP(alTail(wl), seen, blocks, blkidx, fuel)
	} else {
		r := xaAirOptLFabsScanOne(blocks, 0, alLen(blocks), blkidx, alHead(wl), alTail(wl))
		if alEq(r, alSym("bad")) {
			return nil
		} else {
			return xaAirOptLFabsFcmpOnlyP(r, alPut(seen, alHead(wl), true), blocks, blkidx, alWrap((fuel - 1)))
		}
	}
}

// True when `cvar` in `blk` is an ordered `l.fcmp` (`olt`/`ole`/`ogt`/`oge`/`oeq`) involving `vn` (so NaN is always false).
// local
func xaAirOptLFabsOrdCmpP(blk any, cvar any, vn any) any {
	insts := xaAirBlkInsts(blk)
	ci := xaAirOptLFmmDef(insts, alWrap((alLen(insts) - 1)), cvar)
	if ((ci == nil) || (!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(ci)), "l.fcmp")))) {
		return nil
	} else {
		as := xaAirInstArgs(ci)
		pr := func() any { if (pairp(as) && alEq(xaAirVOpTag(nth(0, as)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(nth(0, as))) }; return "" }()
		return ((alEqual(pr, "ogt") ||
				alEqual(pr, "oge") ||
				alEqual(pr, "olt") ||
				alEqual(pr, "ole") ||
				alEqual(pr, "oeq")) &&
			(alEqual(nth(1, as), []any{alSym("var"), vn}) || alEqual(nth(2, as), []any{alSym("var"), vn})))
	}
}

// True when every use of `vn` in blocks `b..nb-1` is `l.fcmp` or on the TRUE arm of an ordered `l.fcmp` of `vn`.
// local
func xaAirOptLFabsNoNanBlksP(blocks []any, b int64, nb int64, vn any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		if (!(alTruthy(xaAirOptLFabsInstsFcmpOnlyP(insts, 0, alLen(insts), vn)))) {
			return nil
		} else {
			op := func() any { if (term == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(term)) }()
			as := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
			ok := func() any {
				if (term == nil) {
					return true
				} else if (alEqual(op, "br") &&
					(xaListLen(as) == 3) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("blk-ref")) &&
					alEq(xaAirVOpTag(nth(2, as)), alSym("blk-ref"))) {
					inT := xaAirOptLFabsOpsHasP(xaAirVOpArg2(nth(1, as)), vn)
					inF := xaAirOptLFabsOpsHasP(xaAirVOpArg2(nth(2, as)), vn)
					return alAnd(
						(!alTruthy(inF)),
						func() any {
							return alOr(
								(!alTruthy(inT)),
								func() any {
									return xaAirOptLFabsOrdCmpP(blk, xaAirVOpArg1(nth(0, as)), vn)
								},
							)
						},
					)
				} else {
					return (!(alTruthy(xaAirOptLicmStrInP(vn, xaAirOptLicmTermVars(as, nil)))))
				}
			}()
			if alTruthy(ok) {
				return xaAirOptLFabsNoNanBlksP(blocks, alWrap((b + 1)), nb, vn)
			} else {
				return nil
			}
		}
	}
}

// True when `b1` is the exact 3-inst f64-boxing return block storing companion `fvar`.
// local
func xaAirOptLFabsBoxRetP(b1 any, fvar any) any {
	ins := xaAirBlkInsts(b1)
	tm := xaAirBlkTerm(b1)
	if (!((alLen(ins) == 3) && (!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret"))) {
		return nil
	} else {
		i0 := alVecRef(ins, 0)
		i1 := alVecRef(ins, 1)
		i2 := alVecRef(ins, 2)
		p0 := xaAirSroaDst1(i0)
		r2 := xaAirSroaDst1(i2)
		return alAnd(
			(!(p0 == nil)),
			func() any {
				return alAnd(
					(!(r2 == nil)),
					func() any {
						return alAnd(
							alEqual(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.alloc"),
							func() any {
								return alAnd(
									alEqual(xaAirInstArgs(i0), []any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}}),
									func() any {
										return alAnd(
											alEqual(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.store"),
											func() any {
												return alAnd(
													func() any {
														a1 := xaAirInstArgs(i1)
														return ((xaListLen(a1) == 4) &&
															alEq(xaAirVOpTag(nth(0, a1)), alSym("imm-type")) &&
															alEqual(alStr(xaAirVOpArg1(nth(0, a1))), "f64") &&
															alEqual(nth(1, a1), []any{alSym("var"), p0}) &&
															alEqual(nth(2, a1), []any{alSym("imm-i"), 8}) &&
															alEqual(nth(3, a1), []any{alSym("var"), fvar}))
													}(),
													func() any {
														return (alEqual(xaAirOptLicmOpstr(xaAirInstOp(i2)), "l.tag") &&
															alEqual(xaAirInstArgs(i2), []any{[]any{alSym("var"), p0}, []any{alSym("imm-i"), 5}}) &&
															alEqual(xaAirTermArgs(tm), []any{[]any{alSym("var"), r2}}))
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
}

// True when `blk` is a shadow-box nil-check block.
// local
func xaAirOptLFabsNilCheckBlkP(blk any, fvar any, sb any, blocks any, blkidx any, predCnt any) any {
	insts := xaAirBlkInsts(blk)
	ni := alLen(insts)
	term := xaAirBlkTerm(blk)
	if (!((ni == 2) && (!(term == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br"))) {
		return nil
	} else {
		i0 := alVecRef(insts, 0)
		i1 := alVecRef(insts, 1)
		d0 := xaAirSroaDst1(i0)
		d1 := xaAirSroaDst1(i1)
		ta := xaAirTermArgs(term)
		t1 := func() any {
			if ((xaListLen(ta) == 3) &&
				alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(1, ta)) == nil)) {
				return alGet(blkidx, xaAirVOpArg1(nth(1, ta)))
			} else {
				return nil
			}
		}()
		t2 := func() any {
			if ((xaListLen(ta) == 3) &&
				alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(2, ta)) == nil)) {
				return alGet(blkidx, xaAirVOpArg1(nth(2, ta)))
			} else {
				return nil
			}
		}()
		return alAnd(
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.val.bits"),
			func() any {
				return alAnd(
					alEqual(xaAirInstArgs(i0), []any{[]any{alSym("var"), sb}}),
					func() any {
						return alAnd(
							alEqual(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.eq"),
							func() any {
								return alAnd(
									alEqual(xaAirInstArgs(i1), []any{[]any{alSym("var"), d0}, []any{alSym("imm-i"), 7}}),
									func() any {
										return alAnd(
											alEqual(nth(0, ta), []any{alSym("var"), d1}),
											func() any {
												return alAnd(
													(!(t1 == nil)),
													func() any {
														return alAnd(
															(!(t2 == nil)),
															func() any {
																return alAnd(
																	alEqual(alGet(predCnt, t2), 1),
																	func() any {
																		return func() any {
																			b1 := alVecRef(blocks, t1)
																			b2 := alVecRef(blocks, t2)
																			tm2 := xaAirBlkTerm(b2)
																			return alAnd(
																				(alLen(xaAirBlkInsts(b2)) == 0),
																				func() any {
																					return alAnd(
																						(!(tm2 == nil)),
																						func() any {
																							return alAnd(
																								alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm2)), "ret"),
																								func() any {
																									return alAnd(
																										alEqual(xaAirTermArgs(tm2), []any{[]any{alSym("var"), sb}}),
																										func() any {
																											return xaAirOptLFabsBoxRetP(b1, fvar)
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
}

// True when `blk` is a bare `(ret sb)` block entered solely as the non-nil return arm of a verified nil-check block.
// local
func xaAirOptLFabsSbRetBlkP(blk any, fvar any, sb any, blocks any, blkidx any, predCnt any) any {
	tm := xaAirBlkTerm(blk)
	return alAnd(
		(alLen(xaAirBlkInsts(blk)) == 0),
		func() any {
			return alAnd(
				(!(tm == nil)),
				func() any {
					return alAnd(
						alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret"),
						func() any {
							return alAnd(
								alEqual(xaAirTermArgs(tm), []any{[]any{alSym("var"), sb}}),
								func() any {
									return xaAirOptLFabsAnyNilCheckForP(
										blocks,
										0,
										alLen(blocks),
										xaAirBlkName(blk),
										fvar,
										sb,
										blkidx,
										predCnt,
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

// True when some block.
// local
func xaAirOptLFabsAnyNilCheckForP(blocks []any, b int64, nb int64, rname any, fvar any, sb any, blkidx any, predCnt any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if ((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		if ((xaListLen(ta) == 3) &&
			alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")) &&
			alEqual(xaAirVOpArg1(nth(2, ta)), rname) &&
			alTruthy(xaAirOptLFabsNilCheckBlkP(blk, fvar, sb, blocks, blkidx, predCnt))) {
			return true
		} else {
			return xaAirOptLFabsAnyNilCheckForP(blocks, alWrap((b + 1)), nb, rname, fvar, sb, blkidx, predCnt)
		}
	}
}

// Collects paired `(f64-param . val-param)` targets receiving `(fvar . sb)` across `blk-ref`s, or `'bad` on any other use.
// local
func xaAirOptLFabsSbScan(blocks []any, b int64, nb int64, blkidx any, predCnt any, fvar any, sb any, wl any) any {
	if (b >= nb) {
		return wl
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		usedI := xaAirOptLFabsInstsHasP(insts, 0, ni, sb)
		if (alTruthy(usedI) &&
			(!(alTruthy(xaAirOptLFabsNilCheckBlkP(blk, fvar, sb, blocks, blkidx, predCnt))))) {
			return alSym("bad")
		} else if alTruthy(usedI) {
			return xaAirOptLFabsSbScan(blocks, alWrap((b + 1)), nb, blkidx, predCnt, fvar, sb, wl)
		} else if alTruthy(xaAirOptLFabsSbRetBlkP(blk, fvar, sb, blocks, blkidx, predCnt)) {
			return xaAirOptLFabsSbScan(blocks, alWrap((b + 1)), nb, blkidx, predCnt, fvar, sb, wl)
		} else {
			term := xaAirBlkTerm(blk)
			op := func() any { if (term == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(term)) }()
			as := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
			if ((term == nil) || alEqual(op, "jump") || alEqual(op, "br")) {
				wl1 := xaAirOptLFabsSbBrefs(as, fvar, sb, blocks, blkidx, wl)
				if alEq(wl1, alSym("bad")) {
					return alSym("bad")
				} else {
					return xaAirOptLFabsSbScan(blocks, alWrap((b + 1)), nb, blkidx, predCnt, fvar, sb, wl1)
				}
			} else if alTruthy(xaAirOptLicmStrInP(sb, xaAirOptLicmTermVars(as, nil))) {
				return alSym("bad")
			} else {
				return xaAirOptLFabsSbScan(blocks, alWrap((b + 1)), nb, blkidx, predCnt, fvar, sb, wl)
			}
		}
	}
}

// True when any instruction.
// local
func xaAirOptLFabsInstsHasP(insts []any, i int64, n int64, vn any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirOptLFabsOpsHasP(xaAirInstArgs(alVecRef(insts, i)), vn)) {
		return true
	} else {
		return xaAirOptLFabsInstsHasP(insts, alWrap((i + 1)), n, vn)
	}
}

// Finds an `f64` block parameter receiving `(var fvar)` on an edge, else nil.
// local
func xaAirOptLFabsFindFparam(bargs any, params any, fvar any) any {
	if ((bargs == nil) || (params == nil)) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(bargs)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(bargs)), fvar) &&
		alEqual(xaAirVParamType(alHead(params)), "f64")) {
		return xaAirVParamName(alHead(params))
	} else {
		return xaAirOptLFabsFindFparam(alTail(bargs), alTail(params), fvar)
	}
}

// Collects paired `(f64 . val)` block params receiving `(fvar . sb)` across `blk-ref` operands.
// local
func xaAirOptLFabsSbBrefs(args any, fvar any, sb any, blocks any, blkidx any, wl any) any {
	if (args == nil) {
		return wl
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref")) {
		tid := alGet(blkidx, xaAirVOpArg1(alHead(args)))
		tblk := func() any { if (tid == nil) { return nil }; return alVecRef(blocks, tid) }()
		bargs := xaAirVOpArg2(alHead(args))
		ps := func() any { if (tblk == nil) { return nil }; return xaAirBlkParams(tblk) }()
		pf := func() any { if (tblk == nil) { return nil }; return xaAirOptLFabsFindFparam(bargs, ps, fvar) }()
		r := func() any { if (tblk == nil) { return alSym("bad") }; return xaAirOptLFabsSbParams(bargs, ps, sb, pf, wl) }()
		if alEq(r, alSym("bad")) {
			return alSym("bad")
		} else {
			return xaAirOptLFabsSbBrefs(alTail(args), fvar, sb, blocks, blkidx, r)
		}
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(args)), sb)) {
		return alSym("bad")
	} else {
		return xaAirOptLFabsSbBrefs(alTail(args), fvar, sb, blocks, blkidx, wl)
	}
}

// Collects paired `(pf . val-param)` entries for every `val` param receiving `sb` in one edge argument list.
// local
func xaAirOptLFabsSbParams(bargs any, params any, sb any, pf any, wl any) any {
	if ((bargs == nil) || (params == nil)) {
		return wl
	} else if (alEq(xaAirVOpTag(alHead(bargs)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(bargs)), sb)) {
		if ((!(pf == nil)) && alEqual(xaAirVParamType(alHead(params)), "val")) {
			return xaAirOptLFabsSbParams(
				alTail(bargs),
				alTail(params),
				sb,
				pf,
				alCons(alCons(pf, xaAirVParamName(alHead(params))), wl),
			)
		} else {
			return alSym("bad")
		}
	} else {
		return xaAirOptLFabsSbParams(alTail(bargs), alTail(params), sb, pf, wl)
	}
}

// True when every `(fvar . sb)` pair is strictly a shadow-box phi only checked against `nil` before boxing `fvar`.
// local
func xaAirOptLFabsShadowNilP(wl any, seen any, blocks any, blkidx any, predCnt any, fuel int64) any {
	if (wl == nil) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		it := alHead(wl)
		fv := alHead(it)
		sb := alTail(it)
		sk := alCat(fv, "|", sb)
		if alHas(seen, sk) {
			return xaAirOptLFabsShadowNilP(alTail(wl), seen, blocks, blkidx, predCnt, fuel)
		} else {
			r := xaAirOptLFabsSbScan(blocks, 0, alLen(blocks), blkidx, predCnt, fv, sb, alTail(wl))
			if alEq(r, alSym("bad")) {
				return nil
			} else {
				return xaAirOptLFabsShadowNilP(r, alPut(seen, sk, true), blocks, blkidx, predCnt, alWrap((fuel - 1)))
			}
		}
	}
}

// Matches Pattern A (2-arm `x < 0 ? 0 - x : x` with `fcmp`-only uses) or Pattern B.
// local
func xaAirOptLFabsMatch(blk any, blocks any, blkidx any, valtbl any, predCnt any) any {
	term := xaAirBlkTerm(blk)
	ta := func() any { if ((!(term == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br")) { return xaAirTermArgs(term) }; return nil }()
	cvar := func() any {
		if ((xaListLen(ta) == 3) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref"))) {
			return xaAirVOpArg1(nth(0, ta))
		} else {
			return nil
		}
	}()
	insts := xaAirBlkInsts(blk)
	ci := func() any { if (cvar == nil) { return nil }; return xaAirOptLFmmDef(insts, alWrap((alLen(insts) - 1)), cvar) }()
	xz := xaAirOptLFabsMatchCmp(ci, "olt", valtbl, blocks)
	tref := func() any { if (xz == nil) { return nil }; return nth(1, ta) }()
	fref := func() any { if (xz == nil) { return nil }; return nth(2, ta) }()
	tid := func() any { if ((!(tref == nil)) && (xaAirVOpArg2(tref) == nil)) { return alGet(blkidx, xaAirVOpArg1(tref)) }; return nil }()
	tblk := func() any {
		if ((!(tid == nil)) &&
			(!(tid == xaAirBlkId(blk))) &&
			alEqual(alGet(predCnt, tid), 1) &&
			(xaAirBlkParams(alVecRef(blocks, tid)) == nil)) {
			return alVecRef(blocks, tid)
		} else {
			return nil
		}
	}()
	if (tblk == nil) {
		return nil
	} else {
		x := alHead(xz)
		z := alTail(xz)
		tins := xaAirBlkInsts(tblk)
		tni := alLen(tins)
		ttm := xaAirBlkTerm(tblk)
		tjump := ((!(ttm == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(ttm)), "jump") &&
			pairp(xaAirTermArgs(ttm)) &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(ttm))), alSym("blk-ref")))
		tjref := func() any { if alTruthy(tjump) { return alHead(xaAirTermArgs(ttm)) }; return nil }()
		nx := func() any { if (alTruthy(tjump) && (tni >= 1) && (tni <= 2)) { return xaAirOptLFabsFsubDst(alVecRef(tins, 0), x, z) }; return nil }()
		if (nx == nil) {
			return nil
		} else if ((tni == 1) && alEqual(xaAirVOpArg1(tjref), xaAirVOpArg1(fref))) {
			pos := xaAirOptLFabsDiffPos(xaAirVOpArg2(tjref), xaAirVOpArg2(fref), nx, x, 0, -1)
			jid := func() any { if (pos >= 0) { return alGet(blkidx, xaAirVOpArg1(tjref)) }; return nil }()
			jp := func() any { if (jid == nil) { return nil }; return nth(pos, xaAirBlkParams(alVecRef(blocks, jid))) }()
			if ((!(jp == nil)) &&
				alEqual(xaAirVParamType(jp), "f64") &&
				alTruthy(xaAirOptLFabsFcmpOnlyP([]any{xaAirVParamName(jp)}, map[any]any{}, blocks, blkidx, 64))) {
				return []any{alSym("a"), x, xaAirVOpArg1(tjref), xaAirVOpArg2(fref), pos}
			} else {
				return nil
			}
		} else if (xaAirVOpArg2(fref) == nil) {
			return xaAirOptLFabsMatchB(
				xaAirBlkId(blk),
				tid,
				x,
				z,
				nx,
				tins,
				tni,
				tjref,
				fref,
				blocks,
				blkidx,
				valtbl,
				predCnt,
			)
		} else {
			return nil
		}
	}
}

// True when `zblk`'s 1-inst shadow-box value `zb` is either `(h.const nil)` or a proven `+0.0` `(h.const (data ...))`.
// local
func xaAirOptLFabsZboxOkP(zblk any, zargs any) any {
	if (!(pairp(zargs) &&
		pairp(alTail(zargs)) &&
		(alTail(alTail(zargs)) == nil) &&
		alEq(xaAirVOpTag(nth(1, zargs)), alSym("var")))) {
		return nil
	} else {
		zins := xaAirBlkInsts(zblk)
		zni := alLen(zins)
		zbv := xaAirVOpArg1(nth(1, zargs))
		if (!(zni == 1)) {
			return nil
		} else {
			i0 := alVecRef(zins, 0)
			as := xaAirInstArgs(i0)
			return alAnd(
				alEqual(xaAirSroaDst1(i0), zbv),
				func() any {
					return alAnd(
						alEqual(xaAirOptLicmOpstr(xaAirInstOp(i0)), "h.const"),
						func() any {
							return alAnd(
								pairp(as),
								func() any {
									return alOr(
										alEq(xaAirVOpTag(alHead(as)), alSym("imm-nil")),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(alHead(as)), alSym("imm-data")),
												func() any {
													return xaAirVHasAttrP(xaAirInstAttrs(i0), "f64-zero")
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
}

// Matches Pattern B (`els_blk` testing `x == 0.0` -> `zero_blk` -> `J`) and checks NaN non-escape + shadow box.
// local
func xaAirOptLFabsMatchB(bid int64, tid int64, x any, z any, nx any, tins []any, tni int64, tjref any, fref any, blocks any, blkidx any, valtbl any, predCnt any) any {
	fid := alGet(blkidx, xaAirVOpArg1(fref))
	fblk := func() any {
		if ((!(fid == nil)) &&
			(!(fid == bid)) &&
			(!(fid == tid)) &&
			alEqual(alGet(predCnt, fid), 1) &&
			(xaAirBlkParams(alVecRef(blocks, fid)) == nil)) {
			return alVecRef(blocks, fid)
		} else {
			return nil
		}
	}()
	fins := func() any { if (fblk == nil) { return nil }; return xaAirBlkInsts(fblk) }()
	fni := func() any { if (fins == nil) { return 0 }; return alLen(fins) }()
	ftm := func() any { if (fblk == nil) { return nil }; return xaAirBlkTerm(fblk) }()
	fta := func() any { if ((!(ftm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(ftm)), "br")) { return xaAirTermArgs(ftm) }; return nil }()
	eqXz := func() any {
		if ((fni >= 1) &&
			(fni <= 2) &&
			(xaListLen(fta) == 3) &&
			alEq(xaAirVOpTag(nth(0, fta)), alSym("var"))) {
			return xaAirOptLFabsMatchCmp(alVecRef(fins, 0), "oeq", valtbl, blocks)
		} else {
			return nil
		}
	}()
	c2v := func() any { if (eqXz == nil) { return nil }; return xaAirSroaDst1(alVecRef(fins, 0)) }()
	zref := func() any {
		if ((!(c2v == nil)) &&
			alEqual(xaAirVOpArg1(nth(0, fta)), c2v) &&
			alEqual(alHead(eqXz), x) &&
			alEqual(alTail(eqXz), z) &&
			alEq(xaAirVOpTag(nth(1, fta)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, fta)) == nil) &&
			alEq(xaAirVOpTag(nth(2, fta)), alSym("blk-ref"))) {
			return nth(1, fta)
		} else {
			return nil
		}
	}()
	jnm := xaAirVOpArg1(tjref)
	zid := func() any { if ((!(zref == nil)) && alEqual(xaAirVOpArg1(nth(2, fta)), jnm)) { return alGet(blkidx, xaAirVOpArg1(zref)) }; return nil }()
	zblk := func() any {
		if ((!(zid == nil)) &&
			(!(zid == bid)) &&
			(!(zid == tid)) &&
			(!(zid == fid)) &&
			alEqual(alGet(predCnt, zid), 1) &&
			(xaAirBlkParams(alVecRef(blocks, zid)) == nil)) {
			return alVecRef(blocks, zid)
		} else {
			return nil
		}
	}()
	ztm := func() any { if (zblk == nil) { return nil }; return xaAirBlkTerm(zblk) }()
	zjref := func() any {
		if ((!(ztm == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(ztm)), "jump") &&
			pairp(xaAirTermArgs(ztm)) &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(ztm))), alSym("blk-ref"))) {
			return alHead(xaAirTermArgs(ztm))
		} else {
			return nil
		}
	}()
	jid := func() any { if ((!(zjref == nil)) && alEqual(xaAirVOpArg1(zjref), jnm)) { return alGet(blkidx, jnm) }; return nil }()
	jps := func() any { if (jid == nil) { return nil }; return xaAirBlkParams(alVecRef(blocks, jid)) }()
	if (jps == nil) {
		return nil
	} else if ((tni == 1) &&
		(fni == 1) &&
		(alLen(xaAirBlkInsts(zblk)) == 0) &&
		(xaListLen(jps) == 1) &&
		alEqual(xaAirVParamType(alHead(jps)), "f64") &&
		alEqual(xaAirVOpArg2(tjref), []any{[]any{alSym("var"), nx}}) &&
		alEqual(xaAirVOpArg2(nth(2, fta)), []any{[]any{alSym("var"), x}}) &&
		alEqual(xaAirVOpArg2(zjref), []any{[]any{alSym("var"), z}}) &&
		alTruthy(xaAirOptLFabsNoNanBlksP(blocks, 0, alLen(blocks), xaAirVParamName(alHead(jps))))) {
		return []any{alSym("b1"), x, jnm, nil, 0}
	} else if ((tni == 2) &&
		(fni == 2) &&
		(alLen(xaAirBlkInsts(zblk)) == 1) &&
		(xaListLen(jps) == 2) &&
		alEqual(xaAirVParamType(nth(0, jps)), "f64") &&
		alEqual(xaAirVParamType(nth(1, jps)), "val") &&
		alTruthy(func() any {
			tn := xaAirOptLFabsNilDst(alVecRef(tins, 1))
			fn := xaAirOptLFabsNilDst(alVecRef(fins, 1))
			return alAnd(
				(!(tn == nil)),
				func() any {
					return alAnd(
						(!(fn == nil)),
						func() any {
							return alAnd(
								alEqual(xaAirVOpArg2(tjref), []any{[]any{alSym("var"), nx}, []any{alSym("var"), tn}}),
								func() any {
									return alAnd(
										alEqual(xaAirVOpArg2(nth(2, fta)), []any{[]any{alSym("var"), x}, []any{alSym("var"), fn}}),
										func() any {
											return alAnd(
												pairp(xaAirVOpArg2(zjref)),
												func() any {
													return alAnd(
														alEqual(alHead(xaAirVOpArg2(zjref)), []any{alSym("var"), z}),
														func() any {
															return xaAirOptLFabsZboxOkP(zblk, xaAirVOpArg2(zjref))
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
		}()) &&
		alTruthy(xaAirOptLFabsNoNanBlksP(blocks, 0, alLen(blocks), xaAirVParamName(nth(0, jps)))) &&
		alTruthy(xaAirOptLFabsShadowNilP(
			[]any{alCons(xaAirVParamName(nth(0, jps)), xaAirVParamName(nth(1, jps)))},
			map[any]any{},
			blocks,
			blkidx,
			predCnt,
			64,
		))) {
		return []any{alSym("b2"), x, jnm, nil, 0}
	} else {
		return nil
	}
}

// Emits branchless sign-bit clear (`l.bitcast i64`, `l.and 0x7fffffffffffffff`, `l.bitcast f64`) on block `blk`.
// local
func xaAirOptLFabsRewrite(blk any, m any, valtbl any, taken any) any {
	kind := nth(0, m)
	x := nth(1, m)
	jnm := nth(2, m)
	vi := xaAirOptLicmFresh("fa_i", "_", 0, valtbl, taken)
	t1 := alPut(taken, vi, true)
	va := xaAirOptLicmFresh("fa_a", "_", 0, valtbl, t1)
	t2 := alPut(t1, va, true)
	vr := xaAirOptLicmFresh("fa_r", "_", 0, valtbl, t2)
	t3 := alPut(t2, vr, true)
	vn := func() any { if alEq(kind, alSym("b2")) { return xaAirOptLicmFresh("fa_n", "_", 0, valtbl, t3) }; return nil }()
	t4 := func() any { if (vn == nil) { return t3 }; return alPut(t3, vn, true) }()
	i1 := xaAirMkInst(
		[]any{[]any{vi, "i64"}},
		"l.bitcast",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), x}},
		nil,
		nil,
		nil,
	)
	i2 := xaAirMkInst(
		[]any{[]any{va, "i64"}},
		"l.and",
		[]any{[]any{alSym("var"), vi}, []any{alSym("imm-i"), 9223372036854775807}},
		nil,
		nil,
		nil,
	)
	i3 := xaAirMkInst(
		[]any{[]any{vr, "f64"}},
		"l.bitcast",
		[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), va}},
		nil,
		nil,
		nil,
	)
	added := func() any {
		if (vn == nil) {
			return []any{i1, i2, i3}
		} else {
			return []any{
				i1,
				i2,
				i3,
				xaAirMkInst([]any{[]any{vn, "val"}}, "h.const", []any{[]any{alSym("imm-nil")}}, nil, nil, nil),
			}
		}
	}()
	jargs := func() any {
		if alEq(kind, alSym("a")) {
			return xaAirOptLFabsSetNth(nth(3, m), nth(4, m), []any{alSym("var"), vr}, 0, nil)
		} else if alEq(kind, alSym("b1")) {
			return []any{[]any{alSym("var"), vr}}
		} else {
			return []any{[]any{alSym("var"), vr}, []any{alSym("var"), vn}}
		}
	}()
	insts := xaAirBlkInsts(blk)
	nblk := xaAirMkBlk(
		xaAirBlkId(blk),
		xaAirBlkName(blk),
		xaAirBlkParams(blk),
		xaAirOptLicmVecAppend(insts, 0, alLen(insts), added, nil),
		xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jnm, jargs}}, nil, nil),
		xaAirBlkAttrs(blk),
	)
	return alCons(nblk, t4)
}

// Scans blocks `b..nb-1` rewriting every verified branchless `f64-abs` diamond.
// local
func xaAirOptLFabsScan(blocks []any, b int64, nb int64, blkidx any, valtbl any, predCnt any, taken any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		m := xaAirOptLFabsMatch(blk, blocks, blkidx, valtbl, predCnt)
		if (m == nil) {
			return xaAirOptLFabsScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				valtbl,
				predCnt,
				taken,
				alCons(blk, acc),
				chg,
			)
		} else {
			rw := xaAirOptLFabsRewrite(blk, m, valtbl, taken)
			return xaAirOptLFabsScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				valtbl,
				predCnt,
				alTail(rw),
				alCons(alHead(rw), acc),
				true,
			)
		}
	}
}

// Counts incoming CFG edges per block id across.
// local
// !unique: pm: !map, -> !map
func xaAirOptLFabsCountPreds(blocks []any, b int64, nb int64, blkidx any, pm map[any]any) map[any]any {
	if (b >= nb) {
		return pm
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirOptLFabsCountPreds(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (tm == nil) { return pm }; return xaAirOptLDpCountOps(xaAirTermArgs(tm), blkidx, pm) }(),
		)
	}
}

// `-O2` branchless `f64-abs` lowering.
func xaAirOptLFabsFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 3) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0, nb, nil), blocks)) ||
		(!(alTruthy(xaAirOptLFabsHasFcmpP(blocks, 0, nb))))) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		pc := xaAirOptLFabsCountPreds(blocks, 0, nb, blkidx, map[any]any{})
		r := xaAirOptLFabsScan(blocks, 0, nb, blkidx, valtbl, pc, map[any]any{}, nil, nil)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFn(fn, alHead(r))))
		}
	}
}

// Matches a 2-instruction upper-bound check block.
// local
func xaAirOptLUbndMatchB2(blk any) any {
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	if (!((xaAirBlkParams(blk) == nil) &&
		(alLen(insts) == 2) &&
		(!(tm == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))) {
		return nil
	} else {
		i0 := alVecRef(insts, 0)
		i1 := alVecRef(insts, 1)
		ik := xaAirSroaDst1(i0)
		c2 := xaAirSroaDst1(i1)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		ta := xaAirTermArgs(tm)
		if (!((!(ik == nil)) &&
			(!(c2 == nil)) &&
			(xaAirInstAttrs(i0) == nil) &&
			(xaAirInstAttrs(i1) == nil) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.add") &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.ult") &&
			(xaListLen(a0) == 2) &&
			(xaListLen(a1) == 2) &&
			(xaListLen(ta) == 3) &&
			alEqual(nth(0, ta), []any{alSym("var"), c2}) &&
			alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")) &&
			alEqual(nth(0, a1), []any{alSym("var"), ik}) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("var")))) {
			return nil
		} else {
			p0 := nth(0, a0)
			p1 := nth(1, a0)
			ivk := func() any {
				if (alEq(xaAirVOpTag(p0), alSym("var")) && alEq(xaAirVOpTag(p1), alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(p0), xaAirVOpArg1(p1))
				} else if (alEq(xaAirVOpTag(p0), alSym("imm-i")) && alEq(xaAirVOpTag(p1), alSym("var"))) {
					return alCons(xaAirVOpArg1(p1), xaAirVOpArg1(p0))
				} else {
					return nil
				}
			}()
			if ((!(ivk == nil)) &&
				numberp(alTail(ivk)) &&
				(!f64p(alTail(ivk))) &&
				alTruthy(xaAirLFixnumFits(alTail(ivk))) &&
				(alTail(ivk) >= 1) &&
				(alTail(ivk) <= 64)) {
				return []any{alHead(ivk), alTail(ivk), xaAirVOpArg1(nth(1, a1)), ik, c2, nth(1, ta), nth(2, ta)}
			} else {
				return nil
			}
		}
	}
}

// Fast scan: true when any block.
// local
func xaAirOptLUbndHasCandP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else if (!(xaAirOptLUbndMatchB2(alVecRef(blocks, b)) == nil)) {
		return true
	} else {
		return xaAirOptLUbndHasCandP(blocks, alWrap((b + 1)), nb)
	}
}

// Runs the KB abstract walk on `fn` and returns its `av-m` map (`var -> (src s m lo hi)`).
// local
func xaAirOptLRunKbAv(blocks any, blkidx any, valtbl any) any {
	rr := xaAirOptBlksRpoOpt(blocks, blkidx, nil)
	rpo := alHead(rr)
	rn := alTail(rr)
	backM := xaAirOptKbBack(rpo, blocks, rn, blkidx, map[any]any{})
	wr := xaAirOptKbWalk(
		rpo,
		blocks,
		blkidx,
		rn,
		valtbl,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		backM,
		map[any]any{},
		nil,
	)
	return alHead(wr)
}

// Returns a proven non-negative upper bound `<= max-hi` from KB abstract value `(src s m lo hi)`, using.
// local
func xaAirOptLKbNonnegHi(av any, maxHi any) any {
	if (av == nil) {
		return nil
	} else {
		m := nth(2, av)
		lo0 := nth(3, av)
		hi0 := nth(4, av)
		mOk := (numberp(m) && (!f64p(m)) && (m >= 0))
		loOk := (numberp(lo0) && (!f64p(lo0)))
		hiOk := (numberp(hi0) && (!f64p(hi0)))
		lo := func() any {
			if (alTruthy(loOk) && (lo0 >= 0)) {
				return lo0
			} else if alTruthy(mOk) {
				return 0
			} else {
				return nil
			}
		}()
		hi := func() any {
			if (alTruthy(hiOk) && alTruthy(mOk)) {
				if (hi0 < m) {
					return hi0
				} else {
					return m
				}
			} else if alTruthy(hiOk) {
				return hi0
			} else if alTruthy(mOk) {
				return m
			} else {
				return nil
			}
		}()
		if ((!(lo == nil)) && (!(hi == nil)) && (lo >= 0) && (hi >= lo) && (hi <= maxHi)) {
			return hi
		} else {
			return nil
		}
	}
}

// Scans blocks `b..nb-1` fusing redundant `br (l.ult idx slen) B2 Trap` + `B2: br (l.ult (idx+K) slen) B_load Trap`.
// local
func xaAirOptLUbndScan(blocks []any, b int64, nb int64, blkidx any, valtbl any, predCnt any, avM any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if ((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		b2id := func() any {
			if ((xaListLen(ta) == 3) &&
				alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(1, ta)) == nil) &&
				alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref"))) {
				return alGet(blkidx, xaAirVOpArg1(nth(1, ta)))
			} else {
				return nil
			}
		}()
		b2 := func() any { if ((!(b2id == nil)) && (!(b2id == b)) && alEqual(alGet(predCnt, b2id), 1)) { return alVecRef(blocks, b2id) }; return nil }()
		m2 := func() any { if (b2 == nil) { return nil }; return xaAirOptLUbndMatchB2(b2) }()
		insts := xaAirBlkInsts(blk)
		c1i := func() any { if (m2 == nil) { return nil }; return xaAirOptLFmmDefInst(xaAirVOpArg1(nth(0, ta)), blocks, valtbl) }()
		ok := ((!(m2 == nil)) &&
			(!(c1i == nil)) &&
			(xaAirInstAttrs(c1i) == nil) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(c1i)), "l.ult") &&
			alEqual(xaAirInstArgs(c1i), []any{[]any{alSym("var"), nth(0, m2)}, []any{alSym("var"), nth(2, m2)}}) &&
			alEqual(nth(6, m2), nth(2, ta)) &&
			(!(xaAirOptLKbNonnegHi(alGet(avM, nth(0, m2)), 4611686018427387903) == nil)) &&
			(!(alTruthy(xaAirOptLUbndUsedOutsideP(blocks, 0, nb, b2id, nth(3, m2), nth(4, m2))))))
		if (!alTruthy(ok)) {
			return xaAirOptLUbndScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				valtbl,
				predCnt,
				avM,
				alCons(blk, acc),
				chg,
			)
		} else {
			b2i := xaAirBlkInsts(b2)
			nblk := xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirOptLicmVecAppend(insts, 0, alLen(insts), []any{alVecRef(b2i, 0), alVecRef(b2i, 1)}, nil),
				xaAirBlkTerm(b2),
				xaAirBlkAttrs(blk),
			)
			return xaAirOptLUbndScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				valtbl,
				predCnt,
				avM,
				alCons(nblk, acc),
				true,
			)
		}
	}
}

// True when either `v1` or `v2` (defined in block `skip-b`) is referenced in any other block.
// local
func xaAirOptLUbndUsedOutsideP(blocks []any, b int64, nb int64, skipB int64, v1 any, v2 any) any {
	if (b >= nb) {
		return nil
	} else if (b == skipB) {
		return xaAirOptLUbndUsedOutsideP(blocks, alWrap((b + 1)), nb, skipB, v1, v2)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		tm := xaAirBlkTerm(blk)
		tvs := func() any { if (tm == nil) { return nil }; return xaAirOptLicmTermVars(xaAirTermArgs(tm), nil) }()
		if (alTruthy(xaAirOptLFabsInstsHasP(insts, 0, ni, v1)) ||
			alTruthy(xaAirOptLFabsInstsHasP(insts, 0, ni, v2)) ||
			alTruthy(xaAirOptLicmStrInP(v1, tvs)) ||
			alTruthy(xaAirOptLicmStrInP(v2, tvs))) {
			return true
		} else {
			return xaAirOptLUbndUsedOutsideP(blocks, alWrap((b + 1)), nb, skipB, v1, v2)
		}
	}
}

// `-O2` KnownBits double-bounds-check fusion.
func xaAirOptLUbndFuseFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 3) ||
		(nb > 1500) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0, nb, nil), blocks)) ||
		(!(alTruthy(xaAirOptLUbndHasCandP(blocks, 0, nb))))) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		avM := xaAirOptLRunKbAv(blocks, blkidx, valtbl)
		pc := xaAirOptLFabsCountPreds(blocks, 0, nb, blkidx, map[any]any{})
		r := xaAirOptLUbndScan(blocks, 0, nb, blkidx, valtbl, pc, avM, nil, nil)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFn(fn, alHead(r))))
		}
	}
}

// True when variable `v` is loop-invariant for header `h`.
// local
func xaAirOptLLutInvVarP(v any, h int64, body any, largs any, fx any) any {
	db := xaAirOptLoopDblk(v, fx)
	if (db == nil) {
		return nil
	} else if (!(alHas(body, db))) {
		return true
	} else if (db == h) {
		pi := xaAirOptBwPidx(xaAirBlkParams(alVecRef(alVecRef(fx, 0), h)), v, 0)
		return alAnd(
			(!(pi == nil)),
			func() any {
				return alAnd(pairp(largs), func() any { return xaAirOptLicmAllPassP(largs, pi, v) })
			},
		)
	} else {
		return nil
	}
}

// Matches `len-op` as a direct `l.load` of an immutable string (`'str6`) or packed-vector (`'pvec3`) length word.
// local
func xaAirOptLLutLoadSpec(lenOp any, h int64, body any, largs any, fx any) any {
	if (!(alEq(xaAirVOpTag(lenOp), alSym("var")))) {
		return nil
	} else {
		valtbl := alVecRef(fx, 2)
		ins := xaAirOptLoopDef(xaAirVOpArg1(lenOp), fx)
		op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
		as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		if (alEqual(op, "l.load") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i"))) {
			v := xaAirVOpArg1(nth(1, as))
			off := xaAirVOpArg1(nth(2, as))
			fs := xaAirVValFacts(v, valtbl)
			if (!(alTruthy(xaAirOptLLutInvVarP(v, h, body, largs, fx)))) {
				return nil
			} else if (alEqual(off, 6) && alTruthy(xaAirOptLicmStrKindP(fs))) {
				return alCons(v, alSym("str6"))
			} else if (alEqual(off, 3) && alTruthy(xaAirOptLicmPvecKindP(fs))) {
				return alCons(v, alSym("pvec3"))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Matches `len-op` as an immutable length word of a loop-invariant string (`'str6`), packed vec (`'pvec3`).
// local
func xaAirOptLLutLenSpec(lenOp any, h int64, body any, largs any, fx any) any {
	direct := xaAirOptLLutLoadSpec(lenOp, h, body, largs, fx)
	if (!(direct == nil)) {
		return direct
	} else if (!(alEq(xaAirVOpTag(lenOp), alSym("var")))) {
		return nil
	} else {
		ins := xaAirOptLoopDef(xaAirVOpArg1(lenOp), fx)
		op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
		as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		if (alEqual(op, "l.shl") && (xaListLen(as) == 2) && alEqual(nth(1, as), []any{alSym("imm-i"), 3})) {
			sub := xaAirOptLLutLoadSpec(nth(0, as), h, body, largs, fx)
			if ((!(sub == nil)) && alEq(alTail(sub), alSym("pvec3"))) {
				return alCons(alHead(sub), alSym("pvec3s"))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Computes KnownBits upper bound `hi >= 0` for index operand `idx-op` (including `(l.add X K)` over KB-bounded `X`).
// local
func xaAirOptLLutIdxHi(idxOp any, avM any, fx any, maxHi int64) any {
	if (!(alEq(xaAirVOpTag(idxOp), alSym("var")))) {
		return nil
	} else {
		vn := xaAirVOpArg1(idxOp)
		h0 := xaAirOptLKbNonnegHi(alGet(avM, vn), maxHi)
		if (!(h0 == nil)) {
			return h0
		} else {
			ins := xaAirOptLoopDef(vn, fx)
			op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
			as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
			if (alEqual(op, "l.add") && (xaListLen(as) == 2)) {
				p0 := nth(0, as)
				p1 := nth(1, as)
				vk := func() any {
					if (alEq(xaAirVOpTag(p0), alSym("var")) && alEq(xaAirVOpTag(p1), alSym("imm-i"))) {
						return alCons(xaAirVOpArg1(p0), xaAirVOpArg1(p1))
					} else if (alEq(xaAirVOpTag(p0), alSym("imm-i")) && alEq(xaAirVOpTag(p1), alSym("var"))) {
						return alCons(xaAirVOpArg1(p1), xaAirVOpArg1(p0))
					} else {
						return nil
					}
				}()
				hx := func() any {
					if ((!(vk == nil)) &&
						numberp(alTail(vk)) &&
						(!f64p(alTail(vk))) &&
						alTruthy(xaAirLFixnumFits(alTail(vk))) &&
						(alTail(vk) >= 0) &&
						(alTail(vk) <= 65536)) {
						return xaAirOptLKbNonnegHi(alGet(avM, alHead(vk)), maxHi)
					} else {
						return nil
					}
				}()
				if ((!(hx == nil)) && ((hx + alTail(vk)) <= maxHi)) {
					return (hx + alTail(vk))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Collects KnownBits-bounded LUT bounds-check blocks in `bids` grouped by `container|form -> (v form umax bids)`.
// local
func xaAirOptLLutCollect(bids any, h int64, body any, largs any, fx any, avM any, grp any) any {
	if (bids == nil) {
		return grp
	} else {
		b := alHead(bids)
		blk := alVecRef(alVecRef(fx, 0), b)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if ((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		ci := func() any {
			if ((xaListLen(ta) == 3) &&
				alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")) &&
				(!(alEqual(xaAirVOpArg1(nth(1, ta)), xaAirVOpArg1(nth(2, ta)))))) {
				return xaAirOptLoopDef(xaAirVOpArg1(nth(0, ta)), fx)
			} else {
				return nil
			}
		}()
		cas := func() any {
			if ((!(ci == nil)) &&
				(xaAirInstAttrs(ci) == nil) &&
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(ci)), "l.ult")) {
				return xaAirInstArgs(ci)
			} else {
				return nil
			}
		}()
		ls := func() any { if (xaListLen(cas) == 2) { return xaAirOptLLutLenSpec(nth(1, cas), h, body, largs, fx) }; return nil }()
		hi := func() any {
			if (ls == nil) {
				return nil
			} else {
				return xaAirOptLLutIdxHi(
					nth(0, cas),
					avM,
					fx,
					func() any { if alEq(alTail(ls), alSym("pvec3s")) { return 8388608 }; return 1048576 }(),
				)
			}
		}()
		if (hi == nil) {
			return xaAirOptLLutCollect(alTail(bids), h, body, largs, fx, avM, grp)
		} else {
			gk := alCat(alHead(ls), "|", alStr(alTail(ls)))
			old := alGet(grp, gk)
			ne := func() any {
				if (old == nil) {
					return []any{alHead(ls), alTail(ls), hi, []any{b}}
				} else {
					return []any{
						alHead(ls),
						alTail(ls),
						func() any { if (hi > nth(2, old)) { return hi }; return nth(2, old) }(),
						alCons(b, nth(3, old)),
					}
				}
			}()
			return xaAirOptLLutCollect(alTail(bids), h, body, largs, fx, avM, alPut(grp, gk, ne))
		}
	}
}

// Versions one natural loop header `h` for KnownBits-bounded LUT bounds checks, returning `new-fn` or nil.
// local
func xaAirOptLLutTryHdr(h any, fn any, fx any, avM any) any {
	blocks := alVecRef(fx, 0)
	predsM := alVecRef(fx, 3)
	latches := alGet(alVecRef(fx, 6), h)
	body := xaAirOptLicmBodyWl(latches, alPut(map[any]any{}, h, true), predsM, alVecRef(fx, 7))
	bids := xaAirOptLicmBodyOrder(alVecRef(fx, 4), body, nil)
	outs := xaAirOptLicmOutsidePreds(alGet(predsM, h), body, nil)
	hname := xaAirBlkName(alVecRef(blocks, h))
	pre := func() any { if (pairp(outs) && (alTail(outs) == nil)) { return alHead(outs) }; return nil }()
	if ((pre == nil) || (xaListLen(bids) > 160) || (stringFind(hname, "_lut", 0) >= 0)) {
		return nil
	} else {
		lp := []any{h, body, bids, alHead(latches), pre, hname, nil, nil}
		rg := xaAirOptLoopRegion(lp, fx)
		defs := xaAirOptLoopDefs(alTail(rg), blocks, map[any]any{})
		outUs := mapKeys(xaAirOptLoopOutUses(blocks, 0, alLen(blocks), alHead(rg), defs, map[any]any{}))
		if (!(outUs == nil)) {
			return nil
		} else {
			largs := xaAirOptLicmEdgeArgs(latches, blocks, hname, nil)
			grp := xaAirOptLLutCollect(bids, h, body, largs, fx, avM, map[any]any{})
			gs := xaAirOptLLutPickGroups(mapKeys(grp), grp, nil, 0, 0)
			if (gs == nil) {
				return nil
			} else {
				ckBids := xaAirOptLLutAllBids(gs, nil)
				dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
				am := alVecRef(dk, 2)
				ms0 := xaAirOptLoopMs(alVecRef(dk, 3))
				ok := xaAirOptLLutEmitConds(gs, am, ms0, nil, fx)
				cl := xaAirOptLoopClone(
					xaAirOptLoopCurBlks(alTail(rg), map[any]any{}, blocks, nil),
					fx,
					"_lut",
					alVecRef(alTail(ok), 1),
				)
				bmap := alVecRef(cl, 1)
				cblks := xaAirOptLoopForce(alVecRef(cl, 0), ckBids, blocks, bmap, 1)
				fh := alGet(bmap, hname)
				dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
				dterm := xaAirMkTerm(
					"br",
					[]any{alHead(ok), []any{alSym("blk-ref"), fh, dps}, []any{alSym("blk-ref"), hname, dps}},
					nil,
					nil,
				)
				dblk := xaAirOptLoopDispBlk(dk, alTail(ok), dterm)
				nfn := xaAirOptLoopAssemble(fn, fx, lp, map[any]any{}, alCons(dblk, cblks), alVecRef(dk, 0))
				if alTruthy(xaAirOptLoopFnOkP(nfn)) {
					return nfn
				} else {
					return nil
				}
			}
		}
	}
}

// Walks loop headers trying LUT versioning; canonicalizes an entry header (block 0) on demand.
// local
func xaAirOptLLutLoopHdrs(hdrs any, fn any, fx any, avM any) any {
	if (hdrs == nil) {
		return nil
	} else {
		h := alHead(hdrs)
		if (h == 0) {
			fn1 := xaAirOptLoopCanonEntry(fn, fx)
			fx1 := xaAirOptLoopFcx(fn1)
			if (fx1 == nil) {
				return nil
			} else {
				av1 := xaAirOptLRunKbAv(alVecRef(fx1, 0), alVecRef(fx1, 1), alVecRef(fx1, 2))
				r := xaAirOptLLutTryHdr(1, fn1, fx1, av1)
				if (!(r == nil)) {
					return r
				} else {
					return xaAirOptLLutLoopHdrs(alTail(hdrs), fn, fx, avM)
				}
			}
		} else {
			r := xaAirOptLLutTryHdr(h, fn, fx, avM)
			if (!(r == nil)) {
				return r
			} else {
				return xaAirOptLLutLoopHdrs(alTail(hdrs), fn, fx, avM)
			}
		}
	}
}

// `-O2` KnownBits-bounded LUT loop versioning.
func xaAirOptLLutBceFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	if ((nb < 3) ||
		(nb > 250) ||
		(blkidx == nil) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(!(alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, nb, blkidx)))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0, nb, nil), blocks)) ||
		(!(alTruthy(xaAirOptBwHasChecksP(blocks, 0, 3))))) {
		return fn
	} else {
		fx := xaAirOptLoopFcx(fn)
		if (fx == nil) {
			return fn
		} else {
			avM := xaAirOptLRunKbAv(alVecRef(fx, 0), alVecRef(fx, 1), alVecRef(fx, 2))
			hdrs := xaAirOptLicmHeaders(alVecRef(fx, 4), alVecRef(fx, 6), nil)
			r := xaAirOptLLutLoopHdrs(hdrs, fn, fx, avM)
			if (r == nil) {
				return fn
			} else {
				return xaAirOptLFnCore(r)
			}
		}
	}
}

// Pre-loop `-O2` AIR-L passes (branchless `f64-abs`, KB double-bounds-check fusion, KB LUT loop versioning).
func xaAirOptLO2Pre(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirOptLLutBceFn(xaAirOptLUbndFuseFn(xaAirOptLFabsFn(fn)))
	}
}

// Post-loop `-O2` AIR-L passes (shift-through-bitwise factoring, 2-result `*.ovf` CSE, `l.loadx`/`l.storex` disp fold).
func xaAirOptLO2Post(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirOptLDemandedMaskFn(xaAirOptLIdxDispFn(xaAirOptLOvfCseFn(xaAirOptLShlFactorFn(xaAirOptLNormIdxFn(fn)))))
	}
}

// Extracts a single verified scalar/container fact ("fix" or (kind K)) from a `ret` operand, else nil.
// local
func xaAirOptHMvOpFact(opnd any, valtbl any) any {
	tag := xaAirVOpTag(opnd)
	if alEq(tag, alSym("imm-i")) {
		v := xaAirVOpArg1(opnd)
		if (numberp(v) && (!f64p(v)) && alTruthy(xaAirLFixnumFits(v))) {
			return "fix"
		} else {
			return nil
		}
	} else if (alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-t"))) {
		return []any{"kind", "symbol"}
	} else if alEq(tag, alSym("var")) {
		return xaAirOptHMvPickFact(xaAirVValFacts(xaAirVOpArg1(opnd), valtbl))
	} else {
		return nil
	}
}

// Picks "fix" or a concrete container `(kind K)` from a verified AIR fact list, else nil.
// local
func xaAirOptHMvPickFact(fl any) any {
	if (fl == nil) {
		return nil
	} else if alEqual(alHead(fl), "fix") {
		return "fix"
	} else if (pairp(alHead(fl)) &&
		alEqual(alHead(alHead(fl)), "kind") &&
		pairp(alTail(alHead(fl))) &&
		alTruthy(xaAirOptLicmStrInP(
			nth(1, alHead(fl)),
			[]any{
				"string",
				"map",
				"vec",
				"f64-vec",
				"i64-vec",
				"i32-vec",
				"f32-vec",
				"u8-vec",
				"strbuf",
				"pair",
				"symbol",
			},
		))) {
		return alHead(fl)
	} else {
		return xaAirOptHMvPickFact(alTail(fl))
	}
}

// Lattice meet of two slot facts ('top = seed, nil = unknown, else exact fact match).
// local
func xaAirOptHMvMeet1(a any, b any) any {
	if alEq(a, alSym("top")) {
		return b
	} else if alEq(b, alSym("top")) {
		return a
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else if alEqual(a, b) {
		return a
	} else {
		return nil
	}
}

// Elementwise meet of two equal-length slot fact lists.
// local
func xaAirOptHMvMeet(xs any, ys any, acc any) any {
	if ((xs == nil) || (ys == nil)) {
		return reverse(acc)
	} else {
		return xaAirOptHMvMeet(alTail(xs), alTail(ys), alCons(xaAirOptHMvMeet1(alHead(xs), alHead(ys)), acc))
	}
}

// Extracts per-slot facts for a `ret` operand list of length `nrets`.
// local
func xaAirOptHMvRetArgs(args any, valtbl any, i int64, nrets int64, acc any) any {
	if (i >= nrets) {
		return reverse(acc)
	} else {
		a := func() any { if (i < xaListLen(args)) { return nth(i, args) }; return nil }()
		return xaAirOptHMvRetArgs(
			args,
			valtbl,
			alWrap((i + 1)),
			nrets,
			alCons(func() any { if (a == nil) { return nil }; return xaAirOptHMvOpFact(a, valtbl) }(), acc),
		)
	}
}

// Per-slot facts for one returning terminator (`ret` or direct `tailcall`/`tailcall.u`), else nil.
// local
func xaAirOptHMvTermFacts(term any, valtbl any, fm any, nrets int64) any {
	op := alStr(xaAirTermOp(term))
	args := xaAirTermArgs(term)
	if alEqual(op, "ret") {
		return xaAirOptHMvRetArgs(args, valtbl, 0, nrets, nil)
	} else if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
		cn := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		entry := func() any { if (cn == nil) { return nil }; return alGet(fm, cn) }()
		if ((!(entry == nil)) && (xaListLen(entry) == nrets)) {
			return entry
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Visits blocks `b..nb-1` of one function meeting per-slot facts across returning exits (`trap` never returns).
// local
func xaAirOptHMvVisitBlks(blocks []any, b int64, nb int64, valtbl any, fm any, nrets int64, acc any) any {
	if (b >= nb) {
		if (acc == nil) {
			return xaAirOptHMkbs(nrets, nil, nil)
		} else {
			return acc
		}
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		op := func() any { if (term == nil) { return nil }; return alStr(xaAirTermOp(term)) }()
		if ((op == nil) ||
			alEqual(op, "jump") ||
			alEqual(op, "br") ||
			alEqual(op, "switch") ||
			alEqual(op, "trap")) {
			return xaAirOptHMvVisitBlks(blocks, alWrap((b + 1)), nb, valtbl, fm, nrets, acc)
		} else if (alEqual(op, "ret") || alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
			this := xaAirOptHMvTermFacts(term, valtbl, fm, nrets)
			this2 := func() any { if (this == nil) { return xaAirOptHMkbs(nrets, nil, nil) }; return this }()
			nacc := func() any { if (acc == nil) { return this2 }; return xaAirOptHMvMeet(acc, this2, nil) }()
			return xaAirOptHMvVisitBlks(blocks, alWrap((b + 1)), nb, valtbl, fm, nrets, nacc)
		} else {
			return xaAirOptHMkbs(nrets, nil, nil)
		}
	}
}

// Seeds GFP map with `'top` per slot for every local multi-value function lacking `dynamic-ret`.
// local
// !unique: acc: !map, -> !map
func xaAirOptHMvInit(funcs any, acc map[any]any) map[any]any {
	if (funcs == nil) {
		return acc
	} else {
		fn := alHead(funcs)
		nrets := xaListLen(xaAirFnRets(fn))
		return xaAirOptHMvInit(
			alTail(funcs),
			func() any { if ((nrets >= 2) && (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "dynamic-ret"))))) { return alPut(acc, xaAirFnName(fn), xaAirOptHMkbs(nrets, alSym("top"), nil)) }; return acc }(),
		)
	}
}

// One GFP iteration over multi-value functions `funcs`.
// local
// !unique: acc: !map
func xaAirOptHMvIter(funcs any, acc map[any]any, chg any, prev any) any {
	if (funcs == nil) {
		return alCons(acc, chg)
	} else {
		fn := alHead(funcs)
		name := xaAirFnName(fn)
		nrets := xaListLen(xaAirFnRets(fn))
		if (!(alHas(prev, name))) {
			return xaAirOptHMvIter(alTail(funcs), acc, chg, prev)
		} else {
			blks := xaAirFnBlocks(fn)
			bs := xaAirOptHMvVisitBlks(blks, 0, alLen(blks), xaAirFnValtbl(fn), prev, nrets, nil)
			return xaAirOptHMvIter(
				alTail(funcs),
				alPut(acc, name, bs),
				alOr(chg, func() any { return (!(alEqual(alGet(prev, name), bs))) }),
				prev,
			)
		}
	}
}

// Replaces any unconverged `'top` slot with nil and reports whether any slot holds a concrete fact.
// local
func xaAirOptHMvCleanSlots(xs any, acc any, any_2 any) any {
	if (xs == nil) {
		if alTruthy(any_2) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		v := func() any { if alEq(alHead(xs), alSym("top")) { return nil }; return alHead(xs) }()
		return xaAirOptHMvCleanSlots(
			alTail(xs),
			alCons(v, acc),
			alOr(any_2, func() any { return (!(v == nil)) }),
		)
	}
}

// Filters converged GFP map `m` to entries with at least one proven slot fact.
// local
// !unique: acc: !map, -> !map
func xaAirOptHMvPrune(ks any, m any, acc map[any]any) map[any]any {
	if (ks == nil) {
		return acc
	} else {
		cs := xaAirOptHMvCleanSlots(alGet(m, alHead(ks)), nil, nil)
		return xaAirOptHMvPrune(
			alTail(ks),
			m,
			func() any { if (cs == nil) { return acc }; return alPut(acc, alHead(ks), cs) }(),
		)
	}
}

// Bounded GFP (<=8 sweeps) computing verified per-slot return facts for local multi-value functions.
// local
func xaAirOptHMvFp(funcs any, prev any, iter int64) any {
	if (iter >= 8) {
		return nil
	} else {
		r := xaAirOptHMvIter(funcs, map[any]any{}, nil, prev)
		if (!alTruthy(alTail(r))) {
			p := xaAirOptHMvPrune(mapKeys(alHead(r)), alHead(r), map[any]any{})
			if (alLen(p) > 0) {
				return p
			} else {
				return nil
			}
		} else {
			return xaAirOptHMvFp(funcs, alHead(r), alWrap((iter + 1)))
		}
	}
}

// Attaches `-O2` multi-value return-slot facts onto `literals` under key `'mv-fix-m` when `loop-opt` fns exist.
func xaAirOptHMvAttachLiterals(literals any, funcs any) any {
	if (!alTruthy(xaAirOptParAnyLoopOptP(funcs))) {
		return literals
	} else {
		init := xaAirOptHMvInit(funcs, map[any]any{})
		if (alLen(init) == 0) {
			return literals
		} else {
			mvM := xaAirOptHMvFp(funcs, init, 0)
			if (mvM == nil) {
				return literals
			} else {
				return alPut(func() any { if (literals == nil) { return map[any]any{} }; return literals }(), alSym("mv-fix-m"), mvM)
			}
		}
	}
}

// True when `insts[i..n)` contains a direct multi-value `call` targeting a callee in `mv-m`.
// local
func xaAirOptHMvInstsHasCallP(insts []any, i int64, n int64, mvM any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		if (alEqual(opstr, "call") &&
			pairp(dsts) &&
			pairp(alTail(dsts)) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "ret-guard")))) &&
			alHas(mvM, alStr(xaAirVOpArg1(alHead(args))))) {
			return true
		} else {
			return xaAirOptHMvInstsHasCallP(insts, alWrap((i + 1)), n, mvM)
		}
	}
}

// True when any block in `blocks[b..nb)` calls a multi-value callee in `mv-m`.
// local
func xaAirOptHMvBlksHasCallP(blocks []any, b int64, nb int64, mvM any) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirOptHMvInstsHasCallP(insts, 0, alLen(insts), mvM)) {
			return true
		} else {
			return xaAirOptHMvBlksHasCallP(blocks, alWrap((b + 1)), nb, mvM)
		}
	}
}

// Applies multi-value return-slot fact narrowing to every `loop-opt` caller in `funcs` with a call into `mv-m`.
// local
func xaAirOptHMvStampLoop(funcs any, orig any, mvM any, acc any, chg any) any {
	if (funcs == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return orig
		}
	} else {
		fn := alHead(funcs)
		blks := xaAirFnBlocks(fn)
		hit := alAnd(
			xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final")))),
					func() any {
						return xaAirOptHMvBlksHasCallP(blks, 0, alLen(blks), mvM)
					},
				)
			},
		)
		if (!alTruthy(hit)) {
			return xaAirOptHMvStampLoop(alTail(funcs), orig, mvM, alCons(fn, acc), chg)
		} else {
			pt := xaAirOptHPassthruCore(blks)
			fr := xaAirOptHFactsWithRpoMv(alHead(pt), xaAirFnBlkidx(fn), mvM)
			fchg := alOr(alTail(pt), func() any { return nth(1, fr) })
			nfn := func() any { if alTruthy(fchg) { return xaAirOptRebuildFn(fn, nth(0, fr)) }; return fn }()
			return xaAirOptHMvStampLoop(
				alTail(funcs),
				orig,
				mvM,
				alCons(nfn, acc),
				alOr(chg, func() any { return fchg }),
			)
		}
	}
}

// Runs intra-function AIR-H fact narrowing on multi-value candidate callees in `init` so `h.fx.*` results.
// local
func xaAirOptHMvPrefactLoop(funcs any, orig any, init any, acc any, chg any) any {
	if (funcs == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return orig
		}
	} else {
		fn := alHead(funcs)
		hit := alAnd(
			alHas(init, xaAirFnName(fn)),
			func() any {
				return alAnd(
					xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"),
					func() any {
						return (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final"))))
					},
				)
			},
		)
		if (!alTruthy(hit)) {
			return xaAirOptHMvPrefactLoop(alTail(funcs), orig, init, alCons(fn, acc), chg)
		} else {
			pt := xaAirOptHPassthruCore(xaAirFnBlocks(fn))
			fr := xaAirOptHFactsWithRpoMv(alHead(pt), xaAirFnBlkidx(fn), nil)
			fchg := alOr(alTail(pt), func() any { return nth(1, fr) })
			nfn := func() any { if alTruthy(fchg) { return xaAirOptRebuildFn(fn, nth(0, fr)) }; return fn }()
			return xaAirOptHMvPrefactLoop(
				alTail(funcs),
				orig,
				init,
				alCons(nfn, acc),
				alOr(chg, func() any { return fchg }),
			)
		}
	}
}

// Module-level `-O2` multi-value return-slot fact propagation for native pipelines.
func xaAirOptHMvStampFns(funcs any) any {
	if (!alTruthy(xaAirOptParAnyLoopOptP(funcs))) {
		return funcs
	} else {
		init := xaAirOptHMvInit(funcs, map[any]any{})
		if (alLen(init) == 0) {
			return funcs
		} else {
			funcs1 := xaAirOptHMvPrefactLoop(funcs, funcs, init, nil, nil)
			mvM := xaAirOptHMvFp(funcs1, init, 0)
			if (mvM == nil) {
				return funcs1
			} else {
				return xaAirOptHMvStampLoop(funcs1, funcs1, mvM, nil, nil)
			}
		}
	}
}

// Extracts the module multi-value return-slot fact map for `fn` when `fn` carries `loop-opt`, else nil.
func xaAirOptHMvMapOf(fn any, literals any) any {
	if ((!(literals == nil)) && alTruthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"))) {
		return alGet(literals, alSym("mv-fix-m"))
	} else {
		return nil
	}
}

// Seeds `fm` with verified per-slot facts for `val` destinations of a direct multi-value `call`.
func xaAirOptHMvSeedLoop(dsts any, fs any, fm any) any {
	if ((dsts == nil) || (fs == nil)) {
		return fm
	} else {
		d := alHead(dsts)
		f := alHead(fs)
		nfm := func() any { if ((!(f == nil)) && alEqual(xaAirVDstType(d), "val")) { return xaAirOptFmapAdd(fm, xaAirVDstName(d), f) }; return fm }()
		return xaAirOptHMvSeedLoop(alTail(dsts), alTail(fs), nfm)
	}
}

// Enriches `fm` with verified return-slot facts when `opstr` is a direct multi-value `call` in `mv-m`.
func xaAirOptHMvSeedFm(opstr any, dsts any, args any, attrs any, mvM any, fm any) any {
	if ((!(mvM == nil)) &&
		alEqual(opstr, "call") &&
		pairp(dsts) &&
		pairp(alTail(dsts)) &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "ret-guard"))))) {
		fs := alGet(mvM, alStr(xaAirVOpArg1(alHead(args))))
		if (pairp(fs) && (xaListLen(fs) == xaListLen(dsts))) {
			return xaAirOptHMvSeedLoop(dsts, fs, fm)
		} else {
			return fm
		}
	} else {
		return fm
	}
}

// Rewrite `(l.sar (l.add x (i 8*k)) (i 3))` -> `(l.add idx0 (i k))` inside one block when `x` is proven.
// local
func xaWordLFoldSarInsts(insts []any, i int64, n int64, xnm any, maxC int64, idx0 any, addM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			idx0,
			addM,
			chg,
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		dn := func() any { if (pairp(dsts) && (alTail(dsts) == nil) && alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64")) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if ((!(dn == nil)) &&
			alEqual(op, "l.sar") &&
			(xaListLen(args) == 2) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEqual(nth(1, args), []any{alSym("imm-i"), 3})) {
			sn := xaAirVOpArg1(nth(0, args))
			if alEqual(sn, xnm) {
				return xaWordLFoldSarInsts(
					insts,
					alWrap((i + 1)),
					n,
					xnm,
					maxC,
					func() any { if (idx0 == nil) { return dn }; return idx0 }(),
					addM,
					alCons(ins, acc),
					chg,
				)
			} else if ((!(idx0 == nil)) && alHas(addM, sn)) {
				nins := xaAirMkInst(
					dsts,
					"l.add",
					[]any{[]any{alSym("var"), idx0}, []any{alSym("imm-i"), alDiv(alGet(addM, sn), 8)}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaWordLFoldSarInsts(insts, alWrap((i + 1)), n, xnm, maxC, idx0, addM, alCons(nins, acc), true)
			} else {
				return xaWordLFoldSarInsts(insts, alWrap((i + 1)), n, xnm, maxC, idx0, addM, alCons(ins, acc), chg)
			}
		} else if ((!(dn == nil)) &&
			alEqual(op, "l.add") &&
			(xaListLen(args) == 2) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, args)), xnm) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
			c := xaAirVOpArg1(nth(1, args))
			if (numberp(c) && (!f64p(c)) && (c > 0) && (c <= maxC) && (alMod(c, 8) == 0)) {
				return xaWordLFoldSarInsts(
					insts,
					alWrap((i + 1)),
					n,
					xnm,
					maxC,
					idx0,
					alPut(addM, dn, c),
					alCons(ins, acc),
					chg,
				)
			} else {
				return xaWordLFoldSarInsts(insts, alWrap((i + 1)), n, xnm, maxC, idx0, addM, alCons(ins, acc), chg)
			}
		} else {
			return xaWordLFoldSarInsts(insts, alWrap((i + 1)), n, xnm, maxC, idx0, addM, alCons(ins, acc), chg)
		}
	}
}

// Unroll factor of a canonical call/store/trap-free loop.
func xaWordLoopUnrollFactor(bids any, blocks any, n int64, sum any, lp any, fx any) any {
	nb := xaListLen(bids)
	if ((nb > 4) || alTruthy(nth(0, sum)) || alTruthy(nth(1, sum)) || alTruthy(nth(2, sum))) {
		return 0
	} else if (!(alTruthy(xaAirOptLoopNoColdP(bids, blocks)))) {
		return 0
	} else if (!(alTruthy(xaAirOptLoopClosedP(bids, alVecRef(lp, 0), alVecRef(lp, 1), blocks, alVecRef(fx, 1))))) {
		return 0
	} else if ((n <= 10) || ((nb <= 2) && (n <= 12))) {
		return 4
	} else if ((n <= 16) || ((nb <= 2) && (n <= 36))) {
		return 2
	} else {
		return 0
	}
}

// Walk single-predecessor unrolled chain starting at `b`, folding `(l.sar (l.add x 8*m) 3)` for `0 < 8*m <= max-c`.
// local
func xaWordLUnrollSarChain(b any, blocks any, blkidx any, inCnt any, xnm any, maxC int64, idx0 any, addM any, bm any, chg any) any {
	blk := alVecRef(blocks, b)
	insts := xaAirBlkInsts(blk)
	r := xaWordLFoldSarInsts(insts, 0, alLen(insts), xnm, maxC, idx0, addM, nil, nil)
	nbm := func() any {
		if alTruthy(nth(3, r)) {
			return alPut(bm, b, xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				nth(0, r),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			))
		} else {
			return bm
		}
	}()
	term := xaAirBlkTerm(blk)
	nxt := func() any {
		if ((!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "jump") &&
			pairp(xaAirTermArgs(term)) &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(term))), alSym("blk-ref"))) {
			return alGet(blkidx, xaAirVOpArg1(alHead(xaAirTermArgs(term))))
		} else {
			return nil
		}
	}()
	if (numberp(nxt) && (!(nxt == b)) && alEqual(alGet(inCnt, nxt), 1) && (!(alHas(nbm, nxt)))) {
		return xaWordLUnrollSarChain(
			nxt,
			blocks,
			blkidx,
			inCnt,
			xnm,
			maxC,
			nth(1, r),
			nth(2, r),
			nbm,
			alOr(chg, func() any { return nth(3, r) }),
		)
	} else {
		return alCons(nbm, alOr(chg, func() any { return nth(3, r) }))
	}
}

// Scan `blocks` for unroll-guard `lv_lm = l.sub lim k` definitions (`var -> (lim k)`) and block in-degrees.
// local
func xaWordLUnrollScanLm(blocks []any, b int64, nb int64, blkidx any, lmM any, inCnt any) any {
	if (b >= nb) {
		return alCons(lmM, inCnt)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		lm1 := xaWordLUnrollScanLmInsts(insts, 0, alLen(insts), lmM)
		term := xaAirBlkTerm(blk)
		ic1 := func() any { if (term == nil) { return inCnt }; return xaWordLUnrollIncRefs(xaAirTermArgs(term), blkidx, inCnt) }()
		return xaWordLUnrollScanLm(blocks, alWrap((b + 1)), nb, blkidx, lm1, ic1)
	}
}

// Collect `lv_lm = l.sub lim k` instructions (positive 8-aligned `k`) inside one block.
// local
func xaWordLUnrollScanLmInsts(insts []any, i int64, n int64, lmM any) any {
	if (i >= n) {
		return lmM
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		if (alEqual(op, "l.sub") &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			(xaListLen(args) == 2) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
			alTruthy(func() any {
				c := xaAirVOpArg1(nth(1, args))
				return (numberp(c) && (!f64p(c)) && (c > 0) && (alMod(c, 8) == 0))
			}())) {
			return xaWordLUnrollScanLmInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(lmM, xaAirVDstName(alHead(dsts)), []any{nth(0, args), xaAirVOpArg1(nth(1, args))}),
			)
		} else {
			return xaWordLUnrollScanLmInsts(insts, alWrap((i + 1)), n, lmM)
		}
	}
}

// Increment target block in-degree counts across a terminator's operand list (including `sw-arm` nested `blk-ref`s).
// local
func xaWordLUnrollIncRefs(ops any, blkidx any, inCnt any) any {
	if (ops == nil) {
		return inCnt
	} else {
		a := alHead(ops)
		if (pairp(a) && alEq(alHead(a), alSym("blk-ref"))) {
			id := alGet(blkidx, nth(1, a))
			if numberp(id) {
				return xaWordLUnrollIncRefs(
					alTail(ops),
					blkidx,
					alPut(inCnt, id, alWrap((func() any { if alHas(inCnt, id) { return alGet(inCnt, id) }; return 0 }() + 1))),
				)
			} else {
				return xaWordLUnrollIncRefs(alTail(ops), blkidx, inCnt)
			}
		} else if (pairp(a) && alEq(alHead(a), alSym("sw-arm")) && pairp(alTail(a)) && pairp(alTail(alTail(a)))) {
			return xaWordLUnrollIncRefs(alCons(nth(2, a), alTail(ops)), blkidx, inCnt)
		} else {
			return xaWordLUnrollIncRefs(alTail(ops), blkidx, inCnt)
		}
	}
}

// True when `cur` (the true target of `br (l.lt lv_lm lim)`) exclusively dominates `tgt` via single-pred `jump`.
// local
func xaWordLUnrollGuardReachesP(cur any, tgt any, tbid any, blocks any, blkidx any, inCnt any, fuel int64) any {
	if (cur == tgt) {
		inc := alGet(inCnt, tgt)
		return (alEqual(inc, 1) ||
			(alEqual(inc, 2) &&
				numberp(tbid) &&
				(!(tbid == tgt)) &&
				(!(xaWordLoopPairChain(
					tbid,
					blocks,
					blkidx,
					inCnt,
					xaAirBlkName(alVecRef(blocks, tgt)),
					nil,
					map[any]any{},
					8,
				) == nil))))
	} else if ((fuel <= 0) || (!(alEqual(alGet(inCnt, cur), 1)))) {
		return nil
	} else {
		bt := xaAirBlkTerm(alVecRef(blocks, cur))
		bref := func() any {
			if ((!(bt == nil)) &&
				alEqual(alStr(xaAirTermOp(bt)), "jump") &&
				pairp(xaAirTermArgs(bt)) &&
				alEq(xaAirVOpTag(alHead(xaAirTermArgs(bt))), alSym("blk-ref"))) {
				return alHead(xaAirTermArgs(bt))
			} else {
				return nil
			}
		}()
		nxt := func() any { if (bref == nil) { return nil }; return alGet(blkidx, xaAirVOpArg1(bref)) }()
		if (numberp(nxt) && (!(nxt == cur))) {
			return xaWordLUnrollGuardReachesP(nxt, tgt, tbid, blocks, blkidx, inCnt, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Find the instruction defining single destination `vn` inside.
// local
func xaWordLFindDef(insts []any, i int64, n int64, vn any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), vn)) {
			return ins
		} else {
			return xaWordLFindDef(insts, alWrap((i + 1)), n, vn)
		}
	}
}

// Fold `(l.sar (l.add x 8*m) 3)` along every unrolled body guarded by `br (l.lt x lv_lm) T ...` with non-underflowing `lv_lm`.
// local
func xaWordLUnrollSarLoop(blocks []any, b int64, nb int64, blkidx any, lmM any, okLm any, inCnt any, bm any, chg any) any {
	if (b >= nb) {
		return alCons(bm, chg)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		term := xaAirBlkTerm(blk)
		if ((ni > 0) &&
			(!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "br") &&
			(xaListLen(xaAirTermArgs(term)) == 3) &&
			alEq(xaAirVOpTag(nth(0, xaAirTermArgs(term))), alSym("var"))) {
			targs := xaAirTermArgs(term)
			last := xaWordLFindDef(insts, 0, ni, xaAirVOpArg1(nth(0, targs)))
			lop := func() any { if (last == nil) { return "" }; return alStr(xaAirInstOp(last)) }()
			largs := func() any { if (last == nil) { return nil }; return xaAirInstArgs(last) }()
			tref := nth(1, targs)
			tbid := func() any { if alEq(xaAirVOpTag(tref), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(tref)) }; return nil }()
			okTbid := func() any {
				if (alEqual(lop, "l.lt") &&
					(xaListLen(largs) == 2) &&
					alEq(xaAirVOpTag(nth(1, largs)), alSym("var"))) {
					return alGet(okLm, xaAirVOpArg1(nth(1, largs)))
				} else {
					return nil
				}
			}()
			if (numberp(okTbid) &&
				alEq(xaAirVOpTag(nth(0, largs)), alSym("var")) &&
				numberp(tbid) &&
				alEqual(alGet(inCnt, tbid), 1) &&
				alTruthy(xaWordLUnrollGuardReachesP(okTbid, b, tbid, blocks, blkidx, inCnt, 8))) {
				k := nth(1, alGet(lmM, xaAirVOpArg1(nth(1, largs))))
				cr := xaWordLUnrollSarChain(
					tbid,
					blocks,
					blkidx,
					inCnt,
					xaAirVOpArg1(nth(0, largs)),
					k,
					nil,
					map[any]any{},
					bm,
					chg,
				)
				return xaWordLUnrollSarLoop(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					lmM,
					okLm,
					inCnt,
					alHead(cr),
					alTail(cr),
				)
			} else {
				return xaWordLUnrollSarLoop(blocks, alWrap((b + 1)), nb, blkidx, lmM, okLm, inCnt, bm, chg)
			}
		} else {
			return xaWordLUnrollSarLoop(blocks, alWrap((b + 1)), nb, blkidx, lmM, okLm, inCnt, bm, chg)
		}
	}
}

// Collect `lv_lm -> true_target_bid` for `lv_lm` variables guarded by `br (l.lt lv_lm lim) T F`.
// local
func xaWordLUnrollOkLm(blocks []any, b int64, nb int64, blkidx any, lmM any, okM any) any {
	if (b >= nb) {
		return okM
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		term := xaAirBlkTerm(blk)
		if ((ni > 0) &&
			(!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "br") &&
			(xaListLen(xaAirTermArgs(term)) == 3) &&
			alEq(xaAirVOpTag(nth(0, xaAirTermArgs(term))), alSym("var"))) {
			targs := xaAirTermArgs(term)
			last := xaWordLFindDef(insts, 0, ni, xaAirVOpArg1(nth(0, targs)))
			largs := func() any { if (last == nil) { return nil }; return xaAirInstArgs(last) }()
			tref := nth(1, targs)
			tbid := func() any { if alEq(xaAirVOpTag(tref), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(tref)) }; return nil }()
			if (numberp(tbid) &&
				(!(last == nil)) &&
				alEqual(alStr(xaAirInstOp(last)), "l.lt") &&
				(xaListLen(largs) == 2) &&
				alEq(xaAirVOpTag(nth(0, largs)), alSym("var")) &&
				alTruthy(func() any {
					ent := alGet(lmM, xaAirVOpArg1(nth(0, largs)))
					return ((!(ent == nil)) && alEqual(nth(0, ent), nth(1, largs)))
				}())) {
				return xaWordLUnrollOkLm(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					lmM,
					alPut(okM, xaAirVOpArg1(nth(0, largs)), tbid),
				)
			} else {
				return xaWordLUnrollOkLm(blocks, alWrap((b + 1)), nb, blkidx, lmM, okM)
			}
		} else {
			return xaWordLUnrollOkLm(blocks, alWrap((b + 1)), nb, blkidx, lmM, okM)
		}
	}
}

// Fold unroll-guarded `(l.sar (l.add x 8*m) 3)` chains across `fn`, returning the rebuilt function or `fn`.
// local
func xaWordLUnrollSarFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	sc := xaWordLUnrollScanLm(blocks, 0, nb, blkidx, map[any]any{}, alPut(map[any]any{}, 0, 1))
	lmM := alHead(sc)
	if (alLen(lmM) == 0) {
		return fn
	} else {
		okLm := xaWordLUnrollOkLm(blocks, 0, nb, blkidx, lmM, map[any]any{})
		if (alLen(okLm) == 0) {
			return fn
		} else {
			r := xaWordLUnrollSarLoop(blocks, 0, nb, blkidx, lmM, okLm, alTail(sc), map[any]any{}, nil)
			if alTruthy(alTail(r)) {
				return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0, nb, alHead(r), nil))
			} else {
				return fn
			}
		}
	}
}

// Scan one block's instructions for `l.val.bits`, `l.add lim c` + `l.gt lc lim` guard facts, and conjunction propagation.
// local
func xaWordLBceScanInsts(insts []any, i int64, n int64, vbM any, addM any, gtM any) any {
	if (i >= n) {
		return []any{vbM, addM, gtM}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		dn := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (dn == nil) {
			return xaWordLBceScanInsts(insts, alWrap((i + 1)), n, vbM, addM, gtM)
		} else if (alEqual(op, "l.val.bits") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
			return xaWordLBceScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(vbM, dn, xaAirVOpArg1(alHead(args))),
				addM,
				gtM,
			)
		} else if (alEqual(op, "l.add") &&
			(xaListLen(args) == 2) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
			c := xaAirVOpArg1(nth(1, args))
			if (numberp(c) && (!f64p(c)) && (c > 0) && (alMod(c, 8) == 0)) {
				return xaWordLBceScanInsts(
					insts,
					alWrap((i + 1)),
					n,
					vbM,
					alPut(addM, dn, alCons(xaAirVOpArg1(nth(0, args)), c)),
					gtM,
				)
			} else {
				return xaWordLBceScanInsts(insts, alWrap((i + 1)), n, vbM, addM, gtM)
			}
		} else if (alEqual(op, "l.gt") &&
			(xaListLen(args) == 2) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
			ad := alGet(addM, xaAirVOpArg1(nth(0, args)))
			if (pairp(ad) && alEqual(alHead(ad), xaAirVOpArg1(nth(1, args)))) {
				return xaWordLBceScanInsts(insts, alWrap((i + 1)), n, vbM, addM, alPut(gtM, dn, ad))
			} else {
				return xaWordLBceScanInsts(insts, alWrap((i + 1)), n, vbM, addM, gtM)
			}
		} else if (alEqual(op, "l.and") && (xaListLen(args) == 2)) {
			g0 := func() any { if alEq(xaAirVOpTag(nth(0, args)), alSym("var")) { return alGet(gtM, xaAirVOpArg1(nth(0, args))) }; return nil }()
			g1 := func() any { if alEq(xaAirVOpTag(nth(1, args)), alSym("var")) { return alGet(gtM, xaAirVOpArg1(nth(1, args))) }; return nil }()
			return xaWordLBceScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				vbM,
				addM,
				func() any {
					if (!(g0 == nil)) {
						return alPut(gtM, dn, g0)
					} else if (!(g1 == nil)) {
						return alPut(gtM, dn, g1)
					} else {
						return gtM
					}
				}(),
			)
		} else if ((alEqual(op, "l.zext") &&
				(xaListLen(args) == 2) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) ||
			(alEqual(op, "l.ne") &&
				(xaListLen(args) == 2) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 0}))) {
			sv := xaAirVOpArg1(func() any { if alEqual(op, "l.zext") { return nth(1, args) }; return nth(0, args) }())
			g0 := alGet(gtM, sv)
			return xaWordLBceScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				vbM,
				addM,
				func() any { if (g0 == nil) { return gtM }; return alPut(gtM, dn, g0) }(),
			)
		} else {
			return xaWordLBceScanInsts(insts, alWrap((i + 1)), n, vbM, addM, gtM)
		}
	}
}

// Scan all blocks for `vb-m`, `gt-m`, and block in-degrees.
// local
func xaWordLBceScanBlks(blocks []any, b int64, nb int64, blkidx any, vbM any, addM any, gtM any, inCnt any) any {
	if (b >= nb) {
		return []any{vbM, gtM, inCnt}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaWordLBceScanInsts(insts, 0, alLen(insts), vbM, addM, gtM)
		term := xaAirBlkTerm(blk)
		ic1 := func() any { if (term == nil) { return inCnt }; return xaWordLUnrollIncRefs(xaAirTermArgs(term), blkidx, inCnt) }()
		return xaWordLBceScanBlks(blocks, alWrap((b + 1)), nb, blkidx, nth(0, r), nth(1, r), nth(2, r), ic1)
	}
}

// Find 0-based parameter index of `pname` in `params`, or -1.
// local
func xaWordLBceParamIdx(params any, pname any, k int64) any {
	if (params == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(params)), pname) {
		return k
	} else {
		return xaWordLBceParamIdx(alTail(params), pname, alWrap((k + 1)))
	}
}

// True when `lim2` matches `lim-v` directly, via the same `fix` `val`, or via a loop-invariant header parameter.
// local
func xaWordLBceLimEqP(lim2 any, limV any, vbM any, hblk any, dArgs any, bArgs any, valtbl any, blocks any) any {
	if alEqual(lim2, limV) {
		return true
	} else if (alHas(vbM, lim2) && alHas(vbM, limV)) {
		s1 := alGet(vbM, limV)
		s2 := alGet(vbM, lim2)
		if (alEqual(s1, s2) && alTruthy(xaAirOptLValHasFixP([]any{alSym("var"), s2}, valtbl, blocks))) {
			return true
		} else {
			k := xaWordLBceParamIdx(xaAirBlkParams(hblk), s2, 0)
			return alAnd(
				(k >= 0),
				func() any {
					return alAnd(
						(k < xaListLen(dArgs)),
						func() any {
							return alAnd(
								(k < xaListLen(bArgs)),
								func() any {
									return alAnd(
										alEqual(nth(k, dArgs), []any{alSym("var"), s1}),
										func() any {
											return alAnd(
												alEqual(nth(k, bArgs), []any{alSym("var"), s2}),
												func() any {
													return xaAirOptLValHasFixP([]any{alSym("var"), s1}, valtbl, blocks)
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
	} else {
		return nil
	}
}

// Check whether header `hblk` branches on `x < lim` (`l.ge` false-edge or `l.lt` true-edge), returning.
// local
func xaWordLBceHdrMatch(hblk any, blkidx any) any {
	insts := xaAirBlkInsts(hblk)
	ni := alLen(insts)
	term := xaAirBlkTerm(hblk)
	if ((ni <= 0) ||
		(term == nil) ||
		(!(alEqual(alStr(xaAirTermOp(term)), "br"))) ||
		(!(xaListLen(xaAirTermArgs(term)) == 3))) {
		return nil
	} else {
		last := alVecRef(insts, alWrap((ni - 1)))
		lop := alStr(xaAirInstOp(last))
		largs := xaAirInstArgs(last)
		ldsts := xaAirInstDsts(last)
		targs := xaAirTermArgs(term)
		if (!((alEqual(lop, "l.ge") || alEqual(lop, "l.lt")) &&
			pairp(ldsts) &&
			(xaListLen(largs) == 2) &&
			alEq(xaAirVOpTag(nth(0, targs)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, targs)), xaAirVDstName(alHead(ldsts))) &&
			alEq(xaAirVOpTag(nth(0, largs)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, largs)), alSym("var")))) {
			return nil
		} else {
			bref := func() any { if alEqual(lop, "l.ge") { return nth(2, targs) }; return nth(1, targs) }()
			bid := func() any { if alEq(xaAirVOpTag(bref), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
			if numberp(bid) {
				return []any{xaAirVOpArg1(nth(0, largs)), bid, xaAirVOpArg1(nth(1, largs))}
			} else {
				return nil
			}
		}
	}
}

// Fold `(l.sar (l.add x 8*k) 3)` in merged BCE fast loops whose dispatch verified `lim + c > lim`.
// local
func xaWordLBceSarLoop(blocks []any, b int64, nb int64, blkidx any, valtbl any, vbM any, gtM any, inCnt any, bm any, chg any) any {
	if (b >= nb) {
		return alCons(bm, chg)
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if ((!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "br") &&
			(xaListLen(targs) == 3) &&
			alEq(xaAirVOpTag(nth(0, targs)), alSym("var")) &&
			alHas(gtM, xaAirVOpArg1(nth(0, targs))) &&
			alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref"))) {
			gc := alGet(gtM, xaAirVOpArg1(nth(0, targs)))
			hnm := xaAirVOpArg1(nth(1, targs))
			hid := alGet(blkidx, hnm)
			hblk := func() any {
				if (numberp(hid) &&
					(!(hid == b)) &&
					(!(alEqual(hnm, xaAirVOpArg1(nth(2, targs))))) &&
					alEqual(alGet(inCnt, hid), 2)) {
					return alVecRef(blocks, hid)
				} else {
					return nil
				}
			}()
			hm := func() any { if (hblk == nil) { return nil }; return xaWordLBceHdrMatch(hblk, blkidx) }()
			bid := func() any { if pairp(hm) { return nth(1, hm) }; return nil }()
			bblk := func() any { if (numberp(bid) && (!(bid == b)) && (!(bid == hid)) && alEqual(alGet(inCnt, bid), 1)) { return alVecRef(blocks, bid) }; return nil }()
			bt := func() any { if (bblk == nil) { return nil }; return xaAirBlkTerm(bblk) }()
			bref := func() any {
				if ((!(bt == nil)) &&
					alEqual(alStr(xaAirTermOp(bt)), "jump") &&
					pairp(xaAirTermArgs(bt)) &&
					alEq(xaAirVOpTag(alHead(xaAirTermArgs(bt))), alSym("blk-ref")) &&
					alEqual(xaAirVOpArg1(alHead(xaAirTermArgs(bt))), hnm)) {
					return alHead(xaAirTermArgs(bt))
				} else {
					return nil
				}
			}()
			limOk := alAnd(
				(!(bref == nil)),
				func() any {
					return xaWordLBceLimEqP(
						nth(2, hm),
						alHead(gc),
						vbM,
						hblk,
						xaAirVOpArg2(nth(1, targs)),
						xaAirVOpArg2(bref),
						valtbl,
						blocks,
					)
				},
			)
			if (!alTruthy(limOk)) {
				return xaWordLBceSarLoop(blocks, alWrap((b + 1)), nb, blkidx, valtbl, vbM, gtM, inCnt, bm, chg)
			} else {
				bi := xaAirBlkInsts(bblk)
				r := xaWordLFoldSarInsts(bi, 0, alLen(bi), nth(0, hm), alTail(gc), nil, map[any]any{}, nil, nil)
				if alTruthy(nth(3, r)) {
					return xaWordLBceSarLoop(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						valtbl,
						vbM,
						gtM,
						inCnt,
						alPut(bm, bid, xaAirMkBlk(
							xaAirBlkId(bblk),
							xaAirBlkName(bblk),
							xaAirBlkParams(bblk),
							nth(0, r),
							bt,
							xaAirBlkAttrs(bblk),
						)),
						true,
					)
				} else {
					return xaWordLBceSarLoop(blocks, alWrap((b + 1)), nb, blkidx, valtbl, vbM, gtM, inCnt, bm, chg)
				}
			}
		} else {
			return xaWordLBceSarLoop(blocks, alWrap((b + 1)), nb, blkidx, valtbl, vbM, gtM, inCnt, bm, chg)
		}
	}
}

// Post-BCE sar-offset fold: runs after `fn-core` merges BCE clone blocks so all `l.val.bits i` are deduplicated.
func xaWordLBceSarFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	sc := xaWordLBceScanBlks(
		blocks,
		0,
		nb,
		blkidx,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		alPut(map[any]any{}, 0, 1),
	)
	if (alLen(nth(1, sc)) == 0) {
		return fn
	} else {
		r := xaWordLBceSarLoop(
			blocks,
			0,
			nb,
			blkidx,
			xaAirFnValtbl(fn),
			nth(0, sc),
			nth(1, sc),
			nth(2, sc),
			map[any]any{},
			nil,
		)
		if alTruthy(alTail(r)) {
			return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0, nb, alHead(r), nil))
		} else {
			return fn
		}
	}
}

// Post-loop-pass cleanup.
// local
func xaWordLoopPostIter(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		f1 := xaAirOptLFnCore(fn)
		f2 := xaWordLUnrollSarFn(f1)
		if (alEq(f1, fn) && alEq(f2, f1)) {
			return f2
		} else {
			return xaWordLoopPostIter(f2, alWrap((rem - 1)))
		}
	}
}

// Strip `(range ...)` facts from non-entry unrolled copy block parameters (`j >= 1`) so single-pred CFG.
// local
func xaWordLoopStripRangeFacts(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(fs)) && alEqual(alStr(alHead(alHead(fs))), "range")) {
		return xaWordLoopStripRangeFacts(alTail(fs), acc)
	} else {
		return xaWordLoopStripRangeFacts(alTail(fs), alCons(alHead(fs), acc))
	}
}

// Apply `xa-word-loop-strip-range-facts` across every parameter in list `ps`.
func xaWordLoopStripRangeParams(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		fs := xaAirVParamFacts(p)
		nfs := func() any { if (fs == nil) { return nil }; return xaWordLoopStripRangeFacts(fs, nil) }()
		np := func() any { if (nfs == nil) { return []any{xaAirVParamName(p), xaAirVParamType(p)} }; return []any{xaAirVParamName(p), xaAirVParamType(p), nfs} }()
		return xaWordLoopStripRangeParams(alTail(ps), alCons(np, acc))
	}
}

// Count occurrences of `(var vn)` across.
// local
func xaWordLoopCountVarUses(insts []any, i int64, n int64, vn any, cnt int64, last int64) any {
	if (i >= n) {
		return alCons(cnt, last)
	} else if alTruthy(xaWordLOpsHasVarP(xaAirInstArgs(alVecRef(insts, i)), vn)) {
		return xaWordLoopCountVarUses(insts, alWrap((i + 1)), n, vn, alWrap((cnt + 1)), i)
	} else {
		return xaWordLoopCountVarUses(insts, alWrap((i + 1)), n, vn, cnt, last)
	}
}

// Substitute `(var old-vn)` -> `(var new-vn)` in operand list `ops`.
// local
func xaWordLoopSubstOne(ops any, oldVn any, newVn any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		a := alHead(ops)
		return xaWordLoopSubstOne(
			alTail(ops),
			oldVn,
			newVn,
			alCons(func() any { if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), oldVn)) { return []any{alSym("var"), newVn} }; return a }(), acc),
		)
	}
}

// Rebuild `insts[i..n)` inserting `(=)` immediately before index `k` and replacing `old-vn` at `k`.
// local
func xaWordLoopInsertRemat(insts []any, i int64, n int64, k int64, p any, oldVn any, rn any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		if (i == k) {
			ri := xaAirMkInst([]any{[]any{rn, "i64"}}, "l.val.bits", []any{[]any{alSym("var"), p}}, nil, nil, nil)
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				xaWordLoopSubstOne(xaAirInstArgs(ins), oldVn, rn, nil),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaWordLoopInsertRemat(insts, alWrap((i + 1)), n, k, p, oldVn, rn, alCons(ni, alCons(ri, acc)))
		} else {
			return xaWordLoopInsertRemat(insts, alWrap((i + 1)), n, k, p, oldVn, rn, alCons(ins, acc))
		}
	}
}

// Follow a single-predecessor unconditional-jump chain from `cur` back to header `hnm` (up to `fuel` hops).
// local
func xaWordLoopRematChain(cur any, blocks any, blkidx any, inCnt any, hnm any, lx any, tot int64, fuel int64) any {
	if ((fuel <= 0) || (!(alEqual(alGet(inCnt, cur), 1)))) {
		return nil
	} else {
		blk := alVecRef(blocks, cur)
		bi := xaAirBlkInsts(blk)
		bni := alLen(bi)
		ntot := alWrap((tot + bni))
		bt := xaAirBlkTerm(blk)
		bref := func() any {
			if ((!(bt == nil)) &&
				alEqual(alStr(xaAirTermOp(bt)), "jump") &&
				pairp(xaAirTermArgs(bt)) &&
				alEq(xaAirVOpTag(alHead(xaAirTermArgs(bt))), alSym("blk-ref"))) {
				return alHead(xaAirTermArgs(bt))
			} else {
				return nil
			}
		}()
		if (bref == nil) {
			return nil
		} else {
			tnm := xaAirVOpArg1(bref)
			u := xaWordLoopCountVarUses(bi, 0, bni, lx, 0, -1)
			inTerm := xaWordLOpsHasVarP(xaAirVOpArg2(bref), lx)
			if alTruthy(inTerm) {
				return nil
			} else if alEqual(tnm, hnm) {
				if ((ntot >= 10) && (alHead(u) == 1)) {
					return []any{cur, alTail(u), ntot}
				} else {
					return nil
				}
			} else if (alHead(u) > 0) {
				return nil
			} else {
				nxt := alGet(blkidx, tnm)
				if (numberp(nxt) && (!(nxt == cur))) {
					return xaWordLoopRematChain(nxt, blocks, blkidx, inCnt, hnm, lx, ntot, alWrap((fuel - 1)))
				} else {
					return nil
				}
			}
		}
	}
}

// Rematerialize header `(l.val.bits fix_param)` at the bottom IV increment of long call-free unrolled loop chains.
// local
func xaWordLoopRematIvLoop(blocks []any, b int64, nb int64, blkidx any, valtbl any, inCnt any, bm any, chg any) any {
	if (b >= nb) {
		return alCons(bm, chg)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		term := xaAirBlkTerm(blk)
		if ((ni >= 2) &&
			(!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "br") &&
			(xaListLen(xaAirTermArgs(term)) == 3)) {
			i0 := alVecRef(insts, 0)
			op0 := alStr(xaAirInstOp(i0))
			d0s := xaAirInstDsts(i0)
			a0s := xaAirInstArgs(i0)
			tref := nth(1, xaAirTermArgs(term))
			tbid := func() any { if alEq(xaAirVOpTag(tref), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(tref)) }; return nil }()
			if (numberp(tbid) &&
				(!(tbid == b)) &&
				alEqual(op0, "l.val.bits") &&
				pairp(d0s) &&
				(alTail(d0s) == nil) &&
				pairp(a0s) &&
				alEq(xaAirVOpTag(alHead(a0s)), alSym("var")) &&
				alTruthy(xaAirOptLValHasFixP(alHead(a0s), valtbl, blocks))) {
				lx := xaAirVDstName(alHead(d0s))
				pv := xaAirVOpArg1(alHead(a0s))
				ch := xaWordLoopRematChain(tbid, blocks, blkidx, inCnt, xaAirBlkName(blk), lx, 0, 8)
				if ((!(ch == nil)) && (!(alHas(bm, nth(0, ch))))) {
					lbid := nth(0, ch)
					lblk := alVecRef(blocks, lbid)
					bi := xaAirBlkInsts(lblk)
					rn := xaAirOptLicmFresh(lx, "_rm", 0, valtbl, map[any]any{})
					nbi := xaWordLoopInsertRemat(bi, 0, alLen(bi), nth(1, ch), pv, lx, rn, nil)
					return xaWordLoopRematIvLoop(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						valtbl,
						inCnt,
						alPut(bm, lbid, xaAirMkBlk(
							xaAirBlkId(lblk),
							xaAirBlkName(lblk),
							xaAirBlkParams(lblk),
							nbi,
							xaAirBlkTerm(lblk),
							xaAirBlkAttrs(lblk),
						)),
						true,
					)
				} else {
					return xaWordLoopRematIvLoop(blocks, alWrap((b + 1)), nb, blkidx, valtbl, inCnt, bm, chg)
				}
			} else {
				return xaWordLoopRematIvLoop(blocks, alWrap((b + 1)), nb, blkidx, valtbl, inCnt, bm, chg)
			}
		} else {
			return xaWordLoopRematIvLoop(blocks, alWrap((b + 1)), nb, blkidx, valtbl, inCnt, bm, chg)
		}
	}
}

// Function-level driver rematerializing header `(l.val.bits fix_param)` at unrolled loop latches.
// local
func xaWordLoopRematIvFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	sc := xaWordLUnrollScanLm(blocks, 0, nb, blkidx, map[any]any{}, alPut(map[any]any{}, 0, 1))
	r := xaWordLoopRematIvLoop(blocks, 0, nb, blkidx, xaAirFnValtbl(fn), alTail(sc), map[any]any{}, nil)
	if alTruthy(alTail(r)) {
		return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0, nb, alHead(r), nil))
	} else {
		return fn
	}
}

// Collect distinct non-imm32 `imm-i` constants across.
// local
func xaWordLoopImm64Insts(insts []any, i int64, n int64, cm any) any {
	if (i >= n) {
		return cm
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		cm1 := func() any {
			if (pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alTruthy(func() any {
					c := xaAirVOpArg1(nth(1, args))
					return (numberp(c) && (!f64p(c)) && (!alTruthy(xaAirOptKbImm32P(c))))
				}())) {
				return alPut(cm, alStr(xaAirVOpArg1(nth(1, args))), true)
			} else {
				return cm
			}
		}()
		return xaWordLoopImm64Insts(insts, alWrap((i + 1)), n, cm1)
	}
}

// Collect single-predecessor unrolled chain block IDs starting at `cur` ending at backedge to `hnm`, plus distinct imm64s.
// local
func xaWordLoopPairChain(cur any, blocks any, blkidx any, inCnt any, hnm any, acc any, cm any, fuel int64) any {
	if ((fuel <= 0) || (!(alEqual(alGet(inCnt, cur), 1)))) {
		return nil
	} else {
		blk := alVecRef(blocks, cur)
		bi := xaAirBlkInsts(blk)
		cm1 := xaWordLoopImm64Insts(bi, 0, alLen(bi), cm)
		acc1 := alCons(cur, acc)
		bt := xaAirBlkTerm(blk)
		bref := func() any {
			if ((!(bt == nil)) &&
				alEqual(alStr(xaAirTermOp(bt)), "jump") &&
				pairp(xaAirTermArgs(bt)) &&
				alEq(xaAirVOpTag(alHead(xaAirTermArgs(bt))), alSym("blk-ref"))) {
				return alHead(xaAirTermArgs(bt))
			} else {
				return nil
			}
		}()
		if (bref == nil) {
			return nil
		} else {
			tnm := xaAirVOpArg1(bref)
			if alEqual(tnm, hnm) {
				return alCons(reverse(acc1), cm1)
			} else {
				nxt := alGet(blkidx, tnm)
				if (numberp(nxt) && (!(nxt == cur))) {
					return xaWordLoopPairChain(nxt, blocks, blkidx, inCnt, hnm, acc1, cm1, alWrap((fuel - 1)))
				} else {
					return nil
				}
			}
		}
	}
}

// Pair consecutive 64-bit constant stride additions `a1 = a0 + K; a2 = a1 + K` into `a2 = a0 + 2*K` across.
// local
func xaWordLoopPairAddInsts(insts []any, i int64, n int64, akM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			akM,
			chg,
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.add") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
			dn := xaAirVDstName(alHead(ds))
			sn := xaAirVOpArg1(nth(0, as))
			k := xaAirVOpArg1(nth(1, as))
			if ((!numberp(k)) || f64p(k) || alTruthy(xaAirOptKbImm32P(k))) {
				return xaWordLoopPairAddInsts(insts, alWrap((i + 1)), n, akM, alCons(ins, acc), chg)
			} else {
				prev := alGet(akM, sn)
				if (pairp(prev) && (alTail(prev) == k)) {
					s0 := (k + k)
					k2 := func() any {
						if (s0 < -9223372036854775808) {
							return (s0 + alBigInt("18446744073709551616"))
						} else if (s0 > 9223372036854775807) {
							return (s0 - alBigInt("18446744073709551616"))
						} else {
							return s0
						}
					}()
					nins := xaAirMkInst(
						ds,
						"l.add",
						[]any{[]any{alSym("var"), alHead(prev)}, []any{alSym("imm-i"), k2}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
					return xaWordLoopPairAddInsts(insts, alWrap((i + 1)), n, akM, alCons(nins, acc), true)
				} else {
					return xaWordLoopPairAddInsts(
						insts,
						alWrap((i + 1)),
						n,
						alPut(akM, dn, alCons(sn, k)),
						alCons(ins, acc),
						chg,
					)
				}
			}
		} else {
			return xaWordLoopPairAddInsts(insts, alWrap((i + 1)), n, akM, alCons(ins, acc), chg)
		}
	}
}

// Walk chain blocks `bids`, applying 2-step `add K` pairing across consecutive unrolled copies.
// local
func xaWordLoopPairAddBlks(bids any, blocks any, akM any, bm any, chg any) any {
	if (bids == nil) {
		return alCons(bm, chg)
	} else {
		bid := alHead(bids)
		blk := alVecRef(blocks, bid)
		bi := xaAirBlkInsts(blk)
		r := xaWordLoopPairAddInsts(bi, 0, alLen(bi), akM, nil, nil)
		nbm := func() any {
			if alTruthy(nth(2, r)) {
				return alPut(bm, bid, xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return bm
			}
		}()
		return xaWordLoopPairAddBlks(
			alTail(bids),
			blocks,
			nth(1, r),
			nbm,
			alOr(chg, func() any { return nth(2, r) }),
		)
	}
}

// Apply 2-step `add K` pairing across unrolled loop chains that hold <= 2 distinct non-imm32 constants (no register spill).
// local
func xaWordLoopPairAddLoop(blocks []any, b int64, nb int64, blkidx any, inCnt any, bm any, chg any) any {
	if (b >= nb) {
		return alCons(bm, chg)
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		if ((!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "br") &&
			(xaListLen(xaAirTermArgs(term)) == 3)) {
			tref := nth(1, xaAirTermArgs(term))
			tbid := func() any { if alEq(xaAirVOpTag(tref), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(tref)) }; return nil }()
			ch := func() any { if (numberp(tbid) && (!(tbid == b))) { return xaWordLoopPairChain(tbid, blocks, blkidx, inCnt, xaAirBlkName(blk), nil, map[any]any{}, 8) }; return nil }()
			if (pairp(ch) && (xaListLen(alHead(ch)) >= 2) && (alLen(alTail(ch)) <= 2)) {
				pr := xaWordLoopPairAddBlks(alHead(ch), blocks, map[any]any{}, bm, chg)
				return xaWordLoopPairAddLoop(blocks, alWrap((b + 1)), nb, blkidx, inCnt, alHead(pr), alTail(pr))
			} else {
				return xaWordLoopPairAddLoop(blocks, alWrap((b + 1)), nb, blkidx, inCnt, bm, chg)
			}
		} else {
			return xaWordLoopPairAddLoop(blocks, alWrap((b + 1)), nb, blkidx, inCnt, bm, chg)
		}
	}
}

// Function-level driver pairing consecutive 64-bit constant stride additions across unrolled loop chains.
// local
func xaWordLoopPairAddKFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	sc := xaWordLUnrollScanLm(blocks, 0, nb, blkidx, map[any]any{}, alPut(map[any]any{}, 0, 1))
	r := xaWordLoopPairAddLoop(blocks, 0, nb, blkidx, alTail(sc), map[any]any{}, nil)
	if alTruthy(alTail(r)) {
		return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0, nb, alHead(r), nil))
	} else {
		return fn
	}
}

// Collect constant tagged fixnum definitions (`l.fix.word (i c0)` or `h.const (i k)`) into map `vname -> raw_bits`.
// local
func xaWordZivFixConstsInsts(insts []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		m1 := func() any {
			if (alEqual(op, "l.fix.word") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				pairp(as) &&
				(alTail(as) == nil) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-i"))) {
				c := xaAirVOpArg1(alHead(as))
				if (numberp(c) && (!f64p(c)) && (c >= 0) && (c <= 1152921504606846968) && ((c & 7) == 0)) {
					return alPut(m, xaAirVDstName(alHead(ds)), c)
				} else {
					return m
				}
			} else if (alEqual(op, "h.const") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				pairp(as) &&
				(alTail(as) == nil) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-i"))) {
				k := xaAirVOpArg1(alHead(as))
				if (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 144115188075855871)) {
					return alPut(m, xaAirVDstName(alHead(ds)), alWrap((k * 8)))
				} else {
					return m
				}
			} else {
				return m
			}
		}()
		return xaWordZivFixConstsInsts(insts, alWrap((i + 1)), n, m1)
	}
}

// Collect constant non-negative fixnum definitions across all blocks `b..nb-1`.
// local
func xaWordZivFixConsts(blocks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		bi := xaAirBlkInsts(alVecRef(blocks, b))
		return xaWordZivFixConsts(blocks, alWrap((b + 1)), nb, xaWordZivFixConstsInsts(bi, 0, alLen(bi), m))
	}
}

// True when any operand in `ops` (including `blk-ref` and `sw-arm` argument lists) references a var in `ban-m`.
// local
func xaWordZivOpsRefP(ops any, banM any) any {
	if (ops == nil) {
		return nil
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if (alEq(tg, alSym("var")) && alHas(banM, xaAirVOpArg1(op))) {
			return true
		} else if alEq(tg, alSym("blk-ref")) {
			return xaWordZivOpsRefP(xaAppendFast(xaAirVOpArg2(op), alTail(ops)), banM)
		} else if (alEq(tg, alSym("sw-arm")) && pairp(alTail(op)) && pairp(alTail(alTail(op)))) {
			return xaWordZivOpsRefP(alCons(nth(2, op), alTail(ops)), banM)
		} else {
			return xaWordZivOpsRefP(alTail(ops), banM)
		}
	}
}

// True when any block in `blocks` outside `skip-m` mentions any var in `ban-m`.
// local
func xaWordZivOtherRefP(blocks []any, b int64, nb int64, skipM any, banM any) any {
	if (b >= nb) {
		return nil
	} else if alHas(skipM, b) {
		return xaWordZivOtherRefP(blocks, alWrap((b + 1)), nb, skipM, banM)
	} else {
		blk := alVecRef(blocks, b)
		bi := xaAirBlkInsts(blk)
		ni := alLen(bi)
		bt := xaAirBlkTerm(blk)
		if (alTruthy(xaWordZivInstsRefP(bi, 0, ni, banM)) ||
			((!(bt == nil)) && alTruthy(xaWordZivOpsRefP(xaAirTermArgs(bt), banM)))) {
			return true
		} else {
			return xaWordZivOtherRefP(blocks, alWrap((b + 1)), nb, skipM, banM)
		}
	}
}

// True when any instruction.
// local
func xaWordZivInstsRefP(insts []any, i int64, n int64, banM any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaWordZivOpsRefP(xaAirInstArgs(alVecRef(insts, i)), banM)) {
		return true
	} else {
		return xaWordZivInstsRefP(insts, alWrap((i + 1)), n, banM)
	}
}

// Locate and extract the pure IV increment sequence `(val.bits i_p)? + (l.add ib step) + (l.fix.word ib_next)`.
// local
func xaWordZivSplitLatch(insts []any, i int64, n int64, ip any, ib any, inext any, remV any, addV any, step any, seenFix any, oth any, ivs any) any {
	if (i >= n) {
		if (alTruthy(seenFix) && numberp(step) && (step > 0) && (!(addV == nil)) && pairp(ivs)) {
			ban := alPut(alPut(alPut(alPut(func() any { if (remV == nil) { return map[any]any{} }; return alPut(map[any]any{}, remV, true) }(), ip, true), ib, true), addV, true), inext, true)
			ov := xaAirListToVec(reverse(oth))
			if alTruthy(xaWordZivInstsRefP(ov, 0, alLen(ov), ban)) {
				return nil
			} else {
				return []any{ov, reverse(ivs), step, ban}
			}
		} else {
			return nil
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if (alEqual(op, "l.val.bits") &&
			(!(dn == nil)) &&
			(remV == nil) &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), ip)) {
			return xaWordZivSplitLatch(
				insts,
				alWrap((i + 1)),
				n,
				ip,
				ib,
				inext,
				dn,
				addV,
				step,
				seenFix,
				oth,
				alCons(ins, ivs),
			)
		} else if (alEqual(op, "l.add") &&
			(!(dn == nil)) &&
			(addV == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			(alEqual(xaAirVOpArg1(nth(0, as)), ib) ||
				((!(remV == nil)) && alEqual(xaAirVOpArg1(nth(0, as)), remV))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
			st := xaAirVOpArg1(nth(1, as))
			if (numberp(st) && (!f64p(st)) && (st >= 8) && (st <= 1048576) && ((st & 7) == 0)) {
				return xaWordZivSplitLatch(
					insts,
					alWrap((i + 1)),
					n,
					ip,
					ib,
					inext,
					remV,
					dn,
					st,
					seenFix,
					oth,
					alCons(ins, ivs),
				)
			} else {
				return nil
			}
		} else if ((!alTruthy(seenFix)) &&
			alEqual(op, "l.fix.word") &&
			alEqual(dn, inext) &&
			(!(addV == nil)) &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), addV) &&
			alTruthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0"))) {
			return xaWordZivSplitLatch(
				insts,
				alWrap((i + 1)),
				n,
				ip,
				ib,
				inext,
				remV,
				addV,
				step,
				true,
				oth,
				alCons(ins, ivs),
			)
		} else {
			return xaWordZivSplitLatch(
				insts,
				alWrap((i + 1)),
				n,
				ip,
				ib,
				inext,
				remV,
				addV,
				step,
				seenFix,
				alCons(ins, oth),
				ivs,
			)
		}
	}
}

// Find the index of parameter `nm` in `params`, or -1.
// local
func xaWordZivParamIdx(params any, nm any, idx int64) any {
	if (params == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(params)), nm) {
		return idx
	} else {
		return xaWordZivParamIdx(alTail(params), nm, alWrap((idx + 1)))
	}
}

// Replace element `idx` in list `xs` with `val`.
// local
func xaWordZivListSet(xs any, idx int64, val any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (idx == 0) {
		return xaRevPrepend(acc, alCons(val, alTail(xs)))
	} else {
		return xaWordZivListSet(alTail(xs), alWrap((idx - 1)), val, alCons(alHead(xs), acc))
	}
}

// Replace every `(var old)` in `ops` with `(var new)`.
// local
func xaWordZivSubstOps(ops any, old any, new_2 any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		return xaWordZivSubstOps(
			alTail(ops),
			old,
			new_2,
			alCons(func() any { if (alEq(xaAirVOpTag(o), alSym("var")) && alEqual(xaAirVOpArg1(o), old)) { return []any{alSym("var"), new_2} }; return o }(), acc),
		)
	}
}

// Retain only the `"fix"` fact from fact list `fs` (dropping stale `(range ...)`, `"nonzero"`, etc.).
// local
func xaWordZivKeepFixFacts(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if ((!pairp(alHead(fs))) && alEqual(alStr(alHead(fs)), "fix")) {
		return xaWordZivKeepFixFacts(alTail(fs), alCons(alHead(fs), acc))
	} else {
		return xaWordZivKeepFixFacts(alTail(fs), acc)
	}
}

// Replace parameter `pidx` facts with `"fix"`-only facts, leaving all other parameters unchanged.
// local
func xaWordZivStripParamRange(params any, pidx int64, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		p := alHead(params)
		np := func() any {
			if (pidx == 0) {
				nfs := xaWordZivKeepFixFacts(xaAirVParamFacts(p), nil)
				if (nfs == nil) {
					return []any{xaAirVParamName(p), xaAirVParamType(p)}
				} else {
					return []any{xaAirVParamName(p), xaAirVParamType(p), nfs}
				}
			} else {
				return p
			}
		}()
		return xaWordZivStripParamRange(alTail(params), alWrap((pidx - 1)), alCons(np, acc))
	}
}

// Clear stale value facts on shifted IV instructions in `xs`.
// local
func xaWordZivStripInstsFacts(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		return xaWordZivStripInstsFacts(
			alTail(xs),
			alCons(xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				xaAirInstArgs(ins),
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// Find the unique non-latch preheader block `pbid` jumping directly to `hnm` (returns `pbid` or -1).
// local
func xaWordZivFindPre(blocks []any, b int64, nb int64, hnm any, lbid any, found any) any {
	if (b >= nb) {
		return found
	} else if (b == lbid) {
		return xaWordZivFindPre(blocks, alWrap((b + 1)), nb, hnm, lbid, found)
	} else {
		bt := xaAirBlkTerm(alVecRef(blocks, b))
		hit := ((!(bt == nil)) &&
			alEqual(alStr(xaAirTermOp(bt)), "jump") &&
			pairp(xaAirTermArgs(bt)) &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(bt))), alSym("blk-ref")) &&
			alEqual(xaAirVOpArg1(alHead(xaAirTermArgs(bt))), hnm))
		if alTruthy(hit) {
			if (found >= 0) {
				return -1
			} else {
				return xaWordZivFindPre(blocks, alWrap((b + 1)), nb, hnm, lbid, b)
			}
		} else {
			return xaWordZivFindPre(blocks, alWrap((b + 1)), nb, hnm, lbid, found)
		}
	}
}

// Last element of a non-empty list.
// local
func xaWordZivLast(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaWordZivLast(alTail(xs))
	}
}

// Convert vector slice.
// local
func xaWordZivV2l(v []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaWordZivV2l(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Build the transformed preheader, header, latch, and optional exit trampoline for a matched zero-IV loop.
// local
func xaWordLoopZeroIvBuild(blocks any, nb any, hbid any, pbid any, lbid any, hblk any, pblk any, lblk any, ip any, pidx any, c0 any, lim any, d1 any, i0 any, i1 any, ta any, tref any, fref any, pargs any, sp any, valtbl any, blkidx any, bm any, extra any, used any) any {
	sfx := alCat("_", alStr(hbid))
	hnm := xaAirBlkName(hblk)
	ht := xaAirBlkTerm(hblk)
	pt := xaAirBlkTerm(pblk)
	lt := xaAirBlkTerm(lblk)
	vn := xaAirOptLicmFresh("_ziv_v", sfx, 0, valtbl, used)
	u1 := alPut(used, vn, true)
	vIns := xaAirMkInst(
		[]any{[]any{vn, "val"}},
		"l.fix.word",
		[]any{[]any{alSym("imm-i"), alWrap((c0 - lim))}},
		nil,
		nil,
		[]any{[]any{"tag0", true}},
	)
	pi := xaAirBlkInsts(pblk)
	npi := xaAirListToVec(xaAppendFast(xaWordZivV2l(pi, 0, alLen(pi), nil), []any{vIns}))
	npt := xaAirMkTerm(
		"jump",
		[]any{[]any{alSym("blk-ref"), hnm, xaWordZivListSet(pargs, pidx, []any{alSym("var"), vn}, nil)}},
		xaAirTermSrc(pt),
		xaAirTermAttrs(pt),
	)
	npblk := xaAirMkBlk(
		xaAirBlkId(pblk),
		xaAirBlkName(pblk),
		xaAirBlkParams(pblk),
		npi,
		npt,
		xaAirBlkAttrs(pblk),
	)
	ib := xaAirVDstName(alHead(xaAirInstDsts(i0)))
	ni0 := xaAirMkInst(
		xaAirInstDsts(i0),
		xaAirInstOp(i0),
		xaAirInstArgs(i0),
		nil,
		xaAirInstSrc(i0),
		xaAirInstAttrs(i0),
	)
	nhi := []any{
		ni0,
		xaAirMkInst(
			d1,
			"l.lt",
			[]any{[]any{alSym("var"), ib}, []any{alSym("imm-i"), 0}},
			nil,
			xaAirInstSrc(i1),
			xaAirInstAttrs(i1),
		),
	}
	fargs := xaAirVOpArg2(fref)
	needEx := xaWordZivOpsRefP(fargs, alPut(map[any]any{}, ip, true))
	exNm := func() any { if alTruthy(needEx) { return xaAirOptLicmFresh("_ziv_ex", sfx, 0, blkidx, u1) }; return "" }()
	u2 := func() any { if alTruthy(needEx) { return alPut(u1, exNm, true) }; return u1 }()
	xb := func() any { if alTruthy(needEx) { return xaAirOptLicmFresh("_ziv_xb", sfx, 0, valtbl, u2) }; return "" }()
	u3 := func() any { if alTruthy(needEx) { return alPut(u2, xb, true) }; return u2 }()
	xr := func() any { if alTruthy(needEx) { return xaAirOptLicmFresh("_ziv_xr", sfx, 0, valtbl, u3) }; return "" }()
	u4 := func() any { if alTruthy(needEx) { return alPut(u3, xr, true) }; return u3 }()
	xv := func() any { if alTruthy(needEx) { return xaAirOptLicmFresh("_ziv_xv", sfx, 0, valtbl, u4) }; return "" }()
	u5 := func() any { if alTruthy(needEx) { return alPut(u4, xv, true) }; return u4 }()
	exBlk := func() any {
		if alTruthy(needEx) {
			ei0 := xaAirMkInst(
				[]any{[]any{xb, "i64"}},
				"l.val.bits",
				[]any{[]any{alSym("var"), ip}},
				nil,
				nil,
				nil,
			)
			ei1 := xaAirMkInst(
				[]any{[]any{xr, "i64"}},
				"l.add",
				[]any{[]any{alSym("var"), xb}, []any{alSym("imm-i"), lim}},
				nil,
				nil,
				nil,
			)
			ei2 := xaAirMkInst(
				[]any{[]any{xv, "val"}},
				"l.fix.word",
				[]any{[]any{alSym("var"), xr}},
				nil,
				nil,
				[]any{[]any{"tag0", true}},
			)
			et := xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), xaAirVOpArg1(fref), xaWordZivSubstOps(fargs, ip, xv, nil)}},
				nil,
				nil,
			)
			return xaAirMkBlk(alWrap((nb + xaListLen(extra))), exNm, nil, []any{ei0, ei1, ei2}, et, []any{"cold"})
		} else {
			return nil
		}
	}()
	nht := func() any {
		if alTruthy(needEx) {
			return xaAirMkTerm(
				"br",
				[]any{nth(0, ta), tref, []any{alSym("blk-ref"), exNm, nil}},
				xaAirTermSrc(ht),
				xaAirTermAttrs(ht),
			)
		} else {
			return ht
		}
	}()
	nhblk := xaAirMkBlk(
		xaAirBlkId(hblk),
		hnm,
		xaWordZivStripParamRange(xaAirBlkParams(hblk), pidx, nil),
		nhi,
		nht,
		xaAirBlkAttrs(hblk),
	)
	ov := nth(0, sp)
	nli := xaAirListToVec(xaAppendFast(xaWordZivV2l(ov, 0, alLen(ov), nil), xaWordZivStripInstsFacts(nth(1, sp), nil)))
	nlblk := xaAirMkBlk(
		xaAirBlkId(lblk),
		xaAirBlkName(lblk),
		xaAirBlkParams(lblk),
		nli,
		lt,
		xaAirBlkAttrs(lblk),
	)
	bm1 := alPut(alPut(alPut(bm, pbid, npblk), hbid, nhblk), lbid, nlblk)
	return []any{bm1, func() any { if (exBlk == nil) { return extra }; return alCons(exBlk, extra) }(), u5}
}

// Shift pure trip-counter loop IVs.
// local
func xaWordLoopZeroIvTry(blocks []any, nb int64, hbid int64, blkidx any, valtbl any, inCnt any, fconsts any, bm any, extra any, used any) any {
	hblk := alVecRef(blocks, hbid)
	hnm := xaAirBlkName(hblk)
	hi := xaAirBlkInsts(hblk)
	ht := xaAirBlkTerm(hblk)
	if (!((hbid > 0) &&
		alEqual(alGet(inCnt, hbid), 2) &&
		(alLen(hi) == 2) &&
		(!(ht == nil)) &&
		alEqual(alStr(xaAirTermOp(ht)), "br") &&
		(xaListLen(xaAirTermArgs(ht)) == 3))) {
		return nil
	} else {
		i0 := alVecRef(hi, 0)
		i1 := alVecRef(hi, 1)
		d0 := xaAirInstDsts(i0)
		a0 := xaAirInstArgs(i0)
		d1 := xaAirInstDsts(i1)
		a1 := xaAirInstArgs(i1)
		ta := xaAirTermArgs(ht)
		tref := nth(1, ta)
		fref := nth(2, ta)
		if (!(alEqual(alStr(xaAirInstOp(i0)), "l.val.bits") &&
			pairp(d0) &&
			(alTail(d0) == nil) &&
			pairp(a0) &&
			(alTail(a0) == nil) &&
			alEq(xaAirVOpTag(alHead(a0)), alSym("var")) &&
			alEqual(alStr(xaAirInstOp(i1)), "l.lt") &&
			pairp(d1) &&
			(alTail(d1) == nil) &&
			(xaListLen(a1) == 2) &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a1)), xaAirVDstName(alHead(d0))) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ta)), xaAirVDstName(alHead(d1))) &&
			alEq(xaAirVOpTag(tref), alSym("blk-ref")) &&
			(xaAirVOpArg2(tref) == nil) &&
			alEq(xaAirVOpTag(fref), alSym("blk-ref")))) {
			return nil
		} else {
			ip := xaAirVOpArg1(alHead(a0))
			ib := xaAirVDstName(alHead(d0))
			lim := xaAirVOpArg1(nth(1, a1))
			pidx := xaWordZivParamIdx(xaAirBlkParams(hblk), ip, 0)
			tbid := alGet(blkidx, xaAirVOpArg1(tref))
			if (!(numberp(lim) &&
				(!f64p(lim)) &&
				(lim >= 8) &&
				(lim <= 1152921504606846968) &&
				((lim & 7) == 0) &&
				(pidx >= 0) &&
				alEqual(alStr(xaAirVParamType(nth(pidx, xaAirBlkParams(hblk)))), "val") &&
				numberp(tbid) &&
				(!(tbid == hbid)))) {
				return nil
			} else {
				ch := xaWordLoopPairChain(tbid, blocks, blkidx, inCnt, hnm, nil, map[any]any{}, 8)
				if ((ch == nil) || (alHead(ch) == nil)) {
					return nil
				} else {
					cids := alHead(ch)
					lbid := xaWordZivLast(cids)
					pbid := xaWordZivFindPre(blocks, 0, nb, hnm, lbid, -1)
					if ((pbid < 0) || alHas(bm, pbid) || alHas(bm, hbid) || alHas(bm, lbid)) {
						return nil
					} else {
						pblk := alVecRef(blocks, pbid)
						pt := xaAirBlkTerm(pblk)
						pargs := xaAirVOpArg2(alHead(xaAirTermArgs(pt)))
						initOp := nth(pidx, pargs)
						c0 := func() any { if alEq(xaAirVOpTag(initOp), alSym("var")) { return alGet(fconsts, xaAirVOpArg1(initOp)) }; return nil }()
						lblk := alVecRef(blocks, lbid)
						lt := xaAirBlkTerm(lblk)
						largs := xaAirVOpArg2(alHead(xaAirTermArgs(lt)))
						nextOp := nth(pidx, largs)
						if (!(numberp(c0) && alEq(xaAirVOpTag(nextOp), alSym("var")))) {
							return nil
						} else {
							inext := xaAirVOpArg1(nextOp)
							sp := xaWordZivSplitLatch(
								xaAirBlkInsts(lblk),
								0,
								alLen(xaAirBlkInsts(lblk)),
								ip,
								ib,
								inext,
								nil,
								nil,
								0,
								nil,
								nil,
								nil,
							)
							skipM := alPut(alPut(map[any]any{}, hbid, true), lbid, true)
							if ((sp == nil) ||
								alTruthy(xaWordZivOtherRefP(blocks, 0, nb, skipM, nth(3, sp))) ||
								alTruthy(xaWordZivOpsRefP(xaAirVOpArg2(fref), alPut(map[any]any{}, ib, true))) ||
								alTruthy(xaWordZivOpsRefP(xaWordZivListSet(largs, pidx, []any{alSym("imm-i"), 0}, nil), nth(3, sp)))) {
								return nil
							} else {
								return xaWordLoopZeroIvBuild(
									blocks,
									nb,
									hbid,
									pbid,
									lbid,
									hblk,
									pblk,
									lblk,
									ip,
									pidx,
									c0,
									lim,
									d1,
									i0,
									i1,
									ta,
									tref,
									fref,
									pargs,
									sp,
									valtbl,
									blkidx,
									bm,
									extra,
									used,
								)
							}
						}
					}
				}
			}
		}
	}
}

// Scan blocks `b..nb-1`, shifting eligible pure counted-loop IVs to zero-based `rem = i - L`.
// local
func xaWordLoopZeroIvScan(blocks []any, b int64, nb int64, blkidx any, valtbl any, inCnt any, fconsts any, bm any, extra any, used any) any {
	if (b >= nb) {
		return alCons(bm, extra)
	} else {
		r := xaWordLoopZeroIvTry(blocks, nb, b, blkidx, valtbl, inCnt, fconsts, bm, extra, used)
		if (r == nil) {
			return xaWordLoopZeroIvScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				valtbl,
				inCnt,
				fconsts,
				bm,
				extra,
				used,
			)
		} else {
			return xaWordLoopZeroIvScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				valtbl,
				inCnt,
				fconsts,
				nth(0, r),
				nth(1, r),
				nth(2, r),
			)
		}
	}
}

// Function-level driver applying zero-based trip-counter IV shifting across `fn`.
// local
func xaWordLoopZeroIvFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	valtbl := xaAirFnValtbl(fn)
	sc := xaWordLUnrollScanLm(blocks, 0, nb, blkidx, map[any]any{}, alPut(map[any]any{}, 0, 1))
	fc := xaWordZivFixConsts(blocks, 0, nb, map[any]any{})
	r := xaWordLoopZeroIvScan(
		blocks,
		0,
		nb,
		blkidx,
		valtbl,
		alTail(sc),
		fc,
		map[any]any{},
		nil,
		map[any]any{},
	)
	if (alLen(alHead(r)) == 0) {
		return fn
	} else {
		bl0 := xaAirOptHMergeBlks(blocks, 0, nb, alHead(r), nil)
		bl1 := func() any { if (alTail(r) == nil) { return bl0 }; return xaAirListToVec(xaAppendFast(xaWordZivV2l(bl0, 0, alLen(bl0), nil), reverse(alTail(r)))) }()
		return xaAirOptRebuildFn(fn, bl1)
	}
}

// Public post-loop-pass cleanup driver called at the end of `xa-air-opt-loop-fn`, verified by `xa-air-opt-loop-fn-ok-p`.
func xaWordLoopPostOpt(fn any) any {
	out := xaWordLoopZeroIvFn(xaWordLoopRematIvFn(xaAirOptLicmFn(xaWordLoopPairAddKFn(xaWordLoopPostIter(fn, 4)))))
	if alTruthy(xaAirOptLoopFnOkP(out)) {
		return out
	} else {
		return fn
	}
}

// Helper for `xa-word-loop-post-selftest`: parse one single-function AIR-L module, run `fn-op`, and return printed IR.
// local
func xaWordLoopStRun(src any, useBce any) any {
	pr := xaAirParseStr(src)
	if (!alTruthy(alHead(pr))) {
		return ""
	} else {
		fn0 := alHead(xaAirModFuncs(alTail(pr)))
		out := func() any { if alTruthy(useBce) { return xaWordLBceSarFn(fn0) }; return xaWordLoopPostOpt(fn0) }()
		return xaAirPrintFn(out)
	}
}

// Soundness self-test for zero-IV, unroll/BCE sar folding (`in-cnt[0] = 1`, `seen-fix`, `largs` ban) and `mv-exact`.
func xaWordLoopPostSelftest() any {
	z1 := xaWordLoopStRun(
		"(air-module m (func f ((i val (fix)) (m i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((i val (fix)) (m i64)) (= (ib i64) (l.val.bits i)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (m2 i64) (l.add m (i 1))) (jump entry inext m2))\n                  (block done () (= (c2 b1) (l.eq m (i 0))) (br c2 pre retblk))\n                  (block pre () (= (z val) (h.const (i 0)) (facts fix)) (jump entry z (i 1)))\n                  (block retblk () (ret m))))",
		nil,
	)
	z2 := xaWordLoopStRun(
		"(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t)) (jump hdr inext ib2))\n                  (block done () (ret k))))",
		nil,
	)
	z3 := xaWordLoopStRun(
		"(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (= (c1 val) (h.const (i 10)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (jump hdr c1 ib2))\n                  (block done () (ret k))))",
		nil,
	)
	zp := xaWordLoopStRun(
		"(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 1)))\n                  (block hdr ((ip val (fix)) (acc i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (acc2 i64) (l.add acc (i 13))) (jump hdr inext acc2))\n                  (block done () (ret acc))))",
		nil,
	)
	u1 := xaWordLoopStRun(
		"(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (lv i64) (l.sub lim (i 16))) (= (c b1) (l.lt x lv)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (= (g b1) (l.lt lv lim)) (br g (entry lim d) (done2 d)))\n                  (block done () (ret (i 0))) (block done2 ((r i64)) (ret r))))",
		nil,
	)
	b1 := xaWordLoopStRun(
		"(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (c b1) (l.lt x lim)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (jump entry lim d))\n                  (block done () (= (lc i64) (l.add lim (i 16))) (= (g b1) (l.gt lc lim)) (br g (entry lim x) retblk))\n                  (block retblk () (ret x))))",
		true,
	)
	mp := xaAirParseStr("(air-module m\n                  (func g ((x val)) -> (val val) (attrs noinline (effects div))\n                    (block entry ((x val)) (= (c val) (h.const (i 1))) (ret x c)))\n                  (func mid ((x val)) -> (val val) (attrs (effects div))\n                    (block entry ((x val)) (= (k b1) (h.null? x)) (br k fast slow))\n                    (block fast () (= (c val) (h.const (i 2))) (ret x c))\n                    (block slow () (tailcall (sym g) x)))\n                  (func top ((x val)) -> (val) (attrs (effects div))\n                    (block entry ((x val)) (= ((a val) (b val)) (call (sym mid) x) (attr mv-exact t)) (ret b))))")
	mo := func() any { if alTruthy(alHead(mp)) { return xaAirOptHMod(alTail(mp)) }; return alCons(nil, nil) }()
	mt := func() any { if alTruthy(alHead(mo)) { return xaAirPrintFn(nth(2, xaAirModFuncs(alTail(mo)))) }; return "" }()
	return ((stringFind(z1, "(l.lt ib (i 80))", 0) >= 0) &&
		(stringFind(z2, "(l.lt ib (i 80))", 0) >= 0) &&
		(stringFind(z3, "(l.lt ib (i 80))", 0) >= 0) &&
		(stringFind(zp, "(l.lt ib (i 0))", 0) >= 0) &&
		(stringFind(u1, "(l.sar x16 (i 3))", 0) >= 0) &&
		(stringFind(b1, "(l.sar x16 (i 3))", 0) >= 0) &&
		(stringFind(mt, "(call (sym g)", 0) >= 0) &&
		(stringFind(mt, "(attr mv-exact t)", 0) >= 0))
}

// True when a static `f64` data payload represents exact IEEE-754 `+0.0` (never `-0.0` or non-zero).
// local
func xaAirOptHF64PosZeroP(payload any) any {
	if f64p(payload) {
		return ((payload == 0.0) && alEqual(alStr(payload), "0.0"))
	} else if stringp(payload) {
		return (alEqual(payload, "0.0") || alEqual(payload, "0") || alEqual(payload, "+0.0"))
	} else {
		return nil
	}
}

// Records extra static-data metadata (`literal-vecs` and exact `+0.0` `f64-zeros`) into `data-kinds`.
// local
func xaAirOptHDkExtra(next any, acc any, name any, kind any, payload any) any {
	if (alEqual(kind, "vec") && vecp(payload)) {
		old := alGet(acc, alSym("literal-vecs"))
		return alPut(next, alSym("literal-vecs"), alPut(func() any { if (old == nil) { return map[any]any{} }; return old }(), name, payload))
	} else if (alEqual(kind, "f64") && alTruthy(xaAirOptHF64PosZeroP(payload))) {
		old := alGet(acc, alSym("f64-zeros"))
		return alPut(next, alSym("f64-zeros"), alPut(func() any { if (old == nil) { return map[any]any{} }; return old }(), name, true))
	} else {
		return next
	}
}

// Indexes static data kinds for cloning, boxed literal payloads, `+0.0` labels, and symbol escapes (`'data-esc`).
func xaAirOptHInlineBuildDataKinds(dataList any, acc any) any {
	if (dataList == nil) {
		return acc
	} else {
		d := alHead(dataList)
		name := alStr(nth(0, d))
		kind := alStr(nth(1, d))
		payload := nth(2, d)
		acc0 := func() any { if (alGet(acc, alSym("data-esc")) == nil) { return alPut(acc, alSym("data-esc"), xaAirIpa2ScanData(dataList, map[any]any{})) }; return acc }()
		next := alPut(acc0, name, kind)
		return xaAirOptHInlineBuildDataKinds(
			alTail(dataList),
			xaAirOptHDkExtra(next, acc0, name, kind, payload),
		)
	}
}

// Stamps `(attr f64-zero t)` onto `(h.const (data lbl))` instructions whose label is in `f0m`.
// local
func xaAirOptHStampF0Insts(insts []any, i int64, n int64, f0m any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		hit := (alEqual(opstr, "h.const") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")) &&
			alHas(f0m, alStr(xaAirVOpArg1(alHead(args)))) &&
			(!(alTruthy(xaAirVHasAttrP(attrs, "f64-zero")))))
		ins1 := func() any {
			if alTruthy(hit) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					args,
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					alCons([]any{"f64-zero", true}, attrs),
				)
			} else {
				return ins
			}
		}()
		nacc := func() any {
			if alTruthy(chg) {
				return alCons(ins1, acc)
			} else if alTruthy(hit) {
				return alCons(ins1, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		return xaAirOptHStampF0Insts(
			insts,
			alWrap((i + 1)),
			n,
			f0m,
			nacc,
			alOr(chg, func() any { return hit }),
		)
	}
}

// Applies `xa-air-opt-h-stamp-f0-insts` across blocks `b..nb-1`, returning `(blocks . changed)`.
// local
func xaAirOptHStampF0Blks(blocks []any, b int64, nb int64, f0m any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirOptHStampF0Insts(insts, 0, alLen(insts), f0m, nil, nil)
		nblk := func() any {
			if alTruthy(alTail(r)) {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirOptHStampF0Blks(
			blocks,
			alWrap((b + 1)),
			nb,
			f0m,
			alCons(nblk, acc),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// Stamps verified `+0.0` data attributes on `loop-opt` functions for branchless `fabs` shadow-box soundness.
// local
func xaAirOptHStampF0Fns(funcs any, orig any, f0m any, acc any, chg any) any {
	if (funcs == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return orig
		}
	} else {
		fn := alHead(funcs)
		ok := alAnd(
			xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"),
			func() any {
				return (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final"))))
			},
		)
		r := func() any { if alTruthy(ok) { return xaAirOptHStampF0Blks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), f0m, nil, nil) }; return nil }()
		fchg := alAnd((!(r == nil)), func() any { return alTail(r) })
		nfn := func() any { if alTruthy(fchg) { return xaAirOptRebuildFnBi(fn, alHead(r), xaAirFnBlkidx(fn)) }; return fn }()
		return xaAirOptHStampF0Fns(
			alTail(funcs),
			orig,
			f0m,
			alCons(nfn, acc),
			alOr(chg, func() any { return fchg }),
		)
	}
}

// Runs `-O2` multi-value return-slot fact stamping and exact `+0.0` `f64` data tagging with zero `-O1` allocation.
func xaAirOptHMvStampFnsDk(funcs any, dataKinds any) any {
	if (!alTruthy(xaAirOptParAnyLoopOptP(funcs))) {
		return funcs
	} else {
		f1 := xaAirOptHMvStampFns(funcs)
		f0m := func() any { if mapp(dataKinds) { return alGet(dataKinds, alSym("f64-zeros")) }; return nil }()
		if ((f0m == nil) || (alLen(f0m) == 0)) {
			return f1
		} else {
			return xaAirOptHStampF0Fns(f1, f1, f0m, nil, nil)
		}
	}
}

// ---------------------------------------------------------------------------- Bit-Exact `(l.sar x (i 3))`.
func xaAirS3InstUw(op any, as any, uwM any, valtbl any) int64 {
	if (alEqual(op, "l.ctz") || alEqual(op, "l.clz") || alEqual(op, "l.popcnt")) {
		return 7
	} else if (alEqual(op, "l.zext") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		st := xaAirVValType(xaAirVOpArg1(nth(1, as)), valtbl)
		if alTruthy(xaAirVTypeIsP(st, "i8")) {
			return 8
		} else if alTruthy(xaAirVTypeIsP(st, "i16")) {
			return 16
		} else if alTruthy(xaAirVTypeIsP(st, "i32")) {
			return 32
		} else {
			return 64
		}
	} else if (alEqual(op, "l.shr") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
		k := xaAirVOpArg1(nth(1, as))
		if (alTruthy(xaAirS3FixnumP(k)) && (k >= 1) && (k <= 63)) {
			return alWrap((64 - k))
		} else {
			return 64
		}
	} else if (alEqual(op, "l.and") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
		m := xaAirVOpArg1(nth(1, as))
		if ((!numberp(m)) || f64p(m) || (m < 0)) {
			return 64
		} else if (m <= 255) {
			return 8
		} else if (m <= 65535) {
			return 16
		} else if (m <= 4294967295) {
			return 32
		} else if (m <= 1152921504606846975) {
			return 60
		} else {
			return 64
		}
	} else if ((alEqual(op, "l.or") || alEqual(op, "l.xor")) &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		u0 := alGet(uwM, xaAirVOpArg1(nth(0, as)))
		u1 := alGet(uwM, xaAirVOpArg1(nth(1, as)))
		w0 := func() any { if ((!(u0 == nil)) && (u0 >= 0) && (u0 <= 64)) { return u0 }; return 64 }()
		w1 := func() any { if ((!(u1 == nil)) && (u1 >= 0) && (u1 <= 64)) { return u1 }; return 64 }()
		if (w0 > w1) {
			return w0
		} else {
			return w1
		}
	} else if (alEqual(op, "l.shl") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
		k := xaAirVOpArg1(nth(1, as))
		u0 := alGet(uwM, xaAirVOpArg1(nth(0, as)))
		w0 := func() any { if ((!(u0 == nil)) && (u0 >= 0) && (u0 <= 64)) { return u0 }; return 64 }()
		if (alTruthy(xaAirS3FixnumP(k)) && (k >= 0) && (k <= 63) && (alWrap((w0 + k)) < 64)) {
			return alWrap((w0 + k))
		} else {
			return 64
		}
	} else {
		return 64
	}
}

// True when `(l.sar (l.shl v (i 3)) (i 3)) === v` for all values of `v` (signed or unsigned <= 60 bits).
func xaAirS3Fits60P(v any, defM any, uwM any, valtbl any) any {
	u := alGet(uwM, v)
	return alOr(
		((!(u == nil)) && (u >= 0) && (u <= 60)),
		func() any {
			return func() any {
				ins := alGet(defM, v)
				if (ins == nil) {
					return nil
				} else {
					op := alStr(xaAirInstOp(ins))
					as := xaAirInstArgs(ins)
					return alOr(
						alAnd(
							alEqual(op, "l.sext"),
							func() any {
								return alAnd(
									pairp(as),
									func() any {
										return alAnd(
											pairp(alTail(as)),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(nth(1, as)), alSym("var")),
													func() any {
														return func() any {
															st := xaAirVValType(xaAirVOpArg1(nth(1, as)), valtbl)
															return alOr(
																xaAirVTypeIsP(st, "i32"),
																func() any {
																	return alOr(xaAirVTypeIsP(st, "i16"), func() any { return xaAirVTypeIsP(st, "i8") })
																},
															)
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
							return alAnd(
								alEqual(op, "l.sar"),
								func() any {
									return alAnd(
										pairp(as),
										func() any {
											return alAnd(
												pairp(alTail(as)),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")),
														func() any {
															return func() any {
																k := xaAirVOpArg1(nth(1, as))
																return alAnd(xaAirS3FixnumP(k), func() any { return ((k >= 3) && (k <= 63)) })
															}()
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
			}()
		},
	)
}

// Rewrite `(l.sar v (i 3))` in one block using intra-block `def-m`/`uw-m`.
func xaAirS3TryRw(v any, defM any, uwM any, valtbl any) any {
	ins := alGet(defM, v)
	if (ins == nil) {
		return nil
	} else {
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.shl") &&
			pairp(as) &&
			pairp(alTail(as)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
			x := xaAirVOpArg1(nth(0, as))
			k := xaAirVOpArg1(nth(1, as))
			ux := alGet(uwM, x)
			wx := func() any { if ((!(ux == nil)) && (ux >= 0) && (ux <= 64)) { return ux }; return 64 }()
			if (alEqual(k, 3) && alTruthy(xaAirS3Fits60P(x, defM, uwM, valtbl))) {
				return []any{alSym("copy"), x}
			} else if (alTruthy(xaAirS3FixnumP(k)) && (k > 3) && (k <= 60) && (alWrap((wx + k)) <= 63)) {
				return []any{alSym("shl"), x, alWrap((k - 3))}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// local
func xaAirS3RwInsts(insts []any, i int64, n int64, defM any, uwM any, valtbl any, pfx any, subM any, taken any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			chg,
			taken,
			subM,
		}
	} else {
		orig := alVecRef(insts, i)
		ins := func() any {
			if (alLen(subM) == 0) {
				return orig
			} else {
				return xaAirMkInst(
					xaAirInstDsts(orig),
					xaAirInstOp(orig),
					xaAirOptSubstOps(xaAirInstArgs(orig), subM, nil),
					xaAirInstFacts(orig),
					xaAirInstSrc(orig),
					xaAirInstAttrs(orig),
				)
			}
		}()
		subC := alOr(chg, func() any { return (!(alEq(orig, ins))) })
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil) && alEqual(alStr(xaAirVDstType(alHead(ds))), "i64"))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		isSar3 := alAnd(
			one,
			func() any {
				return (alEqual(op, "l.sar") &&
					pairp(as) &&
					pairp(alTail(as)) &&
					(alTail(alTail(as)) == nil) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), 3))
			},
		)
		r0 := func() any { if alTruthy(isSar3) { return xaAirS3TryOp(nth(0, as), defM, uwM, valtbl, 2) }; return nil }()
		baseAcc := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
		cr := func() any { if (!(r0 == nil)) { return nil }; return xaAirS3TryCmp(ins, op, ds, as, defM, uwM, valtbl, alCat(pfx, alStr(i)), taken, baseAcc) }()
		if ((!(r0 == nil)) && alEq(alHead(r0), alSym("copy"))) {
			xn := nth(1, r0)
			nins := xaAirMkInst(
				ds,
				"l.add",
				[]any{[]any{alSym("var"), xn}, []any{alSym("imm-i"), 0}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			ux := alGet(uwM, xn)
			return xaAirS3RwInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(defM, d0, nins),
				func() any { if (ux == nil) { return uwM }; return alPut(uwM, d0, ux) }(),
				valtbl,
				pfx,
				alPut(subM, d0, []any{alSym("var"), xn}),
				taken,
				alCons(nins, baseAcc),
				true,
			)
		} else if ((!(r0 == nil)) && alEq(alHead(r0), alSym("shl"))) {
			nins := xaAirMkInst(
				ds,
				"l.shl",
				[]any{[]any{alSym("var"), nth(1, r0)}, []any{alSym("imm-i"), nth(2, r0)}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			nw := xaAirS3InstUw("l.shl", xaAirInstArgs(nins), uwM, valtbl)
			return xaAirS3RwInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(defM, d0, nins),
				func() any { if (nw < 64) { return alPut(uwM, d0, nw) }; return uwM }(),
				valtbl,
				pfx,
				subM,
				taken,
				alCons(nins, baseAcc),
				true,
			)
		} else if ((!(r0 == nil)) && alEq(alHead(r0), alSym("bw"))) {
			ipfx := alCat(pfx, alStr(i))
			ea := xaAirS3EmitR(nth(2, r0), alCat(ipfx, "a"), valtbl, taken, baseAcc)
			eb := xaAirS3EmitR(nth(3, r0), alCat(ipfx, "b"), valtbl, nth(2, ea), nth(1, ea))
			nins := xaAirMkInst(
				ds,
				nth(1, r0),
				[]any{nth(0, ea), nth(0, eb)},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirS3RwInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(defM, d0, nins),
				uwM,
				valtbl,
				pfx,
				subM,
				nth(2, eb),
				alCons(nins, nth(1, eb)),
				true,
			)
		} else if (!(cr == nil)) {
			return xaAirS3RwInsts(
				insts,
				alWrap((i + 1)),
				n,
				defM,
				uwM,
				valtbl,
				pfx,
				subM,
				nth(1, cr),
				nth(0, cr),
				true,
			)
		} else {
			return xaAirS3RwInsts(
				insts,
				alWrap((i + 1)),
				n,
				defM,
				uwM,
				valtbl,
				pfx,
				subM,
				taken,
				func() any {
					if alTruthy(chg) {
						return alCons(ins, acc)
					} else if alTruthy(subC) {
						return alCons(ins, baseAcc)
					} else {
						return nil
					}
				}(),
				subC,
			)
		}
	}
}

// local
func xaAirS3RwBlks(blocks []any, b int64, nb int64, defM any, uwM any, valtbl any, taken any, subM any, acc any, chg any) any {
	if (b >= nb) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(),
			chg,
			subM,
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirS3RwInsts(
			insts,
			0,
			alLen(insts),
			defM,
			uwM,
			valtbl,
			alCat("_s3_", alStr(b), "_"),
			subM,
			taken,
			nil,
			nil,
		)
		tm0 := xaAirBlkTerm(blk)
		sm1 := nth(3, r)
		tm1 := func() any {
			if ((tm0 == nil) || (alLen(sm1) == 0)) {
				return tm0
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm0),
					xaAirOptSubstOps(xaAirTermArgs(tm0), sm1, nil),
					xaAirTermSrc(tm0),
					xaAirTermAttrs(tm0),
				)
			}
		}()
		bchg := alOr(nth(1, r), func() any { return (!(alEq(tm0, tm1))) })
		nblk := func() any {
			if alTruthy(bchg) {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					tm1,
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirS3RwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			defM,
			uwM,
			valtbl,
			nth(2, r),
			sm1,
			alCons(nblk, acc),
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Public entry: Bit-exact cross-block `(l.sar x 3)` / `l.cmp (l.shl x 3)` cancel + BCE pair merge + raw IV unbox.
func xaAirOptSar3CancelFn(fn0 any) any {
	fn := xaAirOptUnboxSarFn(xaAirOptBcePairFn(fn0))
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		vt := xaAirFnValtbl(fn)
		defM := xaAirS3CollectDefs(blocks, 0, nb, map[any]any{})
		uwM := xaAirS3PropUw(blocks, 3, map[any]any{}, vt)
		r := xaAirS3RwBlks(blocks, 0, nb, defM, uwM, vt, map[any]any{}, map[any]any{}, nil, nil)
		if (!(alTruthy(nth(1, r)))) {
			return fn
		} else {
			blks1 := nth(0, r)
			sm := nth(2, r)
			blks2 := func() any { if (alLen(sm) == 0) { return blks1 }; return xaAirOptApplySubstBlks(blks1, 0, nb, sm, nil) }()
			return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, blks2, xaAirFnBlkidx(fn)))
		}
	}
}

// Match an `i32` min/max `l.select` node (`tag-p = nil`, untagged `i64`), returning `('mm vop A B)` or nil.
func xaAirOptLvMmtI32Sel(b any, d int64, lp any, iv any, fx any) any {
	sa := func() any { if ((d > 0) && alEqual(xaAirOptLoopDefOp(b, fx), "l.select")) { return xaAirOptLoopDefArgs(b, fx) }; return nil }()
	cm := func() any { if (xaListLen(sa) == 3) { return xaAirOptLvMmtCmp(nth(0, sa), fx) }; return nil }()
	c0 := func() any { if (cm == nil) { return nil }; return nth(1, cm) }()
	c1 := func() any { if (cm == nil) { return nil }; return nth(2, cm) }()
	ta := func() any { if (cm == nil) { return nil }; return nth(1, sa) }()
	fa := func() any { if (cm == nil) { return nil }; return nth(2, sa) }()
	ct := func() any {
		if (cm == nil) {
			return nil
		} else if alTruthy(xaAirOptLvMmtSelSameP(ta, c0, lp, fx)) {
			return c0
		} else if alTruthy(xaAirOptLvMmtSelSameP(ta, c1, lp, fx)) {
			return c1
		} else {
			return nil
		}
	}()
	cf := func() any {
		if (ct == nil) {
			return nil
		} else if alTruthy(xaAirOptLvMmtSelSameP(fa, c0, lp, fx)) {
			return c0
		} else if alTruthy(xaAirOptLvMmtSelSameP(fa, c1, lp, fx)) {
			return c1
		} else {
			return nil
		}
	}()
	dir := func() any { if ((cf == nil) || alEqual(ct, cf)) { return nil }; return xaAirOptLvMmDir(nth(0, cm), c0, c1, ct, cf, true) }()
	na := func() any { if (dir == nil) { return nil }; return xaAirOptLvMmtI32(ta, alWrap((d - 1)), nil, lp, iv, fx) }()
	nb := func() any { if (na == nil) { return nil }; return xaAirOptLvMmtI32(fa, alWrap((d - 1)), nil, lp, iv, fx) }()
	if (nb == nil) {
		return nil
	} else {
		return []any{alSym("mm"), alHead(dir), na, nb}
	}
}

// `('mm vop A B)` of an `i32` diamond dm (children resolved by xa-air-opt-lv-mmt-i32 at depth d - 1), or nil.
func xaAirOptLvMmtI32Dm(dm any, d int64, lp any, iv any, fx any) any {
	ct := xaAirOptLvMmtCorr(nth(3, dm), nth(1, dm), nth(2, dm), fx)
	cf := xaAirOptLvMmtCorr(nth(4, dm), nth(1, dm), nth(2, dm), fx)
	dir := func() any { if ((ct == nil) || (cf == nil) || alEqual(ct, cf)) { return nil }; return xaAirOptLvMmDir(nth(0, dm), nth(1, dm), nth(2, dm), ct, cf, true) }()
	na := func() any { if (dir == nil) { return nil }; return xaAirOptLvMmtI32(ct, alWrap((d - 1)), true, lp, iv, fx) }()
	nb := func() any { if (na == nil) { return nil }; return xaAirOptLvMmtI32(cf, alWrap((d - 1)), true, lp, iv, fx) }()
	if (nb == nil) {
		return nil
	} else {
		return []any{alSym("mm"), alHead(dir), na, nb}
	}
}

// True when `bid` is a 3-inst `f64` rebox block of `anm` jumping to `jnm` with the fresh box, or returning it if `jnm` nil.
// local
func xaAirOptLvMvBoxBlkP(bid any, anm any, jnm any, blocks any) any {
	blk := func() any { if numberp(bid) { return alVecRef(blocks, bid) }; return nil }()
	ins := func() any { if (blk == nil) { return nil }; return xaAirBlkInsts(blk) }()
	term := func() any { if (blk == nil) { return nil }; return xaAirBlkTerm(blk) }()
	p := func() any { if ((!(ins == nil)) && (alLen(ins) == 3)) { return []any{alSym("var"), nth(0, alHead(xaAirInstDsts(alVecRef(ins, 0))))} }; return nil }()
	sa := func() any { if (p == nil) { return nil }; return xaAirInstArgs(alVecRef(ins, 1)) }()
	bx := func() any { if (p == nil) { return nil }; return []any{alSym("var"), nth(0, alHead(xaAirInstDsts(alVecRef(ins, 2))))} }()
	top := func() any { if (term == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(term)) }()
	tas := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	return alAnd(
		(!(p == nil)),
		func() any {
			return alAnd(
				(xaAirBlkParams(blk) == nil),
				func() any {
					return alAnd(
						alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 0))), "l.alloc"),
						func() any {
							return alAnd(
								alEqual(xaAirInstArgs(alVecRef(ins, 0)), []any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}}),
								func() any {
									return alAnd(
										alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 1))), "l.store"),
										func() any {
											return alAnd(
												(xaListLen(sa) == 4),
												func() any {
													return alAnd(
														pairp(nth(0, sa)),
														func() any {
															return alAnd(
																alEqual(alStr(nth(1, nth(0, sa))), "f64"),
																func() any {
																	return alAnd(
																		alEqual(nth(1, sa), p),
																		func() any {
																			return alAnd(
																				alEqual(xaAirOptLoopImm(nth(2, sa)), 8),
																				func() any {
																					return alAnd(
																						alEqual(nth(3, sa), []any{alSym("var"), anm}),
																						func() any {
																							return alAnd(
																								alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 2))), "l.tag"),
																								func() any {
																									return alAnd(
																										alEqual(xaAirInstArgs(alVecRef(ins, 2)), []any{p, []any{alSym("imm-i"), 5}}),
																										func() any {
																											return func() any {
																												if (jnm == nil) {
																													return (alEqual(top, "ret") && alEqual(tas, []any{bx}))
																												} else {
																													return alAnd(
																														alEqual(top, "jump"),
																														func() any {
																															return alAnd(
																																(xaListLen(tas) == 1),
																																func() any {
																																	return alAnd(
																																		xaAirOptLoopRefP(alHead(tas)),
																																		func() any {
																																			return (alEqual(nth(1, alHead(tas)), jnm) && alEqual(nth(2, alHead(tas)), []any{bx}))
																																		},
																																	)
																																},
																															)
																														},
																													)
																												}
																											}()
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

// Walk a `raw-mv` exit chain from block `bid` collecting `(c-name . u-name)` pairs into `acc` (depth <= 6); else nil.
// local
func xaAirOptLvMvExitWalk(bid any, blocks any, blkidx any, hps any, d int64, acc any) any {
	blk := func() any { if (numberp(bid) && (d <= 6)) { return alVecRef(blocks, bid) }; return nil }()
	ins := func() any { if (blk == nil) { return nil }; return xaAirBlkInsts(blk) }()
	term := func() any { if (blk == nil) { return nil }; return xaAirBlkTerm(blk) }()
	top := func() any { if (term == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(term)) }()
	ta := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (blk == nil) {
		return nil
	} else if ((alLen(ins) == 0) && alEqual(top, "ret")) {
		return acc
	} else if ((alLen(ins) == 2) &&
		alEqual(top, "br") &&
		(xaListLen(ta) == 3) &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 0))), "l.val.bits") &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 1))), "l.eq") &&
		alTruthy(xaAirOptLicmVarP(alHead(xaAirInstArgs(alVecRef(ins, 0))))) &&
		alEqual(xaAirInstArgs(alVecRef(ins, 1)), []any{
			[]any{alSym("var"), nth(0, alHead(xaAirInstDsts(alVecRef(ins, 0))))},
			[]any{alSym("imm-i"), 7},
		}) &&
		alEqual(nth(0, ta), []any{alSym("var"), nth(0, alHead(xaAirInstDsts(alVecRef(ins, 1))))}) &&
		alTruthy(xaAirOptLoopRefP(nth(1, ta))) &&
		alTruthy(xaAirOptLoopRefP(nth(2, ta))) &&
		(nth(2, nth(1, ta)) == nil)) {
		cnm := nth(1, alHead(xaAirInstArgs(alVecRef(ins, 0))))
		bbid := alGet(blkidx, nth(1, nth(1, ta)))
		jnm := nth(1, nth(2, ta))
		jbid := alGet(blkidx, jnm)
		jargs := nth(2, nth(2, ta))
		bblk := func() any { if numberp(bbid) { return alVecRef(blocks, bbid) }; return nil }()
		bins := func() any { if (bblk == nil) { return nil }; return xaAirBlkInsts(bblk) }()
		uop := func() any { if ((!(bins == nil)) && (alLen(bins) == 3)) { return nth(3, xaAirInstArgs(alVecRef(bins, 1))) }; return nil }()
		unm := func() any { if alTruthy(xaAirOptLicmVarP(uop)) { return nth(1, uop) }; return nil }()
		if ((unm == nil) || (!numberp(jbid))) {
			return nil
		} else if (alEqual(jargs, []any{[]any{alSym("var"), cnm}}) &&
			(xaListLen(xaAirBlkParams(alVecRef(blocks, jbid))) == 1) &&
			alTruthy(xaAirOptLvMvBoxBlkP(bbid, unm, jnm, blocks))) {
			return xaAirOptLvMvExitWalk(jbid, blocks, blkidx, hps, alWrap((d + 1)), alCons(alCons(cnm, unm), acc))
		} else if ((jargs == nil) &&
			alTruthy(xaAirOptLvRetBlkP(jbid, []any{alSym("var"), cnm}, blocks)) &&
			alTruthy(xaAirOptLvMvBoxBlkP(bbid, unm, nil, blocks))) {
			return alCons(alCons(cnm, unm), acc)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Count operand occurrences of `cv` across blocks OUTSIDE `body` set.
// local
func xaAirOptLvOutUses(blocks any, b int64, nb int64, body any, cv any, acc int64) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		return xaAirOptLvOutUses(
			blocks,
			alWrap((b + 1)),
			nb,
			body,
			cv,
			func() any {
				if alHas(body, b) {
					return acc
				} else {
					return xaAirOptLvTermUses(
						func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }(),
						cv,
						xaAirOptLvInstUses(insts, 0, alLen(insts), cv, acc),
					)
				}
			}(),
		)
	}
}

// Validate `(cnm . unm)` pairs from exit walk against header params and preheader entry: map `cidx -> uidx`.
// local
func xaAirOptLvMvCacheVal(prs any, hps any, lp any, iv any, fx any, m any) any {
	if (prs == nil) {
		return m
	} else {
		cnm := alHead(alHead(prs))
		unm := alTail(alHead(prs))
		cidx := xaAirOptLoopParamIdx(hps, cnm, 0)
		uidx := xaAirOptLoopParamIdx(hps, unm, 0)
		blocks := alVecRef(fx, 0)
		nb := alLen(blocks)
		pc := func() any { if (cidx >= 0) { return nth(cidx, alVecRef(lp, 7)) }; return nil }()
		pu := func() any { if (uidx >= 0) { return nth(uidx, alVecRef(lp, 7)) }; return nil }()
		la := func() any { if (pu == nil) { return nil }; return xaAirOptLoopDefArgs(pu, fx) }()
		preOk := alOr(
			(alEqual(xaAirOptLoopDefOp(pc, fx), "h.const") &&
				alEqual(xaAirOptLoopDefArgs(pc, fx), []any{[]any{alSym("imm-nil")}})),
			func() any {
				return alAnd(
					xaAirOptLicmVarP(pc),
					func() any {
						return (alEqual(xaAirOptLoopDefOp(pu, fx), "l.load") &&
							(xaListLen(la) == 3) &&
							pairp(nth(0, la)) &&
							alEqual(alStr(nth(1, nth(0, la))), "f64") &&
							alEqual(nth(1, la), pc) &&
							alEqual(xaAirOptLoopImm(nth(2, la)), 3))
					},
				)
			},
		)
		ivIdx := func() any { if (iv == nil) { return -1 }; return alVecRef(iv, 0) }()
		outU := func() any {
			if ((cidx >= 0) &&
				(uidx >= 0) &&
				(!(cidx == ivIdx)) &&
				(!(uidx == ivIdx)) &&
				alEqual(nth(1, nth(cidx, hps)), "val") &&
				alEqual(nth(1, nth(uidx, hps)), "f64") &&
				alTruthy(preOk)) {
				return xaAirOptLvOutUses(blocks, 0, nb, alVecRef(lp, 1), []any{alSym("var"), cnm}, 0)
			} else {
				return -1
			}
		}()
		return xaAirOptLvMvCacheVal(
			alTail(prs),
			hps,
			lp,
			iv,
			fx,
			func() any { if (outU == 2) { return alPut(m, cidx, uidx) }; return m }(),
		)
	}
}

// Extract the exit `blk-ref` of header `H` (from `iv` if given, else the `br` arm outside `lp`'s body set).
// local
func xaAirOptLvMvEref(lp any, iv any, fx any) any {
	if (!(iv == nil)) {
		return alVecRef(iv, 7)
	} else {
		tm := xaAirBlkTerm(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
		ta := func() any { if ((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		r1 := func() any { if (xaListLen(ta) == 3) { return nth(1, ta) }; return nil }()
		r2 := func() any { if (xaListLen(ta) == 3) { return nth(2, ta) }; return nil }()
		b1 := func() any { if alTruthy(xaAirOptLoopRefP(r1)) { return alGet(alVecRef(fx, 1), nth(1, r1)) }; return nil }()
		b2 := func() any { if alTruthy(xaAirOptLoopRefP(r2)) { return alGet(alVecRef(fx, 1), nth(1, r2)) }; return nil }()
		if (numberp(b1) && (!(alHas(alVecRef(lp, 1), b1)))) {
			return r1
		} else if (numberp(b2) && (!(alHas(alVecRef(lp, 1), b2)))) {
			return r2
		} else {
			return nil
		}
	}
}

// Proven lazy-rebox `f64` cache map `cidx -> uidx` of loop `lp` (supports 1..6 `(values f64 ...)` exit chains).
func xaAirOptLvMvCacheMap(lp any, iv any, fx any) any {
	eref := xaAirOptLvMvEref(lp, iv, fx)
	eb := func() any { if ((!(eref == nil)) && (nth(2, eref) == nil)) { return alGet(alVecRef(fx, 1), nth(1, eref)) }; return nil }()
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	eblk := func() any { if numberp(eb) { return alVecRef(alVecRef(fx, 0), eb) }; return nil }()
	prs := func() any { if ((!(eblk == nil)) && (xaAirBlkParams(eblk) == nil)) { return xaAirOptLvMvExitWalk(eb, alVecRef(fx, 0), alVecRef(fx, 1), hps, 0, nil) }; return nil }()
	return xaAirOptLvMvCacheVal(prs, hps, lp, iv, fx, map[any]any{})
}

// True when every attr in `ats` is an `alloc-batch-*` hint safe to strip when a batch member is deleted.
// local
func xaAirOptLvAllocAttrsOkP(ats any) any {
	if (ats == nil) {
		return true
	} else if (pairp(alHead(ats)) &&
		alTruthy(func() any {
			k := alStr(alHead(alHead(ats)))
			return (alEqual(k, "alloc-batch-total") || alEqual(k, "alloc-batch-member"))
		}())) {
		return xaAirOptLvAllocAttrsOkP(alTail(ats))
	} else {
		return nil
	}
}

// Strip `alloc-batch-*` attrs from `ats` so surviving `l.alloc`s in the block keep standalone heap-limit checks.
// local
func xaAirOptLvStripBatch(ats any, acc any) any {
	if (ats == nil) {
		return reverse(acc)
	} else if (pairp(alHead(ats)) &&
		alTruthy(func() any {
			k := alStr(alHead(alHead(ats)))
			return (alEqual(k, "alloc-batch-total") || alEqual(k, "alloc-batch-member"))
		}())) {
		return xaAirOptLvStripBatch(alTail(ats), acc)
	} else {
		return xaAirOptLvStripBatch(alTail(ats), alCons(alHead(ats), acc))
	}
}

// Match a fresh 16-byte `f64` box `(alloc 16 4312; store f64 +8 fv; tag 5)` defining `rnm`: `(list pnm fv bid)` or nil.
// local
func xaAirOptLvBoxTriple(rnm any, lp any, fx any) any {
	blocks := alVecRef(fx, 0)
	nb := alLen(blocks)
	tins := xaAirOptLoopDef(rnm, fx)
	ta := func() any { if ((!(tins == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(tins)), "l.tag")) { return xaAirInstArgs(tins) }; return nil }()
	pnm := func() any {
		if ((xaListLen(ta) == 2) &&
			alTruthy(xaAirOptLicmVarP(nth(0, ta))) &&
			alEqual(xaAirOptLoopImm(nth(1, ta)), 5)) {
			return nth(1, nth(0, ta))
		} else {
			return nil
		}
	}()
	ains := func() any { if (pnm == nil) { return nil }; return xaAirOptLoopDef(pnm, fx) }()
	asite := func() any { if (pnm == nil) { return nil }; return xaAirOptLicmSite(pnm, alVecRef(fx, 2), blocks) }()
	tsite := func() any { if (pnm == nil) { return nil }; return xaAirOptLicmSite(rnm, alVecRef(fx, 2), blocks) }()
	if (!((!(ains == nil)) &&
		pairp(asite) &&
		pairp(tsite) &&
		(nth(0, asite) == nth(0, tsite)) &&
		alHas(alVecRef(lp, 1), nth(0, asite)) &&
		alTruthy(xaAirOptLvAllocAttrsOkP(xaAirInstAttrs(ains))) &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(ains)), "l.alloc") &&
		alEqual(xaAirInstArgs(ains), []any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}}) &&
		(xaAirOptLvVarUses(blocks, 0, nb, []any{alSym("var"), pnm}, 0) == 2))) {
		return nil
	} else {
		fv := xaAirOptLvBoxFindSt(xaAirBlkInsts(alVecRef(blocks, nth(0, asite))), 0, pnm)
		if (fv == nil) {
			return nil
		} else {
			return []any{pnm, fv, nth(0, asite)}
		}
	}
}

// Find `(l.store (type f64) (var pnm) (i 8) fv)` in `insts[i..)` returning `fv` (var of type `f64`), else nil.
// local
func xaAirOptLvBoxFindSt(insts any, i int64, pnm any) any {
	if (i >= alLen(insts)) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		sa := xaAirInstArgs(ins)
		if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.store") &&
			(xaListLen(sa) == 4) &&
			pairp(nth(0, sa)) &&
			alEqual(alStr(nth(1, nth(0, sa))), "f64") &&
			alEqual(nth(1, sa), []any{alSym("var"), pnm}) &&
			alEqual(xaAirOptLoopImm(nth(2, sa)), 8) &&
			alTruthy(xaAirOptLicmVarP(nth(3, sa)))) {
			return nth(3, sa)
		} else {
			return xaAirOptLvBoxFindSt(insts, alWrap((i + 1)), pnm)
		}
	}
}

// True when no instruction or block param in `blocks[b..nb)` holds a fact naming any var in `drop-m`.
// local
func xaAirOptLvFactsCleanP(blocks any, b int64, nb int64, dropM any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		return alAnd(
			xaAirOptLvPfactsCleanP(xaAirBlkParams(blk), dropM),
			func() any {
				return alAnd(
					xaAirOptLvIfactsCleanP(iv, 0, alLen(iv), dropM),
					func() any {
						return xaAirOptLvFactsCleanP(blocks, alWrap((b + 1)), nb, dropM)
					},
				)
			},
		)
	}
}

// True when no param fact in `ps` references a var in `drop-m`.
// local
func xaAirOptLvPfactsCleanP(ps any, dropM any) any {
	if (ps == nil) {
		return true
	} else {
		return alAnd(
			xaAirOptLvFlistCleanP(xaAirVParamFacts(alHead(ps)), dropM),
			func() any {
				return xaAirOptLvPfactsCleanP(alTail(ps), dropM)
			},
		)
	}
}

// True when no instruction fact in `iv[i..n)` references a var in `drop-m`.
// local
func xaAirOptLvIfactsCleanP(iv any, i int64, n int64, dropM any) any {
	if (i >= n) {
		return true
	} else {
		return alAnd(
			xaAirOptLvFlistCleanP(xaAirInstFacts(alVecRef(iv, i)), dropM),
			func() any {
				return xaAirOptLvIfactsCleanP(iv, alWrap((i + 1)), n, dropM)
			},
		)
	}
}

// True when no compound fact in `fs` (e.g. `(len-of v)`) names a var in `drop-m`.
// local
func xaAirOptLvFlistCleanP(fs any, dropM any) any {
	if (fs == nil) {
		return true
	} else if (pairp(alHead(fs)) &&
		pairp(alTail(alHead(fs))) &&
		stringp(nth(1, alHead(fs))) &&
		alHas(dropM, nth(1, alHead(fs)))) {
		return nil
	} else {
		return xaAirOptLvFlistCleanP(alTail(fs), dropM)
	}
}

// Collect all `(l.load (type f64) (var bp) (i 3))` dst names in `blocks[b..nb)` into `lm`; nil if any has facts/attrs.
// local
func xaAirOptLvF64Lds(blocks any, b int64, nb int64, bp any, lm any) any {
	if (b >= nb) {
		return lm
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirOptLvF64LdsI(iv, 0, alLen(iv), bp, lm)
		if (r == nil) {
			return nil
		} else {
			return xaAirOptLvF64Lds(blocks, alWrap((b + 1)), nb, bp, r)
		}
	}
}

// Scan `iv[i..n)` for `(l.load (type f64) (var bp) (i 3))` instructions, adding dst names to `lm`.
// local
func xaAirOptLvF64LdsI(iv any, i int64, n int64, bp any, lm any) any {
	if (i >= n) {
		return lm
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.load") &&
			(xaListLen(as) == 3) &&
			pairp(nth(0, as)) &&
			alEqual(alStr(nth(1, nth(0, as))), "f64") &&
			alEqual(nth(1, as), []any{alSym("var"), bp}) &&
			alEqual(xaAirOptLoopImm(nth(2, as)), 3) &&
			pairp(ds) &&
			(alTail(ds) == nil)) {
			if ((!(xaAirInstFacts(ins) == nil)) || (!(xaAirInstAttrs(ins) == nil))) {
				return nil
			} else {
				return xaAirOptLvF64LdsI(iv, alWrap((i + 1)), n, bp, alPut(lm, nth(0, alHead(ds)), true))
			}
		} else {
			return xaAirOptLvF64LdsI(iv, alWrap((i + 1)), n, bp, lm)
		}
	}
}

// Drop instructions whose dst is in `dd` or which are `(l.store ... (var pnm) ...)` from `iv[i..n)`.
// local
func xaAirOptLvUnboxDropI(iv any, i int64, n int64, dd any, pnm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		iop := xaAirOptLicmOpstr(xaAirInstOp(ins))
		dropP := ((pairp(ds) && alHas(dd, nth(0, alHead(ds)))) ||
			((!(pnm == nil)) &&
				alEqual(iop, "l.store") &&
				(xaListLen(as) == 4) &&
				alEqual(nth(1, as), []any{alSym("var"), pnm})))
		ins2 := func() any {
			if ((!alTruthy(dropP)) && alEqual(iop, "l.alloc") && pairp(xaAirInstAttrs(ins))) {
				return xaAirMkInst(
					ds,
					xaAirInstOp(ins),
					as,
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirOptLvStripBatch(xaAirInstAttrs(ins), nil),
				)
			} else {
				return ins
			}
		}()
		return xaAirOptLvUnboxDropI(
			iv,
			alWrap((i + 1)),
			n,
			dd,
			pnm,
			func() any { if alTruthy(dropP) { return acc }; return alCons(ins2, acc) }(),
		)
	}
}

// Rewrite terminator args `as`, replacing arg `k` of any `blk-ref` targeting `hnm` with `nv`.
// local
func xaAirOptLvUnboxRwTa(as any, hnm any, k int64, nv any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else {
		a := alHead(as)
		return xaAirOptLvUnboxRwTa(
			alTail(as),
			hnm,
			k,
			nv,
			alCons(func() any { if (alTruthy(xaAirOptLoopRefP(a)) && alEqual(nth(1, a), hnm)) { return []any{alSym("blk-ref"), hnm, xaAirOptLvSetNth(nth(2, a), k, nv, 0, nil)} }; return a }(), acc),
		)
	}
}

// Replace operand `oldv` with `newv` in a flat operand list `as`.
// local
func xaAirOptLvUnboxRwRet(as any, oldv any, newv any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLvUnboxRwRet(
			alTail(as),
			oldv,
			newv,
			alCons(func() any { if alEqual(alHead(as), oldv) { return newv }; return alHead(as) }(), acc),
		)
	}
}

// Find single external `ret` block id returning `(var bp)` once: returns `bid` or `-1` (none) or `-2` (multiple).
// local
func xaAirOptLvUnboxFindRet(blocks any, b int64, nb int64, body any, bp any, found int64) any {
	if (b >= nb) {
		return found
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		cnt := func() any { if ((!(alHas(body, b))) && (!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret")) { return xaAirOptLvFlatUses(xaAirTermArgs(tm), []any{alSym("var"), bp}, 0) }; return 0 }()
		if (cnt == 0) {
			return xaAirOptLvUnboxFindRet(blocks, alWrap((b + 1)), nb, body, bp, found)
		} else if ((cnt == 1) && (found < 0)) {
			return xaAirOptLvUnboxFindRet(blocks, alWrap((b + 1)), nb, body, bp, b)
		} else {
			return -2
		}
	}
}

// Rewrite one block for Pattern 1A boxed-`f64` unboxing (`info = #(hb pb lb rb k hnm bp bpu inu rbp rbx pa fv dd pnm)`).
// local
func xaAirOptLvUnbox1aBlk(blk any, b int64, info any) any {
	hb := alVecRef(info, 0)
	pb := alVecRef(info, 1)
	lb := alVecRef(info, 2)
	rb := alVecRef(info, 3)
	k := alVecRef(info, 4)
	hnm := alVecRef(info, 5)
	bp := alVecRef(info, 6)
	bpu := alVecRef(info, 7)
	inu := alVecRef(info, 8)
	rbp := alVecRef(info, 9)
	rbx := alVecRef(info, 10)
	ps := func() any { if (b == hb) { return xaAirOptLvSetNth(xaAirBlkParams(blk), k, []any{bpu, "f64", nil}, 0, nil) }; return xaAirBlkParams(blk) }()
	iv0 := xaAirOptLvUnboxDropI(
		xaAirBlkInsts(blk),
		0,
		alLen(xaAirBlkInsts(blk)),
		alVecRef(info, 13),
		alVecRef(info, 14),
		nil,
	)
	iv := func() any {
		if (b == pb) {
			return xaAirOptLicmVecAppend(
				iv0,
				0,
				alLen(iv0),
				[]any{
					xaAirMkInst(
						[]any{[]any{inu, "f64"}},
						"l.load",
						[]any{[]any{alSym("imm-type"), "f64"}, alVecRef(info, 11), []any{alSym("imm-i"), 3}},
						nil,
						nil,
						nil,
					),
				},
				nil,
			)
		} else if ((rb >= 0) && (b == rb)) {
			return xaAirOptLicmVecAppend(
				iv0,
				0,
				alLen(iv0),
				[]any{
					xaAirMkInst(
						[]any{[]any{rbp, "ptr"}},
						"l.alloc",
						[]any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						nil,
						"l.store",
						[]any{
							[]any{alSym("imm-type"), "f64"},
							[]any{alSym("var"), rbp},
							[]any{alSym("imm-i"), 8},
							[]any{alSym("var"), bpu},
						},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{rbx, "val"}},
						"l.tag",
						[]any{[]any{alSym("var"), rbp}, []any{alSym("imm-i"), 5}},
						nil,
						nil,
						nil,
					),
				},
				nil,
			)
		} else {
			return iv0
		}
	}()
	tm0 := xaAirBlkTerm(blk)
	ta := func() any { if (tm0 == nil) { return nil }; return xaAirTermArgs(tm0) }()
	tm := func() any {
		if ((b == pb) && (!(tm0 == nil))) {
			return xaAirMkTerm(
				xaAirTermOp(tm0),
				xaAirOptLvUnboxRwTa(ta, hnm, k, []any{alSym("var"), inu}, nil),
				xaAirTermSrc(tm0),
				xaAirTermAttrs(tm0),
			)
		} else if ((b == lb) && pairp(ta) && alTruthy(xaAirOptLoopRefP(alHead(ta)))) {
			return xaAirOptLoopJump(
				[]any{
					alSym("blk-ref"),
					hnm,
					xaAirOptLvSetNth(nth(2, alHead(ta)), k, alVecRef(info, 12), 0, nil),
				},
			)
		} else if ((rb >= 0) && (b == rb) && (!(tm0 == nil))) {
			return xaAirMkTerm(
				"ret",
				xaAirOptLvUnboxRwRet(ta, []any{alSym("var"), bp}, []any{alSym("var"), rbx}, nil),
				xaAirTermSrc(tm0),
				xaAirTermAttrs(tm0),
			)
		} else {
			return tm0
		}
	}()
	return xaAirMkBlk(b, xaAirBlkName(blk), ps, iv, tm, xaAirBlkAttrs(blk))
}

// Try Pattern 1A unboxing on header param `k` of canonical loop `lp` (`jump` or `br` preheader; optional exit `ret` rebox).
// local
func xaAirOptLvUnbox1aParam(fn any, fx any, lp any, hps any, k int64) any {
	if (hps == nil) {
		return nil
	} else {
		p := alHead(hps)
		bp := nth(0, p)
		pre := alVecRef(lp, 4)
		blocks := alVecRef(fx, 0)
		nb := alLen(blocks)
		pblk := func() any { if numberp(pre) { return alVecRef(blocks, pre) }; return nil }()
		ptm := func() any { if (pblk == nil) { return nil }; return xaAirBlkTerm(pblk) }()
		ptop := func() any { if (ptm == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(ptm)) }()
		preArg := nth(k, alVecRef(lp, 7))
		latArg := nth(k, alVecRef(lp, 6))
		rnm := func() any { if alTruthy(xaAirOptLicmVarP(latArg)) { return nth(1, latArg) }; return nil }()
		ok0 := alAnd(
			alEqual(nth(1, p), "val"),
			func() any {
				return alAnd(
					(alEqual(ptop, "jump") || alEqual(ptop, "br")),
					func() any {
						return alAnd(
							xaAirOptLicmVarP(preArg),
							func() any {
								return alAnd(
									(!(rnm == nil)),
									func() any {
										return alAnd(
											xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1, preArg), alVecRef(fx, 2)), "f64"),
											func() any {
												return (xaAirOptLvVarUses(blocks, 0, nb, []any{alSym("var"), rnm}, 0) == 1)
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
		bt := func() any { if alTruthy(ok0) { return xaAirOptLvBoxTriple(rnm, lp, fx) }; return nil }()
		lds := func() any { if (bt == nil) { return nil }; return xaAirOptLvF64Lds(blocks, 0, nb, bp, map[any]any{}) }()
		rb := func() any { if (lds == nil) { return -2 }; return xaAirOptLvUnboxFindRet(blocks, 0, nb, alVecRef(lp, 1), bp, -1) }()
		rbOk := alOr(
			(rb < 0),
			func() any {
				return alAnd(
					xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, alVecRef(lp, 0))), "lv-bce-fh"),
					func() any {
						return xaAirOptLvClosedOrTrapP(
							alVecRef(lp, 2),
							alVecRef(lp, 0),
							alVecRef(lp, 1),
							blocks,
							alVecRef(fx, 1),
						)
					},
				)
			},
		)
		ok := alAnd(
			(!(lds == nil)),
			func() any {
				return alAnd(
					(alLen(lds) > 0),
					func() any {
						return alAnd(
							(!(rb == -2)),
							func() any {
								return alAnd(
									rbOk,
									func() any {
										return alAnd(
											(alWrap((alLen(lds) + func() any { if (rb >= 0) { return 1 }; return 0 }())) == xaAirOptLvVarUses(blocks, 0, nb, []any{alSym("var"), bp}, 0)),
											func() any {
												return alAnd(
													alEqual(xaAirOptLicmTypeOf(nth(1, nth(1, bt)), alVecRef(fx, 2)), "f64"),
													func() any {
														return xaAirOptLvFactsCleanP(
															blocks,
															0,
															nb,
															alPut(alPut(alPut(map[any]any{}, bp, true), rnm, true), nth(0, bt), true),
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
		if (!alTruthy(ok)) {
			return xaAirOptLvUnbox1aParam(fn, fx, lp, alTail(hps), alWrap((k + 1)))
		} else {
			vt := alVecRef(fx, 2)
			bpu := xaAirOptLicmFresh("lv_uf", "_", k, vt, map[any]any{})
			t1 := alPut(map[any]any{}, bpu, true)
			inu := xaAirOptLicmFresh("lv_ui", "_", k, vt, t1)
			t2 := alPut(t1, inu, true)
			rbp := xaAirOptLicmFresh("lv_up", "_", k, vt, t2)
			rbx := xaAirOptLicmFresh("lv_ub", "_", k, vt, alPut(t2, rbp, true))
			dd := alPut(alPut(lds, nth(0, bt), true), rnm, true)
			sm := xaAirOptLvUnboxSm(mapKeys(lds), []any{alSym("var"), bpu}, map[any]any{})
			info := []any{
				alVecRef(lp, 0),
				pre,
				alVecRef(lp, 3),
				rb,
				k,
				alVecRef(lp, 5),
				bp,
				bpu,
				inu,
				rbp,
				rbx,
				preArg,
				nth(1, bt),
				dd,
				nth(0, bt),
			}
			blks1 := xaAirOptLvUnbox1aBlks(blocks, 0, nb, info, nil)
			blks2 := xaAirOptApplySubstBlks(blks1, 0, nb, sm, nil)
			nfn := xaAirOptRebuildFn(fn, blks2)
			if alTruthy(xaAirOptLoopFnOkP(nfn)) {
				return nfn
			} else {
				return nil
			}
		}
	}
}

// Build substitution map mapping every key in `ks` to `v`.
// local
func xaAirOptLvUnboxSm(ks any, v any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirOptLvUnboxSm(alTail(ks), v, alPut(m, alHead(ks), v))
	}
}

// Map `xa-air-opt-lv-unbox-1a-blk` over `blocks[b..nb)`.
// local
func xaAirOptLvUnbox1aBlks(blocks any, b int64, nb int64, info any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptLvUnbox1aBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			info,
			alCons(xaAirOptLvUnbox1aBlk(alVecRef(blocks, b), b, info), acc),
		)
	}
}

// Count `(l.select c rnm cnm)` uses of `rnm = box(fv)` matching `unm`'s update in `lset`.
// local
func xaAirOptLv1bSelCnt(blocks any, b int64, nb int64, rnm any, fv any, lset any, fx any, cnt int64) any {
	if (b >= nb) {
		return cnt
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		c1 := xaAirOptLv1bSelI(iv, 0, alLen(iv), rnm, fv, lset, fx, cnt)
		return xaAirOptLv1bSelCnt(blocks, alWrap((b + 1)), nb, rnm, fv, lset, fx, c1)
	}
}

// Scan `iv[i..n)` for `l.select` instructions whose dst is in `lset` and whose condition/value match `unm`'s latch arg.
// local
func xaAirOptLv1bSelI(iv any, i int64, n int64, rnm any, fv any, lset any, fx any, cnt int64) any {
	if (i >= n) {
		return cnt
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return nth(0, alHead(ds)) }; return nil }()
		ent := func() any {
			if ((!(dn == nil)) &&
				alHas(lset, dn) &&
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.select") &&
				(xaListLen(as) == 3)) {
				return alGet(lset, dn)
			} else {
				return nil
			}
		}()
		rt := (pairp(ent) &&
			alEqual(nth(1, as), []any{alSym("var"), rnm}) &&
			alEqual(nth(2, as), []any{alSym("var"), nth(0, ent)}))
		rf := (pairp(ent) &&
			alEqual(nth(2, as), []any{alSym("var"), rnm}) &&
			alEqual(nth(1, as), []any{alSym("var"), nth(0, ent)}))
		hit := alAnd(
			alOr(rt, func() any { return rf }),
			func() any {
				return xaAirOptLvCacheSelMatchP(nth(0, as), rt, fv, nth(1, ent), nth(2, ent), fx)
			},
		)
		return xaAirOptLv1bSelI(
			iv,
			alWrap((i + 1)),
			n,
			rnm,
			fv,
			lset,
			fx,
			func() any { if alTruthy(hit) { return alWrap((cnt + 1)) }; return cnt }(),
		)
	}
}

// Build map `lnm -> (cnm unm ula)` of single-use cache latch vars whose cache param `cnm` has only 3 total uses.
// local
func xaAirOptLv1bSets(cks any, cm any, hps any, lp any, blocks any, nb any, lset any) any {
	if (cks == nil) {
		return lset
	} else {
		ci := alHead(cks)
		cnm := nth(0, nth(ci, hps))
		ui := alGet(cm, ci)
		la := nth(ci, alVecRef(lp, 6))
		lnm := func() any { if alTruthy(xaAirOptLicmVarP(la)) { return nth(1, la) }; return nil }()
		l1 := func() any {
			if ((!(lnm == nil)) &&
				(xaAirOptLvVarUses(blocks, 0, nb, la, 0) == 1) &&
				(xaAirOptLvVarUses(blocks, 0, nb, []any{alSym("var"), cnm}, 0) == 3)) {
				return alPut(lset, lnm, []any{cnm, nth(0, nth(ui, hps)), nth(ui, alVecRef(lp, 6))})
			} else {
				return lset
			}
		}()
		return xaAirOptLv1bSets(alTail(cks), cm, hps, lp, blocks, nb, l1)
	}
}

// Try Pattern 1B lazy-cache `l.alloc` elimination on body blocks `bids` of loop `lp`: returns rewritten `fn` or nil.
// local
func xaAirOptLvUnbox1bBids(bids any, fn any, fx any, lp any, lset any) any {
	if (bids == nil) {
		return nil
	} else {
		bid := alHead(bids)
		blk := alVecRef(alVecRef(fx, 0), bid)
		hit := xaAirOptLvUnbox1bScan(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), lp, fx, lset)
		if (hit == nil) {
			return xaAirOptLvUnbox1bBids(alTail(bids), fn, fx, lp, lset)
		} else {
			pnm := nth(0, hit)
			rnm := nth(1, hit)
			blocks := alVecRef(fx, 0)
			nb := alLen(blocks)
			nln := xaAirOptLicmFresh("lv_cn", "_", 0, alVecRef(fx, 2), map[any]any{})
			dd := alPut(alPut(map[any]any{}, pnm, true), rnm, true)
			blks1 := xaAirOptLvUnbox1bBlks(blocks, 0, nb, bid, nln, dd, pnm, nil)
			blks2 := xaAirOptApplySubstBlks(blks1, 0, nb, alPut(map[any]any{}, rnm, []any{alSym("var"), nln}), nil)
			nfn := xaAirOptRebuildFn(fn, blks2)
			if alTruthy(xaAirOptLoopFnOkP(nfn)) {
				return nfn
			} else {
				return nil
			}
		}
	}
}

// Find a fresh `f64` box `rnm` in `iv[i..n)` used only in a matching cache-update `l.select`: `(list pnm rnm)` or nil.
// local
func xaAirOptLvUnbox1bScan(iv any, i int64, n int64, lp any, fx any, lset any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		rnm := func() any { if (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.tag")) { return nth(0, alHead(ds)) }; return nil }()
		bt := func() any { if (rnm == nil) { return nil }; return xaAirOptLvBoxTriple(rnm, lp, fx) }()
		blocks := alVecRef(fx, 0)
		nb := alLen(blocks)
		tu := func() any { if (bt == nil) { return 0 }; return xaAirOptLvVarUses(blocks, 0, nb, []any{alSym("var"), rnm}, 0) }()
		su := func() any { if (tu == 1) { return xaAirOptLv1bSelCnt(blocks, 0, nb, rnm, nth(1, bt), lset, fx, 0) }; return -1 }()
		if ((tu == 1) &&
			(tu == su) &&
			alTruthy(xaAirOptLvFactsCleanP(blocks, 0, nb, alPut(alPut(map[any]any{}, nth(0, bt), true), rnm, true)))) {
			return []any{nth(0, bt), rnm}
		} else {
			return xaAirOptLvUnbox1bScan(iv, alWrap((i + 1)), n, lp, fx, lset)
		}
	}
}

// Drop dead box triple and prepend `(= (nln val) (h.const nil))` into block `tbid` across `blocks[b..nb)`.
// local
func xaAirOptLvUnbox1bBlks(blocks any, b int64, nb int64, tbid int64, nln any, dd any, pnm any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		iv0 := xaAirOptLvUnboxDropI(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), dd, pnm, nil)
		iv := func() any { if (b == tbid) { return xaAirListToVec(alCons(xaAirMkInst([]any{[]any{nln, "val"}}, "h.const", []any{[]any{alSym("imm-nil")}}, nil, nil, nil), xaAirOptLvVecToList(iv0, 0, alLen(iv0), nil))) }; return iv0 }()
		return xaAirOptLvUnbox1bBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			tbid,
			nln,
			dd,
			pnm,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv, xaAirBlkTerm(blk), xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Convert instruction vector `iv[i..n)` to a list.
// local
func xaAirOptLvVecToList(iv any, i int64, n int64, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirOptLvVecToList(iv, alWrap((i + 1)), n, alCons(alVecRef(iv, i), acc))
	}
}

// Try Pattern 1A or 1B unboxing across loop headers `hdrs`: returns rewritten `fn` or nil.
// local
func xaAirOptLvUnboxHdrs(hdrs any, fn any, fx any) any {
	if (hdrs == nil) {
		return nil
	} else {
		lp := xaAirOptLoopRec(alHead(hdrs), fx)
		iv := func() any { if (lp == nil) { return nil }; return xaAirOptLoopIv(lp, fx) }()
		hps := func() any { if (lp == nil) { return nil }; return xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))) }()
		r1 := func() any { if (lp == nil) { return nil }; return xaAirOptLvUnbox1aParam(fn, fx, lp, hps, 0) }()
		if (!(r1 == nil)) {
			return r1
		} else {
			cm := func() any { if (lp == nil) { return map[any]any{} }; return xaAirOptLvMvCacheMap(lp, iv, fx) }()
			lset := func() any {
				if (alLen(cm) == 0) {
					return nil
				} else {
					return xaAirOptLv1bSets(
						mapKeys(cm),
						cm,
						hps,
						lp,
						alVecRef(fx, 0),
						alLen(alVecRef(fx, 0)),
						map[any]any{},
					)
				}
			}()
			r2 := func() any { if ((lset == nil) || (alLen(lset) == 0)) { return nil }; return xaAirOptLvUnbox1bBids(alVecRef(lp, 2), fn, fx, lp, lset) }()
			if (!(r2 == nil)) {
				return r2
			} else {
				return xaAirOptLvUnboxHdrs(alTail(hdrs), fn, fx)
			}
		}
	}
}

// Unbox loop-carried boxed-`f64` accumulators (Pattern 1A) and `raw-mv` lazy-cache boxes (Pattern 1B), up to `rem` rounds.
func xaAirOptLvUnboxF64Fn(fn any, rem int64) any {
	fx := func() any { if ((rem <= 0) || (alLen(xaAirFnBlocks(fn)) > 400)) { return nil }; return xaAirOptLoopFcx(fn) }()
	if (fx == nil) {
		return fn
	} else {
		nfn := xaAirOptLvUnboxHdrs(xaAirOptLicmHeaders(alVecRef(fx, 4), alVecRef(fx, 6), nil), fn, fx)
		if (nfn == nil) {
			return fn
		} else {
			return xaAirOptLvUnboxF64Fn(nfn, alWrap((rem - 1)))
		}
	}
}

// Sum invariant offset list `invs` via `l.add.ovf`: returns `(list mo ovfs ms)` or nil.
func xaAirOptLvFrSumInvs(invs any, lp any, fx any, am any, ms any, cur any, ovfs any) any {
	if (invs == nil) {
		return []any{cur, ovfs, ms}
	} else {
		m := xaAirOptLoopMat(alHead(invs), lp, fx, am, ms, 0)
		if (m == nil) {
			return nil
		} else if (cur == nil) {
			return xaAirOptLvFrSumInvs(alTail(invs), lp, fx, am, alTail(m), alHead(m), ovfs)
		} else {
			ad := xaAirOptLoopEmit2(
				alTail(m),
				"lv_mo",
				"i64",
				"lv_mv",
				"b1",
				"l.add.ovf",
				[]any{cur, alHead(m)},
				fx,
			)
			return xaAirOptLvFrSumInvs(alTail(invs), lp, fx, am, nth(2, ad), nth(0, ad), alCons(nth(1, ad), ovfs))
		}
	}
}

// Emit bounds/overflow guards for each load `(base . invs)` in `lds`: `(list conds lmap ms)` or nil.
func xaAirOptLvFrChkLds(lds any, x0 any, hlim any, iv any, lp any, fx any, am any, conds any, lmap any, ms any) any {
	if (lds == nil) {
		return []any{conds, lmap, ms}
	} else {
		lk := alHead(lds)
		mb := xaAirOptLoopMat(alHead(lk), lp, fx, am, ms, 0)
		pval := alVecRef(iv, 2)
		if (mb == nil) {
			return nil
		} else {
			ln := xaAirOptLoopEmit(
				alTail(mb),
				"lv_ln",
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, alHead(mb), []any{alSym("imm-i"), 3}},
				fx,
			)
			lm := func() any {
				if alTruthy(pval) {
					return xaAirOptLoopEmit(
						alTail(ln),
						"lv_l8",
						"i64",
						"l.shl",
						[]any{alHead(ln), []any{alSym("imm-i"), 3}},
						fx,
					)
				} else {
					return ln
				}
			}()
			if (alTail(lk) == nil) {
				c0 := xaAirOptLoopEmit(alTail(lm), "lv_g0", "b1", "l.ge", []any{x0, []any{alSym("imm-i"), 0}}, fx)
				c1 := xaAirOptLoopEmit(alTail(c0), "lv_lt", "b1", "l.lt", []any{hlim, alHead(lm)}, fx)
				return xaAirOptLvFrChkLds(
					alTail(lds),
					x0,
					hlim,
					iv,
					lp,
					fx,
					am,
					alCons(alHead(c1), alCons(alHead(c0), conds)),
					alPut(lmap, alStr(lk), alCons(alHead(mb), nil)),
					alTail(c1),
				)
			} else {
				sm := xaAirOptLvFrSumInvs(alTail(lk), lp, fx, am, alTail(lm), nil, nil)
				if (sm == nil) {
					return nil
				} else {
					mo := nth(0, sm)
					lo := xaAirOptLoopEmit2(nth(2, sm), "lv_lo", "i64", "lv_o0", "b1", "l.add.ovf", []any{mo, x0}, fx)
					hi := xaAirOptLoopEmit2(nth(2, lo), "lv_hi", "i64", "lv_o1", "b1", "l.add.ovf", []any{mo, hlim}, fx)
					ovfs := alCons(nth(1, hi), alCons(nth(1, lo), nth(1, sm)))
					nf := xaAirOptLvUNoflags(ovfs, nth(2, hi), fx, conds)
					c0 := xaAirOptLoopEmit(
						alTail(nf),
						"lv_g0",
						"b1",
						"l.ge",
						[]any{nth(0, lo), []any{alSym("imm-i"), 0}},
						fx,
					)
					c1 := xaAirOptLoopEmit(alTail(c0), "lv_lt", "b1", "l.lt", []any{nth(0, hi), alHead(lm)}, fx)
					al := func() any {
						if alTruthy(pval) {
							an := xaAirOptLoopEmit(
								alTail(c1),
								"lv_an",
								"i64",
								"l.and",
								[]any{nth(0, lo), []any{alSym("imm-i"), 7}},
								fx,
							)
							az := xaAirOptLoopEmit(
								alTail(an),
								"lv_az",
								"b1",
								"l.eq",
								[]any{alHead(an), []any{alSym("imm-i"), 0}},
								fx,
							)
							return alCons(alCons(alHead(az), alCons(alHead(c1), alCons(alHead(c0), alHead(nf)))), alTail(az))
						} else {
							return alCons(alCons(alHead(c1), alCons(alHead(c0), alHead(nf))), alTail(c1))
						}
					}()
					mob := func() any { if alTruthy(pval) { return alCons(mo, alTail(al)) }; return xaAirOptLoopEmit(alTail(al), "lv_mb", "i64", "l.shl", []any{mo, []any{alSym("imm-i"), 3}}, fx) }()
					return xaAirOptLvFrChkLds(
						alTail(lds),
						x0,
						hlim,
						iv,
						lp,
						fx,
						am,
						alHead(al),
						alPut(lmap, alStr(lk), alCons(alHead(mb), alHead(mob))),
						alTail(mob),
					)
				}
			}
		}
	}
}

// Materialize & broadcast invariant `f64` scalar leaves `scs` into `smap` at `(vec f64 2)`: `(smap . ms)` or nil.
func xaAirOptLvFrBcast(scs any, vty any, lp any, fx any, am any, smap any, ms any) any {
	if (scs == nil) {
		return alCons(smap, ms)
	} else {
		sc := alHead(scs)
		m := func() any {
			if (alEqual(xaAirOptLoopDefOp(sc, fx), "l.bitcast") &&
				(xaListLen(xaAirOptLoopDefArgs(sc, fx)) == 2) &&
				numberp(xaAirOptLoopImm(nth(1, xaAirOptLoopDefArgs(sc, fx))))) {
				return xaAirOptLoopEmit(ms, "lv_kf", "f64", "l.bitcast", xaAirOptLoopDefArgs(sc, fx), fx)
			} else {
				return xaAirOptLoopMat(sc, lp, fx, am, ms, 0)
			}
		}()
		if (m == nil) {
			return nil
		} else {
			vb := xaAirOptLoopEmit(
				alTail(m),
				"lv_vs",
				vty,
				"v.broadcast",
				[]any{[]any{alSym("imm-type"), vty}, alHead(m)},
				fx,
			)
			return xaAirOptLvFrBcast(alTail(scs), vty, lp, fx, am, alPut(smap, alStr(sc), alHead(vb)), alTail(vb))
		}
	}
}

// Finds the unique non-IV header parameter index modified on the latch edge of `lp`, or -1.
// local
func xaAirOptLvBeqSelAidx(hps any, j int64, ivIdx int64, largs any, found int64) int64 {
	if (hps == nil) {
		return found
	} else if ((j == ivIdx) || alEqual(alHead(largs), []any{alSym("var"), nth(0, alHead(hps))})) {
		return xaAirOptLvBeqSelAidx(alTail(hps), alWrap((j + 1)), ivIdx, alTail(largs), found)
	} else if (found >= 0) {
		return -1
	} else {
		return xaAirOptLvBeqSelAidx(alTail(hps), alWrap((j + 1)), ivIdx, alTail(largs), j)
	}
}

// Recognizes a 2-block if-converted (`l.select`) byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
func xaAirOptLvMatchBeqSel(lp any, iv any, fx any, tblk any, tterm any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	aidx := func() any {
		if ((!(tblk == nil)) &&
			alTruthy(xaAirOptLvPureBlkP(tblk)) &&
			(!(tterm == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "jump") &&
			alEqual(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0), alCons(1, 0))) {
			return xaAirOptLvBeqSelAidx(hps, 0, alVecRef(iv, 0), alVecRef(lp, 6), -1)
		} else {
			return -1
		}
	}()
	if (aidx < 0) {
		return nil
	} else {
		hp := nth(aidx, hps)
		anm := nth(0, hp)
		aty := nth(1, hp)
		aval := alEqual(aty, "val")
		la := nth(aidx, alVecRef(lp, 6))
		sa := func() any { if alEqual(xaAirOptLoopDefOp(la, fx), "l.select") { return xaAirOptLoopDefArgs(la, fx) }; return nil }()
		cop := func() any { if (pairp(sa) && (xaListLen(sa) == 3)) { return xaAirOptLoopDefOp(nth(0, sa), fx) }; return "" }()
		inc := func() any {
			if (alEqual(cop, "l.eq") && alEqual(nth(2, sa), []any{alSym("var"), anm})) {
				return nth(1, sa)
			} else if (alEqual(cop, "l.ne") && alEqual(nth(1, sa), []any{alSym("var"), anm})) {
				return nth(2, sa)
			} else {
				return nil
			}
		}()
		eqa := func() any { if (inc == nil) { return nil }; return xaAirOptLoopDefArgs(nth(0, sa), fx) }()
		ok2 := (pairp(eqa) && (xaListLen(eqa) == 2))
		b0 := func() any { if alTruthy(ok2) { return xaAirOptLvByteOp(nth(0, eqa), "u8-vec", 11, lp, iv, fx) }; return nil }()
		b1 := func() any { if (alTruthy(ok2) && (b0 == nil)) { return xaAirOptLvByteOp(nth(0, eqa), "string", 14, lp, iv, fx) }; return nil }()
		b2 := func() any { if (alTruthy(ok2) && (b0 == nil) && (b1 == nil)) { return xaAirOptLvByteOp(nth(1, eqa), "u8-vec", 11, lp, iv, fx) }; return nil }()
		b3 := func() any { if (alTruthy(ok2) && (b0 == nil) && (b1 == nil) && (b2 == nil)) { return xaAirOptLvByteOp(nth(1, eqa), "string", 14, lp, iv, fx) }; return nil }()
		bt := func() any {
			if (!(b0 == nil)) {
				return b0
			} else if (!(b1 == nil)) {
				return b1
			} else if (!(b2 == nil)) {
				return b2
			} else {
				return b3
			}
		}()
		strP := ((!(b1 == nil)) || (!(b3 == nil)))
		tgt := func() any { if ((!(b0 == nil)) || (!(b1 == nil))) { return nth(1, eqa) }; return nth(0, eqa) }()
		if ((!(bt == nil)) &&
			alTruthy(xaAirOptLoopInvI64P(tgt, lp, fx)) &&
			(alEqual(aty, "i64") || (alTruthy(aval) && alTruthy(xaAirOptLoopFixParamP(anm, lp, fx)))) &&
			alEqual(xaAirOptLoopPlainStep(inc, anm, aval, fx), func() any { if alTruthy(aval) { return 8 }; return 1 }())) {
			return []any{
				alHead(bt),
				tgt,
				alTail(bt),
				func() any { if alTruthy(strP) { return 14 }; return 11 }(),
				func() any { if alTruthy(strP) { return 6 }; return 3 }(),
				aidx,
				aval,
			}
		} else {
			return nil
		}
	}
}

