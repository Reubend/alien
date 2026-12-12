// [Alien pure view (go) | 31 fns, 0 structs | 4 effectful]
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// `-O2` AIR-L of the spilling four-argument `f64` kernel `f64-wide` (bench/leaf_cabi/frames.aln).
func xaBeLeafFxF64wide() any {
	return xaBeLeafFxMod(
		[]any{
			"  (func f64-wide ((a val) (b val) (c val) (d val)) -> (val)",
			"    (attrs (effects read write alloc move hp trap noreturn) loop-opt)",
			"    (block entry ((a val) (b val) (c val) (d val))",
			"      (= (l_0 i64) (l.val.bits a))",
			"      (= (l_1 i64) (l.and l_0 (i 7)))",
			"      (= (l_2 b1) (l.eq l_1 (i 5)))",
			"      (br l_2 lb_0 lb_3))",
			"    (block lb_0 ()",
			"      (= (l_3 val) (h.refine a (fact (tag 5))))",
			"      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
			"      (= (l_5 i64) (l.and l_4 (i 248)))",
			"      (= (l_6 b1) (l.eq l_5 (i 216)))",
			"      (br l_6 lb_2 lb_3))",
			"    (block lb_2 ()",
			"      (= (l_8 i64) (l.val.bits b))",
			"      (= (l_9 i64) (l.and l_8 (i 7)))",
			"      (= (l_10 b1) (l.eq l_9 (i 5)))",
			"      (br l_10 lb_4 lb_3))",
			"    (block lb_4 ()",
			"      (= (l_11 val) (h.refine b (fact (tag 5))))",
			"      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
			"      (= (l_13 i64) (l.and l_12 (i 248)))",
			"      (= (l_14 b1) (l.eq l_13 (i 216)))",
			"      (br l_14 lb_6 lb_3))",
			"    (block lb_6 ()",
			"      (= (l_16 i64) (l.val.bits c))",
			"      (= (l_17 i64) (l.and l_16 (i 7)))",
			"      (= (l_18 b1) (l.eq l_17 (i 5)))",
			"      (br l_18 lb_7 lb_3))",
			"    (block lb_7 ()",
			"      (= (l_19 val) (h.refine c (fact (tag 5))))",
			"      (= (l_20 i64) (l.load (type i64) l_19 (i -5)))",
			"      (= (l_21 i64) (l.and l_20 (i 248)))",
			"      (= (l_22 b1) (l.eq l_21 (i 216)))",
			"      (br l_22 lb_9 lb_3))",
			"    (block lb_9 ()",
			"      (= (l_24 i64) (l.val.bits d))",
			"      (= (l_25 i64) (l.and l_24 (i 7)))",
			"      (= (l_26 b1) (l.eq l_25 (i 5)))",
			"      (br l_26 lb_10 lb_3))",
			"    (block lb_10 ()",
			"      (= (l_27 val) (h.refine d (fact (tag 5))))",
			"      (= (l_28 i64) (l.load (type i64) l_27 (i -5)))",
			"      (= (l_29 i64) (l.and l_28 (i 248)))",
			"      (= (l_30 b1) (l.eq l_29 (i 216)))",
			"      (br l_30 body_0 lb_3))",
			"    (block body_0 ()",
			"      (= (l_32 f64) (l.load (type f64) a (i 3)))",
			"      (= (l_33 f64) (l.load (type f64) b (i 3)))",
			"      (= (l_34 f64) (l.fmul l_32 l_33))",
			"      (= (l_35 f64) (l.load (type f64) c (i 3)))",
			"      (= (l_36 f64) (l.load (type f64) d (i 3)))",
			"      (= (l_37 f64) (l.fmul l_35 l_36))",
			"      (= (l_40 f64) (l.fadd l_32 l_35))",
			"      (= (l_43 f64) (l.fadd l_33 l_36))",
			"      (= (l_44 f64) (l.fsub l_34 l_37))",
			"      (= (l_45 f64) (l.fsub l_40 l_43))",
			"      (= (l_46 f64) (l.fmul l_44 l_45))",
			"      (= (l_47 f64) (l.fadd l_34 l_40))",
			"      (= (l_48 f64) (l.fmul l_46 l_47))",
			"      (= (l_49 f64) (l.fmul l_34 l_43))",
			"      (= (l_50 f64) (l.fadd l_48 l_49))",
			"      (= (l_51 f64) (l.fmul l_37 l_40))",
			"      (= (l_52 f64) (l.fmul l_45 l_47))",
			"      (= (l_53 f64) (l.fsub l_44 l_52))",
			"      (= (l_54 f64) (l.fadd l_51 l_53))",
			"      (= (l_55 f64) (l.fadd l_50 l_54))",
			"      (= (l_56 ptr) (l.alloc (i 16) (i 4312)))",
			"      (l.store (type f64) l_56 (i 8) l_55)",
			"      (= (r23 val) (l.tag l_56 (i 5)) (facts (kind f64)))",
			"      (ret r23))",
			"    (block lb_3 ()",
			"      (attrs cold)",
			"      (trap (sym type))))",
		},
	)
}

// Unified clone MIR of f64-wide compiled under the explicit clone context: with the Win64 target descriptor its frame
// draws XMM temporaries from `(5 4 3 2 1 0)` (w64-p), without it from the shared `(15 14 0 1 2 3)` (the forced-old
// picker negative of Test #11). cs-p selects the framed callee-saved target.
func xaBeLeafStcW64Mir(w64P any, csP any) any {
	u := xaBeLeafUnify(xaBeLeafStFn(xaBeLeafFxF64wide(), "f64-wide"), xaBeLeafStcFfff(), "f64")
	if (u == nil) {
		return nil
	} else {
		return xaBeX64LeafUCompile(
			nth(0, u),
			"f",
			"t",
			func() any { if alTruthy(csP) { return xaBeX64LeafRaTgtCs(true) }; return xaBeX64LeafRaTgtWin64() }(),
			func() any { if alTruthy(w64P) { return xaTgtLookup("x86-64-pc-windows-msvc") }; return nil }(),
		)
	}
}

func xaBeLeafStcFfff() any {
	return []any{alCons("a", "f64"), alCons("b", "f64"), alCons("c", "f64"), alCons("d", "f64")}
}

// Highest XMM register a MIR names (-1 without XMM operands).
func xaBeLeafStcMaxXmm(mir any) any {
	us := xaBeX64LeafXmmUsed(mir, nil)
	if alEq(us, alSym("unknown")) {
		return 99
	} else {
		return xaBeLeafStcMax(us, -1)
	}
}

func xaBeLeafStcMax(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xaBeLeafStcMax(alTail(xs), func() any { if (alHead(xs) > m) { return alHead(xs) }; return m }())
	}
}

// Clone check of a Win64 MIR (cs-p framed target, private spill slots), tier or 0.
func xaBeLeafStcW64Tier(mir any, csP any) any {
	if (mir == nil) {
		return -1
	} else {
		r := xaBeX64LeafUCloneChecked(mir, "f", "t", nil, true, csP, nil, true, nil)
		if (r == nil) {
			return 0
		} else {
			return alVecRef(r, 1)
		}
	}
}

// Test #11 / Neon R1 MEDIUM-1 / Sol R1 B4: the Win64 leaf frame's candidate list is the frame-local `(5 4 3 2 1 0)` at
// selection time (no post-pass rename): every other frame keeps `(15 14 0 1 2 3)`, the Win64 clone never names
// xmm6..xmm15 and is selected, and the forced-old picker names xmm15 / xmm14 and declines.
func xaBeLeafStcXmmCases() any {
	f29 := xaAirListToVec(xaBeLeafStRep(nil, 29, nil))
	fw := xaBeX64FrWithXmmCands(f29, []any{5, 4, 3, 2, 1, 0})
	nw := xaBeLeafStcW64Mir(true, true)
	no := xaBeLeafStcW64Mir(nil, true)
	return []any{
		[]any{"w64-frame-default-candidates", xaBeX64FrXmmCands(f29), []any{15, 14, 0, 1, 2, 3}},
		[]any{"w64-frame-leaf-candidates", xaBeX64FrXmmCands(fw), []any{5, 4, 3, 2, 1, 0}},
		[]any{"w64-frame-nil-candidates-unchanged", alEq(xaBeX64FrWithXmmCands(f29, nil), f29), true},
		[]any{"w64-picker-first-volatile", xaBeX64PickXmmTemp(fw, nil), 5},
		[]any{"w64-picker-forbid-skips", xaBeX64PickXmmTemp(fw, []any{5, 4}), 3},
		[]any{"default-picker-unchanged", xaBeX64PickXmmTemp(f29, []any{15}), 14},
		[]any{"w64-direct-temps-no-xmm-above-5", (xaBeLeafStcMaxXmm(nw) <= 5), true},
		[]any{"w64-direct-temps-clone-tier1", xaBeLeafStcW64Tier(nw, true), 1},
		[]any{"w64-forced-old-picker-names-xmm14-15", (xaBeLeafStcMaxXmm(no) >= 14), true},
		[]any{"w64-forced-old-picker-clone-rejected", xaBeLeafStcW64Tier(no, true), 0},
	}
}

// A two-record payload: a Tier-2 export and a declined one.
func xaBeLeafStcRecs() any {
	return []any{[]any{"fa", 2, 16, 8, 32, 12, 48, 40}, []any{"nb", 0, 96, 20, 0, 0, 0, 0}}
}

// Payload s with byte i replaced by v.
func xaBeLeafStcPoke(s any, i any, v any) any {
	return bytesConcat([]any{alSub(s, 0, i), xaDwcBytes([]any{v}), alSub(s, alWrap((i + 1)), alLen(s))})
}

func xaBeLeafStcMetaCases() any {
	p := xaBeLeafGmEncode(xaBeLeafStcRecs())
	d := xaBeLeafGmDecode(p)
	return []any{
		[]any{"gm-size-exact", alLen(p), alWrap((alWrap((16 + 80)) + 6))},
		[]any{"gm-magic", alSub(p, 0, 8), "ALNLEAF1"},
		[]any{
			"gm-roundtrip-names",
			[]any{alVecRef(nth(0, d), 0), alVecRef(nth(1, d), 0)},
			[]any{"fa", "nb"},
		},
		[]any{
			"gm-roundtrip-extents",
			[]any{
				alVecRef(nth(0, d), 3),
				alVecRef(nth(0, d), 4),
				alVecRef(nth(0, d), 5),
				alVecRef(nth(0, d), 6),
				alVecRef(nth(0, d), 7),
				alVecRef(nth(0, d), 8),
			},
			[]any{16, 8, 32, 12, 48, 40},
		},
		[]any{
			"gm-tier0-zero-fields",
			[]any{alVecRef(nth(1, d), 1), alVecRef(nth(1, d), 5), alVecRef(nth(1, d), 7)},
			[]any{0, 0, 0},
		},
		[]any{"gm-rejects-bad-magic", xaBeLeafGmDecode(xaBeLeafStcPoke(p, 0, 66)), nil},
		[]any{"gm-rejects-version-2", xaBeLeafGmDecode(xaBeLeafStcPoke(p, 8, 2)), nil},
		[]any{"gm-rejects-trailing-byte", xaBeLeafGmDecode(alCat(p, "x")), nil},
		[]any{"gm-rejects-truncated", xaBeLeafGmDecode(alSub(p, 0, alWrap((alLen(p) - 1)))), nil},
		[]any{"gm-rejects-text-sec-2", xaBeLeafGmDecode(xaBeLeafStcPoke(p, 24, 2)), nil},
		[]any{"gm-rejects-reserved", xaBeLeafGmDecode(xaBeLeafStcPoke(p, 28, 1)), nil},
		[]any{
			"gm-rejects-tier0-with-fast",
			xaBeLeafGmDecode(xaBeLeafGmEncode([]any{[]any{"nb", 0, 96, 20, 120, 4, 0, 0}})),
			nil,
		},
		[]any{
			"gm-rejects-tier1-zero-slow",
			xaBeLeafGmDecode(xaBeLeafGmEncode([]any{[]any{"fa", 1, 16, 8, 32, 12, 48, 0}})),
			nil,
		},
		[]any{
			"gm-rejects-overlap",
			xaBeLeafGmDecode(xaBeLeafGmEncode([]any{[]any{"fa", 1, 16, 8, 32, 12, 48, 40}, []any{"nb", 0, 60, 4, 0, 0, 0, 0}})),
			nil,
		},
		[]any{
			"gm-rejects-dup-names",
			xaBeLeafGmDecode(xaBeLeafGmEncode([]any{[]any{"fa", 0, 16, 8, 0, 0, 0, 0}, []any{"fa", 0, 32, 8, 0, 0, 0, 0}})),
			nil,
		},
		[]any{
			"gm-rejects-tier3",
			xaBeLeafGmDecode(xaBeLeafGmEncode([]any{[]any{"fa", 3, 16, 8, 32, 12, 48, 40}})),
			nil,
		},
		[]any{"gm-empty-payload-ok", xaBeLeafGmDecode(xaBeLeafGmEncode(nil)), nil},
		[]any{
			"gm-nops-10",
			xaDwcBytes(reverse([]any{102, 46, 15, 31, 132, 0, 0, 0, 0, 0})),
			xaBeLeafGmNops(10),
		},
		[]any{"gm-nops-12", alLen(xaBeLeafGmNops(12)), 12},
		[]any{
			"gm-x64-fill-nops",
			xaBeLeafGmX64FillP(alCat(xaDwcBytes([]any{195}), xaBeLeafGmNops(15)), 1, 16),
			true,
		},
		[]any{
			"gm-x64-fill-rejects-int3",
			xaBeLeafGmX64FillP(
				alCat(xaDwcBytes([]any{195}), xaBeLeafGmNops(14), xaDwcBytes([]any{204})),
				1,
				16,
			),
			nil,
		},
		[]any{
			"gm-x64-end-before-fill",
			xaBeLeafGmEnd(alCat(xaDwcBytes([]any{195}), xaBeLeafGmNops(15)), "x86-64", 0, 16),
			1,
		},
		[]any{
			"gm-a64-end-before-nops",
			xaBeLeafGmEnd(
				xaBeLeafStcA64Words(
					[]any{
						3596551104,
						3573751839,
						3573751839,
						3573751839,
						3573751839,
						3573751839,
						3573751839,
						3573751839,
					},
				),
				"aarch64",
				0,
				32,
			),
			4,
		},
		[]any{
			"gm-a64-end-no-fill",
			xaBeLeafGmEnd(xaBeLeafStcA64Words([]any{3596551104, 3596551104}), "aarch64", 0, 8),
			8,
		},
		[]any{"macho-leaf-header", xaBeLeafStcMachoShape(true), []any{4, 520, 4, "__leaf", 33554432}},
		[]any{"macho-no-leaf-header", xaBeLeafStcMachoShape(nil), []any{4, 440, 3, "", 0}},
		[]any{"macho-leaf-g-layout-ok", xaDwoMLayoutOkP(xaObjMachoEmit(xaBeLeafStcBundle(true))), true},
		[]any{"macho-leaf-shift", xaDwoMLeafD(xaObjMachoEmit(xaBeLeafStcBundle(true))), 80},
		[]any{"macho-leaf-payload-verbatim", xaBeLeafStcMachoPayload(), p},
		[]any{"elf-note-padded", (alLen(xaObjLeafElfNote(p)) & 3), 0},
		[]any{"elf-note-desc-roundtrip", xaBeLeafNoteDesc(xaObjLeafElfNote(p)), p},
		[]any{
			"coff-alienlf-flags",
			nth(4, alHead(xaObjLeafCoffDsecs(xaBeLeafStcBundle(true), nil))),
			1110444096,
		},
	}
}

// Little-endian words as a byte string.
func xaBeLeafStcA64Words(ws any) any {
	return xaDwcBytes(xaBeLeafStcWordsRev(ws, nil))
}

func xaBeLeafStcWordsRev(ws any, acc any) any {
	if (ws == nil) {
		return acc
	} else {
		return xaBeLeafStcWordsRev(alTail(ws), xaBeLeafMdU(alHead(ws), 4, acc))
	}
}

// A one-function AArch64 Apple bundle, with the Section 6.3 payload of `xa-be-leaf-stc-recs` in field 16 when leaf-p.
func xaBeLeafStcBundle(leafP any) any {
	b := xaObjMkBundle(
		"aarch64",
		"darwin",
		"macho64",
		true,
		"",
		0,
		0,
		xaBeLeafStcA64Words([]any{3596551104, 3596551104}),
		nil,
		0,
		nil,
		nil,
		nil,
		[]any{xaObjMkSym("f", alSym("text"), 0, 0, alSym("func"))},
		nil,
	)
	if alTruthy(leafP) {
		return xaBeLeafGmSet(b, xaBeLeafGmEncode(xaBeLeafStcRecs()), nil)
	} else {
		return b
	}
}

// `(ncmds sizeofcmds nsects sect4-name sect4-flags)` of the Mach-O object of the bundle.
func xaBeLeafStcMachoShape(leafP any) any {
	o := xaObjMachoEmit(xaBeLeafStcBundle(leafP))
	return []any{
		xaDwoRd(o, 16, 4),
		xaDwoRd(o, 20, 4),
		xaDwoRd(o, 96, 4),
		func() any { if alTruthy(leafP) { return xaBeLeafGmCstr(alSub(o, 344, 360), 0, 16) }; return "" }(),
		func() any { if alTruthy(leafP) { return xaDwoRd(o, 408, 4) }; return 0 }(),
	}
}

// The `__ALIEN,__leaf` bytes of the leaf bundle's Mach-O object (section offset 392, size 384).
func xaBeLeafStcMachoPayload() any {
	o := xaObjMachoEmit(xaBeLeafStcBundle(true))
	return alSub(o, xaDwoRd(o, 392, 4), alWrap((xaDwoRd(o, 392, 4) + xaDwoRd(o, 384, 8))))
}

// Full validator replay of function fname of the AIR-L module text in file path for C parameters cps and C return
// cret: `(unified replay-exact unpriv-verified one-return attrs-delta tier-tags)`; every flag nil when the unified
// pipeline declines.
// !caps: (!fs-ro)
func xaBeLeafStReplayFile(path any, fname any, cps any, cret any) any {
	f := xaBeLeafStFn(readFile(path), fname)
	u := xaBeLeafUnify(f, cps, cret)
	if (u == nil) {
		return []any{nil, nil, nil, nil, nil, nil}
	} else {
		return []any{
			true,
			xaBeLeafUbVerifyFn(f, nth(1, u), cps, cret, nth(2, u)),
			xaBeLeafUbVerifyAirP(nth(1, u), true),
			(xaListLen(xaAirFnRets(nth(1, u))) == 1),
			xaBeLeafUbAttrsDeltaP(nth(0, u), nth(1, u)),
			xaBeLeafUbTagList(xaAirFnParams(f), nth(3, u)),
		}
	}
}

// `-O2` AIR-L of the untyped `(def f64-add-raw (a b) (f64+ a b))` (Test #15a, Opus R7-1c): header loads straight on the
// parameters, the payload read of a between the two checks, and one shared cold `rt_b_f64_add` arm feeding the join.
func xaBeLeafFxF64addraw() any {
	return xaBeLeafFxMod(
		[]any{
			"  (func f64-add-raw ((a val) (b val)) -> (val)",
			"    (attrs (effects read write alloc move hp trap div) loop-opt)",
			"    (block entry ((a val) (b val))",
			"      (= (l_0 i64) (l.val.bits a))",
			"      (= (l_1 i64) (l.and l_0 (i 7)))",
			"      (= (l_2 b1) (l.eq l_1 (i 5)))",
			"      (br l_2 lb_2 lb_0))",
			"    (block lb_2 ()",
			"      (= (l_3 i64) (l.load (type i64) a (i -5)))",
			"      (= (l_4 i64) (l.and l_3 (i 248)))",
			"      (= (l_5 b1) (l.eq l_4 (i 216)))",
			"      (br l_5 lb_3 lb_0))",
			"    (block lb_3 ()",
			"      (= (l_6 f64) (l.load (type f64) a (i 3)))",
			"      (= (l_7 i64) (l.val.bits b))",
			"      (= (l_8 i64) (l.and l_7 (i 7)))",
			"      (= (l_9 b1) (l.eq l_8 (i 5)))",
			"      (br l_9 lb_4 lb_0))",
			"    (block lb_4 ()",
			"      (= (l_10 i64) (l.load (type i64) b (i -5)))",
			"      (= (l_11 i64) (l.and l_10 (i 248)))",
			"      (= (l_12 b1) (l.eq l_11 (i 216)))",
			"      (br l_12 lb_5 lb_0))",
			"    (block lb_5 ()",
			"      (= (l_13 f64) (l.load (type f64) b (i 3)))",
			"      (= (l_14 f64) (l.fadd l_6 l_13))",
			"      (= (l_15 ptr) (l.alloc (i 16) (i 4312)))",
			"      (l.store (type f64) l_15 (i 8) l_14)",
			"      (= (l_16 val) (l.tag l_15 (i 5)))",
			"      (jump lb_1 l_16))",
			"    (block lb_0 ()",
			"      (attrs cold)",
			"      (= (l_17 val) (call.rt (sym rt_b_f64_add) a b))",
			"      (jump lb_1 l_17))",
			"    (block lb_1 ((r0 val))",
			"      (ret r0)))",
		},
	)
}

// Unified result of the untyped f64 add for C `((a f64) (b f64)) -> f64`.
func xaBeLeafStcAddraw() any {
	return xaBeLeafUnify(
		xaBeLeafStFn(xaBeLeafFxF64addraw(), "f64-add-raw"),
		[]any{alCons("a", "f64"), alCons("b", "f64")},
		"f64",
	)
}

func xaBeLeafStcReplayCases() any {
	u := xaBeLeafStcAddraw()
	return []any{
		[]any{"f64-add-raw-untyped-unified", (!(u == nil)), true},
		[]any{
			"f64-add-raw-untyped-raw-carriers",
			func() any { if (u == nil) { return nil }; return xaBeLeafUbTagList(xaAirFnParams(xaBeLeafStFn(xaBeLeafFxF64addraw(), "f64-add-raw")), nth(3, u)) }(),
			[]any{"raw-f64", "raw-f64"},
		},
		[]any{
			"f64-add-raw-untyped-script",
			func() any { if (u == nil) { return nil }; return xaBeLeafStRules(nth(2, u)) }(),
			[]any{"r0", "r11f", "r6", "r6final"},
		},
		[]any{
			"f64-add-raw-untyped-no-cold-call",
			func() any { if (u == nil) { return true }; return xaBeLeafStHasOpP(nth(1, u), "call.rt", nil) }(),
			nil,
		},
		[]any{
			"f64-add-raw-untyped-box-gone",
			func() any { if (u == nil) { return true }; return xaBeLeafStHasOpP(nth(1, u), "l.alloc", nil) }(),
			nil,
		},
		[]any{
			"f64-add-raw-untyped-one-ret",
			func() any { if (u == nil) { return 0 }; return xaListLen(xaAirFnRets(nth(1, u))) }(),
			1,
		},
	}
}

// A raw-word AArch64 Apple bundle carrying an empty Section 6.3 payload (zero records), so the gate's Mach-O checks run.
func xaBeLeafStcHb(words any, data any, locals any, globals any) any {
	return xaBeLeafGmSet(
		xaObjMkBundle(
			"aarch64",
			"darwin",
			"macho64",
			true,
			"",
			0,
			0,
			xaBeLeafStcA64Words(words),
			xaDwcBytes(data),
			0,
			nil,
			nil,
			locals,
			globals,
			nil,
		),
		xaBeLeafGmEncode(nil),
		nil,
	)
}

// An IR-built AArch64 Apple bundle (the compiler's own object collector) carrying an empty Section 6.3 payload.
func xaBeLeafStcIr(code any, data any, globals any) any {
	return xaBeLeafGmSet(
		xaBeA64EmitObjBundle(code, data, 0, globals, nil, xaTgtLookup("aarch64-apple-darwin"), nil),
		xaBeLeafGmEncode(nil),
		nil,
	)
}

// The hand-built bundle of kind: "ws4" (the tests/multi_target/ws4_macho_test.aln subsections shape: roots 0, 16, 20,
// one BRANCH26 at 4 against _fn_helper, N_ALT_ENTRY on L_intra and d_off8), "backspan" (a backward b.eq from 12 to 0
// merges the candidate at 8), "globalonly" (a global _g at 16 merged by a fallthrough span and reached by a bl from
// another atom: the BRANCH26 names _g), "pageoff1" (an 8-byte load at addend 16 and an ldrb at addend 1 against one data
// label), "xid-a" / "xid-b" (one load of data + 8 through the label at 8, or through the label at 0 with addend 8),
// "xpart-a" / "xpart-b" (a local T reached by a bl; the second build adds an unreferenced local behind a ret, a new
// root that moves T to another atom).
func xaBeLeafStcHbKind(kind any) any {
	nop := 3573751839
	ret := 3596551104
	d8 := []any{0, 0, 0, 0, 0, 0, 0, 0}
	if alEqual(kind, "ws4") {
		return xaBeLeafStcHb(
			[]any{1409286208, 2483027971, ret, 0, ret, ret},
			[]any{0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
			[]any{
				xaObjMkSym("L_intra", alSym("text"), 8, 0, alSym("func")),
				xaObjMkSym("d_off8", alSym("data"), 8, 8, alSym("obj")),
			},
			[]any{
				xaObjMkSym("fn_live", alSym("text"), 0, 16, alSym("func")),
				xaObjMkSym("fn_helper", alSym("text"), 16, 4, alSym("func")),
				xaObjMkSym("fn_dead", alSym("text"), 20, 4, alSym("func")),
			},
		)
	} else if alEqual(kind, "backspan") {
		return xaBeLeafStcHb(
			[]any{nop, ret, nop, 1426063264, ret, ret},
			d8,
			[]any{xaObjMkSym("L_mid", alSym("text"), 8, 0, alSym("func"))},
			[]any{
				xaObjMkSym("fn_a", alSym("text"), 0, 16, alSym("func")),
				xaObjMkSym("fn_b", alSym("text"), 20, 4, alSym("func")),
			},
		)
	} else if alEqual(kind, "globalonly") {
		return xaBeLeafStcHb(
			[]any{2483027972, ret, nop, nop, nop, ret},
			d8,
			nil,
			[]any{
				xaObjMkSym("fn_main", alSym("text"), 0, 8, alSym("func")),
				xaObjMkSym("fn_c", alSym("text"), 8, 8, alSym("func")),
				xaObjMkSym("g", alSym("text"), 16, 8, alSym("func")),
			},
		)
	} else if alEqual(kind, "pageoff1") {
		return xaBeLeafStcIr(
			[]any{
				[]any{alSym("lbl"), "pf_main"},
				[]any{alSym("adrp-ldr-lbl"), 8, "pf_tbl", 64, 16},
				[]any{alSym("adrp-ldr-lbl"), 9, "pf_tbl", 8, 1},
				[]any{alSym("ret")},
			},
			[]any{
				[]any{alSym("lbl"), "pf_tbl"},
				[]any{alSym("u64"), 1},
				[]any{alSym("u64"), 2},
				[]any{alSym("u64"), 3},
			},
			[]any{"pf_main"},
		)
	} else if (alEqual(kind, "xid-a") || alEqual(kind, "xid-b")) {
		return xaBeLeafStcIr(
			[]any{
				[]any{alSym("lbl"), "xi_f"},
				func() any { if alEqual(kind, "xid-a") { return []any{alSym("adrp-ldr-lbl"), 8, "xi_b", 64, 0} }; return []any{alSym("adrp-ldr-lbl"), 8, "xi_a", 64, 8} }(),
				[]any{alSym("ret")},
			},
			[]any{
				[]any{alSym("lbl"), "xi_a"},
				[]any{alSym("u64"), 1},
				[]any{alSym("lbl"), "xi_b"},
				[]any{alSym("u64"), 2},
			},
			[]any{"xi_f"},
		)
	} else if (alEqual(kind, "xpart-a") || alEqual(kind, "xpart-b")) {
		return xaBeLeafStcHb(
			[]any{2483027973, ret, nop, ret, nop, nop, ret},
			d8,
			func() any {
				if alEqual(kind, "xpart-a") {
					return []any{xaObjMkSym("xp_t", alSym("text"), 20, 0, alSym("func"))}
				} else {
					return []any{
						xaObjMkSym("xp_u", alSym("text"), 16, 0, alSym("func")),
						xaObjMkSym("xp_t", alSym("text"), 20, 0, alSym("func")),
					}
				}
			}(),
			[]any{
				xaObjMkSym("xp_main", alSym("text"), 0, 8, alSym("func")),
				xaObjMkSym("xp_r", alSym("text"), 8, 8, alSym("func")),
			},
		)
	} else {
		panic(alCat("xa-be-leaf-stc-hb-kind: unknown kind ", kind))
	}
}

// Gate self-test entry: write the bundle of kind as the Mach-O object path, its ELF twin `<path>.twin.o` and its bundle
// symbol manifest `<path>.manifest` (the three gate inputs of an Apple build). Returns t.
// !caps: (!fs)
func xaBeLeafStWriteBundle(kind any, path any) any {
	b := xaBeLeafStcHbKind(kind)
	writeFile(path, xaObjMachoEmit(b))
	writeFile(alCat(path, ".twin.o"), xaObjElfEmit(b))
	writeFile(alCat(path, ".manifest"), xaObjLeafManifest(b))
	return true
}

// The synthetic `fn-pre` of op (`"l.sdiv"` or `"l.srem"`): the `xa-word-u64-unbox-op` diamond on each parameter, then
// `(br (l.ne wb 0) ok z)` with a cold pre-effect `(trap (sym div0))`, the division, and the C `-> u64` box.
func xaBeLeafFxSdivu(op any) any {
	return xaBeLeafFxMod(
		[]any{
			"  (func sdiv-u ((a val) (b val)) -> (val)",
			"    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
			"    (block entry ((a val) (b val)) (= (l_0 i64) (l.val.bits a)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
			"      (br mgk1 orok_3 orn_1))",
			"    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
			"    (block ortr_4 () (attrs cold) (trap (sym type)))",
			"    (block orok_3 () (= (l_4 i64) (l.val.bits b)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
			"    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
			"    (block ortr_9 () (attrs cold) (trap (sym type)))",
			"    (block orok_8 () (= (l_11 b1) (l.eq l_1 (i 0))) (br l_11 lb_0 lb_1))",
			"    (block lb_0 () (= (l_12 i64) (l.sar l_0 (i 3))) (jump lb_2 l_12))",
			"    (block lb_1 () (attrs cold) (= (l_13 i64) (call.rt (sym rt_w1d_val_to_low_u64) a)) (jump lb_2 l_13))",
			"    (block lb_2 ((l_8 i64)) (= (l_15 i64) (l.val.bits b)) (= (l_16 i64) (l.and l_15 (i 7))) (= (l_17 b1) (l.eq l_16 (i 0)))",
			"      (br l_17 lb_3 lb_4))",
			"    (block lb_3 () (= (l_18 i64) (l.sar l_15 (i 3))) (jump lb_5 l_18))",
			"    (block lb_4 () (attrs cold) (= (l_19 i64) (call.rt (sym rt_w1d_val_to_low_u64) b)) (jump lb_5 l_19))",
			"    (block lb_5 ((l_14 i64)) (= (nz1 b1) (l.ne l_14 (i 0))) (br nz1 ok_6 z_7))",
			"    (block z_7 () (attrs cold) (trap (sym div0)))",
			alCat("    (block ok_6 () (= (q_8 i64) (", op, " l_8 l_14)) (= (r16 val) (call.rt (sym rt_w1d_u64_to_val) q_8)) (ret r16)))"),
		},
	)
}

// Test #9 full-replay cases: both ops unify through the whole replay (two R11 transactions, the witnessed division,
// R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV and
// AArch64 (Win64 declines its Tier-2 outcome until the live RtlVirtualUnwind gate).
func xaBeLeafStcT9Cases() any {
	uu := []any{alCons("a", "u64"), alCons("b", "u64")}
	d := xaBeLeafFxSdivu("l.sdiv")
	r := xaBeLeafFxSdivu("l.srem")
	ud := xaBeLeafStUnify(d, uu, "u64")
	ur := xaBeLeafStUnify(r, uu, "u64")
	return []any{
		[]any{
			"t9-sdiv-full-replay",
			xaBeLeafStSum(ud),
			[]any{[]any{"raw-u64-mod", "raw-u64-mod"}, []any{"i64"}, 1},
		},
		[]any{
			"t9-srem-full-replay",
			xaBeLeafStSum(ur),
			[]any{[]any{"raw-u64-mod", "raw-u64-mod"}, []any{"i64"}, 1},
		},
		[]any{
			"t9-sdiv-script",
			func() any { if (ud == nil) { return nil }; return xaBeLeafStRules(nth(2, ud)) }(),
			[]any{"r11u", "r11u", "r5", "r8", "r6", "r6final", "r9"},
		},
		[]any{
			"t9-sdiv-witnessed-nz",
			alAnd(ud, func() any { return xaBeLeafStHasOpP(nth(1, ud), "l.sdiv", "nz") }),
			true,
		},
		[]any{
			"t9-srem-witnessed-nz",
			alAnd(ur, func() any { return xaBeLeafStHasOpP(nth(1, ur), "l.srem", "nz") }),
			true,
		},
		[]any{
			"t9-sdiv-w2-witness-no-sar",
			func() any { if (ud == nil) { return nil }; return nth(4, ud) }(),
			[]any{[]any{"q_8", alSym("w2")}},
		},
		[]any{
			"t9-sdiv-box-collapsed",
			alAnd(ud, func() any { return xaBeLeafStHasOpP(nth(1, ud), "call.rt", nil) }),
			nil,
		},
		[]any{"t9-sdiv-x64-sysv-tier2", xaBeLeafStX64Tier(d, uu, "u64", nil), 2},
		[]any{"t9-srem-x64-sysv-tier2", xaBeLeafStX64Tier(r, uu, "u64", nil), 2},
		[]any{"t9-sdiv-a64-tier2", xaBeLeafStA64Tier(d, uu, "u64"), 2},
		[]any{"t9-srem-a64-tier2", xaBeLeafStA64Tier(r, uu, "u64"), 2},
	}
}

// Live Test #9 object for leaf_cabi_c.aln: the x86-64 SysV (isa "x86-64") or AArch64 (isa "aarch64") fast bodies
// `xa_lf_fast_sdivu` / `xa_lf_fast_sremu` of the full-replay fixtures, as selected and checked by the real leaf drivers,
// each followed by a stand-in `xa_lf_slow_*` returning 0xdeadbeef (the bailout target), written as an ELF object at
// path. Returns t, or nil when either export declines.
// !caps: (!fs)
func xaBeLeafStWriteT9(isa any, path any) any {
	cd := xaBeLeafStcT9Fast(isa, "sdivu", "l.sdiv")
	cr := xaBeLeafStcT9Fast(isa, "sremu", "l.srem")
	if ((cd == nil) || (cr == nil)) {
		return nil
	} else {
		b := func() any {
			if alEqual(isa, "x86-64") {
				return xaEmitX64ObjBundle(
					xaAppendFast(cd, cr),
					nil,
					0,
					[]any{"xa_lf_fast_sdivu", "xa_lf_fast_sremu"},
					nil,
					nil,
				)
			} else {
				return xaBeA64EmitObjBundle(
					xaAppendFast(cd, cr),
					nil,
					0,
					[]any{"xa_lf_fast_sdivu", "xa_lf_fast_sremu"},
					nil,
					xaTgtLookup("aarch64-linux"),
					nil,
				)
			}
		}()
		writeFile(path, xaObjElfEmit(b))
		return true
	}
}

func xaBeLeafStcT9Fast(isa any, cSym any, op any) any {
	f := xaBeLeafStFn(xaBeLeafFxSdivu(op), "")
	d := xaFfiMkExport(cSym, "sdiv-u", []any{alCons("a", "u64"), alCons("b", "u64")}, "u64")
	idx := alPut(map[any]any{}, "f", []any{f})
	cl := func() any { if alEqual(isa, "x86-64") { return xaBeX64LeafUTry(d, "f", idx, xaTgtLookup("x86-64-linux")) }; return xaBeA64LeafUTry(d, "f", idx) }()
	if ((cl == nil) || (!(alVecRef(cl, 3) == 2))) {
		return nil
	} else if alEqual(isa, "x86-64") {
		return xaAppendFast(
			alVecRef(cl, 1),
			[]any{[]any{0, xaBeLeafSlowLbl(cSym)}, []any{4, 0, 3735928559}, []any{21}},
		)
	} else {
		return xaAppendFast(
			alVecRef(cl, 1),
			[]any{
				[]any{alSym("lbl"), xaBeLeafSlowLbl(cSym)},
				[]any{alSym("movz"), 0, 48879, 0},
				[]any{alSym("movk"), 0, 57005, 1},
				[]any{alSym("ret")},
			},
		)
	}
}

// `u64-inc` from the `-O2` dump of its kernel source; sym replaces the R4 cold arm's runtime routine.
func xaBeLeafFxU64inc(sym any) any {
	return xaBeLeafFxMod(
		[]any{
			"  (func u64-inc ((p val)) -> (val)",
			"    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
			"    (block entry ((p val))",
			"      (= (l_0 i64) (l.val.bits p))",
			"      (= (l_1 i64) (l.and l_0 (i 7)))",
			"      (= (mgk1 b1) (l.eq l_1 (i 0)))",
			"      (br mgk1 body_0 orn_1))",
			"    (block orn_1 ()",
			"      (= (mgk3 b1) (l.eq l_1 (i 6)))",
			"      (br mgk3 body_0 ortr_4))",
			"    (block ortr_4 ()",
			"      (attrs cold)",
			"      (trap (sym type)))",
			"    (block body_0 ()",
			"      (= (v6 val) (h.const (i 0)) (facts fix))",
			"      (= (sbm7 i64) (l.tc.load (type i64) (sym sandbox)))",
			"      (= (sbc8 b1) (l.eq sbm7 (i 2)))",
			"      (br sbc8 ffcl_5 sbo_7))",
			"    (block sbo_7 ()",
			"      (= (fpf11 b1) (l.eq l_1 (i 0)))",
			"      (br fpf11 ffp_8 ffcl_5))",
			"    (block ffp_8 ()",
			"      (= (fpp12 b1) (l.gt l_0 (i 0)))",
			"      (br fpp12 ffo_9 ffcl_5))",
			"    (block ffo_9 ()",
			"      (= (ffb18 i64) (l.shr l_0 (i 3)))",
			"      (= (ffp19 ptr) (l.i64.to.ptr ffb18) (cap ffi))",
			"      (= (ffv21 i64) (l.load (type i64) ffp19 (i 0)))",
			"      (= (ffh22 i64) (l.shl ffv21 (i 3)))",
			"      (= (ffk23 i64) (l.sar ffh22 (i 3)))",
			"      (= (ffq24 b1) (l.eq ffk23 ffv21))",
			"      (br ffq24 ffok_12 ffcl_5))",
			"    (block ffok_12 ()",
			"      (= (ffx25 val) (l.fix.word ffh22) (attr tag0 t))",
			"      (jump ffjn_6 ffx25))",
			"    (block ffcl_5 ()",
			"      (attrs cold)",
			"      (= (ffc26 val) (call.rt (sym rt_ffi_read_i64) p v6) (cap ffi))",
			"      (jump ffjn_6 ffc26))",
			"    (block ffjn_6 ((ffr_27 val))",
			"      (= (l_5 i64) (l.val.bits ffr_27))",
			"      (= (l_6 i64) (l.and l_5 (i 7)))",
			"      (= (l_7 b1) (l.eq l_6 (i 0)))",
			"      (br l_7 lb_0 lb_1))",
			"    (block lb_0 ()",
			"      (= (l_8 i64) (l.sar l_5 (i 3)))",
			"      (jump lb_2 l_8))",
			"    (block lb_1 ()",
			"      (attrs cold)",
			alCat("      (= (l_9 i64) (call.rt (sym ", sym, ") ffr_27))"),
			"      (jump lb_2 l_9))",
			"    (block lb_2 ((l_4 i64))",
			"      (= (l_10 i64) (l.add l_4 (i 1)))",
			"      (= (r29 val) (call.rt (sym rt_w1d_u64_to_val) l_10))",
			"      (ret r29)))",
		},
	)
}

func xaBeLeafStcT15bCases() any {
	cp := []any{alCons("p", "c-ptr")}
	src := xaBeLeafFxU64inc("rt_w1d_val_to_low_u64")
	u := xaBeLeafStUnify(src, cp, "u64")
	return []any{
		[]any{
			"t15b-u64inc-full-replay",
			xaBeLeafStSum(u),
			[]any{[]any{"tagged-56-ptr"}, []any{"i64"}, 1},
		},
		[]any{
			"t15b-u64inc-r3-consumes-r4",
			func() any { if (u == nil) { return nil }; return xaBeLeafStRules(nth(2, u)) }(),
			[]any{"r0", "r2", "r1", "r1", "r5", "r10", "r10", "r10", "r8", "r3", "r10", "r6", "r6final"},
		},
		[]any{
			"t15b-u64inc-no-val-reads",
			alAnd(
				u,
				func() any {
					return ((!(alTruthy(xaBeLeafStHasOpP(nth(1, u), "call.rt", nil)))) &&
						(!(alTruthy(xaBeLeafStHasOpP(nth(1, u), "l.val.bits", nil)))))
				},
			),
			nil,
		},
		[]any{"t15b-u64inc-x64-tier2", xaBeLeafStX64Tier(src, cp, "u64", nil), 2},
		[]any{"t15b-u64inc-a64-tier2", xaBeLeafStA64Tier(src, cp, "u64"), 2},
		[]any{
			"t15b-u64inc-other-cold-routine-declines",
			xaBeLeafStUnify(xaBeLeafFxU64inc("rt_w1d_val_to_u64"), cp, "u64"),
			nil,
		},
		[]any{
			"t15b-u64inc-u64-box-under-c-i64-return-declines",
			xaBeLeafStSum(xaBeLeafStUnify(src, cp, "i64")),
			alSym("decline"),
		},
	}
}

// Harness-only object CLI of the Test #12 two-export Apple negative control (Sol R9-1, Sol R2-M4): exactly the hosted object
// CLI (`--call xa-be-leaf-st-obj-cli-short-catch -- <object CLI flags>`, twin and manifest modes included) with the
// AArch64 `--lib` general trampoline's catch-depth check left as the short `(bcond "cs" "rt_err_catch_depth")`, so the
// Mach-O object, its ELF twin, its manifest and its metadata are all re-emitted from that branch. No CLI flag sets it.
// !caps: (!io !fs !exec !try !jit)
func xaBeLeafStObjCliShortCatch() any {
	return xaCompileAirObjCliOpts(alPut(xaObjCliParse(xaObjCliAfterDd(sysArgv()), xaObjCliHostedDefaults()), "leaf-test-short-catch", true))
}

// Part C self-test entry: "OK <n>" or raises.
func xaBeLeafPartcSelftest() any {
	return alCat("OK ", alStr(xaBeLeafStLoop(
		"xa-be-leaf-partc-selftest",
		xaAppendFast(
			xaBeLeafStcXmmCases(),
			xaAppendFast(
				xaBeLeafStcMetaCases(),
				xaAppendFast(
					xaBeLeafStcReplayCases(),
					xaAppendFast(xaBeLeafStcT9Cases(), xaBeLeafStcT15bCases()),
				),
			),
		),
		0,
	)))
}

