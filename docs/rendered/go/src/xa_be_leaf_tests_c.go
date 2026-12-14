// [Alien pure view (go) | 80 fns, 0 structs | 6 effectful]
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
// R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV,
// AArch64 and, through the full leaf driver, Win64 with the `--win64-leaf-tier2` opt-in (declining without it).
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
		[]any{
			"t9-sdiv-x64-win64-driver-tier2",
			xaBeLeafStcDrvTier(d, "sdivu", uu, "u64", "win64-t2"),
			2,
		},
		[]any{
			"t9-srem-x64-win64-driver-tier2",
			xaBeLeafStcDrvTier(r, "sremu", uu, "u64", "win64-t2"),
			2,
		},
		[]any{
			"t9-sdiv-x64-sysv-driver-tier2",
			xaBeLeafStcDrvTier(d, "sdivu", uu, "u64", "x86-64-linux"),
			2,
		},
		[]any{
			"win64-driver-add1-tier2",
			xaBeLeafStcDrvTier(xaBeLeafFxAdd1(), "add1", []any{alCons("x", "i64")}, "i64", "win64-t2"),
			2,
		},
		[]any{
			"win64-driver-write-i32-tier2",
			xaBeLeafStcDrvTier(
				xaBeLeafFxWritei32(),
				"wri32",
				[]any{alCons("p", "c-ptr"), alCons("v", "i64")},
				"i64",
				"win64-t2",
			),
			2,
		},
		[]any{
			"t9-sdiv-x64-win64-default-declines",
			xaBeLeafStcDrvTier(d, "sdivu", uu, "u64", "x86-64-pc-windows-msvc"),
			0,
		},
		[]any{
			"win64-default-add1-declines",
			xaBeLeafStcDrvTier(
				xaBeLeafFxAdd1(),
				"add1",
				[]any{alCons("x", "i64")},
				"i64",
				"x86-64-pc-windows-msvc",
			),
			0,
		},
		[]any{
			"win64-driver-read-u8-tier1",
			xaBeLeafStcDrvTier(
				xaBeLeafFxReadu8(),
				"rdu8",
				[]any{alCons("p", "c-ptr")},
				"i64",
				"x86-64-pc-windows-msvc",
			),
			1,
		},
		[]any{
			"win64-t2-read-u8-tier1",
			xaBeLeafStcDrvTier(xaBeLeafFxReadu8(), "rdu8", []any{alCons("p", "c-ptr")}, "i64", "win64-t2"),
			1,
		},
		[]any{
			"win64-arg-regs-int-f64-int-f64",
			xaBeX64LeafArgRegs(
				[]any{alCons("x", "i64"), alCons("a", "f64"), alCons("y", "i64"), alCons("b", "f64")},
				true,
				0,
				0,
				0,
				nil,
			),
			[]any{
				alCons(alSym("g"), 1),
				alCons(alSym("f"), 1),
				alCons(alSym("g"), 8),
				alCons(alSym("f"), 3),
			},
		},
		[]any{
			"win64-arg-regs-f64-f64-f64-int",
			xaBeX64LeafArgRegs(
				[]any{alCons("a", "f64"), alCons("b", "f64"), alCons("c", "f64"), alCons("x", "i64")},
				true,
				0,
				0,
				0,
				nil,
			),
			[]any{
				alCons(alSym("f"), 0),
				alCons(alSym("f"), 1),
				alCons(alSym("f"), 2),
				alCons(alSym("g"), 9),
			},
		},
		[]any{
			"sysv-arg-regs-int-f64-int-f64",
			xaBeX64LeafArgRegs(
				[]any{alCons("x", "i64"), alCons("a", "f64"), alCons("y", "i64"), alCons("b", "f64")},
				nil,
				0,
				0,
				0,
				nil,
			),
			[]any{
				alCons(alSym("g"), 7),
				alCons(alSym("f"), 0),
				alCons(alSym("g"), 6),
				alCons(alSym("f"), 1),
			},
		},
	}
}

// Tier the full x86-64 leaf driver `xa-be-x64-leaf-u-try` selects for fixture src exported as c-sym with C params cps
// and return cret on target tgt (`"win64-t2"`: Win64 with the opt-in marker): 1 or 2, or 0 for the general trampoline.
func xaBeLeafStcDrvTier(src any, cSym any, cps any, cret any, tgt any) any {
	f := xaBeLeafStFn(src, "")
	d := xaFfiMkExport(cSym, alStr(xaAirFnName(f)), cps, cret)
	td0 := xaTgtLookup(func() any { if alEqual(tgt, "win64-t2") { return "x86-64-pc-windows-msvc" }; return tgt }())
	cl := xaBeX64LeafUTry(
		d,
		"f",
		alPut(map[any]any{}, "f", []any{f}),
		func() any { if alEqual(tgt, "win64-t2") { return xaTgtWithWin64LeafTier2(td0) }; return td0 }(),
	)
	if (cl == nil) {
		return 0
	} else {
		return alVecRef(cl, 3)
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

// Build fn-map from parsed AIR module text src and run `xa-be-leaf-unify-mod` on function rname.
func xaBeLeafStcModUnify(src any, rname any, cps any, cret any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		panic(alCat("xa-be-leaf-stc-mod-unify: parse failed: ", alStr(alTail(pr))))
	} else {
		fm := xaBeLeafStcFm(xaAirModFuncs(alTail(pr)), map[any]any{})
		return xaBeLeafUnifyMod(alGet(fm, rname), fm, cps, cret)
	}
}

func xaBeLeafStcFm(fs any, m any) any {
	if (fs == nil) {
		return m
	} else {
		return xaBeLeafStcFm(alTail(fs), alPut(m, alStr(xaAirFnName(alHead(fs))), alHead(fs)))
	}
}

// Run `xa-be-leaf-splice-helpers` on function rname of AIR module text src.
func xaBeLeafStcModSplice(src any, rname any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		panic(alCat("xa-be-leaf-stc-mod-splice: parse failed: ", alStr(alTail(pr))))
	} else {
		fm := xaBeLeafStcFm(xaAirModFuncs(alTail(pr)), map[any]any{})
		return xaBeLeafSpliceHelpers(alGet(fm, rname), fm)
	}
}

// Fixture for R2z: `(l.zext i64 (cmp (l.tc.load i64 sandbox) k))`.
func xaBeLeafFxR2z(cmp any, k any) any {
	return alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read))", " (block entry ((x val)) (= (sb i64) (l.tc.load (type i64) (sym sandbox)))", " (= (c b1) (", cmp, " sb (i ", alStr(k), "))) (= (z i64) (l.zext (type i64) c))", " (= (w i64) (l.val.bits x)) (= (sh i64) (l.shl z (i 3))) (= (s i64) (l.add w sh))", " (= (r val) (l.fix.word s)) (ret r))))")
}

// Fixture for R5u + Granlund-Montgomery constant-divisor `u64-rem` (m = 5165088340638674453 for d = 100).
func xaBeLeafFxGm(m any) any {
	return alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (t1 i64) (l.umulh u (i ", alStr(m), "))) (= (t2 i64) (l.sub u t1))", " (= (t3 i64) (l.shr t2 (i 1))) (= (t4 i64) (l.add t1 t3)) (= (q i64) (l.shr t4 (i 6)))", " (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub u qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))")
}

// Fixture for R5u bounded-dividend GM remainder `x - umulh(x, m) * 100` with `x = u & mask` (mask nil: unmasked `u`),
// the fixup-free shape `xa-air-opt-kd-div-rw` emits when the dividend bound admits magic m.
func xaBeLeafFxGmb(mask any, m any) any {
	return alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) ", func() any { if (mask == nil) { return "(l.add u (i 0))" }; return alCat("(l.and u (i ", alStr(mask), "))") }(), ")", " (= (q i64) (l.umulh um (i ", alStr(m), "))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub um qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))")
}

// Fixture for R5u chained bounded GM remainders `(x & 65535) % d1 % 100` where the inner `q * d1` is the
// strength-reduced `p1` form over `s1 = q1 << 8` with inner magic `m1` (d1 = 257: `(l.add s1 q1)`; d1 = 255:
// `(l.sub s1 q1)`), as `xa-air-opt-kd-div-rw` + SR emit.
func xaBeLeafFxGmc(p1 any, m1 any) any {
	return xaBeLeafFxGmcT(p1, m1, "i64")
}

// `xa-be-leaf-fx-gmc` with destination type `sty` for `s1 = q1 << 8` (a narrow type wraps the product).
func xaBeLeafFxGmcT(p1 any, m1 any, sty any) any {
	return alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) (l.and u (i 65535))) (= (q1 i64) (l.umulh um (i ", alStr(m1), ")))", " (= (s1 ", sty, ") (l.shl q1 (i 8))) (= (p1 i64) ", p1, ") (= (r1 i64) (l.sub um p1))", " (= (q i64) (l.umulh r1 (i 184467440737095517))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub r1 qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))")
}

// Fixture for R5u with variable-count `l.shl (i 1) k` bounded by `k <= lim`.
func xaBeLeafFxVsh(lim any) any {
	return alCat("(air-module m (func f ((k val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((k val)) (= (w i64) (l.val.bits k)) (= (u i64) (l.sar w (i 3)))", " (= (ok b1) (l.ule u (i ", alStr(lim), "))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (s i64) (l.shl (i 1) u)) (= (rv val) (call.rt (sym rt_w1d_u64_to_val) s)) (ret rv))))")
}

// Fixture for R7b (`-> bool` join of `l.select` of `h.const t`/`nil`) and `R11bj` (two `bool` params compared via `eq`).
func xaBeLeafFxR7bJoin() any {
	return alCat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c b1) (l.eq wa wb)) (= (ct val) (h.const t)) (= (cn val) (h.const nil))", " (= (sel val) (l.select c ct cn)) (jump j sel)) (block j ((r val)) (ret r))))")
}

func xaBeLeafFxR7bEq() any {
	return alCat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c1 b1) (l.eq wa (i 0))) (= (c2 b1) (l.eq wb (i 0))) (= (ct val) (h.const t)) (= (cn val) (h.const nil))", " (= (s1 val) (l.select c1 cn ct)) (= (s2 val) (l.select c2 cn ct)) (jump j s1 s2))", " (block j ((b1 val) (b2 val)) (= (w1 i64) (l.val.bits b1)) (= (w2 i64) (l.val.bits b2))", " (= (eqb b1) (l.eq w1 w2)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))", " (= (rv val) (l.select eqb k1 k0)) (ret rv))))")
}

func xaBeLeafFxR11bj() any {
	return alCat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c b1) (l.eq wa wb)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))", " (= (rv val) (l.select c k1 k0)) (ret rv))))")
}

// Fixture for R3w (`rt_ffi_write_i64` of `box-rt` on masked or unmasked u64 word, with/without base guard & disp).
func xaBeLeafFxR3w(boxRt any, mask any, guardP any, disp any) any {
	return alCat("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p))", func() any { if alTruthy(guardP) { return " (= (gp b1) (l.gt wp (i 0))) (br gp go bad))" }; return " (jump go))" }(), " (block bad () (= (neg val) (h.const (i -1))) (ret neg))", " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64))", func() any { if alTruthy(mask) { return alCat(" (= (um i64) (l.and u (i ", alStr(mask), "))) (= (bx val) (call.rt (sym ", boxRt, ") um))") }; return alCat(" (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym ", boxRt, ") um))") }(), " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))", " (block ffv () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))", " (= (ffi i64) (l.sar fvw (i 3))) (l.store (type i64) ffp (i ", alStr(disp), ") ffi) (= (vn val) (h.const nil)) (jump ffjn vn))", " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_i64) p vo bx) (cap ffi)) (jump ffjn fc))", " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))")
}

// Fixture for R3w on `rt_ffi_write_u64_be` (unconstrained u64 box).
func xaBeLeafFxR3wU64be() any {
	return alCat("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (gp b1) (l.gt wp (i 0))) (br gp go bad))", " (block bad () (= (neg val) (h.const (i -1))) (ret neg))", " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym rt_w1d_u64_to_val) um))", " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))", " (block ffv () (= (ffq b1) (l.ge fvw (i 0))) (br ffq ffok ffcl))", " (block ffok () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))", " (= (ffi i64) (l.shr fvw (i 3))) (= (bs i64) (l.bswap ffi)) (l.store (type i64) ffp (i 0) bs)", " (= (vn val) (h.const nil)) (jump ffjn vn))", " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_u64_be) p vo bx) (cap ffi)) (jump ffjn fc))", " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))")
}

// B0 / interval / rewrite positive and negative cases.
func xaBeLeafStcW4a2B0Cases() any {
	cp1 := []any{alCons("x", "i64")}
	cu1 := []any{alCons("x", "u64")}
	cp2 := []any{alCons("a", "i64"), alCons("b", "i64")}
	cpu := []any{alCons("p", "c-ptr"), alCons("x", "u64")}
	uR2zNe := xaBeLeafStUnify(xaBeLeafFxR2z("l.ne", 2), cp1, "i64")
	uR2zEq := xaBeLeafStUnify(xaBeLeafFxR2z("l.eq", 2), cp1, "i64")
	uGm := xaBeLeafStUnify(xaBeLeafFxGm(5165088340638674453), cu1, "i64")
	uVsh := xaBeLeafStUnify(xaBeLeafFxVsh(32), []any{alCons("k", "i32")}, "i64")
	uR7j := xaBeLeafStUnify(xaBeLeafFxR7bJoin(), cp2, "bool")
	uR7e := xaBeLeafStUnify(xaBeLeafFxR7bEq(), cp2, "i64")
	u11bj := xaBeLeafStUnify(xaBeLeafFxR11bj(), []any{alCons("a", "bool"), alCons("b", "bool")}, "i64")
	uR3w62 := xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_u64_to_val", 4611686018427387903, true, 0), cpu, "i64")
	uR3wi64 := xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_i64_to_val", nil, true, 0), cpu, "i64")
	uR3wbe := xaBeLeafStUnify(xaBeLeafFxR3wU64be(), cpu, "i64")
	uiv2An := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (c b1) (l.ge i (i 100))) (br c done body))", " (block body () (= (s i64) (l.shl i (i 3))) (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (jump hd i2))", " (block done () (ret n))))"),
		[]any{alCons("n", "tagged-61-signed")},
	)
	lsubAn := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const (i 50))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 0))) (br c done body))", " (block body () (= (w2 i64) (l.sub w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
		[]any{alCons("n", "tagged-61-signed")},
	)
	symAn := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (c b1) (l.le (i 100) i)) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
		[]any{alCons("n", "tagged-61-signed")},
	)
	return []any{
		[]any{
			"w4a2-r2z-ne-tier1",
			(pairp(uR2zNe) && (!(alTruthy(xaBeLeafStHasOpP(nth(1, uR2zNe), "l.tc.load", nil))))),
			true,
		},
		[]any{
			"w4a2-r2z-eq-tier1",
			(pairp(uR2zEq) && (!(alTruthy(xaBeLeafStHasOpP(nth(1, uR2zEq), "l.tc.load", nil))))),
			true,
		},
		[]any{"w4a2-r2z-eq-3-declines", xaBeLeafStUnify(xaBeLeafFxR2z("l.eq", 3), cp1, "i64"), nil},
		[]any{
			"w4a2-r5u-gm-rem-100-tier1",
			xaBeLeafStSum(uGm),
			[]any{[]any{"raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r5u-gm-bad-magic-declines",
			xaBeLeafStUnify(xaBeLeafFxGm(5165088340638674452), cu1, "i64"),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-bounded-1023-tier1",
			xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafFxGmb(1023, 184467440737095517), cu1, "i64")),
			[]any{[]any{"raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r5u-gm-bounded-unmasked-declines",
			xaBeLeafStUnify(xaBeLeafFxGmb(nil, 184467440737095517), cu1, "i64"),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-chained-shl-add-tier1",
			xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafFxGmc("(l.add s1 q1)", 71777214294589696), cu1, "i64")),
			[]any{[]any{"raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r5u-gm-chained-shl-add-commuted-tier1",
			xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafFxGmc("(l.add q1 s1)", 71777214294589696), cu1, "i64")),
			[]any{[]any{"raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r5u-gm-chained-wrong-addend-declines",
			xaBeLeafStUnify(xaBeLeafFxGmc("(l.add s1 um)", 71777214294589696), cu1, "i64"),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-chained-sub-form-declines",
			xaBeLeafStUnify(xaBeLeafFxGmc("(l.sub s1 q1)", 71777214294589696), cu1, "i64"),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-chained-shl-sub-255-tier1",
			xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafFxGmc("(l.sub s1 q1)", 72340172838076674), cu1, "i64")),
			[]any{[]any{"raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r5u-gm-narrow-quotient-shr-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453), "(= (q i64) (l.shr t4", "(= (q i8) (l.shr t4"),
				cu1,
				"i64",
			),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-narrow-umulh-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453), "(= (t1 i64) (l.umulh", "(= (t1 i8) (l.umulh"),
				cu1,
				"i64",
			),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-narrow-t2-sub-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453), "(= (t2 i64) (l.sub", "(= (t2 i32) (l.sub"),
				cu1,
				"i64",
			),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-narrow-t3-shr-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453), "(= (t3 i64) (l.shr", "(= (t3 i32) (l.shr"),
				cu1,
				"i64",
			),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-narrow-t4-add-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453), "(= (t4 i64) (l.add", "(= (t4 i32) (l.add"),
				cu1,
				"i64",
			),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-narrow-qd-mul-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453), "(= (qd i64) (l.mul", "(= (qd i32) (l.mul"),
				cu1,
				"i64",
			),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-chained-narrow-shl-declines",
			xaBeLeafStUnify(xaBeLeafFxGmcT("(l.add s1 q1)", 71777214294589696, "i8"), cu1, "i64"),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-chained-sub-commuted-declines",
			xaBeLeafStUnify(xaBeLeafFxGmc("(l.sub q1 s1)", 72340172838076674), cu1, "i64"),
			nil,
		},
		[]any{
			"w4a2-r5u-gm-bounded-too-wide-declines",
			xaBeLeafStUnify(xaBeLeafFxGmb(4611686018427387903, 184467440737095517), cu1, "i64"),
			nil,
		},
		[]any{"w4a2-r5u-vsh-32-tier1", xaBeLeafStSum(uVsh), []any{[]any{"raw-i32"}, []any{"i64"}, 0}},
		[]any{
			"w4a2-r5u-vsh-64-declines",
			xaBeLeafStUnify(xaBeLeafFxVsh(64), []any{alCons("k", "i32")}, "i64"),
			nil,
		},
		[]any{
			"w4a2-r7b-bool-join-ret-tier1",
			(pairp(uR7j) && (!(alTruthy(xaBeLeafStHasOpP(nth(1, uR7j), "h.const", nil))))),
			true,
		},
		[]any{
			"w4a2-r7b-bool-eq-tier1",
			xaBeLeafStSum(uR7e),
			[]any{[]any{"tagged-61-signed", "tagged-61-signed"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r11bj-two-bool-params-tier1",
			xaBeLeafStSum(u11bj),
			[]any{[]any{"raw-bool", "raw-bool"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r3w-write-i64-62bit-tier1",
			xaBeLeafStSum(uR3w62),
			[]any{[]any{"tagged-56-ptr", "raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r3w-write-i64-unbounded-u64-declines",
			xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_u64_to_val", nil, true, 0), cpu, "i64"),
			nil,
		},
		[]any{
			"w4a2-r3w-write-i64-signed-box-tier1",
			xaBeLeafStSum(uR3wi64),
			[]any{[]any{"tagged-56-ptr", "raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r3w-write-u64be-tier1",
			xaBeLeafStSum(uR3wbe),
			[]any{[]any{"tagged-56-ptr", "raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-r3w-missing-base-guard-declines",
			xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_u64_to_val", 4611686018427387903, nil, 0), cpu, "i64"),
			nil,
		},
		[]any{
			"w4a2-r3w-wrong-disp-declines",
			xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_u64_to_val", 4611686018427387903, true, 8), cpu, "i64"),
			nil,
		},
		[]any{"w4a2-iv-uiv2-step-bounds", xaBeLeafStAv(uiv2An, "body", "i"), []any{0, 99, nil}},
		[]any{"w4a2-iv-lsub-countdown-bounds", xaBeLeafStAv(lsubAn, "body", "x"), []any{8, 400, true}},
		[]any{"w4a2-iv-symmetric-bound", xaBeLeafStAv(symAn, "body", "i"), []any{0, 99, nil}},
	}
}

// Build an 8-level doubling diamond DAG (`w -> a0 (2x) -> a1 (2x) -> ... -> a7 (2x)` = 256 transitive copies) to
// verify O(V+E) upfront size-DP rejection with zero exponential cloning.
func xaBeLeafFxDiamondDag(k any, acc any) any {
	if (k > 7) {
		return alCat("(air-module m (func leaf ((x val)) -> (val) (block e ((x val)) (ret x)))", acc, " (func w ((x val)) -> (val) (block e ((x val)) (= (r val) (call (sym a7) x)) (ret r))))")
	} else {
		nm := alCat("a", alStr(k))
		nxt := func() any { if (k == 0) { return "leaf" }; return alCat("a", alStr(alWrap((k - 1)))) }()
		return xaBeLeafFxDiamondDag(
			alWrap((k + 1)),
			alCat(acc, " (func ", nm, " ((x val)) -> (val) (block e ((x val))", " (= (r1 val) (call (sym ", nxt, ") x)) (= (r2 val) (call (sym ", nxt, ") r1)) (ret r2)))"),
		)
	}
}

// Wave 4A-2 helper-splicer positive and negative cases (Section 3.7 + Test #10).
func xaBeLeafStcW4a2SpCases() any {
	cp1 := []any{alCons("x", "i64")}
	sCt := alCat("(air-module m", " (func b ((x val)) -> (val) (block e ((x val)) (= (w i64) (l.val.bits x)) (= (w2 i64) (l.add w (i 8))) (= (r val) (l.fix.word w2)) (ret r)))", " (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x)))", " (func w ((x val)) -> (val) (block e ((x val)) (= (y val) (call (sym a) x))", "  (= (wy i64) (l.val.bits y)) (= (wy2 i64) (l.add wy (i 16))) (= (r val) (l.fix.word wy2)) (ret r))))")
	s2c := alCat("(air-module m", " (func h ((x val)) -> (val) (block e ((x val)) (jump join x)) (block join ((v val)) (ret v)))", " (func w ((x val)) -> (val) (block e ((x val)) (= (a val) (call (sym h) x)) (= (b val) (call (sym h) a)) (ret b))))")
	sCu := alCat("(air-module m", " (func hf ((x f64)) -> (f64) (block e ((x f64)) (= (y f64) (l.fadd x x)) (ret y)))", " (func w ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block e ((x val)) (= (p f64) (l.load (type f64) x (i 3)))", "  (= (r f64) (call.u (sym hf) p)) (= (b val) (call.rt (sym rt_f64_box) r)) (ret b))))")
	sLp := alCat("(air-module m", " (func lp ((i val) (n val)) -> (val) (attrs (effects div))", "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))", "   (= (c b1) (l.ge wi wn)) (br c done step))", "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))", "  (block done () (ret i)))", " (func w ((n val)) -> (val) (attrs (effects div))", "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))", "  (block bad () (= (z val) (h.const (i 0))) (ret z))", "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))")
	sZr := alCat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok bad))", "  (block ok () (ret x))", "  (block bad () (attrs cold) (= (y val) (call (sym tr) x)) (ret y))))")
	sRec := "(air-module m (func r ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))))"
	sMut := "(air-module m (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x))) (func b ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))))"
	sUnk := "(air-module m (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym missing) x))))"
	sMv := "(air-module m (func h ((x val)) -> (val val) (block e ((x val)) (ret x x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
	sRg := "(air-module m (func h ((x val)) -> (val) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x (attr ret-guard \"i64\")))))"
	sCap := "(air-module m (func h ((x val)) -> (val) (attrs (caps ffi)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
	sEff := "(air-module m (func h ((x val)) -> (val) (attrs (effects write)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
	sPrv := "(air-module m (func h ((x val)) -> (val) (attrs no-tc) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
	sTy := "(air-module m (func h ((x i64)) -> (val) (block e ((x i64)) (= (z val) (h.const (i 0))) (ret z))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
	sAlc := "(air-module m (func h ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (= (p ptr) (l.alloc (i 24) (i 6152))) (= (v val) (l.tag p (i 1))) (ret v))) (func w ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (tailcall (sym h) x))))"
	sTc := "(air-module m (func h ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (= (hp i64) (l.tc.load (type i64) (sym hp))) (= (v val) (l.fix.word hp)) (ret v))) (func w ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (tailcall (sym h) x))))"
	uCt := xaBeLeafStcModUnify(sCt, "w", cp1, "i64")
	u2c := xaBeLeafStcModUnify(s2c, "w", cp1, "i64")
	uCu := xaBeLeafStcModUnify(sCu, "w", []any{alCons("x", "f64")}, "f64")
	uLp := xaBeLeafStcModUnify(sLp, "w", []any{alCons("n", "i32")}, "i64")
	uZr := xaBeLeafStcModUnify(sZr, "w", cp1, "i64")
	spCt := xaBeLeafStcModSplice(sCt, "w")
	spLp := xaBeLeafStcModSplice(sLp, "w")
	lpOrig := xaBeLeafStFn(sLp, "lp")
	wLp := xaBeLeafStFn(sLp, "w")
	wCt := xaBeLeafStFn(sCt, "w")
	return []any{
		[]any{
			"w4a2-sp-call-to-tailcall-tier1",
			xaBeLeafStSum(uCt),
			[]any{[]any{"tagged-61-signed"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-sp-call-to-tailcall-post-code-kept",
			alAnd(pairp(uCt), func() any { return xaBeLeafStHasOpP(nth(1, uCt), "l.add", nil) }),
			true,
		},
		[]any{
			"w4a2-sp-two-calls-and-join-name-tier1",
			xaBeLeafStSum(u2c),
			[]any{[]any{"tagged-61-signed"}, []any{"i64"}, 0},
		},
		[]any{"w4a2-sp-call-u-f64-tier1", xaBeLeafStSum(uCu), []any{[]any{"raw-f64"}, []any{"f64"}, 0}},
		[]any{
			"w4a2-sp-self-loop-entry-tier1",
			xaBeLeafStSum(uLp),
			[]any{[]any{"raw-i32"}, []any{"i64"}, 0},
		},
		[]any{
			"w4a2-sp-zero-ret-pruned-tier2",
			xaBeLeafStSum(uZr),
			[]any{[]any{"tagged-61-signed"}, []any{"i64"}, 1},
		},
		[]any{"w4a2-sp-direct-rec-declines", xaBeLeafStcModSplice(sRec, "w"), nil},
		[]any{"w4a2-sp-mutual-rec-declines", xaBeLeafStcModSplice(sMut, "w"), nil},
		[]any{"w4a2-sp-unknown-callee-declines", xaBeLeafStcModSplice(sUnk, "w"), nil},
		[]any{"w4a2-sp-multi-value-declines", xaBeLeafStcModSplice(sMv, "w"), nil},
		[]any{"w4a2-sp-ret-guard-declines", xaBeLeafStcModSplice(sRg, "w"), nil},
		[]any{"w4a2-sp-cap-widening-declines", xaBeLeafStcModSplice(sCap, "w"), nil},
		[]any{"w4a2-sp-eff-widening-declines", xaBeLeafStcModSplice(sEff, "w"), nil},
		[]any{"w4a2-sp-priv-callee-declines", xaBeLeafStcModSplice(sPrv, "w"), nil},
		[]any{"w4a2-sp-type-mismatch-declines", xaBeLeafStcModSplice(sTy, "w"), nil},
		[]any{"w4a2-sp-alloc-helper-declines", xaBeLeafStcModUnify(sAlc, "w", cp1, "i64"), nil},
		[]any{"w4a2-sp-tc-helper-declines", xaBeLeafStcModUnify(sTc, "w", cp1, "i64"), nil},
		[]any{
			"w4a2-sp-oversize-diamond-declines",
			xaBeLeafStcModSplice(xaBeLeafFxDiamondDag(0, ""), "w"),
			nil,
		},
		[]any{
			"w4a2-sp-verify-rejects-corrupt-edge-arg",
			((!(spLp == nil)) &&
				(!(alTruthy(xaBeLeafSpVerify(
					wLp,
					spLp,
					[]any{[]any{"_li0_", lpOrig, "go", []any{[]any{alSym("var"), "n"}, []any{alSym("var"), "z0"}}, nil}},
				))))),
			true,
		},
		[]any{
			"w4a2-sp-verify-rejects-wrong-cont",
			((!(spCt == nil)) &&
				(!(alTruthy(xaBeLeafSpVerify(
					wCt,
					spCt,
					[]any{[]any{"_li1_", xaBeLeafStFn(sCt, "a"), "e", []any{[]any{alSym("var"), "x"}}, nil}},
				))))),
			true,
		},
	}
}

// Fixture for Sol-H1: `v = l.fix.word(k)`, `w = l.val.bits(v)`, `(br (l.eq w cmp-val) bt bf)` returning 1 or 0.
func xaBeLeafFxFixw(k any, cmpVal any, attrS any) any {
	return alCat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (v val) (l.fix.word (i ", alStr(k), "))", attrS, ")", "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i ", alStr(cmpVal), "))) (br c bt bf))", " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))", " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))")
}

// Variable `l.fix.word` counterpart of Sol-H1: `k = l.add 0 val`, `v = l.fix.word(k)`, branch on `w == cmp-val`.
func xaBeLeafFxFixwVar(k any, cmpVal any) any {
	return alCat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (k i64) (l.add (i 0) (i ", alStr(k), "))) (= (v val) (l.fix.word k))", "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i ", alStr(cmpVal), "))) (br c bt bf))", " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))", " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))")
}

// Extract the single returned `(imm-i n)` integer of a constant-returning unified clone, or 'bad.
func xaBeLeafStcRetImm(u any) any {
	if (u == nil) {
		return alSym("bad")
	} else {
		f := nth(1, u)
		blks := xaAirFnBlocks(f)
		return xaBeLeafStcRetImmB(blks, 0, xaAirVNblks(blks), nil)
	}
}

func xaBeLeafStcRetImmB(blks any, b any, nb any, found any) any {
	if (b >= nb) {
		if (found == nil) {
			return alSym("bad")
		} else {
			return alHead(found)
		}
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, b))
		op := alStr(xaAirTermOp(tm))
		as := xaAirTermArgs(tm)
		if alEqual(op, "ret") {
			if ((found == nil) && pairp(as) && pairp(alHead(as)) && alEq(alHead(alHead(as)), alSym("imm-i"))) {
				return xaBeLeafStcRetImmB(blks, alWrap((b + 1)), nb, []any{nth(1, alHead(as))})
			} else {
				return alSym("bad")
			}
		} else {
			return xaBeLeafStcRetImmB(blks, alWrap((b + 1)), nb, found)
		}
	}
}

// Build a caller calling non-returning `tr` followed by `n` unreachable calls to identity helper `id` (Sol-M1).
func xaBeLeafFxDeadCalls(n any) any {
	return alCat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))", " (func id ((x val)) -> (val) (block e ((x val)) (ret x)))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (y0 val) (call (sym tr) x))", xaBeLeafFxDeadCallsLoop(1, n, ""), " (ret y", alStr(n), "))))")
}

func xaBeLeafFxDeadCallsLoop(i any, n any, acc any) any {
	if (i > n) {
		return acc
	} else {
		return xaBeLeafFxDeadCallsLoop(
			alWrap((i + 1)),
			n,
			alCat(acc, " (= (y", alStr(i), " val) (call (sym id) y", alStr(alWrap((i - 1))), "))"),
		)
	}
}

// Round-2 regression cases: Sol-H1 (immediate & variable `l.fix.word` + unaligned `val` IVs), Sol-H2 (deleted
// reachable call path & clone-body mutations rejected by `xa-be-leaf-sp-verify`), and Sol-M1 (unreachable `ret`
// in trap-only callee and 50 unreachable calls after non-returning call).
func xaBeLeafStcW4a2R2Cases() any {
	cp1 := []any{alCons("x", "i64")}
	ivUnaligned := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const (i 2))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 5))) (br c body done))", " (block body () (= (w2 i64) (l.sub w (i 1))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
		[]any{alCons("n", "tagged-61-signed")},
	)
	ivNonz := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const nil)) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 80))) (br c body done))", " (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
		[]any{alCons("n", "tagged-61-signed")},
	)
	anForged := xaBeLeafStAn(xaBeLeafFxFixw(7, 7, " (attr tag0 t)"), []any{alCons("x", "tagged-61-signed")})
	fForgedRet := "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (l.fix.word (i 7)) (attr tag0 t)) (ret v))))"
	sLp := alCat("(air-module m", " (func lp ((i val) (n val)) -> (val) (attrs (effects div))", "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))", "   (= (c b1) (l.ge wi wn)) (br c done step))", "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))", "  (block done () (ret i)))", " (func w ((n val)) -> (val) (attrs (effects div))", "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))", "  (block bad () (= (z val) (h.const (i 0))) (ret z))", "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))")
	wLp := xaBeLeafStFn(sLp, "w")
	lpOrig := xaBeLeafStFn(sLp, "lp")
	spLp := xaBeLeafStcModSplice(sLp, "w")
	recLp := []any{[]any{"_li0_", lpOrig, "go", []any{[]any{alSym("var"), "z0"}, []any{alSym("var"), "n"}}, nil}}
	wDel := xaBeLeafStFn(
		"(air-module m (func w ((n val)) -> (val) (attrs (effects div)) (block entry ((n val)) (ret n))))",
		"w",
	)
	spLpBadInst := xaBeLeafStcModSplice(xaBeLeafStMut(sLp, "(l.add wi (i 8))", "(l.add wi (i 16))"), "w")
	sDeadret := alCat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (trap (sym type))) (block dead () (ret x)))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (y val) (call (sym tr) x)) (ret y))))")
	spDr := xaBeLeafStcModSplice(sDeadret, "w")
	sp50 := xaBeLeafStcModSplice(xaBeLeafFxDeadCalls(50), "w")
	sUnreach := alCat("(air-module m", " (func rec ((x val)) -> (val) (block e ((x val)) (tailcall (sym rec) x)))", " (func w ((x val)) -> (val)", "  (block e ((x val)) (jump ok x)) (block ok ((v val)) (ret v))", "  (block dead () (= (y val) (call (sym rec) x)) (ret y))))")
	spUr := xaBeLeafStcModSplice(sUnreach, "w")
	return []any{
		[]any{
			"r2-sol-h1-fixw-imm-7-eq-7-returns-0",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(7, 7, ""), cp1, "i64")),
			0,
		},
		[]any{
			"r2-sol-h1-fixw-imm-7-eq-0-returns-1",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(7, 0, ""), cp1, "i64")),
			1,
		},
		[]any{
			"r2-sol-h1-fixw-imm-13-eq-8-returns-1",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(13, 8, ""), cp1, "i64")),
			1,
		},
		[]any{
			"r2-sol-h1-fixw-imm-neg1-eq-neg1-returns-0",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(-1, -1, ""), cp1, "i64")),
			0,
		},
		[]any{
			"r2-sol-h1-fixw-imm-neg1-eq-neg8-returns-1",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(-1, -8, ""), cp1, "i64")),
			1,
		},
		[]any{
			"r2-sol-h1-fixw-imm-16-aligned-returns-1",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(16, 16, ""), cp1, "i64")),
			1,
		},
		[]any{
			"r2-sol-h1-fixw-imm-neg16-aligned-returns-1",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(-16, -16, ""), cp1, "i64")),
			1,
		},
		[]any{
			"r2-sol-h1-fixw-var-7-eq-7-returns-0",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixwVar(7, 7), cp1, "i64")),
			0,
		},
		[]any{
			"r2-sol-h1-fixw-var-7-eq-0-returns-1",
			xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixwVar(7, 0), cp1, "i64")),
			1,
		},
		[]any{
			"r2-sol-h1-fixw-forged-tag0-no-fold",
			xaBeLeafIvDecision(anForged, xaBeLeafIvBidx(anForged, "entry")),
			nil,
		},
		[]any{"r2-sol-h1-fixw-forged-tag0-declines", xaBeLeafStUnify(fForgedRet, cp1, "i64"), nil},
		[]any{
			"r2-sol-h1-val-iv-unaligned-lsub-widens",
			nth(0, xaBeLeafStAv(ivUnaligned, "done", "x")),
			xaBeLeafIvSmin(),
		},
		[]any{
			"r2-sol-h1-val-iv-nonz-entry-widens",
			nth(0, xaBeLeafStAv(ivNonz, "hd", "x")),
			xaBeLeafIvSmin(),
		},
		[]any{
			"r2-sol-h2-sp-verify-good-accepts",
			alAnd((!(spLp == nil)), func() any { return xaBeLeafSpVerify(wLp, spLp, recLp) }),
			true,
		},
		[]any{
			"r2-sol-h2-sp-verify-rejects-deleted-call-path",
			alAnd(
				xaBeLeafUbVerifyAirP(wDel, nil),
				func() any {
					return (!(alTruthy(xaBeLeafSpVerify(wLp, wDel, recLp))))
				},
			),
			true,
		},
		[]any{
			"r2-sol-h2-sp-verify-rejects-mutated-clone-inst",
			(!(alTruthy(xaBeLeafSpVerify(wLp, spLpBadInst, recLp)))),
			true,
		},
		[]any{
			"r2-sol-m1-dead-ret-callee-2blks",
			alAnd(
				(!(spDr == nil)),
				func() any {
					return alAnd(
						(xaAirVNblks(xaAirFnBlocks(spDr)) == 2),
						func() any {
							return xaBeLeafUbVerifyAirP(spDr, nil)
						},
					)
				},
			),
			true,
		},
		[]any{
			"r2-sol-m1-50-dead-calls-after-noret-2blks",
			alAnd(
				(!(sp50 == nil)),
				func() any {
					return alAnd(
						(xaAirVNblks(xaAirFnBlocks(sp50)) == 2),
						func() any {
							return xaBeLeafUbVerifyAirP(sp50, nil)
						},
					)
				},
			),
			true,
		},
		[]any{
			"r2-sol-m1-unreach-caller-blk-pruned",
			((!(spUr == nil)) &&
				(xaAirVNblks(xaAirFnBlocks(spUr)) == 2) &&
				(!alTruthy(xaBeLeafFnHasCallsP(spUr)))),
			true,
		},
	}
}

// Live multi-target Sol-H1 parity object writer (x86-64 / AArch64): compiles Sol-H1's exact AIR-L fixtures through
// the real leaf drivers into ELF object `path` exposing `xa_lf_fast_fw_{pos7,neg1,al16,var7}`. Returns t or nil.
// !caps: (!fs)
func xaBeLeafStWriteFixw(isa any, path any) any {
	c1 := xaBeLeafStcFixwFast(isa, "fw_pos7", xaBeLeafFxFixw(7, 7, ""))
	c2 := xaBeLeafStcFixwFast(isa, "fw_neg1", xaBeLeafFxFixw(-1, -8, ""))
	c3 := xaBeLeafStcFixwFast(isa, "fw_al16", xaBeLeafFxFixw(16, 16, ""))
	c4 := xaBeLeafStcFixwFast(isa, "fw_var7", xaBeLeafFxFixwVar(7, 7))
	if ((c1 == nil) || (c2 == nil) || (c3 == nil) || (c4 == nil)) {
		return nil
	} else {
		code := xaAppendFast(c1, xaAppendFast(c2, xaAppendFast(c3, c4)))
		globs := []any{"xa_lf_fast_fw_pos7", "xa_lf_fast_fw_neg1", "xa_lf_fast_fw_al16", "xa_lf_fast_fw_var7"}
		b := func() any { if alEqual(isa, "x86-64") { return xaEmitX64ObjBundle(code, nil, 0, globs, nil, nil) }; return xaBeA64EmitObjBundle(code, nil, 0, globs, nil, xaTgtLookup("aarch64-linux"), nil) }()
		writeFile(path, xaObjElfEmit(b))
		return true
	}
}

func xaBeLeafStcFixwFast(isa any, cSym any, src any) any {
	f := xaBeLeafStFn(src, "f")
	d := xaFfiMkExport(cSym, "f", []any{alCons("x", "i64")}, "i64")
	idx := alPut(map[any]any{}, "f", []any{f})
	cl := func() any { if alEqual(isa, "x86-64") { return xaBeX64LeafUTry(d, "f", idx, xaTgtLookup("x86-64-linux")) }; return xaBeA64LeafUTry(d, "f", idx) }()
	if ((!(cl == nil)) && (alVecRef(cl, 3) == 1)) {
		return alVecRef(cl, 1)
	} else {
		return nil
	}
}

// Qualify interior-fill ELF fixture emitter (Sol-M2 + Opus-L1): builds a minimal valid Tier-1 ELF object with an
// explicit interior alignment fill (aligned, misaligned, or trailing unreachable run) on AArch64 or x86-64.
// !caps: (!fs)
func xaBeLeafStWriteFill(kind any, path any) any {
	nop := 3573751839
	ret := 3596551104
	b4 := 335544321
	mov1 := 3531604000
	spec := func() any {
		if alEqual(kind, "a64-ok") {
			return []any{
				"aarch64",
				xaBeLeafStcA64Words([]any{b4, 3019899104, ret, nop, nop, nop, nop, nop, mov1, ret, ret}),
				4,
				36,
				40,
				4,
			}
		} else if alEqual(kind, "a64-mis") {
			return []any{
				"aarch64",
				xaBeLeafStcA64Words([]any{b4, 3019899072, ret, nop, nop, nop, nop, mov1, ret, ret}),
				4,
				32,
				36,
				4,
			}
		} else if alEqual(kind, "a64-trail") {
			return []any{"aarch64", xaBeLeafStcA64Words([]any{b4, mov1, ret, nop, ret, ret}), 4, 16, 20, 4}
		} else if alEqual(kind, "x64-ok") {
			return []any{
				"x86-64",
				xaDwcBytes(reverse([]any{235, 0, 72, 133, 255, 116, 9, 195, 15, 31, 132, 0, 0, 0, 0, 0, 144, 195, 195})),
				2,
				16,
				18,
				1,
			}
		} else if alEqual(kind, "x64-mis") {
			return []any{
				"x86-64",
				xaDwcBytes(reverse([]any{235, 0, 72, 133, 255, 116, 7, 195, 102, 15, 31, 68, 0, 0, 144, 195, 195})),
				2,
				14,
				16,
				1,
			}
		} else if alEqual(kind, "x64-trail") {
			return []any{"x86-64", xaDwcBytes(reverse([]any{235, 0, 195, 144, 195, 195})), 2, 3, 5, 1}
		} else {
			panic(alCat("xa-be-leaf-st-write-fill: unknown kind ", kind))
		}
	}()
	arch := nth(0, spec)
	tb := nth(1, spec)
	clen := nth(2, spec)
	flen := nth(3, spec)
	soff := nth(4, spec)
	slen := nth(5, spec)
	locs := []any{
		xaObjMkSym("xa_lf_fast_f", alSym("text"), clen, flen, alSym("func")),
		xaObjMkSym("xa_lf_slow_f", alSym("text"), soff, slen, alSym("func")),
	}
	globs := []any{xaObjMkSym("f", alSym("text"), 0, clen, alSym("func"))}
	b0 := xaObjMkBundle(arch, "linux", "elf64", true, "", 0, 0, tb, nil, 0, nil, nil, locs, globs, nil)
	b1 := xaBeLeafGmSet(b0, xaBeLeafGmEncode([]any{[]any{"f", 1, 0, clen, clen, flen, soff, slen}}), nil)
	writeFile(path, xaObjElfEmit(b1))
	return true
}

// `csh` (`(l.shl phi 3)` header compare) positive + wrap-attack negative regressions (rule (f) / (g) after R733).
func xaBeLeafStcCshCases() any {
	sd := []any{alCons("n", "tagged-61-signed")}
	anInc := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0) (i 0)))", " (block hd ((i i64) (q i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))", " (block body () (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (= (q2 i64) (l.add q (i 32))) (jump hd i2 q2))", " (block done () (ret n))))"),
		sd,
	)
	anDec := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 10)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le s (i 1))) (br c done body))", " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
		sd,
	)
	anSym := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 56) (i 0)))", " (block hd ((b i64) (i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le b s)) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd b i2))", " (block done () (ret n))))"),
		sd,
	)
	anZt := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 10)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
		sd,
	)
	anW1 := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 1152921504606846976)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 0))) (br c body done))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
		sd,
	)
	anW2 := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 9223372036854775807))) (br c body done))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
		sd,
	)
	anW3 := xaBeLeafStAn(
		alCat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i -9223372036854775808))) (br c body done))", " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
		sd,
	)
	return []any{
		[]any{"w4a2-csh-inc-uiv2-body-i-0-6", xaBeLeafStAv(anInc, "body", "i"), []any{0, 6, nil}},
		[]any{"w4a2-csh-inc-lockstep-q-0-192", xaBeLeafStAv(anInc, "body", "q"), []any{0, 192, true}},
		[]any{"w4a2-csh-dec-nonmult8-body-i-1-10", xaBeLeafStAv(anDec, "body", "i"), []any{1, 10, nil}},
		[]any{"w4a2-csh-sym-passthrough-body-i-0-6", xaBeLeafStAv(anSym, "body", "i"), []any{0, 6, nil}},
		[]any{
			"w4a2-csh-zero-trip-safe-folds",
			xaBeLeafIvDecision(anZt, xaBeLeafIvBidx(anZt, "hd")),
			alSym("true"),
		},
		[]any{
			"w4a2-csh-zero-trip-wrap-2p60-no-fold",
			xaBeLeafIvDecision(anW1, xaBeLeafIvBidx(anW1, "hd")),
			nil,
		},
		[]any{"w4a2-csh-inc-wrap-smax-widens", nth(1, xaBeLeafStAv(anW2, "hd", "i")), xaBeLeafIvSmax()},
		[]any{"w4a2-csh-dec-wrap-smin-widens", nth(0, xaBeLeafStAv(anW3, "hd", "i")), xaBeLeafIvSmin()},
	}
}

// Wave 4A-3 classifier, signature-gate, and `xa-be-x64-load-tier2-params` emitted `r11`-pair self-tests (Section 3.5, 3.8, Test #10).
func xaBeLeafStcW4a3ClsCases() any {
	tdLin := xaTgtLookup("x86-64-linux")
	tdW64 := xaTgtLookup("x86-64-pc-windows-msvc")
	tdA64 := xaTgtLookup("aarch64-linux")
	tdMac := xaTgtLookup("aarch64-apple-darwin")
	p8f := []any{
		alCons("a", "f64"),
		alCons("b", "f64"),
		alCons("c", "f64"),
		alCons("d", "f64"),
		alCons("e", "f64"),
		alCons("f", "f64"),
		alCons("g", "f64"),
		alCons("h", "f64"),
	}
	p10i := []any{
		alCons("a", "i64"),
		alCons("b", "i64"),
		alCons("c", "i64"),
		alCons("d", "i64"),
		alCons("e", "i64"),
		alCons("f", "i64"),
		alCons("g", "i64"),
		alCons("h", "i64"),
		alCons("i", "bool"),
		alCons("j", "i32"),
	}
	p16i := xaAppendFast(
		p10i,
		[]any{
			alCons("k", "i64"),
			alCons("l", "i64"),
			alCons("m", "i64"),
			alCons("n", "i64"),
			alCons("o", "i64"),
			alCons("p", "i64"),
		},
	)
	p17i := alCons(alCons("q", "i64"), p16i)
	cw64 := xaFfiClassifyArgs(p8f, tdW64, 0)
	ca64 := xaBeA64ClassifyArgs(p10i, tdA64, 0)
	cmac := xaBeA64ClassifyArgs(p10i, tdMac, 0)
	frT2 := func() any {
		f := xaAirListToVec(xaBeLeafStRep(nil, 29, nil))
		return alPut(f, 9, alPut(map[any]any{}, 0, -24))
	}()
	t2St := xaBeX64LoadTier2Params(
		[]any{alCons(4, []any{alSym("raw-slot"), 0})},
		frT2,
		[]any{nil, nil, nil},
	)
	t2Ins := reverse(alHead(t2St))
	t2Body := xaAirListToVec(
		xaAppendFast(
			[]any{[]any{0, ".L0"}},
			xaAppendFast(t2Ins, []any{[]any{28, 7, 7}, []any{5, "e", ".Lb"}, []any{21}}),
		),
	)
	t2Desc := []any{[]any{48, "raw-f64", 8, alCons(alSym("mem"), -24)}}
	return []any{
		[]any{"w4a3-sig-10-sysv-ok", xaBeX64LeafUSigP(p10i, "i64", nil), true},
		[]any{"w4a3-sig-10-win64-ok", xaBeX64LeafUSigP(p10i, "i64", true), true},
		[]any{"w4a3-sig-10-a64-ok", xaBeA64LeafUSigP(p10i, "i64"), true},
		[]any{"w4a3-sig-16-sysv-ok", xaBeX64LeafUSigP(p16i, "i64", nil), true},
		[]any{"w4a3-sig-16-win64-ok", xaBeX64LeafUSigP(p16i, "i64", true), true},
		[]any{"w4a3-sig-16-a64-ok", xaBeA64LeafUSigP(p16i, "i64"), true},
		[]any{"w4a3-sig-17-sysv-reject", xaBeX64LeafUSigP(p17i, "i64", nil), nil},
		[]any{"w4a3-sig-17-win64-reject", xaBeX64LeafUSigP(p17i, "i64", true), nil},
		[]any{"w4a3-sig-17-a64-reject", xaBeA64LeafUSigP(p17i, "i64"), nil},
		[]any{
			"w4a3-win64-sum8-slots",
			[]any{nth(2, nth(4, cw64)), nth(2, nth(5, cw64)), nth(2, nth(6, cw64)), nth(2, nth(7, cw64))},
			[]any{32, 40, 48, 56},
		},
		[]any{
			"w4a3-win64-sum8-arg-regs-only4",
			xaBeX64LeafArgRegsCls(cw64, true, nil),
			[]any{
				alCons(alSym("f"), 0),
				alCons(alSym("f"), 1),
				alCons(alSym("f"), 2),
				alCons(alSym("f"), 3),
			},
		},
		[]any{
			"w4a3-linux-a64-stack-slots",
			[]any{nth(2, nth(8, ca64)), nth(2, nth(9, ca64))},
			[]any{0, 8},
		},
		[]any{
			"w4a3-apple-a64-packed-slots",
			[]any{nth(2, nth(8, cmac)), nth(3, nth(8, cmac)), nth(2, nth(9, cmac)), nth(3, nth(9, cmac))},
			[]any{0, 1, 4, 4},
		},
		[]any{
			"w4a3-load-tier2-params-emits-r11-pair",
			t2Ins,
			[]any{[]any{2, 11, 5, 48}, []any{3, 5, -24, 11}},
		},
		[]any{
			"w4a3-load-tier2-params-pair-passes-mir-prefix",
			xaBeLeafPrefixOkExP(t2Body, "x86-64", ".Lb", t2Desc, -32, -16, nil),
			true,
		},
		[]any{
			"w4a3-frameless-desc-with-stack-rejected",
			xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", nil, true, nil, 0, nil), 2),
			nil,
		},
	}
}

// Helper: run `xa-be-leaf-prefix-ok-ex-p` on instruction list xs with explicit caller-stack descriptor and bounds.
func xaBeLeafStcStkOk(xs any, isa any, bail any, desc any, flo any, fhi any, w64 any) any {
	return xaBeLeafPrefixOkExP(xaAirListToVec(xs), isa, bail, desc, flo, fhi, w64)
}

// Wave 4A-3 Section 3.5 caller-stack MIR prefix exception positives & adversarial negatives (Test #10).
func xaBeLeafStcW4a3MirCases() any {
	dAll := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)},
		[]any{24, "tagged-60-unsigned", 8, alCons(alSym("gpr"), 10)},
		[]any{32, "raw-i32", 4, alCons(alSym("gpr"), 8)},
		[]any{40, "raw-u32", 4, alCons(alSym("gpr"), 9)},
		[]any{48, "raw-bool", 1, alCons(alSym("gpr"), 7)},
		[]any{56, "raw-f64", 8, alCons(alSym("fpr"), 4)},
	}
	dK2 := []any{
		[]any{64, "raw-f64", 8, alCons(alSym("mem"), -104)},
		[]any{72, "raw-f64", 8, alCons(alSym("mem"), -112)},
	}
	dI32 := []any{[]any{16, "raw-i32", 4, alCons(alSym("gpr"), 0)}}
	dA64 := []any{
		[]any{16, "raw-bool", 1, alCons(alSym("gpr"), 8)},
		[]any{17, "raw-bool", 1, alCons(alSym("gpr"), 9)},
		[]any{20, "raw-i32", 4, alCons(alSym("gpr"), 10)},
		[]any{24, "tagged-60-unsigned", 8, alCons(alSym("gpr"), 11)},
		[]any{32, "raw-f64", 8, alCons(alSym("fpr"), 4)},
		[]any{40, "raw-f64", 8, alCons(alSym("mem"), -48)},
	}
	return []any{
		[]any{
			"w4a3-x64-all-tags-t2-prefix-ok",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, ".L0"},
					[]any{2, 0, 5, 16},
					[]any{34, 0, 3},
					[]any{2, 10, 5, 24},
					[]any{34, 10, 3},
					[]any{135, 11, 5, 32},
					[]any{145, 32, 8, 11},
					[]any{34, 8, 3},
					[]any{135, 9, 5, 40},
					[]any{34, 9, 3},
					[]any{38, 7, 5, 48},
					[]any{95, 4, 5, 56},
					[]any{28, 7, 7},
					[]any{5, "e", ".Lb"},
					[]any{86, 0, 4},
					[]any{21},
				},
				"x86-64",
				".Lb",
				dAll,
				-64,
				0,
				nil,
			),
			true,
		},
		[]any{
			"w4a3-x64-k2-n96-two-spilled-f64-r11-pairs-ok",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, ".L0"},
					[]any{2, 11, 5, 64},
					[]any{3, 5, -104, 11},
					[]any{2, 11, 5, 72},
					[]any{3, 5, -112, 11},
					[]any{28, 7, 7},
					[]any{5, "e", ".Lb"},
					[]any{95, 0, 5, -112},
					[]any{21},
				},
				"x86-64",
				".Lb",
				dK2,
				-112,
				-16,
				nil,
			),
			true,
		},
		[]any{
			"w4a3-a64-apple-packed-t2-prefix-ok",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-b"), 8, 29, 16},
					[]any{alSym("ldr-b"), 9, 29, 17},
					[]any{alSym("ldrsw-x"), 10, 29, 20},
					[]any{alSym("ldr-x"), 11, 29, 24},
					[]any{alSym("ldr-d"), 4, 29, 32},
					[]any{alSym("ldr-x"), 16, 29, 40},
					[]any{alSym("stur-x"), 16, 29, -48},
					[]any{alSym("cbz"), 0, ".Lb"},
					[]any{alSym("fadd-d"), 0, 0, 4},
					[]any{alSym("ret")},
				},
				"aarch64",
				".Lb",
				dA64,
				-64,
				-16,
				nil,
			),
			true,
		},
		[]any{
			"w4a3-neg-x64-write-caller-stack-gpr",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{3, 5, 16, 0}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-write-caller-stack-xmm",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{96, 5, 56, 4}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-a64-write-caller-stack",
			xaBeLeafStcStkOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("str-x"), 0, 29, 24}, []any{alSym("ret")}},
				"aarch64",
				nil,
				dA64,
				-64,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-load-retaddr-rbp8",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 8}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-load-saved-rbp0",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 0}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-load-undeclared-rbp80",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 80}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-a64-load-saved-lr-x29-8",
			xaBeLeafStcStkOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("ldr-x"), 0, 29, 8}, []any{alSym("ret")}},
				"aarch64",
				nil,
				dA64,
				-64,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-a64-unaligned-desc-4b",
			xaBeLeafStcStkOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("ldrsw-x"), 10, 29, 18}, []any{alSym("ret")}},
				"aarch64",
				nil,
				[]any{[]any{18, "raw-i32", 4, alCons(alSym("gpr"), 10)}},
				-64,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-wrong-width-8b-on-u32",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 9, 5, 40}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-wrong-width-8b-on-bool",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 7, 5, 48}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-wrong-width-4b-on-i64",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 0, 5, 16}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-a64-wrong-width-ldrx-on-bool",
			xaBeLeafStcStkOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("ldr-x"), 8, 29, 16}, []any{alSym("ret")}},
				"aarch64",
				nil,
				dA64,
				-64,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-load-after-store",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{3, 7, 0, 6}, []any{2, 0, 5, 16}, []any{21}},
				"x86-64",
				".Lb",
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-load-after-fp",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{86, 0, 1}, []any{2, 0, 5, 16}, []any{21}},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-x64-load-after-branch-label",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 7, 7},
					[]any{5, "e", ".L1"},
					[]any{0, ".L1"},
					[]any{2, 0, 5, 16},
					[]any{21},
				},
				"x86-64",
				nil,
				dAll,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-a64-load-after-store",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("str-x"), 0, 1, 0},
					[]any{alSym("ldr-x"), 11, 29, 24},
					[]any{alSym("ret")},
				},
				"aarch64",
				".Lb",
				dA64,
				-64,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-i32-lone-mov-rm32",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 0, 5, 16}, []any{34, 0, 3}, []any{21}},
				"x86-64",
				nil,
				dI32,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-i32-movsx-wrong-src",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 11, 5, 16}, []any{145, 32, 0, 6}, []any{21}},
				"x86-64",
				nil,
				dI32,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-i32-movsx-width-16",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 11, 5, 16}, []any{145, 16, 0, 11}, []any{21}},
				"x86-64",
				nil,
				dI32,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-i32-separated-pair",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 11, 5, 16}, []any{1, 10, 6}, []any{145, 32, 0, 11}, []any{21}},
				"x86-64",
				nil,
				dI32,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-i32-label-between-pair",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 11, 5, 16}, []any{0, ".Lm"}, []any{145, 32, 0, 11}, []any{21}},
				"x86-64",
				nil,
				dI32,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-i32-indexed-120",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{120, 0, 5, 11, 16}, []any{21}},
				"x86-64",
				nil,
				dI32,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-i32-scratch-read-after-pair",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, ".L0"},
					[]any{135, 11, 5, 16},
					[]any{145, 32, 0, 11},
					[]any{23, 0, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dI32,
				-64,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-store-wrong-arg-slot",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 64}, []any{3, 5, -112, 11}, []any{21}},
				"x86-64",
				".Lb",
				dK2,
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-store-temp-slot",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 64}, []any{3, 5, -24, 11}, []any{21}},
				"x86-64",
				".Lb",
				dK2,
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-store-cs-slot-8",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 64}, []any{3, 5, -8, 11}, []any{21}},
				"x86-64",
				".Lb",
				[]any{[]any{64, "raw-f64", 8, alCons(alSym("mem"), -8)}},
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-store-cs-slot-16",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 64}, []any{3, 5, -16, 11}, []any{21}},
				"x86-64",
				".Lb",
				[]any{[]any{64, "raw-f64", 8, alCons(alSym("mem"), -16)}},
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-store-below-alloc-120",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 72}, []any{3, 5, -120, 11}, []any{21}},
				"x86-64",
				".Lb",
				[]any{[]any{72, "raw-f64", 8, alCons(alSym("mem"), -120)}},
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-store-wrong-width-mr32",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 64}, []any{136, 5, -104, 11}, []any{21}},
				"x86-64",
				".Lb",
				dK2,
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-wrong-scratch-r10",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 10, 5, 64}, []any{3, 5, -104, 10}, []any{21}},
				"x86-64",
				".Lb",
				dK2,
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-separated-pair",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 64}, []any{1, 10, 7}, []any{3, 5, -104, 11}, []any{21}},
				"x86-64",
				".Lb",
				dK2,
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-jump-lands-on-store",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 64}, []any{0, ".Ls"}, []any{3, 5, -104, 11}, []any{21}},
				"x86-64",
				".Lb",
				dK2,
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-f64-r11-read-after-store",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 11, 5, 64}, []any{3, 5, -104, 11}, []any{1, 0, 11}, []any{21}},
				"x86-64",
				".Lb",
				dK2,
				-112,
				-16,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-neg-win64-xmm6-stack-load",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{95, 6, 5, 48}, []any{21}},
				"x86-64",
				nil,
				[]any{[]any{48, "raw-f64", 8, alCons(alSym("fpr"), 6)}},
				-64,
				0,
				true,
			),
			nil,
		},
	}
}

// Round-2 Wave 4A-3 adversarial MIR & descriptor regressions (Sol-H1, Opus-L1, Sol-M1, Opus-L2, Opus-L4).
func xaBeLeafStcW4a3R2Cases() any {
	dI320 := []any{[]any{16, "raw-i32", 4, alCons(alSym("gpr"), 0)}}
	dI321 := []any{[]any{16, "raw-i32", 4, alCons(alSym("gpr"), 1)}}
	dI640 := []any{[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)}}
	dTwo := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)},
		[]any{24, "tagged-61-signed", 8, alCons(alSym("gpr"), 10)},
	}
	dF644 := []any{[]any{48, "raw-f64", 8, alCons(alSym("fpr"), 4)}}
	dI32M := []any{[]any{24, "raw-i32", 4, alCons(alSym("mem"), -16)}}
	daI64 := []any{[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 8)}}
	daF64 := []any{[]any{32, "raw-f64", 8, alCons(alSym("fpr"), 4)}}
	daF64m := []any{[]any{16, "raw-f64", 8, alCons(alSym("mem"), -16)}}
	p7 := []any{
		alCons(alSym("a"), "i32"),
		alCons(alSym("b"), "i32"),
		alCons(alSym("c"), "i32"),
		alCons(alSym("d"), "i32"),
		alCons(alSym("e"), "i32"),
		alCons(alSym("f"), "i32"),
		alCons(alSym("g"), "i32"),
	}
	s7 := alCat("(air-module m (func f7 ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val)", " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))", "  (= (wa i64) (l.val.bits a)) (= (wg i64) (l.val.bits g)) (= (s i64) (l.add wa wg))", "  (= (r val) (l.fix.word s)) (ret r))))")
	u7 := xaBeLeafStUnify(
		s7,
		[]any{
			alCons("a", "i32"),
			alCons("b", "i32"),
			alCons("c", "i32"),
			alCons("d", "i32"),
			alCons("e", "i32"),
			alCons("f", "i32"),
			alCons("g", "i32"),
		},
		"i64",
	)
	tdx := xaTgtLookup("x86-64-linux")
	cls7 := xaFfiClassifyArgs(p7, tdx, 0)
	tags7 := func() any { if (u7 == nil) { return nil }; return xaBeLeafUbTagList(xaAirFnParams(nth(0, u7)), nth(3, u7)) }()
	plan7 := func() any { if (u7 == nil) { return nil }; return []any{alSym("leaf-c-abi"), cls7, tags7, tdx} }()
	c7 := func() any { if (u7 == nil) { return nil }; return xaBeX64LeafUCompilePlan(nth(0, u7), "f7", "f7", xaBeX64LeafRaTgtSysv(), tdx, plan7) }()
	h7 := func() any { if pairp(c7) { return alTail(c7) }; return nil }()
	g7Home := func() any { if pairp(h7) { return nth(3, alHead(h7)) }; return nil }()
	g7Wrong := func() any { if (pairp(g7Home) && alEq(alHead(g7Home), alSym("gpr")) && (alTail(g7Home) == 0)) { return 10 }; return 0 }()
	p9 := []any{
		alCons(alSym("a"), "i32"),
		alCons(alSym("b"), "i32"),
		alCons(alSym("c"), "i32"),
		alCons(alSym("d"), "i32"),
		alCons(alSym("e"), "i32"),
		alCons(alSym("f"), "i32"),
		alCons(alSym("g"), "i32"),
		alCons(alSym("h"), "i32"),
		alCons(alSym("i"), "i32"),
	}
	s9 := alCat("(air-module m (func f9 ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val)) -> (val)", " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val))", "  (= (wa i64) (l.val.bits a)) (= (wi i64) (l.val.bits i)) (= (s i64) (l.add wa wi))", "  (= (r val) (l.fix.word s)) (ret r))))")
	u9 := xaBeLeafStUnify(
		s9,
		[]any{
			alCons("a", "i32"),
			alCons("b", "i32"),
			alCons("c", "i32"),
			alCons("d", "i32"),
			alCons("e", "i32"),
			alCons("f", "i32"),
			alCons("g", "i32"),
			alCons("h", "i32"),
			alCons("i", "i32"),
		},
		"i64",
	)
	tda := xaTgtLookup("aarch64-linux")
	cls9 := xaBeA64ClassifyArgs(p9, tda, 0)
	tags9 := func() any { if (u9 == nil) { return nil }; return xaBeLeafUbTagList(xaAirFnParams(nth(0, u9)), nth(3, u9)) }()
	plan9 := func() any { if (u9 == nil) { return nil }; return []any{alSym("leaf-c-abi"), cls9, tags9, tda} }()
	c9 := func() any { if (u9 == nil) { return nil }; return xaBeA64LeafUCompilePlan(nth(0, u9), "f9", "f9", xaBeA64LeafRaTgt(), plan9) }()
	h9 := func() any { if pairp(c9) { return alTail(c9) }; return nil }()
	i9Home := func() any { if pairp(h9) { return nth(3, alHead(h9)) }; return nil }()
	i9Wrong := func() any { if (pairp(i9Home) && alEq(alHead(i9Home), alSym("gpr"))) { return func() any { if (alTail(i9Home) == 8) { return 9 }; return 8 }() }; return 9 }()
	daN0 := xaBeA64LeafMkDescEx(nil, nil, nil, 0, true)
	paN0 := xaBeA64LeafPrologue(daN0)
	mdaN0 := xaBeLeafMdDesc(
		xaAppendFast(
			paN0,
			[]any{
				[]any{alSym("ldr-x"), 0, 29, 16},
				[]any{alSym("mov-rr"), 31, 29},
				[]any{alSym("ldp-post"), 29, 30, 31, 2},
				[]any{alSym("ret")},
			},
		),
		"k",
		"aarch64",
		"aapcs64",
	)
	return []any{
		[]any{
			"w4a3-r2-neg-reg-wildcard-rejected",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 11, 5, 16}, []any{145, 32, 0, 11}, []any{21}},
				"x86-64",
				nil,
				[]any{[]any{16, "raw-i32", 4, alSym("reg")}},
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-i32-wrong-dst-reg",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 11, 5, 16}, []any{145, 32, 1, 11}, []any{21}},
				"x86-64",
				nil,
				dI320,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-f64-wrong-dst-xmm",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{95, 3, 5, 48}, []any{21}},
				"x86-64",
				nil,
				dF644,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-i64-wrong-dst-reg",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 10, 5, 16}, []any{21}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-missing-load",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{4, 0, 0}, []any{21}},
				"x86-64",
				nil,
				dI320,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-missing-one-of-two",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 16}, []any{21}},
				"x86-64",
				nil,
				dTwo,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-duplicate-load",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 16}, []any{2, 0, 5, 16}, []any{21}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-disp-exceeds-i32",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 4294967312}, []any{21}},
				"x86-64",
				nil,
				[]any{[]any{4294967312, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)}},
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-loop-to-entry-lbl0",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 16}, []any{7, ".L0"}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-spilled-int-wrong-slot",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, ".L0"},
					[]any{135, 11, 5, 24},
					[]any{145, 32, 11, 11},
					[]any{34, 11, 3},
					[]any{3, 5, -24, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dI32M,
				-32,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-pos-x64-spilled-int-exact-slot",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, ".L0"},
					[]any{135, 11, 5, 24},
					[]any{145, 32, 11, 11},
					[]any{34, 11, 3},
					[]any{3, 5, -16, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dI32M,
				-32,
				0,
				nil,
			),
			true,
		},
		[]any{
			"w4a3-r2-neg-a64-wrong-dst-gpr",
			xaBeLeafStcStkOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("ldr-x"), 9, 29, 16}, []any{alSym("ret")}},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-wrong-dst-fpr",
			xaBeLeafStcStkOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("ldr-d"), 5, 29, 32}, []any{alSym("ret")}},
				"aarch64",
				nil,
				daF64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-missing-load",
			xaBeLeafStcStkOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("movz"), 0, 0, 0}, []any{alSym("ret")}},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-duplicate-load",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-overlapping-desc",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("ldrsw-x"), 9, 29, 20},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				[]any{
					[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 8)},
					[]any{20, "raw-i32", 4, alCons(alSym("gpr"), 9)},
				},
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-prod-x64-home-exact-gpr",
			(pairp(g7Home) && alEq(alHead(g7Home), alSym("gpr"))),
			true,
		},
		[]any{
			"w4a3-r2-prod-x64-mut-wrong-reg-rejected",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 11, 5, 16}, []any{145, 32, g7Wrong, 11}, []any{21}},
				"x86-64",
				nil,
				h7,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-prod-x64-mut-missing-rejected",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{4, 0, 0}, []any{21}},
				"x86-64",
				nil,
				h7,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-prod-x64-mut-dup-rejected",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, ".L0"},
					[]any{135, 11, 5, 16},
					[]any{145, 32, alTail(g7Home), 11},
					[]any{135, 11, 5, 16},
					[]any{145, 32, alTail(g7Home), 11},
					[]any{21},
				},
				"x86-64",
				nil,
				h7,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-prod-a64-home-exact-gpr",
			(pairp(i9Home) && alEq(alHead(i9Home), alSym("gpr"))),
			true,
		},
		[]any{
			"w4a3-r2-prod-a64-mut-wrong-reg-rejected",
			xaBeLeafStcStkOk(
				[]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("ldrsw-x"), i9Wrong, 29, 16}, []any{alSym("ret")}},
				"aarch64",
				nil,
				h9,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-i32-scratch-rax-escapes-ret",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 0, 5, 16}, []any{145, 32, 1, 0}, []any{21}},
				"x86-64",
				nil,
				dI321,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-pos-x64-i32-scratch-rax-killed-before-ret",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 0, 5, 16}, []any{145, 32, 1, 0}, []any{4, 0, 7}, []any{21}},
				"x86-64",
				nil,
				dI321,
				-16,
				0,
				nil,
			),
			true,
		},
		[]any{
			"w4a3-r2-neg-x64-i32-scratch-rdx-escapes-ret",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{135, 2, 5, 16}, []any{145, 32, 1, 2}, []any{21}},
				"x86-64",
				nil,
				dI321,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-f64-x16-read-mov",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daF64m,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-f64-x16-read-cbz",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("cbz"), 16, ".Lb"},
					[]any{alSym("ret")},
				},
				"aarch64",
				".Lb",
				daF64m,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-f64-x16-read-tbz",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("tbz"), 16, 0, ".Lb"},
					[]any{alSym("ret")},
				},
				"aarch64",
				".Lb",
				daF64m,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-f64-x16-read-after-branch",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("b"), ".L1"},
					[]any{alSym("lbl"), ".L1"},
					[]any{alSym("add-r"), 0, 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daF64m,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-pos-a64-f64-x16-killed-before-read",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("movz"), 16, 0, 0},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daF64m,
				-16,
				0,
				nil,
			),
			true,
		},
		[]any{
			"w4a3-r2-neg-x64-lock-xadd-rbp",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 16}, []any{72, 5, 16, 0}, []any{21}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-movdqu-store-rbp",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 16}, []any{151, 5, 16, 0}, []any{21}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-vsib-rbp",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{2, 0, 5, 16}, []any{210, 0, 5, 1, 0, 16}, []any{21}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-add-rbp",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{11, 5, 8}, []any{2, 0, 5, 16}, []any{21}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-mov-rbp",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{1, 5, 0}, []any{2, 0, 5, 16}, []any{21}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-x64-sub-rsp",
			xaBeLeafStcStkOk(
				[]any{[]any{0, ".L0"}, []any{12, 4, 16}, []any{2, 0, 5, 16}, []any{21}},
				"x86-64",
				nil,
				dI640,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-add-x29",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("add-i"), 29, 29, 8},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-stp-pre-x29",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("stp-pre"), 0, 1, 29, 2},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-str-pre-x29",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("str-pre"), 0, 29, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-neg-a64-sub-sp",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r2-a64-n0-prologue-no-sub-sp0",
			paN0,
			[]any{[]any{alSym("stp-pre"), 29, 30, 31, -2}, []any{alSym("mov-rr"), 29, 31}},
		},
		[]any{
			"w4a3-r2-a64-n0-md-desc-roundtrip",
			alAnd(
				(!(mdaN0 == nil)),
				func() any {
					return alAnd(
						(xaBeLeafDescN(alVecRef(mdaN0, 0)) == 0),
						func() any {
							return alAnd(
								xaBeLeafDescFramedP(alVecRef(mdaN0, 0)),
								func() any {
									return (xaBeLeafMdNpro(alVecRef(mdaN0, 0)) == 2)
								},
							)
						},
					)
				},
			),
			true,
		},
	}
}

// Round-3 Wave 4A-3 Sol-R2-H1 assembler regressions (misdirected/copy-misdirected/omitted/double-promoted non-f64 spills).
func xaBeLeafStcW4a3R3AsmCases() any {
	tdx := xaTgtLookup("x86-64-linux")
	tda := xaTgtLookup("aarch64-linux")
	p7u := []any{
		alCons("a", "u64"),
		alCons("b", "u64"),
		alCons("c", "u64"),
		alCons("d", "u64"),
		alCons("e", "u64"),
		alCons("f", "u64"),
		alCons("g", "u64"),
	}
	p8u := xaAppendFast(p7u, []any{alCons("h", "u64")})
	t7u := []any{
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
	}
	t8u := alCons("raw-u64-mod", t7u)
	c7x := xaFfiClassifyArgs(p7u, tdx, 0)
	c8x := xaFfiClassifyArgs(p8u, tdx, 0)
	hx1 := []any{[]any{16, "raw-u64-mod", 8, alCons(alSym("mem"), -24)}}
	hx2 := []any{
		[]any{16, "raw-u64-mod", 8, alCons(alSym("mem"), -24)},
		[]any{24, "raw-u64-mod", 8, alCons(alSym("mem"), -32)},
	}
	p9u := xaAppendFast(p8u, []any{alCons("i", "u64")})
	p10u := xaAppendFast(p9u, []any{alCons("j", "u64")})
	t9u := alCons("raw-u64-mod", t8u)
	t10u := alCons("raw-u64-mod", t9u)
	c9a := xaBeA64ClassifyArgs(p9u, tda, 0)
	c10a := xaBeA64ClassifyArgs(p10u, tda, 0)
	xOk := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{3, 5, -24, 11},
				[]any{2, 0, 5, -16},
				[]any{2, 11, 5, -24},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xFwd := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xMis := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{3, 5, -16, 11},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xCmis := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{1, 10, 11},
				[]any{3, 5, -16, 10},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xOmit := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{2, 0, 5, -16},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xDbl := xaBeX64LeafUAssemble(
		"f",
		p8u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{2, 11, 5, 16},
				[]any{2, 11, 5, 24},
				[]any{1, 0, 11},
				[]any{21},
			},
			1,
			nil,
			24,
			8,
			hx2,
		},
		tdx,
		t8u,
		c8x,
	)
	aOk := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("stur-x"), 16, 29, -24},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("ldur-x"), 16, 29, -24},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aFwd := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aMis := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("stur-x"), 16, 29, -16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aCmis := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("mov-rr"), 9, 16},
				[]any{alSym("stur-x"), 9, 29, -16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aOmit := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aDbl := xaBeA64LeafUAssemble(
		"f",
		p10u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("ldr-x"), 16, 29, 24},
				[]any{alSym("mov-rr"), 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			24,
			8,
			hx2,
		},
		t10u,
		c10a,
	)
	return []any{
		[]any{
			"w4a3-r3-pos-x64-asm-exact-spill",
			((!(xOk == nil)) && alEq(alVecRef(xOk, 0), alSym("leaf-clone"))),
			true,
		},
		[]any{
			"w4a3-r3-pos-x64-asm-genuine-forwarded-r11",
			((!(xFwd == nil)) && alEq(alVecRef(xFwd, 0), alSym("leaf-clone"))),
			true,
		},
		[]any{"w4a3-r3-neg-x64-asm-sol-r2-h1-misdirected-store", xMis, nil},
		[]any{"w4a3-r3-neg-x64-asm-copy-misdirected-store", xCmis, nil},
		[]any{"w4a3-r3-neg-x64-asm-omitted-dead-store", xOmit, nil},
		[]any{"w4a3-r3-neg-x64-asm-double-promoted-r11", xDbl, nil},
		[]any{
			"w4a3-r3-pos-a64-asm-exact-spill",
			((!(aOk == nil)) && alEq(alVecRef(aOk, 0), alSym("leaf-clone"))),
			true,
		},
		[]any{
			"w4a3-r3-pos-a64-asm-genuine-forwarded-x16",
			((!(aFwd == nil)) && alEq(alVecRef(aFwd, 0), alSym("leaf-clone"))),
			true,
		},
		[]any{"w4a3-r3-neg-a64-asm-sol-r2-h1-misdirected-store", aMis, nil},
		[]any{"w4a3-r3-neg-a64-asm-copy-misdirected-store", aCmis, nil},
		[]any{"w4a3-r3-neg-a64-asm-omitted-dead-store", aOmit, nil},
		[]any{"w4a3-r3-neg-a64-asm-double-promoted-x16", aDbl, nil},
	}
}

// Round-3 Wave 4A-3 Opus-R2-M1 & Sol/Opus-R2-L1 MIR verifier regressions (XP1..XP4, AP1..AP3, XN6G, AN1F, AE1..AE4,
// duplicate GPR/FPR homes, and standalone implicit SP/LR writers push/pop/push-i/call/call-r/bl/blr).
func xaBeLeafStcW4a3R3MirCases() any {
	dxPm := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 11)},
		[]any{24, "tagged-61-signed", 8, alCons(alSym("mem"), -16)},
	}
	dxMp := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("mem"), -16)},
		[]any{24, "tagged-61-signed", 8, alCons(alSym("gpr"), 11)},
	}
	dxPp := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 11)},
		[]any{24, "tagged-61-signed", 8, alCons(alSym("gpr"), 11)},
	}
	dxPf := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 11)},
		[]any{24, "raw-f64", 8, alCons(alSym("mem"), -16)},
	}
	dxPi := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 11)},
		[]any{24, "raw-i32", 4, alCons(alSym("gpr"), 1)},
	}
	dxTm := []any{[]any{16, "tagged-61-signed", 8, alCons(alSym("mem"), -16)}}
	dxIm := []any{[]any{24, "raw-i32", 4, alCons(alSym("mem"), -16)}}
	dxI64 := []any{[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)}}
	daPm := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 16)},
		[]any{24, "tagged-61-signed", 8, alCons(alSym("mem"), -16)},
	}
	daMp := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("mem"), -16)},
		[]any{24, "tagged-61-signed", 8, alCons(alSym("gpr"), 16)},
	}
	daPp := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 16)},
		[]any{24, "tagged-61-signed", 8, alCons(alSym("gpr"), 16)},
	}
	daPf := []any{
		[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 16)},
		[]any{24, "raw-f64", 8, alCons(alSym("mem"), -16)},
	}
	daTm := []any{[]any{16, "tagged-61-signed", 8, alCons(alSym("mem"), -16)}}
	daBm := []any{[]any{16, "raw-bool", 1, alCons(alSym("mem"), -16)}}
	daI64 := []any{[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 8)}}
	return []any{
		[]any{
			"w4a3-r3-neg-xp1-promoted-r11-clobbered-by-mem-pair",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, "f"},
					[]any{2, 11, 5, 16},
					[]any{2, 11, 5, 24},
					[]any{3, 5, -16, 11},
					[]any{1, 0, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dxPm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-xp1b-promoted-r11-clobbered-no-postread",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 11, 5, 16}, []any{2, 11, 5, 24}, []any{3, 5, -16, 11}, []any{21}},
				"x86-64",
				nil,
				dxPm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-xp2-double-promoted-r11",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 11, 5, 16}, []any{2, 11, 5, 24}, []any{1, 0, 11}, []any{21}},
				"x86-64",
				nil,
				dxPp,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-xp3-promoted-r11-clobbered-by-f64-pair",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, "f"},
					[]any{2, 11, 5, 16},
					[]any{2, 11, 5, 24},
					[]any{3, 5, -16, 11},
					[]any{1, 0, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dxPf,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-xp4-promoted-r11-clobbered-by-i32-pair",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, "f"},
					[]any{2, 11, 5, 16},
					[]any{135, 11, 5, 24},
					[]any{145, 32, 1, 11},
					[]any{1, 0, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dxPi,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-ap1-promoted-x16-clobbered-by-mem-pair",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("ldr-x"), 16, 29, 24},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daPm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-ap1b-promoted-x16-clobbered-no-postread",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("ldr-x"), 16, 29, 24},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daPm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-ap2-double-promoted-x16",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("ldr-x"), 16, 29, 24},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daPp,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-ap3-promoted-x16-clobbered-by-f64-pair",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("ldr-x"), 16, 29, 24},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daPf,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-xn6g-tag-mem-clobber-r11",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, "f"},
					[]any{1, 11, 7},
					[]any{2, 11, 5, 16},
					[]any{3, 5, -16, 11},
					[]any{1, 0, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dxTm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-an1f-tag-mem-clobber-x16",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("mov-rr"), 16, 0},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daTm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-ae1-a64-tag-mem-postread",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daTm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-ae2-x64-tag-mem-postread",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 11, 5, 16}, []any{3, 5, -16, 11}, []any{1, 0, 11}, []any{21}},
				"x86-64",
				nil,
				dxTm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-ae3-x64-i32-mem-postread",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, "f"},
					[]any{135, 11, 5, 24},
					[]any{145, 32, 11, 11},
					[]any{3, 5, -16, 11},
					[]any{1, 0, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dxIm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-ae4-a64-bool-mem-postread",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-b"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("add-r"), 0, 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daBm,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-x64-dup-gpr-home",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 0, 5, 16}, []any{2, 0, 5, 24}, []any{21}},
				"x86-64",
				nil,
				[]any{
					[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)},
					[]any{24, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)},
				},
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-x64-dup-fpr-home",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{95, 0, 5, 16}, []any{95, 0, 5, 24}, []any{21}},
				"x86-64",
				nil,
				[]any{
					[]any{16, "raw-f64", 8, alCons(alSym("fpr"), 0)},
					[]any{24, "raw-f64", 8, alCons(alSym("fpr"), 0)},
				},
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-a64-dup-gpr-home",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 0, 29, 16},
					[]any{alSym("ldr-x"), 0, 29, 24},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				[]any{
					[]any{16, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)},
					[]any{24, "tagged-61-signed", 8, alCons(alSym("gpr"), 0)},
				},
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-a64-dup-fpr-home",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-d"), 0, 29, 16},
					[]any{alSym("ldr-d"), 0, 29, 24},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				[]any{
					[]any{16, "raw-f64", 8, alCons(alSym("fpr"), 0)},
					[]any{24, "raw-f64", 8, alCons(alSym("fpr"), 0)},
				},
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-pos-x64-mem-pair-then-promoted-r11",
			xaBeLeafStcStkOk(
				[]any{
					[]any{0, "f"},
					[]any{2, 11, 5, 16},
					[]any{3, 5, -16, 11},
					[]any{2, 11, 5, 24},
					[]any{1, 0, 11},
					[]any{21},
				},
				"x86-64",
				nil,
				dxMp,
				-16,
				0,
				nil,
			),
			true,
		},
		[]any{
			"w4a3-r3-pos-a64-mem-pair-then-promoted-x16",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 16, 29, 16},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("ldr-x"), 16, 29, 24},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daMp,
				-16,
				0,
				nil,
			),
			true,
		},
		[]any{
			"w4a3-r3-neg-x64-implicit-push-rax",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 0, 5, 16}, []any{18, 0}, []any{21}},
				"x86-64",
				nil,
				dxI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-x64-implicit-push-pop-rcx",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 0, 5, 16}, []any{18, 1}, []any{19, 1}, []any{21}},
				"x86-64",
				nil,
				dxI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-x64-implicit-pop-rcx",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 0, 5, 16}, []any{19, 1}, []any{21}},
				"x86-64",
				nil,
				dxI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-x64-implicit-push-imm",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 0, 5, 16}, []any{20, 7}, []any{21}},
				"x86-64",
				nil,
				dxI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-x64-implicit-call",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 0, 5, 16}, []any{9, "g"}, []any{21}},
				"x86-64",
				nil,
				dxI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-x64-implicit-call-r",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 0, 5, 16}, []any{59, 0}, []any{21}},
				"x86-64",
				nil,
				dxI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-x64-implicit-win64-probe",
			xaBeLeafStcStkOk(
				[]any{[]any{0, "f"}, []any{2, 0, 5, 16}, []any{182, 4096}, []any{21}},
				"x86-64",
				nil,
				dxI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-a64-implicit-bl",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("bl"), "g"},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
		[]any{
			"w4a3-r3-neg-a64-implicit-blr",
			xaBeLeafStcStkOk(
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 8, 29, 16},
					[]any{alSym("blr"), 9},
					[]any{alSym("ret")},
				},
				"aarch64",
				nil,
				daI64,
				-16,
				0,
				nil,
			),
			nil,
		},
	}
}

// Round-4 Wave 4A-3 Sol-R3-H1 / Opus-R3-L1 sound scratch-promotion assembler regressions: non-`mov` copies (`lea`,
// `add #0`, `orr xzr`, `cmov`/`csel`, 32-bit `mov`), in-place identities (`lea r11,[r11]`, `add x16,x16,#0`),
// GPR-to-FPR copies + `movsd`/`stur d`, private stores after scratch kill, and `rsp`/`sp` stores MUST all be rejected
// through BOTH real `xa-be-x64-leaf-u-assemble` and `xa-be-a64-leaf-u-assemble` entry points, while genuine
// Tier-2 forwarded positives (zero reachable private stores after promoted load) still promote cleanly.
func xaBeLeafStcW4a3R4AsmCases() any {
	tdx := xaTgtLookup("x86-64-linux")
	tda := xaTgtLookup("aarch64-linux")
	p7u := []any{
		alCons("a", "u64"),
		alCons("b", "u64"),
		alCons("c", "u64"),
		alCons("d", "u64"),
		alCons("e", "u64"),
		alCons("f", "u64"),
		alCons("g", "u64"),
	}
	t7u := []any{
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
		"raw-u64-mod",
	}
	c7x := xaFfiClassifyArgs(p7u, tdx, 0)
	hx1 := []any{[]any{16, "raw-u64-mod", 8, alCons(alSym("mem"), -24)}}
	p9u := xaAppendFast(p7u, []any{alCons("h", "u64"), alCons("i", "u64")})
	t9u := alCons("raw-u64-mod", alCons("raw-u64-mod", t7u))
	c9a := xaBeA64ClassifyArgs(p9u, tda, 0)
	xLea := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{14, 10, 11, 0},
				[]any{3, 5, -16, 10},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xId := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{14, 11, 11, 0},
				[]any{3, 5, -16, 11},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xFpr := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{79, 0, 11},
				[]any{96, 5, -16, 0},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xCmov := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{28, 0, 0},
				[]any{76, "ne", 10, 11},
				[]any{3, 5, -16, 10},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xM32 := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{56, 10, 11},
				[]any{3, 5, -16, 10},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xKill := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{4, 11, 0},
				[]any{3, 5, -16, 0},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xRsp := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{3, 4, 0, 11},
				[]any{2, 0, 5, -16},
				[]any{23, 0, 11},
				[]any{21},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xT2Ok := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{2, 0, 5, -16},
				[]any{28, 0, 0},
				[]any{5, "e", ".Lleaf_bail_f"},
				[]any{23, 0, 11},
				[]any{21},
			},
			2,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	xT2Bad := xaBeX64LeafUAssemble(
		"f",
		p7u,
		[]any{
			[]any{
				[]any{0, ".Lleaf_f"},
				[]any{3, 5, -16, 7},
				[]any{2, 11, 5, 16},
				[]any{2, 0, 5, -16},
				[]any{28, 0, 0},
				[]any{5, "e", ".Lleaf_bail_f"},
				[]any{79, 0, 11},
				[]any{96, 5, -16, 0},
				[]any{23, 0, 11},
				[]any{21},
			},
			2,
			nil,
			16,
			8,
			hx1,
		},
		tdx,
		t7u,
		c7x,
	)
	aAdd0 := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("add-i"), 9, 16, 0},
				[]any{alSym("stur-x"), 9, 29, -16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aId := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("add-i"), 16, 16, 0},
				[]any{alSym("stur-x"), 16, 29, -16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aFpr := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("fmov-dx"), 0, 16},
				[]any{alSym("stur-d"), 0, 29, -16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aOrr := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("orr-r"), 9, 31, 16},
				[]any{alSym("stur-x"), 9, 29, -16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aCsel := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("cmp-i"), 0, 0},
				[]any{alSym("csel"), 9, 16, 16, "eq"},
				[]any{alSym("stur-x"), 9, 29, -16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aKill := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("movz"), 16, 0, 0},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aSp := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("str-x"), 16, 31, 0},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			1,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aT2Ok := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("cbz"), 0, ".Lleaf_bail_f"},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			2,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	aT2Bad := xaBeA64LeafUAssemble(
		"f",
		p9u,
		[]any{
			[]any{
				[]any{alSym("lbl"), ".Lleaf_f"},
				[]any{alSym("stur-x"), 0, 29, -16},
				[]any{alSym("ldr-x"), 16, 29, 16},
				[]any{alSym("ldur-x"), 0, 29, -16},
				[]any{alSym("cbz"), 0, ".Lleaf_bail_f"},
				[]any{alSym("fmov-dx"), 0, 16},
				[]any{alSym("stur-d"), 0, 29, -16},
				[]any{alSym("add-r"), 0, 0, 16},
				[]any{alSym("ret")},
			},
			2,
			nil,
			16,
			8,
			hx1,
		},
		t9u,
		c9a,
	)
	return []any{
		[]any{"w4a3-r4-neg-x64-asm-lea-copy-priv-store", xLea, nil},
		[]any{"w4a3-r4-neg-x64-asm-inplace-lea-id-priv-store", xId, nil},
		[]any{"w4a3-r4-neg-x64-asm-gpr-fpr-movsd-priv-store", xFpr, nil},
		[]any{"w4a3-r4-neg-x64-asm-cmov-copy-priv-store", xCmov, nil},
		[]any{"w4a3-r4-neg-x64-asm-mov32-copy-priv-store", xM32, nil},
		[]any{"w4a3-r4-neg-x64-asm-kill-then-priv-store", xKill, nil},
		[]any{"w4a3-r4-neg-x64-asm-rsp-priv-store", xRsp, nil},
		[]any{
			"w4a3-r4-pos-x64-asm-t2-genuine-forwarded-r11",
			((!(xT2Ok == nil)) && alEq(alVecRef(xT2Ok, 0), alSym("leaf-clone"))),
			true,
		},
		[]any{"w4a3-r4-neg-x64-asm-t2-priv-store-after-bail", xT2Bad, nil},
		[]any{"w4a3-r4-neg-a64-asm-add0-copy-priv-store", aAdd0, nil},
		[]any{"w4a3-r4-neg-a64-asm-inplace-add0-id-priv-store", aId, nil},
		[]any{"w4a3-r4-neg-a64-asm-gpr-fpr-sturd-priv-store", aFpr, nil},
		[]any{"w4a3-r4-neg-a64-asm-orr-xzr-copy-priv-store", aOrr, nil},
		[]any{"w4a3-r4-neg-a64-asm-csel-copy-priv-store", aCsel, nil},
		[]any{"w4a3-r4-neg-a64-asm-kill-then-priv-store", aKill, nil},
		[]any{"w4a3-r4-neg-a64-asm-sp-priv-store", aSp, nil},
		[]any{
			"w4a3-r4-pos-a64-asm-t2-genuine-forwarded-x16",
			((!(aT2Ok == nil)) && alEq(alVecRef(aT2Ok, 0), alSym("leaf-clone"))),
			true,
		},
		[]any{"w4a3-r4-neg-a64-asm-t2-priv-store-after-bail", aT2Bad, nil},
	}
}

// Wave 4C Part A/B unit regressions: loop-header constant offset `(l.le (l.add X k) B)` (wrap/zero-trip/non-8-aligned
// negatives), R10m jump-chain merge & chronological effect accounting, R1b constant-BigInt comparison collapse,
// ordered W2 division witnesses + `cmov`/`csel` zwalk + AArch64 `ccmp-i` chain + verified non-trapping div in PRE.
func xaBeLeafStcW4cAirCases() any {
	offOk := xaBeLeafStAn(
		"(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 1))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 32))) (= (c b1) (l.le w1 (i 2048))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 32))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
		[]any{alCons("n", "tagged-61-signed")},
	)
	offN8 := xaBeLeafStAn(
		"(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 0))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 4))) (= (c b1) (l.lt w1 (i 8))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
		[]any{alCons("n", "tagged-61-signed")},
	)
	offWrap := xaBeLeafStAn(
		"(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 9223372036854775800))) (block hd ((x i64)) (= (w1 i64) (l.add x (i 32))) (= (c b1) (l.lt w1 (i 100))) (br c body done)) (block body () (= (x2 i64) (l.add x (i 8))) (jump hd x2)) (block done () (ret n))))",
		[]any{alCons("n", "tagged-61-signed")},
	)
	r1bSrc := alCat("(air-module m (data bi_lo bigint -9223372036854775808) (data bi_hi bigint 9223372036854775807)", " (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((x val)) (= (k val) (h.const (data bi_lo))) (= (wx i64) (l.val.bits x)) (= (wk i64) (l.val.bits k))", "   (= (o i64) (l.or wx wk)) (= (t1 i64) (l.and o (i 7))) (= (c b1) (l.eq t1 (i 0))) (br c f1 c1))", "  (block f1 () (= (cf b1) (l.ge wx wk)) (br cf ok bad))", "  (block c1 () (attrs cold) (= (rv val) (call.rt (sym rt_b_ge) x k)) (= (rw i64) (l.val.bits rv)) (= (rc b1) (l.ne rw (i 7))) (br rc ok bad))", "  (block ok () (= (k2 val) (h.const (data bi_hi))) (= (wk2 i64) (l.val.bits k2)) (= (o2 i64) (l.or wx wk2))", "   (= (t2 i64) (l.and o2 (i 7))) (= (c2 b1) (l.eq t2 (i 0))) (br c2 f2 c2b))", "  (block f2 () (= (cf2 b1) (l.gt wx wk2)) (br cf2 bad retok))", "  (block c2b () (attrs cold) (= (rv2 val) (call.rt (sym rt_b_gt) x k2)) (= (rw2 i64) (l.val.bits rv2)) (= (rc2 b1) (l.ne rw2 (i 7))) (br rc2 bad retok))", "  (block retok () (ret x))", "  (block bad () (= (m val) (h.const (i -1))) (ret m))))")
	r1bMod := alTail(xaAirParseStr(r1bSrc))
	r1bFn := alHead(xaAirModFuncs(r1bMod))
	r1bMd := xaBeLeafModDataPack(xaAirModData(r1bMod))
	r1bOk := xaBeLeafUnifyData(r1bFn, []any{alCons("x", "i64")}, "i64", r1bMd)
	r1bNomd := xaBeLeafUnifyData(r1bFn, []any{alCons("x", "i64")}, "i64", nil)
	r1bInrng := xaBeLeafModDataPack([]any{[]any{"bi_fx", "bigint", 42}})
	mCold := xaBeLeafRwOfFn(
		xaBeLeafStFn(
			"(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump c)) (block c () (attrs cold) (ret x))))",
			"",
		),
		[]any{alCons("x", "i64")},
		"i64",
	)
	mConv := alPut(xaBeLeafRwOfFn(
		xaBeLeafStFn(
			"(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
			"",
		),
		[]any{alCons("x", "i64")},
		"i64",
	), "conv", alPut(map[any]any{}, "b", true))
	return []any{
		[]any{"w4c-iv-hdr-off-body", xaBeLeafStAv(offOk, "body", "x"), []any{8, 2016, true}},
		[]any{"w4c-iv-hdr-off-hdr", xaBeLeafStAv(offOk, "hd", "x"), []any{8, 2048, true}},
		[]any{
			"w4c-iv-hdr-off-non8-not-zerotrip",
			xaBeLeafIvReachedP(offN8, xaBeLeafIvBidx(offN8, "body")),
			true,
		},
		[]any{
			"w4c-iv-hdr-off-wrap-unmatched",
			[]any{
				xaBeLeafIvLo(xaBeLeafIvBase(offWrap, "x")),
				xaBeLeafIvReachedP(offWrap, xaBeLeafIvBidx(offWrap, "body")),
			},
			[]any{xaBeLeafIvSmin(), true},
		},
		[]any{
			"w4c-r1b-bigint-bounds-unifies",
			(pairp(r1bOk) && (xaBeLeafStNbail(nth(1, r1bOk)) == 0)),
			true,
		},
		[]any{"w4c-r1b-no-data-declines", r1bNomd, nil},
		[]any{"w4c-r1b-inrange-bigint-excluded", alHas(xaBeLeafMdBigs(r1bInrng), "bi_fx"), nil},
		[]any{"w4c-r10m-refuses-cold-target", xaBeLeafRwR10m(mCold, "entry"), alSym("fail")},
		[]any{"w4c-r10m-refuses-post-r6-conv", xaBeLeafRwR10m(mConv, "entry"), alSym("fail")},
		[]any{
			"w4c-eff-replay-rejects-double-merge",
			xaBeLeafUbEffectsOkP(
				xaBeLeafStFn(
					"(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
					"",
				),
				xaBeLeafStFn("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))", ""),
				[]any{[]any{alSym("r10m"), "entry", "b"}, []any{alSym("r10m"), "entry", "b"}},
			),
			nil,
		},
	}
}

// Wave 4C MIR regressions: ordered W2 witnesses on x86-64 & AArch64, `same-val-p` copy aliases, AArch64 `ccmp-i`
// chains, `cmov`/`csel` zwalk, and verified non-trapping division in PRE (`div-pre-ok-p = t` vs `nil`).
func xaBeLeafStcW4cMirCases() any {
	xLe := []any{
		[]any{0, ".L0"},
		[]any{28, 6, 6},
		[]any{5, "le", ".Lb"},
		[]any{1, 1, 6},
		[]any{36, 1, 3},
		[]any{1, 11, 1},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
		[]any{21},
	}
	xAlias := []any{
		[]any{0, ".L0"},
		[]any{1, 1, 2},
		[]any{28, 2, 2},
		[]any{5, "le", ".Lb"},
		[]any{4, 2, 0},
		[]any{1, 8, 1},
		[]any{36, 8, 3},
		[]any{1, 11, 8},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 8)}},
		[]any{21},
	}
	xAliasBad := []any{
		[]any{0, ".L0"},
		[]any{1, 1, 2},
		[]any{28, 2, 2},
		[]any{4, 1, 0},
		[]any{5, "le", ".Lb"},
		[]any{1, 8, 1},
		[]any{36, 8, 3},
		[]any{1, 11, 8},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 8)}},
		[]any{21},
	}
	xCmov := []any{
		[]any{0, ".L0"},
		[]any{4, 1, 800},
		[]any{28, 6, 6},
		[]any{76, "g", 1, 6},
		[]any{28, 1, 1},
		[]any{5, "e", ".Lb"},
		[]any{36, 1, 3},
		[]any{1, 11, 1},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
		[]any{21},
	}
	xCmovBad := []any{
		[]any{0, ".L0"},
		[]any{4, 1, 801},
		[]any{28, 6, 6},
		[]any{76, "g", 1, 6},
		[]any{28, 1, 1},
		[]any{5, "e", ".Lb"},
		[]any{36, 1, 3},
		[]any{1, 11, 1},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)}},
		[]any{21},
	}
	aCcmp := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 4, "gt"},
		[]any{alSym("bcond"), "le", ".Lb"},
		[]any{alSym("sbfm"), 2, 1, 3, 63},
		[]any{
			alSym("sdiv"),
			3,
			0,
			2,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)},
		},
		[]any{alSym("ret")},
	}
	aCcmpFirst := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 4, "gt"},
		[]any{alSym("bcond"), "le", ".Lb"},
		[]any{alSym("sbfm"), 2, 0, 3, 63},
		[]any{
			alSym("sdiv"),
			3,
			1,
			2,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 2)},
		},
		[]any{alSym("ret")},
	}
	aCcmpPosCtrl := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 4, "gt"},
		[]any{alSym("bcond"), "le", ".Lb"},
		[]any{
			alSym("sdiv"),
			3,
			1,
			0,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 0)},
		},
		[]any{alSym("ret")},
	}
	aCcmpBad := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 0, "gt"},
		[]any{alSym("bcond"), "le", ".Lb"},
		[]any{alSym("sbfm"), 2, 1, 3, 63},
		[]any{
			alSym("sdiv"),
			3,
			0,
			2,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)},
		},
		[]any{alSym("ret")},
	}
	aCcmpMi := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 8, "gt"},
		[]any{alSym("bcond"), "mi", ".Lt"},
		[]any{alSym("b"), ".Lb"},
		[]any{alSym("lbl"), ".Lt"},
		[]any{
			alSym("sdiv"),
			3,
			1,
			0,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 0)},
		},
		[]any{alSym("ret")},
	}
	aCcmpMiAsr := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 8, "gt"},
		[]any{alSym("bcond"), "mi", ".Lt"},
		[]any{alSym("b"), ".Lb"},
		[]any{alSym("lbl"), ".Lt"},
		[]any{alSym("sbfm"), 2, 0, 3, 63},
		[]any{
			alSym("sdiv"),
			3,
			1,
			2,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 2)},
		},
		[]any{alSym("ret")},
	}
	aCcmpPl := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 0, "gt"},
		[]any{alSym("bcond"), "pl", ".Lt"},
		[]any{alSym("b"), ".Lb"},
		[]any{alSym("lbl"), ".Lt"},
		[]any{
			alSym("sdiv"),
			3,
			1,
			0,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 0)},
		},
		[]any{alSym("ret")},
	}
	aCcmpE := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 4, "gt"},
		[]any{alSym("bcond"), "e", ".Lt"},
		[]any{alSym("b"), ".Lb"},
		[]any{alSym("lbl"), ".Lt"},
		[]any{
			alSym("sdiv"),
			3,
			1,
			0,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 0)},
		},
		[]any{alSym("ret")},
	}
	aCcmpVs := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 1, "gt"},
		[]any{alSym("bcond"), "vs", ".Lt"},
		[]any{alSym("b"), ".Lb"},
		[]any{alSym("lbl"), ".Lt"},
		[]any{
			alSym("sdiv"),
			3,
			1,
			0,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 0)},
		},
		[]any{alSym("ret")},
	}
	aCcmpAl := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("ccmp-i"), 1, 0, 0, "gt"},
		[]any{alSym("bcond"), "al", ".Lt"},
		[]any{alSym("b"), ".Lb"},
		[]any{alSym("lbl"), ".Lt"},
		[]any{
			alSym("sdiv"),
			3,
			1,
			0,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 0)},
		},
		[]any{alSym("ret")},
	}
	aAlias := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("mov-rr"), 19, 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "le", ".Lb"},
		[]any{alSym("movz"), 0, 5, 0},
		[]any{alSym("sbfm"), 2, 19, 3, 63},
		[]any{
			alSym("sdiv"),
			3,
			1,
			2,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 2)},
		},
		[]any{alSym("ret")},
	}
	aCsel := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("movz"), 2, 800, 0},
		[]any{alSym("cmp-i"), 1, 0},
		[]any{alSym("csel"), 3, 2, 1, "gt"},
		[]any{alSym("cbz"), 3, ".Lb"},
		[]any{alSym("sbfm"), 4, 3, 3, 63},
		[]any{
			alSym("sdiv"),
			0,
			0,
			4,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 4)},
		},
		[]any{alSym("ret")},
	}
	aCselBad := []any{
		[]any{alSym("lbl"), ".L0"},
		[]any{alSym("movz"), 2, 801, 0},
		[]any{alSym("cmp-i"), 1, 0},
		[]any{alSym("csel"), 3, 2, 1, "gt"},
		[]any{alSym("cbz"), 3, ".Lb"},
		[]any{alSym("sbfm"), 4, 3, 3, 63},
		[]any{
			alSym("sdiv"),
			0,
			0,
			4,
			[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 4)},
		},
		[]any{alSym("ret")},
	}
	return []any{
		[]any{
			"w4c-x64-w2-test-jle-accepted",
			xaBeX64LeafDivOkP(xLe, []any{alCons("q", alCons(alSym("w2"), true))}, []any{6}),
			true,
		},
		[]any{
			"w4c-x64-w2-cmp-neg1-jle-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{10, 6, -1},
					[]any{5, "le", ".Lb"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("w2")}},
				[]any{6},
			),
			nil,
		},
		[]any{
			"w4c-x64-w2-cmp-0-jl-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{10, 6, 0},
					[]any{5, "l", ".Lb"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("w2")}},
				[]any{6},
			),
			nil,
		},
		[]any{
			"w4c-x64-w2-sar-jle-rejected",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{36, 6, 3},
					[]any{5, "le", ".Lb"},
					[]any{1, 11, 6},
					[]any{163, 2, 2},
					[]any{65, 11, []any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 6)}},
					[]any{21},
				},
				[]any{[]any{"q", alSym("w2")}},
				[]any{6},
			),
			nil,
		},
		[]any{
			"w4c-x64-w2-copy-alias-accepted",
			xaBeX64LeafDivOkP(xAlias, []any{alCons("q", alCons(alSym("w2"), true))}, []any{2}),
			true,
		},
		[]any{
			"w4c-x64-w2-copy-alias-clobbered-rejected",
			xaBeX64LeafDivOkP(xAliasBad, []any{alCons("q", alCons(alSym("w2"), true))}, []any{2}),
			nil,
		},
		[]any{
			"w4c-x64-zwalk-cmov-accepted",
			xaBeX64LeafDivOkP(xCmov, []any{alCons("q", alCons(alSym("w2"), true))}, []any{6}),
			true,
		},
		[]any{
			"w4c-x64-zwalk-cmov-nonz-rejected",
			xaBeX64LeafDivOkP(xCmovBad, []any{alCons("q", alCons(alSym("w2"), true))}, []any{6}),
			nil,
		},
		[]any{
			"w4c-a64-w2-ccmp-second-accepted",
			xaBeA64LeafDivOkP(aCcmp, []any{alCons("q", alCons(alSym("w2"), true))}, []any{0, 1}),
			true,
		},
		[]any{
			"w4c-a64-w2-ccmp-first-accepted",
			xaBeA64LeafDivOkP(aCcmpFirst, []any{alCons("q", alCons(alSym("w2"), true))}, []any{0, 1}),
			true,
		},
		[]any{
			"w4c-a64-w2-ccmp-gt-ble-pos-control",
			xaBeA64LeafDivOkP(aCcmpPosCtrl, []any{[]any{"q", alSym("w2")}}, []any{0, 1}),
			true,
		},
		[]any{
			"w4c-a64-w2-ccmp-wrong-nzcv-rejected",
			xaBeA64LeafDivOkP(aCcmpBad, []any{alCons("q", alCons(alSym("w2"), true))}, []any{0, 1}),
			nil,
		},
		[]any{
			"w4c-a64-w2-ccmp-unknown-mi-rejected",
			xaBeA64LeafDivOkP(aCcmpMi, []any{[]any{"q", alSym("w2")}}, []any{0, 1}),
			nil,
		},
		[]any{
			"w4c-a64-w2-ccmp-unknown-mi-asr-rejected",
			xaBeA64LeafDivOkP(aCcmpMiAsr, []any{alCons("q", alCons(alSym("w2"), true))}, []any{0, 1}),
			nil,
		},
		[]any{
			"w4c-a64-w2-ccmp-unknown-pl-rejected",
			xaBeA64LeafDivOkP(aCcmpPl, []any{[]any{"q", alSym("w2")}}, []any{0, 1}),
			nil,
		},
		[]any{
			"w4c-a64-w2-ccmp-alias-e-rejected",
			xaBeA64LeafDivOkP(aCcmpE, []any{[]any{"q", alSym("w2")}}, []any{0, 1}),
			nil,
		},
		[]any{
			"w4c-a64-w2-ccmp-unknown-vs-rejected",
			xaBeA64LeafDivOkP(aCcmpVs, []any{[]any{"q", alSym("w2")}}, []any{0, 1}),
			nil,
		},
		[]any{
			"w4c-a64-w2-ccmp-unknown-al-rejected",
			xaBeA64LeafDivOkP(aCcmpAl, []any{[]any{"q", alSym("w2")}}, []any{0, 1}),
			nil,
		},
		[]any{
			"w4c-a64-reg31-same-val-rejected",
			xaBeA64LeafSameValP(
				xaAirListToVec([]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("mov-rr"), 0, 31}}),
				1,
				31,
				31,
			),
			nil,
		},
		[]any{"w4c-a64-reg31-cmp-reg-rejected", xaBeA64LeafCmpReg([]any{alSym("cmp-i"), 31, 0}), nil},
		[]any{
			"w4c-a64-w2-cmp-1-blt-rejected",
			xaBeA64LeafDivOkP(
				[]any{
					[]any{alSym("lbl"), ".L0"},
					[]any{alSym("cmp-i"), 1, 1},
					[]any{alSym("bcond"), "ge", ".Lb"},
					[]any{
						alSym("udiv"),
						0,
						0,
						1,
						[]any{alSym("xa-div"), "q", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1)},
					},
					[]any{alSym("ret")},
				},
				[]any{[]any{"q", alSym("w2")}},
				[]any{1},
			),
			nil,
		},
		[]any{
			"w4c-a64-w2-copy-alias-accepted",
			xaBeA64LeafDivOkP(aAlias, []any{alCons("q", alCons(alSym("w2"), true))}, []any{0, 1}),
			true,
		},
		[]any{
			"w4c-a64-zwalk-csel-accepted",
			xaBeA64LeafDivOkP(aCsel, []any{alCons("q", alCons(alSym("w2"), true))}, []any{1}),
			true,
		},
		[]any{
			"w4c-a64-zwalk-csel-nonz-rejected",
			xaBeA64LeafDivOkP(aCselBad, []any{alCons("q", alCons(alSym("w2"), true))}, []any{1}),
			nil,
		},
		[]any{
			"w4c-x64-pre-div-verified-accepted",
			xaBeLeafPrefixOkEx2P(
				xaAirListToVec([]any{[]any{0, ".L0"}, []any{163, 2, 2}, []any{65, 11}, []any{7, ".Lb"}}),
				"x86-64",
				".Lb",
				nil,
				-4096,
				0,
				nil,
				true,
			),
			true,
		},
		[]any{
			"w4c-x64-pre-div-unverified-rejected",
			xaBeLeafPrefixOkEx2P(
				xaAirListToVec([]any{[]any{0, ".L0"}, []any{163, 2, 2}, []any{65, 11}, []any{7, ".Lb"}}),
				"x86-64",
				".Lb",
				nil,
				-4096,
				0,
				nil,
				nil,
			),
			nil,
		},
		[]any{
			"w4c-a64-pre-sdiv-verified-accepted",
			xaBeLeafPrefixOkEx2P(
				xaAirListToVec([]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("sdiv"), 0, 0, 1}, []any{alSym("b"), ".Lb"}}),
				"aarch64",
				".Lb",
				nil,
				-256,
				0,
				nil,
				true,
			),
			true,
		},
		[]any{
			"w4c-a64-pre-sdiv-unverified-rejected",
			xaBeLeafPrefixOkEx2P(
				xaAirListToVec([]any{[]any{alSym("lbl"), ".L0"}, []any{alSym("sdiv"), 0, 0, 1}, []any{alSym("b"), ".Lb"}}),
				"aarch64",
				".Lb",
				nil,
				-256,
				0,
				nil,
				nil,
			),
			nil,
		},
	}
}

// Wave 4D AIR-L unit & adversarial negatives: multi-value exact-arity splicing (+ arity mismatch / root-mv / mutated
// return rejection), R5u immediate bounds (0, 2^60-1 vs 2^60, -1), R5u64 closed-network u64 box/unbox + <0 + mod
// collapse (+ escape / unguarded divisor / forged R5u64add op rejection), R1bt BigInt tag-6 fold (+ non-BigInt data
// rejection), and x86-64 / AArch64 leaf-index alignment skip.
func xaBeLeafStcW4dAirCases() any {
	mvOk := alCat("(air-module m", " (func pair ((a val) (b val)) -> (val val)", "  (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", "   (= (s i64) (l.add wa wb)) (= (d i64) (l.sub wa wb))", "   (= (vs val) (l.fix.word s)) (= (vd val) (l.fix.word d)) (ret vs vd)))", " (func w ((x val) (y val)) -> (val)", "  (block e ((x val) (y val)) (= ((r0 val) (r1 val)) (call (sym pair) x y))", "   (= (w0 i64) (l.val.bits r0)) (= (w1 i64) (l.val.bits r1))", "   (= (q i64) (l.xor w0 w1)) (= (vq val) (l.fix.word q)) (ret vq))))")
	mvBad := alCat("(air-module m", " (func tri ((a val)) -> (val val val) (block e ((a val)) (ret a a a)))", " (func w ((x val)) -> (val) (block e ((x val)) (= ((r0 val) (r1 val)) (call (sym tri) x)) (ret r0))))")
	mvRoot := "(air-module m (func id ((a val)) -> (val) (block e ((a val)) (ret a))) (func w ((x val)) -> (val val) (block e ((x val)) (= (y val) (call (sym id) x)) (ret y y))))"
	spOk := xaBeLeafStcModSplice(mvOk, "w")
	spBad := xaBeLeafStcModSplice(mvBad, "w")
	spRoot := xaBeLeafStcModSplice(mvRoot, "w")
	r5uOk := "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846975))) (ret v))))"
	r5uOv := "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846976))) (ret v))))"
	r5uNeg := "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i -1))) (ret v))))"
	r5u64Ok := alCat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))")
	r5u64Esc := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u)) (ret bv))))")
	r5u64Unw := alCat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))")
	r1btMod := alTail(xaAirParseStr("(air-module m (data bi0 bigint 18446744073709551616) (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data bi0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))"))
	r1btStr := alTail(xaAirParseStr("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data s0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))"))
	uR5u64 := xaBeLeafStUnify(r5u64Ok, []any{alCons("x", "i64"), alCons("d", "i64")}, "i64")
	uMv := func() any { if alTruthy(spOk) { return xaBeLeafUnifyData(spOk, []any{alCons("x", "i64"), alCons("y", "i64")}, "i64", nil) }; return nil }()
	return []any{
		[]any{"w4d-mv-splice-2ret-ok", ((!(spOk == nil)) && pairp(uMv)), true},
		[]any{"w4d-mv-splice-arity-mismatch-rejects", spBad, nil},
		[]any{"w4d-mv-splice-root-2ret-rejects", spRoot, nil},
		[]any{
			"w4d-r5u-imm-max-fix-ok",
			pairp(xaBeLeafStUnify(r5uOk, []any{alCons("x", "i64")}, "i64")),
			true,
		},
		[]any{
			"w4d-r5u-imm-2p60-declines",
			xaBeLeafStUnify(r5uOv, []any{alCons("x", "i64")}, "i64"),
			nil,
		},
		[]any{
			"w4d-r5u-imm-neg1-declines",
			xaBeLeafStUnify(r5uNeg, []any{alCons("x", "i64")}, "i64"),
			nil,
		},
		[]any{"w4d-r5u64-closed-mod-ok", pairp(uR5u64), true},
		[]any{
			"w4d-r5u64-escape-declines",
			xaBeLeafStUnify(r5u64Esc, []any{alCons("x", "i64")}, "i64"),
			nil,
		},
		[]any{
			"w4d-r5u64-unguarded-div-declines",
			xaBeLeafStUnify(r5u64Unw, []any{alCons("x", "i64"), alCons("d", "i64")}, "i64"),
			nil,
		},
		[]any{
			"w4d-r5u64-forged-add-op-rejected",
			xaBeLeafUbEffReplay(
				[]any{[]any{alSym("r5u64add"), "go", "r", "l.sdiv", alSym("add")}},
				alPut(map[any]any{}, "go", nil),
				map[any]any{},
			),
			alSym("fail"),
		},
		[]any{
			"w4d-r1bt-bigint-tag6-folds",
			pairp(
				xaBeLeafUnifyData(
					alHead(xaAirModFuncs(r1btMod)),
					[]any{alCons("x", "i64")},
					"i64",
					xaBeLeafModDataPack(xaAirModData(r1btMod)),
				),
			),
			true,
		},
		[]any{
			"w4d-r1bt-nonbigint-bytes-declines",
			xaBeLeafUnifyData(
				alHead(xaAirModFuncs(r1btStr)),
				[]any{alCons("x", "i64")},
				"i64",
				xaBeLeafModDataPack(xaAirModData(r1btStr)),
			),
			nil,
		},
		[]any{
			"w4d-x64-first-lbl-skips-align",
			xaBeX64LeafFirstLbl([]any{[]any{51}, []any{191}, []any{0, "xfn_9"}, []any{21}}),
			"xfn_9",
		},
		[]any{
			"w4d-a64-first-lbl-skips-align",
			xaBeA64LeafFirstLbl(
				[]any{
					[]any{alSym("align16")},
					[]any{alSym("align32")},
					[]any{alSym("lbl"), "xfn_9"},
					[]any{alSym("ret")},
				},
			),
			"xfn_9",
		},
	}
}

// Wave 4D IV unit & adversarial negatives: checked `imp` (n > 0 => p >= 8) with derived sub-counts and non-ptr /
// weak-guard negatives, binary-search midpoint convexity (`l.and -8` and `l.shl (l.sar d 4) 3` + overflow negative),
// directional Cousot-Cousot widening, path-sensitive `l.select`, and `mask-rem` `floor8` negative.
func xaBeLeafStcW4dIvCases() any {
	impOk := alCat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))", " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))", " (block go () (= (en i64) (l.and wn (i -64))) (= (rm i64) (l.sub wn en)) (jump go2))", " (block go2 () (= (cr b1) (l.eq rm (i 0))) (br cr bad use))", " (block use () (ret p)) (block bad () (ret p))))")
	impWeak := alCat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.ge wn (i 0))) (br cz go bad))", " (block go () (= (cr b1) (l.gt wn (i 0))) (br cr use bad))", " (block use () (ret p)) (block bad () (ret p))))")
	bsShl := alCat("(air-module m (func f ((n val)) -> (val)", " (block e ((n val)) (= (z val) (h.const (i 0))) (= (h val) (h.const (i 128))) (jump hd z h))", " (block hd ((lo val) (hi val)) (= (l0 i64) (l.val.bits lo)) (= (l1 i64) (l.val.bits hi))", "  (= (c b1) (l.ge l0 l1)) (br c done body))", " (block done () (ret lo))", " (block body () (= (d i64) (l.sub l1 l0)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))", "  (= (mid i64) (l.add l0 m)) (= (mv val) (l.fix.word mid)) (= (p i64) (l.add mid (i 8)))", "  (= (pv val) (l.fix.word p)) (= (c2 b1) (l.lt l0 (i 64))) (br c2 t1 t2))", " (block t1 () (jump hd pv hi)) (block t2 () (jump hd lo mv))))")
	midOvf := alCat("(air-module m (func f ((a val) (b val)) -> (val)", " (block e ((a val) (b val)) (= (la i64) (l.val.bits a)) (= (lb i64) (l.val.bits b))", "  (= (d i64) (l.sub lb la)) (= (s i64) (l.sar d (i 1))) (= (mid i64) (l.add la s)) (ret a))))")
	selU32 := alCat("(air-module m (func f ((x val)) -> (val)", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c0 b1) (l.ge w (i 0))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le w (i 34359738360))) (br c1 ok bad))", " (block ok () (= (sub i64) (l.sub w (i 34359738368))) (= (vs val) (l.fix.word sub))", "  (= (ws i64) (l.val.bits vs)) (= (s1 i64) (l.sar ws (i 3))) (= (s2 i64) (l.sar w (i 3)))", "  (= (cg b1) (l.ge w (i 17179869184))) (= (sel i64) (l.select cg s1 s2)) (ret x))", " (block bad () (ret x))))")
	mremFw := alCat("(air-module m (func f ((w i64)) -> (i64)", " (block e ((w i64)) (= (c0 b1) (l.ge w (i 0))) (br c0 ok bad))", " (block ok () (= (a i64) (l.and w (i -4))) (= (v val) (l.fix.word a))", "  (= (wv i64) (l.val.bits v)) (= (r i64) (l.sub w wv)) (ret r)) (block bad () (ret w))))")
	anImp := xaBeLeafStAn(impOk, []any{alCons("p", "tagged-56-ptr"), alCons("n", "tagged-61-signed")})
	anImpNonptr := xaBeLeafStAn(impOk, []any{alCons("p", "tagged-61-signed"), alCons("n", "tagged-61-signed")})
	anImpWeak := xaBeLeafStAn(impWeak, []any{alCons("p", "tagged-56-ptr"), alCons("n", "tagged-61-signed")})
	anBs := xaBeLeafStAn(bsShl, []any{alCons("n", "tagged-61-signed")})
	anOvf := xaBeLeafStAn(midOvf, []any{alCons("a", "tagged-61-signed"), alCons("b", "tagged-61-signed")})
	anSel := xaBeLeafStAn(selU32, []any{alCons("x", "tagged-61-signed")})
	anMr := xaBeLeafStAn(mremFw, []any{alCons("w", "i64")})
	return []any{
		[]any{"w4d-iv-imp-maskrem-proves-ptr-ge-8", nth(0, xaBeLeafStAv(anImp, "use", "p")), 8},
		[]any{
			"w4d-iv-imp-nonptr-does-not-fire",
			(nth(0, xaBeLeafStAv(anImpNonptr, "use", "p")) <= 0),
			true,
		},
		[]any{"w4d-iv-imp-weak-ge0-does-not-fire", nth(0, xaBeLeafStAv(anImpWeak, "use", "p")), 0},
		[]any{"w4d-iv-bsearch-shl-sar-exact-lo", nth(0, xaBeLeafStAv(anBs, "body", "mid")), 0},
		[]any{"w4d-iv-bsearch-shl-sar-exact-hi", nth(1, xaBeLeafStAv(anBs, "body", "mid")), 1016},
		[]any{
			"w4d-iv-mid-overflow-stays-sound",
			(nth(0, xaBeLeafStAv(anOvf, "e", "mid")) <= xaBeLeafIvSmin()),
			true,
		},
		[]any{"w4d-iv-select-u32-to-i32-lo", nth(0, xaBeLeafStAv(anSel, "ok", "sel")), -2147483648},
		[]any{"w4d-iv-select-u32-to-i32-hi", nth(1, xaBeLeafStAv(anSel, "ok", "sel")), 2147483647},
		[]any{"w4d-iv-maskrem-fixword-floor8-hi", (nth(1, xaBeLeafStAv(anMr, "ok", "r")) >= 7), true},
	}
}

// Wave 4D Round-2 IV adversarial regressions: Opus-R1-C1 + Sol-R1-H2 live-in `imp` restriction (and independent
// `imp-sound-p` backstop), Opus-R1-H1 `mid1` `(l.shl (l.sar d 5) 4)` negative, and Opus-R1-M2 directional-widening
// outgoing edge-env (`eenv`) post-fixpoint regression (modeling `w4d-unrolled-diff` step-58 `_li2_cel_14`).
func xaBeLeafStcW4dR2IvCases() any {
	impStale := alCat("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)", " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))", " (block hd ((pb val) (i i64)) (= (n i64) (l.sub i (i 5))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))", " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))", " (block bad () (ret p))))")
	impStale2 := alCat("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)", " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (wn i64) (l.val.bits n0)) (jump hd p wn))", " (block hd ((pb val) (i i64)) (= (n i64) (l.and i (i 255))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))", " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))", " (block bad () (ret p))))")
	impSolH2 := alCat("(air-module m (func f ((p val) (q val)) -> (val)", " (block e ((p val) (q val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))", " (block hd ((pb val) (c i64)) (= (k i64) (l.sub c (i 0))) (= (ck b1) (l.gt k (i 0))) (br ck use latch))", " (block use () (ret pb)) (block latch () (= (o i64) (h.const (i 1))) (jump hd q o))", " (block bad () (ret p))))")
	mid54 := alCat("(air-module m (func f ((x i64) (y i64)) -> (i64)", " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))", " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))", "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 5))) (= (m i64) (l.shl s (i 4)))", "  (= (mid i64) (l.add a8 m)) (= (cm b1) (l.lt mid (i 0))) (br cm neg pos))", " (block neg () (ret x)) (block pos () (ret y)) (block bad () (ret x))))")
	mid43 := alCat("(air-module m (func f ((x i64) (y i64)) -> (i64)", " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))", " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))", "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))", "  (= (mid i64) (l.add a8 m)) (ret mid)) (block bad () (ret x))))")
	step58 := alCat("(air-module m (func f ((n val)) -> (val)", " (block e ((n val)) (= (wn i64) (l.val.bits n)) (= (c0 b1) (l.le wn (i 0))) (br c0 bad e1))", " (block e1 () (= (c1 b1) (l.gt wn (i 32768))) (br c1 bad pre))", " (block pre () (= (z val) (h.const (i 0))) (jump hd z n))", " (block hd ((cnt val) (cap val)) (= (lc i64) (l.val.bits cnt)) (jump brk))", " (block brk () (= (lp i64) (l.val.bits cap)) (= (cg b1) (l.ge lc lp)) (br cg done cel))", " (block cel () (= (nx i64) (l.add lc (i 8))) (= (nv val) (l.fix.word nx)) (jump hd nv cap))", " (block done () (ret cnt)) (block bad () (ret n))))")
	impLocalSub := alCat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))", " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))", " (block go () (= (rm i64) (l.and wn (i 56))) (= (cr b1) (l.eq rm (i 0))) (br cr bad use))", " (block use () (ret p)) (block bad () (ret p))))")
	a1 := xaBeLeafStAn(
		impStale,
		[]any{
			alCons("p", "tagged-56-ptr"),
			alCons("q", "tagged-56-ptr"),
			alCons("n0", "tagged-61-signed"),
		},
	)
	a2 := xaBeLeafStAn(
		impStale2,
		[]any{
			alCons("p", "tagged-56-ptr"),
			alCons("q", "tagged-56-ptr"),
			alCons("n0", "tagged-61-signed"),
		},
	)
	a3 := xaBeLeafStAn(impSolH2, []any{alCons("p", "tagged-56-ptr"), alCons("q", "tagged-56-ptr")})
	a4 := xaBeLeafStAn(impLocalSub, []any{alCons("p", "tagged-56-ptr"), alCons("n", "tagged-61-signed")})
	hd1 := func() any { if alEq(a1, alSym("fail")) { return 0 }; return xaBeLeafIvBidx(a1, "hd") }()
	frs1 := func() any { if alEq(a1, alSym("fail")) { return nil }; return xaBeLeafIvFeasible(a1, xaBeLeafIvPreds(alGet(a1, "cfg"), hd1), nil) }()
	am54 := xaBeLeafStAn(mid54, []any{alCons("x", "i64"), alCons("y", "i64")})
	am43 := xaBeLeafStAn(mid43, []any{alCons("x", "i64"), alCons("y", "i64")})
	as58 := xaBeLeafStAn(step58, []any{alCons("n", "tagged-61-signed")})
	return []any{
		[]any{
			"w4d-r2-c1-imp-stale-sub-use-lo-0",
			((!(alEq(a1, alSym("fail")))) && (nth(0, xaBeLeafStAv(a1, "use", "pb")) == 0)),
			true,
		},
		[]any{
			"w4d-r2-c1-imp-stale-and-use-lo-0",
			((!(alEq(a2, alSym("fail")))) && (nth(0, xaBeLeafStAv(a2, "use", "pb")) == 0)),
			true,
		},
		[]any{
			"w4d-r2-h2-imp-backedge-nullable-lo-0",
			((!(alEq(a3, alSym("fail")))) && (nth(0, xaBeLeafStAv(a3, "use", "pb")) == 0)),
			true,
		},
		[]any{
			"w4d-r2-c1-imp-sameblk-subcount-pos",
			((!(alEq(a4, alSym("fail")))) && (nth(0, xaBeLeafStAv(a4, "use", "p")) == 8)),
			true,
		},
		[]any{
			"w4d-r2-c1-imp-sound-rejects-non-livein",
			((!(alEq(a1, alSym("fail")))) &&
				(!(alTruthy(xaBeLeafIvImpSoundP(a1, hd1, frs1, alPut(map[any]any{}, "n", []any{"pb"})))))),
			true,
		},
		[]any{
			"w4d-r2-h1-mid54-lo-negative",
			((!(alEq(am54, alSym("fail")))) && (nth(0, xaBeLeafStAv(am54, "ok", "mid")) < 0)),
			true,
		},
		[]any{
			"w4d-r2-h1-mid54-cmp-not-false",
			((!(alEq(am54, alSym("fail")))) && (xaBeLeafIvB1Of(am54, []any{alSym("var"), "cm"}) == nil)),
			true,
		},
		[]any{"w4d-r2-h1-mid43-pos-control", xaBeLeafStAv(am43, "ok", "mid"), []any{0, 800, true}},
		[]any{"w4d-r2-m2-step58-fresh-an-ok", (!(alEq(as58, alSym("fail")))), true},
		[]any{
			"w4d-r2-m2-step58-cel-cnt-widened",
			xaBeLeafStAv(as58, "cel", "cnt"),
			[]any{0, 32760, true},
		},
	}
}

// Build an R5u64 constant-divisor modulo AIR fixture for divisor `dk` with custom fast-arm body `fbody` and tail `ftail`.
func xaBeLeafStcW4dGmMod(dk any, fbody any, ftail any) any {
	return alCat("(air-module m (func f ((x val) (d0 val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d0 val)) (= (wx i64) (l.val.bits x)) (= (d val) (h.const (i ", dk, ")))", "  (= (wd i64) (l.val.bits d)) (= (ok b1) (l.gt wd (i 0))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7)))", "  (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) ", fbody, " ", ftail, ")", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))")
}

// Build an R5u64 `dk = 1000000000` signed Granlund-Montgomery AIR fixture for multiplier `ms` and shift `sh`.
func xaBeLeafStcW4dGm1e9(ms any, sh any) any {
	return xaBeLeafStcW4dGmMod(
		"1000000000",
		alCat("(= (hh i64) (l.mulh s0 (i ", ms, "))) (= (sh i64) (l.sar hh (i ", sh, ")))", " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000000000)))"),
		"(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)",
	)
}

// Build an R5u64 `dk = 1000003` negative-magic signed Granlund-Montgomery AIR fixture with shift step `add-s`.
func xaBeLeafStcW4dGmNeg(addS any) any {
	return xaBeLeafStcW4dGmMod(
		"1000003",
		alCat("(= (hh i64) (l.mulh s0 (i -8775366530925146571))) ", addS, " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000003)))"),
		"(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)",
	)
}

// Wave 4D Round-2/Round-3 R5u64 adversarial regressions: Sol-R1-H1 fast-arm equivalence, Opus-R1-M1 direct
// `xa-be-leaf-rw-r5u64` closure completeness, Opus-R2-M1 `(q<<k)-/+q` & `_c64_` shapes, and Sol-R2-L1 signed-GM bounds.
func xaBeLeafStcW4dR2RwCases() any {
	pfx := alCat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad)) (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))")
	sfx := alCat(" (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))")
	h1Retd := alCat(pfx, " (block mfast () (jump mjn d))", sfx)
	h1Swap := alCat(pfx, " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s1 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", sfx)
	h1Unrel := alCat(pfx, " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (rm i64) (l.srem s0 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", sfx)
	h13bad := alCat(pfx, " (block mfast () (= (cz b1) (l.eq wd (i 0))) (br cz mfast2 mcold2))", " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))", sfx)
	h13ok := alCat(pfx, " (block mfast () (= (cz b1) (l.ne wd (i 0))) (br cz mfast2 mcold2))", " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (sgn i64) (l.sar wd (i 63))) (= (flp i64) (l.xor rm sgn)) (= (dr i64) (l.sub flp sgn))", "  (= (msk i64) (l.sar dr (i 63))) (= (adj i64) (l.and msk s1)) (= (flr i64) (l.add rm adj))", "  (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))", sfx)
	straySel := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (t0 i64) (l.and w0 (i 7))) (= (c0 b1) (l.eq t0 (i 0)))", "  (= (s i64) (l.sar w0 (i 3))) (= (sel i64) (l.select c0 s (i 5))) (= (sh i64) (l.shl sel (i 3)))", "  (= (rv val) (l.fix.word sh)) (ret rv))))")
	straySar := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (s i64) (l.sar w0 (i 3))) (= (sh i64) (l.shl s (i 3)))", "  (= (rv val) (l.fix.word sh)) (ret rv))))")
	strayLt := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (c b1) (l.lt w0 (i 0))) (= (z i64) (l.zext (type i64) c))", "  (= (sh i64) (l.shl z (i 3))) (= (rv val) (l.fix.word sh)) (ret rv))))")
	gtail := "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)"
	q7 := "(= (hh i64) (l.mulh s0 (i 5270498306774157605))) (= (sh i64) (l.sar hh (i 1))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) "
	q9 := "(= (hh i64) (l.mulh s0 (i 2049638230412172402))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add hh sg)) "
	qmax := alCat("(= (hh i64) (l.mulh s0 (i -9223372036854775799))) (= (v1 i64) (l.add hh s0))", " (= (sh i64) (l.sar v1 (i 59))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg))", " (= (c64 i64) (l.add (i 1152921504606846975) (i 0))) (= (qd i64) (l.mul q c64))")
	qmaxTail := alCat("(= (rm i64) (l.sub s0 qd)) (= (msk i64) (l.sar rm (i 63))) (= (adj i64) (l.and msk c64))", " (= (flr i64) (l.add rm adj)) (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)")
	cps2 := []any{alCons("x", "i64"), alCons("d", "i64")}
	cps2k := []any{alCons("x", "i64"), alCons("d0", "i64")}
	cps1 := []any{alCons("x", "i64")}
	return []any{
		[]any{"w4d-r2-h1-mod-ret-divisor-declines", xaBeLeafStUnify(h1Retd, cps2, "i64"), nil},
		[]any{"w4d-r2-h1-mod-swapped-srem-declines", xaBeLeafStUnify(h1Swap, cps2, "i64"), nil},
		[]any{"w4d-r2-h1-mod-unrelated-srem-declines", xaBeLeafStUnify(h1Unrel, cps2, "i64"), nil},
		[]any{"w4d-r2-h1-mod-3arm-inverted-declines", xaBeLeafStUnify(h13bad, cps2, "i64"), nil},
		[]any{"w4d-r2-h1-mod-3arm-valid-floored-ok", pairp(xaBeLeafStUnify(h13ok, cps2, "i64")), true},
		[]any{
			"w4d-r2-m1-direct-r5u64-stray-select-fail",
			xaBeLeafRwR5u64(xaBeLeafRwOfFnEx(xaBeLeafStFn(straySel, ""), cps1, "i64", map[any]any{})),
			alSym("fail"),
		},
		[]any{
			"w4d-r2-m1-direct-r5u64-stray-sar-fail",
			xaBeLeafRwR5u64(xaBeLeafRwOfFnEx(xaBeLeafStFn(straySar, ""), cps1, "i64", map[any]any{})),
			alSym("fail"),
		},
		[]any{
			"w4d-r2-m1-direct-r5u64-stray-lt-fail",
			xaBeLeafRwR5u64(xaBeLeafRwOfFnEx(xaBeLeafStFn(strayLt, ""), cps1, "i64", map[any]any{})),
			alSym("fail"),
		},
		[]any{
			"w4d-r3-m1-mod7-shlsub-ok",
			pairp(
				xaBeLeafStUnify(
					xaBeLeafStcW4dGmMod(
						"7",
						alCat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"),
						gtail,
					),
					cps2k,
					"i64",
				),
			),
			true,
		},
		[]any{
			"w4d-r3-m1-mod9-shladd-ok",
			pairp(
				xaBeLeafStUnify(
					xaBeLeafStcW4dGmMod(
						"9",
						alCat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"),
						gtail,
					),
					cps2k,
					"i64",
				),
			),
			true,
		},
		[]any{
			"w4d-r3-m1-mod9-shladd-comm-ok",
			pairp(
				xaBeLeafStUnify(
					xaBeLeafStcW4dGmMod(
						"9",
						alCat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add q mk))"),
						gtail,
					),
					cps2k,
					"i64",
				),
			),
			true,
		},
		[]any{
			"w4d-r3-m1-modmax-c64-ok",
			pairp(xaBeLeafStUnify(xaBeLeafStcW4dGmMod("1152921504606846975", qmax, qmaxTail), cps2k, "i64")),
			true,
		},
		[]any{
			"w4d-r3-m1-mod7-shlsub-k2-declines",
			xaBeLeafStUnify(
				xaBeLeafStcW4dGmMod(
					"7",
					alCat(q7, "(= (mk i64) (l.shl q (i 2))) (= (qd i64) (l.sub mk q))"),
					gtail,
				),
				cps2k,
				"i64",
			),
			nil,
		},
		[]any{
			"w4d-r3-m1-mod7-shladd-declines",
			xaBeLeafStUnify(
				xaBeLeafStcW4dGmMod(
					"7",
					alCat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"),
					gtail,
				),
				cps2k,
				"i64",
			),
			nil,
		},
		[]any{
			"w4d-r3-m1-mod7-shlsub-s0-declines",
			xaBeLeafStUnify(
				xaBeLeafStcW4dGmMod(
					"7",
					alCat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk s0))"),
					gtail,
				),
				cps2k,
				"i64",
			),
			nil,
		},
		[]any{
			"w4d-r3-m1-mod7-subswap-declines",
			xaBeLeafStUnify(
				xaBeLeafStcW4dGmMod(
					"7",
					alCat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub q mk))"),
					gtail,
				),
				cps2k,
				"i64",
			),
			nil,
		},
		[]any{
			"w4d-r3-m1-mod9-shlsub-declines",
			xaBeLeafStUnify(
				xaBeLeafStcW4dGmMod(
					"9",
					alCat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"),
					gtail,
				),
				cps2k,
				"i64",
			),
			nil,
		},
		[]any{
			"w4d-r3-l1-gm-1e9-canon-ok",
			pairp(xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380275", "26"), cps2k, "i64")),
			true,
		},
		[]any{
			"w4d-r3-l1-gm-1e9-m-minus1-declines",
			xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380274", "26"), cps2k, "i64"),
			nil,
		},
		[]any{
			"w4d-r3-l1-gm-1e9-m-plus1-declines",
			xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380276", "26"), cps2k, "i64"),
			nil,
		},
		[]any{
			"w4d-r3-l1-gm-1e9-s-minus1-declines",
			xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380275", "25"), cps2k, "i64"),
			nil,
		},
		[]any{
			"w4d-r3-l1-gm-1e9-s-plus1-declines",
			xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380275", "27"), cps2k, "i64"),
			nil,
		},
		[]any{
			"w4d-r3-l1-gm-neg-add-ok",
			pairp(
				xaBeLeafStUnify(
					xaBeLeafStcW4dGmNeg("(= (v1 i64) (l.add hh s0)) (= (sh i64) (l.sar v1 (i 19)))"),
					cps2k,
					"i64",
				),
			),
			true,
		},
		[]any{
			"w4d-r3-l1-gm-neg-noadd-declines",
			xaBeLeafStUnify(xaBeLeafStcW4dGmNeg("(= (sh i64) (l.sar hh (i 19)))"), cps2k, "i64"),
			nil,
		},
	}
}

// Wave 4D path-sensitive `l.select` `'bot` propagation and R5/R5u64 signed `rp` provenance preservation regressions.
func xaBeLeafStcW4dSelRpCases() any {
	selPfx := alCat("(air-module m (func f ((a val) (b val)) -> (val)", " (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", "  (= (c0 b1) (l.ge wa (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le wa (i 800))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge wb (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le wb (i 800))) (br c3 e4 bad))", " (block e4 () (= (z i64) (l.sub wa (i 160))) (= (cz b1) (l.ge z (i 0))) (br cz ok bad))", " (block bad () (= (zz val) (h.const (i 0))) (ret zz))")
	selFw := alCat(selPfx, " (block ok () (= (zf val) (l.fix.word z) (attr tag0 t)) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr val) (l.select cs zf b)) (ret sr))))")
	selShl := alCat(selPfx, " (block ok () (= (y i64) (l.shl z (i 1))) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))")
	selAdd := alCat(selPfx, " (block ok () (= (y i64) (l.add z wb)) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))")
	afw := xaBeLeafStAn(selFw, []any{alCons("a", "tagged-61-signed"), alCons("b", "tagged-61-signed")})
	ashl := xaBeLeafStAn(selShl, []any{alCons("a", "tagged-61-signed"), alCons("b", "tagged-61-signed")})
	aadd := xaBeLeafStAn(selAdd, []any{alCons("a", "tagged-61-signed"), alCons("b", "tagged-61-signed")})
	rpRet := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w))", "  (ret bv))))")
	rpMod := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (d val) (h.const (i 7))) (= (wd i64) (l.val.bits d))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w)) (= (w0 i64) (l.val.bits bv))", "  (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3)))", "  (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))")
	refR5 := func() any {
		r0 := xaBeLeafRwOfFnEx(xaBeLeafStFn(rpRet, ""), []any{alCons("x", "i64")}, "u64", map[any]any{})
		return alPut(r0, "rp", alPut(alGet(r0, "rp"), "w", alSym("signed")))
	}()
	refM := func() any {
		r0 := xaBeLeafRwOfFnEx(xaBeLeafStFn(rpMod, ""), []any{alCons("x", "i64")}, "u64", map[any]any{})
		return alPut(r0, "rp", alPut(alGet(r0, "rp"), "w", alSym("signed")))
	}()
	resM := xaBeLeafRwR5u64(refM)
	return []any{
		[]any{"w4d-sel-bot-fixword-exact-live-arm", xaBeLeafStAv(afw, "ok", "sr"), []any{0, 800, true}},
		[]any{"w4d-sel-bot-shl-exact-live-arm", xaBeLeafStAv(ashl, "ok", "sr"), []any{0, 800, true}},
		[]any{"w4d-sel-bot-add-exact-live-arm", xaBeLeafStAv(aadd, "ok", "sr"), []any{0, 800, true}},
		[]any{"w4d-r5-signed-rp-conflict-declines", xaBeLeafRwR5(refR5, "e"), alSym("fail")},
		[]any{"w4d-r5u64-signed-rp-ret-conflict-declines", xaBeLeafRwR5u64(refR5), alSym("fail")},
		[]any{
			"w4d-r5u64-signed-rp-nonret-preserves-signed",
			((!(alEq(resM, alSym("fail")))) && alEq(alGet(alGet(resM, "rp"), "w"), alSym("signed"))),
			true,
		},
	}
}

// Wave 4E IV unit and adversarial tests: 4-corner `l.mul`, strength-reduced `3*x`, exact 64-bit `l.and`, rule (g)
// loop-invariant `val` step and bounded loop-body accumulator, and 0-threshold widening.
func xaBeLeafStcW4eIvCases() any {
	a1 := xaBeLeafIvNorm(-10, 20, 0, alBigInt("18446744073709551615"), nil)
	b1 := xaBeLeafIvNorm(3, 5, 3, 5, nil)
	m1 := xaBeLeafIvMul(a1, b1, []any{alSym("var"), "a"}, []any{alSym("var"), "b"})
	abig := xaBeLeafIvNorm(0, 4294967296, 0, 4294967296, nil)
	mbig := xaBeLeafIvMul(abig, abig, []any{alSym("var"), "a"}, []any{alSym("var"), "b"})
	u1 := xaBeLeafIvUand(10344, 248)
	u2 := xaBeLeafIvUand(alBigInt("18446744073709551615"), 248)
	srSrc := alCat("(air-module m (func f ((w val)) -> (val)", " (block entry ((w val)) (= (wb i64) (l.val.bits w)) (= (c0 b1) (l.gt wb (i 0))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le wb (i 8000))) (br c1 b2 bad))", " (block b2 () (= (s1 i64) (l.shl wb (i 1))) (= (s3 i64) (l.add s1 wb)) (= (fw val) (l.fix.word s3)) (ret fw))", " (block bad () (ret w))))")
	srAn := xaBeLeafIvAnalyze(
		xaBeLeafStFn(srSrc, ""),
		alPut(map[any]any{}, "w", xaBeLeafIvSeed("tagged-61-signed")),
	)
	srAv := xaBeLeafRwAv(srAn, "b2", []any{alSym("var"), "s3"})
	gSrc := alCat("(air-module m (func f ((w val) (d val)) -> (val)", " (block entry ((w val) (d val)) (= (ww i64) (l.val.bits w)) (= (dw i64) (l.val.bits d))", "  (= (c0 b1) (l.ge ww (i 8))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le ww (i 8000))) (br c1 b2 bad))", " (block b2 () (= (c2 b1) (l.ge dw (i 8))) (br c2 b3 bad))", " (block b3 () (= (c3 b1) (l.le dw (i 64))) (br c3 b4 bad))", " (block b4 () (= (z0 val) (l.fix.word (i 0))) (jump lh z0 z0))", " (block lh ((i val) (rb val)) (= (iw i64) (l.val.bits i)) (= (cl b1) (l.lt iw dw)) (br cl body done))", " (block body () (= (rw i64) (l.val.bits rb)) (= (rn i64) (l.add rw ww)) (= (rb1 val) (l.fix.word rn))", "  (= (in i64) (l.add iw (i 8))) (= (i1 val) (l.fix.word in)) (jump lh i1 rb1))", " (block done () (ret rb)) (block bad () (ret w))))")
	gAn := xaBeLeafIvAnalyze(
		xaBeLeafStFn(gSrc, ""),
		alPut(alPut(map[any]any{}, "w", xaBeLeafIvSeed("tagged-61-signed")), "d", xaBeLeafIvSeed("tagged-61-signed")),
	)
	gAv := xaBeLeafRwAv(gAn, "body", []any{alSym("var"), "rb"})
	return []any{
		[]any{"w4e-iv-mul-4corner-lo", xaBeLeafIvLo(m1), -50},
		[]any{"w4e-iv-mul-4corner-hi", xaBeLeafIvHi(m1), 100},
		[]any{"w4e-iv-mul-overflow-top", xaBeLeafIvHi(mbig), xaBeLeafIvSmax()},
		[]any{"w4e-iv-uand-struct-hdr", u1, 104},
		[]any{"w4e-iv-uand-u64max", u2, 248},
		[]any{"w4e-iv-sr-lin-3x-lo", xaBeLeafIvLo(srAv), 24},
		[]any{"w4e-iv-sr-lin-3x-hi", xaBeLeafIvHi(srAv), 24000},
		[]any{"w4e-iv-rule-g-inv-val-lo", xaBeLeafIvLo(gAv), 0},
		[]any{"w4e-iv-rule-g-inv-val-hi", (xaBeLeafIvHi(gAv) <= 64000), true},
	}
}

// Wave 4E AIR rewrite unit and adversarial tests: R3-eq ret-select, R7b nested select, R5s struct/pair SRA, R8nc
// profitability, and R9g guarded division W2 injection.
func xaBeLeafStcW4eRwCases() any {
	r5sOk := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val))", "  (= (s val) (h.const (sym __struct_demo/pair2)))", "  (= (p ptr) (l.alloc (i 40) (i 10344)))", "  (l.store (type i64) p (i 8) (i 3))", "  (l.store (type val) p (i 16) s)", "  (l.store (type val) p (i 24) x)", "  (l.store (type val) p (i 32) x)", "  (= (b val) (l.tag p (i 5)))", "  (= (h i64) (l.load (type i64) b (i -5)))", "  (= (hm i64) (l.and h (i 248)))", "  (= (hc b1) (l.eq hm (i 104)))", "  (br hc ok err))", " (block ok () (= (v val) (l.load (type val) b (i 19))) (ret v))", " (block err () (trap (sym type)))))")
	r5sEsc := alCat("(air-module m (func f ((x val) (dst val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val) (dst val))", "  (= (p ptr) (l.alloc (i 24) (i 6152)))", "  (l.store (type val) p (i 8) x)", "  (l.store (type val) p (i 16) dst)", "  (= (b val) (l.tag p (i 1)))", "  (= (r val) (call.rt (sym rt_b_cons) b dst))", "  (ret r))))")
	r9gSrc := alCat("(air-module m (func f ((a val) (b val)) -> (val) (attrs (effects trap div noreturn))", " (block entry ((a val) (b val))", "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))", "  (= (au i64) (l.sar aw (i 3))) (= (bu i64) (l.sar bw (i 3)))", "  (= (q i64) (l.sdiv au bu))", "  (= (qs i64) (l.shl q (i 3))) (= (rv val) (l.fix.word qs)) (ret rv))))")
	r8ncStub := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 0))) (br c e1 b1))", " (block e1 () (= (v1 val) (h.const (i -1))) (jump jn v1))", " (block b1 () (= (c2 b1) (l.gt w (i 80))) (br c2 e2 slow))", " (block e2 () (= (v2 val) (h.const (i -2))) (jump jn v2))", " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))", " (block jn ((rv val)) (ret rv))))")
	r8ncGood := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 80))) (br c fast slow))", " (block fast () (= (r val) (l.fix.word w)) (ret r))", " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))))")
	r7bNest := alCat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val))", "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))", "  (= (c1 b1) (l.eq aw (i 8))) (= (c2 b1) (l.eq bw (i 8)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (s1 val) (l.select c1 vt vn)) (= (w1 i64) (l.val.bits s1))", "  (= (s2 i64) (l.select c2 w1 (i 7)))", "  (= (c3 b1) (l.ne s2 (i 7)))", "  (= (r i64) (l.select c3 (i 8) (i 0))) (= (rv val) (l.fix.word r)) (ret rv))))")
	r7bSib := alCat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (xw i64) (l.val.bits x))", "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))", "  (= (sib i64) (l.select d (i 15) (i 7)))", "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))", "  (= (rv val) (l.select test vt vn)) (ret rv))))")
	r7bSibRw := xaBeLeafRwR7b(xaBeLeafRwOfFnEx(xaBeLeafStFn(r7bSib, ""), []any{alCons("x", "i64")}, "bool", map[any]any{}))
	r7bSibShr := alCat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (xw i64) (l.val.bits x))", "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))", "  (= (sib i64) (l.select d (i 15) (i 7)))", "  (= (ext b1) (l.eq sib (i 15)))", "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))", "  (= (rv val) (l.select test vt vn)) (ret rv))))")
	r7bSibShrRef := xaBeLeafRwOfFnEx(xaBeLeafStFn(r7bSibShr, ""), []any{alCons("x", "i64")}, "bool", map[any]any{})
	r5sBadHdr := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (p ptr) (l.alloc (i 24) (i 6160)))", "  (l.store (type val) p (i 8) x) (l.store (type val) p (i 16) x)", "  (= (b val) (l.tag p (i 5))) (= (v val) (l.load (type val) b (i 3))) (ret v))))")
	r5uRef := xaBeLeafRwOfFnEx(
		xaBeLeafStFn(
			alCat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val))", "  (= (neg val) (h.const -4611686018427387904))", "  (= (pos val) (h.const 18446744073709551615))", "  (jump jn neg))", " (block jn ((p val)) (ret p))))"),
			"",
		),
		[]any{alCons("a", "i64"), alCons("b", "i64")},
		"i64",
		map[any]any{},
	)
	r5uCm := alPut(alPut(map[any]any{}, "a", alSym("s")), "b", alSym("u"))
	ivMixF := xaBeLeafStFn(
		alCat("(air-module m (func f ((side b1) (d i64)) -> (i64)", " (block entry ((side b1) (d i64)) (jump h (i 0) (i 0)))", " (block h ((i i64) (q i64)) (= (c b1) (l.lt i (i 4))) (br c body done))", " (block body () (br side a b))", " (block a () (= (i1 i64) (l.add i (i 1))) (= (q1 i64) (l.add q d)) (jump h i1 q1))", " (block b () (= (d2 i64) (l.and i (i 1))) (= (i2 i64) (l.add i (i 1))) (= (q2 i64) (l.add q d2)) (jump h i2 q2))", " (block done () (ret q))))"),
		"",
	)
	ivMixCfg := xaBeLeafIvCfg(ivMixF)
	ivMixRpo := xaBeLeafIvRpo(ivMixCfg)
	ivMixIdom := xaBeLeafIvIdom(ivMixCfg, ivMixRpo, xaBeLeafIvRpoPos(ivMixRpo, 0, map[any]any{}))
	ivMixLoops := xaBeLeafIvLoops(ivMixCfg, ivMixRpo, ivMixIdom, map[any]any{})
	ivMixGs := alGet(alGet(ivMixLoops, alGet(alGet(ivMixCfg, "bidx"), "h")), "g")
	ivMixPs := alTail(nth(2, alHead(ivMixGs)))
	return []any{
		[]any{
			"w4e-r5s-struct-sra-ok",
			pairp(xaBeLeafStUnify(r5sOk, []any{alCons("x", "i64")}, "i64")),
			true,
		},
		[]any{
			"w4e-r5s-escaping-alloc-declines",
			xaBeLeafStUnify(r5sEsc, []any{alCons("x", "i64"), alCons("dst", "i64")}, "i64"),
			nil,
		},
		[]any{
			"w4e-r5s-bad-hdr-declines",
			xaBeLeafRwR5s(
				xaBeLeafRwOfFnEx(xaBeLeafStFn(r5sBadHdr, ""), []any{alCons("x", "i64")}, "i64", map[any]any{}),
				"p",
			),
			alSym("fail"),
		},
		[]any{
			"w4e-r9g-unwitnessed-sdiv-ok",
			pairp(xaBeLeafStUnify(r9gSrc, []any{alCons("a", "i64"), alCons("b", "i64")}, "i64")),
			true,
		},
		[]any{
			"w4e-r8nc-neg-phi-stub-declines",
			xaBeLeafStUnify(r8ncStub, []any{alCons("x", "i64")}, "i64"),
			nil,
		},
		[]any{
			"w4e-r8nc-good-fastpath-ok",
			pairp(xaBeLeafStUnify(r8ncGood, []any{alCons("x", "i64")}, "i64")),
			true,
		},
		[]any{
			"w4e-r7b-nested-select-ok",
			pairp(xaBeLeafStUnify(r7bNest, []any{alCons("a", "i64"), alCons("b", "i64")}, "i64")),
			true,
		},
		[]any{
			"w4e-r7b-sib-sel-rewrites-arms-to-01",
			xaAirInstArgs(xaBeLeafRwDinst(r7bSibRw, "sib")),
			[]any{[]any{alSym("var"), "d"}, []any{alSym("imm-i"), 1}, []any{alSym("imm-i"), 0}},
		},
		[]any{
			"w4e-r7b-sib-multiuse-declines",
			xaBeLeafRwBoolSelOpP(r7bSibShrRef, []any{"sel"}, []any{alSym("var"), "sib"}, "sw"),
			nil,
		},
		[]any{
			"w4e-r5u64a-jpreds-s-into-u-declines",
			xaBeLeafRwR5u64aJpredsOkP(
				r5uRef,
				[]any{[]any{"entry", alSym("jump"), []any{[]any{alSym("var"), "a"}}}},
				map[any]any{},
				r5uCm,
				alSym("u"),
			),
			nil,
		},
		[]any{
			"w4e-r5u64a-jpreds-u-into-s-declines",
			xaBeLeafRwR5u64aJpredsOkP(
				r5uRef,
				[]any{[]any{"entry", alSym("jump"), []any{[]any{alSym("var"), "b"}}}},
				map[any]any{},
				r5uCm,
				alSym("s"),
			),
			nil,
		},
		[]any{
			"w4e-r5u64a-jpreds-neg-bigint-into-u-declines",
			xaBeLeafRwR5u64aJpredsOkP(
				r5uRef,
				[]any{[]any{"entry", alSym("jump"), []any{[]any{alSym("var"), "neg"}}}},
				map[any]any{},
				r5uCm,
				alSym("u"),
			),
			nil,
		},
		[]any{
			"w4e-r5u64a-jpreds-uconst-into-s-declines",
			xaBeLeafRwR5u64aJpredsOkP(
				r5uRef,
				[]any{[]any{"entry", alSym("jump"), []any{[]any{alSym("var"), "pos"}}}},
				map[any]any{},
				r5uCm,
				alSym("s"),
			),
			nil,
		},
		[]any{
			"w4e-r5u64a-jpreds-same-sort-ok",
			xaBeLeafRwR5u64aJpredsOkP(
				r5uRef,
				[]any{[]any{"entry", alSym("jump"), []any{[]any{alSym("var"), "b"}}}},
				map[any]any{},
				r5uCm,
				alSym("u"),
			),
			true,
		},
		[]any{
			"w4e-iv-ruleg-mixed-latch-distinct-ids",
			(!(alHead(nth(0, ivMixPs)) == alHead(nth(1, ivMixPs)))),
			true,
		},
	}
}

// Wave 4E MIR verifier unit and adversarial tests: coinductive loop-invariant wwalk/zwalk, private spill-slot wwalk,
// rax dividend-load exemption in b1, peephole-inverted `je` fallthrough in sdiv-ex, op 142 private immediate spill,
// and 16B leaf fast-entry alignment.
func xaBeLeafStcW4eMirCases() any {
	wits := []any{[]any{"d1", alSym("w2")}}
	witsS := []any{alCons("d1", alCons(alSym("w2"), true))}
	loopOk := []any{
		[]any{0, ".L0"},
		[]any{28, 12, 12},
		[]any{5, "e", ".Lb"},
		[]any{0, ".Lh"},
		[]any{1, 11, 12},
		[]any{4, 0, -1},
		[]any{163, 2, 2},
		[]any{
			65,
			11,
			[]any{
				alSym("xa-div"),
				"d1",
				alCons(alSym("imm"), alBigInt("18446744073709551615")),
				alCons(alSym("gpr"), 12),
			},
		},
		[]any{5, "ne", ".Lh"},
		[]any{21},
		[]any{0, ".Lb"},
		[]any{21},
	}
	loopBad := []any{
		[]any{0, ".L0"},
		[]any{28, 12, 12},
		[]any{5, "e", ".Lb"},
		[]any{0, ".Lh"},
		[]any{1, 11, 12},
		[]any{4, 0, -1},
		[]any{163, 2, 2},
		[]any{
			65,
			11,
			[]any{
				alSym("xa-div"),
				"d1",
				alCons(alSym("imm"), alBigInt("18446744073709551615")),
				alCons(alSym("gpr"), 12),
			},
		},
		[]any{12, 12, 1},
		[]any{28, 8, 8},
		[]any{5, "ne", ".Lh"},
		[]any{21},
		[]any{0, ".Lb"},
		[]any{21},
	}
	raxOk := []any{
		[]any{0, ".L0"},
		[]any{28, 0, 0},
		[]any{5, "e", ".Lb"},
		[]any{1, 11, 0},
		[]any{4, 0, -1},
		[]any{163, 2, 2},
		[]any{
			65,
			11,
			[]any{
				alSym("xa-div"),
				"d1",
				alCons(alSym("imm"), alBigInt("18446744073709551615")),
				alCons(alSym("gpr"), 0),
			},
		},
		[]any{21},
		[]any{0, ".Lb"},
		[]any{21},
	}
	jeOk := []any{
		[]any{0, ".L0"},
		[]any{28, 8, 8},
		[]any{5, "e", ".Lb"},
		[]any{1, 0, 7},
		[]any{1, 2, 8},
		[]any{1, 11, 2},
		[]any{10, 2, -1},
		[]any{5, "ne", ".Lok"},
		[]any{4, 2, -9223372036854775808},
		[]any{22, 0, 2},
		[]any{5, "e", ".Lovf"},
		[]any{0, ".Lok"},
		[]any{52},
		[]any{66, 11, []any{alSym("xa-div"), "d1", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)}},
		[]any{21},
		[]any{0, ".Lovf"},
		[]any{21},
		[]any{0, ".Lb"},
		[]any{21},
	}
	jeBad := []any{
		[]any{0, ".L0"},
		[]any{28, 8, 8},
		[]any{5, "e", ".Lb"},
		[]any{1, 0, 7},
		[]any{1, 2, 8},
		[]any{1, 11, 2},
		[]any{10, 2, -1},
		[]any{5, "ne", ".Lok"},
		[]any{4, 2, 0},
		[]any{22, 0, 2},
		[]any{5, "e", ".Lovf"},
		[]any{0, ".Lok"},
		[]any{52},
		[]any{66, 11, []any{alSym("xa-div"), "d1", alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 2)}},
		[]any{21},
		[]any{0, ".Lovf"},
		[]any{21},
		[]any{0, ".Lb"},
		[]any{21},
	}
	spOk := []any{
		[]any{0, ".L0"},
		[]any{28, 7, 7},
		[]any{5, "e", ".Lb"},
		[]any{3, 5, -16, 7},
		[]any{2, 11, 5, -16},
		[]any{4, 0, 10},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "d1", alCons(alSym("imm"), 10), alCons(alSym("mem"), -16)}},
		[]any{21},
		[]any{0, ".Lb"},
		[]any{21},
	}
	spBad := []any{
		[]any{0, ".L0"},
		[]any{28, 7, 7},
		[]any{5, "e", ".Lb"},
		[]any{3, 5, -16, 7},
		[]any{142, 5, -16, 0},
		[]any{2, 11, 5, -16},
		[]any{4, 0, 10},
		[]any{163, 2, 2},
		[]any{65, 11, []any{alSym("xa-div"), "d1", alCons(alSym("imm"), 10), alCons(alSym("mem"), -16)}},
		[]any{21},
		[]any{0, ".Lb"},
		[]any{21},
	}
	mo := []any{nil, -48, -8, nil}
	return []any{
		[]any{"w4e-mir-loop-inv-wwalk-ok", xaBeX64LeafDivOkP(loopOk, wits, nil), true},
		[]any{"w4e-mir-loop-mutated-wwalk-rejects", xaBeX64LeafDivOkP(loopBad, wits, nil), nil},
		[]any{"w4e-mir-rax-divisor-b1-ok", xaBeX64LeafDivOkP(raxOk, wits, nil), true},
		[]any{"w4e-mir-sdiv-je-fallthrough-ok", xaBeX64LeafDivOkP(jeOk, wits, nil), true},
		[]any{"w4e-mir-sdiv-je-wrong-imm-rejects", xaBeX64LeafDivOkP(jeBad, wits, nil), nil},
		[]any{"w4e-mir-spill-slot-wwalk-ok", xaBeX64LeafDivOkP(spOk, wits, nil), true},
		[]any{"w4e-mir-spill-slot-clobbered-rejects", xaBeX64LeafDivOkP(spBad, wits, nil), nil},
		[]any{"w4e-mir-op142-priv-spill-ok", xaBeX64LeafSpillP([]any{142, 5, -40, 800}, mo), true},
		[]any{"w4e-mir-op142-pos-slot-rejects", xaBeX64LeafSpillP([]any{142, 5, 16, 800}, mo), nil},
		[]any{"w4e-mir-op142-pre-ok", xaBeX64LeafPreInsExP([]any{142, 5, -40, 800}, -48, -8), true},
		[]any{
			"w4e-mir-op142-remap-ok",
			xaBeX64LeafRemapSpills([]any{[]any{142, 5, -40, 800}}, -16, nil),
			[]any{[]any{142, 5, -56, 800}},
		},
		[]any{
			"w4e-mir-zwalk-sar-loop-ok",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 7, 7},
					[]any{5, "e", ".Lb"},
					[]any{0, ".Lh"},
					[]any{1, 11, 7},
					[]any{36, 11, 3},
					[]any{4, 0, -1},
					[]any{163, 2, 2},
					[]any{
						65,
						11,
						[]any{
							alSym("xa-div"),
							"d1",
							alCons(alSym("imm"), alBigInt("18446744073709551615")),
							alCons(alSym("gpr"), 11),
						},
					},
					[]any{11, 7, 16},
					[]any{5, "ne", ".Lh"},
					[]any{21},
					[]any{0, ".Lb"},
					[]any{21},
				},
				witsS,
				[]any{7},
			),
			true,
		},
		[]any{
			"w4e-mir-zwalk-sar-loop-unaligned-rejects",
			xaBeX64LeafDivOkP(
				[]any{
					[]any{0, ".L0"},
					[]any{28, 7, 7},
					[]any{5, "e", ".Lb"},
					[]any{0, ".Lh"},
					[]any{1, 11, 7},
					[]any{36, 11, 3},
					[]any{4, 0, -1},
					[]any{163, 2, 2},
					[]any{
						65,
						11,
						[]any{
							alSym("xa-div"),
							"d1",
							alCons(alSym("imm"), alBigInt("18446744073709551615")),
							alCons(alSym("gpr"), 11),
						},
					},
					[]any{11, 7, 1},
					[]any{5, "ne", ".Lh"},
					[]any{21},
					[]any{0, ".Lb"},
					[]any{21},
				},
				witsS,
				[]any{7},
			),
			nil,
		},
		[]any{
			"w4e-a64-slot-partial-overlap-detected",
			xaBeA64LeafSlotWrittenP([]any{alSym("stur-x"), 0, 29, -20}, -16),
			true,
		},
		[]any{
			"w4e-a64-slot-disjoint-not-written",
			xaBeA64LeafSlotWrittenP([]any{alSym("stur-x"), 0, 29, -24}, -16),
			nil,
		},
	}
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
					xaAppendFast(
						xaBeLeafStcT9Cases(),
						xaAppendFast(
							xaBeLeafStcT15bCases(),
							xaAppendFast(
								xaBeLeafStcW4a2B0Cases(),
								xaAppendFast(
									xaBeLeafStcW4a2SpCases(),
									xaAppendFast(
										xaBeLeafStcW4a2R2Cases(),
										xaAppendFast(
											xaBeLeafStcCshCases(),
											xaAppendFast(
												xaBeLeafStcW4a3ClsCases(),
												xaAppendFast(
													xaBeLeafStcW4a3MirCases(),
													xaAppendFast(
														xaBeLeafStcW4a3R2Cases(),
														xaAppendFast(
															xaBeLeafStcW4a3R3AsmCases(),
															xaAppendFast(
																xaBeLeafStcW4a3R3MirCases(),
																xaAppendFast(
																	xaBeLeafStcW4a3R4AsmCases(),
																	xaAppendFast(
																		xaBeLeafStcW4cAirCases(),
																		xaAppendFast(
																			xaBeLeafStcW4cMirCases(),
																			xaAppendFast(
																				xaBeLeafStcW4dAirCases(),
																				xaAppendFast(
																					xaBeLeafStcW4dIvCases(),
																					xaAppendFast(
																						xaBeLeafStcW4dR2IvCases(),
																						xaAppendFast(
																							xaBeLeafStcW4dR2RwCases(),
																							xaAppendFast(
																								xaBeLeafStcW4dSelRpCases(),
																								xaAppendFast(
																									xaBeLeafStcW4eIvCases(),
																									xaAppendFast(xaBeLeafStcW4eRwCases(), xaBeLeafStcW4eMirCases()),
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
				),
			),
		),
		0,
	)))
}

