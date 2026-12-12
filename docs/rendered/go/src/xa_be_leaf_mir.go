// [Alien pure view (go) | 49 fns, 0 structs | 0 effectful]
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

// May x86-64 MIR instruction ins write OR leave undefined any EFLAGS bit? An explicit allowlist of non-writers
// answers nil; every other opcode (every shift and rotate with any count form, ALU, compare, test, multiply,
// divide, bit scan, ucomisd, call, syscall, and any unknown or future opcode) answers t. Labels are not classified.
func xaBeX64LeafFlagsMayWriteP(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	return (!(numberp(op) &&
		alTruthy(xaBeX64LeafInP(
			op,
			[]any{
				1,
				2,
				3,
				4,
				14,
				16,
				38,
				39,
				40,
				41,
				42,
				43,
				44,
				45,
				51,
				52,
				56,
				62,
				76,
				79,
				80,
				94,
				95,
				96,
				114,
				115,
				120,
				135,
				136,
				138,
				140,
				141,
				142,
				143,
				144,
				145,
				148,
				187,
				188,
				196,
				197,
				207,
				245,
				246,
				247,
				248,
			},
		))))
}

// May AArch64 MIR instruction ins write OR leave undefined any NZCV bit? Explicit non-writer allowlist (literal
// opcode names, never a suffix match); `adds-*`, `subs-*`, `cmp-*`, `cmn-*`, `tst-*` (including `tst-bm` and
// `tst-bm0`), `ccmp-i`, `fcmp-d`, every multiply / divide, every call and every unknown op answer t.
func xaBeA64LeafNzcvMayWriteP(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	return (!(symbolp(op) &&
		alTruthy(xaBeX64LeafInP(
			op,
			[]any{
				alSym("nop"),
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
				alSym("lslv"),
				alSym("lsrv"),
				alSym("asrv"),
				alSym("rorv"),
				alSym("rorv32"),
				alSym("csel"),
				alSym("csinc"),
				alSym("csinv"),
				alSym("csneg"),
				alSym("cset"),
				alSym("ldr-x"),
				alSym("str-x"),
				alSym("ldr-w"),
				alSym("str-w"),
				alSym("ldrsw-x"),
				alSym("ldr-h"),
				alSym("str-h"),
				alSym("ldrsh-x"),
				alSym("ldr-b"),
				alSym("str-b"),
				alSym("ldrsb-x"),
				alSym("ldr-d"),
				alSym("str-d"),
				alSym("ldr-s"),
				alSym("str-s"),
				alSym("ldur-x"),
				alSym("stur-x"),
				alSym("ldur-w"),
				alSym("stur-w"),
				alSym("ldursw-x"),
				alSym("ldur-h"),
				alSym("stur-h"),
				alSym("ldursh-x"),
				alSym("ldur-b"),
				alSym("stur-b"),
				alSym("ldursb-x"),
				alSym("ldur-d"),
				alSym("stur-d"),
				alSym("ldur-s"),
				alSym("stur-s"),
				alSym("ldr-rx"),
				alSym("str-rx"),
				alSym("ldr-rw"),
				alSym("str-rw"),
				alSym("ldr-rh"),
				alSym("str-rh"),
				alSym("ldr-rb"),
				alSym("str-rb"),
				alSym("ldrsw-rx"),
				alSym("ldrsh-rx"),
				alSym("ldrsb-rx"),
				alSym("ldr-rd"),
				alSym("str-rd"),
				alSym("ldr-rs"),
				alSym("str-rs"),
				alSym("ldp-off"),
				alSym("stp-off"),
				alSym("fcvt-ds"),
				alSym("fcvt-sd"),
			},
		))))
}

// Index every label of the code vector: label -> instruction index.
func xaBeLeafMirLabels(code any, i any, lblOp any, m any) any {
	if (i >= alLen(code)) {
		return m
	} else {
		ins := alVecRef(code, i)
		return xaBeLeafMirLabels(
			code,
			alWrap((i + 1)),
			lblOp,
			func() any { if (pairp(ins) && alEqual(alHead(ins), lblOp)) { return alPut(m, nth(1, ins), i) }; return m }(),
		)
	}
}

// Map every label to the list of indices of the branches naming it (tpos-fn gives a branch's label position).
func xaBeLeafMirPreds(code any, i any, isa any, m any) any {
	if (i >= alLen(code)) {
		return m
	} else {
		ins := alVecRef(code, i)
		l := xaBeLeafMirBrLbl(ins, isa)
		return xaBeLeafMirPreds(
			code,
			alWrap((i + 1)),
			isa,
			func() any { if (l == nil) { return m }; return alPut(m, l, alCons(i, func() any { if alHas(m, l) { return alGet(m, l) }; return nil }())) }(),
		)
	}
}

// The label a direct branch names, or nil (x86-64 `jcc`/`jmp`; AArch64 `b`, `bcond`, `cbz`/`cbnz`, `tbz`/`tbnz`).
func xaBeLeafMirBrLbl(ins any, isa any) any {
	if (!pairp(ins)) {
		return nil
	} else if alEqual(isa, "x86-64") {
		if alTruthy(xaBeX64LeafInP(alHead(ins), []any{5, 6})) {
			return nth(2, ins)
		} else if alTruthy(xaBeX64LeafInP(alHead(ins), []any{7, 8})) {
			return nth(1, ins)
		} else {
			return nil
		}
	} else if alEq(alHead(ins), alSym("b")) {
		return nth(1, ins)
	} else if alTruthy(xaBeX64LeafInP(alHead(ins), []any{alSym("bcond"), alSym("cbz"), alSym("cbnz")})) {
		return nth(2, ins)
	} else if alTruthy(xaBeX64LeafInP(alHead(ins), []any{alSym("tbz"), alSym("tbnz")})) {
		return nth(3, ins)
	} else {
		return nil
	}
}

// True when instruction ins ends straight-line flow (no fallthrough): x86-64 `ret`/`jmp`, AArch64 `ret`/`b`.
func xaBeLeafMirTermP(ins any, isa any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return func() any { if alEqual(isa, "x86-64") { return xaBeX64LeafInP(alHead(ins), []any{21, 7, 8}) }; return xaBeX64LeafInP(alHead(ins), []any{alSym("ret"), alSym("b")}) }()
		},
	)
}

// True when ins is alignment padding (x86-64 `align16` forms).
func xaBeLeafMirPadP(ins any) any {
	return alAnd(pairp(ins), func() any { return xaBeX64LeafInP(alHead(ins), []any{51, 191}) })
}

// Index of the instruction before i that can fall through into i (skipping padding), or -1 when none does.
func xaBeLeafMirFallPred(code any, i any, isa any) any {
	if (i < 1) {
		return -1
	} else if alTruthy(xaBeLeafMirPadP(alVecRef(code, alWrap((i - 1))))) {
		return xaBeLeafMirFallPred(code, alWrap((i - 1)), isa)
	} else if alTruthy(xaBeLeafMirTermP(alVecRef(code, alWrap((i - 1))), isa)) {
		return -1
	} else {
		return alWrap((i - 1))
	}
}

// True when x86-64 MIR ins is legal in a prefix range: GPR ALU / move / flag / shift, bswap, bsf/bsr, mul/imul,
// cqo, labels, padding, control flow, and the whitelisted GPR spill / reload of a private rbp slot (the clone body
// reaches rbp only through descriptor spill slots). Any FPR/SIMD use, other memory access (rt_val_t too), division,
// feature-gated `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
func xaBeX64LeafPreInsP(ins any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return alOr(
				xaBeX64LeafInP(
					alHead(ins),
					[]any{
						0,
						1,
						4,
						5,
						6,
						7,
						8,
						10,
						11,
						12,
						13,
						14,
						21,
						22,
						23,
						24,
						25,
						26,
						27,
						28,
						29,
						30,
						31,
						32,
						33,
						34,
						35,
						36,
						37,
						51,
						52,
						56,
						57,
						58,
						61,
						62,
						63,
						64,
						67,
						76,
						77,
						78,
						137,
						138,
						139,
						140,
						141,
						145,
						148,
						163,
						183,
						191,
						207,
					},
				),
				func() any {
					return ((alEqual(alHead(ins), 2) && alEqual(nth(2, ins), 5)) ||
						(alEqual(alHead(ins), 3) && alEqual(nth(1, ins), 5)))
				},
			)
		},
	)
}

// True when AArch64 MIR ins is legal in a prefix range: GPR ALU / move / flag ops, rbit, clz, rev, smulh / umulh,
// mul / madd / msub, labels and control flow. FP, memory, division and every unknown op are NON_PRE.
func xaBeA64LeafPreInsP(ins any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return xaBeX64LeafInP(
				alHead(ins),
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
					alSym("csel"),
					alSym("csinc"),
					alSym("csinv"),
					alSym("csneg"),
					alSym("cset"),
				},
			)
		},
	)
}

// Forward OR fixpoint of `touched` (a NON_PRE instruction executed) over the clone CFG from the entry (index 0,
// synthetic incoming `false`). Fails ('fail) when a branch to the bailout label is reachable with touched = t, so
// no NON_PRE instruction is ever hoisted across a cut; returns t otherwise.
func xaBeLeafPrefixOkP(code any, isa any, bail any) any {
	lbls := xaBeLeafMirLabels(
		code,
		0,
		func() any { if alEqual(isa, "x86-64") { return 0 }; return alSym("lbl") }(),
		map[any]any{},
	)
	return xaBeLeafPrefixWl(code, isa, bail, lbls, []any{alCons(0, nil)}, map[any]any{})
}

// Worklist over (index . touched) entry states; st maps a block-start index to the joined touched state seen.
func xaBeLeafPrefixWl(code any, isa any, bail any, lbls any, wl any, st any) any {
	if (wl == nil) {
		return true
	} else {
		i := alHead(alHead(wl))
		tin := alTail(alHead(wl))
		old := func() any { if alHas(st, i) { return alGet(st, i) }; return alSym("none") }()
		if (alEqual(old, true) || (alEqual(old, nil) && (tin == nil))) {
			return xaBeLeafPrefixWl(code, isa, bail, lbls, alTail(wl), st)
		} else {
			r := xaBeLeafPrefixBlk(
				code,
				isa,
				bail,
				lbls,
				alWrap((i + 1)),
				alOr(tin, func() any { return alEqual(old, true) }),
				alTail(wl),
			)
			if alEq(r, alSym("fail")) {
				return nil
			} else {
				return xaBeLeafPrefixWl(
					code,
					isa,
					bail,
					lbls,
					r,
					alPut(st, i, alOr(tin, func() any { return alEqual(old, true) })),
				)
			}
		}
	}
}

// Walk straight-line code from i with touched state tin, pushing successor states; 'fail at a touched bailout.
func xaBeLeafPrefixBlk(code any, isa any, bail any, lbls any, i any, tin any, wl any) any {
	if (i >= alLen(code)) {
		return wl
	} else {
		ins := alVecRef(code, i)
		l := xaBeLeafMirBrLbl(ins, isa)
		lblP := (pairp(ins) &&
			alEqual(alHead(ins), func() any { if alEqual(isa, "x86-64") { return 0 }; return alSym("lbl") }()))
		t1 := alOr(
			tin,
			func() any {
				return (!(alTruthy(func() any { if alEqual(isa, "x86-64") { return xaBeX64LeafPreInsP(ins) }; return xaBeA64LeafPreInsP(ins) }())))
			},
		)
		if (alTruthy(lblP) && (i > 0)) {
			return alCons(alCons(i, tin), wl)
		} else if (alEqual(l, bail) && alTruthy(tin)) {
			return alSym("fail")
		} else if alTruthy(xaBeLeafMirTermP(ins, isa)) {
			if ((l == nil) || alEqual(l, bail)) {
				return wl
			} else if alHas(lbls, l) {
				return alCons(alCons(alGet(lbls, l), tin), wl)
			} else {
				return alSym("fail")
			}
		} else if ((!(l == nil)) && (!(alEqual(l, bail)))) {
			if alHas(lbls, l) {
				return xaBeLeafPrefixBlk(
					code,
					isa,
					bail,
					lbls,
					alWrap((i + 1)),
					t1,
					alCons(alCons(alGet(lbls, l), tin), wl),
				)
			} else {
				return alSym("fail")
			}
		} else {
			return xaBeLeafPrefixBlk(code, isa, bail, lbls, alWrap((i + 1)), t1, wl)
		}
	}
}

// True when x86-64 MIR ins may write GPR r (unknown opcodes write every register).
func xaBeX64LeafWritesP(ins any, r any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!numberp(op)) {
		return true
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			0,
			5,
			6,
			7,
			8,
			21,
			51,
			191,
			10,
			13,
			22,
			28,
			91,
			3,
			39,
			136,
			144,
			142,
			41,
			43,
			45,
			188,
			248,
			96,
			115,
		},
	)) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(op, []any{63, 64, 65, 66})) {
		return ((r == 0) || (r == 2))
	} else if (op == 52) {
		return (r == 2)
	} else if alTruthy(xaBeX64LeafInP(op, []any{76, 140, 145})) {
		return alEqual(nth(2, ins), r)
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{83, 86, 87, 88, 89, 90, 94, 95, 114, 116, 117, 152, 168, 184, 185, 195, 196, 197, 79, 92},
	)) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			1,
			2,
			4,
			11,
			12,
			14,
			16,
			23,
			24,
			25,
			26,
			27,
			29,
			30,
			31,
			32,
			33,
			34,
			35,
			36,
			37,
			38,
			40,
			42,
			44,
			56,
			57,
			58,
			61,
			62,
			67,
			69,
			77,
			78,
			80,
			120,
			135,
			137,
			138,
			139,
			141,
			143,
			148,
			163,
			183,
			187,
			189,
			207,
			245,
			246,
			247,
		},
	)) {
		return alEqual(nth(1, ins), r)
	} else {
		return true
	}
}

// True when x86-64 ins tests 64-bit register r for zero and leaves ZF = (r == 0): `test r, r`, `cmp r, 0`, or a
// ZF producer P writing r (64-bit add/sub/and/or/xor/neg register forms, the immediate forms with a nonzero
// immediate, or an immediate shl/shr/sar whose count is nonzero mod 64), so ZF tests the value left in r.
func xaBeX64LeafZeroTestP(ins any, r any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!(numberp(op) && alEqual(nth(1, ins), r))) {
		return nil
	} else if (op == 28) {
		return alEqual(nth(2, ins), r)
	} else if (op == 10) {
		return alEqual(nth(2, ins), 0)
	} else if alTruthy(xaBeX64LeafInP(op, []any{23, 24, 25, 26})) {
		return true
	} else if alTruthy(xaBeX64LeafInP(op, []any{11, 12, 31, 32, 33})) {
		return (numberp(nth(2, ins)) && (!(nth(2, ins) == 0)))
	} else if (op == 61) {
		return true
	} else if alTruthy(xaBeX64LeafInP(op, []any{34, 35, 36})) {
		return (numberp(nth(2, ins)) && (!((nth(2, ins) & 63) == 0)))
	} else {
		return nil
	}
}

// The witness `(kind . val)` of AIR division name in the validator's per-division table wits (records
// `(name kind . val)`), or nil. Only a W1 record `('w1 . u)` with a nonzero normalized word u or a W2 record
// `('w2 . sar-p)` authorizes a MIR division; `('none . nil)`, a missing name and any other shape authorize nothing.
func xaBeLeafWitOf(wits any, name any) any {
	if ((wits == nil) || (name == nil)) {
		return nil
	} else if (pairp(alHead(wits)) && alEqual(alHead(alHead(wits)), name) && pairp(alTail(alHead(wits)))) {
		w := alTail(alHead(wits))
		if ((alEq(alHead(w), alSym("w1")) && numberp(alTail(w)) && (!(alTail(w) == 0))) ||
			alEq(alHead(w), alSym("w2"))) {
			return w
		} else {
			return nil
		}
	} else {
		return xaBeLeafWitOf(alTail(wits), name)
	}
}

// True when witness w is a W2 record (only a surviving zero test proves its division), resp. a W2 record naming the
// one `sar 3` link of the copy chain.
func xaBeLeafW2P(w any) any {
	return (pairp(w) && alEq(alHead(w), alSym("w2")))
}

func xaBeLeafSarOkP(w any) any {
	return alAnd(xaBeLeafW2P(w), func() any { return (!(alTail(w) == nil)) })
}

// True when the normalized 64-bit word u0 of a MIR constant divisor is the nonzero AIR word of W1 witness w (a W2 or
// missing witness never accepts a constant).
func xaBeLeafW1WordOkP(u0 any, w any) any {
	return (pairp(w) &&
		alEq(alHead(w), alSym("w1")) &&
		numberp(u0) &&
		numberp(alTail(w)) &&
		(!(u0 == 0)) &&
		(u0 == alTail(w)))
}

// W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
// starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
// other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
// test never satisfies W1 (Sol R2-H1). W2: only a zero test of the chain register whose nonzero edge leads to the
// division with zero intervening writes (the not-taken edge of an adjacent `test/cmp; je`, or the taken edge of an
// adjacent `test/cmp; jne`), never a constant. Copy links are `mov cur, src` and, ONLY under `('w2 . t)`, at most one
// `sar cur, 3` whose input carries a MIR low3-zero proof on every path (`xa-be-x64-leaf-zwalk` from the tagged entry
// registers zin): `test r, r; je bail; sar r, 3; div r` divides by zero for an unconstrained r = 1..7 (Neon R1 HIGH-1,
// Sol R2-H1). A path reaching the clone entry, the synthetic C-call edge, fails; seen guards revisited labels.
func xaBeX64LeafWwalk(code any, lbls any, preds any, p any, cur any, sarP any, w any, zin any, seen any, fuel any) any {
	if ((p < 0) || (fuel <= 0)) {
		return nil
	} else {
		ins := alVecRef(code, p)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEqual(op, 0) {
			l := nth(1, ins)
			if (alHas(seen, l) ||
				(p == 0) ||
				((!(alHas(preds, l))) && (xaBeLeafMirFallPred(code, p, "x86-64") < 0))) {
				return nil
			} else {
				return xaBeX64LeafWpreds(
					code,
					lbls,
					preds,
					func() any { if alHas(preds, l) { return alGet(preds, l) }; return nil }(),
					xaBeLeafMirFallPred(code, p, "x86-64"),
					cur,
					sarP,
					w,
					zin,
					alPut(seen, l, true),
					alWrap((fuel - 1)),
				)
			}
		} else if alTruthy(xaBeX64LeafInP(op, []any{5, 6})) {
			if (alTruthy(xaBeLeafW2P(w)) &&
				alEqual(nth(1, ins), "e") &&
				(p > 0) &&
				alTruthy(xaBeX64LeafZeroTestP(alVecRef(code, alWrap((p - 1))), cur))) {
				return true
			} else {
				return xaBeX64LeafWwalk(
					code,
					lbls,
					preds,
					alWrap((p - 1)),
					cur,
					sarP,
					w,
					zin,
					seen,
					alWrap((fuel - 1)),
				)
			}
		} else if (!(alTruthy(xaBeX64LeafWritesP(ins, cur)))) {
			return xaBeX64LeafWwalk(
				code,
				lbls,
				preds,
				alWrap((p - 1)),
				cur,
				sarP,
				w,
				zin,
				seen,
				alWrap((fuel - 1)),
			)
		} else if (alEqual(op, 1) && numberp(nth(2, ins))) {
			return xaBeX64LeafWwalk(
				code,
				lbls,
				preds,
				alWrap((p - 1)),
				nth(2, ins),
				sarP,
				w,
				zin,
				seen,
				alWrap((fuel - 1)),
			)
		} else if (alEqual(op, 36) &&
			alEqual(nth(2, ins), 3) &&
			(!alTruthy(sarP)) &&
			alTruthy(xaBeLeafSarOkP(w)) &&
			alTruthy(xaBeX64LeafZwalk(code, preds, alWrap((p - 1)), cur, zin, map[any]any{}, 256))) {
			return xaBeX64LeafWwalk(
				code,
				lbls,
				preds,
				alWrap((p - 1)),
				cur,
				true,
				w,
				zin,
				seen,
				alWrap((fuel - 1)),
			)
		} else if (alEqual(op, 4) && (!alTruthy(sarP))) {
			return alAnd(
				numberp(nth(2, ins)),
				func() any {
					return xaBeLeafW1WordOkP(alTail(xaBeLeafIvWord(nth(2, ins))), w)
				},
			)
		} else {
			return nil
		}
	}
}

// Every predecessor of a label (branches js, plus the fallthrough index fp when >= 0) must reach a witness: under W2 the
// taken edge of an adjacent zero test of cur and `jne` is one; a `je` edge into the label is rejected; every other edge
// (and, under W1, every zero-test edge) continues the walk.
func xaBeX64LeafWpreds(code any, lbls any, preds any, js any, fp any, cur any, sarP any, w any, zin any, seen any, fuel any) any {
	if (js == nil) {
		if (fp >= 0) {
			return xaBeX64LeafWwalk(code, lbls, preds, fp, cur, sarP, w, zin, seen, fuel)
		} else {
			return true
		}
	} else {
		j := alHead(js)
		b := alVecRef(code, j)
		return alAnd(
			func() any {
				if (alTruthy(xaBeLeafW2P(w)) &&
					alTruthy(xaBeX64LeafInP(alHead(b), []any{5, 6})) &&
					alEqual(nth(1, b), "ne") &&
					(j > 0) &&
					alTruthy(xaBeX64LeafZeroTestP(alVecRef(code, alWrap((j - 1))), cur))) {
					return true
				} else {
					return alAnd(
						(!(alTruthy(xaBeX64LeafInP(alHead(b), []any{5, 6})) && alEqual(nth(1, b), "e"))),
						func() any {
							return xaBeX64LeafWwalk(code, lbls, preds, alWrap((j - 1)), cur, sarP, w, zin, seen, fuel)
						},
					)
				}
			}(),
			func() any {
				return xaBeX64LeafWpreds(code, lbls, preds, alTail(js), fp, cur, sarP, w, zin, seen, fuel)
			},
		)
	}
}

// MIR low3-zero proof for the `sar 3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero just
// after index p on EVERY path, independently of the selector. Seeds: the clone entry (index 0, never a branch target)
// holds a tagged word in exactly the entry registers zin (each `tagged-*` representation tag of the validator enters
// packed by `shl 3`), `shl r, k` with k mod 64 >= 3, a constant word divisible by 8, and `xor r, r`. Transfers: copies,
// `shl` by a smaller count, `neg`, `and` with a Z operand or an immediate divisible by 8, `add`/`sub`/`or`/`xor` and
// `lea r, [b + d]` of Z operands, `imul` with a Z factor. Anything else, a label revisited on one path, the clone entry
// outside zin, or exhausted fuel fails closed (a decline, never an admission).
func xaBeX64LeafZwalk(code any, preds any, p any, r any, zin any, seen any, fuel any) any {
	if ((p < 0) || (fuel <= 0) || (!numberp(r))) {
		return nil
	} else {
		ins := alVecRef(code, p)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEqual(op, 0) {
			l := nth(1, ins)
			fp := xaBeLeafMirFallPred(code, p, "x86-64")
			if alHas(seen, l) {
				return nil
			} else if (p == 0) {
				return alAnd((!(alHas(preds, l))), func() any { return xaBeX64LeafInP(r, zin) })
			} else if ((!(alHas(preds, l))) && (fp < 0)) {
				return nil
			} else {
				return xaBeX64LeafZpreds(
					code,
					preds,
					func() any { if alHas(preds, l) { return alGet(preds, l) }; return nil }(),
					fp,
					r,
					zin,
					alPut(seen, l, true),
					alWrap((fuel - 1)),
				)
			}
		} else if (!(alTruthy(xaBeX64LeafWritesP(ins, r)))) {
			return xaBeX64LeafZwalk(code, preds, alWrap((p - 1)), r, zin, seen, alWrap((fuel - 1)))
		} else if (!(alEqual(nth(1, ins), r))) {
			return nil
		} else {
			return xaBeX64LeafZdef(
				code,
				preds,
				alWrap((p - 1)),
				ins,
				op,
				r,
				zin,
				seen,
				alWrap((fuel - 1)),
				alShr(fuel, 1),
			)
		}
	}
}

// Every predecessor of a label (branches js, then the fallthrough index fp when >= 0) proves r low3-zero.
func xaBeX64LeafZpreds(code any, preds any, js any, fp any, r any, zin any, seen any, fuel any) any {
	if (js == nil) {
		return alOr((fp < 0), func() any { return xaBeX64LeafZwalk(code, preds, fp, r, zin, seen, fuel) })
	} else {
		return alAnd(
			xaBeX64LeafZwalk(code, preds, alHead(js), r, zin, seen, fuel),
			func() any {
				return xaBeX64LeafZpreds(code, preds, alTail(js), fp, r, zin, seen, fuel)
			},
		)
	}
}

// Low3-zero transfer of the instruction ins writing r (its destination), with q its predecessor index; a binary
// operation splits the fuel h between its two operand walks.
func xaBeX64LeafZdef(code any, preds any, q any, ins any, op any, r any, zin any, seen any, f1 any, h any) any {
	a := nth(2, ins)
	if (op == 1) {
		return xaBeX64LeafZwalk(code, preds, q, a, zin, seen, f1)
	} else if (op == 4) {
		return (numberp(a) && (alMod(alTail(xaBeLeafIvWord(a)), 8) == 0))
	} else if (alTruthy(xaBeX64LeafInP(op, []any{27, 163})) && alEqual(a, r)) {
		return true
	} else if (op == 34) {
		return alAnd(
			numberp(a),
			func() any {
				return alOr(((a & 63) >= 3), func() any { return xaBeX64LeafZwalk(code, preds, q, r, zin, seen, f1) })
			},
		)
	} else if (op == 61) {
		return xaBeX64LeafZwalk(code, preds, q, r, zin, seen, f1)
	} else if (op == 31) {
		return alAnd(
			numberp(a),
			func() any {
				return alOr(
					(alMod(a, 8) == 0),
					func() any {
						return xaBeX64LeafZwalk(code, preds, q, r, zin, seen, f1)
					},
				)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{11, 12, 32, 33})) {
		return alAnd(
			numberp(a),
			func() any {
				return alAnd(
					(alMod(a, 8) == 0),
					func() any {
						return xaBeX64LeafZwalk(code, preds, q, r, zin, seen, f1)
					},
				)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{26, 37})) {
		return alOr(
			xaBeX64LeafZwalk(code, preds, q, r, zin, seen, h),
			func() any {
				return xaBeX64LeafZwalk(code, preds, q, a, zin, seen, h)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{23, 24, 25, 27})) {
		return alAnd(
			xaBeX64LeafZwalk(code, preds, q, r, zin, seen, h),
			func() any {
				return xaBeX64LeafZwalk(code, preds, q, a, zin, seen, h)
			},
		)
	} else if (op == 14) {
		return alAnd(
			numberp(nth(3, ins)),
			func() any {
				return alAnd(
					(alMod(nth(3, ins), 8) == 0),
					func() any {
						return xaBeX64LeafZwalk(code, preds, q, a, zin, seen, f1)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Operand binding (Section 3.4 (b)/(c); Sol R2-H1, Sol R3-H1, Neon R4-H1): true when register r holds, just after index
// p on EVERY path, the value of the AIR operand location loc the selector recorded in the division's identity tag.
// `(imm . u)`: a materialization of the normalized word u reached through copy links (`xor r, r` for u = 0). `(gpr . g)` or
// `(mem . off)`: a copy chain (register moves, private-slot spills and reloads) that reads loc, or copies its value into
// loc, at a point after which loc is never rewritten on the way to the division. The one exemption is for loc = rdx and
// names exact instruction indices: ex lists THIS division's own rdx clobbers `(s . e)` as its sequence proof found them
// (the reaching `xor edx, edx` / `mov rdx, 0` of an unsigned `div`; the adjacent `cqo` of an `idiv` and the
// `mov rdx, INT64_MIN` of its proved INT64_MIN / -1 guard), e giving the shadow where rdx may hold that clobber's
// output: the label-free, branch-free straight-line range [s, e] for the `xor` and the `cqo`, and for the guard's
// INT64_MIN the map of every index its value may reach in the clone CFG (`xa-be-x64-leaf-min-reach`, Neon R4-H1). A
// binding of rdx inside a shadow is refused, so rdx is never bound where it may still hold a clobber's output; any other
// rdx write, whatever its shape, a revisited label, or the clone entry fails closed.
func xaBeX64LeafBindP(code any, preds any, p any, r any, loc any, ex any) any {
	return alAnd(
		pairp(loc),
		func() any {
			return alAnd(
				xaBeX64LeafInP(alHead(loc), []any{alSym("imm"), alSym("gpr"), alSym("mem")}),
				func() any {
					return alAnd(
						numberp(alTail(loc)),
						func() any {
							return alAnd(
								numberp(r),
								func() any {
									return xaBeX64LeafBwalk(code, preds, p, alCons(alSym("gpr"), r), loc, ex, nil, map[any]any{}, 512)
								},
							)
						},
					)
				},
			)
		},
	)
}

func xaBeX64LeafBwalk(code any, preds any, p any, cur any, loc any, ex any, dirty any, seen any, fuel any) any {
	if (alEqual(cur, loc) && (!alTruthy(dirty)) && (!(alTruthy(xaBeX64LeafRdxShadowP(p, loc, ex))))) {
		return true
	} else if ((p < 0) || (fuel <= 0)) {
		return nil
	} else {
		ins := alVecRef(code, p)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEqual(op, 0) {
			l := nth(1, ins)
			fp := xaBeLeafMirFallPred(code, p, "x86-64")
			if (alHas(seen, l) || (p == 0) || ((!(alHas(preds, l))) && (fp < 0))) {
				return nil
			} else {
				return xaBeX64LeafBpreds(
					code,
					preds,
					func() any { if alHas(preds, l) { return alGet(preds, l) }; return nil }(),
					fp,
					cur,
					loc,
					ex,
					dirty,
					alPut(seen, l, true),
					alWrap((fuel - 1)),
				)
			}
		} else {
			c1 := xaBeX64LeafChainSrc(ins, cur, loc)
			if ((!alTruthy(dirty)) &&
				(!(alTruthy(xaBeX64LeafRdxShadowP(p, loc, ex)))) &&
				alTruthy(xaBeX64LeafCopyIntoLocP(ins, cur, loc))) {
				return true
			} else if alEq(c1, alSym("done")) {
				return true
			} else if alEq(c1, alSym("fail")) {
				return nil
			} else {
				return xaBeX64LeafBwalk(
					code,
					preds,
					alWrap((p - 1)),
					c1,
					loc,
					ex,
					alOr(
						dirty,
						func() any {
							return alAnd(
								(!(alEq(alHead(loc), alSym("imm")))),
								func() any {
									return alAnd(
										xaBeX64LeafLocWrittenP(ins, loc),
										func() any {
											return (!(alTruthy(xaBeX64LeafDivClobberP(p, loc, ex))))
										},
									)
								},
							)
						},
					),
					seen,
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

func xaBeX64LeafBpreds(code any, preds any, js any, fp any, cur any, loc any, ex any, dirty any, seen any, fuel any) any {
	if (js == nil) {
		return alOr(
			(fp < 0),
			func() any {
				return xaBeX64LeafBwalk(code, preds, fp, cur, loc, ex, dirty, seen, fuel)
			},
		)
	} else {
		return alAnd(
			xaBeX64LeafBwalk(code, preds, alHead(js), cur, loc, ex, dirty, seen, fuel),
			func() any {
				return xaBeX64LeafBpreds(code, preds, alTail(js), fp, cur, loc, ex, dirty, seen, fuel)
			},
		)
	}
}

// The chain location just before x86-64 ins for chain location cur (`(gpr . r)` or `(mem . off)`): cur when ins writes
// neither it nor anything it names, the source of a copy into cur (`mov r, s`, a private-slot reload `mov r, [rbp+off]`,
// a spill `mov [rbp+off], s`), 'done for the materialization of the bound immediate `(imm . u)`, else 'fail.
func xaBeX64LeafChainSrc(ins any, cur any, loc any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	a := func() any { if pairp(ins) { return nth(2, ins) }; return nil }()
	if alEq(alHead(cur), alSym("gpr")) {
		r := alTail(cur)
		if (!(alTruthy(xaBeX64LeafWritesP(ins, r)))) {
			return cur
		} else if (!(alEqual(nth(1, ins), r))) {
			return alSym("fail")
		} else if (alEqual(op, 1) && numberp(a)) {
			return alCons(alSym("gpr"), a)
		} else if (alEqual(op, 2) && alEqual(a, 5) && numberp(nth(3, ins))) {
			return alCons(alSym("mem"), nth(3, ins))
		} else if (alEq(alHead(loc), alSym("imm")) && alEqual(op, 4) && numberp(a)) {
			if (alTail(xaBeLeafIvWord(a)) == alTail(loc)) {
				return alSym("done")
			} else {
				return alSym("fail")
			}
		} else if (alEq(alHead(loc), alSym("imm")) &&
			alTruthy(xaBeX64LeafInP(op, []any{27, 163})) &&
			alEqual(a, r)) {
			if (alTail(loc) == 0) {
				return alSym("done")
			} else {
				return alSym("fail")
			}
		} else {
			return alSym("fail")
		}
	} else if (alEqual(op, 3) && alEqual(nth(1, ins), 5) && alEqual(a, alTail(cur)) && numberp(nth(3, ins))) {
		return alCons(alSym("gpr"), nth(3, ins))
	} else if alTruthy(xaBeX64LeafSlotWrittenP(ins, alTail(cur))) {
		return alSym("fail")
	} else {
		return cur
	}
}

// True when ins copies the chain location cur into the bound location loc (`mov g, c`, a spill `mov [rbp+off], c`, or a
// reload `mov g, [rbp+off]` of the chain's slot): with loc never rewritten afterwards, both hold the chain value.
func xaBeX64LeafCopyIntoLocP(ins any, cur any, loc any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return func() any {
				if (alEq(alHead(loc), alSym("gpr")) && alEq(alHead(cur), alSym("gpr"))) {
					return alEqual(ins, []any{1, alTail(loc), alTail(cur)})
				} else if (alEq(alHead(loc), alSym("mem")) && alEq(alHead(cur), alSym("gpr"))) {
					return alEqual(ins, []any{3, 5, alTail(loc), alTail(cur)})
				} else if (alEq(alHead(loc), alSym("gpr")) && alEq(alHead(cur), alSym("mem"))) {
					return alEqual(ins, []any{2, alTail(loc), 5, alTail(cur)})
				} else {
					return nil
				}
			}()
		},
	)
}

// True when ins may write the 8-byte private slot [rbp + off] (any rbp-based store overlapping it).
func xaBeX64LeafSlotWrittenP(ins any, off any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	return alOr(
		(!numberp(op)),
		func() any {
			return alAnd(
				xaBeX64LeafInP(op, []any{3, 39, 96, 115, 136, 142, 144}),
				func() any {
					return (alEqual(nth(1, ins), 5) &&
						((!(numberp(nth(2, ins)))) ||
							((nth(2, ins) < alWrap((off + 8))) && (alWrap((nth(2, ins) + 8)) > off))))
				},
			)
		},
	)
}

// True when ins may write the bound location loc.
func xaBeX64LeafLocWrittenP(ins any, loc any) any {
	if alEq(alHead(loc), alSym("gpr")) {
		return xaBeX64LeafWritesP(ins, alTail(loc))
	} else {
		return xaBeX64LeafSlotWrittenP(ins, alTail(loc))
	}
}

// True when loc is rdx and index p is one of THIS division's own rdx clobbers ex (`(s . e)` records): a write with the
// same shape at any other index (another division's, or an unrelated `mov rdx, INT64_MIN`) is never exempt.
func xaBeX64LeafDivClobberP(p any, loc any, ex any) any {
	return alAnd(alEqual(loc, alCons(alSym("gpr"), 2)), func() any { return xaBeX64LeafExAtP(ex, p) })
}

func xaBeX64LeafExAtP(ex any, p any) any {
	if (ex == nil) {
		return nil
	} else if (alHead(alHead(ex)) == p) {
		return true
	} else {
		return xaBeX64LeafExAtP(alTail(ex), p)
	}
}

// True when loc is rdx and the point just after index p lies in the shadow of one of the division's own rdx clobbers ex
// (the range [s, e], or the index map e), where rdx may hold the clobber's output rather than the AIR operand.
func xaBeX64LeafRdxShadowP(p any, loc any, ex any) any {
	return alAnd(alEqual(loc, alCons(alSym("gpr"), 2)), func() any { return xaBeX64LeafInShadowP(ex, p) })
}

func xaBeX64LeafInShadowP(ex any, p any) any {
	e := func() any { if (ex == nil) { return nil }; return alTail(alHead(ex)) }()
	if (ex == nil) {
		return nil
	} else if alTruthy(func() any { if numberp(e) { return ((p >= alHead(alHead(ex))) && (p <= e)) }; return alHas(e, p) }()) {
		return true
	} else {
		return xaBeX64LeafInShadowP(alTail(ex), p)
	}
}

// True when no branch lies in the index range [lo, hi).
func xaBeX64LeafNoBranchIn(code any, lo any, hi any) any {
	if (lo >= hi) {
		return true
	} else if alTruthy(xaBeX64LeafInP(alHead(alVecRef(code, lo)), []any{5, 6, 7, 8})) {
		return nil
	} else {
		return xaBeX64LeafNoBranchIn(code, alWrap((lo + 1)), hi)
	}
}

// Index of the nearest straight-line instruction before p zeroing rdx (`xor edx, edx`, `xor rdx, rdx`, `mov rdx, 0`)
// with zero intervening labels, branches or writes to rdx, or -1: the unsigned `div`'s own high-half initialization,
// whose shadow up to the division is therefore label-free and branch-free.
func xaBeX64LeafRdxZero(code any, p any) any {
	if (p < 0) {
		return -1
	} else if alTruthy(member(alVecRef(code, p), []any{[]any{163, 2, 2}, []any{27, 2, 2}, []any{4, 2, 0}})) {
		return p
	} else if alTruthy(xaBeX64LeafInP(alHead(alVecRef(code, p)), []any{0, 5, 6, 7, 8})) {
		return -1
	} else if alTruthy(xaBeX64LeafWritesP(alVecRef(code, p), 2)) {
		return -1
	} else {
		return xaBeX64LeafRdxZero(code, alWrap((p - 1)))
	}
}

// True when registers a and b hold the same value just after index p: equal, or a straight-line `mov a, b` /
// `mov b, a` reached with zero intervening writes to either.
func xaBeX64LeafSameValP(code any, p any, a any, b any) any {
	if alEqual(a, b) {
		return true
	} else if (p < 0) {
		return nil
	} else {
		ins := alVecRef(code, p)
		if alEqual(alHead(ins), 0) {
			return nil
		} else if (alEqual(ins, []any{1, a, b}) || alEqual(ins, []any{1, b, a})) {
			return true
		} else if (alTruthy(xaBeX64LeafWritesP(ins, a)) || alTruthy(xaBeX64LeafWritesP(ins, b))) {
			return nil
		} else {
			return xaBeX64LeafSameValP(code, alWrap((p - 1)), a, b)
		}
	}
}

// Index of the reaching straight-line definition of r before p (no other write in between), or -1.
func xaBeX64LeafReachDef(code any, p any, r any) any {
	if (p < 0) {
		return -1
	} else if alEqual(alHead(alVecRef(code, p)), 0) {
		return -1
	} else if alTruthy(xaBeX64LeafWritesP(alVecRef(code, p), r)) {
		return p
	} else {
		return xaBeX64LeafReachDef(code, alWrap((p - 1)), r)
	}
}

// Signed overflow proof for the `idiv` at index i (`cqo` at i - 1): the selector's guard
// `cmp r_div, -1; jne ok; mov r_min, INT64_MIN; cmp r_num, r_min; jne ok; ...; ok: cqo; idiv r_div` with `ok`
// entered ONLY through the two adjacent `jne` edges (no fallthrough, no other branch), r_div holding the divisor
// and r_num the dividend `rax`; or a dividend whose reaching definition is `mov rax, s` (s != INT64_MIN) or
// `xor eax, eax` / `xor rax, rax`. Returns the division's own rdx clobbers for the operand bindings, the `cqo` with
// shadow [i - 1, i - 1] and, when the proved guard materializes INT64_MIN in rdx at d, that instruction (Sol R3-H1)
// with its exact CFG shadow (Neon R4-H1: a `jne ok` falls through with rdx still INT64_MIN); nil when the proof fails.
func xaBeX64LeafSdivEx(code any, lbls any, preds any, i any, rd any) any {
	k := alWrap((i - 2))
	lab := func() any { if (k >= 0) { return alVecRef(code, k) }; return nil }()
	cq := alCons(alWrap((i - 1)), alWrap((i - 1)))
	if (pairp(lab) && alEqual(alHead(lab), 0)) {
		js := func() any { if alHas(preds, nth(1, lab)) { return alGet(preds, nth(1, lab)) }; return nil }()
		g := func() any { if ((xaListLen(js) == 2) && (xaBeLeafMirFallPred(code, k, "x86-64") < 0)) { return xaBeX64LeafGuardPair(code, alHead(js), nth(1, js), rd) }; return nil }()
		if (g == nil) {
			return nil
		} else if numberp(g) {
			return []any{cq, alCons(g, xaBeX64LeafMinReach(code, lbls, g, i))}
		} else {
			return []any{cq}
		}
	} else {
		d := xaBeX64LeafReachDef(code, alWrap((i - 2)), 0)
		if ((d >= 0) &&
			alTruthy(func() any {
				ins := alVecRef(code, d)
				return (alEqual(ins, []any{163, 0, 0}) ||
					alEqual(ins, []any{27, 0, 0}) ||
					(alEqual(alHead(ins), 4) &&
						alEqual(nth(1, ins), 0) &&
						numberp(nth(2, ins)) &&
						(!(xaAirOptKbWrap(nth(2, ins)) == -9223372036854775808))))
			}())) {
			return []any{cq}
		} else {
			return nil
		}
	}
}

// One `jne` must be the `cmp r_div, -1` edge and the other the `cmp r_num, r_min` edge (either order in code): the
// guard's result of `xa-be-x64-leaf-guard-min`, or nil.
func xaBeX64LeafGuardPair(code any, j1 any, j2 any, rd any) any {
	a := func() any { if alTruthy(xaBeX64LeafGuardDivP(code, j1, rd)) { return xaBeX64LeafGuardMin(code, j2) }; return nil }()
	if (!(a == nil)) {
		return a
	} else if alTruthy(xaBeX64LeafGuardDivP(code, j2, rd)) {
		return xaBeX64LeafGuardMin(code, j1)
	} else {
		return nil
	}
}

// The adjacent pair `cmp r, -1; jne ok` at j - 1, j where r holds the divisor rd.
func xaBeX64LeafGuardDivP(code any, j any, rd any) any {
	b := alVecRef(code, j)
	c := func() any { if (j > 0) { return alVecRef(code, alWrap((j - 1))) }; return nil }()
	return alAnd(
		alEqual(alHead(b), 5),
		func() any {
			return alAnd(
				alEqual(nth(1, b), "ne"),
				func() any {
					return alAnd(
						pairp(c),
						func() any {
							return alAnd(
								alEqual(alHead(c), 10),
								func() any {
									return alAnd(
										alEqual(nth(2, c), -1),
										func() any {
											return xaBeX64LeafSameValP(code, alWrap((j - 2)), nth(1, c), rd)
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

// The adjacent pair `cmp r_num, r_min; jne ok` at j - 1, j where r_num holds rax and r_min's reaching definition
// is `mov r_min, INT64_MIN` at d with zero intervening writes (and so no label): d when r_min is rdx and no branch lies
// between d and the `cmp`, t for another r_min, nil otherwise.
func xaBeX64LeafGuardMin(code any, j any) any {
	b := alVecRef(code, j)
	c := func() any { if (j > 0) { return alVecRef(code, alWrap((j - 1))) }; return nil }()
	if (alEqual(alHead(b), 5) &&
		alEqual(nth(1, b), "ne") &&
		pairp(c) &&
		alEqual(alHead(c), 22) &&
		alTruthy(xaBeX64LeafSameValP(code, alWrap((j - 2)), nth(1, c), 0))) {
		d := xaBeX64LeafReachDef(code, alWrap((j - 2)), nth(2, c))
		if (!((d >= 0) && alEqual(alVecRef(code, d), []any{4, nth(2, c), -9223372036854775808}))) {
			return nil
		} else if (!(alEqual(nth(2, c), 2))) {
			return true
		} else if alTruthy(xaBeX64LeafNoBranchIn(code, alWrap((d + 1)), alWrap((j - 1)))) {
			return d
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Exact shadow of the guard's `mov rdx, INT64_MIN` at index d (Neon R4-H1): d and every index the value may reach in the
// clone CFG, following every successor of every instruction (both edges of each conditional branch, so the fallthrough
// of the guard's own `jne ok`, where rdx still holds INT64_MIN), up to the division at i or an instruction that
// overwrites all of rdx without reading it (the `cqo` at i - 1 is one); a map index -> t.
func xaBeX64LeafMinReach(code any, lbls any, d any, i any) any {
	return xaBeX64LeafReachWl(
		code,
		lbls,
		i,
		xaBeX64LeafSuccs(code, lbls, d),
		alPut(map[any]any{}, d, true),
	)
}

func xaBeX64LeafReachWl(code any, lbls any, i any, wl any, seen any) any {
	if (wl == nil) {
		return seen
	} else if (alHas(seen, alHead(wl)) ||
		(alHead(wl) == i) ||
		alTruthy(xaBeX64LeafRdxKillP(alVecRef(code, alHead(wl))))) {
		return xaBeX64LeafReachWl(code, lbls, i, alTail(wl), seen)
	} else {
		return xaBeX64LeafReachWl(
			code,
			lbls,
			i,
			xaRevPrepend(xaBeX64LeafSuccs(code, lbls, alHead(wl)), alTail(wl)),
			alPut(seen, alHead(wl), true),
		)
	}
}

// Successor indices of index q in the clone CFG: the next index unless ins ends straight-line flow (`ret`, `jmp`), plus
// the label a branch names when it is a clone label (a branch to the bailout label leaves the clone).
func xaBeX64LeafSuccs(code any, lbls any, q any) any {
	ins := alVecRef(code, q)
	l := xaBeLeafMirBrLbl(ins, "x86-64")
	ft := func() any { if (alTruthy(xaBeLeafMirTermP(ins, "x86-64")) || (alWrap((q + 1)) >= alLen(code))) { return nil }; return []any{alWrap((q + 1))} }()
	if ((!(l == nil)) && alHas(lbls, l)) {
		return alCons(alGet(lbls, l), ft)
	} else {
		return ft
	}
}

// True when x86-64 MIR ins overwrites all of rdx without reading it, so no earlier rdx value survives it: `mov rdx, imm`,
// a full-width copy, load, `lea`, `movq`, `popcnt`, `imul r, s, imm` or sign / zero extension into rdx from other
// registers, the zero idioms `xor edx, edx` / `xor rdx, rdx` / `sub rdx, rdx`, `cqo`, and `mul` / `imul` of another
// register. A read-modify-write, conditional or partial write of rdx (`bsf` / `bsr` and `tzcnt`, which a CPU without
// BMI1 runs as `bsf`, keep it for a zero source), and every other opcode, is no kill.
func xaBeX64LeafRdxKillP(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!numberp(op)) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(op, []any{4, 16, 80})) {
		return alEqual(nth(1, ins), 2)
	} else if alTruthy(xaBeX64LeafInP(op, []any{24, 27, 163})) {
		return (alEqual(nth(1, ins), 2) && alEqual(nth(2, ins), 2))
	} else if alTruthy(xaBeX64LeafInP(op, []any{1, 2, 14, 38, 56, 69, 77, 135, 143, 245})) {
		return (alEqual(nth(1, ins), 2) && (!(alEqual(nth(2, ins), 2))))
	} else if alTruthy(xaBeX64LeafInP(op, []any{40, 42, 44, 120, 148, 187, 246, 247})) {
		return (alEqual(nth(1, ins), 2) && (!(alEqual(nth(2, ins), 2))) && (!(alEqual(nth(3, ins), 2))))
	} else if (op == 145) {
		return (alEqual(nth(2, ins), 2) && (!(alEqual(nth(3, ins), 2))))
	} else if (op == 52) {
		return true
	} else if alTruthy(xaBeX64LeafInP(op, []any{63, 64})) {
		return (!(alEqual(nth(1, ins), 2)))
	} else {
		return nil
	}
}

// Check every `div`/`idiv` of the swept x86-64 clone (Section 3.4 (a)-(d); Sol R2-H1) against the validator's
// per-division witness table wits (`(name kind . val)` records), with zin the tagged entry registers. Every MIR division
// must carry the identity tag `(xa-div name aloc bloc)` the selector attaches in a clone context and name a distinct AIR
// division (an untagged, unknown or repeated name fails) whose own record is W1 or W2 (never `'none`); rax and the
// divisor register must be bound to that division's AIR dividend and divisor locations; and the divisor must satisfy
// exactly that witness. `div r32` (238) never passes.
func xaBeX64LeafDivOkP(body any, wits any, zin any) any {
	code := xaAirListToVec(body)
	return xaBeX64LeafDivScan(
		code,
		xaBeLeafMirLabels(code, 0, 0, map[any]any{}),
		xaBeLeafMirPreds(code, 0, "x86-64", map[any]any{}),
		0,
		wits,
		zin,
		map[any]any{},
	)
}

// Scan for divisions from index i (done: the AIR division names already matched): an unsigned `div` needs the reaching
// `xor edx, edx` (zero high half of the dividend), a signed `idiv` the adjacent `cqo` and the INT64_MIN / -1 guard bound to
// the dividend `rax` and the divisor. Those proofs yield ex, the indices of exactly this division's own rdx clobbers and
// their shadows (Sol R3-H1, Neon R4-H1), the only rdx writes either operand binding exempts; then the divisor proof runs
// under the division's own witness.
func xaBeX64LeafDivScan(code any, lbls any, preds any, i any, wits any, zin any, done any) any {
	if (i >= alLen(code)) {
		return true
	} else {
		ins := alVecRef(code, i)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEqual(op, 238) {
			return nil
		} else if (!(alTruthy(xaBeX64LeafInP(op, []any{65, 66})))) {
			return xaBeX64LeafDivScan(code, lbls, preds, alWrap((i + 1)), wits, zin, done)
		} else {
			tag := func() any { if (xaListLen(ins) == 3) { return nth(2, ins) }; return nil }()
			nm := func() any { if alTruthy(xaBeLeafDivTagP(tag)) { return nth(1, tag) }; return nil }()
			w := func() any { if (alTruthy(nm) && (!(alHas(done, nm)))) { return xaBeLeafWitOf(wits, nm) }; return nil }()
			rd := nth(1, ins)
			ex := func() any {
				if ((w == nil) || (!numberp(rd)) || (rd == 0) || (rd == 2)) {
					return nil
				} else if alEqual(op, 65) {
					z := xaBeX64LeafRdxZero(code, alWrap((i - 1)))
					if (z >= 0) {
						return []any{alCons(z, alWrap((i - 1)))}
					} else {
						return nil
					}
				} else if ((i > 0) && alEqual(alVecRef(code, alWrap((i - 1))), []any{52})) {
					return xaBeX64LeafSdivEx(code, lbls, preds, i, rd)
				} else {
					return nil
				}
			}()
			return alAnd(
				pairp(ex),
				func() any {
					return alAnd(
						xaBeX64LeafBindP(code, preds, alWrap((i - 1)), 0, nth(2, tag), ex),
						func() any {
							return alAnd(
								xaBeX64LeafBindP(code, preds, alWrap((i - 1)), rd, nth(3, tag), ex),
								func() any {
									return alAnd(
										xaBeX64LeafWwalk(code, lbls, preds, alWrap((i - 1)), rd, nil, w, zin, map[any]any{}, 512),
										func() any {
											return xaBeX64LeafDivScan(code, lbls, preds, alWrap((i + 1)), wits, zin, alPut(done, nm, true))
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

