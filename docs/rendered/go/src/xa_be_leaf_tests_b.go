// [Alien pure view (go) | 36 fns, 0 structs | 1 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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

// True when instruction ins occurs in the list xs.
func xaBeLeafStHasInsP(xs any, ins any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), ins) {
		return true
	} else {
		return xaBeLeafStHasInsP(alTail(xs), ins)
	}
}

// Unify fixture src and run the x86-64 clone with every independent check, volatile target (Win64 when win64-p):
// the tier (1 or 2), or 0 when declined.
func xaBeLeafStX64Tier(src any, cps any, cret any, win64P any) any {
	u := xaBeLeafUnify(xaBeLeafStFn(src, ""), cps, cret)
	if (u == nil) {
		return -1
	} else {
		tags := nth(3, u)
		tl := xaBeLeafUbTagList(xaAirFnParams(xaBeLeafStFn(src, "")), tags)
		ir := xaBeX64LeafUCompile(
			nth(0, u),
			"f",
			"t",
			func() any { if alTruthy(win64P) { return xaBeX64LeafRaTgtWin64() }; return xaBeX64LeafRaTgtSysv() }(),
			nil,
		)
		fixr := xaBeX64LeafFixRegsTags(
			xaBeLeafEntryParams(cps, tl),
			func() any { if alTruthy(win64P) { return []any{1, 2, 8, 9} }; return []any{7, 6, 2, 1, 8, 9} }(),
			0,
			nil,
		)
		r := xaBeX64LeafUCloneChecked(
			ir,
			"f",
			"t",
			fixr,
			win64P,
			nil,
			xaBeLeafMemOkP(nth(0, u), tl),
			nil,
			nth(4, u),
		)
		if (r == nil) {
			return 0
		} else {
			return alVecRef(r, 1)
		}
	}
}

// Same on AArch64: the tier, 0 when declined, -1 when the unified pipeline declined.
func xaBeLeafStA64Tier(src any, cps any, cret any) any {
	u := xaBeLeafUnify(xaBeLeafStFn(src, ""), cps, cret)
	if (u == nil) {
		return -1
	} else {
		tl := xaBeLeafUbTagList(xaAirFnParams(xaBeLeafStFn(src, "")), nth(3, u))
		rc := xaBeLeafCountRegs(cps, 0, 0)
		ir := xaBeA64LeafUCompile(nth(0, u), "f", "t", xaBeA64LeafRaTgt())
		r := xaBeA64LeafUCloneChecked(
			ir,
			"f",
			"t",
			xaBeA64LeafFixRegs(xaBeLeafEntryParams(cps, tl), 0, nil),
			alHead(rc),
			alTail(rc),
			xaBeLeafCloneRetTy(nth(0, u)),
			nil,
			xaBeLeafMemOkP(nth(0, u), tl),
			nth(4, u),
		)
		if (r == nil) {
			return 0
		} else {
			return alVecRef(r, 1)
		}
	}
}

// Compile the unified clone of fixture src for AArch64: the raw MIR list or nil (debug helper).
func xaBeLeafStA64Mir(src any, cps any, cret any) any {
	u := xaBeLeafUnify(xaBeLeafStFn(src, ""), cps, cret)
	if (u == nil) {
		return nil
	} else {
		return xaBeA64LeafUCompile(nth(0, u), "f", "t", xaBeA64LeafRaTgt())
	}
}

// Debug entry: unify function fname of the AIR-L module text in file path (C params cps, C return cret) and compile
// its clone for x86-64 (win64-p, cs-p select the RA target): `(lfn-ok mir clone)`.
// !caps: (!fs-ro)
func xaBeLeafStDbgX64(path any, fname any, cps any, cret any, win64P any, csP any) any {
	f := xaBeLeafStFn(readFile(path), fname)
	u := xaBeLeafUnify(f, cps, cret)
	if (u == nil) {
		return []any{nil, nil, nil}
	} else {
		ir := xaBeX64LeafUCompile(
			nth(0, u),
			"f",
			"t",
			func() any {
				if alTruthy(csP) {
					return xaBeX64LeafRaTgtCs(win64P)
				} else if alTruthy(win64P) {
					return xaBeX64LeafRaTgtWin64()
				} else {
					return xaBeX64LeafRaTgtSysv()
				}
			}(),
			nil,
		)
		return []any{
			true,
			ir,
			func() any { if (ir == nil) { return nil }; return xaBeX64LeafCloneU(ir, "f", "t", nil, win64P, csP, nil, true) }(),
		}
	}
}

func xaBeLeafStCtxCases() any {
	f := xaBeLeafStBailFn()
	fm := alPut(map[any]any{}, xaAirFnName(f), []any{"f", ""})
	x := xaBeX64CompileFnRaSvTdNhr(
		f,
		fm,
		xaBeLeafCtxDataMap("t", nil),
		xaCmodNew(),
		nil,
		true,
		xaBeX64LeafRaTgtSysv(),
		map[any]any{},
		nil,
		nil,
		nil,
	)
	a := xaBeA64CompileFnWithTgtSvNhr(
		f,
		fm,
		xaBeLeafCtxDataMap("t", nil),
		xaCmodNew(),
		nil,
		true,
		xaBeA64LeafRaTgt(),
		map[any]any{},
		nil,
	)
	return []any{
		[]any{
			"x64-ctx-lowers-to-jmp-bail",
			xaBeLeafStHasInsP(nth(0, alTail(x)), []any{7, ".Lleaf_bail_t"}),
			true,
		},
		[]any{
			"a64-ctx-lowers-to-b-bail",
			xaBeLeafStHasInsP(nth(0, alTail(a)), []any{alSym("b"), ".Lleaf_bail_t"}),
			true,
		},
		[]any{"ctx-of-plain-map", xaBeLeafCtxOf(map[any]any{}), nil},
		[]any{
			"ctx-of-string-key",
			xaBeLeafCtxOf(alPut(map[any]any{}, "xa-leaf-clone-ctx", []any{alSym("leaf-ctx"), "t", ".Lleaf_bail_t", nil})),
			nil,
		},
		[]any{
			"ctx-of-forged-shape",
			xaBeLeafCtxOf(alPut(map[any]any{}, alSym("xa-leaf-clone-ctx"), []any{alSym("leaf-ctx"), "t"})),
			nil,
		},
		[]any{
			"ctx-of-forged-tag",
			xaBeLeafCtxOf(alPut(map[any]any{}, alSym("xa-leaf-clone-ctx"), []any{alSym("other"), "t", ".L", nil})),
			nil,
		},
		[]any{"ctx-of-valid", alVecRef(xaBeLeafCtxOf(xaBeLeafCtxDataMap("k", nil)), 2), ".Lleaf_bail_k"},
		[]any{
			"three-symbol-names",
			[]any{xaBeLeafFastLbl("k"), xaBeLeafSlowLbl("k"), xaBeLeafBailLbl("k")},
			[]any{"xa_lf_fast_k", "xa_lf_slow_k", ".Lleaf_bail_k"},
		},
	}
}

func xaBeLeafStTierCases() any {
	return []any{
		[]any{"x64-pkt-parse-tier1", xaBeLeafStX64Tier(xaBeLeafFxPkt(), xaBeLeafStPp(), "int", nil), 1},
		[]any{
			"x64-add1-tier2",
			xaBeLeafStX64Tier(xaBeLeafFxAdd1(), []any{alCons("x", "i64")}, "i64", nil),
			2,
		},
		[]any{
			"x64-read-u8-tier1",
			xaBeLeafStX64Tier(xaBeLeafFxReadu8(), []any{alCons("p", "c-ptr")}, "i64", nil),
			1,
		},
		[]any{
			"x64-write-i32-tier2",
			xaBeLeafStX64Tier(
				xaBeLeafFxWritei32(),
				[]any{alCons("p", "c-ptr"), alCons("v", "i64")},
				"i64",
				nil,
			),
			2,
		},
		[]any{"x64-u64-mix-tier1", xaBeLeafStX64Tier(xaBeLeafFxU64mix(), xaBeLeafStUu(), "u64", nil), 1},
		[]any{
			"x64-win64-pkt-parse-tier1",
			xaBeLeafStX64Tier(xaBeLeafFxPkt(), xaBeLeafStPp(), "int", true),
			1,
		},
		[]any{"x64-f64add-tier1", xaBeLeafStX64Tier(xaBeLeafFxF64add(), xaBeLeafStFf(), "f64", nil), 1},
		[]any{
			"x64-noop-alloc-declined",
			xaBeLeafStX64Tier(xaBeLeafFxNoop(), []any{alCons("x", "i64")}, "i64", nil),
			-1,
		},
		[]any{"a64-pkt-parse-tier1", xaBeLeafStA64Tier(xaBeLeafFxPkt(), xaBeLeafStPp(), "int"), 1},
		[]any{
			"a64-add1-tier2",
			xaBeLeafStA64Tier(xaBeLeafFxAdd1(), []any{alCons("x", "i64")}, "i64"),
			2,
		},
		[]any{
			"a64-read-u8-tier1",
			xaBeLeafStA64Tier(xaBeLeafFxReadu8(), []any{alCons("p", "c-ptr")}, "i64"),
			1,
		},
		[]any{
			"a64-write-i32-tier2",
			xaBeLeafStA64Tier(xaBeLeafFxWritei32(), []any{alCons("p", "c-ptr"), alCons("v", "i64")}, "i64"),
			2,
		},
		[]any{"a64-u64-mix-tier1", xaBeLeafStA64Tier(xaBeLeafFxU64mix(), xaBeLeafStUu(), "u64"), 1},
		[]any{"a64-f64add-tier1", xaBeLeafStA64Tier(xaBeLeafFxF64add(), xaBeLeafStFf(), "f64"), 1},
	}
}

func xaBeLeafStDescCases() any {
	d2 := xaBeX64LeafMkDesc(
		"sysv",
		[]any{3, 12},
		true,
		[]any{alCons(alSym("g"), 7), alCons(alSym("g"), 6)},
		0,
	)
	d3 := xaBeX64LeafMkDesc("sysv", []any{3, 12, 13}, nil, nil, 16)
	a3 := xaBeA64LeafMkDesc([]any{19, 20, 21}, true, []any{alCons(alSym("g"), 0), alCons(alSym("f"), 0)})
	bad := xaBeLeafStFramelessCsBad()
	return []any{
		[]any{"x64-desc-k2-raw-ok", xaBeLeafDescOkP(d2, 2), true},
		[]any{"x64-desc-k2-raw-n16", xaBeLeafDescN(d2), 16},
		[]any{"x64-desc-k3-spill-align", (alWrap((alWrap((8 * 3)) + xaBeLeafDescN(d3))) & 15), 0},
		[]any{"x64-desc-k3-ok", xaBeLeafDescOkP(d3, 1), true},
		[]any{"a64-desc-odd-cs-ok", xaBeLeafDescOkP(a3, 2), true},
		[]any{"a64-desc-odd-cs-n", xaBeLeafDescN(a3), 48},
		[]any{
			"x64-desc-rejects-rbp-cs",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, nil, []any{5}, 8, nil), 1),
			nil,
		},
		[]any{
			"x64-desc-rejects-r11-cs",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, nil, []any{11}, 8, nil), 1),
			nil,
		},
		[]any{
			"x64-desc-rejects-dup-cs",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, nil, []any{3, 3}, 0, nil), 1),
			nil,
		},
		[]any{
			"x64-desc-rejects-misaligned",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, nil, []any{3}, 0, nil), 1),
			nil,
		},
		[]any{
			"x64-desc-rejects-save-outside",
			xaBeLeafDescOkP(
				xaBeLeafMkDesc("x86-64", "sysv", true, true, nil, 16, []any{[]any{alSym("g"), 7, -24}}),
				2,
			),
			nil,
		},
		[]any{
			"x64-desc-rejects-overlap",
			xaBeLeafDescOkP(
				xaBeLeafMkDesc(
					"x86-64",
					"sysv",
					true,
					true,
					nil,
					16,
					[]any{[]any{alSym("g"), 7, -8}, []any{alSym("g"), 6, -8}},
				),
				2,
			),
			nil,
		},
		[]any{
			"x64-desc-win64-tier2-cap",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, nil, nil, 4000, nil), 2),
			nil,
		},
		[]any{
			"x64-desc-win64-tier1-4000",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, nil, nil, 4000, nil), 1),
			true,
		},
		[]any{
			"x64-desc-win64-tier2-1024",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, nil, nil, 1024, nil), 2),
			true,
		},
		[]any{
			"x64-desc-win64-tier2-1040",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, nil, nil, 1040, nil), 2),
			nil,
		},
		[]any{
			"x64-desc-win64-tier2-1032-cs1",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, nil, []any{3}, 1032, nil), 2),
			nil,
		},
		[]any{
			"x64-desc-win64-tier1-1040",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, nil, nil, 1040, nil), 1),
			true,
		},
		[]any{
			"x64-desc-win64-tier1-3984",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, nil, nil, 3984, nil), 1),
			true,
		},
		[]any{
			"x64-desc-rejects-4097",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, nil, nil, 4112, nil), 1),
			nil,
		},
		[]any{
			"a64-desc-rejects-x18",
			xaBeLeafDescOkP(xaBeLeafMkDesc("aarch64", "aapcs64", true, nil, []any{18}, 16, nil), 1),
			nil,
		},
		[]any{
			"a64-desc-rejects-x28",
			xaBeLeafDescOkP(xaBeLeafMkDesc("aarch64", "aapcs64", true, nil, []any{28}, 16, nil), 1),
			nil,
		},
		[]any{"frameless-desc-ok", xaBeLeafDescOkP(xaBeLeafFramelessDesc("x86-64", "sysv"), 1), true},
		[]any{"frameless-desc-with-cs-bad", bad, nil},
		[]any{
			"x64-prologue",
			xaBeX64LeafPrologue(d2),
			[]any{
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{18, 3},
				[]any{18, 12},
				[]any{12, 4, 16},
				[]any{3, 5, -24, 7},
				[]any{3, 5, -32, 6},
			},
		},
		[]any{
			"x64-epilogue-reverse-pops",
			xaBeX64LeafEpilogue(d2, []any{21}),
			[]any{[]any{11, 4, 16}, []any{19, 12}, []any{19, 3}, []any{19, 5}, []any{21}},
		},
		[]any{
			"x64-bail-stub",
			xaBeX64LeafBailStub(d2, "k"),
			[]any{
				[]any{0, ".Lleaf_bail_k"},
				[]any{2, 7, 5, -24},
				[]any{2, 6, 5, -32},
				[]any{11, 4, 16},
				[]any{19, 12},
				[]any{19, 3},
				[]any{19, 5},
				[]any{7, "xa_lf_slow_k"},
			},
		},
		[]any{
			"a64-prologue-xzr-pair",
			xaBeA64LeafPrologue(a3),
			[]any{
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
				[]any{alSym("sub-i"), 31, 31, 48},
				[]any{alSym("stp-off"), 19, 20, 29, -2},
				[]any{alSym("stp-off"), 21, 31, 29, -4},
				[]any{alSym("stur-x"), 0, 29, -40},
				[]any{alSym("stur-d"), 0, 29, -48},
			},
		},
		[]any{
			"a64-epilogue",
			xaBeA64LeafEpilogue(a3, []any{alSym("ret")}),
			[]any{
				[]any{alSym("ldp-off"), 19, 20, 29, -2},
				[]any{alSym("ldp-off"), 21, 31, 29, -4},
				[]any{alSym("mov-rr"), 31, 29},
				[]any{alSym("ldp-post"), 29, 30, 31, 2},
				[]any{alSym("ret")},
			},
		},
	}
}

// A frameless descriptor that nevertheless names a callee-saved register (must be rejected).
func xaBeLeafStFramelessCsBad() any {
	return xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", nil, nil, []any{3}, 0, nil), 1)
}

func xaBeLeafStMirCases() any {
	lm := alPut(map[any]any{}, ".Lx", true)
	sys := xaBeX64LeafRmask(nil, nil)
	sysCs := xaBeX64LeafRmask(nil, true)
	w64 := xaBeX64LeafRmask(true, nil)
	s0 := []any{3, 0, 0}
	sCs := []any{524291, 0, 0}
	return []any{
		[]any{
			"x64-load-base-rdi-mem",
			(xaBeX64LeafMirRegs([]any{2, 0, 7, 8}, lm, sys, nil, true) > 0),
			true,
		},
		[]any{"x64-load-without-mem-p", xaBeX64LeafMirRegs([]any{2, 0, 7, 8}, lm, sys, nil, nil), -1},
		[]any{"x64-gs-load", xaBeX64LeafMirRegs([]any{70, 0, 504}, lm, sys, nil, true), -1},
		[]any{"x64-rsp-base", xaBeX64LeafMirRegs([]any{2, 0, 4, 8}, lm, sys, nil, true), -1},
		[]any{"x64-rbp-base-no-spill", xaBeX64LeafMirRegs([]any{2, 0, 5, -8}, lm, sys, nil, true), -1},
		[]any{
			"x64-rbp-spill-slot",
			(xaBeX64LeafMirRegs([]any{2, 0, 5, -16}, lm, sys, nil, []any{true, -24, -8}) > 0),
			true,
		},
		[]any{
			"x64-rbp-spill-out-of-range",
			xaBeX64LeafMirRegs([]any{2, 0, 5, -32}, lm, sys, nil, []any{true, -24, -8}),
			-1,
		},
		[]any{"x64-win64-xmm6", xaBeX64LeafMirRegs([]any{95, 6, 7, 0}, lm, w64, true, true), -1},
		[]any{"x64-win64-rdi-forbidden", xaBeX64LeafMirRegs([]any{1, 0, 7}, lm, w64, true, nil), -1},
		[]any{"x64-div-r32-forbidden", xaBeX64LeafMirRegs([]any{238, 11}, lm, sys, nil, true), -1},
		[]any{"x64-index-rsp-forbidden", xaBeX64LeafMirRegs([]any{44, 0, 7, 4}, lm, sys, nil, true), -1},
		[]any{
			"x64-index-r12-allowed",
			(xaBeX64LeafMirRegs([]any{44, 0, 7, 12}, lm, sysCs, nil, true) > 0),
			true,
		},
		[]any{
			"x64-disp-over-int32",
			xaBeX64LeafMirRegs([]any{2, 0, 7, 4294967296}, lm, sys, nil, true),
			-1,
		},
		[]any{"x64-call-forbidden", xaBeX64LeafMirRegs([]any{9, "rt_div_zero"}, lm, sys, nil, true), -1},
		[]any{"x64-rbx-needs-cs", xaBeX64LeafMirRegs([]any{1, 3, 0}, lm, sys, nil, nil), -1},
		[]any{"x64-rbx-with-cs", (xaBeX64LeafMirRegs([]any{1, 3, 0}, lm, sysCs, nil, nil) > 0), true},
		[]any{"x64-branch-outside", xaBeX64LeafMirRegs([]any{7, ".Lnope"}, lm, sys, nil, nil), -1},
		[]any{"x64-div-r", xaBeX64LeafMirRegs([]any{65, 11}, lm, sys, nil, nil), 2055},
		[]any{
			"a64-x18-write",
			xaBeA64LeafUMins([]any{alSym("movz"), 18, 0, 0}, s0, xaBeA64LeafGmask(nil), nil),
			alSym("fail"),
		},
		[]any{
			"a64-x28-read",
			xaBeA64LeafUMins([]any{alSym("mov-rr"), 0, 28}, s0, xaBeA64LeafGmask(true), nil),
			alSym("fail"),
		},
		[]any{
			"a64-d8-write",
			xaBeA64LeafUMins([]any{alSym("fmov-dx"), 8, 0}, s0, xaBeA64LeafGmask(nil), nil),
			alSym("fail"),
		},
		[]any{
			"a64-ldr-sp-base",
			xaBeA64LeafUMins([]any{alSym("ldr-x"), 0, 31, 0}, s0, xaBeA64LeafGmask(nil), true),
			alSym("fail"),
		},
		[]any{
			"a64-ldr-x29-base",
			xaBeA64LeafUMins([]any{alSym("ldr-x"), 0, 29, 0}, s0, xaBeA64LeafGmask(nil), true),
			alSym("fail"),
		},
		[]any{
			"a64-ldr-misaligned",
			xaBeA64LeafUMins([]any{alSym("ldr-x"), 0, 1, 4}, s0, xaBeA64LeafGmask(nil), true),
			alSym("fail"),
		},
		[]any{
			"a64-ldr-ok",
			vecp(xaBeA64LeafUMins([]any{alSym("ldr-x"), 2, 1, 8}, s0, xaBeA64LeafGmask(nil), true)),
			true,
		},
		[]any{
			"a64-ldr-without-mem-p",
			xaBeA64LeafUMins([]any{alSym("ldr-x"), 2, 1, 8}, s0, xaBeA64LeafGmask(nil), nil),
			alSym("fail"),
		},
		[]any{
			"a64-x19-needs-cs",
			xaBeA64LeafUMins([]any{alSym("mov-rr"), 19, 0}, s0, xaBeA64LeafGmask(nil), nil),
			alSym("fail"),
		},
		[]any{
			"a64-x19-with-cs-split-masks",
			alVecRef(xaBeA64LeafUMins([]any{alSym("add-r"), 0, 19, 1}, sCs, xaBeA64LeafGmask(true), nil), 2),
			0,
		},
		[]any{
			"a64-udiv32-forbidden",
			xaBeA64LeafUMins([]any{alSym("udiv32"), 0, 0, 1}, s0, xaBeA64LeafGmask(nil), true),
			alSym("fail"),
		},
		[]any{
			"a64-bl-forbidden",
			xaBeA64LeafUMins([]any{alSym("bl"), "rt_div_zero"}, s0, xaBeA64LeafGmask(nil), true),
			alSym("fail"),
		},
	}
}

func xaBeLeafStFlagCases() any {
	return []any{
		[]any{"x64-mov-no-write", xaBeX64LeafFlagsMayWriteP([]any{1, 0, 1}), nil},
		[]any{"x64-cqo-no-write", xaBeX64LeafFlagsMayWriteP([]any{52}), nil},
		[]any{"x64-setcc-no-write", xaBeX64LeafFlagsMayWriteP([]any{140, "e", 0}), nil},
		[]any{"x64-shl-cl-writes", xaBeX64LeafFlagsMayWriteP([]any{57, 0}), true},
		[]any{"x64-shr-cl-writes", xaBeX64LeafFlagsMayWriteP([]any{58, 0}), true},
		[]any{"x64-sar-cl-writes", xaBeX64LeafFlagsMayWriteP([]any{67, 0}), true},
		[]any{"x64-shl-imm-writes", xaBeX64LeafFlagsMayWriteP([]any{34, 0, 3}), true},
		[]any{"x64-ror-writes", xaBeX64LeafFlagsMayWriteP([]any{183, 0, 5}), true},
		[]any{"x64-imul-writes", xaBeX64LeafFlagsMayWriteP([]any{37, 0, 1}), true},
		[]any{"x64-div-writes", xaBeX64LeafFlagsMayWriteP([]any{65, 11}), true},
		[]any{"x64-unknown-writes", xaBeX64LeafFlagsMayWriteP([]any{999, 0}), true},
		[]any{"a64-csel-no-write", xaBeA64LeafNzcvMayWriteP([]any{alSym("csel"), 0, 1, 2, "eq"}), nil},
		[]any{
			"a64-and-bm-no-write",
			xaBeA64LeafNzcvMayWriteP([]any{alSym("and-bm"), 0, 1, 1, 0, 7}),
			nil,
		},
		[]any{"a64-tst-bm-writes", xaBeA64LeafNzcvMayWriteP([]any{alSym("tst-bm"), 0, 0, 7}), true},
		[]any{"a64-tst-bm0-writes", xaBeA64LeafNzcvMayWriteP([]any{alSym("tst-bm0"), 0, 0, 7}), true},
		[]any{"a64-adds-writes", xaBeA64LeafNzcvMayWriteP([]any{alSym("adds-r"), 0, 1, 2}), true},
		[]any{"a64-cmp-writes", xaBeA64LeafNzcvMayWriteP([]any{alSym("cmp-i"), 0, 0}), true},
		[]any{"a64-udiv-writes", xaBeA64LeafNzcvMayWriteP([]any{alSym("udiv"), 0, 1, 2}), true},
		[]any{"a64-unknown-writes", xaBeA64LeafNzcvMayWriteP([]any{alSym("frob"), 0}), true},
	}
}

func xaBeLeafStPrefixOk(xs any, isa any) any {
	return xaBeLeafPrefixOkP(xaAirListToVec(xs), isa, ".Lb")
}

func xaBeLeafStPrefixCases() any {
	return []any{
		[]any{
			"x64-pre-test-then-bail",
			xaBeLeafStPrefixOk(
				[]any{[]any{0, ".L0"}, []any{28, 7, 7}, []any{5, "e", ".Lb"}, []any{2, 0, 7, 0}, []any{21}},
				"x86-64",
			),
			true,
		},
		[]any{
			"x64-load-before-bail",
			xaBeLeafStPrefixOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 7, 0}, []any{28, 0, 0}, []any{5, "e", ".Lb"}, []any{21}},
				"x86-64",
			),
			nil,
		},
		[]any{
			"x64-store-before-bail",
			xaBeLeafStPrefixOk([]any{[]any{0, ".L0"}, []any{3, 7, 0, 6}, []any{7, ".Lb"}}, "x86-64"),
			nil,
		},
		[]any{
			"x64-fp-before-bail",
			xaBeLeafStPrefixOk([]any{[]any{0, ".L0"}, []any{86, 0, 1}, []any{7, ".Lb"}}, "x86-64"),
			nil,
		},
		[]any{
			"x64-div-before-bail",
			xaBeLeafStPrefixOk(
				[]any{[]any{0, ".L0"}, []any{163, 2, 2}, []any{65, 11}, []any{7, ".Lb"}},
				"x86-64",
			),
			nil,
		},
		[]any{
			"x64-popcnt-before-bail",
			xaBeLeafStPrefixOk([]any{[]any{0, ".L0"}, []any{69, 0, 1}, []any{7, ".Lb"}}, "x86-64"),
			nil,
		},
		[]any{
			"x64-join-one-touched-path",
			xaBeLeafStPrefixOk(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 7, 7},
					[]any{5, "e", ".L2"},
					[]any{2, 0, 7, 0},
					[]any{0, ".L2"},
					[]any{7, ".Lb"},
				},
				"x86-64",
			),
			nil,
		},
		[]any{
			"x64-loop-back-touched",
			xaBeLeafStPrefixOk(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 7, 7},
					[]any{5, "e", ".Lb"},
					[]any{3, 7, 0, 6},
					[]any{7, ".L0"},
				},
				"x86-64",
			),
			nil,
		},
		[]any{
			"x64-spill-move-is-pre",
			xaBeLeafStPrefixOk(
				[]any{[]any{0, ".L0"}, []any{3, 5, -16, 7}, []any{2, 7, 5, -16}, []any{7, ".Lb"}},
				"x86-64",
			),
			true,
		},
		[]any{
			"a64-load-before-bail",
			xaBeLeafStPrefixOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("ldr-x"), 0, 1, 0}, []any{alSym("b"), ".Lb"}},
				"aarch64",
			),
			nil,
		},
		[]any{
			"a64-fadd-before-bail",
			xaBeLeafStPrefixOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("fadd-d"), 0, 0, 1},
					[]any{alSym("cbz"), 0, ".Lb"},
					[]any{alSym("ret")},
				},
				"aarch64",
			),
			nil,
		},
		[]any{
			"a64-alu-then-bail",
			xaBeLeafStPrefixOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("adds-r"), 0, 0, 1},
					[]any{alSym("bcond"), "vs", ".Lb"},
					[]any{alSym("ldr-x"), 0, 1, 0},
					[]any{alSym("ret")},
				},
				"aarch64",
			),
			true,
		},
	}
}

// Synthetic MIR divisions carry the identity tag the selector attaches in a clone context: `(xa-div name aloc bloc)`
// with the AIR division's SSA name and its dividend / divisor locations. The default fixture names AIR division "q",
// its dividend in rax (x86-64) / x0 (AArch64) and its divisor in rsi / x1, under one W2 record; rsi, rdi / x0, x1 are
// the tagged entry registers (zin).
func xaBeLeafStSdivBody(extra any) any {
	return xaAppendFast(
		[]any{
			[]any{0, ".L0"},
			[]any{28, 6, 6},
			[]any{5, "e", ".Lb"},
			[]any{1, 11, 6},
			[]any{1, 0, 7},
			[]any{10, 11, -1},
			[]any{5, "ne", ".Lok"},
			[]any{4, 2, -9223372036854775808},
			[]any{22, 0, 2},
			[]any{5, "ne", ".Lok"},
			[]any{4, 0, -9223372036854775808},
			[]any{7, ".Ldn"},
		},
		xaAppendFast(
			extra,
			[]any{
				[]any{0, ".Lok"},
				[]any{52},
				[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 6)}},
				[]any{0, ".Ldn"},
				[]any{21},
			},
		),
	)
}

func xaBeLeafStX64Div(body any) any {
	return xaBeX64LeafDivOkP(body, []any{[]any{"q", alSym("w2")}}, []any{6, 7})
}

func xaBeLeafStA64Div(body any) any {
	return xaBeA64LeafDivOkP(body, []any{[]any{"q", alSym("w2")}}, []any{0, 1})
}

func xaBeLeafStX64W1(body any, u any) any {
	return xaBeX64LeafDivOkP(body, []any{alCons("q", alCons(alSym("w1"), u))}, []any{6, 7})
}

func xaBeLeafStA64W1(body any, u any) any {
	return xaBeA64LeafDivOkP(body, []any{alCons("q", alCons(alSym("w1"), u))}, []any{0, 1})
}

// Neon R1 HIGH-1 / Sol R1 B1 live probes: a `sar 3` / `asr #3` link is stepped only under the division's own `Z` witness,
// a W1 chain is evaluated to its exact 64-bit word, and an exact W1 identity pins the materialized word.
func xaBeLeafStDivR2Cases() any {
	nx := []any{
		[]any{0, ".Lleaf_t"},
		[]any{28, 1, 1},
		[]any{5, "e", ".Lleaf_bail_t"},
		[]any{36, 1, 3},
		[]any{163, 2, 2},
		[]any{65, 1, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
		[]any{21},
	}
	na := []any{
		[]any{alSym("lbl"), ".Lleaf_a64_t"},
		[]any{alSym("cbz"), 1, ".Lleaf_bail_t"},
		[]any{alSym("sbfm"), 1, 1, 3, 63},
		[]any{
			alSym("udiv"),
			0,
			0,
			1,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
		},
		[]any{alSym("ret")},
	}
	return []any{
		[]any{
			"r2-x64-sar3-without-z-witness-rejected",
			xaBeX64LeafDivOkP(nx, []any{[]any{"q", alSym("w2")}}, []any{1}),
			nil,
		},
		[]any{
			"r2-x64-sar3-with-z-witness-accepted",
			xaBeX64LeafDivOkP(nx, []any{alCons("q", alCons(alSym("w2"), true))}, []any{1}),
			true,
		},
		[]any{
			"r2-x64-copy-sar3-without-z-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 1, 1},
					[]any{5, "e", ".Lb"},
					[]any{1, 3, 1},
					[]any{36, 3, 3},
					[]any{163, 2, 2},
					[]any{65, 3, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 3)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("w2")}},
				[]any{1},
			),
			nil,
		},
		[]any{"r2-x64-sar3-no-witnesses-rejected", xaBeX64LeafDivOkP(nx, nil, []any{1}), nil},
		[]any{
			"r2-x64-w1-identity-mismatch-rejected",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				9,
			),
			nil,
		},
		[]any{
			"r2-x64-w1-identity-exact-accepted",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			true,
		},
		[]any{
			"r2-a64-asr3-without-z-witness-rejected",
			xaBeA64LeafDivOkP(na, []any{[]any{"q", alSym("w2")}}, []any{1}),
			nil,
		},
		[]any{
			"r2-a64-asr3-with-z-witness-accepted",
			xaBeA64LeafDivOkP(na, []any{alCons("q", alCons(alSym("w2"), true))}, []any{1}),
			true,
		},
		[]any{
			"r2-a64-copy-asr3-without-z-rejected",
			xaBeA64LeafDivOkP(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{alSym("sbfm"), 2, 1, 3, 63},
					[]any{
						alSym("udiv"),
						0,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)},
					},
					[]any{alSym("ret")},
				},
				[]any{[]any{"q", alSym("w2")}},
				[]any{1},
			),
			nil,
		},
		[]any{
			"r2-a64-movz1-movk0-zero-word-rejected",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 2, 1, 0},
					[]any{alSym("movk"), 2, 0, 0},
					[]any{
						alSym("udiv"),
						0,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 1)},
					},
					[]any{alSym("ret")},
				},
				1,
			),
			nil,
		},
		[]any{
			"r2-a64-movz1-movk0-zero-word-rejected-w2",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 2, 1, 0},
					[]any{alSym("movk"), 2, 0, 0},
					[]any{
						alSym("udiv"),
						0,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 0)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"r2-a64-movn-movk-chain-zero-rejected",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movn"), 2, 0, 0},
					[]any{alSym("movk"), 2, 0, 0},
					[]any{alSym("movk"), 2, 0, 1},
					[]any{alSym("movk"), 2, 0, 2},
					[]any{alSym("movk"), 2, 0, 3},
					[]any{
						alSym("udiv"),
						0,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 0)},
					},
					[]any{alSym("ret")},
				},
				1,
			),
			nil,
		},
		[]any{
			"r2-a64-movz-movk-chain-exact-word",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 2, 26505, 0},
					[]any{alSym("movk"), 2, 9029, 1},
					[]any{alSym("movk"), 2, 1, 2},
					[]any{
						alSym("udiv"),
						0,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 4886718345)},
					},
					[]any{alSym("ret")},
				},
				4886718345,
			),
			true,
		},
		[]any{
			"r2-a64-movk-chain-identity-mismatch",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 2, 26505, 0},
					[]any{alSym("movk"), 2, 9029, 1},
					[]any{
						alSym("udiv"),
						0,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 591751049)},
					},
					[]any{alSym("ret")},
				},
				4886718345,
			),
			nil,
		},
		[]any{
			"r2-a64-movn-word",
			xaBeA64LeafImmWord(xaAirListToVec([]any{[]any{alSym("movn"), 2, 4660, 0}}), 0, 2, nil),
			alBigInt("18446744073709546955"),
		},
		[]any{"r2-a64-bitmask-decode", xaBeA64LeafBmWord(0, 0, 39), 71777214294589695},
		[]any{
			"r2-a64-orr-bitmask-exact",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("orr-bm0"), 2, 31, 0, 39},
					[]any{
						alSym("udiv"),
						0,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 71777214294589695)},
					},
					[]any{alSym("ret")},
				},
				71777214294589695,
			),
			true,
		},
	}
}

// Sol R2-H1: every MIR division is matched by its identity tag to its OWN AIR witness record (never a body-wide
// authorization), `'none` and untagged / unknown / repeated identities fail, W1 is never satisfied by a zero test, the
// `sar 3` / `asr #3` link needs a MIR low3-zero proof of its input from the tagged entry registers, and the dividend and
// divisor registers are bound to the AIR operand locations of the tag. Each probe runs on both ISAs.
func xaBeLeafStDivR3Cases() any {
	x2 := []any{
		[]any{0, ".L0"},
		[]any{4, 11, 11},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "q1", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 11)}},
		[]any{4, 11, 13},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "q2", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 13)}},
		[]any{21},
	}
	a2 := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("movz"), 2, 11, 0},
		[]any{
			alSym("udiv"),
			0,
			0,
			2,
			[]any{alSym("xa-div"), "q1", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 11)},
		},
		[]any{alSym("movz"), 3, 13, 0},
		[]any{
			alSym("udiv"),
			0,
			0,
			3,
			[]any{alSym("xa-div"), "q2", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 13)},
		},
		[]any{alSym("ret")},
	}
	xz := []any{
		[]any{0, ".L0"},
		[]any{28, 6, 6},
		[]any{5, "e", ".Lb"},
		[]any{1, 1, 6},
		[]any{36, 1, 3},
		[]any{1, 11, 1},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
		[]any{21},
	}
	az := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cbz"), 1, ".Lb"},
		[]any{alSym("sbfm"), 2, 1, 3, 63},
		[]any{
			alSym("udiv"),
			0,
			0,
			2,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)},
		},
		[]any{alSym("ret")},
	}
	return []any{
		[]any{
			"r3-x64-multi-w1-mismatch-rejected",
			xaBeX64LeafDivOkP(
				x2,
				[]any{alCons("q1", alCons(alSym("w1"), 3)), alCons("q2", alCons(alSym("w1"), 5))},
				nil,
			),
			nil,
		},
		[]any{
			"r3-x64-multi-w1-exact-accepted",
			xaBeX64LeafDivOkP(
				x2,
				[]any{alCons("q1", alCons(alSym("w1"), 11)), alCons("q2", alCons(alSym("w1"), 13))},
				nil,
			),
			true,
		},
		[]any{
			"r3-x64-multi-w1-swapped-identity-rejected",
			xaBeX64LeafDivOkP(
				x2,
				[]any{alCons("q1", alCons(alSym("w1"), 13)), alCons("q2", alCons(alSym("w1"), 11))},
				nil,
			),
			nil,
		},
		[]any{
			"r3-a64-multi-w1-mismatch-rejected",
			xaBeA64LeafDivOkP(
				a2,
				[]any{alCons("q1", alCons(alSym("w1"), 3)), alCons("q2", alCons(alSym("w1"), 5))},
				nil,
			),
			nil,
		},
		[]any{
			"r3-a64-multi-w1-exact-accepted",
			xaBeA64LeafDivOkP(
				a2,
				[]any{alCons("q1", alCons(alSym("w1"), 11)), alCons("q2", alCons(alSym("w1"), 13))},
				nil,
			),
			true,
		},
		[]any{
			"r3-a64-multi-w1-swapped-identity-rejected",
			xaBeA64LeafDivOkP(
				a2,
				[]any{alCons("q1", alCons(alSym("w1"), 13)), alCons("q2", alCons(alSym("w1"), 11))},
				nil,
			),
			nil,
		},
		[]any{
			"r3-x64-none-witness-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("none")}},
				nil,
			),
			nil,
		},
		[]any{
			"r3-x64-none-witness-zero-test-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("none")}},
				[]any{6},
			),
			nil,
		},
		[]any{
			"r3-a64-none-witness-rejected",
			xaBeA64LeafDivOkP(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 1, 7, 0},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)},
					},
					[]any{alSym("ret")},
				},
				[]any{[]any{"q", alSym("none")}},
				nil,
			),
			nil,
		},
		[]any{
			"r3-a64-none-witness-zero-test-rejected",
			xaBeA64LeafDivOkP(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
				[]any{[]any{"q", alSym("none")}},
				[]any{1},
			),
			nil,
		},
		[]any{
			"r3-x64-w1-bypass-by-je-zero-test-rejected",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"r3-x64-w1-bypass-by-jne-zero-test-rejected",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "ne", ".L1"},
					[]any{7, ".Lb"},
					[]any{0, ".L1"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"r3-a64-w1-bypass-by-cbz-rejected",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
				7,
			),
			nil,
		},
		[]any{
			"r3-a64-w1-bypass-by-cbnz-rejected",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbnz"), 1, ".L1"},
					[]any{alSym("b"), ".Lb"},
					[]any{alSym("lbl"), ".L1"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
				7,
			),
			nil,
		},
		[]any{
			"r3-x64-w2z-tagged-source-accepted",
			xaBeX64LeafDivOkP(xz, []any{alCons("q", alCons(alSym("w2"), true))}, []any{6}),
			true,
		},
		[]any{
			"r3-x64-w2z-unconstrained-source-rejected",
			xaBeX64LeafDivOkP(xz, []any{alCons("q", alCons(alSym("w2"), true))}, []any{7}),
			nil,
		},
		[]any{
			"r3-x64-w2z-test-on-other-register-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 7, 7},
					[]any{5, "e", ".Lb"},
					[]any{1, 1, 6},
					[]any{36, 1, 3},
					[]any{1, 11, 1},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
					[]any{21},
				},
				[]any{alCons("q", alCons(alSym("w2"), true))},
				[]any{6, 7},
			),
			nil,
		},
		[]any{
			"r3-x64-w2z-source-clobbered-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{11, 6, 1},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 1, 6},
					[]any{36, 1, 3},
					[]any{1, 11, 1},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
					[]any{21},
				},
				[]any{alCons("q", alCons(alSym("w2"), true))},
				[]any{6},
			),
			nil,
		},
		[]any{
			"r3-x64-w2z-other-division-witness-rejected",
			xaBeX64LeafDivOkP(
				xz,
				[]any{[]any{"q", alSym("w2")}, alCons("p", alCons(alSym("w2"), true))},
				[]any{6},
			),
			nil,
		},
		[]any{
			"r3-a64-w2z-tagged-source-accepted",
			xaBeA64LeafDivOkP(az, []any{alCons("q", alCons(alSym("w2"), true))}, []any{1}),
			true,
		},
		[]any{
			"r3-a64-w2z-unconstrained-source-rejected",
			xaBeA64LeafDivOkP(az, []any{alCons("q", alCons(alSym("w2"), true))}, []any{0}),
			nil,
		},
		[]any{
			"r3-a64-w2z-test-on-other-register-rejected",
			xaBeA64LeafDivOkP(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 0, ".Lb"},
					[]any{alSym("sbfm"), 2, 1, 3, 63},
					[]any{
						alSym("udiv"),
						3,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)},
					},
					[]any{alSym("ret")},
				},
				[]any{alCons("q", alCons(alSym("w2"), true))},
				[]any{0, 1},
			),
			nil,
		},
		[]any{
			"r3-a64-w2z-source-clobbered-rejected",
			xaBeA64LeafDivOkP(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("add-i"), 1, 1, 1},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{alSym("sbfm"), 2, 1, 3, 63},
					[]any{
						alSym("udiv"),
						0,
						0,
						2,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)},
					},
					[]any{alSym("ret")},
				},
				[]any{alCons("q", alCons(alSym("w2"), true))},
				[]any{1},
			),
			nil,
		},
		[]any{
			"r3-a64-w2z-other-division-witness-rejected",
			xaBeA64LeafDivOkP(
				az,
				[]any{[]any{"q", alSym("w2")}, alCons("p", alCons(alSym("w2"), true))},
				[]any{1},
			),
			nil,
		},
		[]any{
			"r3-x64-untagged-division-rejected",
			xaBeLeafStX64W1(
				[]any{[]any{0, ".L0"}, []any{4, 11, 7}, []any{163, 2, 2}, []any{65, 11}, []any{21}},
				7,
			),
			nil,
		},
		[]any{
			"r3-x64-repeated-identity-rejected",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"r3-a64-untagged-division-rejected",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 1, 7, 0},
					[]any{alSym("udiv"), 0, 0, 1},
					[]any{alSym("ret")},
				},
				7,
			),
			nil,
		},
		[]any{
			"r3-a64-repeated-identity-rejected",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 1, 7, 0},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)},
					},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)},
					},
					[]any{alSym("ret")},
				},
				7,
			),
			nil,
		},
		[]any{
			"r3-x64-two-divs-own-witnesses-accepted",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 1, 6},
					[]any{36, 1, 3},
					[]any{1, 11, 1},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "a", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "b", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				[]any{alCons("a", alCons(alSym("w2"), true)), alCons("b", alCons(alSym("w1"), 7))},
				[]any{6},
			),
			true,
		},
		[]any{
			"r3-x64-two-divs-crossed-witnesses-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 1, 6},
					[]any{36, 1, 3},
					[]any{1, 11, 1},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "a", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "b", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				[]any{alCons("a", alCons(alSym("w1"), 7)), alCons("b", alCons(alSym("w2"), true))},
				[]any{6},
			),
			nil,
		},
		[]any{
			"r3-x64-unsigned-dividend-bound",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{1, 0, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
			),
			true,
		},
		[]any{
			"r3-x64-unsigned-rax-not-the-air-dividend-rejected",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{1, 0, 1},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
			),
			nil,
		},
		[]any{
			"r3-x64-dividend-location-rewritten-rejected",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{1, 0, 7},
					[]any{4, 7, 5},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
			),
			nil,
		},
		[]any{
			"r3-x64-dividend-in-rdx-read-before-clobber",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{1, 0, 2},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 2), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
			),
			true,
		},
		[]any{
			"r3-x64-divisor-not-the-air-divisor-rejected",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 8)}},
					[]any{21},
				},
			),
			nil,
		},
		[]any{
			"r3-x64-signed-guard-bound-to-air-operands",
			xaBeLeafStX64Div(xaBeLeafStSdivBody(nil)),
			true,
		},
		[]any{
			"r3-x64-signed-guard-other-air-dividend-rejected",
			xaBeX64LeafDivOkP(
				xaBeLeafStSubstTag(
					xaBeLeafStSdivBody(nil),
					[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 6)},
				),
				[]any{[]any{"q", alSym("w2")}},
				[]any{6, 7},
			),
			nil,
		},
		[]any{
			"r3-x64-const-dividend-bound",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{4, 0, 5},
					[]any{52},
					[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("imm"), 5), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			true,
		},
		[]any{
			"r3-x64-const-dividend-mismatch-rejected",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{4, 0, 5},
					[]any{52},
					[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("imm"), 6), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"r3-a64-dividend-not-the-air-dividend-rejected",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{
						alSym("udiv"),
						0,
						2,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"r3-a64-dividend-copy-bound",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{alSym("mov-rr"), 2, 0},
					[]any{
						alSym("udiv"),
						3,
						2,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			true,
		},
		[]any{
			"r3-a64-dividend-location-rewritten-rejected",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{alSym("mov-rr"), 2, 0},
					[]any{alSym("movz"), 0, 5, 0},
					[]any{
						alSym("udiv"),
						3,
						2,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"r3-a64-divisor-not-the-air-divisor-rejected",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 4)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"r3-x64-divisor-location-copied-from-chain-bound",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 1, 6},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
					[]any{21},
				},
			),
			true,
		},
		[]any{
			"r3-a64-divisor-location-copied-from-chain-bound",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{alSym("mov-rr"), 2, 1},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)},
					},
					[]any{alSym("ret")},
				},
			),
			true,
		},
		[]any{
			"r3-a64-divisor-location-copied-then-rewritten-rejected",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{alSym("mov-rr"), 2, 1},
					[]any{alSym("movz"), 2, 5, 0},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"r3-a64-copy-prop-keeps-identity",
			xaBeLeafKeepDivTag(
				[]any{
					alSym("sdiv"),
					0,
					2,
					1,
					[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 2), alCons(alSym("gpr"), 1)},
				},
				[]any{alSym("sdiv"), 0, 3, 1},
			),
			[]any{
				alSym("sdiv"),
				0,
				3,
				1,
				[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 2), alCons(alSym("gpr"), 1)},
			},
		},
		[]any{
			"r3-strip-div-tags",
			xaBeLeafStripDivTags(
				[]any{
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{1, 0, 7},
				},
				nil,
			),
			[]any{[]any{65, 11}, []any{alSym("udiv"), 0, 0, 1}, []any{1, 0, 7}},
		},
		[]any{
			"r4-x64-sol-r3-h1-unrelated-rdx-min-before-xor-rejected-by-driver",
			xaBeLeafStX64Drv(
				xaBeLeafStR4Udiv([]any{[]any{4, 2, -9223372036854775808}}),
				[]any{[]any{"q", alSym("w2")}},
			),
			0,
		},
		[]any{
			"r4-x64-sol-r3-h1-unrelated-rdx-123-before-xor-rejected-by-driver",
			xaBeLeafStX64Drv(xaBeLeafStR4Udiv([]any{[]any{4, 2, 123}}), []any{[]any{"q", alSym("w2")}}),
			0,
		},
		[]any{
			"r4-x64-unsigned-dividend-in-rdx-read-before-xor-accepted-by-driver",
			xaBeLeafStX64Drv(xaBeLeafStR4Udiv(nil), []any{[]any{"q", alSym("w2")}}),
			2,
		},
		[]any{
			"r4-x64-unsigned-dividend-read-after-own-xor-rejected",
			xaBeLeafStX64Drv(
				[]any{
					[]any{0, "f"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lleaf_bail_t"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{1, 0, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 2), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("w2")}},
			),
			0,
		},
		[]any{
			"r4-x64-unsigned-divisor-in-rdx-read-after-own-xor-rejected",
			xaBeLeafStX64Drv(
				[]any{
					[]any{0, "f"},
					[]any{28, 2, 2},
					[]any{5, "e", ".Lleaf_bail_t"},
					[]any{1, 0, 7},
					[]any{163, 2, 2},
					[]any{1, 11, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 2)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("w2")}},
			),
			0,
		},
		[]any{
			"r4-x64-unsigned-branch-inside-xor-shadow-rejected",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{28, 11, 11},
					[]any{5, "e", ".Lb"},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"r4-x64-signed-guard-dividend-in-rdx-accepted-by-driver",
			xaBeLeafStX64Drv(xaBeLeafStR4Sdiv(nil, nil), []any{[]any{"q", alSym("w2")}}),
			2,
		},
		[]any{
			"r4-x64-signed-guard-dividend-in-rdx-accepted",
			xaBeLeafStX64Div(xaBeLeafStR4Sdiv(nil, nil)),
			true,
		},
		[]any{
			"r4-x64-signed-dividend-read-after-guard-min-rejected",
			xaBeLeafStX64Drv(xaBeLeafStR4Sdiv(nil, []any{[]any{1, 0, 2}}), []any{[]any{"q", alSym("w2")}}),
			0,
		},
		[]any{
			"r4-x64-signed-unrelated-rdx-min-before-guard-rejected",
			xaBeLeafStX64Drv(
				xaBeLeafStR4Sdiv([]any{[]any{4, 2, -9223372036854775808}}, nil),
				[]any{[]any{"q", alSym("w2")}},
			),
			0,
		},
		[]any{
			"r5-x64-neon-r4-h1-probe-a-guard-min-first-rejected-by-driver",
			xaBeLeafStX64Drv(xaBeLeafStR5A(nil), []any{[]any{"q", alSym("w2")}}),
			0,
		},
		[]any{
			"r5-x64-neon-r4-h1-probe-b-jne-fallthrough-loops-back-rejected-by-driver",
			xaBeLeafStX64Drv(
				[]any{
					[]any{0, "f"},
					[]any{28, 2, 2},
					[]any{5, "e", ".Lleaf_bail_t"},
					[]any{0, ".Ltop"},
					[]any{1, 0, 7},
					[]any{1, 11, 2},
					[]any{10, 11, -1},
					[]any{5, "ne", ".Lok"},
					[]any{4, 2, -9223372036854775808},
					[]any{22, 0, 2},
					[]any{5, "ne", ".Lok"},
					[]any{28, 2, 2},
					[]any{5, "e", ".Lleaf_bail_t"},
					[]any{7, ".Ltop"},
					[]any{0, ".Lok"},
					[]any{52},
					[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 2)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("w2")}},
			),
			0,
		},
		[]any{
			"r5-x64-rdx-min-kept-by-add-after-guard-rejected-by-driver",
			xaBeLeafStX64Drv(xaBeLeafStR5A([]any{[]any{11, 2, 0}}), []any{[]any{"q", alSym("w2")}}),
			0,
		},
		[]any{
			"r5-x64-rdx-min-kept-by-cmov-after-guard-rejected-by-driver",
			xaBeLeafStX64Drv(xaBeLeafStR5A([]any{[]any{76, "ne", 2, 1}}), []any{[]any{"q", alSym("w2")}}),
			0,
		},
		[]any{
			"r5-x64-signed-guard-divisor-in-rdx-accepted-by-driver",
			xaBeLeafStX64Drv(
				[]any{
					[]any{0, "f"},
					[]any{28, 2, 2},
					[]any{5, "e", ".Lleaf_bail_t"},
					[]any{1, 11, 2},
					[]any{1, 0, 7},
					[]any{10, 11, -1},
					[]any{5, "ne", ".Lok"},
					[]any{4, 2, -9223372036854775808},
					[]any{22, 0, 2},
					[]any{5, "ne", ".Lok"},
					[]any{4, 0, -9223372036854775808},
					[]any{7, ".Ldn"},
					[]any{0, ".Lok"},
					[]any{52},
					[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 2)}},
					[]any{0, ".Ldn"},
					[]any{21},
				},
				[]any{[]any{"q", alSym("w2")}},
			),
			2,
		},
		[]any{
			"r5-x64-loop-rdx-redefined-before-read-accepted-by-driver",
			xaBeLeafStX64Drv(xaBeLeafStR5Loop([]any{1, 2, 6}), []any{[]any{"q", alSym("w2")}}),
			2,
		},
		[]any{
			"r5-x64-loop-rdx-kept-by-add-rejected-by-driver",
			xaBeLeafStX64Drv(xaBeLeafStR5Loop([]any{11, 2, 0}), []any{[]any{"q", alSym("w2")}}),
			0,
		},
		[]any{
			"r5-x64-min-shadow-follows-jne-fallthrough-stops-at-cqo",
			func() any {
				v := xaAirListToVec(xaBeLeafStR5A(nil))
				m := xaBeX64LeafMinReach(v, xaBeLeafMirLabels(v, 0, 0, map[any]any{}), 5, 17)
				return []any{
					alHas(m, 5),
					alHas(m, 7),
					alHas(m, 8),
					alHas(m, 10),
					alHas(m, 15),
					alHas(m, 16),
					alHas(m, 17),
				}
			}(),
			[]any{true, true, true, true, true, nil, nil},
		},
	}
}

// Neon R4-H1 fixtures (synthetic final MIR for the full checked driver): Neon's probe A, the AIR divisor in rdx, its
// guard's INT64_MIN compare and `jne ok` first, `mid` on the `jne` fallthrough, then a zero test of rdx and its copy into
// r11 ahead of the `cmp r11, -1; jne ok` half; and a loop whose overflow path jumps back to a top `redef` of rdx ahead
// of the same copy.
func xaBeLeafStR5A(mid any) any {
	return xaAppendFast(
		[]any{
			[]any{0, "f"},
			[]any{1, 0, 7},
			[]any{1, 11, 2},
			[]any{28, 11, 11},
			[]any{5, "e", ".Lleaf_bail_t"},
			[]any{4, 2, -9223372036854775808},
			[]any{22, 0, 2},
			[]any{5, "ne", ".Lok"},
		},
		xaAppendFast(
			mid,
			[]any{
				[]any{28, 2, 2},
				[]any{5, "e", ".Lleaf_bail_t"},
				[]any{1, 11, 2},
				[]any{10, 11, -1},
				[]any{5, "ne", ".Lok"},
				[]any{4, 0, -9223372036854775808},
				[]any{7, ".Ldn"},
				[]any{0, ".Lok"},
				[]any{52},
				[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 2)}},
				[]any{0, ".Ldn"},
				[]any{21},
			},
		),
	)
}

func xaBeLeafStR5Loop(redef any) any {
	return []any{
		[]any{0, "f"},
		[]any{0, ".Ltop"},
		redef,
		[]any{28, 2, 2},
		[]any{5, "e", ".Lleaf_bail_t"},
		[]any{1, 0, 7},
		[]any{1, 11, 2},
		[]any{10, 11, -1},
		[]any{5, "ne", ".Lok"},
		[]any{4, 2, -9223372036854775808},
		[]any{22, 0, 2},
		[]any{5, "ne", ".Lok"},
		[]any{4, 0, -9223372036854775808},
		[]any{7, ".Ltop"},
		[]any{0, ".Lok"},
		[]any{52},
		[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 2)}},
		[]any{21},
	}
}

// Sol R3-H1 fixtures (synthetic final MIR for the full checked driver; entry label "f", c-sym "t"): the AIR dividend in
// rdx and the divisor in rsi, zero-tested, copied into r11 and rax, then `pre` before the division's own `xor edx, edx`
// and the unsigned `div r11`; resp. the selector's signed INT64_MIN / -1 guard with `pre` before it and `mid` right after
// its `mov rdx, INT64_MIN`.
func xaBeLeafStR4Udiv(pre any) any {
	return xaAppendFast(
		[]any{
			[]any{0, "f"},
			[]any{28, 6, 6},
			[]any{5, "e", ".Lleaf_bail_t"},
			[]any{1, 11, 6},
			[]any{1, 0, 2},
		},
		xaAppendFast(
			pre,
			[]any{
				[]any{163, 2, 2},
				[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 2), alCons(alSym("gpr"), 6)}},
				[]any{21},
			},
		),
	)
}

func xaBeLeafStR4Sdiv(pre any, mid any) any {
	return xaAppendFast(
		[]any{
			[]any{0, "f"},
			[]any{28, 6, 6},
			[]any{5, "e", ".Lleaf_bail_t"},
			[]any{1, 11, 6},
			[]any{1, 0, 2},
		},
		xaAppendFast(
			pre,
			xaAppendFast(
				[]any{[]any{10, 11, -1}, []any{5, "ne", ".Lok"}, []any{4, 2, -9223372036854775808}},
				xaAppendFast(
					mid,
					[]any{
						[]any{22, 0, 2},
						[]any{5, "ne", ".Lok"},
						[]any{4, 0, -9223372036854775808},
						[]any{7, ".Ldn"},
						[]any{0, ".Lok"},
						[]any{52},
						[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 2), alCons(alSym("gpr"), 6)}},
						[]any{0, ".Ldn"},
						[]any{21},
					},
				),
			),
		),
	)
}

// Tier of the full checked x86-64 clone driver on synthetic final MIR ir (register-only volatile SysV target, tagged
// entry registers rsi and rdi) under the per-division witness table wits: 1 or 2 when accepted with every division tag
// stripped, 0 when declined, -1 when a tag survives.
func xaBeLeafStX64Drv(ir any, wits any) any {
	r := xaBeX64LeafUCloneChecked(ir, "f", "t", []any{6, 7}, nil, nil, nil, nil, wits)
	if (r == nil) {
		return 0
	} else if alTruthy(xaBeLeafStTaggedP(alVecRef(r, 0))) {
		return -1
	} else {
		return alVecRef(r, 1)
	}
}

func xaBeLeafStTaggedP(xs any) any {
	if (xs == nil) {
		return nil
	} else if (pairp(alHead(xs)) && alTruthy(xaBeLeafDivTagP(xaBeLeafLast(alHead(xs))))) {
		return true
	} else {
		return xaBeLeafStTaggedP(alTail(xs))
	}
}

// Body xs with every division identity tag (and every `tq` placeholder) replaced by tag.
func xaBeLeafStSubstTag(xs any, tag any) any {
	return xaBeLeafStSubstTagAcc(xs, tag, nil)
}

func xaBeLeafStSubstTagAcc(xs any, tag any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) &&
		alTruthy(func() any {
			z := xaBeLeafLast(alHead(xs))
			return alOr(alEq(z, alSym("tq")), func() any { return xaBeLeafDivTagP(z) })
		}())) {
		return xaBeLeafStSubstTagAcc(
			alTail(xs),
			tag,
			alCons(xaAppendFast(xaBeLeafButlast(alHead(xs)), []any{tag}), acc),
		)
	} else {
		return xaBeLeafStSubstTagAcc(alTail(xs), tag, alCons(alHead(xs), acc))
	}
}

func xaBeLeafStDivCases() any {
	tq := []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}
	return []any{
		[]any{
			"x64-w2-unsigned-ok",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
			),
			true,
		},
		[]any{
			"x64-w2-zf-producer-sar",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{36, 6, 3},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
			),
			true,
		},
		[]any{
			"x64-w2-sar-link-ok",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 1, 6},
					[]any{36, 1, 3},
					[]any{1, 11, 1},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
					[]any{21},
				},
				[]any{alCons("q", alCons(alSym("w2"), true))},
				[]any{6},
			),
			true,
		},
		[]any{
			"x64-divisor-rewritten",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{28, 6, 6},
						[]any{5, "e", ".Lb"},
						[]any{11, 6, 1},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-flag-clobber-add",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{28, 6, 6},
						[]any{23, 8, 9},
						[]any{5, "e", ".Lb"},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-flag-clobber-shl-cl",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{28, 6, 6},
						[]any{57, 8},
						[]any{5, "e", ".Lb"},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-flag-clobber-unknown",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{28, 6, 6},
						[]any{999, 8},
						[]any{5, "e", ".Lb"},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-label-between-test-and-je",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{28, 6, 6},
						[]any{0, ".Lm"},
						[]any{5, "e", ".Lb"},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
						[]any{0, ".Lz"},
						[]any{10, 6, 1},
						[]any{7, ".Lm"},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-zf-producer-imul",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{37, 6, 6},
						[]any{5, "e", ".Lb"},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-zf-producer-shift-0",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{34, 6, 64},
						[]any{5, "e", ".Lb"},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-test-other-reg",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{28, 7, 7},
						[]any{5, "e", ".Lb"},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-jne-polarity",
			xaBeLeafStX64Div(
				xaBeLeafStSubstTag(
					[]any{
						[]any{0, ".L0"},
						[]any{28, 6, 6},
						[]any{5, "ne", ".Lb"},
						[]any{1, 11, 6},
						[]any{163, 2, 2},
						[]any{65, 11, alSym("tq")},
						[]any{21},
					},
					tq,
				),
			),
			nil,
		},
		[]any{
			"x64-w1-nonzero",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			true,
		},
		[]any{
			"x64-w1-zero",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 0},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 0)}},
					[]any{21},
				},
				0,
			),
			nil,
		},
		[]any{
			"x64-w1-2^64-normalizes-to-0",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, alBigInt("18446744073709551616")},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 0)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"x64-w2-constant-divisor-rejected",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
			),
			nil,
		},
		[]any{
			"x64-unsigned-no-rdx-zero",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"x64-unsigned-rdx-rewritten",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{4, 2, 5},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"x64-div-r32-rejected",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{163, 2, 2},
					[]any{238, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{"x64-signed-guard-ok", xaBeLeafStX64Div(xaBeLeafStSdivBody(nil)), true},
		[]any{
			"x64-signed-write-after-cqo",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{4, 0, 5},
					[]any{52},
					[]any{4, 2, 0},
					[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("imm"), 5), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"x64-signed-const-dividend",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{4, 0, 5},
					[]any{52},
					[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("imm"), 5), alCons(alSym("imm"), 7)}},
					[]any{21},
				},
				7,
			),
			true,
		},
		[]any{
			"x64-signed-const-int64-min",
			xaBeLeafStX64W1(
				[]any{
					[]any{0, ".L0"},
					[]any{4, 11, 7},
					[]any{4, 0, -9223372036854775808},
					[]any{52},
					[]any{
						66,
						11,
						[]any{
							alSym("xa-div"),
							"q",
							alCons(alSym("imm"), alBigInt("9223372036854775808")),
							alCons(alSym("imm"), 7),
						},
					},
					[]any{21},
				},
				7,
			),
			nil,
		},
		[]any{
			"x64-signed-extra-jump-into-ok",
			xaBeLeafStX64Div(alCons([]any{0, ".Lpre"}, alCons([]any{28, 6, 6}, alCons([]any{5, "e", ".Lb"}, alCons([]any{5, "s", ".Lok"}, alTail(xaBeLeafStSdivBody(nil))))))),
			nil,
		},
		[]any{
			"x64-signed-guard-other-divisor",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{1, 0, 7},
					[]any{10, 1, -1},
					[]any{5, "ne", ".Lok"},
					[]any{4, 2, -9223372036854775808},
					[]any{22, 0, 2},
					[]any{5, "ne", ".Lok"},
					[]any{4, 0, -9223372036854775808},
					[]any{7, ".Ldn"},
					[]any{0, ".Lok"},
					[]any{52},
					[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 6)}},
					[]any{0, ".Ldn"},
					[]any{21},
				},
			),
			nil,
		},
		[]any{
			"x64-signed-rmin-rewritten",
			xaBeLeafStX64Div(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 6, 6},
					[]any{5, "e", ".Lb"},
					[]any{1, 11, 6},
					[]any{1, 0, 7},
					[]any{10, 11, -1},
					[]any{5, "ne", ".Lok"},
					[]any{4, 2, -9223372036854775808},
					[]any{11, 2, 1},
					[]any{22, 0, 2},
					[]any{5, "ne", ".Lok"},
					[]any{4, 0, -9223372036854775808},
					[]any{7, ".Ldn"},
					[]any{0, ".Lok"},
					[]any{52},
					[]any{66, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 7), alCons(alSym("gpr"), 6)}},
					[]any{0, ".Ldn"},
					[]any{21},
				},
			),
			nil,
		},
		[]any{
			"a64-cbz-witness",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{
						alSym("sdiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			true,
		},
		[]any{
			"a64-cmp-beq-witness",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cmp-i"), 1, 0},
					[]any{alSym("bcond"), "eq", ".Lb"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			true,
		},
		[]any{
			"a64-cbnz-taken-witness",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbnz"), 1, ".L1"},
					[]any{alSym("b"), ".Lb"},
					[]any{alSym("lbl"), ".L1"},
					[]any{
						alSym("sdiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			true,
		},
		[]any{
			"a64-cbnz-fallthrough",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbnz"), 1, ".Lb"},
					[]any{
						alSym("sdiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"a64-divisor-rewritten-after-cbz",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cbz"), 1, ".Lb"},
					[]any{alSym("add-i"), 1, 1, 1},
					[]any{
						alSym("sdiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"a64-flag-clobber-adds",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cmp-i"), 1, 0},
					[]any{alSym("adds-r"), 2, 2, 3},
					[]any{alSym("bcond"), "eq", ".Lb"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"a64-flag-clobber-tst-bm",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cmp-i"), 1, 0},
					[]any{alSym("tst-bm"), 2, 0, 7},
					[]any{alSym("bcond"), "eq", ".Lb"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"a64-w1-movz",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 1, 7, 0},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)},
					},
					[]any{alSym("ret")},
				},
				7,
			),
			true,
		},
		[]any{
			"a64-w1-movz-zero",
			xaBeLeafStA64W1(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 1, 0, 0},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 0)},
					},
					[]any{alSym("ret")},
				},
				7,
			),
			nil,
		},
		[]any{
			"a64-w2-constant-divisor-rejected",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("movz"), 1, 7, 0},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("imm"), 7)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
		[]any{
			"a64-no-witness",
			xaBeLeafStA64Div(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
			),
			nil,
		},
	}
}

func xaBeLeafStMiscCases() any {
	ops := []any{[]any{alSym("push-nonvol"), 2, 3}, []any{alSym("push-nonvol"), 1, 5}}
	d := xaBeX64LeafMkDesc("sysv", []any{3, 12}, nil, nil, 16)
	good := xaBeX64LeafFastBody("k", []any{[]any{0, ".Lleaf_k"}, []any{1, 0, 7}, []any{21}}, d, 1, nil)
	bad := xaAppendFast(
		xaBeLeafStTake(good, 6),
		[]any{[]any{1, 0, 7}, []any{11, 4, 16}, []any{19, 3}, []any{19, 12}, []any{19, 5}, []any{21}},
	)
	ta := xaBeLeafIvTop()
	za := xaBeLeafIvNorm(0, 800, 0, 800, true)
	return []any{
		[]any{
			"seh-leaf-alloc-no-fpreg",
			xaObjX64LeafUnwClose("xa_lf_fast_k", []any{12, 4, 24}, ops, 2, 6, 1),
			alCons(6, alCons([]any{alSym("alloc"), 6, 24}, ops)),
		},
		[]any{
			"seh-non-leaf-fpreg",
			alHead(alHead(alTail(xaObjX64LeafUnwClose("f", []any{12, 4, 24}, ops, 2, 6, 1)))),
			alSym("set-fpreg"),
		},
		[]any{
			"seh-leaf-with-push-imm-fpreg",
			alHead(alHead(alTail(xaObjX64LeafUnwClose(
				"xa_lf_fast_k",
				[]any{12, 4, 24},
				alCons([]any{alSym("alloc"), 3, 8}, ops),
				3,
				7,
				2,
			)))),
			alSym("set-fpreg"),
		},
		[]any{
			"seh-leaf-n0-fpreg",
			alHead(alHead(alTail(xaObjX64LeafUnwClose("xa_lf_fast_k", []any{1, 0, 7}, ops, 2, 5, 1)))),
			alSym("set-fpreg"),
		},
		[]any{
			"shl-var-count-keeps-z",
			xaBeLeafIvZ(xaBeLeafIvShift("l.shl", za, []any{alSym("var"), "n"})),
			true,
		},
		[]any{
			"shl-var-count-non-z-top",
			xaBeLeafIvTopP(xaBeLeafIvShift("l.shl", ta, []any{alSym("var"), "n"})),
			true,
		},
		[]any{
			"shl-imm-1-keeps-z",
			xaBeLeafIvZ(xaBeLeafIvShift("l.shl", za, []any{alSym("imm-i"), 1})),
			true,
		},
		[]any{
			"shl-imm-64-no-z",
			xaBeLeafIvZ(xaBeLeafIvShift("l.shl", za, []any{alSym("imm-i"), 64})),
			nil,
		},
		[]any{"final-ok-good", xaBeX64LeafFinalOkP(good, d, 1, "k"), true},
		[]any{"final-ok-wrong-pop-order", xaBeX64LeafFinalOkP(bad, d, 1, "k"), nil},
		[]any{
			"final-ok-instr-after-pop",
			xaBeX64LeafFinalOkP(
				xaAppendFast(xaBeLeafStTake(good, 9), []any{[]any{1, 0, 7}, []any{19, 5}, []any{21}}),
				d,
				1,
				"k",
			),
			nil,
		},
		[]any{"final-ok-tier2-without-stub", xaBeX64LeafFinalOkP(good, d, 2, "k"), nil},
		[]any{
			"md-decode-trunc-28",
			xaBeLeafMdDecode(bytesConcat([]any{bytesU32(1), bytesU32(1), xaDwZeros(28)})),
			nil,
		},
		[]any{
			"md-decode-trunc-29",
			xaBeLeafMdDecode(bytesConcat([]any{bytesU32(1), bytesU32(1), xaDwZeros(29)})),
			nil,
		},
		[]any{
			"md-decode-trunc-name",
			xaBeLeafMdDecode(bytesConcat([]any{bytesU32(1), bytesU32(1), xaDwZeros(28), bytesByte(50), bytesByte(0)})),
			nil,
		},
		[]any{
			"md-decode-trunc-epi-hdr",
			xaBeLeafMdDecode(bytesConcat([]any{bytesU32(1), bytesU32(1), xaDwZeros(27), bytesByte(1), bytesByte(0), bytesByte(0)})),
			nil,
		},
		[]any{
			"md-decode-trunc-epi-ends",
			xaBeLeafMdDecode(
				bytesConcat(
					[]any{
						bytesU32(1),
						bytesU32(1),
						xaDwZeros(27),
						bytesByte(1),
						bytesByte(0),
						bytesByte(0),
						bytesByte(0),
						bytesByte(4),
						bytesByte(0),
						bytesByte(0),
					},
				),
			),
			nil,
		},
	}
}

// The first n elements of xs.
func xaBeLeafStTake(xs any, n any) any {
	return xaBeLeafStTakeAcc(xs, n, nil)
}

func xaBeLeafStTakeAcc(xs any, n any, acc any) any {
	if ((xs == nil) || (n <= 0)) {
		return reverse(acc)
	} else {
		return xaBeLeafStTakeAcc(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Sol R1 C4: the complete fast body after frame expansion holds at most 2048 MIR instructions (labels excluded), on
// x86-64 and AArch64 alike: a frameless Tier-1 body of exactly 2048 instructions passes, one of 2049 declines.
func xaBeLeafStRep(x any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaBeLeafStRep(x, alWrap((n - 1)), alCons(x, acc))
	}
}

func xaBeLeafStCapCases() any {
	dx := xaBeLeafFramelessDesc("x86-64", "sysv")
	da := xaBeLeafFramelessDesc("aarch64", "aapcs64")
	return []any{
		[]any{
			"r2-x64-mir-cap-2048-accepted",
			xaBeX64LeafFinalOkP(
				alCons([]any{0, "xa_lf_fast_f"}, xaBeLeafStRep([]any{1, 0, 0}, 2047, []any{[]any{21}})),
				dx,
				1,
				"f",
			),
			true,
		},
		[]any{
			"r2-x64-mir-cap-2049-declines",
			xaBeX64LeafFinalOkP(
				alCons([]any{0, "xa_lf_fast_f"}, xaBeLeafStRep([]any{1, 0, 0}, 2048, []any{[]any{21}})),
				dx,
				1,
				"f",
			),
			nil,
		},
		[]any{
			"r2-a64-mir-cap-2048-accepted",
			xaBeA64LeafFinalOkP(
				alCons([]any{alSym("lbl"), "xa_lf_fast_f"}, xaBeLeafStRep([]any{alSym("mov-rr"), 0, 0}, 2047, []any{[]any{alSym("ret")}})),
				da,
				1,
				"f",
			),
			true,
		},
		[]any{
			"r2-a64-mir-cap-2049-declines",
			xaBeA64LeafFinalOkP(
				alCons([]any{alSym("lbl"), "xa_lf_fast_f"}, xaBeLeafStRep([]any{alSym("mov-rr"), 0, 0}, 2048, []any{[]any{alSym("ret")}})),
				da,
				1,
				"f",
			),
			nil,
		},
		[]any{
			"r2-mir-cap-labels-excluded",
			xaBeLeafMirCapOkP(
				alCons([]any{0, "a"}, alCons([]any{0, "b"}, xaBeLeafStRep([]any{1, 0, 0}, 2048, nil))),
				0,
			),
			true,
		},
	}
}

// Item 4: x86-64 constant spill store op 142 `(142 5 off imm32)` positive and negative checks.
func xaBeLeafStSpill142Cases() any {
	mo := []any{true, -32, 0}
	rm := xaBeX64LeafRmask(nil, nil)
	ok := []any{142, 5, -16, 704}
	badPos := []any{142, 5, 16, 704}
	badAlign := []any{142, 5, -12, 704}
	badOob := []any{142, 5, -40, 704}
	stkOk := xaBeLeafX64StkAt([]any{ok}, 0, nil, -32, 0, nil, map[any]any{})
	stkPos := xaBeLeafX64StkAt([]any{badPos}, 0, nil, -32, 0, nil, map[any]any{})
	stkAlign := xaBeLeafX64StkAt([]any{badAlign}, 0, nil, -32, 0, nil, map[any]any{})
	stkOob := xaBeLeafX64StkAt([]any{badOob}, 0, nil, -32, 0, nil, map[any]any{})
	return []any{
		[]any{"spill142-spill-p-ok", xaBeX64LeafSpillP(ok, mo), true},
		[]any{"spill142-mir-regs-ok", xaBeX64LeafMirRegs(ok, map[any]any{}, rm, nil, mo), 0},
		[]any{"spill142-pre-ins-ok", xaBeX64LeafPreInsExP(ok, -32, 0), true},
		[]any{"spill142-stk-at-ok", stkOk, 0},
		[]any{
			"spill142-remap-spills",
			xaBeX64LeafRemapSpills([]any{ok}, -16, nil),
			[]any{[]any{142, 5, -32, 704}},
		},
		[]any{"spill142-min-neg-rbp", xaBeX64LeafMinNegRbp([]any{ok}, 0), -16},
		[]any{"spill142-uses-rbp-off", xaBeX64LeafUsesRbpOffP([]any{ok}, -16), true},
		[]any{"spill142-rejects-pos-slot", xaBeX64LeafSpillP(badPos, mo), nil},
		[]any{"spill142-rejects-misaligned", xaBeX64LeafSpillP(badAlign, mo), nil},
		[]any{"spill142-rejects-oob", xaBeX64LeafSpillP(badOob, mo), nil},
		[]any{"spill142-stk-rejects-pos", stkPos, alSym("bad")},
		[]any{"spill142-stk-rejects-align", stkAlign, alSym("bad")},
		[]any{"spill142-stk-rejects-oob", stkOob, alSym("bad")},
	}
}

// Part B backend self-test entry: "OK <n>" or raises.
func xaBeLeafBackendSelftest() any {
	n := xaBeLeafStLoop(
		"xa-be-leaf-backend-selftest",
		xaAppendFast(
			xaBeLeafStCtxCases(),
			xaAppendFast(
				xaBeLeafStTierCases(),
				xaAppendFast(
					xaBeLeafStDescCases(),
					xaAppendFast(
						xaBeLeafStMirCases(),
						xaAppendFast(
							xaBeLeafStFlagCases(),
							xaAppendFast(
								xaBeLeafStPrefixCases(),
								xaAppendFast(
									xaBeLeafStDivCases(),
									xaAppendFast(
										xaBeLeafStDivR2Cases(),
										xaAppendFast(
											xaBeLeafStDivR3Cases(),
											xaAppendFast(
												xaBeLeafStCapCases(),
												xaAppendFast(xaBeLeafStMiscCases(), xaBeLeafStSpill142Cases()),
											),
										),
									),
								),
							),
						),
					),
				),
			),
		),
		0,
	)
	return alCat("OK ", alStr(n))
}

