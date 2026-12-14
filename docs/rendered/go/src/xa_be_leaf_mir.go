// [Alien pure view (go) | 97 fns, 0 structs | 0 effectful]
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

// True when offset off is an 8-byte aligned private frame slot strictly inside [frame-lo, frame-hi) (negative).
func xaBeLeafPrivSlotP(off any, frameLo any, frameHi any) any {
	return (numberp(off) &&
		(off < 0) &&
		((off & 7) == 0) &&
		(off >= frameLo) &&
		(alWrap((off + 8)) <= frameHi))
}

// True when x86-64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
// move / flag / shift, bswap, bsf/bsr, mul/imul, cqo, labels, padding, control flow, and private negative-rbp GPR
// spills/reloads strictly inside [frame-lo, frame-hi). Positive [rbp + >=0] is NEVER admitted here (handled solely
// by the Wave 4A-3 caller-stack load verifier). Any FPR/SIMD use, foreign memory access, division, feature-gated
// `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
func xaBeX64LeafPreInsExP(ins any, frameLo any, frameHi any) any {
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
						263,
					},
				),
				func() any {
					return alOr(
						alAnd(
							alEqual(alHead(ins), 2),
							func() any {
								return alAnd(
									alEqual(nth(2, ins), 5),
									func() any {
										return xaBeLeafPrivSlotP(nth(3, ins), frameLo, frameHi)
									},
								)
							},
						),
						func() any {
							return alAnd(
								xaBeX64LeafInP(alHead(ins), []any{3, 142}),
								func() any {
									return alAnd(
										alEqual(nth(1, ins), 5),
										func() any {
											return xaBeLeafPrivSlotP(nth(2, ins), frameLo, frameHi)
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

// Legacy 1-arg wrapper for synthetic tests without explicit frame bounds.
func xaBeX64LeafPreInsP(ins any) any {
	return xaBeX64LeafPreInsExP(ins, -4096, 0)
}

// True when AArch64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
// move / flag ops, rbit, clz, rev, smulh / umulh, mul / madd / msub, labels, control flow, and private negative-x29
// GPR spills/reloads (`ldur-x`/`stur-x`). Positive [x29 + >=0] is handled solely by the caller-stack verifier.
func xaBeA64LeafPreInsExP(ins any, frameLo any, frameHi any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return alOr(
				xaBeX64LeafInP(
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
				),
				func() any {
					return alAnd(
						xaBeX64LeafInP(alHead(ins), []any{alSym("ldur-x"), alSym("stur-x")}),
						func() any {
							return alAnd(
								alEqual(nth(2, ins), 29),
								func() any {
									return xaBeLeafPrivSlotP(nth(3, ins), frameLo, frameHi)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Legacy 1-arg wrapper for synthetic tests.
func xaBeA64LeafPreInsP(ins any) any {
	return xaBeA64LeafPreInsExP(ins, -256, 0)
}

// Expected byte width of a representation tag on the caller stack (0 for an unknown tag).
func xaBeLeafTagStkSz(tag any) any {
	if alEqual(tag, "raw-bool") {
		return 1
	} else if (alEqual(tag, "raw-i32") || alEqual(tag, "raw-u32")) {
		return 4
	} else if alTruthy(member(
		tag,
		[]any{"raw-f64", "raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr"},
	)) {
		return 8
	} else {
		return 0
	}
}

// Lookup a caller-stack descriptor entry `(disp tag sz home)` by exact displacement disp, or nil.
func xaBeLeafStkEntry(stkDesc any, disp any) any {
	if (stkDesc == nil) {
		return nil
	} else if alEqual(nth(0, alHead(stkDesc)), disp) {
		return alHead(stkDesc)
	} else {
		return xaBeLeafStkEntry(alTail(stkDesc), disp)
	}
}

// True when GPR r is an allowed non-frame leaf GPR for isa (`0..15` != 4,5 on x86-64; `0..27` != 18 on AArch64).
func xaBeLeafStkGprOkP(r any, isa any) any {
	return alAnd(
		numberp(r),
		func() any {
			return func() any { if alEqual(isa, "x86-64") { return ((r >= 0) && (r <= 15) && (!(r == 4)) && (!(r == 5))) }; return ((r >= 0) && (r <= 27) && (!(r == 18))) }()
		},
	)
}

// True when FPR f is an allowed leaf FPR for isa / win64-p (`xmm0..5` Win64, `xmm0..15` SysV, `d0..7`/`d16..31` AArch64).
func xaBeLeafStkFprOkP(f any, isa any, win64P any) any {
	return alAnd(
		numberp(f),
		func() any {
			return func() any { if alEqual(isa, "x86-64") { return xaBeX64LeafXmmOkP(f, win64P) }; return (((f >= 0) && (f <= 7)) || ((f >= 16) && (f <= 31))) }()
		},
	)
}

// True when byte interval `[disp, disp + sz)` overlaps any `(d . s)` in `ranges`.
func xaBeLeafStkOverlapP(disp any, sz any, ranges any) any {
	if (ranges == nil) {
		return nil
	} else if ((disp < alWrap((alHead(alHead(ranges)) + alTail(alHead(ranges))))) &&
		(alHead(alHead(ranges)) < alWrap((disp + sz)))) {
		return true
	} else {
		return xaBeLeafStkOverlapP(disp, sz, alTail(ranges))
	}
}

// True when every non-dead entry of `stk-desc` appears in `loaded`.
func xaBeLeafStkAllLoadedP(stkDesc any, loaded any) any {
	if (stkDesc == nil) {
		return true
	} else if alEq(nth(3, alHead(stkDesc)), alSym("dead")) {
		return xaBeLeafStkAllLoadedP(alTail(stkDesc), loaded)
	} else if alHas(loaded, nth(0, alHead(stkDesc))) {
		return xaBeLeafStkAllLoadedP(alTail(stkDesc), loaded)
	} else {
		return nil
	}
}

// True when any instruction in `code` branches directly to label `lbl`.
func xaBeLeafMirHasBrToP(code any, i any, isa any, lbl any) any {
	if (i >= alLen(code)) {
		return nil
	} else if alEqual(xaBeLeafMirBrLbl(alVecRef(code, i), isa), lbl) {
		return true
	} else {
		return xaBeLeafMirHasBrToP(code, alWrap((i + 1)), isa, lbl)
	}
}

// Validate caller-stack descriptor `stk-desc`: distinct non-overlapping displacements >= 16 within ISA encoding
// limits (signed 32-bit on x86-64, scaled imm12 on AArch64), exact tag/width/alignment, and pairwise-disjoint exact
// typed homes (`'dead`, `(gpr . r)`, `(fpr . f)`, or `(mem . off)` inside `[frame-lo, frame-hi)`; no `'reg` or
// duplicate register/slot homes).
func xaBeLeafStkDescOkP(stkDesc any, isa any, frameLo any, frameHi any, win64P any) any {
	return xaBeLeafStkDescLoop(
		stkDesc,
		isa,
		frameLo,
		frameHi,
		win64P,
		map[any]any{},
		nil,
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
}

func xaBeLeafStkDescLoop(xs any, isa any, flo any, fhi any, win64P any, disps any, ranges any, mems any, gprs any, fprs any) any {
	if (xs == nil) {
		return true
	} else {
		e := alHead(xs)
		disp := nth(0, e)
		tag := nth(1, e)
		sz := nth(2, e)
		home := nth(3, e)
		esz := xaBeLeafTagStkSz(tag)
		dispOk := func() any { if alEqual(isa, "x86-64") { return alAnd(xaBeX64LeafI32P(disp), func() any { return ((disp >= 16) && ((disp & 7) == 0)) }) }; return alAnd((disp >= 16), func() any { return xaBeA64LeafScaledOkP(disp, sz) }) }()
		gprP := (pairp(home) && alEq(alHead(home), alSym("gpr")))
		fprP := (pairp(home) && alEq(alHead(home), alSym("fpr")))
		memP := (pairp(home) && alEq(alHead(home), alSym("mem")))
		homeOk := func() any {
			if alEq(home, alSym("dead")) {
				return true
			} else if alTruthy(gprP) {
				return alAnd(
					(!(alEqual(tag, "raw-f64"))),
					func() any {
						return alAnd(
							xaBeLeafStkGprOkP(alTail(home), isa),
							func() any {
								return (!(alHas(gprs, alTail(home))))
							},
						)
					},
				)
			} else if alTruthy(fprP) {
				return alAnd(
					alEqual(tag, "raw-f64"),
					func() any {
						return alAnd(
							xaBeLeafStkFprOkP(alTail(home), isa, win64P),
							func() any {
								return (!(alHas(fprs, alTail(home))))
							},
						)
					},
				)
			} else if alTruthy(memP) {
				return alAnd(
					xaBeLeafPrivSlotP(alTail(home), flo, fhi),
					func() any {
						return (!(alHas(mems, alTail(home))))
					},
				)
			} else {
				return nil
			}
		}()
		return alAnd(
			pairp(e),
			func() any {
				return alAnd(
					(xaListLen(e) == 4),
					func() any {
						return alAnd(
							numberp(disp),
							func() any {
								return alAnd(
									(esz > 0),
									func() any {
										return alAnd(
											(sz == esz),
											func() any {
												return alAnd(
													dispOk,
													func() any {
														return alAnd(
															(!(alHas(disps, disp))),
															func() any {
																return alAnd(
																	(!(alTruthy(xaBeLeafStkOverlapP(disp, sz, ranges)))),
																	func() any {
																		return alAnd(
																			homeOk,
																			func() any {
																				return xaBeLeafStkDescLoop(
																					alTail(xs),
																					isa,
																					flo,
																					fhi,
																					win64P,
																					alPut(disps, disp, true),
																					alCons(alCons(disp, sz), ranges),
																					func() any { if alTruthy(memP) { return alPut(mems, alTail(home), true) }; return mems }(),
																					func() any { if alTruthy(gprP) { return alPut(gprs, alTail(home), true) }; return gprs }(),
																					func() any { if alTruthy(fprP) { return alPut(fprs, alTail(home), true) }; return fprs }(),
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
}

// True when x86-64 GPR id r is rsp (4) or rbp (5).
func xaBeLeafX64FpSpP(r any) any {
	return (alEqual(r, 4) || alEqual(r, 5))
}

// Fail-closed check: true when x86-64 MIR instruction `ins` implicitly modifies rsp (`call` 9, `push` 18, `pop` 19,
// `push-i` 20, `call-r` 59, Win64 stack probe 182), names rsp (4) or rbp (5) in any register operand position, or
// names 4/5 anywhere in `(cdr ins)` for any opcode outside the known leaf MIR catalogue (including RMW atomics
// `72`/`73`/`74`, SIMD stores `151`, VSIB `210`/`211`).
func xaBeLeafX64TouchesFpSpP(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!numberp(op)) {
		return true
	} else if alTruthy(xaBeX64LeafInP(op, []any{9, 18, 19, 20, 59, 182})) {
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
			52,
			83,
			86,
			87,
			88,
			89,
			90,
			91,
			94,
			116,
			117,
			152,
			168,
			184,
			185,
			191,
			195,
		},
	)) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			4,
			10,
			11,
			12,
			13,
			16,
			31,
			32,
			33,
			34,
			35,
			36,
			57,
			58,
			61,
			62,
			63,
			64,
			65,
			66,
			67,
			80,
			96,
			115,
			137,
			138,
			141,
			142,
			183,
			207,
		},
	)) {
		return xaBeLeafX64FpSpP(nth(1, ins))
	} else if alTruthy(xaBeX64LeafInP(op, []any{79, 92, 95, 114, 140})) {
		return xaBeLeafX64FpSpP(nth(2, ins))
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			1,
			2,
			14,
			22,
			23,
			24,
			25,
			26,
			27,
			28,
			29,
			30,
			37,
			38,
			56,
			69,
			77,
			78,
			135,
			139,
			143,
			163,
			189,
			245,
			261,
			263,
		},
	)) {
		return alOr(xaBeLeafX64FpSpP(nth(1, ins)), func() any { return xaBeLeafX64FpSpP(nth(2, ins)) })
	} else if alTruthy(xaBeX64LeafInP(op, []any{3, 39, 136, 144})) {
		return alOr(xaBeLeafX64FpSpP(nth(1, ins)), func() any { return xaBeLeafX64FpSpP(nth(3, ins)) })
	} else if alTruthy(xaBeX64LeafInP(op, []any{76, 145, 196, 197})) {
		return alOr(xaBeLeafX64FpSpP(nth(2, ins)), func() any { return xaBeLeafX64FpSpP(nth(3, ins)) })
	} else if alTruthy(xaBeX64LeafInP(op, []any{40, 41, 42, 43, 44, 45, 120, 148, 187, 188, 246, 247, 248})) {
		return alOr(
			xaBeLeafX64FpSpP(nth(1, ins)),
			func() any {
				return alOr(xaBeLeafX64FpSpP(nth(2, ins)), func() any { return xaBeLeafX64FpSpP(nth(3, ins)) })
			},
		)
	} else {
		return alOr(xaBeX64LeafInP(4, alTail(ins)), func() any { return xaBeX64LeafInP(5, alTail(ins)) })
	}
}

// True when AArch64 GPR id r is x29 (29) or x30 (30), resp. also sp/xzr (31).
func xaBeLeafA64FpP(r any) any {
	return (alEqual(r, 29) || alEqual(r, 30))
}

func xaBeLeafA64FpSpP(r any) any {
	return (alEqual(r, 29) || alEqual(r, 30) || alEqual(r, 31))
}

// Fail-closed check: true when AArch64 MIR instruction `ins` implicitly writes x30 (`bl`/`blr`), names x29/x30 (or
// sp=31 outside valid XZR positions), or names 29/30/31 anywhere in `(cdr ins)` for any opcode outside the known
// leaf MIR catalogue (including writeback `stp-pre`/`str-pre`/`ldp-post`/`str-post` and atomics).
func xaBeLeafA64TouchesFpSpP(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!symbolp(op)) {
		return true
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("bl"), alSym("blr")})) {
		return true
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("lbl"),
			alSym("nop"),
			alSym("ret"),
			alSym("b"),
			alSym("bcond"),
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
			alSym("fcmp-d"),
			alSym("fcsel-d"),
		},
	)) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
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
			alSym("movz"),
			alSym("movn"),
			alSym("movk"),
			alSym("cset"),
			alSym("adr-ldr-x"),
			alSym("fmov-xd"),
		},
	)) {
		return xaBeLeafA64FpSpP(nth(1, ins))
	} else if alEq(op, alSym("ccmp-i")) {
		return xaBeLeafA64FpP(nth(1, ins))
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("fmov-dx"), alSym("scvtf-dx")})) {
		return xaBeLeafA64FpP(nth(2, ins))
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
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
			alSym("adds-i"),
			alSym("subs-i"),
			alSym("adds-i12"),
			alSym("subs-i12"),
		},
	)) {
		return alOr(xaBeLeafA64FpSpP(nth(1, ins)), func() any { return xaBeLeafA64FpSpP(nth(2, ins)) })
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("and-bm"),
			alSym("orr-bm"),
			alSym("eor-bm"),
			alSym("and-bm0"),
			alSym("orr-bm0"),
			alSym("eor-bm0"),
		},
	)) {
		return alOr(xaBeLeafA64FpSpP(nth(1, ins)), func() any { return xaBeLeafA64FpP(nth(2, ins)) })
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("cmp-r"),
			alSym("cmp-r-asr63"),
			alSym("tst-r"),
			alSym("cmp-r-lsl"),
			alSym("cmp-r-lsr"),
			alSym("cmp-r-asr"),
			alSym("tst-r-lsl"),
			alSym("tst-r-lsr"),
			alSym("tst-r-asr"),
		},
	)) {
		return alOr(xaBeLeafA64FpP(nth(1, ins)), func() any { return xaBeLeafA64FpP(nth(2, ins)) })
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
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
			alSym("csel"),
			alSym("csinc"),
			alSym("csinv"),
			alSym("csneg"),
		},
	)) {
		return alOr(
			xaBeLeafA64FpSpP(nth(1, ins)),
			func() any {
				return alOr(xaBeLeafA64FpP(nth(2, ins)), func() any { return xaBeLeafA64FpP(nth(3, ins)) })
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("madd"), alSym("msub")})) {
		return alOr(
			xaBeLeafA64FpSpP(nth(1, ins)),
			func() any {
				return alOr(
					xaBeLeafA64FpP(nth(2, ins)),
					func() any {
						return alOr(xaBeLeafA64FpP(nth(3, ins)), func() any { return xaBeLeafA64FpP(nth(4, ins)) })
					},
				)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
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
		},
	)) {
		return alOr(xaBeLeafA64FpSpP(nth(1, ins)), func() any { return xaBeLeafA64FpSpP(nth(2, ins)) })
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("str-x"),
			alSym("str-w"),
			alSym("str-h"),
			alSym("str-b"),
			alSym("stur-x"),
			alSym("stur-w"),
			alSym("stur-h"),
			alSym("stur-b"),
		},
	)) {
		return alOr(xaBeLeafA64FpP(nth(1, ins)), func() any { return xaBeLeafA64FpSpP(nth(2, ins)) })
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("ldr-d"),
			alSym("ldr-s"),
			alSym("ldur-d"),
			alSym("ldur-s"),
			alSym("str-d"),
			alSym("str-s"),
			alSym("stur-d"),
			alSym("stur-s"),
		},
	)) {
		return xaBeLeafA64FpSpP(nth(2, ins))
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
		return alOr(
			xaBeLeafA64FpSpP(nth(1, ins)),
			func() any {
				return alOr(xaBeLeafA64FpSpP(nth(2, ins)), func() any { return xaBeLeafA64FpSpP(nth(3, ins)) })
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb")})) {
		return alOr(
			xaBeLeafA64FpP(nth(1, ins)),
			func() any {
				return alOr(xaBeLeafA64FpSpP(nth(2, ins)), func() any { return xaBeLeafA64FpSpP(nth(3, ins)) })
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("ldr-rd"), alSym("ldr-rs"), alSym("str-rd"), alSym("str-rs")})) {
		return alOr(xaBeLeafA64FpSpP(nth(2, ins)), func() any { return xaBeLeafA64FpSpP(nth(3, ins)) })
	} else if alEq(op, alSym("ldp-off")) {
		return alOr(
			xaBeLeafA64FpSpP(nth(1, ins)),
			func() any {
				return alOr(xaBeLeafA64FpSpP(nth(2, ins)), func() any { return xaBeLeafA64FpSpP(nth(3, ins)) })
			},
		)
	} else if alEq(op, alSym("stp-off")) {
		return alOr(
			xaBeLeafA64FpP(nth(1, ins)),
			func() any {
				return alOr(xaBeLeafA64FpP(nth(2, ins)), func() any { return xaBeLeafA64FpSpP(nth(3, ins)) })
			},
		)
	} else {
		return alOr(
			xaBeX64LeafInP(29, alTail(ins)),
			func() any {
				return alOr(xaBeX64LeafInP(30, alTail(ins)), func() any { return xaBeX64LeafInP(31, alTail(ins)) })
			},
		)
	}
}

// Classify an x86-64 instruction touching rbp (5) as a memory base or index: `('load . disp)`, `('store . disp)`,
// `('bad . 0)` (indexed/lea rbp), or nil when it does not address via rbp.
func xaBeLeafX64RbpMem(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!numberp(op)) {
		return nil
	} else if (alTruthy(xaBeX64LeafInP(op, []any{2, 38, 95, 114, 135, 143, 245})) && alEqual(nth(2, ins), 5)) {
		return alCons(alSym("load"), nth(3, ins))
	} else if (alTruthy(xaBeX64LeafInP(op, []any{3, 39, 96, 115, 136, 142, 144})) && alEqual(nth(1, ins), 5)) {
		return alCons(alSym("store"), nth(2, ins))
	} else if (alTruthy(xaBeX64LeafInP(op, []any{14, 40, 42, 44, 120, 148, 187, 196, 197, 246, 247})) &&
		(alEqual(nth(2, ins), 5) || ((xaListLen(ins) > 3) && (!(op == 14)) && alEqual(nth(3, ins), 5)))) {
		return alCons(alSym("bad"), 0)
	} else if (alTruthy(xaBeX64LeafInP(op, []any{41, 43, 45, 188, 248})) &&
		(alEqual(nth(1, ins), 5) || alEqual(nth(2, ins), 5))) {
		return alCons(alSym("bad"), 0)
	} else {
		return nil
	}
}

// Classify an AArch64 instruction touching x29 (29) as a memory base: `('load . disp)`, `('store . disp)`,
// `('bad . 0)` (pair/register-offset x29), or nil when it does not address via x29.
func xaBeLeafA64FpMem(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!symbolp(op)) {
		return nil
	} else if (alTruthy(xaBeX64LeafInP(
			op,
			[]any{
				alSym("ldr-x"),
				alSym("ldr-w"),
				alSym("ldrsw-x"),
				alSym("ldr-h"),
				alSym("ldrsh-x"),
				alSym("ldr-b"),
				alSym("ldrsb-x"),
				alSym("ldr-d"),
				alSym("ldr-s"),
				alSym("ldur-x"),
				alSym("ldur-w"),
				alSym("ldursw-x"),
				alSym("ldur-h"),
				alSym("ldursh-x"),
				alSym("ldur-b"),
				alSym("ldursb-x"),
				alSym("ldur-d"),
				alSym("ldur-s"),
			},
		)) &&
		alEqual(nth(2, ins), 29)) {
		return alCons(alSym("load"), nth(3, ins))
	} else if (alTruthy(xaBeX64LeafInP(
			op,
			[]any{
				alSym("str-x"),
				alSym("str-w"),
				alSym("str-h"),
				alSym("str-b"),
				alSym("str-d"),
				alSym("str-s"),
				alSym("stur-x"),
				alSym("stur-w"),
				alSym("stur-h"),
				alSym("stur-b"),
				alSym("stur-d"),
				alSym("stur-s"),
			},
		)) &&
		alEqual(nth(2, ins), 29)) {
		return alCons(alSym("store"), nth(3, ins))
	} else if (alTruthy(xaBeX64LeafInP(
			op,
			[]any{alSym("ldp-off"), alSym("stp-off"), alSym("ldp-d-off"), alSym("stp-d-off")},
		)) &&
		alEqual(nth(3, ins), 29)) {
		return alCons(alSym("bad"), 0)
	} else if (alTruthy(xaBeX64LeafInP(
			op,
			[]any{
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
			},
		)) &&
		(alEqual(nth(2, ins), 29) || alEqual(nth(3, ins), 29))) {
		return alCons(alSym("bad"), 0)
	} else {
		return nil
	}
}

// Slice elements [i, vec-len(v)) of vector v as a list.
func xaBeLeafVecSlice(v any, i any) any {
	return xaBeLeafVecSliceAcc(v, i, nil)
}

func xaBeLeafVecSliceAcc(v any, i any, acc any) any {
	if (i >= alLen(v)) {
		return reverse(acc)
	} else {
		return xaBeLeafVecSliceAcc(v, alWrap((i + 1)), alCons(alVecRef(v, i), acc))
	}
}

// Fail-closed AArch64 GPR read classifier for scratch-liveness verification (`ret` implicitly reads x0..x7 and
// x19..x30; `cbz`/`cbnz`/`tbz`/`tbnz` read pos 1; unknown opcodes answer t).
func xaBeA64LeafReadsGprP(ins any, r any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!symbolp(op)) {
		return true
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("lbl"),
			alSym("nop"),
			alSym("b"),
			alSym("bcond"),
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
			alSym("fcmp-d"),
			alSym("fcsel-d"),
			alSym("movz"),
			alSym("movn"),
			alSym("cset"),
			alSym("adr-ldr-x"),
			alSym("fmov-xd"),
		},
	)) {
		return nil
	} else if alEq(op, alSym("ret")) {
		return (((r >= 0) && (r <= 7)) || ((r >= 19) && (r <= 30)))
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("movk"),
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
			alSym("ccmp-i"),
		},
	)) {
		return alEqual(nth(1, ins), r)
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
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
			alSym("adds-i"),
			alSym("subs-i"),
			alSym("adds-i12"),
			alSym("subs-i12"),
			alSym("fmov-dx"),
			alSym("scvtf-dx"),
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
			alSym("ldr-d"),
			alSym("ldr-s"),
			alSym("ldur-d"),
			alSym("ldur-s"),
			alSym("str-d"),
			alSym("str-s"),
			alSym("stur-d"),
			alSym("stur-s"),
		},
	)) {
		return alEqual(nth(2, ins), r)
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			alSym("cmp-r"),
			alSym("cmp-r-asr63"),
			alSym("tst-r"),
			alSym("cmp-r-lsl"),
			alSym("cmp-r-lsr"),
			alSym("cmp-r-asr"),
			alSym("tst-r-lsl"),
			alSym("tst-r-lsr"),
			alSym("tst-r-asr"),
			alSym("str-x"),
			alSym("str-w"),
			alSym("str-h"),
			alSym("str-b"),
			alSym("stur-x"),
			alSym("stur-w"),
			alSym("stur-h"),
			alSym("stur-b"),
		},
	)) {
		return (alEqual(nth(1, ins), r) || alEqual(nth(2, ins), r))
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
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
			alSym("csel"),
			alSym("csinc"),
			alSym("csinv"),
			alSym("csneg"),
			alSym("ldr-rx"),
			alSym("ldr-rw"),
			alSym("ldr-rh"),
			alSym("ldr-rb"),
			alSym("ldrsw-rx"),
			alSym("ldrsh-rx"),
			alSym("ldrsb-rx"),
			alSym("ldr-rd"),
			alSym("ldr-rs"),
			alSym("str-rd"),
			alSym("str-rs"),
		},
	)) {
		return (alEqual(nth(2, ins), r) || alEqual(nth(3, ins), r))
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb")})) {
		return (alEqual(nth(1, ins), r) || alEqual(nth(2, ins), r) || alEqual(nth(3, ins), r))
	} else if alTruthy(xaBeX64LeafInP(op, []any{alSym("madd"), alSym("msub")})) {
		return (alEqual(nth(2, ins), r) || alEqual(nth(3, ins), r) || alEqual(nth(4, ins), r))
	} else if alEq(op, alSym("ldp-off")) {
		return alEqual(nth(3, ins), r)
	} else if alEq(op, alSym("stp-off")) {
		return (alEqual(nth(1, ins), r) || alEqual(nth(2, ins), r) || alEqual(nth(3, ins), r))
	} else {
		return true
	}
}

// True when AArch64 MIR instruction `ins` unconditionally overwrites all of GPR `r` without reading `r`.
func xaBeA64LeafPureDefGprP(ins any, r any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return alAnd(
				(!(alTruthy(xaBeA64LeafReadsGprP(ins, r)))),
				func() any {
					return func() any {
						op := alHead(ins)
						return alOr(
							(alEq(op, alSym("ldp-off")) && (alEqual(nth(1, ins), r) || alEqual(nth(2, ins), r))),
							func() any {
								return alAnd(
									xaBeX64LeafInP(
										op,
										[]any{
											alSym("movz"),
											alSym("movn"),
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
									),
									func() any {
										return alEqual(nth(1, ins), r)
									},
								)
							},
						)
					}()
				},
			)
		},
	)
}

// Prove AArch64 GPR `r` (specifically `x16` after a spilled `raw-f64` copy pair) is never read before being
// defined on any reachable path from index `start` (catches `ret`, branch, ALU, move, store, and unknown-op reads).
func xaBeA64LeafRegDeadP(code any, start any, r any, lbls any, bail any) any {
	return xaBeA64LeafRegDeadWl(code, []any{start}, r, lbls, bail, map[any]any{})
}

func xaBeA64LeafRegDeadWl(code any, wl any, r any, lbls any, bail any, seen any) any {
	if (wl == nil) {
		return true
	} else {
		i := alHead(wl)
		rest := alTail(wl)
		if alHas(seen, i) {
			return xaBeA64LeafRegDeadWl(code, rest, r, lbls, bail, seen)
		} else if ((i < 0) || (i >= alLen(code))) {
			return nil
		} else {
			ins := alVecRef(code, i)
			op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
			s1 := alPut(seen, i, true)
			l := xaBeLeafMirBrLbl(ins, "aarch64")
			bailP := ((!(bail == nil)) && alEqual(l, bail))
			if (!symbolp(op)) {
				return nil
			} else if alEq(op, alSym("lbl")) {
				return xaBeA64LeafRegDeadWl(code, alCons(alWrap((i + 1)), rest), r, lbls, bail, s1)
			} else if alTruthy(xaBeA64LeafReadsGprP(ins, r)) {
				return nil
			} else if alEq(op, alSym("ret")) {
				return xaBeA64LeafRegDeadWl(code, rest, r, lbls, bail, s1)
			} else if alEq(op, alSym("b")) {
				if alTruthy(bailP) {
					if alEqual(r, 16) {
						return xaBeA64LeafRegDeadWl(code, rest, r, lbls, bail, s1)
					} else {
						return nil
					}
				} else if alHas(lbls, l) {
					return xaBeA64LeafRegDeadWl(code, alCons(alGet(lbls, l), rest), r, lbls, bail, s1)
				} else {
					return nil
				}
			} else if (!(l == nil)) {
				if alTruthy(bailP) {
					if alEqual(r, 16) {
						return xaBeA64LeafRegDeadWl(code, alCons(alWrap((i + 1)), rest), r, lbls, bail, s1)
					} else {
						return nil
					}
				} else if alHas(lbls, l) {
					return xaBeA64LeafRegDeadWl(
						code,
						alCons(alWrap((i + 1)), alCons(alGet(lbls, l), rest)),
						r,
						lbls,
						bail,
						s1,
					)
				} else {
					return nil
				}
			} else if alTruthy(xaBeA64LeafPureDefGprP(ins, r)) {
				return xaBeA64LeafRegDeadWl(code, rest, r, lbls, bail, s1)
			} else {
				return xaBeA64LeafRegDeadWl(code, alCons(alWrap((i + 1)), rest), r, lbls, bail, s1)
			}
		}
	}
}

// True when GPR dst satisfies the exact descriptor home for an integer/bool/ptr stack load (`scratch` for spilled homes;
// `'reg` wildcard is never admitted).
func xaBeLeafStkGprHomeOkP(dst any, home any, isa any, scratch any) any {
	return alAnd(
		xaBeLeafStkGprOkP(dst, isa),
		func() any {
			return func() any {
				if (pairp(home) && alEq(alHead(home), alSym("gpr"))) {
					return alEqual(dst, alTail(home))
				} else if (pairp(home) && alEq(alHead(home), alSym("mem"))) {
					return alEqual(dst, scratch)
				} else {
					return nil
				}
			}()
		},
	)
}

// True when x86-64 MIR instruction `ins` is one straight-line in-place `r11` tag-conversion op.
func xaBeLeafX64R11ConvP(ins any) any {
	return (alEqual(ins, []any{34, 11, 3}) ||
		alEqual(ins, []any{28, 11, 11}) ||
		alEqual(ins, []any{10, 11, 0}) ||
		alEqual(ins, []any{140, "ne", 11}) ||
		alEqual(ins, []any{141, 11}) ||
		alEqual(ins, []any{56, 11, 11}))
}

// Index immediately after `(3 5 off 11)` following 0..fuel straight-line r11 tag-conversion ops, or -1 on mismatch.
func xaBeLeafX64MemStoreEnd(code any, j any, off any, fuel any) any {
	if ((j >= alLen(code)) || (fuel < 0)) {
		return -1
	} else if alEqual(alVecRef(code, j), []any{3, 5, off, 11}) {
		return alWrap((j + 1))
	} else if alTruthy(xaBeLeafX64R11ConvP(alVecRef(code, j))) {
		return xaBeLeafX64MemStoreEnd(code, alWrap((j + 1)), off, alWrap((fuel - 1)))
	} else {
		return -1
	}
}

// Legacy boolean wrapper for spilled non-f64 x86-64 store verification.
func xaBeLeafX64MemStoreOkP(code any, j any, off any, fuel any) any {
	return (xaBeLeafX64MemStoreEnd(code, j, off, fuel) > 0)
}

// Verify a spilled non-f64 x86-64 caller-stack unit from conversion start j0: exact store `(3 5 off 11)` after 0..4
// straight-line r11 conversions AND `r11` provably dead on every path after that store; returns end index or -1.
func xaBeLeafX64MemUnitEnd(code any, j0 any, off any, tails any) any {
	end := xaBeLeafX64MemStoreEnd(code, j0, off, 4)
	if ((end > 0) &&
		alTruthy(xaBeX64LeafR11DeadP(xaBeLeafVecSlice(code, end), 11, tails, map[any]any{}))) {
		return end
	} else {
		return -1
	}
}

// True when AArch64 MIR instruction `ins` is one straight-line in-place `x16` tag-conversion op.
func xaBeLeafA64X16ConvP(ins any) any {
	return alOr(
		alAnd(
			pairp(ins),
			func() any {
				return alAnd(
					xaBeX64LeafInP(alHead(ins), []any{alSym("ubfm"), alSym("sbfm")}),
					func() any {
						return (alEqual(nth(1, ins), 16) && alEqual(nth(2, ins), 16))
					},
				)
			},
		),
		func() any {
			return (alEqual(ins, []any{alSym("tst-bm"), 16, 0, 7}) ||
				alEqual(ins, []any{alSym("cmp-i"), 16, 0}) ||
				alEqual(ins, []any{alSym("cset"), 16, "ne"}))
		},
	)
}

// Index immediately after `(stur-x 16 29 off)` following 0..fuel straight-line x16 tag-conversion ops, or -1.
func xaBeLeafA64MemStoreEnd(code any, j any, off any, fuel any) any {
	if ((j >= alLen(code)) || (fuel < 0)) {
		return -1
	} else if alEqual(alVecRef(code, j), []any{alSym("stur-x"), 16, 29, off}) {
		return alWrap((j + 1))
	} else if alTruthy(xaBeLeafA64X16ConvP(alVecRef(code, j))) {
		return xaBeLeafA64MemStoreEnd(code, alWrap((j + 1)), off, alWrap((fuel - 1)))
	} else {
		return -1
	}
}

// Legacy boolean wrapper for spilled non-f64 AArch64 store verification.
func xaBeLeafA64MemStoreOkP(code any, j any, off any, fuel any) any {
	return (xaBeLeafA64MemStoreEnd(code, j, off, fuel) > 0)
}

// Verify a spilled non-f64 AArch64 caller-stack unit from conversion start j0: exact store `(stur-x 16 29 off)`
// after 0..3 straight-line x16 conversions AND `x16` provably dead on every path after that store; returns end or -1.
func xaBeLeafA64MemUnitEnd(code any, j0 any, off any, lbls any, bail any) any {
	end := xaBeLeafA64MemStoreEnd(code, j0, off, 3)
	if ((end > 0) && alTruthy(xaBeA64LeafRegDeadP(code, end, 16, lbls, bail))) {
		return end
	} else {
		return -1
	}
}

// True when any register id in list `rs` is already present in map `m`.
func xaBeLeafAnyInMapP(rs any, m any) any {
	if (rs == nil) {
		return nil
	} else if alHas(m, alHead(rs)) {
		return true
	} else {
		return xaBeLeafAnyInMapP(alTail(rs), m)
	}
}

// Verify an x86-64 caller-stack access at index i (Section 3.5): returns 0 when code[i] does not touch [rbp + >=0]
// (and does not illegally touch rsp/rbp), `(list unit-len disp written-gprs home-gpr)` when it is a verified read-only
// caller-stack load unit (`raw-i32` mov-rm32+movsx-rr pair, spilled `raw-f64` r11 pair, spilled non-f64 unit with
// scratch-dead walk after its store, or exact-width load into its exact descriptor home), or 'bad on any violation.
func xaBeLeafX64StkAt(code any, i any, stkDesc any, flo any, fhi any, win64P any, tails any) any {
	ins := alVecRef(code, i)
	rm := xaBeLeafX64RbpMem(ins)
	if (rm == nil) {
		if alTruthy(xaBeLeafX64TouchesFpSpP(ins)) {
			return alSym("bad")
		} else {
			return 0
		}
	} else if alEq(alHead(rm), alSym("bad")) {
		return alSym("bad")
	} else if ((!numberp(alTail(rm))) || (alTail(rm) < 0)) {
		op := alHead(ins)
		if (numberp(alTail(rm)) &&
			alTruthy(xaBeLeafPrivSlotP(alTail(rm), flo, fhi)) &&
			(((op == 2) && (!(alTruthy(xaBeLeafX64FpSpP(nth(1, ins)))))) ||
				((op == 3) && (!(alTruthy(xaBeLeafX64FpSpP(nth(3, ins)))))) ||
				(op == 95) ||
				(op == 96) ||
				(op == 142))) {
			return 0
		} else {
			return alSym("bad")
		}
	} else if alEq(alHead(rm), alSym("store")) {
		return alSym("bad")
	} else {
		op := alHead(ins)
		disp := alTail(rm)
		e := xaBeLeafStkEntry(stkDesc, disp)
		if ((e == nil) || alEq(nth(3, e), alSym("dead"))) {
			return alSym("bad")
		} else {
			tag := nth(1, e)
			home := nth(3, e)
			nx := func() any { if (alWrap((i + 1)) < alLen(code)) { return alVecRef(code, alWrap((i + 1))) }; return nil }()
			if alEqual(tag, "raw-i32") {
				if ((op == 135) &&
					alTruthy(xaBeLeafStkGprOkP(nth(1, ins), "x86-64")) &&
					pairp(nx) &&
					alEqual(alHead(nx), 145) &&
					alEqual(nth(1, nx), 32) &&
					alEqual(nth(3, nx), nth(1, ins)) &&
					alTruthy(xaBeLeafStkGprHomeOkP(nth(2, nx), home, "x86-64", 11))) {
					treg := nth(1, ins)
					dreg := nth(2, nx)
					if (pairp(home) && alEq(alHead(home), alSym("mem"))) {
						end := xaBeLeafX64MemUnitEnd(code, alWrap((i + 2)), alTail(home), tails)
						if ((end > 0) &&
							(alEqual(treg, 11) ||
								alTruthy(xaBeX64LeafR11DeadP(xaBeLeafVecSlice(code, alWrap((i + 2))), treg, tails, map[any]any{})))) {
							return []any{
								alWrap((end - i)),
								disp,
								func() any { if alEqual(treg, 11) { return []any{11} }; return []any{treg, 11} }(),
								nil,
							}
						} else {
							return alSym("bad")
						}
					} else if (alEqual(treg, dreg) ||
						alTruthy(xaBeX64LeafR11DeadP(xaBeLeafVecSlice(code, alWrap((i + 2))), treg, tails, map[any]any{}))) {
						return []any{
							2,
							disp,
							func() any { if alEqual(treg, dreg) { return []any{dreg} }; return []any{treg, dreg} }(),
							dreg,
						}
					} else {
						return alSym("bad")
					}
				} else {
					return alSym("bad")
				}
			} else if alEqual(tag, "raw-f64") {
				if (pairp(home) && alEq(alHead(home), alSym("mem"))) {
					if (alEqual(ins, []any{2, 11, 5, disp}) &&
						alEqual(nx, []any{3, 5, alTail(home), 11}) &&
						alTruthy(xaBeLeafPrivSlotP(alTail(home), flo, fhi)) &&
						alTruthy(xaBeX64LeafR11DeadP(xaBeLeafVecSlice(code, alWrap((i + 2))), 11, tails, map[any]any{}))) {
						return []any{2, disp, []any{11}, nil}
					} else {
						return alSym("bad")
					}
				} else if ((op == 95) &&
					alTruthy(xaBeX64LeafXmmOkP(nth(1, ins), win64P)) &&
					alEqual(home, alCons(alSym("fpr"), nth(1, ins)))) {
					return []any{1, disp, nil, nil}
				} else {
					return alSym("bad")
				}
			} else if ((alEqual(tag, "raw-u32") && (op == 135)) ||
				(alEqual(tag, "raw-bool") && (op == 38)) ||
				((!(alEqual(tag, "raw-u32"))) && (!(alEqual(tag, "raw-bool"))) && (op == 2))) {
				if alTruthy(xaBeLeafStkGprHomeOkP(nth(1, ins), home, "x86-64", 11)) {
					if (pairp(home) && alEq(alHead(home), alSym("mem"))) {
						end := xaBeLeafX64MemUnitEnd(code, alWrap((i + 1)), alTail(home), tails)
						if (end > 0) {
							return []any{alWrap((end - i)), disp, []any{11}, nil}
						} else {
							return alSym("bad")
						}
					} else {
						return []any{1, disp, []any{nth(1, ins)}, nth(1, ins)}
					}
				} else {
					return alSym("bad")
				}
			} else {
				return alSym("bad")
			}
		}
	}
}

// Verify an AArch64 caller-stack access at index i (Section 3.5): returns 0, `(list unit-len disp written-gprs home-gpr)`, or 'bad.
func xaBeLeafA64StkAt(code any, i any, stkDesc any, flo any, fhi any, lbls any, bail any) any {
	ins := alVecRef(code, i)
	rm := xaBeLeafA64FpMem(ins)
	if (rm == nil) {
		if alTruthy(xaBeLeafA64TouchesFpSpP(ins)) {
			return alSym("bad")
		} else {
			return 0
		}
	} else if alEq(alHead(rm), alSym("bad")) {
		return alSym("bad")
	} else if ((!numberp(alTail(rm))) || (alTail(rm) < 0)) {
		op := alHead(ins)
		if (numberp(alTail(rm)) &&
			alTruthy(xaBeLeafPrivSlotP(alTail(rm), flo, fhi)) &&
			((alEq(op, alSym("ldur-x")) && (!(alTruthy(xaBeLeafA64FpSpP(nth(1, ins)))))) ||
				(alEq(op, alSym("stur-x")) && (!(alTruthy(xaBeLeafA64FpP(nth(1, ins)))))) ||
				alEq(op, alSym("ldur-d")) ||
				alEq(op, alSym("stur-d")))) {
			return 0
		} else {
			return alSym("bad")
		}
	} else if alEq(alHead(rm), alSym("store")) {
		return alSym("bad")
	} else {
		op := alHead(ins)
		disp := alTail(rm)
		e := xaBeLeafStkEntry(stkDesc, disp)
		if ((e == nil) || alEq(nth(3, e), alSym("dead"))) {
			return alSym("bad")
		} else {
			tag := nth(1, e)
			home := nth(3, e)
			nx := func() any { if (alWrap((i + 1)) < alLen(code)) { return alVecRef(code, alWrap((i + 1))) }; return nil }()
			if alEqual(tag, "raw-f64") {
				if (pairp(home) && alEq(alHead(home), alSym("mem"))) {
					if (alEqual(ins, []any{alSym("ldr-x"), 16, 29, disp}) &&
						alEqual(nx, []any{alSym("stur-x"), 16, 29, alTail(home)}) &&
						alTruthy(xaBeLeafPrivSlotP(alTail(home), flo, fhi)) &&
						alTruthy(xaBeA64LeafRegDeadP(code, alWrap((i + 2)), 16, lbls, bail))) {
						return []any{2, disp, []any{16}, nil}
					} else {
						return alSym("bad")
					}
				} else if (alEq(op, alSym("ldr-d")) &&
					alTruthy(xaBeLeafStkFprOkP(nth(1, ins), "aarch64", nil)) &&
					alEqual(home, alCons(alSym("fpr"), nth(1, ins)))) {
					return []any{1, disp, nil, nil}
				} else {
					return alSym("bad")
				}
			} else if ((alEqual(tag, "raw-i32") && alEq(op, alSym("ldrsw-x"))) ||
				(alEqual(tag, "raw-u32") && alEq(op, alSym("ldr-w"))) ||
				(alEqual(tag, "raw-bool") && alEq(op, alSym("ldr-b"))) ||
				((!(alEqual(tag, "raw-i32"))) &&
					(!(alEqual(tag, "raw-u32"))) &&
					(!(alEqual(tag, "raw-bool"))) &&
					alEq(op, alSym("ldr-x")))) {
				if alTruthy(xaBeLeafStkGprHomeOkP(nth(1, ins), home, "aarch64", 16)) {
					if (pairp(home) && alEq(alHead(home), alSym("mem"))) {
						end := xaBeLeafA64MemUnitEnd(code, alWrap((i + 1)), alTail(home), lbls, bail)
						if (end > 0) {
							return []any{alWrap((end - i)), disp, []any{16}, nil}
						} else {
							return alSym("bad")
						}
					} else {
						return []any{1, disp, []any{nth(1, ins)}, nth(1, ins)}
					}
				} else {
					return alSym("bad")
				}
			} else {
				return alSym("bad")
			}
		}
	}
}

// Forward OR fixpoint of `touched` (a NON_PRE instruction executed) AND caller-stack load verification (Section 3.5)
// over the clone CFG from entry (index 0, synthetic incoming `false`). When `div-pre-ok-p` is `t` (passed ONLY after
// `xa-be-x64-leaf-div-ok-p` / `xa-be-a64-leaf-div-ok-p` proved every division in `code` non-trapping and witness-bound),
// verified non-trapping `div`/`idiv`/`sdiv`/`udiv` stay replayable in `PRE` (zero memory, zero FP, zero `#DE`).
func xaBeLeafPrefixOkEx2P(code any, isa any, bail any, stkDesc any, flo any, fhi any, win64P any, divPreOkP any) any {
	if (!(alTruthy(xaBeLeafStkDescOkP(stkDesc, isa, flo, fhi, win64P)))) {
		return nil
	} else {
		x64P := alEqual(isa, "x86-64")
		lblOp := func() any { if alTruthy(x64P) { return 0 }; return alSym("lbl") }()
		lbls := xaBeLeafMirLabels(code, 0, lblOp, map[any]any{})
		tails0 := func() any { if alTruthy(x64P) { return xaBeX64LeafLabelTails(xaBeLeafVecSlice(code, 0), map[any]any{}) }; return nil }()
		tails := func() any { if (alTruthy(x64P) && (!(bail == nil))) { return alPut(tails0, bail, []any{[]any{21}}) }; return tails0 }()
		ctx := []any{code, isa, bail, lbls, stkDesc, flo, fhi, win64P, tails, divPreOkP}
		lbl0P := ((alLen(code) > 0) && pairp(alVecRef(code, 0)) && alEqual(alHead(alVecRef(code, 0)), lblOp))
		loop0P := alAnd(
			lbl0P,
			func() any {
				return alAnd(
					pairp(stkDesc),
					func() any {
						return xaBeLeafMirHasBrToP(code, 0, isa, nth(1, alVecRef(code, 0)))
					},
				)
			},
		)
		r0 := func() any {
			if alTruthy(loop0P) {
				return alSym("fail")
			} else {
				return xaBeLeafPrefixBlkEx(
					ctx,
					func() any { if alTruthy(lbl0P) { return 1 }; return 0 }(),
					nil,
					true,
					map[any]any{},
					map[any]any{},
					nil,
				)
			}
		}()
		if alEq(r0, alSym("fail")) {
			return nil
		} else {
			return xaBeLeafPrefixWlEx(ctx, r0, alPut(map[any]any{}, 0, nil))
		}
	}
}

// Legacy 7-arg entry (unwitnessed divisions remain NON_PRE).
func xaBeLeafPrefixOkExP(code any, isa any, bail any, stkDesc any, flo any, fhi any, win64P any) any {
	return xaBeLeafPrefixOkEx2P(code, isa, bail, stkDesc, flo, fhi, win64P, nil)
}

// Legacy 3-arg entry for existing callers/selftests (zero caller-stack slots allowed, divisions NON_PRE).
func xaBeLeafPrefixOkP(code any, isa any, bail any) any {
	return xaBeLeafPrefixOkEx2P(code, isa, bail, nil, -4096, 0, nil, nil)
}

// Worklist over `(index . touched)` block-start states (every queued block after index 0 runs with in-entry-p = nil).
func xaBeLeafPrefixWlEx(ctx any, wl any, st any) any {
	if (wl == nil) {
		return true
	} else {
		i := alHead(alHead(wl))
		tin := alTail(alHead(wl))
		old := func() any { if alHas(st, i) { return alGet(st, i) }; return alSym("none") }()
		if (alEqual(old, true) || (alEqual(old, nil) && (tin == nil))) {
			return xaBeLeafPrefixWlEx(ctx, alTail(wl), st)
		} else {
			nt := alOr(tin, func() any { return alEqual(old, true) })
			r := xaBeLeafPrefixBlkEx(ctx, alWrap((i + 1)), nt, nil, nil, nil, alTail(wl))
			if alEq(r, alSym("fail")) {
				return nil
			} else {
				return xaBeLeafPrefixWlEx(ctx, r, alPut(st, i, nt))
			}
		}
	}
}

// True when ins is a pure bit-exact entry-parcopy FPR register move (`movsd-xx` / `movdqa` on x86-64, `fmov-dd` on
// AArch64) touching only allowed volatile FPRs (changes zero MXCSR/FPSR flags and zero memory; Section 3.5 entry
// parallel copies, admitted strictly while in the entry unpacking prefix `ie-p` before any NON_PRE op).
func xaBeLeafEntryFprCopyP(ins any, isa any, win64P any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return func() any {
				if alEqual(isa, "x86-64") {
					return alAnd(
						xaBeX64LeafInP(alHead(ins), []any{94, 152}),
						func() any {
							return alAnd(
								xaBeLeafStkFprOkP(nth(1, ins), isa, win64P),
								func() any {
									return xaBeLeafStkFprOkP(nth(2, ins), isa, win64P)
								},
							)
						},
					)
				} else {
					return alAnd(
						alEq(alHead(ins), alSym("fmov-dd")),
						func() any {
							return alAnd(
								xaBeLeafStkFprOkP(nth(1, ins), isa, nil),
								func() any {
									return xaBeLeafStkFprOkP(nth(2, ins), isa, nil)
								},
							)
						},
					)
				}
			}()
		},
	)
}

// Walk straight-line code from i with touched state tin, entry-prefix flag ie-p, loaded-displacement map loaded,
// and loaded-GPR-home map lgprs; returns updated worklist or 'fail on any violation.
func xaBeLeafPrefixBlkEx(ctx any, i any, tin any, ieP any, loaded any, lgprs any, wl any) any {
	code := alVecRef(ctx, 0)
	isa := alVecRef(ctx, 1)
	bail := alVecRef(ctx, 2)
	lbls := alVecRef(ctx, 3)
	stkDesc := alVecRef(ctx, 4)
	flo := alVecRef(ctx, 5)
	fhi := alVecRef(ctx, 6)
	win64P := alVecRef(ctx, 7)
	tails := alVecRef(ctx, 8)
	divPreP := alVecRef(ctx, 9)
	if (i >= alLen(code)) {
		if (alTruthy(ieP) && (!(alTruthy(xaBeLeafStkAllLoadedP(stkDesc, loaded))))) {
			return alSym("fail")
		} else {
			return wl
		}
	} else {
		ins := alVecRef(code, i)
		x64P := alEqual(isa, "x86-64")
		lblP := (pairp(ins) &&
			alEqual(alHead(ins), func() any { if alTruthy(x64P) { return 0 }; return alSym("lbl") }()))
		l := xaBeLeafMirBrLbl(ins, isa)
		bailP := ((!(bail == nil)) && alEqual(l, bail))
		if (alTruthy(lblP) && (i > 0)) {
			if (alTruthy(ieP) && (!(alTruthy(xaBeLeafStkAllLoadedP(stkDesc, loaded))))) {
				return alSym("fail")
			} else {
				return alCons(alCons(i, tin), wl)
			}
		} else if (alTruthy(bailP) && alTruthy(tin)) {
			return alSym("fail")
		} else {
			stk := func() any { if alTruthy(x64P) { return xaBeLeafX64StkAt(code, i, stkDesc, flo, fhi, win64P, tails) }; return xaBeLeafA64StkAt(code, i, stkDesc, flo, fhi, lbls, bail) }()
			if alEq(stk, alSym("bad")) {
				return alSym("fail")
			} else if pairp(stk) {
				ulen := nth(0, stk)
				disp := nth(1, stk)
				wgprs := nth(2, stk)
				hgpr := nth(3, stk)
				if (alTruthy(tin) ||
					(!alTruthy(ieP)) ||
					alHas(loaded, disp) ||
					alTruthy(xaBeLeafAnyInMapP(wgprs, lgprs))) {
					return alSym("fail")
				} else {
					return xaBeLeafPrefixBlkEx(
						ctx,
						alWrap((i + ulen)),
						nil,
						ieP,
						alPut(loaded, disp, true),
						func() any { if (hgpr == nil) { return lgprs }; return alPut(lgprs, hgpr, true) }(),
						wl,
					)
				}
			} else {
				preOk := alOr(
					func() any { if alTruthy(x64P) { return xaBeX64LeafPreInsExP(ins, flo, fhi) }; return xaBeA64LeafPreInsExP(ins, flo, fhi) }(),
					func() any {
						return alOr(
							alAnd(
								divPreP,
								func() any {
									return alAnd(
										pairp(ins),
										func() any {
											return func() any { if alTruthy(x64P) { return xaBeX64LeafInP(alHead(ins), []any{65, 66}) }; return xaBeX64LeafInP(alHead(ins), []any{alSym("sdiv"), alSym("udiv")}) }()
										},
									)
								},
							),
							func() any {
								return alAnd(
									ieP,
									func() any {
										return alAnd((!alTruthy(tin)), func() any { return xaBeLeafEntryFprCopyP(ins, isa, win64P) })
									},
								)
							},
						)
					},
				)
				t1 := alOr(tin, func() any { return (!alTruthy(preOk)) })
				ie1 := alAnd(ieP, func() any { return ((l == nil) && (!alTruthy(lblP)) && (!alTruthy(t1))) })
				exitingIe := alAnd(
					ieP,
					func() any {
						return alOr((!alTruthy(ie1)), func() any { return xaBeLeafMirTermP(ins, isa) })
					},
				)
				if (alTruthy(exitingIe) && (!(alTruthy(xaBeLeafStkAllLoadedP(stkDesc, loaded))))) {
					return alSym("fail")
				} else if alTruthy(xaBeLeafMirTermP(ins, isa)) {
					if ((l == nil) || alTruthy(bailP)) {
						return wl
					} else if alHas(lbls, l) {
						return alCons(alCons(alGet(lbls, l), tin), wl)
					} else {
						return alSym("fail")
					}
				} else if ((!(l == nil)) && (!alTruthy(bailP))) {
					if alHas(lbls, l) {
						return xaBeLeafPrefixBlkEx(
							ctx,
							alWrap((i + 1)),
							t1,
							nil,
							nil,
							nil,
							alCons(alCons(alGet(lbls, l), tin), wl),
						)
					} else {
						return alSym("fail")
					}
				} else {
					return xaBeLeafPrefixBlkEx(
						ctx,
						alWrap((i + 1)),
						t1,
						ie1,
						func() any { if alTruthy(ie1) { return loaded }; return nil }(),
						func() any { if alTruthy(ie1) { return lgprs }; return nil }(),
						wl,
					)
				}
			}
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

// Inverse x86-64 condition code ("" for unknown).
func xaBeX64LeafInvCc(cc any) any {
	if alEqual(cc, "e") {
		return "ne"
	} else if alEqual(cc, "ne") {
		return "e"
	} else if alEqual(cc, "g") {
		return "le"
	} else if alEqual(cc, "le") {
		return "g"
	} else if alEqual(cc, "ge") {
		return "l"
	} else if alEqual(cc, "l") {
		return "ge"
	} else if alEqual(cc, "a") {
		return "be"
	} else if alEqual(cc, "be") {
		return "a"
	} else if alEqual(cc, "ae") {
		return "b"
	} else if alEqual(cc, "b") {
		return "ae"
	} else if alEqual(cc, "s") {
		return "ns"
	} else if alEqual(cc, "ns") {
		return "s"
	} else {
		return ""
	}
}

// Reaching straight-line flag-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
// branches, or flag-writers (Section 3.4 (d)), or nil.
func xaBeX64LeafReachFlagAny(code any, p any) any {
	return xaBeX64LeafRfaLoop(code, alWrap((p - 1)))
}

func xaBeX64LeafRfaLoop(code any, q any) any {
	if (q < 0) {
		return nil
	} else {
		ins := alVecRef(code, q)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if ((!numberp(op)) || alEqual(op, 0) || alTruthy(xaBeX64LeafInP(op, []any{5, 6, 7, 8, 21}))) {
			return nil
		} else if alTruthy(xaBeX64LeafFlagsMayWriteP(ins)) {
			return alCons(q, ins)
		} else {
			return xaBeX64LeafRfaLoop(code, alWrap((q - 1)))
		}
	}
}

// True when no instruction in index range [lo, hi) writes GPR r.
func xaBeX64LeafNoWriteIn(code any, lo any, hi any, r any) any {
	if (lo >= hi) {
		return true
	} else if alTruthy(xaBeX64LeafWritesP(alVecRef(code, lo), r)) {
		return nil
	} else {
		return xaBeX64LeafNoWriteIn(code, alWrap((lo + 1)), hi, r)
	}
}

// True when branch at index p with condition cc (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`
// via its reaching flag-defining instruction `(q . ti)`: `ti` tests register `tr`, `tr` is untouched in `(q, p)`,
// `ti` + `cc` prove `tr != 0`, AND `same-val-p` proves `tr == cur` at `p - 1` (handling peephole copy-propagation
// of `mov cur, tr; test tr, tr; jcc` with zero intervening labels or writes to `cur`/`tr`).
func xaBeX64LeafNzAtP(code any, p any, cc any, takenP any, cur any) any {
	rf := xaBeX64LeafReachFlagAny(code, p)
	q := func() any { if alTruthy(rf) { return alHead(rf) }; return -1 }()
	ti := func() any { if alTruthy(rf) { return alTail(rf) }; return nil }()
	tr := func() any { if (alTruthy(ti) && pairp(alTail(ti)) && numberp(nth(1, ti))) { return nth(1, ti) }; return nil }()
	return alAnd(
		tr,
		func() any {
			return alAnd(
				xaBeX64LeafNoWriteIn(code, alWrap((q + 1)), p, tr),
				func() any {
					return alAnd(
						xaBeX64LeafNzBranchP(ti, cc, takenP, tr),
						func() any {
							return xaBeX64LeafSameValP(code, alWrap((p - 1)), tr, cur)
						},
					)
				},
			)
		},
	)
}

// True when `test-ins` immediately feeding branch condition `cc` (taken when `taken-p`, else fallthrough) proves
// full-width 64-bit `cur != 0`: ZF-producing zero tests for `ne`, `test r, r` / `cmp r, 0` for `s`, and `test r, r` /
// `cmp r, i32` for ordered nonzero bounds (`g` with c>=0, `ge` with c>=1, `l` with c<=0, `le` with c<=-1, `a`, `ae` with c!=0).
func xaBeX64LeafNzBranchP(testIns any, cc any, takenP any, cur any) any {
	if (testIns == nil) {
		return nil
	} else {
		ecc := func() any { if alTruthy(takenP) { return cc }; return xaBeX64LeafInvCc(cc) }()
		if alEqual(ecc, "ne") {
			return xaBeX64LeafZeroTestP(testIns, cur)
		} else if alEqual(ecc, "s") {
			return (alEqual(testIns, []any{28, cur, cur}) || alEqual(testIns, []any{10, cur, 0}))
		} else if alTruthy(xaBeX64LeafInP(ecc, []any{"g", "ge", "l", "le", "a", "ae"})) {
			c := func() any {
				if alEqual(testIns, []any{28, cur, cur}) {
					return 0
				} else if (pairp(testIns) &&
					alEqual(alHead(testIns), 10) &&
					alEqual(nth(1, testIns), cur) &&
					alTruthy(xaBeX64LeafI32P(nth(2, testIns)))) {
					return nth(2, testIns)
				} else {
					return nil
				}
			}()
			if (c == nil) {
				return nil
			} else if alEqual(ecc, "g") {
				return (c >= 0)
			} else if alEqual(ecc, "ge") {
				return (c >= 1)
			} else if alEqual(ecc, "l") {
				return (c <= 0)
			} else if alEqual(ecc, "le") {
				return (c <= -1)
			} else if alEqual(ecc, "a") {
				return true
			} else if alEqual(ecc, "ae") {
				return (!(c == 0))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
// starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
// other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
// test never satisfies W1 (Sol R2-H1). W2: only a zero or ordered nonzero test of the chain register (or a straight-line
// copy alias proved equal by `same-val-p`) whose nonzero edge leads to the division, never a constant. Copy links are
// `mov cur, src` and, ONLY under `('w2 . t)`, at most one `sar cur, 3` whose input carries a MIR low3-zero proof.
func xaBeX64LeafWwalk(code any, lbls any, preds any, p any, cur any, sarP any, w any, zin any, seen any, fuel any) any {
	if ((p < 0) || (fuel <= 0)) {
		return nil
	} else {
		ins := alVecRef(code, p)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEqual(op, 0) {
			l := nth(1, ins)
			prev := func() any { if alHas(seen, l) { return alGet(seen, l) }; return nil }()
			st := alCons(cur, sarP)
			if alTruthy(member(st, prev)) {
				return true
			} else if ((p == 0) || ((!(alHas(preds, l))) && (xaBeLeafMirFallPred(code, p, "x86-64") < 0))) {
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
					alPut(seen, l, alCons(st, prev)),
					alWrap((fuel - 1)),
				)
			}
		} else if (cur < 0) {
			if (alEqual(op, 3) &&
				alEqual(nth(1, ins), 5) &&
				alEqual(nth(2, ins), cur) &&
				numberp(nth(3, ins)) &&
				(nth(3, ins) >= 0)) {
				return xaBeX64LeafWwalk(
					code,
					lbls,
					preds,
					alWrap((p - 1)),
					nth(3, ins),
					sarP,
					w,
					zin,
					seen,
					alWrap((fuel - 1)),
				)
			} else if alTruthy(xaBeX64LeafSlotWrittenP(ins, cur)) {
				return nil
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
		} else if alTruthy(xaBeX64LeafInP(op, []any{5, 6})) {
			if (alTruthy(xaBeLeafW2P(w)) && alTruthy(xaBeX64LeafNzAtP(code, p, nth(1, ins), nil, cur))) {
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
		} else if (alEqual(op, 2) && alEqual(nth(2, ins), 5) && numberp(nth(3, ins)) && (nth(3, ins) < 0)) {
			return xaBeX64LeafWwalk(
				code,
				lbls,
				preds,
				alWrap((p - 1)),
				nth(3, ins),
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
// taken edge of a reaching nonzero test of cur (or straight-line copy alias) is one; a `je` edge testing `cur == 0` is
// rejected; every other edge (and, under W1, every zero-test edge) continues the walk.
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
		rf := func() any { if ((cur >= 0) && alTruthy(xaBeX64LeafInP(alHead(b), []any{5, 6}))) { return xaBeX64LeafReachFlagAny(code, j) }; return nil }()
		ti := func() any { if alTruthy(rf) { return alTail(rf) }; return nil }()
		return alAnd(
			func() any {
				if ((cur >= 0) &&
					alTruthy(xaBeLeafW2P(w)) &&
					alTruthy(xaBeX64LeafInP(alHead(b), []any{5, 6})) &&
					alTruthy(xaBeX64LeafNzAtP(code, j, nth(1, b), true, cur))) {
					return true
				} else {
					return alAnd(
						(!((cur >= 0) &&
							alTruthy(xaBeX64LeafInP(alHead(b), []any{5, 6})) &&
							alEqual(nth(1, b), "e") &&
							((ti == nil) || alTruthy(xaBeX64LeafZeroTestP(ti, cur))))),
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
			prev := func() any { if alHas(seen, l) { return alGet(seen, l) }; return nil }()
			fp := xaBeLeafMirFallPred(code, p, "x86-64")
			if alTruthy(member(r, prev)) {
				return true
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
					alPut(seen, l, alCons(r, prev)),
					alWrap((fuel - 1)),
				)
			}
		} else if (r < 0) {
			if (alEqual(op, 3) && alEqual(nth(1, ins), 5) && alEqual(nth(2, ins), r) && numberp(nth(3, ins))) {
				return xaBeX64LeafZwalk(code, preds, alWrap((p - 1)), nth(3, ins), zin, seen, alWrap((fuel - 1)))
			} else if (alEqual(op, 142) && alEqual(nth(1, ins), 5) && alEqual(nth(2, ins), r) && numberp(nth(3, ins))) {
				return (alMod(alTail(xaBeLeafIvWord(nth(3, ins))), 8) == 0)
			} else if alTruthy(xaBeX64LeafSlotWrittenP(ins, r)) {
				return nil
			} else {
				return xaBeX64LeafZwalk(code, preds, alWrap((p - 1)), r, zin, seen, alWrap((fuel - 1)))
			}
		} else if (!(alTruthy(xaBeX64LeafWritesP(ins, r)))) {
			return xaBeX64LeafZwalk(code, preds, alWrap((p - 1)), r, zin, seen, alWrap((fuel - 1)))
		} else if ((op == 76) && alEqual(nth(2, ins), r)) {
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
	} else if ((op == 2) && alEqual(a, 5) && numberp(nth(3, ins)) && (nth(3, ins) < 0)) {
		return xaBeX64LeafZwalk(code, preds, q, nth(3, ins), zin, seen, f1)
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
	} else if (op == 76) {
		return alAnd(
			xaBeX64LeafZwalk(code, preds, q, r, zin, seen, h),
			func() any {
				return xaBeX64LeafZwalk(code, preds, q, nth(3, ins), zin, seen, h)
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

// True when loc is rdx (or rax for a `'rax` entry) and index p is one of THIS division's own clobbers ex:
// `(s . e)` exempts rdx; `('rax s . e)` exempts ONLY this division's straight-line rax dividend load during divisor binding.
func xaBeX64LeafDivClobberP(p any, loc any, ex any) any {
	if alEqual(loc, alCons(alSym("gpr"), 2)) {
		return xaBeX64LeafExAtP(ex, p, nil)
	} else if alEqual(loc, alCons(alSym("gpr"), 0)) {
		return xaBeX64LeafExAtP(ex, p, true)
	} else {
		return nil
	}
}

func xaBeX64LeafExAtP(ex any, p any, raxP any) any {
	if (ex == nil) {
		return nil
	} else {
		it := alHead(ex)
		if alTruthy(func() any { if alTruthy(raxP) { return (alEq(alHead(it), alSym("rax")) && (alHead(alTail(it)) == p)) }; return (numberp(alHead(it)) && (alHead(it) == p)) }()) {
			return true
		} else {
			return xaBeX64LeafExAtP(alTail(ex), p, raxP)
		}
	}
}

// True when loc is rdx (or rax for a `'rax` entry) and the point just after index p lies in the shadow of one of the
// division's own clobbers ex, where that register may hold the clobber's output rather than the AIR operand.
func xaBeX64LeafRdxShadowP(p any, loc any, ex any) any {
	if alEqual(loc, alCons(alSym("gpr"), 2)) {
		return xaBeX64LeafInShadowP(ex, p, nil)
	} else if alEqual(loc, alCons(alSym("gpr"), 0)) {
		return xaBeX64LeafInShadowP(ex, p, true)
	} else {
		return nil
	}
}

func xaBeX64LeafInShadowP(ex any, p any, raxP any) any {
	if (ex == nil) {
		return nil
	} else {
		it := alHead(ex)
		hit := func() any {
			if alTruthy(raxP) {
				return (alEq(alHead(it), alSym("rax")) && (p >= alHead(alTail(it))) && (p <= alTail(alTail(it))))
			} else if (!numberp(alHead(it))) {
				return nil
			} else if numberp(alTail(it)) {
				return ((p >= alHead(it)) && (p <= alTail(it)))
			} else {
				return alHas(alTail(it), p)
			}
		}()
		if alTruthy(hit) {
			return true
		} else {
			return xaBeX64LeafInShadowP(alTail(ex), p, raxP)
		}
	}
}

// Index of the nearest straight-line instruction before p loading rax (dividend setup immediately before `div`/`idiv`)
// with zero intervening labels, branches, or other writes to rax, or -1.
func xaBeX64LeafRaxLoad(code any, p any) any {
	if (p < 0) {
		return -1
	} else if alTruthy(xaBeX64LeafInP(alHead(alVecRef(code, p)), []any{0, 5, 6, 7, 8})) {
		return -1
	} else if alTruthy(xaBeX64LeafWritesP(alVecRef(code, p), 0)) {
		ins := alVecRef(code, p)
		if (alEqual(alHead(ins), 4) ||
			alEqual(alHead(ins), 1) ||
			alEqual(alHead(ins), 2) ||
			alTruthy(member(ins, []any{[]any{163, 0, 0}, []any{27, 0, 0}}))) {
			return p
		} else {
			return -1
		}
	} else {
		return xaBeX64LeafRaxLoad(code, alWrap((p - 1)))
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
		fp := xaBeLeafMirFallPred(code, k, "x86-64")
		g := func() any {
			if ((xaListLen(js) == 2) && (fp < 0)) {
				return xaBeX64LeafGuardPair(code, alHead(js), nth(1, js), rd)
			} else if ((xaListLen(js) == 1) &&
				(fp == alWrap((k - 1))) &&
				alTruthy(xaBeX64LeafGuardDivP(code, alHead(js), rd))) {
				return xaBeX64LeafGuardMinCc(code, fp, "e")
			} else {
				return nil
			}
		}()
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

// The adjacent pair `cmp r_num, r_min; jcc` at j - 1, j (`cc` = `"ne"` for taken edge into `ok`, `"e"` for fallthrough
// into `ok`) where r_num holds rax and r_min's reaching definition is `mov r_min, INT64_MIN` at d with zero intervening
// writes (and so no label): d when r_min is rdx and no branch lies between d and the `cmp`, t for another r_min, nil else.
func xaBeX64LeafGuardMin(code any, j any) any {
	return xaBeX64LeafGuardMinCc(code, j, "ne")
}

func xaBeX64LeafGuardMinCc(code any, j any, cc any) any {
	b := alVecRef(code, j)
	c := func() any { if (j > 0) { return alVecRef(code, alWrap((j - 1))) }; return nil }()
	if (alEqual(alHead(b), 5) &&
		alEqual(nth(1, b), cc) &&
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
			rk := func() any { if (pairp(ex) && alEqual(nth(3, tag), alCons(alSym("gpr"), 0))) { return xaBeX64LeafRaxLoad(code, alWrap((i - 1))) }; return -1 }()
			ex1 := func() any { if (rk >= 0) { return alCons(alCons(alSym("rax"), alCons(rk, alWrap((i - 1)))), ex) }; return ex }()
			return alAnd(
				pairp(ex),
				func() any {
					return alAnd(
						xaBeX64LeafBindP(code, preds, alWrap((i - 1)), 0, nth(2, tag), ex),
						func() any {
							return alAnd(
								xaBeX64LeafBindP(code, preds, alWrap((i - 1)), rd, nth(3, tag), ex1),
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

