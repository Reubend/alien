// [Alien pure view (go) | 51 fns, 0 structs | 14 effectful]
// effects: sys-exec=6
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
func alValues(xs ...any) []any { return xs }

// Self-test helper appending an x86-64 RIP-relative instruction prefix, 4-byte placeholder, and TEXT_REL32 record.
func xalEmitRip(codeRev XalStrlist, relsRev []XalIntstrpair, curLen int64, pfxBytes string, sym string) (any, any, any) {
	plen := alLen(pfxBytes)
	relOff := alWrap((curLen + plen))
	nc := alCons(bytesU32(0), alCons(pfxBytes, codeRev))
	nr := alCons(alCons(relOff, sym), relsRev)
	return nc, nr, alWrap((relOff + 4))
}

// Self-test helper appending literal machine code bytes to the synthetic object code buffer.
func xalEmitRaw(codeRev XalStrlist, curLen int64, b string) (any, any) {
	return alCons(b, codeRev), alWrap((curLen + alLen(b)))
}

// Construct a synthetic x86-64 XaoObject verifying global bounds, exports table, and cross-object relocations (returns exit code 42).
func xalSelfTestBuildObj2() []any {
	return xalBinds(
		((c1(r1, l1))(xalEmitRip(nil, nil, 0, xalBytesOf([]any{72, 141, 5}), "xg_const_val")))(
			c2(l2)(xalEmitRaw(c1, l1, xalBytesOf([]any{72, 199, 0, 10, 0, 0, 0}))),
			(c3(r3, l3))(xalEmitRip(c2, r1, l2, xalBytesOf([]any{72, 141, 5}), "xm_mut_accum")),
			c4(l4)(xalEmitRaw(c3, l3, xalBytesOf([]any{72, 199, 0, 2, 0, 0, 0, 195}))),
		),
		func() any {
			pad := xalAlignPad(l4, 16)
			c5 := func() any { if (pad > 0) { return alCons(xalNops(pad), c4) }; return c4 }()
			fnOff := alWrap((l4 + pad))
			return xalBinds(
				((c6(r6, l6))(xalEmitRip(c5, r3, fnOff, xalBytesOf([]any{72, 141, 53}), "obj2_glob_bounds")))(
					c7(l7)(xalEmitRaw(c6, l6, xalBytesOf([]any{72, 139, 6, 72, 59, 70, 8, 116, 6, 184, 91, 0, 0, 0, 195}))),
					(c8(r8, l8))(xalEmitRip(c7, r6, l7, xalBytesOf([]any{72, 141, 21}), "xg_const_val")),
					c9(l9)(
						xalEmitRaw(
							c8,
							l8,
							xalBytesOf(
								[]any{
									72,
									59,
									86,
									8,
									115,
									6,
									184,
									92,
									0,
									0,
									0,
									195,
									72,
									59,
									86,
									16,
									114,
									6,
									184,
									92,
									0,
									0,
									0,
									195,
								},
							),
						),
					),
					c10(l10)(
						xalEmitRaw(
							c9,
							l9,
							xalBytesOf([]any{72, 139, 70, 16, 72, 59, 70, 24, 116, 6, 184, 93, 0, 0, 0, 195}),
						),
					),
					(c11(r11, l11))(xalEmitRip(c10, r8, l10, xalBytesOf([]any{72, 141, 13}), "xm_mut_accum")),
					c12(l12)(
						xalEmitRaw(
							c11,
							l11,
							xalBytesOf(
								[]any{
									72,
									59,
									78,
									24,
									115,
									6,
									184,
									94,
									0,
									0,
									0,
									195,
									72,
									59,
									78,
									32,
									114,
									6,
									184,
									94,
									0,
									0,
									0,
									195,
								},
							),
						),
					),
					c13(l13)(
						xalEmitRaw(
							c12,
							l12,
							xalBytesOf([]any{72, 139, 70, 32, 72, 59, 70, 40, 116, 6, 184, 95, 0, 0, 0, 195}),
						),
					),
					(c14(r14, l14))(xalEmitRip(c13, r11, l13, xalBytesOf([]any{76, 139, 5}), "obj2_exports_ref")),
					c15(l15)(xalEmitRaw(c14, l14, xalBytesOf([]any{77, 139, 0}))),
					(c16(r16, l16))(xalEmitRip(c15, r14, l15, xalBytesOf([]any{76, 141, 13}), "obj2_name_cstr")),
					c17(l17)(
						xalEmitRaw(
							c16,
							l16,
							xalBytesOf([]any{77, 57, 200, 116, 6, 184, 99, 0, 0, 0, 195, 72, 139, 2, 72, 3, 1}),
						),
					),
					(c18(r18, l18))(xalEmitRip(c17, r16, l17, xalBytesOf([]any{76, 139, 5}), "rt_ptr_to_obj2")),
					c19(_l19)(xalEmitRaw(c18, l18, xalBytesOf([]any{73, 3, 0, 195}))),
				),
				func() any {
					cdata := bytesConcat([]any{bytesU64(30), bytesU64(0), "mock-fn", bytesByte(0), bytesU64(0), xalZeros(48)})
					return xalBuildObj(
						"o_mock2_",
						"init_obj2",
						nil,
						bytesConcat(reverse(c19)),
						[]any{alCons("init_obj2", 0), alCons("obj2_get_exit_code", fnOff)},
						reverse(r18),
						bytesU64(0),
						[]any{alCons("xg_const_val", 0)},
						bytesU64(0),
						[]any{alCons("xm_mut_accum", 0)},
						cdata,
						[]any{
							alCons("obj2_cval", 0),
							alCons("obj2_clo_ptr", 8),
							alCons("obj2_name_cstr", 16),
							alCons("obj2_exports_ref", 24),
							alCons("obj2_glob_bounds", 32),
						},
						[]any{
							alCons(8, "obj2_get_exit_code"),
							alCons(24, "xa_exports_table"),
							alCons(32, "xa_user_globals_start"),
							alCons(40, "xa_const_globals_start"),
							alCons(48, "xa_const_globals_end"),
							alCons(56, "xa_mut_globals_start"),
							alCons(64, "xa_mut_globals_end"),
							alCons(72, "xa_user_globals_end"),
						},
						[]any{[]any{"mock-fn", "obj2_clo_ptr", "obj2_name_cstr", 0}},
					)
				}(),
			)
		}(),
	)
}

// Check lexical scanning, extern serialization and splice reference tracking.
// local
func xalStSigsReader() *string {
	sample := bytesConcat(
		[]any{
			"; comment (def fake (x) x)\n",
			"(def g-str () \"(def in-str (a) a)\")\n",
			"'(def quoted-fn (q) q)\n",
			"'\"str-clears-quote\" (def after-str (s) s)\n",
			"(defun add-two ; inline comment\n",
			"  (a b) (+ a b *ext-g* (ext-fn a)))\n",
			"(def- helper () nil)\n",
			"(def zero-nil nil 7)\n",
		},
	)
	sig := xalScanSigs(sample)
	df := alAt(sig, 0)
	ldf := alAt(sig, 1)
	refs := alAt(sig, 3)
	var extE0 XalStranypair = alCons("ext-fn", 1)
	var extE1 XalStranypair = alCons("mut", alCons(1, 1))
	var extE2 XalStranypair = alCons("log1", alCons(1, alCons(0, 1)))
	var extE3 XalStranypair = alCons("um", alCons(2, alCons(1, 257)))
	extStr := xalFormatExterns([]any{extE0, extE1, extE2, extE3})
	if (!((alLen(df) == 4) &&
		(alGet(df, "g-str") == 0) &&
		(alGet(df, "after-str") == 1) &&
		(alGet(df, "add-two") == 2) &&
		(alGet(df, "zero-nil") == 0))) {
		return "Self-test failed: bad defuns map"
	} else if (!((alLen(ldf) == 1) && (alGet(ldf, "helper") == 0))) {
		return "Self-test failed: bad local-defuns map"
	} else if (!(alHas(refs, "*ext-g*") && alHas(refs, "ext-fn"))) {
		return "Self-test failed: missing referenced_syms"
	} else if (alHas(refs, "fake") || alHas(refs, "in-str")) {
		return "Self-test failed: comment or string leaked into referenced_syms"
	} else if alHas(df, "quoted-fn") {
		return "Self-test failed: quoted-fn wrongly recorded as defun"
	} else if (!(alEqual(extStr, "((\"ext-fn\" . 1) (\"mut\" 1 . 1) (\"log1\" 1 0 . 1) (\"um\" 2 1 . 257))\n"))) {
		return alCat("Self-test failed: bad format-externs: ", extStr)
	} else if alTruthy(func() any {
		evilNm := "z . 0)) ((xif-sig \"id-vec\" 1 (def id-vec (v) -> !vec nil))) ;"
		evilExt := xalFormatExterns([]any{alCons(evilNm, 0)})
		parsedE := parseLisp(evilExt)
		return (!(pairp(parsedE) &&
			(alTail(parsedE) == nil) &&
			pairp(alHead(parsedE)) &&
			(alTail(alHead(parsedE)) == nil) &&
			alEqual(alHead(alHead(alHead(parsedE))), evilNm) &&
			(alTail(alHead(alHead(parsedE))) == 0)))
	}()) {
		return "Self-test failed: xal-format-externs did not neutralize symbol injection"
	} else if (!(alHas(alAt(xalScanSigs("(def f (xs) `(1 ,@xs))\n"), 3), "xa-std-proper-list-p"))) {
		return "Self-test failed: ,@ splice scanner missed xa-std-proper-list-p ref"
	} else if (!(alTruthy(xalIsIntSlice("99999999999999999999", 0, 20)))) {
		return "Self-test failed: BigInt token should scan as integer"
	} else {
		return nil
	}
}

// Check module export visibility, imports and CLI numeric bounds.
// local
func xalStSigsModule() *string {
	modSample := bytesConcat(
		[]any{
			"(import base)\n",
			"(module util.math (export add typed)\n",
			"  (import helper :as h)\n",
			"  (def- priv (x) x)\n",
			"  (def unexp () 1)\n",
			"  (def add (a b) (+ a b))\n",
			"  (def typed ((x i64) (y (vec i64))) -> i64 (+ x 1)))\n",
		},
	)
	msig := xalScanSigs(modSample)
	mdf := alAt(msig, 0)
	mldf := alAt(msig, 1)
	mimps := alAt(msig, 4)
	if (!((alLen(mdf) == 2) &&
		(alGet(mdf, "util.math/add") == 2) &&
		(alGet(mdf, "util.math/typed") == 2))) {
		return "Self-test failed: bad module exported defuns map"
	} else if (!((alLen(mldf) == 2) &&
		(alGet(mldf, "util.math/priv") == 1) &&
		(alGet(mldf, "util.math/unexp") == 0))) {
		return "Self-test failed: bad module local-defuns map"
	} else if (!(alHas(mimps, "base") && alHas(mimps, "helper"))) {
		return "Self-test failed: missing module imports"
	} else if alTruthy(func() any {
		_, okOv := xalParseIntSlice("99999999999999999999", 0, 20)
		return okOv
	}()) {
		return "Self-test failed: integer overflow was not rejected"
	} else if (xalErrOf(xalParseCli([]any{"--workers", "65"}, xalDefaultCliOpts())) == nil) {
		return "Self-test failed: --workers 65 was not rejected"
	} else if (xalErrOf(xalParseCli([]any{"--bss-size", "268435457"}, xalDefaultCliOpts())) == nil) {
		return "Self-test failed: --bss-size > 256MiB was not rejected"
	} else {
		return nil
	}
}

// Check that private sibling-module definitions do not hide cross-module externs.
// local
func xalStSigsPrivacy() *string {
	sumMm := xalScanSummary(
		"(module m (def helper () 99))\n(module n (export g) (def g () (helper)))\n",
		72,
		1,
		"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
	)
	sumMmLoc := xalScanSummary(
		"(module m (def helper () 99) (def f () (helper)))\n",
		50,
		1,
		"bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb",
	)
	hlpTok := alCat(bytesU32(6), "helper")
	if ((stringFind(alAt(sumMm, 5), hlpTok, 0) < 0) ||
		(stringFind(alAt(sumMmLoc, 5), hlpTok, 0) >= 0) ||
		(stringFind(alAt(sumMmLoc, 10), hlpTok, 0) < 0)) {
		return "Self-test failed: cross-module top-level extern hidden by sibling module def"
	} else {
		return nil
	}
}

// Check declaration-key invalidation and XSG8 round-trip of declaration keys and pruned refs.
// local
func xalStSigsCache() *string {
	sA1 := alAt(xalScanSigs("(struct pt (x i64))\n"), 7)
	sA2 := alAt(xalScanSigs("(struct pt (x i64) (y i64))\n"), 7)
	sB1 := alAt(xalScanSigs("(data box (Box (v i64)))\n"), 7)
	sB2 := alAt(xalScanSigs("(data box (Box (v i64)) Empty)\n"), 7)
	sC1 := alAt(xalScanSigs("(defmacro m (x) x)\n"), 7)
	sC2 := alAt(xalScanSigs("(defmacro m (x) (+ x 1))\n"), 7)
	sD1 := alAt(xalScanSigs("(module foo (export a) (import b :only (x) :as c) (def a () 1))\n"), 7)
	sD2 := alAt(xalScanSigs("(module foo (export a) (import b :only (x y) :as c) (def a () 1))\n"), 7)
	sD3 := alAt(xalScanSigs("(module foo (export a) (import b :only (x) :as d) (def a () 1))\n"), 7)
	sD4 := alAt(xalScanSigs("(module foo (export a e) (import b :only (x) :as c) (def a () 1))\n"), 7)
	cmap0 := alPut(map[any]any{}, "u.aln", xalScanSummary(
		"(struct pt (x i64))\n(def f () 1)\n",
		30,
		7,
		"0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef",
	))
	blob := xalEncSigEntries([]any{"u.aln"}, cmap0, []any{bytesU32(1), "XSG8"})
	cmap1 := xalDecSigEntries(blob, 8, alLen(blob), 1, map[any]any{})
	fTok := alCat(bytesU32(1), "f")
	if (alEqual(sA1, sA2) ||
		alEqual(sB1, sB2) ||
		alEqual(sC1, sC2) ||
		alEqual(sD1, sD2) ||
		alEqual(sD1, sD3) ||
		alEqual(sD1, sD4) ||
		(!(alEqual(alAt(alGet(cmap1, "u.aln"), 7), sA1))) ||
		(stringFind(alAt(alGet(cmap1, "u.aln"), 10), fTok, 0) < 0)) {
		return "Self-test failed: XSG8 decl signature or pruned-refs round-trip mismatch"
	} else {
		return nil
	}
}

// Check extraction, visibility and serialization of unique parameter masks.
// local
func xalStSigsUnique() *string {
	sumU := xalScanSummary(
		"(def mut ((v !vec)) -> !vec v)\n",
		31,
		1,
		"1111111111111111111111111111111111111111111111111111111111111111",
	)
	sumS := xalScanSummary(
		"(def mut ((v vec)) -> vec v)\n",
		30,
		1,
		"2222222222222222222222222222222222222222222222222222222222222222",
	)
	umapU := xalUnpackU64Map(alAt(sumU, 8))
	umapS := xalUnpackU64Map(alAt(sumS, 8))
	extU := xalFormatExterns([]any{alCons("mut", xalExtSigVal("mut", 1, umapU, map[any]any{}))})
	extS := xalFormatExterns([]any{alCons("mut", xalExtSigVal("mut", 1, umapS, map[any]any{}))})
	sumM := xalScanSummary(
		"(def mfn ((a i64) (b !i64-vec) (c (vec i64)) (d !map (> (len d) 0))) -> i64 0)\n",
		79,
		1,
		"3333333333333333333333333333333333333333333333333333333333333333",
	)
	umapM := xalUnpackU64Map(alAt(sumM, 8))
	sumMod := xalScanSummary(
		"(module um (export mu) (def mu ((v !vec)) -> !vec v) (def hu ((v !vec)) v))\n",
		73,
		1,
		"4444444444444444444444444444444444444444444444444444444444444444",
	)
	umapMod := xalUnpackU64Map(alAt(sumMod, 8))
	if ((!(alEqual(alGet(umapU, "mut"), 1))) ||
		alHas(umapS, "mut") ||
		alEqual(alAt(sumU, 7), alAt(sumS, 7)) ||
		(!(alEqual(alGet(umapM, "mfn"), 10))) ||
		(!(alEqual(alGet(umapMod, "um/mu"), 1))) ||
		alHas(umapMod, "um/hu")) {
		return "Self-test failed: !unique umask extraction or hash invalidation"
	} else if ((!(alEqual(extU, "((\"mut\" 1 . 1))\n"))) || (!(alEqual(extS, "((\"mut\" . 1))\n")))) {
		return alCat("Self-test failed: !unique externs formatting: ", extU, " / ", extS)
	} else {
		return nil
	}
}

// Check effect masks, foreign declarations and XSG8 capability round-trip.
// local
func xalStSigsEffects() *string {
	sumC0 := xalScanSummary(
		"(def cfn (x) x)\n",
		15,
		1,
		"5555555555555555555555555555555555555555555555555555555555555555",
	)
	sumC1 := xalScanSummary(
		"(def cfn (x) !io (print x))\n",
		27,
		1,
		"6666666666666666666666666666666666666666666666666666666666666666",
	)
	sumC2 := xalScanSummary(
		"(def cret ((x i64)) -> (vec i64) (!fs-ro !dyn) x)\n",
		50,
		1,
		"7777777777777777777777777777777777777777777777777777777777777777",
	)
	sumC3 := xalScanSummary(
		"(def cnil nil -> (i64 (> result 0)) (!io !try) 1)\n",
		49,
		1,
		"8888888888888888888888888888888888888888888888888888888888888888",
	)
	sumCm := xalScanSummary(
		"(module cm (export cpub) (def cpub () !exec 1) (def chid () !net 2))\n",
		73,
		1,
		"9999999999999999999999999999999999999999999999999999999999999999",
	)
	sumFfi1 := xalScanSummary(
		"(def f1 (p) !ffi (ffi-ptr-add p 8))\n",
		36,
		1,
		"c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1",
	)
	sumFfi2 := xalScanSummary(
		"(def f2 (p) (!ffi !ffi) (ffi-read-i64 p 0))\n",
		44,
		1,
		"c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2",
	)
	sumFfi3 := xalScanSummary(
		"(def f3 (p) (!io !ffi) (ffi-write-i64 p 0 1))\n",
		46,
		1,
		"c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3",
	)
	sumExt1 := xalScanSummary(
		"(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n",
		52,
		1,
		"c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4",
	)
	sumExt2 := xalScanSummary(
		"(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> i64)\n",
		52,
		1,
		"c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5",
	)
	cpmC0 := xalUnpackU64Map(alAt(sumC0, 9))
	cpmC1 := xalUnpackU64Map(alAt(sumC1, 9))
	cpmC2 := xalUnpackU64Map(alAt(sumC2, 9))
	cpmC3 := xalUnpackU64Map(alAt(sumC3, 9))
	cpmCm := xalUnpackU64Map(alAt(sumCm, 9))
	cpmF1 := xalUnpackU64Map(alAt(sumFfi1, 9))
	cpmF2 := xalUnpackU64Map(alAt(sumFfi2, 9))
	cpmF3 := xalUnpackU64Map(alAt(sumFfi3, 9))
	ccache0 := alPut(map[any]any{}, "c.aln", sumC1)
	cblob := xalEncSigEntries([]any{"c.aln"}, ccache0, []any{bytesU32(1), "XSG8"})
	ccache1 := xalDecSigEntries(cblob, 8, alLen(cblob), 1, map[any]any{})
	if (alHas(cpmC0, "cfn") ||
		(!(alEqual(alGet(cpmC1, "cfn"), 1))) ||
		alEqual(alAt(sumC0, 7), alAt(sumC1, 7)) ||
		(!(alEqual(alGet(cpmC2, "cret"), 258))) ||
		(!(alEqual(alGet(cpmC3, "cnil"), 129))) ||
		(!(alEqual(alGet(cpmCm, "cm/cpub"), 16))) ||
		alHas(cpmCm, "cm/chid") ||
		(!(alEqual(alAt(alGet(ccache1, "c.aln"), 9), alAt(sumC1, 9)))) ||
		(!(alEqual(alGet(cpmF1, "f1"), 512))) ||
		(!(alEqual(alGet(cpmF2, "f2"), 512))) ||
		(!(alEqual(alGet(cpmF3, "f3"), 513))) ||
		alEqual(alAt(sumExt1, 7), alAt(sumExt2, 7)) ||
		(!alTruthy(xalCchkMaskValidP(512))) ||
		(!alTruthy(xalCchkMaskValidP(1023))) ||
		alTruthy(xalCchkMaskValidP(1024)) ||
		(!alTruthy(xalCchkMaskValidP(66048))) ||
		(!alTruthy(xalCchkMaskValidP(66559))) ||
		alTruthy(xalCchkMaskValidP(66560)) ||
		(!(alTruthy(xalUnitMayHaveIfaceP("(extern-c c-h \"hypot\" ((x f64)) -> f64)\n")))) ||
		(!(alTruthy(xalUnitMayHaveIfaceP("(export-c \"my_fn\" my-fn ((x i64)) -> i64)\n"))))) {
		return "Self-test failed: effect cap cmask scan, !ffi bit 9, hash invalidation, or XSG8 cap round-trip"
	} else {
		return nil
	}
}

// Run the signature checks in order and report the first failure.
func xalRunSelfTestSigs() *string {
	return alOr(
		xalStSigsReader(),
		func() any {
			return alOr(
				xalStSigsModule(),
				func() any {
					return alOr(
						xalRunSelfTestXif(),
						func() any {
							return alOr(
								xalRunSelfTestXifClosure(),
								func() any {
									return alOr(
										xalStSigOverrides(),
										func() any {
											return alOr(
												xalStSigsPrivacy(),
												func() any {
													return alOr(
														xalStSigsCache(),
														func() any {
															return alOr(
																xalStSigsUnique(),
																func() any {
																	return alOr(
																		xalStSigsEffects(),
																		func() any {
																			return alOr(
																				xalRunSelfTestT14Tgen(),
																				func() any {
																					return alOr(
																						xalRunSelfTestT15(),
																						func() any {
																							return alOr(
																								xalStRefMarks(),
																								func() any {
																									return alOr(xalRunSelfTestXu(), func() any { return xalRunSelfTestT18() })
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

// Wave-T18D: slot 5 of `__xa_type_meta` carries a refined alias's predicate (`(refine (b pred ...) ...)`) or a refined
// container alias's raw target (`(ctr T)`); the linker accepts exactly those shapes and the legacy `t` marker, and
// rejects reserved `__xa_` names, bad binders, non-call predicates, improper lists and non-container targets.
// local
func xalStRefMarks() *string {
	ok := []any{
		"(__xa_type_meta \"port\" 0 nil i64 (refine (p (and (>= p 1) (<= p 65535)))))",
		"(__xa_type_meta \"privport\" 0 nil port (refine (q (<= q 1023))))",
		"(__xa_type_meta \"ports\" 0 nil (vec i64) (ctr (vec Port)))",
		"(__xa_type_meta \"pm\" 0 nil (map str i64) (ctr (map str Port)))",
		"(__xa_type_meta \"legacy\" 0 nil i64 t)",
		"(__xa_type_meta \"optport\" 0 nil (? i64) (ctr (? Port)))",
		"(__xa_type_meta \"rr\" 0 nil (record (:p i64)) (ctr (record (:p Port) (:q :opt (i64 q (> q 0))))))",
		"(__xa_type_meta \"p4\" 0 nil (vec i64 4) (ctr (vec Port 4)))",
		"(__xa_type_meta \"pos\" 0 nil (vec i64) (ctr (vec (i64 p (> p 0)))))",
		"(__xa_type_meta \"posf\" 0 nil f64 (refine (x (> x 0.0))))",
	}
	bad := []any{
		"(__xa_type_meta \"p\" 0 nil i64 (refine (p (__xa_contract_fail \"x\"))))",
		"(__xa_type_meta \"p\" 0 nil i64 (refine (__xa_re (> __xa_re 0))))",
		"(__xa_type_meta \"p\" 0 nil i64 (refine (:k (> 1 0))))",
		"(__xa_type_meta \"p\" 0 nil i64 (refine (p 5)))",
		"(__xa_type_meta \"p\" 0 nil i64 (refine (p)))",
		"(__xa_type_meta \"p\" 0 nil i64 (refine))",
		"(__xa_type_meta \"p\" 0 nil i64 (refine (p (> p . 0))))",
		"(__xa_type_meta \"p\" 0 nil i64 (ctr (fn (i64) i64)))",
		"(__xa_type_meta \"p\" 0 nil i64 (ctr (vec Port) extra))",
		"(__xa_type_meta \"p\" 0 nil i64 (assume (p (> p 0))))",
		"(__xa_type_meta \"p\" 0 nil i64 nil)",
		"(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 p 123))))",
		"(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 _ (> 1 0)))))",
		"(__xa_type_meta \"p\" 0 nil i64 (refine (_ (> 1 0))))",
		"(__xa_type_meta \"p\" 0 nil i64 (refine (a/b (> a/b 0))))",
		"(__xa_type_meta \"p\" 0 nil (? i64) (ctr (? (__xa_x))))",
		"(__xa_type_meta \"p\" 0 nil i64 (ctr Port))",
	}
	if (!alTruthy(xalStAllValidMetaP(ok))) {
		return "Self-test failed: XIF1 rejected a well-formed refinement mark in __xa_type_meta"
	} else if alTruthy(xalStAnyValidMetaP(bad)) {
		return "Self-test failed: XIF1 accepted a malformed refinement mark in __xa_type_meta"
	} else {
		return nil
	}
}

// True when every metadata text of a list passes `xal-xif-valid-meta-p`.
// local
func xalStAllValidMetaP(ms XalStrlist) bool {
	if (ms == nil) {
		return true
	} else if alTruthy(xalXifValidMetaP(alHead(ms))) {
		return xalStAllValidMetaP(alTail(ms))
	} else {
		return nil
	}
}

// Interface (XIF1) protocol: trigger/meta/sig lines parse, escaped weird names round-trip, bad input is rejected
func xalRunSelfTestXif() any {
	txt := bytesConcat(
		[]any{
			"XIF1\n",
			"T pt make-pt mod:m a\\sb\n",
			"M (__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)\n",
			"S make-pt 1 (def make-pt ((x any)) -> pt nil)\n",
			"S a\\s\"b 1 (def |a \"b| ((x i64)) -> i64 nil)\n",
		},
	)
	rec, err := xalXifParse(txt)
	if alTruthy(err) {
		return alCat("Self-test failed: interface parse: ", err)
	} else if (!(alEqual(alAt(rec, 0), []any{"pt", "make-pt", "mod:m", "a b"}) &&
		(xalListLen(alAt(rec, 1)) == 1) &&
		alEqual(alHead(alAt(rec, 1)), "(__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)") &&
		(xalListLen(alAt(rec, 2)) == 2) &&
		alEqual(alAt(alHead(alAt(rec, 2)), 0), "make-pt") &&
		(alAt(alHead(alAt(rec, 2)), 1) == 1) &&
		alEqual(alAt(alHead(alAt(rec, 2)), 2), "(def make-pt ((x any)) -> pt nil)") &&
		alEqual(alAt(alHead(alTail(alAt(rec, 2))), 0), "a \"b") &&
		alEqual(xalXifMetaName("(__xa_struct_meta \"p\\\"t\" 1)"), "p\"t"))) {
		return "Self-test failed: bad interface record"
	} else if alTruthy(func() any {
		smap := alPut(map[any]any{}, "a \"b", []any{0, 1, "(def |a \"b| ((x i64)) -> i64 nil)"})
		sits := xalXifSigItems([]any{"a \"b"}, smap, nil)
		parsedS := parseLisp(alHead(sits))
		return (!(pairp(parsedS) && (alTail(parsedS) == nil) && alEqual(nth(1, alHead(parsedS)), "a \"b")))
	}()) {
		return "Self-test failed: xal-xif-sig-items did not escape quote in name"
	} else if (!(alTruthy(xalErrOf(xalXifParse("XIF0\n"))) &&
		alTruthy(xalErrOf(xalXifParse("XIF1\nS broken\n"))) &&
		alTruthy(xalErrOf(xalXifParse("XIF1\nS f 1 (def g (x) nil)\n"))) &&
		alTruthy(xalErrOf(xalXifParse("XIF1\nS f 1 (def f (x) nil) (def h () nil)\n"))) &&
		alTruthy(xalErrOf(xalXifParse("XIF1\nM (def bogus () 1)\n"))) &&
		alTruthy(xalErrOf(xalXifParse("XIF1\nT bad\\q\n"))))) {
		return "Self-test failed: malformed interface accepted"
	} else {
		return xalBinds(
			(k1(m1)(xalIfaceHeaderKey("(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 1))\n", "fh1")))(
				k2(m2)(xalIfaceHeaderKey("; comment\n(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 999))\n", "fh2")),
				k3(m3)(xalIfaceHeaderKey("(struct pt (x i64))\n(def f ((a i64)) -> f64 (+ a 1))\n", "fh3")),
				k4(m4)(xalIfaceHeaderKey("(def plain (x) (+ x 1))\n", "fh4")),
				k5(m5)(xalIfaceHeaderKey("(defmacro m (x) x)\n(def f ((a i64)) -> i64 a)\n", "fh5")),
				k6(m6)(xalIfaceHeaderKey("(def |f x| ((a i64)) -> i64 a)\n", "fh6")),
			),
			func() any {
				if (!(alTruthy(m1) && alTruthy(m2) && alEqual(k1, k2) && (!(alEqual(k1, "fh1"))))) {
					return "Self-test failed: xal-iface-header-key changed on body-only edit"
				} else if ((!alTruthy(m3)) || alEqual(k1, k3)) {
					return "Self-test failed: xal-iface-header-key missed return-type change"
				} else if alTruthy(m4) {
					return "Self-test failed: xal-iface-header-key false positive on untyped file"
				} else if (!(alTruthy(m5) && alEqual(k5, "fh5"))) {
					return "Self-test failed: xal-iface-header-key did not fail closed on defmacro"
				} else if (!(alTruthy(m6) && alEqual(k6, "fh6"))) {
					return "Self-test failed: xal-iface-header-key did not fail closed on |...|"
				} else {
					return xalRunSelfTestT7Types()
				}
			}(),
		)
	}
}

// Wave-T15 Feature B: signature stubs carrying record types must follow the record grammar (keyword keys, one type
// or `:opt` plus one type per field, no duplicate keys, `&open [r]` last, nested records too), and the
// `(__xa_xif_feat "t15")` marker validates and is never treated as a duplicate across units.
func xalRunSelfTestT15Records() any {
	if (!(alTruthy(xalXifValidStubP(
		"f",
		"(def f ((c (record (:host str) (:t :opt i64) &open))) -> (record (:x result)) nil)",
	)))) {
		return "Self-test failed: xal-xif-valid-stub-p rejected a well-formed record stub"
	} else if (!(alTruthy(xalXifValidStubP("g", "(def (g r) ((c (!record (:a (record (:b i64))) &open r))) -> i64 nil)")))) {
		return "Self-test failed: xal-xif-valid-stub-p rejected a row-polymorphic nested record stub"
	} else if (!(alTruthy(xalXifValidStubP("f", "(def f ((record i64)) -> i64 nil)")) &&
		alTruthy(xalXifValidStubP("g", "(def g (record x) -> i64 nil)")))) {
		return "Self-test failed: xal-xif-valid-stub-p read a parameter named record as a record type"
	} else if alTruthy(xalXifValidStubP("f", "(def f ((c (record (:a i64) &open t))) -> i64 nil)")) {
		return "Self-test failed: xal-xif-valid-stub-p accepted t as a row variable"
	} else if alTruthy(xalXifValidStubP("f", "(def f ((c (record (:k)))) -> i64 nil)")) {
		return "Self-test failed: xal-xif-valid-stub-p accepted the malformed record field (:k)"
	} else if alTruthy(xalXifValidStubP("f", "(def f ((c (record (:k i64) (:k str)))) -> i64 nil)")) {
		return "Self-test failed: xal-xif-valid-stub-p accepted a duplicate record key"
	} else if alTruthy(xalXifValidStubP("f", "(def f ((c (record &open (:k i64)))) -> i64 nil)")) {
		return "Self-test failed: xal-xif-valid-stub-p accepted a misplaced &open"
	} else if alTruthy(xalXifValidStubP("f", "(def f ((c (record (k i64)))) -> i64 nil)")) {
		return "Self-test failed: xal-xif-valid-stub-p accepted a non-keyword record key"
	} else if alTruthy(xalXifValidStubP("f", "(def f ((c (list (record (:a (record (:b :maybe i64))))))) -> i64 nil)")) {
		return "Self-test failed: xal-xif-valid-stub-p accepted a malformed nested record"
	} else if (!(alTruthy(xalXifValidMetaP("(__xa_xif_feat \"t15\")")))) {
		return "Self-test failed: xal-xif-valid-meta-p rejected the t15 feature marker"
	} else if (!(alTruthy(xalXifValidMetaP("(__xa_xif_feat \"t18\")")))) {
		return "Self-test failed: xal-xif-valid-meta-p rejected the t18 feature marker"
	} else if alTruthy(xalXifValidMetaP("(__xa_xif_feat \"t99\")")) {
		return "Self-test failed: xal-xif-valid-meta-p accepted an unknown feature marker"
	} else if (!(xalXifMetaDupKey("(__xa_xif_feat \"t15\")") == nil)) {
		return "Self-test failed: the t15 feature marker got a duplicate-detection key"
	} else {
		return nil
	}
}

// Verify XIF1 stub validation, header-key invalidation, and XSG8 sig scanning for T7 effect-poly defs and new types.
func xalRunSelfTestT7Types() any {
	stubOpt := "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e nil)"
	stubT7 := "(def (t7-fn !e) ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (!io !e) nil)"
	stubBadHdr := "(def (bad-fn 123) ((x i64)) -> i64 nil)"
	srcEff1 := "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n"
	srcEff2 := "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None (None))))\n"
	srcEff3 := "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) (match o ((Some x) (Some (f x))) (None None)))\n"
	srcEff4 := "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b (!io !e)))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n"
	srcCap1 := "(def log-x ((x i64)) -> i64 !io x)\n"
	srcCap2 := "(def log-x ((x i64)) -> i64 !net x)\n"
	srcT7a := "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (if (null x) nil (vec (force fut) \"ok\")))\n"
	srcT7b := "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n"
	srcT7c := "(def f ((x (? str)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n"
	srcType1 := "(type OptInt (? i64))\n"
	srcType2 := "(type OptInt (? str))\n"
	sigEff := xalScanSigs(srcEff1)
	sigIoe := xalScanSigs(srcEff3)
	sigRev := xalScanSigs("(def (rev-cap !e) ((f (fn () i64 (!e !net)))) -> i64 (!e !net) (f))\n")
	sigMod := xalScanSigs("(module em (export om) (def (om a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) o))\n")
	dhT1 := alAt(xalScanSigs(srcType1), 7)
	dhT2 := alAt(xalScanSigs(srcType2), 7)
	if (!(alTruthy(xalXifValidStubP("option-map", stubOpt)))) {
		return "Self-test failed: xal-xif-valid-stub-p rejected effect-poly option-map stub"
	} else if (!(alTruthy(xalXifValidStubP("t7-fn", stubT7)))) {
		return "Self-test failed: xal-xif-valid-stub-p rejected T7 (?/tuple/future/!e) stub"
	} else if alTruthy(xalXifValidStubP("bad-fn", stubBadHdr)) {
		return "Self-test failed: xal-xif-valid-stub-p accepted non-symbol generic header"
	} else if alTruthy(xalXifValidStubP("bad-dot", "(def (bad-dot a) (x) nil . tail)")) {
		return "Self-test failed: xal-xif-valid-stub-p accepted improper stub list"
	} else if (!((alGet(alAt(sigEff, 0), "option-map") == 2) &&
		(!(alHas(alAt(sigEff, 9), "option-map"))) &&
		(alGet(alAt(sigIoe, 0), "option-map") == 2) &&
		(alGet(alAt(sigIoe, 9), "option-map") == 1) &&
		(alGet(alAt(sigRev, 0), "rev-cap") == 1) &&
		(alGet(alAt(sigRev, 9), "rev-cap") == 8) &&
		(alGet(alAt(sigMod, 0), "em/om") == 2) &&
		(alGet(alAt(sigMod, 9), "em/om") == 1) &&
		(alLen(alAt(xalScanSigs("(def (. a) (x) x)\n(def (g . b) (x) x)\n"), 0)) == 0))) {
		return "Self-test failed: XSG8 scanner missed generic/effect-poly def arity, cap mask, or malformed header rejection"
	} else if alEqual(dhT1, dhT2) {
		return "Self-test failed: XSG8 decl hash missed (type ...) alias change"
	} else if (!(alTruthy(xalUnitMayHaveIfaceP(srcEff1)) &&
		alTruthy(xalUnitMayHaveIfaceP(srcT7a)) &&
		alTruthy(xalUnitMayHaveIfaceP(srcType1)) &&
		alTruthy(xalUnitMayHaveIfaceP("(def f (x) !io (print x))\n")) &&
		alTruthy(xalUnitMayHaveIfaceP("(def f (x) (!io !net) (print x))\n")) &&
		alTruthy(xalUnitMayHaveIfaceP("(def f (x) (|!io|) (print x))\n")) &&
		alTruthy(xalUnitMayHaveIfaceP("(def f (x) (\\!io) (print x))\n")) &&
		alTruthy(xalUnitMayHaveIfaceP("(def f (x) (|!io| !net) (print x))\n")) &&
		(!(alTruthy(xalUnitMayHaveIfaceP("(def plain (x) (+ x 1))\n")))))) {
		return "Self-test failed: xal-unit-may-have-iface-p regression on T7 forms"
	} else {
		return xalBinds(
			(ke1(me1)(xalIfaceHeaderKey(srcEff1, "e1")))(
				ke2(me2)(xalIfaceHeaderKey(srcEff2, "e2")),
				ke3(me3)(xalIfaceHeaderKey(srcEff3, "e3")),
				ke4(me4)(xalIfaceHeaderKey(srcEff4, "e4")),
				kc1(mc1)(xalIfaceHeaderKey(srcCap1, "c1")),
				kc2(mc2)(xalIfaceHeaderKey(srcCap2, "c2")),
				kt1(mt1)(xalIfaceHeaderKey(srcT7a, "t1")),
				kt2(mt2)(xalIfaceHeaderKey(srcT7b, "t2")),
				kt3(mt3)(xalIfaceHeaderKey(srcT7c, "t3")),
			),
			func() any {
				if (!(alTruthy(me1) && alTruthy(me2) && alEqual(ke1, ke2) && (!(alEqual(ke1, "e1"))))) {
					return "Self-test failed: xal-iface-header-key failed on effect-poly body-only edit"
				} else if ((!alTruthy(me3)) || alEqual(ke1, ke3)) {
					return "Self-test failed: xal-iface-header-key missed !e -> (!io !e) cap change"
				} else if ((!alTruthy(me4)) || alEqual(ke1, ke4)) {
					return "Self-test failed: xal-iface-header-key missed fn effect param change"
				} else if ((!alTruthy(mc1)) || (!alTruthy(mc2)) || alEqual(kc1, kc2)) {
					return "Self-test failed: xal-iface-header-key missed !io -> !net cap change"
				} else if (!(alTruthy(mt1) && alTruthy(mt2) && alEqual(kt1, kt2) && (!(alEqual(kt1, "t1"))))) {
					return "Self-test failed: xal-iface-header-key changed on (?/tuple/future) body-only edit"
				} else if ((!alTruthy(mt3)) || alEqual(kt1, kt3)) {
					return "Self-test failed: xal-iface-header-key missed (? i64) -> (? str) change"
				} else {
					return alOr(xalRunSelfTestT15Records(), func() any { return xalRunSelfTestT7MultiUnitEff() })
				}
			}(),
		)
	}
}

// Verify multi-unit XIF1/XSG8 propagation and !e -> (!io !e) header-key invalidation for effect-polymorphic apply-e.
func xalRunSelfTestT7MultiUnitEff() any {
	stubAe := "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e nil)"
	stubAeIo := "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) nil)"
	srcU0E := "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (f x))\n"
	srcU0E2 := "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (+ (f x) 1))\n"
	srcU0Ioe := "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) (f x))\n"
	srcU0NoretE := "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) !e (f x))\n"
	srcU0NoretIoe := "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) (!io !e) (f x))\n"
	srcU1 := "(def main () -> i64 !io (apply-e (lambda ((n i64)) -> i64 (+ n 1)) 41))\n"
	xifU0Txt := alCat("XIF1\nT apply-e\nS apply-e 2 ", stubAe, "\n")
	sumU0E := xalScanSummary(
		srcU0E,
		alLen(srcU0E),
		1,
		"1111111111111111111111111111111111111111111111111111111111111111",
	)
	sumU0Ioe := xalScanSummary(
		srcU0Ioe,
		alLen(srcU0Ioe),
		2,
		"2222222222222222222222222222222222222222222222222222222222222222",
	)
	sumU1 := xalScanSummary(
		srcU1,
		alLen(srcU1),
		1,
		"3333333333333333333333333333333333333333333333333333333333333333",
	)
	cmU0E := xalUnpackU64Map(alAt(sumU0E, 9))
	cmU0Ioe := xalUnpackU64Map(alAt(sumU0Ioe, 9))
	recU0, perr := xalXifParse(xifU0Txt)
	if (alTruthy(perr) ||
		(!(alTruthy(xalXifValidStubP("apply-e", stubAe)))) ||
		(!(alTruthy(xalXifValidStubP("apply-e", stubAeIo))))) {
		return "Self-test failed: XIF1 rejected apply-e effect-poly stub"
	} else {
		imap := alPut(alPut(map[any]any{}, 0, recU0), 1, []any{nil, nil, nil})
		ictx := xalXifContext(imap, 2, map[any]any{})
		xifForU1 := xalXifTextFor(1, alAt(sumU1, 5), alAt(sumU1, 10), "", ictx)
		return xalBinds(
			(ka1(ma1)(xalIfaceHeaderKey(srcU0E, "ae1")))(
				ka2(ma2)(xalIfaceHeaderKey(srcU0E2, "ae2")),
				ka3(ma3)(xalIfaceHeaderKey(srcU0Ioe, "ae3")),
				kn1(mn1)(xalIfaceHeaderKey(srcU0NoretE, "an1")),
				kn2(mn2)(xalIfaceHeaderKey(srcU0NoretIoe, "an2")),
			),
			func() any {
				if (stringFind(xifForU1, alCat("(xif-sig \"apply-e\" 2 ", stubAe, ")"), 0) < 0) {
					return "Self-test failed: multi-unit XIF1 did not propagate apply-e effect-poly stub to caller unit"
				} else if (alHas(cmU0E, "apply-e") ||
					(!(alGet(cmU0Ioe, "apply-e") == 1)) ||
					alEqual(alAt(sumU0E, 7), alAt(sumU0Ioe, 7))) {
					return "Self-test failed: XSG8 cmask or decl-hash missed apply-e !e -> (!io !e) change"
				} else if (!(alTruthy(ma1) && alTruthy(ma2) && alEqual(ka1, ka2) && (!(alEqual(ka1, "ae1"))))) {
					return "Self-test failed: xal-iface-header-key changed on apply-e body-only edit"
				} else if ((!alTruthy(ma3)) || alEqual(ka1, ka3)) {
					return "Self-test failed: xal-iface-header-key missed apply-e !e -> (!io !e) invalidation"
				} else if ((!alTruthy(mn1)) || (!alTruthy(mn2)) || alEqual(kn1, kn2)) {
					return "Self-test failed: xal-iface-header-key missed no-ret apply-e !e -> (!io !e) invalidation"
				} else {
					return xalRunSelfTestW8Fixes()
				}
			}(),
		)
	}
}

// Verify W8 linker fixes: string return type + !io cap scanning, sole-body !io/(!io) not misparsed as caps,
// untyped (values ...) XIF1 trigger, bit-16 clo-ok verification, CAP_CHECKED high-bit rejection at the
// XAO1, binary cchk, and link-check boundaries, the private-xao-v8 cache key bump, and the tc CLI flags.
func xalRunSelfTestW8Fixes() any {
	sStr := xalScanSigs("(def f () -> \"i64\" !io (print 1))\n")
	sSb1 := xalScanSigs("(def f (!io) !io)\n")
	sSb2 := xalScanSigs("(def f () (!io))\n")
	cmStr := alAt(sStr, 9)
	cmSb1 := alAt(sSb1, 9)
	cmSb2 := alAt(sSb2, 9)
	mvSrc := "(def get-p () (values 1 2))\n"
	baseOpts := xalDefaultCliOpts()
	x6After := xalXao6Cmd([]any{"comp", "--call", "xa-compile-xao-air-x64", "--strict-types", "--arg", "u0"})
	x6Notc := xalXao6Cmd([]any{"comp", "--call", "xa-compile-xao-a64", "--no-typecheck", "--arg", "u0"})
	x6Before := xalXao6Cmd([]any{"comp", "--strict-types", "--call", "xa-compile-xao-air-x64", "--arg", "u0"})
	x6ValSkip := xalXao6Cmd([]any{"comp", "--arg", "--call", "xa-compile-xao-air-x64"})
	cchkOk := alPut(map[any]any{}, "noisy", 65537)
	cchkHi := alPut(map[any]any{}, "noisy", 131073)
	cchkHiClo := alPut(map[any]any{}, "noisy", 196609)
	cchkMid := alPut(map[any]any{}, "noisy", 1025)
	cchkBare := alPut(map[any]any{}, "noisy", 65536)
	cchkNeg := alPut(map[any]any{}, "noisy", -1)
	cexpIo := alPut(map[any]any{}, "noisy", alCons(1, 1))
	wantBad := "Link error: invalid CAP_CHECKED mask for noisy"
	binOk := bytesConcat([]any{bytesU32(5), "noisy", bytesU32(65537), bytesU32(0)})
	binHi17 := bytesConcat([]any{bytesU32(5), "noisy", bytesU32(131073), bytesU32(0)})
	binHi63 := bytesConcat([]any{bytesU32(5), "noisy", bytesU32(1), bytesU32(2147483648)})
	binShort := bytesConcat([]any{bytesU32(5), "noisy", bytesU32(65537)})
	xao1Hi := "XAO1 o_hi_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED noisy 131073\nEND\n"
	keyV7 := xalHash16Multi([]any{"private-xao-v7", "x86_64-linux", sha256("same")})
	keyV8 := xalCompilerCacheKey("x86_64-linux", "same")
	keyStrict := xalCompilerCacheKeyTc("x86_64-linux", "strict", "same")
	keyNotc := xalCompilerCacheKeyTc("x86_64-linux", "notc", "same")
	return xalBinds(
		(kmv(mmv)(xalIfaceHeaderKey(mvSrc, "mv1")))(
			op1(e1)(xalParseCli([]any{"--strict-types"}, baseOpts)),
			op2(e2)(xalParseCli([]any{"--strict-types", "--no-typecheck"}, baseOpts)),
			op3(e3)(xalParseCli([]any{"--no-typecheck"}, baseOpts)),
			_op4(e4)(xalParseCli([]any{"--no-typecheck", "--strict-types"}, baseOpts)),
			_xo(eXao1Hi)(xalParseXao1(xao1Hi)),
		),
		func() any {
			if (!(alGet(cmStr, "f") == 1)) {
				return "Self-test failed: XSG8 missed !io after string literal return type"
			} else if (alHas(cmSb1, "f") || alHas(cmSb2, "f")) {
				return "Self-test failed: XSG8 misparsed sole-body !io or (!io) as capability clause"
			} else if ((!alTruthy(xalUnitMayHaveIfaceP(mvSrc))) || (!alTruthy(mmv)) || (!(alEqual(kmv, "mv1")))) {
				return "Self-test failed: untyped (values ...) must trigger XIF1 extraction"
			} else if (!(xalCheckOneCap(alSym("clo"), "noisy", 0, nil, cchkOk, cexpIo, map[any]any{}) == nil)) {
				return "Self-test failed: bit-16 clo-ok flag in obj-cchk must allow verified effect-poly closure pass"
			} else if ((!(alEqual(xalCheckOneCap(alSym("clo"), "noisy", 0, nil, cchkHi, cexpIo, map[any]any{}), wantBad))) ||
				(!(alEqual(xalCheckOneCap(alSym("clo"), "noisy", 0, nil, cchkHiClo, cexpIo, map[any]any{}), wantBad))) ||
				(!(alEqual(xalCheckOneCap(alSym("fn"), "noisy", 0, nil, cchkMid, cexpIo, map[any]any{}), wantBad))) ||
				(!(alEqual(xalCheckOneCap(alSym("clo"), "noisy", 0, nil, cchkBare, cexpIo, map[any]any{}), wantBad))) ||
				(!(alEqual(xalCheckOneCap(alSym("fn"), "noisy", 1, nil, cchkNeg, cexpIo, map[any]any{}), wantBad)))) {
				return "Self-test failed: xal-check-one-cap did not reject unvalidated CAP_CHECKED bits"
			} else if (eXao1Hi == nil) {
				return "Self-test failed: xal-parse-xao1 did not reject high-bit CAP_CHECKED"
			} else if ((!(alTruthy(xalValidateCchkBin(binOk, 0, alLen(binOk))))) ||
				alTruthy(xalValidateCchkBin(binHi17, 0, alLen(binHi17))) ||
				alTruthy(xalValidateCchkBin(binHi63, 0, alLen(binHi63))) ||
				alTruthy(xalValidateCchkBin(binShort, 0, alLen(binShort)))) {
				return "Self-test failed: xal-validate-cchk-bin did not reject high-bit, u64-hi, or truncated CAP_CHECKED"
			} else if (alEqual(keyV8, keyV7) ||
				alEqual(keyV8, keyStrict) ||
				alEqual(keyV8, keyNotc) ||
				alEqual(keyStrict, keyNotc)) {
				return "Self-test failed: private-xao-v8 cache key did not invalidate v7 or isolate tc-mode"
			} else if ((!(alEqual(x6After, []any{"comp", "--call", "xa-compile-xao7-air-x64", "--strict-types", "--arg", "u0"}))) ||
				(!(alEqual(x6Notc, []any{"comp", "--call", "xa-compile-xao7-a64", "--no-typecheck", "--arg", "u0"}))) ||
				(!(alEqual(x6Before, []any{"comp", "--strict-types", "--call", "xa-compile-xao7-air-x64", "--arg", "u0"}))) ||
				(!(x6ValSkip == nil))) {
				return "Self-test failed: xal-xao6-cmd did not preserve XAO7 fast path with tc flags"
			} else if (alTruthy(e1) ||
				(!(alEqual(alAt(op1, 9), "strict"))) ||
				alTruthy(e3) ||
				(!(alEqual(alAt(op3, 9), "notc")))) {
				return "Self-test failed: xal-parse-cli did not accept --strict-types / --no-typecheck"
			} else if ((e2 == nil) || (e4 == nil)) {
				return "Self-test failed: xal-parse-cli did not reject --strict-types with --no-typecheck"
			} else {
				return xalRunSelfTestT9aTypes()
			}
		}(),
	)
}

// Verify XIF1 stub validation/serialization, XSG8 arity scanning, and header-key invalidation for the Wave-T9A
// surface types: typed &rest binders, typed actors (pid M), and closed unions (or T1 T2 ...).
func xalRunSelfTestT9aTypes() any {
	stubRest := "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 nil)"
	stubBare := "(def bare-rest (a &rest xs) nil)"
	stubPid := "(def ping ((p (pid Msg)) (x (or i64 str))) -> (pid Msg) nil)"
	stubUnion := "(def pick ((x (? (or i64 str)))) -> (or i64 str (list i64)) nil)"
	metaUnion := "(__xa_type_meta \"u\" 0 nil (or i64 str))"
	srcRest := "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))\n"
	srcRest2 := "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs) 1))\n"
	srcRest3 := "(def rest-sum ((a i64) &rest (xs (list str))) -> i64 (+ a (len xs)))\n"
	srcBare := "(def bare-rest (a &rest xs) (list a xs))\n"
	srcBare2 := "(def bare-rest (a b) (list a b))\n"
	srcUnion := "(def pick ((x (or i64 str))) -> (or i64 str) x)\n"
	srcUnion2 := "(def pick ((x (or i64 sym))) -> (or i64 str) x)\n"
	srcPid := "(def ping ((p (pid i64))) -> (pid i64) p)\n"
	srcPid2 := "(def ping ((p (pid str))) -> (pid i64) p)\n"
	xifTxt := alCat("XIF1\nT rest-sum ping pick\n", "M ", metaUnion, "\n", "S rest-sum 2 ", stubRest, "\n", "S ping 2 ", stubPid, "\n", "S pick 1 ", stubUnion, "\n")
	dfRest := alAt(xalScanSigs(srcRest), 0)
	dfBare := alAt(xalScanSigs(srcBare), 0)
	dfPid := alAt(xalScanSigs(srcPid), 0)
	dfUnion := alAt(xalScanSigs(srcUnion), 0)
	rec, perr := xalXifParse(xifTxt)
	if alTruthy(perr) {
		return alCat("Self-test failed: T9A interface parse: ", perr)
	} else if (!(alTruthy(xalXifValidStubP("rest-sum", stubRest)) &&
		alTruthy(xalXifValidStubP("bare-rest", stubBare)) &&
		alTruthy(xalXifValidStubP("ping", stubPid)) &&
		alTruthy(xalXifValidStubP("pick", stubUnion)) &&
		alTruthy(xalXifValidMetaP(metaUnion)))) {
		return "Self-test failed: XIF1 rejected a T9A typed &rest / bare &rest / (pid M) / (or ...) stub"
	} else if (!((xalListLen(alAt(rec, 2)) == 3) &&
		alEqual(alAt(alHead(alAt(rec, 2)), 0), "rest-sum") &&
		(alAt(alHead(alAt(rec, 2)), 1) == 2) &&
		alEqual(alAt(alHead(alAt(rec, 2)), 2), stubRest))) {
		return "Self-test failed: XIF1 did not round-trip the T9A typed &rest stub"
	} else if (!(alMapGetOr(dfRest, "rest-sum", -1) == 2)) {
		return "Self-test failed: XSG8 sig scan counted the &rest marker as a parameter"
	} else if (!(alMapGetOr(dfBare, "bare-rest", -1) == 2)) {
		return "Self-test failed: XSG8 sig scan miscounted a bare &rest parameter list"
	} else if (!((alMapGetOr(dfPid, "ping", -1) == 1) && (alMapGetOr(dfUnion, "pick", -1) == 1))) {
		return "Self-test failed: XSG8 sig scan miscounted (pid M) / (or ...) parameters"
	} else {
		return xalBinds(
			(kr1(mr1)(xalIfaceHeaderKey(srcRest, "r1")))(
				kr2(mr2)(xalIfaceHeaderKey(srcRest2, "r2")),
				kr3(mr3)(xalIfaceHeaderKey(srcRest3, "r3")),
				kb1(mb1)(xalIfaceHeaderKey(srcBare, "b1")),
				kb2(mb2)(xalIfaceHeaderKey(srcBare2, "b2")),
				ku1(mu1)(xalIfaceHeaderKey(srcUnion, "u1")),
				ku2(mu2)(xalIfaceHeaderKey(srcUnion2, "u2")),
				kp1(mp1)(xalIfaceHeaderKey(srcPid, "p1")),
				kp2(mp2)(xalIfaceHeaderKey(srcPid2, "p2")),
			),
			func() any {
				if (!(alTruthy(mr1) && alTruthy(mr2) && alEqual(kr1, kr2) && (!(alEqual(kr1, "r1"))))) {
					return "Self-test failed: xal-iface-header-key changed on a typed &rest body-only edit"
				} else if ((!alTruthy(mr3)) || alEqual(kr1, kr3)) {
					return "Self-test failed: xal-iface-header-key missed &rest (list i64) -> (list str) change"
				} else if (!alTruthy(mb1)) {
					return "Self-test failed: xal-iface-header-key treated a bare &rest unit as interface-free"
				} else if alEqual(kb1, kb2) {
					return "Self-test failed: xal-iface-header-key missed bare (a &rest xs) -> (a b) change"
				} else if ((!alTruthy(mu1)) || (!alTruthy(mu2)) || alEqual(ku1, ku2)) {
					return "Self-test failed: xal-iface-header-key missed (or i64 str) -> (or i64 sym) change"
				} else if ((!alTruthy(mp1)) || (!alTruthy(mp2)) || alEqual(kp1, kp2)) {
					return "Self-test failed: xal-iface-header-key missed (pid i64) -> (pid str) change"
				} else {
					return xalRunSelfTestT9bTypes()
				}
			}(),
		)
	}
}

// Verify XIF1 stub validation/serialization, XSG8 arity and uniqueness scanning, and header-key invalidation for the
// Wave-T9B surface types: effect-parameterized struct/data/type headers and length-indexed vectors, plus a
// real cross-unit `(type (Handler !e) ...)` alias pulled through the XIF closure by a sibling stub.
func xalRunSelfTestT9bTypes() any {
	stubEff := "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) nil)"
	stubVecn := "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> (u8-vec 2) nil)"
	stubUvecn := "(def mut ((v (!f64-vec 4)) (w (!vec i64 3))) -> (!u8-vec 2) nil)"
	metaEff := "(__xa_type_meta \"handler\" 1 (\"!e\") (fn (i64) i64 !e))"
	metaEffBad := "(__xa_type_meta \"handler\" 1 (fn (i64) i64 !e) nil)"
	metaStruct := "(__xa_struct_meta \"router\" 1 ((h (fn (i64) i64 !e))))"
	srcEff := "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) !e r)\n"
	srcEff2 := "(def (route !e) ((r (Router !io)) (x i64)) -> (Router !e) !e r)\n"
	srcVecn := "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n"
	srcVecn2 := "(def lanes ((v (f64-vec 8)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n"
	srcVecn3 := "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (fx+ 1 (f64-vec-len v)))\n"
	srcUvecn := "(def mut ((v (!f64-vec 4)) (x i64)) -> i64 (f64-vec-len v))\n"
	srcStruct := "(struct (Router !e) (h (fn (i64) i64 !e)))\n"
	srcStruct2 := "(struct (Router !e) (h (fn (i64) i64 !e)) (nm str))\n"
	xifTxt := alCat("XIF1\nT route lanes mut\n", "M ", metaEff, "\n", "M ", metaStruct, "\n", "S route 2 ", stubEff, "\n", "S lanes 2 ", stubVecn, "\n", "S mut 2 ", stubUvecn, "\n")
	dfEff := alAt(xalScanSigs(srcEff), 0)
	dfVecn := alAt(xalScanSigs(srcVecn), 0)
	imapH := alPut(alPut(alPut(map[any]any{}, 0, []any{[]any{"handler"}, []any{metaEff}, nil}), 1, []any{
		nil,
		nil,
		[]any{[]any{"use-h", 2, "(def (use-h !e) ((f (Handler !e)) (x i64)) -> i64 !e nil)"}},
	}), 2, []any{nil, nil, nil})
	ictxH := xalXifContext(imapH, 3, map[any]any{})
	txtH := xalXifTextFor(2, bytesConcat([]any{bytesU32(5), "use-h"}), "", "", ictxH)
	uqUvecn := alAt(xalScanSigs(srcUvecn), 8)
	rec, perr := xalXifParse(xifTxt)
	if alTruthy(perr) {
		return alCat("Self-test failed: T9B interface parse: ", perr)
	} else if (!(alTruthy(xalXifValidStubP("route", stubEff)) &&
		alTruthy(xalXifValidStubP("lanes", stubVecn)) &&
		alTruthy(xalXifValidStubP("mut", stubUvecn)) &&
		alTruthy(xalXifValidMetaP(metaEff)) &&
		alTruthy(xalXifValidMetaP(metaStruct)))) {
		return "Self-test failed: XIF1 rejected a T9B effect-parameterized / length-indexed stub or meta"
	} else if alTruthy(xalXifValidMetaP(metaEffBad)) {
		return "Self-test failed: XIF1 accepted a __xa_type_meta with tparams and target swapped"
	} else if ((stringFind(txtH, alCat("(xif-meta ", alCat(metaEff, ")")), 0) < 0) ||
		(stringFind(txtH, "(xif-sig \"use-h\" 2 ", 0) < 0)) {
		return "Self-test failed: XIF closure did not pull the cross-unit (type (Handler !e) ...) alias meta"
	} else if (!((xalListLen(alAt(rec, 2)) == 3) &&
		alEqual(alAt(alHead(alAt(rec, 2)), 0), "route") &&
		(alAt(alHead(alAt(rec, 2)), 1) == 2) &&
		alEqual(alAt(alHead(alAt(rec, 2)), 2), stubEff))) {
		return "Self-test failed: XIF1 did not round-trip the T9B effect-parameterized stub"
	} else if (!((alMapGetOr(dfEff, "route", -1) == 2) && (alMapGetOr(dfVecn, "lanes", -1) == 2))) {
		return "Self-test failed: XSG8 sig scan miscounted (Router !e) / (f64-vec N) parameters"
	} else if (!(alMapGetOr(uqUvecn, "mut", -1) == 1)) {
		return "Self-test failed: XSG8 sig scan lost the unique mask of a (!f64-vec N) parameter"
	} else {
		return xalBinds(
			(ke1(me1)(xalIfaceHeaderKey(srcEff, "e1")))(
				ke2(me2)(xalIfaceHeaderKey(srcEff2, "e2")),
				kv1(mv1)(xalIfaceHeaderKey(srcVecn, "v1")),
				kv2(mv2)(xalIfaceHeaderKey(srcVecn2, "v2")),
				kv3(mv3)(xalIfaceHeaderKey(srcVecn3, "v3")),
				ks1(ms1)(xalIfaceHeaderKey(srcStruct, "s1")),
				ks2(ms2)(xalIfaceHeaderKey(srcStruct2, "s2")),
			),
			func() any {
				if ((!alTruthy(me1)) || (!alTruthy(me2)) || alEqual(ke1, ke2)) {
					return "Self-test failed: xal-iface-header-key missed (Router !e) -> (Router !io) change"
				} else if ((!alTruthy(mv1)) || (!alTruthy(mv2)) || alEqual(kv1, kv2)) {
					return "Self-test failed: xal-iface-header-key missed (f64-vec 4) -> (f64-vec 8) change"
				} else if (!(alTruthy(mv3) && alEqual(kv1, kv3) && (!(alEqual(kv1, "v1"))))) {
					return "Self-test failed: xal-iface-header-key changed on a length-indexed body-only edit"
				} else if (!alTruthy(ms1)) {
					return "Self-test failed: xal-iface-header-key treated an (struct (Name !e) ...) unit as interface-free"
				} else if ((!alTruthy(ms2)) || alEqual(ks1, ks2)) {
					return "Self-test failed: xal-iface-header-key missed an effect-parameterized struct field change"
				} else {
					return xalRunSelfTestT9cTypes()
				}
			}(),
		)
	}
}

// Verify Wave-T9C linking support: XIF1 validation of trait/impl metadata and trait-constrained generic stubs,
// cross-unit duplicate-impl detection that still allows one trait to be implemented for several types, and XSG8
// scanning that keeps impl method clauses out of a unit's top-level definition table.
func xalRunSelfTestT9cTypes() any {
	stubCon := "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a nil)"
	stubBad := "(def (max-of (a Ord) 5) ((x a) (y a)) -> a nil)"
	metaTrait := "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a) (\"y\" a)) i64 nil)))"
	metaImplI64 := "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))"
	metaImplStr := "(__xa_impl_meta \"ord\" \"str\" ((\"cmp\" \"__xat_impl_ord_str_cmp\")))"
	metaTraitBad := "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ())"
	metaImplBad := "(__xa_impl_meta \"ord\" 5 ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))"
	metaTraitOld := "(__xa_trait_meta \"ord\" \"a\" ((\"cmp\" 2)))"
	metaImplOld := "(__xa_impl_meta \"ord\" \"i64\" (\"cmp\"))"
	metaTraitNoret := "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a)) nil nil)))"
	metaImplDotted := "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" . \"__xat_impl_ord_i64_cmp\")))"
	metaTraitCtr := "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil ((ensures (>= result 50))))))"
	metaTraitCtrBad := "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil (bogus))))"
	metaTraitPtx := "(__xa_trait_meta \"evil\" \"Evil\" \"a\" ((\"pt-x\" ((\"v\" a)) i64 nil)))"
	imapHij := alPut(alPut(map[any]any{}, 0, []any{[]any{"evil", "pt-x"}, []any{metaTraitPtx}, nil}), 1, []any{[]any{"pt", "pt-x"}, nil, []any{[]any{"pt-x", 1, "(def pt-x ((v pt)) -> i64 nil)"}}})
	imapNohij := alPut(alPut(map[any]any{}, 0, []any{[]any{"evil", "pt-x"}, []any{metaTraitPtx}, nil}), 1, []any{[]any{"pt"}, nil, []any{[]any{"pt-y", 1, "(def pt-y ((v pt)) -> i64 nil)"}}})
	srcT9c := alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (< x y) -1 1)))\n", "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n")
	srcT9c2 := alCat("(trait (Ord a) (cmp ((x a) (y a)) -> str))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> str \"x\"))\n", "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (len (cmp x y)) 0) x y))\n")
	sigT9c := xalScanSigs(srcT9c)
	dfT9c := alAt(sigT9c, 0)
	paths := []any{"u0.aln", "u1.aln"}
	imapDup := alPut(alPut(map[any]any{}, 0, []any{[]any{"ord"}, []any{metaTrait, metaImplI64}, nil}), 1, []any{[]any{"ord"}, []any{metaImplI64}, nil})
	imapOk := alPut(alPut(map[any]any{}, 0, []any{[]any{"ord"}, []any{metaTrait, metaImplI64}, nil}), 1, []any{[]any{"ord"}, []any{metaImplStr}, nil})
	xifTxt := alCat("XIF1\nT ord cmp max-of\n", "M ", metaTrait, "\n", "M ", metaImplI64, "\n", "S max-of 3 ", stubCon, "\n")
	rec, perr := xalXifParse(xifTxt)
	if alTruthy(perr) {
		return alCat("Self-test failed: T9C interface parse: ", perr)
	} else if (!(alTruthy(xalXifValidMetaP(metaTrait)) &&
		alTruthy(xalXifValidMetaP(metaImplI64)) &&
		alTruthy(xalXifValidStubP("max-of", stubCon)))) {
		return "Self-test failed: XIF1 rejected a T9C trait/impl meta or trait-constrained generic stub"
	} else if (alTruthy(xalXifValidMetaP(metaTraitBad)) ||
		alTruthy(xalXifValidMetaP(metaImplBad)) ||
		alTruthy(xalXifValidMetaP(metaTraitOld)) ||
		alTruthy(xalXifValidMetaP(metaImplOld)) ||
		alTruthy(xalXifValidMetaP(metaTraitNoret)) ||
		alTruthy(xalXifValidMetaP(metaImplDotted))) {
		return "Self-test failed: XIF1 accepted a malformed T9C trait/impl meta"
	} else if alTruthy(xalXifValidStubP("max-of", stubBad)) {
		return "Self-test failed: XIF1 accepted a constrained generic header with a non-symbol constraint entry"
	} else if (!alTruthy(xalXifValidMetaP(metaTraitCtr))) {
		return "Self-test failed: XIF1 rejected a T9C trait meta carrying method contracts"
	} else if alTruthy(xalXifValidMetaP(metaTraitCtrBad)) {
		return "Self-test failed: XIF1 accepted a T9C trait meta with a malformed contract slot"
	} else if (xalXifTraitCollideCheck(imapHij, nil, 2, paths, map[any]any{}) == nil) {
		return "Self-test failed: linker accepted a trait method named like a sibling unit's struct accessor"
	} else if (!(xalXifTraitCollideCheck(imapNohij, nil, 2, paths, map[any]any{}) == nil)) {
		return "Self-test failed: linker rejected a trait method that collides with nothing"
	} else if (xalXifTraitCollideCheck(imapNohij, nil, 2, paths, alPut(map[any]any{}, "pt-x", 1)) == nil) {
		return "Self-test failed: linker accepted a trait method named like a user macro"
	} else if (!(alEqual(xalSrcMacroNames("#!/usr/bin/env alien-run\n(defmacro twice (e) e)\n(def f () 1)\n"), []any{"twice"}))) {
		return "Self-test failed: linker missed a top-level defmacro name"
	} else if (!(alEqual(xalSrcMacroNames("(DEFMACRO twice (e) e)\n"), []any{"twice"}))) {
		return "Self-test failed: linker missed an uppercase top-level DEFMACRO name"
	} else if (!(alEqual(xalSrcMacroNames("(|de\\fmacro| twice (e) e)\n"), []any{"twice"}))) {
		return "Self-test failed: linker missed a pipe-escaped top-level defmacro name"
	} else if (xalXifTraitCollideCheck(
		imapNohij,
		nil,
		2,
		paths,
		xalPreludeMacroOwners("(xao-pre-item 1 (defmacro pt-x (x) x))\n", 2, map[any]any{}),
	) == nil) {
		return "Self-test failed: linker accepted a trait method named like a prelude wave-generated macro"
	} else if (!(alEqual(xalParseXmeMeta(";; xao-xme-meta: ((\"bar\" \"m1\") (\"baz\"))\n(def main () 1)\n"), alCons([]any{"bar", "m1"}, []any{"baz"})))) {
		return "Self-test failed: linker misparsed a valid xao-xme-meta header"
	} else if (!(xalParseXmeMeta("(def main () 1)\n") == nil)) {
		return "Self-test failed: linker accepted an .xme payload missing xao-xme-meta"
	} else if (!(xalParseXmeMeta(";; xao-xme-meta: ((123) ())\n(def main () 1)\n") == nil)) {
		return "Self-test failed: linker accepted a malformed xao-xme-meta header"
	} else if (xalXifTraitCollideCheckWith(
		imapNohij,
		nil,
		2,
		paths,
		map[any]any{},
		alPut(map[any]any{}, "pt-x", 1),
		map[any]any{},
	) == nil) {
		return "Self-test failed: linker accepted a trait method named like an unqualified import"
	} else if (xalXifTraitCollideCheckWith(
		imapNohij,
		nil,
		2,
		paths,
		map[any]any{},
		map[any]any{},
		xalUnitScopeOwners(
			alAt(tryParseLisp("(module mc (export f) (import mb) (def f () (pt-x 1)))"), 1),
			alPut(map[any]any{}, "mb", []any{"pt-x"}),
			1,
			map[any]any{},
		),
	) == nil) {
		return "Self-test failed: linker accepted a trait method named like a module-scope import its module calls"
	} else if (!(xalXifTraitCollideCheckWith(
		imapNohij,
		nil,
		2,
		paths,
		map[any]any{},
		map[any]any{},
		xalUnitScopeOwners(
			alAt(tryParseLisp("(module mc (export f) (import mb :as b) (def- pt-y () 0) (def f () (b/pt-x 1)))"), 1),
			alPut(map[any]any{}, "mb", []any{"pt-x"}),
			1,
			map[any]any{},
		),
	) == nil)) {
		return "Self-test failed: linker rejected a qualified module import or an uncalled module definition"
	} else if (!(alEqual(xalSrcUnqualImportNames(
		"(IMPORT mb)\n(import mc :as c)\n(import md :only (qux))\n",
		alPut(alPut(map[any]any{}, "mb", []any{"bar"}), "mc", []any{"baz"}),
	), []any{"qux", "bar"}))) {
		return "Self-test failed: linker miscollected unqualified import names from source"
	} else if (!((xalListLen(alAt(rec, 2)) == 1) &&
		alEqual(alAt(alHead(alAt(rec, 2)), 0), "max-of") &&
		alEqual(alAt(alHead(alAt(rec, 2)), 2), stubCon))) {
		return "Self-test failed: XIF1 did not round-trip the T9C trait-constrained generic stub"
	} else if (!(alMapGetOr(dfT9c, "max-of", -1) == 2)) {
		return "Self-test failed: XSG8 sig scan miscounted a trait-constrained generic def"
	} else if alHas(dfT9c, "cmp") {
		return "Self-test failed: XSG8 sig scan exported an impl method clause as a top-level definition"
	} else if (xalXifDupCheck(0, 2, imapDup, paths, map[any]any{}) == nil) {
		return "Self-test failed: linker accepted the same (trait, type) impl from two units"
	} else if (!(xalXifDupCheck(0, 2, imapOk, paths, map[any]any{}) == nil)) {
		return "Self-test failed: linker rejected one trait implemented for two different types"
	} else {
		k1, m1 := xalIfaceHeaderKey(srcT9c, "c1")
		k2, m2 := xalIfaceHeaderKey(srcT9c2, "c2")
		if (!alTruthy(m1)) {
			return "Self-test failed: xal-iface-header-key treated a (trait ...) unit as interface-free"
		} else if ((!alTruthy(m2)) || alEqual(k1, k2)) {
			return "Self-test failed: xal-iface-header-key missed a trait method signature change"
		} else {
			return xalRunSelfTestT11Types()
		}
	}
}

// Verify Wave-T11 linking support: `int`/`num` primitive types survive an XIF1 stub round trip, a
// `__xa_trait_meta` may carry the `:super` supertrait slot and a default-method marker on a method entry, a
// `__xa_impl_meta` may carry the constraint slot of a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`, and
// XSG8 scanning keeps both an impl method clause and a trait's default method out of the top-level table.
func xalRunSelfTestT11Types() any {
	stubInt := "(def t11-f ((x int) (y num)) -> int nil)"
	stubIntOr := "(def t11-g ((x (or int str)) (y (? num))) -> (or int f64) nil)"
	metaSuper := alCat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil) ", "(\"lt\" ((\"x\" a) (\"y\" a)) bool nil nil t)) (\"eq\"))")
	metaSuperBad := alCat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) (5))")
	metaSuperDotted := alCat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) . \"eq\")")
	metaImplCon := alCat("(__xa_impl_meta \"ord\" \"list\" ", "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\" \"ord\")))")
	metaImplConBad := alCat("(__xa_impl_meta \"ord\" \"list\" ", "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\")))")
	metaMethodOver := alCat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil nil t 9)))")
	srcT11 := alCat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> int)\n", "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n", "(impl (Ord int) (def cmp ((x int) (y int)) -> int (fx- x y)))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((x (list a)) (y (list a))) -> int 0))\n", "(def (t11-max (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n")
	sigT11 := xalScanSigs(srcT11)
	dfT11 := alAt(sigT11, 0)
	xifT11 := alCat("XIF1\nT ord eq cmp lt t11-max\n", "M ", metaSuper, "\n", "M ", metaImplCon, "\n", "S t11-f 2 ", stubInt, "\n")
	rec, perr := xalXifParse(xifT11)
	if alTruthy(perr) {
		return alCat("Self-test failed: T11 interface parse: ", perr)
	} else if (!(alTruthy(xalXifValidStubP("t11-f", stubInt)) && alTruthy(xalXifValidStubP("t11-g", stubIntOr)))) {
		return "Self-test failed: XIF1 rejected an int/num stub"
	} else if (!alTruthy(xalXifValidMetaP(metaSuper))) {
		return "Self-test failed: XIF1 rejected a T11 trait meta with a :super slot or a default-method marker"
	} else if (!alTruthy(xalXifValidMetaP(metaImplCon))) {
		return "Self-test failed: XIF1 rejected a T11 parameterized impl meta"
	} else if (alTruthy(xalXifValidMetaP(metaSuperBad)) ||
		alTruthy(xalXifValidMetaP(metaSuperDotted)) ||
		alTruthy(xalXifValidMetaP(metaImplConBad)) ||
		alTruthy(xalXifValidMetaP(metaMethodOver))) {
		return "Self-test failed: XIF1 accepted a malformed T11 trait/impl meta"
	} else if (!((xalListLen(alAt(rec, 2)) == 1) &&
		alEqual(alAt(alHead(alAt(rec, 2)), 0), "t11-f") &&
		alEqual(alAt(alHead(alAt(rec, 2)), 2), stubInt))) {
		return "Self-test failed: XIF1 did not round-trip an int/num stub"
	} else if (!(alMapGetOr(dfT11, "t11-max", -1) == 2)) {
		return "Self-test failed: XSG8 sig scan miscounted a T11 trait-constrained generic def"
	} else if alHas(dfT11, "cmp") {
		return "Self-test failed: XSG8 sig scan exported a T11 impl method clause as a top-level definition"
	} else if alHas(dfT11, "lt") {
		return "Self-test failed: XSG8 sig scan exported a trait default method as a top-level definition"
	} else {
		_, m3 := xalIfaceHeaderKey(srcT11, "c3")
		if alTruthy(m3) {
			return nil
		} else {
			return "Self-test failed: xal-iface-header-key treated a T11 trait unit as interface-free"
		}
	}
}

// A generated helper a unit publishes over a stdlib name (`get-or` of `(newtype Get i64 or)`) joins the override set,
// while module-qualified and non-stdlib names do not, and its own arity replaces the stdlib's with the stdlib's masks
// dropped, unless a scanned top-level `def` (`sovr`) already supplied it.
// local
func xalStSigOverrides() *string {
	imap := alPut(alPut(map[any]any{}, 0, []any{
		nil,
		nil,
		[]any{
			[]any{"get-or", 1, "(def get-or ((__xa_sv get)) -> i64 nil)"},
			[]any{"mk", 1, "(def mk ((n i64)) -> get nil)"},
		},
	}), 1, []any{nil, nil, []any{[]any{"m/vec-get-or", 3, "(def m/vec-get-or (v i d) nil)"}}})
	std := alPut(alPut(map[any]any{}, "get-or", 3), "vec-get-or", 3)
	ovr := xalSigStdlibOverrides(0, 2, imap, std, map[any]any{})
	smap := alAt(xalXifContext(imap, 2, ovr), 2)
	cm := alPut(alPut(map[any]any{}, "get-or", 2), xalT18cBorKey("get-or"), 1)
	g1, u1, c1 := xalSigOverrideSigs(
	mapKeys(smap),
	smap,
	ovr,
	map[any]any{},
	std,
	alPut(map[any]any{}, "get-or", 1),
	cm,
)
	g2, _, c2 := xalSigOverrideSigs(
	mapKeys(smap),
	smap,
	ovr,
	alPut(map[any]any{}, "get-or", true),
	std,
	map[any]any{},
	cm,
)
	if (!(alHas(ovr, "get-or") &&
		(!(alHas(ovr, "mk"))) &&
		(!(alHas(ovr, "vec-get-or"))) &&
		(!(alHas(ovr, "m/vec-get-or"))))) {
		return "Self-test failed: XIF1 signature stdlib-override set wrong"
	} else if (!((alGet(g1, "get-or") == 1) &&
		(alGet(g1, "vec-get-or") == 3) &&
		(!(alHas(u1, "get-or"))) &&
		(!(alHas(c1, "get-or"))) &&
		(!(alHas(c1, xalT18cBorKey("get-or")))))) {
		return "Self-test failed: a helper over a stdlib name kept the stdlib arity or masks"
	} else if (!((alGet(g2, "get-or") == 3) && alHas(c2, "get-or"))) {
		return "Self-test failed: a scanned def over a stdlib name lost its own signature"
	} else {
		return nil
	}
}

// Self-test of per-unit XIF selection: a sibling stub naming alias `u` pulls the third unit that defines it (U7),
// pruned local function tokens pull sibling type metas without pulling sibling sigs (B-R04), phase-2 gating skips
// primitive/local structs while catching alias, 1-field, generic, and data fields (B-R05), and stdlib overrides work (U4).
func xalRunSelfTestXifClosure() any {
	imap := alPut(alPut(alPut(map[any]any{}, 0, []any{[]any{"u"}, []any{"(__xa_type_meta \"u\" 0 nil (!vec i64))"}, nil}), 1, []any{nil, nil, []any{[]any{"mut-u", 2, "(def mut-u ((v u) (x i64)) -> u nil)"}}}), 2, []any{nil, nil, nil})
	ictx := xalXifContext(imap, 3, alPut(map[any]any{}, "vec-get-or", true))
	cbin := bytesConcat([]any{bytesU32(5), "mut-u", bytesU32(10), "vec-get-or", bytesU32(10), "map-get-or"})
	txt := xalXifTextFor(2, cbin, "", "", ictx)
	none := xalXifTextFor(2, bytesConcat([]any{bytesU32(10), "map-get-or"}), "", "", ictx)
	pbin := bytesConcat([]any{bytesU32(1), "u", bytesU32(5), "mut-u", bytesU32(10), "vec-get-or"})
	ptxt := xalXifTextFor(2, "", pbin, "", ictx)
	rPrim := []any{[]any{"loc"}, []any{"(__xa_struct_meta \"loc\" 2 (2 2) 0 (i64 i64) nil)"}, nil}
	rSelf := []any{
		[]any{"loc"},
		[]any{"(__xa_struct_meta \"loc\" 2 (\"struct:loc\" 2) 0 (loc i64) nil)"},
		nil,
	}
	rAlias := []any{
		[]any{"pt"},
		[]any{"(__xa_struct_meta \"pt\" 2 (\"struct:u\" \"struct:u\") 0 (u u) nil)"},
		nil,
	}
	r1f := []any{
		[]any{"wrap"},
		[]any{"(__xa_struct_meta \"wrap\" 2 (0 0) 0 (0 0) nil)"},
		[]any{[]any{"make-wrap", 2, "(def make-wrap (x u) -> wrap nil)"}},
	}
	rGen := []any{[]any{"box"}, []any{"(__xa_struct_meta \"box\" 2 (0 \"struct:u\") 1 (a u) (\"a\"))"}, nil}
	rData := []any{
		[]any{"opt"},
		[]any{"(__xa_data_meta \"opt\" 1000 ((\"some\" 1000 (x) (\"struct:u\"))) 0 nil ((\"some\" u)))"},
		nil,
	}
	rTparam := []any{[]any{"box"}, []any{"(__xa_struct_meta \"box\" 1 (0) 1 (u) (\"u\"))"}, nil}
	if (stringFind(txt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0) < 0) {
		return "Self-test failed: XIF closure did not pull the transitive alias meta"
	} else if (stringFind(txt, "(xif-sig \"mut-u\" 2 ", 0) < 0) {
		return "Self-test failed: XIF closure dropped the referenced sibling signature"
	} else if ((stringFind(txt, "(xif-ustd \"vec-get-or\")", 0) < 0) ||
		(stringFind(txt, "map-get-or", 0) >= 0)) {
		return "Self-test failed: XIF stdlib-override items wrong"
	} else if (!(alEqual(none, ""))) {
		return "Self-test failed: XIF text for a plain builtin reference is not empty"
	} else if ((stringFind(ptxt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0) < 0) ||
		(stringFind(ptxt, "(xif-sig ", 0) >= 0) ||
		(stringFind(ptxt, "(xif-ustd ", 0) >= 0)) {
		return "Self-test failed: B-R04 pruned-ref meta scan leaked sig/ustd or missed sibling meta"
	} else if (alTruthy(xalXifSdNeedsRefineP(2, rPrim, ictx)) ||
		alTruthy(xalXifSdNeedsRefineP(2, rSelf, ictx)) ||
		alTruthy(xalXifSdNeedsRefineP(2, rTparam, ictx))) {
		return "Self-test failed: B-R05 refine gate false positive on primitive/self/tparam struct"
	} else if (!(alTruthy(xalXifSdNeedsRefineP(2, rAlias, ictx)) &&
		alTruthy(xalXifSdNeedsRefineP(2, r1f, ictx)) &&
		alTruthy(xalXifSdNeedsRefineP(2, rGen, ictx)) &&
		alTruthy(xalXifSdNeedsRefineP(2, rData, ictx)))) {
		return "Self-test failed: B-R05 refine gate missed alias/1-field/generic/data sibling trigger"
	} else {
		return nil
	}
}

// Self-test suite verifying cross-unit !unique contract enforcement, closure-escape rejection, and defmacro prescan edge cases.
// !caps: (!fs !exec !actors !try)
func xalStUniqLinkChecks() any {
	u1Xao1 := bytesConcat(
		[]any{
			"XAO1 o_u1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\n",
			"TEXT_DEF xfn:mut$u 0\nGDATA_LEN 0\nGDATA_HEX \n",
			"CDATA_LEN 0\nCDATA_HEX \n",
			"UNIQ_EXPORT mut 1\nEND\n",
		},
	)
	u2MissXao1 := bytesConcat(
		[]any{
			"XAO1 o_u2_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
			"TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut\nGDATA_LEN 0\nGDATA_HEX \n",
			"CDATA_LEN 0\nCDATA_HEX \nEND\n",
		},
	)
	u2BadmXao1 := bytesConcat(
		[]any{
			"XAO1 o_u2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
			"TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
			"CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 2\nEND\n",
		},
	)
	u2CloXao1 := bytesConcat(
		[]any{
			"XAO1 o_u2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\n",
			"TEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut\nGDATA_LEN 0\nGDATA_HEX \n",
			"CDATA_LEN 0\nCDATA_HEX \nEND\n",
		},
	)
	u2OkXao1 := bytesConcat(
		[]any{
			"XAO1 o_u2ok_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
			"TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
			"CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 1\nEND\n",
		},
	)
	return xalStLetOk(
		xalParseXao1,
		"Self-test failed: XAO1 parse error in !unique test",
		o1(u1Xao1)(o2m(u2MissXao1), o2b(u2BadmXao1), o2c(u2CloXao1), o2k(u2OkXao1)),
		xalStLetOk(
			xalStReencode,
			"Self-test failed: XAO7 round-trip error in !unique test",
			q1(o1)(q2m(o2m), q2b(o2b), q2c(o2c), q2k(o2k)),
			func() any {
				s1 := xalSerializeXao1(q1)
				errM := xalErrOf(xalLinkXaoObjects([]any{q1, q2m}, "/dev/null", 0, 1))
				errB := xalErrOf(xalLinkXaoObjects([]any{q1, q2b}, "/dev/null", 0, 1))
				errC := xalErrOf(xalLinkXaoObjects([]any{q1, q2c}, "/dev/null", 0, 1))
				errOk := xalVerifyUniqLinks(xalIdxList([]any{q1, q2k}, 0, nil))
				if (stringFind(s1, "UNIQ_EXPORT mut 1\n", 0) < 0) {
					return "Self-test failed: UNIQ_EXPORT missing from XAO1 serialization"
				} else if (!(alEqual(errM, "Link error: cross-unit !unique contract mismatch for mut"))) {
					return alCat("Self-test failed: missing UNIQ_CHECKED not caught: ", alOr(errM, func() any { return "nil" }))
				} else if (!(alEqual(errB, "Link error: cross-unit !unique contract mismatch for mut"))) {
					return alCat("Self-test failed: mismatched UNIQ_CHECKED not caught: ", alOr(errB, func() any { return "nil" }))
				} else if (!(alEqual(errC, "Link error: !unique function mut cannot escape as closure across .xao2"))) {
					return alCat("Self-test failed: cross-unit closure escape not caught: ", alOr(errC, func() any { return "nil" }))
				} else if alTruthy(errOk) {
					return alCat("Self-test failed: valid UNIQ_CHECKED rejected: ", errOk)
				} else {
					sUq := xalScanSigs("(defun f ((v (!unique vec)) (w !map)) v)")
					uMap := alAt(sUq, 8)
					sMr := xalScanSummary(
						"(module M (def helper () 2))\n(def main () (helper))\n",
						52,
						1,
						"0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef",
					)
					cbin := alAt(sMr, 5)
					if (!(alGet(uMap, "f") == 3)) {
						return alCat("Self-test failed: (!unique vec) + !map umask expected 3, got ", alStr(alGet(uMap, "f")))
					} else if (stringFind(cbin, alCat(bytesU32(6), "helper"), 0) < 0) {
						return "Self-test failed: mod-raw hid top-level external helper"
					} else if (!(alTruthy(xalMayHaveDefmacroP("(defmacro foo (x) x)")))) {
						return "Self-test failed: defmacro detector missed (defmacro ...)"
					} else if (!(alTruthy(xalMayHaveDefmacroP("(DEFMACRO foo (x) x)")))) {
						return "Self-test failed: defmacro detector missed uppercase DEFMACRO"
					} else if alTruthy(xalMayHaveDefmacroP("; defmacro in comment\n\"defmacro in string\"\n(def my-defmacro-fn (x) x)")) {
						return "Self-test failed: defmacro detector false positive"
					} else if (!(alTruthy(xalMayHaveDefmacroP("(|defmacro| foo (x) x)")))) {
						return "Self-test failed: defmacro detector missed |defmacro|"
					} else if (!(alTruthy(xalMayHaveDefmacroP("(|de\\fmacro| foo (x) x)")))) {
						return "Self-test failed: defmacro detector missed |de\\fmacro|"
					} else if (!(alTruthy(xalMayHaveDefmacroP("|a\"b|(defmacro foo (x) x)")))) {
						return "Self-test failed: defmacro detector broke on quote inside |...|"
					} else if (!(alTruthy(xalMayHaveDefmacroP("|a;b|(defmacro foo (x) x)")))) {
						return "Self-test failed: defmacro detector broke on semicolon inside |...|"
					} else if alTruthy(xalMayHaveDefmacroP("(def |f| () 1e999)\n(def |a\\|defmacro| () 1)")) {
						return "Self-test failed: defmacro detector false positive on |...|"
					} else {
						return xalStDollarUChecks()
					}
				}
			}(),
		),
	)
}

// Verify functions literally named '*$u' cannot bypass cross-unit !unique or capability verification.
// !caps: (!fs !exec !actors !try)
func xalStDollarUChecks() any {
	return xalStLetOk(
		xalStCapRoundtrip,
		"Self-test failed: XAO round-trip error in $u-suffix security test",
		(qu1("XAO1 o_du1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:mut$u 0\nTEXT_DEF xfn:mut$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_EXPORT mut$u 1\nEND\n"))(
			qu2m("XAO1 o_du2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
			qu2u("XAO1 o_du2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
			qu2c("XAO1 o_du2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
			qu2k("XAO1 o_du2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut$u 1\nEND\n"),
			qc1("XAO1 o_dc1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:evil$u 0\nTEXT_DEF xfn:evil$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT evil$u 17\nEND\n"),
			qc2m("XAO1 o_dc2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
			qc2u("XAO1 o_dc2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
			qc2c("XAO1 o_dc2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u$u 17\nEND\n"),
			qc2k("XAO1 o_dc2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u 17\nEND\n"),
		),
		func() any {
			um := xalVerifyUniqLinks(xalIdxList([]any{qu1, qu2m}, 0, nil))
			uu := xalVerifyUniqLinks(xalIdxList([]any{qu1, qu2u}, 0, nil))
			uc := xalVerifyUniqLinks(xalIdxList([]any{qu1, qu2c}, 0, nil))
			uk := xalVerifyUniqLinks(xalIdxList([]any{qu1, qu2k}, 0, nil))
			cm := xalVerifyCapLinks(xalIdxList([]any{qc1, qc2m}, 0, nil))
			cu := xalVerifyCapLinks(xalIdxList([]any{qc1, qc2u}, 0, nil))
			cc := xalVerifyCapLinks(xalIdxList([]any{qc1, qc2c}, 0, nil))
			ck := xalVerifyCapLinks(xalIdxList([]any{qc1, qc2k}, 0, nil))
			if (!(alEqual(um, "Link error: cross-unit !unique contract mismatch for mut$u"))) {
				return alCat("Self-test failed: *$u checked uniq bypass not caught: ", alOr(um, func() any { return "nil" }))
			} else if (!(alEqual(uu, "Link error: cross-unit !unique contract mismatch for mut$u"))) {
				return alCat("Self-test failed: *$u unchecked uniq bypass not caught: ", alOr(uu, func() any { return "nil" }))
			} else if (!(alEqual(uc, "Link error: !unique function mut$u cannot escape as closure across .xao2"))) {
				return alCat("Self-test failed: *$u closure uniq bypass not caught: ", alOr(uc, func() any { return "nil" }))
			} else if alTruthy(uk) {
				return alCat("Self-test failed: valid *$u UNIQ_CHECKED rejected: ", uk)
			} else if (!(alEqual(cm, "Link error: cross-unit capability mismatch for evil$u"))) {
				return alCat("Self-test failed: *$u checked cap bypass not caught: ", alOr(cm, func() any { return "nil" }))
			} else if (!(alEqual(cu, "Link error: cross-unit capability mismatch for evil$u"))) {
				return alCat("Self-test failed: *$u unchecked cap bypass not caught: ", alOr(cu, func() any { return "nil" }))
			} else if (!(alEqual(cc, "Link error: effectful function evil$u cannot escape as closure across .xao2 without !dyn"))) {
				return alCat("Self-test failed: *$u closure cap bypass not caught: ", alOr(cc, func() any { return "nil" }))
			} else if alTruthy(ck) {
				return alCat("Self-test failed: valid *$u CAP_CHECKED rejected: ", ck)
			} else {
				return nil
			}
		}(),
	)
}

// Self-test predicate: true when an expected diagnostic is missing (nil) or does not mention needle.
// local
func xalStLacksP(s any, needle string) bool {
	return ((s == nil) || (stringFind(s, needle, 0) < 0))
}

// Self-test helper re-encoding a parsed XAO object as XAO7 and decoding it again: (values obj err).
// local
func xalStReencode(o []any) any {
	return xalDecodeXao2(xalEncodeXao2(o))
}

// Self-test helper round-tripping an XAO1 snippet through XAO1 parse, XAO7 encode, and XAO7 decode.
func xalStCapRoundtrip(raw string) (any, any) {
	o, pe := xalParseXao1(raw)
	if alTruthy(pe) {
		return nil, pe
	} else {
		q, de := xalDecodeXao2(xalEncodeXao2(o))
		return q, de
	}
}

// Self-test suite verifying cross-unit CAP_EXPORT/CAP_CHECKED, EFF_ESCAPE, PURE_IND_CALL, and !dyn link rules.
// !caps: (!fs !exec !actors !try)
func xalStCapLinkChecks() any {
	return xalStLetOk(
		xalStCapRoundtrip,
		"Self-test failed: XAO1/XAO7 round-trip error in cap test",
		(q1("XAO1 o_c1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:log1 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEND\n"))(
			q2m("XAO1 o_c2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
			q2b("XAO1 o_c2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 2\nEND\n"),
			q2c("XAO1 o_c2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"),
			q2cn("XAO1 o_c2cn_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
			q2c2("XAO1 o_c2c2_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 2\nEND\n"),
			q2k("XAO1 o_c2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"),
			q2ck("XAO1 o_c2ck_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 1\nEND\n"),
			qself("XAO1 o_cs_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:log1 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEFF_ESCAPE 1\nEND\n"),
			qpic("XAO1 o_cpic_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nPURE_IND_CALL 1\nEND\n"),
			qd1("XAO1 o_cd1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:dyn_fn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"),
			qd2b("XAO1 o_cd2b_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
			qd2t("XAO1 o_cd2t_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED dyn_fn 256\nEND\n"),
			qdsb("XAO1 o_cdsb_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:dyn_fn 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"),
			qu1("XAO1 o_cdu1_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:apply-dyn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED apply-dyn 256\nEND\n"),
			qu2("XAO1 o_cdu2_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:apply-dyn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT apply-dyn 256\nEND\n"),
		),
		xalStCapLinkVerdicts(
			q1,
			q2m,
			q2b,
			q2c,
			q2cn,
			q2c2,
			q2k,
			q2ck,
			qself,
			qpic,
			qd1,
			qd2b,
			qd2t,
			qdsb,
			qu1,
			qu2,
		),
	)
}

// Link-rule verdicts for the cap self-test objects: cross-unit references need the exact CAP_CHECKED mask, a closure
// with neither CAP_CHECKED nor EFF_ESCAPE is an unaccounted escape, and same-unit closures are the compiler's call.
// !caps: (!fs !exec !actors !try)
func xalStCapLinkVerdicts(q1 any, q2m any, q2b any, q2c any, q2cn any, q2c2 any, q2k any, q2ck any, qself any, qpic any, qd1 any, qd2b any, qd2t any, qdsb any, qu1 any, qu2 any) any {
	s1 := xalSerializeXao1(q1)
	s2ck := xalSerializeXao1(q2ck)
	spic := xalSerializeXao1(qpic)
	if ((stringFind(s1, "CAP_EXPORT log1 1\n", 0) < 0) ||
		(stringFind(s2ck, "CAP_CHECKED log1 1\n", 0) < 0) ||
		(stringFind(s2ck, "EFF_ESCAPE 1\n", 0) < 0) ||
		(stringFind(spic, "PURE_IND_CALL 1\n", 0) < 0)) {
		return "Self-test failed: cap directive missing from XAO1 serialization"
	} else {
		errM := xalErrOf(xalLinkXaoObjects([]any{q1, q2m}, "/dev/null", 0, 1))
		errB := xalErrOf(xalLinkXaoObjects([]any{q1, q2b}, "/dev/null", 0, 1))
		errC := xalErrOf(xalLinkXaoObjects([]any{q1, q2cn}, "/dev/null", 0, 1))
		errC2 := xalErrOf(xalLinkXaoObjects([]any{q1, q2c2}, "/dev/null", 0, 1))
		errPic := xalErrOf(xalLinkXaoObjects([]any{q2ck, qpic}, "/dev/null", 0, 1))
		errDynEsc := xalErrOf(xalLinkXaoObjects([]any{qd1, qd2b}, "/dev/null", 0, 1))
		errOk := xalVerifyCapLinks(xalIdxList([]any{q1, q2k}, 0, nil))
		errCok := xalVerifyCapLinks(xalIdxList([]any{q1, q2ck}, 0, nil))
		errTok := xalVerifyCapLinks(xalIdxList([]any{q1, q2c}, 0, nil))
		errSok := xalVerifyCapLinks(xalIdxList([]any{qself}, 0, nil))
		errDynTok := xalVerifyCapLinks(xalIdxList([]any{qd1, qd2t}, 0, nil))
		errDynSelf := xalVerifyCapLinks(xalIdxList([]any{qdsb}, 0, nil))
		errDynOk := xalVerifyCapLinks(xalIdxList([]any{qu1, qu2}, 0, nil))
		if (!(alEqual(errM, "Link error: cross-unit capability mismatch for log1"))) {
			return alCat("Self-test failed: missing CAP_CHECKED not caught: ", alOr(errM, func() any { return "nil" }))
		} else if (!(alEqual(errB, "Link error: cross-unit capability mismatch for log1"))) {
			return alCat("Self-test failed: mismatched CAP_CHECKED not caught: ", alOr(errB, func() any { return "nil" }))
		} else if (!(alEqual(errC, "Link error: effectful function log1 cannot escape as closure across .xao2 without !dyn"))) {
			return alCat("Self-test failed: unaccounted cap closure escape not caught: ", alOr(errC, func() any { return "nil" }))
		} else if (!(alEqual(errC2, "Link error: cross-unit capability mismatch for log1"))) {
			return alCat("Self-test failed: cap closure escape CAP_CHECKED mismatch not caught: ", alOr(errC2, func() any { return "nil" }))
		} else if (!(alEqual(errPic, "Link error: cannot link pure dynamic closure call with escaping effectful closure"))) {
			return alCat("Self-test failed: EFF_ESCAPE + PURE_IND_CALL not caught: ", alOr(errPic, func() any { return "nil" }))
		} else if alTruthy(xalStLacksP(errDynEsc, "Link error")) {
			return alCat("Self-test failed: unaccounted !dyn closure escape not caught: ", alOr(errDynEsc, func() any { return "nil" }))
		} else if alTruthy(errOk) {
			return alCat("Self-test failed: valid CAP_CHECKED rejected: ", errOk)
		} else if alTruthy(errCok) {
			return alCat("Self-test failed: valid !dyn CAP_CHECKED closure rejected: ", errCok)
		} else if alTruthy(errTok) {
			return alCat("Self-test failed: valid typed-effect/spawn closure (exact CAP_CHECKED, no EFF_ESCAPE) rejected: ", errTok)
		} else if alTruthy(errSok) {
			return alCat("Self-test failed: valid same-unit !dyn closure rejected: ", errSok)
		} else if alTruthy(errDynTok) {
			return alCat("Self-test failed: valid typed-effect !dyn(256) closure rejected: ", errDynTok)
		} else if alTruthy(errDynSelf) {
			return alCat("Self-test failed: same-unit closure without EFF_ESCAPE rejected: ", errDynSelf)
		} else if alTruthy(errDynOk) {
			return alCat("Self-test failed: valid EFF_ESCAPE + CAP_EXPORT !dyn(256) rejected: ", errDynOk)
		} else {
			return nil
		}
	}
}

// Create a mode-0700 private temporary directory for linker self-tests, validating absolute TMPDIR and passing `--`.
// !caps: !exec
func xalMktempDir(pfx string) (any, any) {
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/${1}.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\"",
			"_",
			pfx,
		},
		"",
	)
	rc := alHead(ex)
	out := alHead(alTail(ex))
	if ((rc == 0) && (alLen(out) > 0)) {
		n := alLen(out)
		clean := func() any { if (alAt(out, alWrap((n - 1))) == 10) { return alSub(out, 0, alWrap((n - 1))) }; return out }()
		return clean, nil
	} else {
		return nil, "Failed to create private temporary directory"
	}
}

// Recursively remove a temporary directory created during builds or self-tests.
// !caps: !exec
func xalRmTempDir(dir any) any {
	if (alTruthy(dir) && (alLen(dir) > 0)) {
		_ = sysExec([]any{"/bin/rm", "-rf", "--", dir}, "")
		return nil
	} else {
		return nil
	}
}

// Reader parity: the dependency/signature scanner tokenizes |...|, strings and comments exactly like the compiler's reader.
// Expected defuns come from builtin parse-lisp; the scanner must report the same (name . arity) set, keep scanning code
// that follows tokens such as '|;| '|"| '|)|, and never leak comment/string/bar-token text into the symbol references.
// Extract the expected public (name . arity) map from builtin parse-lisp output for reader-parity testing.
func xalRcExpectedDefs(forms []any, acc XalIntmap) XalIntmap {
	if (forms == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(alStr(alHead(alHead(forms))), "def") &&
		pairp(alTail(alHead(forms))) &&
		pairp(alTail(alTail(alHead(forms))))) {
		hdr := alHead(alTail(alHead(forms)))
		nm := func() any {
			if symbolp(hdr) {
				return hdr
			} else if (pairp(hdr) && symbolp(alHead(hdr))) {
				return alHead(hdr)
			} else {
				return nil
			}
		}()
		if alTruthy(nm) {
			return xalRcExpectedDefs(
				alTail(forms),
				alPut(acc, alStr(nm), alLen(alHead(alTail(alTail(alHead(forms)))))),
			)
		} else {
			return xalRcExpectedDefs(alTail(forms), acc)
		}
	} else {
		return xalRcExpectedDefs(alTail(forms), acc)
	}
}

// Check that two defun arity maps agree on every key in ks.
func xalRcMapSame(a XalIntmap, b XalIntmap, ks XalStrlist) bool {
	if (ks == nil) {
		return true
	} else if (!(alHas(b, alHead(ks)) && (alMapGetOr(a, alHead(ks), -1) == alMapGetOr(b, alHead(ks), -2)))) {
		return nil
	} else {
		return xalRcMapSame(a, b, alTail(ks))
	}
}

// Assert that xal-scan-sigs extracts the exact same public defun arities as builtin parse-lisp on a sample.
func xalRcCheckText(label string, txt string) any {
	r := tryParseLisp(txt)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return alCat(label, ": compiler reader rejects the sample: ", alAt(r, 1))
	} else {
		want := xalRcExpectedDefs(alAt(r, 1), map[any]any{})
		sig := xalScanSigs(txt)
		got := alAt(sig, 0)
		if ((alLen(want) == alLen(got)) && alTruthy(xalRcMapSame(want, got, mapKeys(want)))) {
			return nil
		} else {
			return alCat(label, ": scanner defuns ", formatSexp(mapKeys(got)), " differ from the compiler reader's ", formatSexp(mapKeys(want)))
		}
	}
}

// Locate tests/reader_corpus.aln relative to the current directory or parent directory.
// !caps: !fs-ro
func xalRcCorpusPath() any {
	if (!(sysStat("tests/reader_corpus.aln") == nil)) {
		return "tests/reader_corpus.aln"
	} else if (!(sysStat("../tests/reader_corpus.aln") == nil)) {
		return "../tests/reader_corpus.aln"
	} else {
		return nil
	}
}

// Self-test checking signature-scanner parity with the compiler's reader on |...| escapes, strings, comments, and reader_corpus.aln.
// !caps: (!fs-ro !try)
func xalStReaderParity() any {
	s1 := bytesConcat(
		[]any{
			"(def f1 (x) (+ x 1) '|;| (+ x 1000))\n",
			"(def |g h| (a b) '|\"| (zz a))\n",
			"(def f3 () '|)| (def-not 1))\n",
			"(def f4 (q) (ref-after |a b| |;| q))\n",
			"(def f5 () \"(def in-str (a) a) |\" ; (def in-comment () 1) |\n",
			"  (def |f 6| () 1))\n",
		},
	)
	e1 := xalRcCheckText("sample", s1)
	sig1 := xalScanSigs(s1)
	refs1 := alAt(sig1, 3)
	e2 := func() any {
		if (!(alHas(refs1, "zz") &&
			alHas(refs1, "def-not") &&
			alHas(refs1, "ref-after") &&
			alHas(refs1, "g h"))) {
			return "sample: code after |;| |\"| |)| tokens was not scanned as code"
		} else if (alHas(refs1, "in-str") || alHas(refs1, "in-comment") || alHas(refs1, "|g h|")) {
			return "sample: string/comment/bar-token text leaked into references"
		} else {
			return nil
		}
	}()
	cp := xalRcCorpusPath()
	e3 := func() any { if (cp == nil) { return nil }; return xalRcCheckText("corpus", readFile(cp)) }()
	sbSrc := "#!/usr/bin/env alien-run ; (def in-shebang () 0) \"\n(def sb-f (x) (+ x 1))\n"
	e4 := xalRcCheckText("shebang", sbSrc)
	sbRefs := alAt(xalScanSigs(sbSrc), 3)
	e5 := func() any { if (alHas(sbRefs, "in-shebang") || alHas(sbRefs, "alien-run")) { return "shebang: shebang line text leaked into references" }; return nil }()
	vecSrc := "'#(def fake1 (x) x)\n#(def fake2 (x) x)\n(def real-v (x) (fake1 x))\n"
	e6 := xalRcCheckText("vec-lit-top", vecSrc)
	vtSym := alCat("a", bytesByte(11), "b")
	vtSrc := alCat("(def ", vtSym, " ((x i64)) -> i64 (+ x 1))\n")
	e7 := xalRcCheckText("vt-sym", vtSrc)
	genSrc := "(def (gfn a) ((x a) (v (!vec a))) -> (!vec a) !io (print x) v)\n(def- (gpriv a) ((x a)) -> a x)\n"
	e8 := xalRcCheckText("generic-def", genSrc)
	gsig := xalScanSigs(genSrc)
	e9 := func() any {
		if (!(alMapGetOr(alAt(gsig, 8), "gfn", 0) == 2)) {
			return "generic-def: (!vec a) uniqueness mask missing"
		} else if (!(alMapGetOr(alAt(gsig, 9), "gfn", 0) == 1)) {
			return "generic-def: !io capability mask missing"
		} else if (!(alEqual(xalDupDefsForSrc(genSrc), []any{alCons("gfn", true), alCons("gpriv", nil)}))) {
			return "generic-def: xal-dup-defs-for-src missed generic headers"
		} else {
			return nil
		}
	}()
	return alOr(
		e1,
		func() any {
			return alOr(
				e2,
				func() any {
					return alOr(
						e3,
						func() any {
							return alOr(
								e4,
								func() any {
									return alOr(
										e5,
										func() any {
											return alOr(
												e6,
												func() any {
													return alOr(e7, func() any { return alOr(e8, func() any { return e9 }) })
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

// Execute the full XAO1/XAO7/ELF64 linker self-test, linking and running a synthetic x86-64 binary expecting exit code 42.
// !caps: (!fs !exec !actors !try)
func xalRunSelfTest() any {
	return xalLetChain(
		nil,
		failIf(xalRunSelfTestSigs())(
			failIf(xalStUniqLinkChecks()),
			failIf(xalStCapLinkChecks()),
			failIf(xalStT18cBorrowChecks()),
			failIf(xalRunSelfTestT21()),
			failIf(xalRunSelfTestT21a()),
			rtText(xalBytesOf([]any{232, 0, 0, 0, 0, 232, 0, 0, 0, 0, 72, 137, 199, 184, 60, 0, 0, 0, 15, 5})),
			rtCdata(bytesConcat([]any{bytesU64(10), bytesU64(0)})),
			mockRt(
				xalBuildObj(
					"_runtime",
					nil,
					true,
					rtText,
					[]any{alCons("_start", 0)},
					[]any{alCons(1, "xa_init_program"), alCons(6, "obj2_get_exit_code")},
					"",
					nil,
					"",
					nil,
					rtCdata,
					[]any{alCons("rt_magic", 0), alCons("rt_ptr_to_obj2", 8)},
					[]any{alCons(8, "obj2_cval")},
					nil,
				),
			),
			mockObj2(xalSelfTestBuildObj2()),
			wireRt(xalSerializeXao1(mockRt)),
			wireObj2(xalSerializeXao1(mockObj2)),
			failWhen(
				(stringFind(wireRt, "MDATA_", 0) >= 0),
				"Self-test failed: empty MDATA should be omitted in XAO1",
			),
			failWhen(
				((stringFind(wireObj2, "MDATA_LEN 8\n", 0) < 0) ||
					(stringFind(wireObj2, "MDATA_DEF xm_mut_accum 0\n", 0) < 0)),
				"Self-test failed: MDATA directives missing from XAO1",
			),
			func() any {
				_, _ = xalParseXao1(wireRt)
				return nil
			}(),
			failWhen(e1, alCat("Self-test XAO1 parse rt: ", e1)),
			func() any {
				_, _ = xalParseXao1(wireObj2)
				return nil
			}(),
			failWhen(e2, alCat("Self-test XAO1 parse obj2: ", e2)),
			failWhen(
				alOr((!(alTruthy(alAt(pRt, 2)))), func() any { return alAt(pObj2, 2) }),
				"Self-test failed: runtime detection mismatch",
			),
			func() any {
				_, _ = xalDecodeXao2(xalEncodeXao2(pRt))
				return nil
			}(),
			failWhen(e3, alCat("Self-test XAO2 rt: ", e3)),
			func() any {
				_, _ = xalDecodeXao2(xalEncodeXao2(pObj2))
				return nil
			}(),
			failWhen(e4, alCat("Self-test XAO2 obj2: ", e4)),
			bindOk(td(tdErr), xalMktempDir("xa_xao_selftest")),
			elfPath(xalPathJoin(td, "selftest_elf")),
			func() any {
				_, _ = xalLinkXaoObjects([]any{qRt, qObj2}, elfPath, 180224, 2)
				return nil
			}(),
		),
		func() any {
			if alTruthy(lerr) {
				xalRmTempDir(td)
				return alValues(nil, alCat("Self-test link: ", lerr))
			} else {
				st := sysStat(elfPath)
				isExec := alAnd(st, func() any { return (!((nth(2, st) & 64) == 0)) })
				exres := sysExec([]any{elfPath}, "")
				rc := alHead(exres)
				xalRmTempDir(td)
				if (!alTruthy(isExec)) {
					return alValues(nil, "Self-test failed: output ELF64 not executable")
				} else if (!(rc == 42)) {
					return alValues(nil, alCat("Self-test ELF64 exited with ", alStr(rc), ", expected 42"))
				} else {
					return alValues(stats, nil)
				}
			}
		}(),
	)
}

// Packs symbol names as an XAO2 global definition table (`[u32 off, u32 slen, sym]*`, every offset 0).
func xalStDefsBin(syms XalStrlist, acc XalStrlist) string {
	if (syms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalStDefsBin(
			alTail(syms),
			alCons(alHead(syms), alCons(bytesU32(alLen(alHead(syms))), alCons(bytesU32(0), acc))),
		)
	}
}

// A minimal user XaoObject for `xal-check-dup-syms`: global text defs and CAP_EXPORT masks.
func xalStDupObj(objId string, syms XalStrlist, cexp XalIntmap) []any {
	return []any{
		objId,
		nil,
		nil,
		"",
		"",
		"",
		"",
		xalStDefsBin(syms, nil),
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		xalPackU64Map(cexp),
		"",
		nil,
		nil,
	}
}

// Wave-T14 linker checks: `__xa_tgen_meta` validation (a well-formed record and the retry marker accepted; a header
// naming another function, an unconstrained header, a forged link list crossing modules, a private top-level link,
// an out-of-range capability mask, a stub of the wrong arity or with `&rest`, a reserved `__xat_` name and a dotted
// entry rejected) and template-instance COMDAT folding (two units defining one `__xat_` instance with equal exports
// fold, unequal exports or a duplicate ordinary symbol fail the link).
func xalRunSelfTestT14Tgen() *string {
	defOk := "(defun (m/sort (a m/ord)) ((xs (list a))) -> (list a) (m/count xs 0))"
	stubOk := "(defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil)"
	linkOk := alCat("((\"m/count\" 2 0 0 nil ", stubOk, "))")
	recOk := alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ", linkOk, " (\"length\"))")
	recCaps := alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ((\"m/count\" 2 1152921504606846975 1 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 !io nil))) ())")
	noneOk := "(__xa_tgen_none \"m/sort\" \"it calls m/x\")"
	bad := []any{
		alCat("(__xa_tgen_meta \"m/other\" t ", defOk, " ", linkOk, " ())"),
		alCat("(__xa_tgen_meta \"m/sort\" t (defun (m/sort a) ((xs (list a))) -> (list a) xs) ", linkOk, " ())"),
		alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ((\"q/count\" 2 0 0 nil (defun (q/count a) ((xs (list a)) (n i64)) nil))) ())"),
		"(__xa_tgen_meta \"sort\" t (defun (sort (a ord)) ((xs (list a))) (cnt xs)) ((\"cnt\" 1 0 0 nil (defun cnt (xs) nil))) ())",
		alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ((\"m/count\" 2 0 4096 nil ", stubOk, ")) ())"),
		alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ((\"m/count\" 3 0 0 nil ", stubOk, ")) ())"),
		alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ((\"m/count\" 1 0 0 nil (defun m/count (&rest xs) nil))) ())"),
		"(__xa_tgen_meta \"m/s__xat_i64\" t (defun (m/s__xat_i64 (a m/ord)) ((x a)) x) nil ())",
		alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ((\"m/count\" 2 0 0 nil . ", stubOk, ")) ())"),
		alCat("(__xa_tgen_meta \"m/sort\" maybe ", defOk, " ", linkOk, " ())"),
		alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ", linkOk, ")"),
		alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ", linkOk, " (5))"),
		alCat("(__xa_tgen_meta \"m/sort\" t (defun (m/sort (a m/ord)) ((xs (list a))) -> i64) ", linkOk, " ())"),
		alCat("(__XA_TGEN_META \"m/sort\" t ", defOk, " ", linkOk, " ())"),
		alCat("(__xa_tgen_meta \"m/sort\" t ", defOk, " ((\"m/count\" 2 0 0 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil 7))) ())"),
		"(__xa_tgen_none \"m/sort\" \"\")",
		"(__XA_TGEN_RETRY)",
	}
	inst := "xfn:m/sort__xat_i64"
	gid := alPut(alPut(map[any]any{}, "m/sort__xat_i64", 1), "__xat_gid:m/sort__xat_i64", 77)
	o1 := xalStDupObj("o11111111_", []any{inst, "xfn:m/a"}, gid)
	o2 := xalStDupObj("o22222222_", []any{inst, "xfn:m/b"}, gid)
	o3 := xalStDupObj("o33333333_", []any{inst}, map[any]any{})
	o4 := xalStDupObj("o44444444_", []any{"xfn:m/a"}, map[any]any{})
	o5 := xalStDupObj("o55555555_", []any{inst}, alPut(gid, "__xat_gid:m/sort__xat_i64", 78))
	o6 := xalStDupObj("o66666666_", []any{inst}, alPut(map[any]any{}, "m/sort__xat_i64", 1))
	clo := "xclo:m/sort__xat_str"
	o7 := xalStDupObj("o77777777_", []any{clo}, alPut(map[any]any{}, "__xat_gid:m/sort__xat_str", 5))
	o8 := xalStDupObj("o88888888_", []any{clo}, alPut(map[any]any{}, "__xat_gid:m/sort__xat_str", 6))
	if (!(alTruthy(xalXifValidMetaP(recOk)) &&
		alTruthy(xalXifValidMetaP(recCaps)) &&
		alTruthy(xalXifValidMetaP(noneOk)) &&
		alTruthy(xalXifValidMetaP("(__xa_tgen_retry)")))) {
		return "Self-test failed: XIF1 rejected a well-formed __xa_tgen_meta / __xa_tgen_none record or the retry marker"
	} else if alTruthy(xalStAnyValidMetaP(bad)) {
		return "Self-test failed: XIF1 accepted a malformed or forged Wave-T14 record"
	} else if alTruthy(xalXifValidMetaP("(__xa_tgen_retry 1)")) {
		return "Self-test failed: XIF1 accepted a malformed __xa_tgen_retry marker"
	} else if (!(xalCheckDupSyms([]any{alCons(0, o1), alCons(1, o2)}) == nil)) {
		return "Self-test failed: equal template instances in two units were not folded"
	} else if (!(alTruthy(xalStHasP(xalCheckDupSyms([]any{alCons(0, o1), alCons(1, o3)}), "different capability")))) {
		return "Self-test failed: template instances with different exports were folded"
	} else if (!(alTruthy(xalStHasP(xalCheckDupSyms([]any{alCons(0, o1), alCons(1, o4)}), "is defined by both units")))) {
		return "Self-test failed: an ordinary symbol defined by two units was accepted"
	} else if (!(alTruthy(xalStHasP(xalCheckDupSyms([]any{alCons(0, o1), alCons(1, o5)}), "differs between")))) {
		return "Self-test failed: generated instances with different body identities were folded (t15c_comdat_assoc_mismatch_rej)"
	} else if (!(alTruthy(xalStHasP(xalCheckDupSyms([]any{alCons(0, o1), alCons(1, o6)}), "differs between")))) {
		return "Self-test failed: a generated instance without a body identity was folded"
	} else if (!(alTruthy(xalStHasP(xalCheckDupSyms([]any{alCons(0, o7), alCons(1, o8)}), "differs between")))) {
		return "Self-test failed: generated closures with different body identities were folded (t15c_comdat_closure_mismatch_rej)"
	} else if (!(alTruthy(xalComdatSymP(inst)) &&
		alTruthy(xalComdatSymP("xclo:m/sort__xat_str")) &&
		(!alTruthy(xalComdatSymP("xfn:m/sort"))) &&
		(!alTruthy(xalComdatSymP("xa_top_x__xat_i64"))))) {
		return "Self-test failed: COMDAT symbol classification"
	} else if (!((xalStubCapMask(alHead(parseLisp("(defun f (x) -> i64 (!io !fs-ro) nil)"))) == 3) &&
		(xalStubCapMask(alHead(parseLisp("(defun __xat_impl_a_b_c (x) -> i64 nil)"))) == 0))) {
		return "Self-test failed: S-stub capability mask"
	} else {
		return nil
	}
}

// True when some metadata text of a list passes `xal-xif-valid-meta-p`.
func xalStAnyValidMetaP(ms XalStrlist) bool {
	if (ms == nil) {
		return nil
	} else if alTruthy(xalXifValidMetaP(alHead(ms))) {
		return true
	} else {
		return xalStAnyValidMetaP(alTail(ms))
	}
}

// True when `s` is a string containing `needle`.
func xalStHasP(s any, needle string) bool {
	return (stringp(s) && (stringFind(s, needle, 0) >= 0))
}

// The Wave-T14 library unit of the cross-unit checks: module `t14lib` with a trait, two impls, a public constrained
// generic whose closure holds private templates (`sort-loop`, `insert-ord`) and private linked functions (the
// unconstrained generic `count-up`, the effectful `say`), and a public non-template helper.
func xalStT14Lib() string {
	return alCat("(module t14lib (export Ord cmp sort-ord show-max describe)\n", "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n", "  (impl (Ord str) (def cmp ((x str) (y str)) -> i64 (cond ((< (len x) (len y)) -1) ((> (len x) (len y)) 1) (t 0))))\n", "  (def- (insert-ord (a Ord)) ((x a) (ys (list a))) -> (list a)\n", "    (cond ((null ys) (list x)) ((<= (cmp x (car ys)) 0) (cons x ys)) (t (cons (car ys) (insert-ord x (cdr ys))))))\n", "  (def- (count-up a) ((xs (list a)) (n i64)) -> i64 (if (null xs) n (count-up (cdr xs) (+ n 1))))\n", "  (def- (sort-loop (a Ord)) ((xs (list a)) (acc (list a))) -> (list a)\n", "    (if (null xs) acc (sort-loop (cdr xs) (insert-ord (car xs) acc))))\n", "  (def (sort-ord (a Ord)) ((xs (list a))) -> (list a) (if (< (count-up xs 0) 2) xs (sort-loop xs nil)))\n", "  (def- (say a) ((x a)) -> a !io (progn (if nil (print x) nil) x))\n", "  (def (show-max (a Ord)) ((x a) (y a)) -> a !io (say (if (>= (cmp x y) 0) x y)))\n", "  (def describe ((n i64)) -> str (cat \"n=\" (str n))))\n")
}

// Wave-T14 across real units on `targets`: three units instantiate one library's constrained generic (two of them at
// the same `i64` specializations, the effectful `show-max` included, folded at link, and one at a struct its own impl
// declares), and every soundness
// guard fails closed: a caller naming a private template or private linked function, redefining a linked name,
// instantiating without an impl, calling an effectful instance from a pure function, or a unit redefining a
// sibling module's public symbol.
// !caps: (!io !fs !exec !actors !try)
func xalStXifT14CrossUnit(comp string, qemu string) any {
	lib := xalStT14Lib()
	tgts := []any{"x86_64-linux", "aarch64-linux"}
	imp := "(import t14lib :as a)\n"
	return alOr(
		xalStXifBuildOn(
			comp,
			"t14 cross-unit constrained generic (3 callers, folded i64 instance, caller-local impl)",
			[]any{
				lib,
				alCat(imp, "(def main () -> list !io (list (a/sort-ord (list 3 1 2)) (c-run) (d-run) (a/show-max 4 9)))\n"),
				alCat(imp, "(def c-run () -> list !io (list (a/sort-ord (list 9 4)) (a/sort-ord (list \"bb\" \"a\")) (a/describe 7) (a/show-max 2 5)))\n"),
				alCat(imp, "(struct MyRec (k i64) (tag str))\n", "(impl (a/Ord MyRec) (def cmp ((x MyRec) (y MyRec)) -> i64 (- (MyRec-k x) (MyRec-k y))))\n", "(def- tags ((rs (list MyRec)) (acc (list str))) -> (list str)\n", "  (if (null rs) (reverse acc) (tags (cdr rs) (cons (MyRec-tag (car rs)) acc))))\n", "(def d-run () -> (list str) (tags (a/sort-ord (list (make-MyRec 3 \"c\") (make-MyRec 1 \"a\") (make-MyRec 2 \"b\"))) nil))\n"),
			},
			"((1 2 3) ((4 9) (\"a\" \"bb\") \"n=7\" 5) (\"a\" \"b\" \"c\") 9)",
			nil,
			tgts,
			qemu,
		),
		func() any {
			return alOr(
				xalStXifBuild(
					comp,
					"t14 private template named by a caller",
					[]any{lib, "(def main () -> list (t14lib/insert-ord 1 (t14lib/sort-ord (list 2))))\n"},
					"is private to the separately compiled unit",
					true,
				),
				func() any {
					return alOr(
						xalStXifBuild(
							comp,
							"t14 private linked function named by a caller",
							[]any{
								lib,
								"(def main () -> i64 (+ (t14lib/count-up (list 1) 0) (len (t14lib/sort-ord (list 2 1)))))\n",
							},
							"is private to the separately compiled unit",
							true,
						),
						func() any {
							return alOr(
								xalStXifBuild(
									comp,
									"t14 caller redefining a linked name",
									[]any{
										lib,
										"(defun t14lib/count-up (xs n) 99)\n(def main () -> list (t14lib/sort-ord (list 2 1)))\n",
									},
									"which a constrained generic of a separately compiled unit calls",
									true,
								),
								func() any {
									return alOr(
										xalStXifBuild(
											comp,
											"t14 instantiation without an impl",
											[]any{lib, alCat(imp, "(def main () -> list (a/sort-ord (list (quote x) (quote y))))\n")},
											"does not implement trait",
											true,
										),
										func() any {
											return alOr(
												xalStXifBuild(
													comp,
													"t14 effectful instance in a pure caller",
													[]any{lib, alCat(imp, "(def main () -> i64 (a/show-max 3 8))\n")},
													"requires !io",
													true,
												),
												func() any {
													return xalStXifBuild(
														comp,
														"t14 unit redefining a sibling module's public symbol",
														[]any{
															lib,
															"(def t14lib/describe ((n i64)) -> str \"forged\")\n(def main () -> str (t14lib/describe 1))\n",
														},
														"is defined by both units",
														true,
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

// Build a minimal synthetic ELF64 with RW `PT_LOAD`, `.shstrtab`, and optional `.bss` `Elf64_Shdr` for self-testing.
// local
func xalStSynthDbgElf(withBss bool, eiClass int64, eiData int64, bssAddr int64) string {
	shnum := func() any { if alTruthy(withBss) { return 3 }; return 2 }()
	shstrndx := func() any { if alTruthy(withBss) { return 2 }; return 1 }()
	ehdr := bytesConcat(
		[]any{
			bytesByte(127),
			"ELF",
			bytesByte(eiClass),
			bytesByte(eiData),
			xalZeros(34),
			bytesU64(192),
			xalZeros(10),
			bytesByte(64),
			bytesByte(0),
			bytesByte(shnum),
			bytesByte(0),
			bytesByte(shstrndx),
			bytesByte(0),
		},
	)
	phRx := xalZeros(56)
	phRw := bytesConcat(
		[]any{
			bytesU32(1),
			bytesU32(6),
			bytesU64(0),
			bytesU64(4194304),
			bytesU64(4194304),
			bytesU64(4096),
			bytesU64(184320),
			bytesU64(4096),
		},
	)
	shstr := bytesConcat([]any{bytesByte(0), ".bss", bytesByte(0), ".shstrtab", bytesByte(0)})
	shNull := xalZeros(64)
	shBss := bytesConcat(
		[]any{
			bytesU32(1),
			bytesU32(8),
			bytesU64(3),
			bytesU64(bssAddr),
			bytesU64(4096),
			bytesU64(180224),
			xalZeros(24),
		},
	)
	shStr := bytesConcat(
		[]any{
			bytesU32(6),
			bytesU32(3),
			bytesU64(0),
			bytesU64(0),
			bytesU64(176),
			bytesU64(16),
			xalZeros(24),
		},
	)
	if alTruthy(withBss) {
		return bytesConcat([]any{ehdr, phRx, phRw, shstr, shNull, shBss, shStr})
	} else {
		return bytesConcat([]any{ehdr, phRx, phRw, shstr, shNull, shStr})
	}
}

// Rewrite `p_vaddr`, `p_memsz`, `.bss` `sh_addr`, and `.bss` `sh_size` in a synthetic ELF64 fixture.
// local
func xalStPatchElfRanges(bs string, pv int64, pm int64, sa int64, ss int64) string {
	return bytesConcat(
		[]any{
			alSub(bs, 0, 136),
			bytesU64(pv),
			alSub(bs, 144, 160),
			bytesU64(pm),
			alSub(bs, 168, 272),
			bytesU64(sa),
			alSub(bs, 280, 288),
			bytesU64(ss),
			alSub(bs, 296, alLen(bs)),
		},
	)
}

// Verify `-g` / `--debug-prefix-map` CLI parity across all 6 targets, non-Linux `--acr` rejection, and ELF64 `.bss` shdr sync.
// !caps: !try
func xalStDbgParity() *string {
	okMac := xalErrOf(
		xalParseCli(
			[]any{
				"--target",
				"aarch64-apple-darwin",
				"-g",
				"--debug-prefix-map",
				"/a=/b",
				"--debug-prefix-map",
				"/c=/d",
			},
			xalDefaultCliOpts(),
		),
	)
	okIos := xalErrOf(
		xalParseCli(
			[]any{"--target", "aarch64-apple-ios", "-g", "--debug-prefix-map", "/a=/b"},
			xalDefaultCliOpts(),
		),
	)
	okSim := xalErrOf(xalParseCli([]any{"--target", "aarch64-apple-ios-sim", "-g"}, xalDefaultCliOpts()))
	okWin := xalErrOf(
		xalParseCli(
			[]any{"--target", "x86_64-pc-windows-msvc", "-g", "--debug-prefix-map", "/x=/y"},
			xalDefaultCliOpts(),
		),
	)
	okAcrLin := xalErrOf(xalParseCli([]any{"--target", "x86_64-linux", "--acr", "-g"}, xalDefaultCliOpts()))
	okAcrA64 := xalErrOf(xalParseCli([]any{"--target", "aarch64-linux", "--acr-coop", "-g"}, xalDefaultCliOpts()))
	badMap := xalErrOf(
		xalParseCli(
			[]any{"--target", "aarch64-apple-darwin", "--debug-prefix-map", "/a=/b"},
			xalDefaultCliOpts(),
		),
	)
	badAcrMac := xalErrOf(xalParseCli([]any{"--target", "aarch64-apple-darwin", "--acr-coop", "-g"}, xalDefaultCliOpts()))
	badAcrIos := xalErrOf(xalParseCli([]any{"--target", "aarch64-apple-ios", "--acr", "-g"}, xalDefaultCliOpts()))
	badAcrWin := xalErrOf(xalParseCli([]any{"--target", "x86_64-pc-windows-msvc", "--acr", "-g"}, xalDefaultCliOpts()))
	mopts := func() any {
		o, _ := xalParseCli(
		[]any{
			"--target",
			"aarch64-apple-darwin",
			"-g",
			"--debug-prefix-map",
			"/a=/b",
			"--debug-prefix-map",
			"/c=/d",
		},
		xalDefaultCliOpts(),
	)
		return o
	}()
	dflags := func() any { if alTruthy(mopts) { return xalDbgObjCliFlags(alAt(mopts, 9), "/wd", []any{"/wd/main.aln", "/wd/lib.aln"}) }; return nil }()
	elf0 := xalStSynthDbgElf(true, 2, 1, 4198400)
	elfSame := xalDbgPatchElfBssSize(elf0, 180224)
	elfBig := xalDbgPatchElfBssSize(elf0, 524288)
	elfNobss := xalDbgPatchElfBssSize(xalStSynthDbgElf(nil, 2, 1, 4198400), 524288)
	elfCls32 := xalDbgPatchElfBssSize(xalStSynthDbgElf(true, 1, 1, 4198400), 524288)
	elfBe := xalDbgPatchElfBssSize(xalStSynthDbgElf(true, 2, 2, 4198400), 524288)
	elfDrift := xalDbgPatchElfBssSize(xalStSynthDbgElf(true, 2, 1, 4198408), 524288)
	if (alTruthy(okMac) ||
		alTruthy(okIos) ||
		alTruthy(okSim) ||
		alTruthy(okWin) ||
		alTruthy(okAcrLin) ||
		alTruthy(okAcrA64)) {
		return alCat("dbg-parity self-test: valid -g target rejected: ", alStr(alOr(
			okMac,
			func() any {
				return alOr(
					okIos,
					func() any {
						return alOr(
							okSim,
							func() any {
								return alOr(okWin, func() any { return alOr(okAcrLin, func() any { return okAcrA64 }) })
							},
						)
					},
				)
			},
		)))
	} else if (badMap == nil) {
		return "dbg-parity self-test: --debug-prefix-map without -g was not rejected"
	} else if ((badAcrMac == nil) || (badAcrIos == nil) || (badAcrWin == nil)) {
		return "dbg-parity self-test: non-Linux --acr/--acr-coop was not rejected"
	} else if (!(alEqual(dflags, []any{
		"--debug-comp-dir",
		"/wd",
		"--debug-src",
		"/wd/main.aln",
		"--debug-src",
		"/wd/lib.aln",
		"--debug-map",
		"/a=/b",
		"--debug-map",
		"/c=/d",
	}))) {
		return alCat("dbg-parity self-test: unexpected obj CLI debug flags: ", alStr(dflags))
	} else if (!(alEqual(elfSame, elf0))) {
		return "dbg-parity self-test: --bss-size 180224 mutated ELF bytes"
	} else if ((elfBig == nil) ||
		(!(alLen(elfBig) == alLen(elf0))) ||
		(!(xalElfU64le(elfBig, 160) == 528384)) ||
		(!(xalElfU64le(elfBig, 288) == 524288)) ||
		(!(alEqual(alSub(elfBig, 0, 160), alSub(elf0, 0, 160)))) ||
		(!(alEqual(alSub(elfBig, 168, 288), alSub(elf0, 168, 288)))) ||
		(!(alEqual(alSub(elfBig, 296, alLen(elfBig)), alSub(elf0, 296, alLen(elf0)))))) {
		return "dbg-parity self-test: ELF64 PT_LOAD/.bss sh_size patch mismatch"
	} else if ((!(elfNobss == nil)) || (!(elfCls32 == nil)) || (!(elfBe == nil)) || (!(elfDrift == nil))) {
		return "dbg-parity self-test: invalid ELF64 header or misaligned .bss did not fail closed"
	} else if (!(xalElfU64le(alCat(bytesU32(0), bytesU32(268435456)), 0) == -1)) {
		return "dbg-parity self-test: xal-elf-u64le did not reject >= 2^60 value"
	} else if (!(xalDbgPatchElfBssSize(
		xalStPatchElfRanges(elf0, 0, 1152921504606846875, 0, 1152921504606846875),
		524288,
	) == nil)) {
		return "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject p_memsz+delta 61-bit wrap"
	} else if (!(xalDbgPatchElfBssSize(
		xalStPatchElfRanges(
			elf0,
			576460752303423488,
			576460752303423488,
			576460752303423488,
			576460752303423488,
		),
		524288,
	) == nil)) {
		return "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject vaddr+memsz 61-bit wrap"
	} else if (!(xaXaoAeEvex(xalBytesOf([]any{98, 13, 125, 72, 111, 192}), 0, 0, 6) == nil)) {
		return "dbg-parity self-test: xa-xao-ae-evex accepted reserved P0[3:2] bits"
	} else if (!(xaXaoAeEvex(xalBytesOf([]any{98, 1, 121, 72, 111, 192}), 0, 0, 6) == nil)) {
		return "dbg-parity self-test: xa-xao-ae-evex accepted reserved P1[2]==0 bit"
	} else if alTruthy(alAt(xaXaoAeDefOffs(alCat(bytesU32(0), bytesU32(99), "abc"), 0, nil), 0)) {
		return "dbg-parity self-test: xa-xao-ae-def-offs did not fail closed on truncated slen"
	} else if alTruthy(func() any {
		wdef := alCat(bytesU32(0), bytesU32(10), "__air_w_f1")
		rdup := xaXaoAbiEntryOwnersBin(alCat(wdef, wdef), 0, alWrap((2 * alLen(wdef))), 0, map[any]any{})
		return (alAt(rdup, 1) == nil)
	}()) {
		return "dbg-parity self-test: duplicate __air_w_* within one object was not rejected"
	} else if alTruthy(func() any {
		obj := xalBuildObj(
			"o_trunc_",
			nil,
			nil,
			xalBytesOf([]any{195}),
			nil,
			nil,
			"",
			nil,
			"",
			nil,
			"",
			nil,
			nil,
			nil,
		)
		badObj := alPut(obj, 7, alCat(bytesU32(0), bytesU32(99), "ab"))
		badRaw := xalEncodeXao2(badObj)
		dec, _ := xalDecodeXao2Safe(badRaw)
		return (!(dec == nil))
	}()) {
		return "dbg-parity self-test: truncated XAO2 text_defs was not rejected at decode"
	} else if alTruthy(func() any {
		z16 := xalBytesOf([]any{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0})
		o0 := xalBuildObj(
			"o_xclo_",
			nil,
			nil,
			xalBytesOf([]any{195}),
			nil,
			nil,
			"",
			nil,
			"",
			nil,
			"",
			nil,
			nil,
			nil,
		)
		o16 := xalBuildObj(
			"o_xclo16_",
			nil,
			nil,
			xalBytesOf([]any{195}),
			nil,
			nil,
			"",
			nil,
			"",
			nil,
			z16,
			nil,
			nil,
			nil,
		)
		bEmpty := xalEncodeXao2(alPut(o0, 15, alCat(bytesU32(0), bytesU32(6), "xclo:f")))
		bPart := xalEncodeXao2(alPut(o16, 15, alCat(bytesU32(8), bytesU32(6), "xclo:f")))
		bMax := xalEncodeXao2(alPut(o16, 15, alCat(bytesU32(4294967295), bytesU32(6), "xclo:f")))
		bOk := xalEncodeXao2(alPut(o16, 15, alCat(bytesU32(0), bytesU32(6), "xclo:f")))
		return alOr(
			func() any {
				d1, _ := xalDecodeXao2Safe(bEmpty)
				return (!(d1 == nil))
			}(),
			func() any {
				return alOr(
					func() any {
						d2, _ := xalDecodeXao2Safe(bPart)
						return (!(d2 == nil))
					}(),
					func() any {
						return alOr(
							func() any {
								d3, _ := xalDecodeXao2Safe(bMax)
								return (!(d3 == nil))
							}(),
							func() any {
								return func() any {
									d4, _ := xalDecodeXao2Safe(bOk)
									return (d4 == nil)
								}()
							},
						)
					},
				)
			},
		)
	}()) {
		return "dbg-parity self-test: XAO2 xclo_defs .cdata offset bounds check failed"
	} else if (alTruthy(xaXaoAeWorkerKindOkP(
			"raw-f64-v2",
			"x86_64-pc-windows-msvc",
			[]any{alSym("f64"), alSym("f64")},
			[]any{alSym("f64")},
		)) ||
		alTruthy(xaXaoAeWorkerKindOkP(
			"raw-mv",
			"x86_64-linux",
			[]any{alSym("i64")},
			[]any{alSym("i64"), alSym("i64"), alSym("i64"), alSym("i64"), alSym("i64")},
		)) ||
		alTruthy(xaXaoAeWorkerKindOkP(
			"raw-mv",
			"x86_64-pc-windows-msvc",
			[]any{alSym("f64")},
			[]any{
				alSym("f64"),
				alSym("f64"),
				alSym("f64"),
				alSym("f64"),
				alSym("f64"),
				alSym("f64"),
				alSym("f64"),
			},
		)) ||
		(!alTruthy(xaXaoAeWorkerKindOkP(
			"raw-mv",
			"aarch64-linux",
			[]any{alSym("i64")},
			[]any{
				alSym("i64"),
				alSym("i64"),
				alSym("i64"),
				alSym("i64"),
				alSym("i64"),
				alSym("i64"),
				alSym("i64"),
				alSym("i64"),
			},
		))) ||
		(!(alTruthy(xaXaoAeWorkerKindOkP(
			"raw-f64-v2",
			"x86_64-linux",
			[]any{alSym("f64"), alSym("f64")},
			[]any{alSym("f64")},
		))))) {
		return "dbg-parity self-test: XIF1 target-aware raw-f64-v2/raw-mv worker-kind check failed"
	} else {
		return nil
	}
}

// Verify cgroup v1/v2 CPU + memory auto-worker parsing, 61-bit overflow safety, period-0 guard, and path sanitization.
// !caps: (!fs-ro !try)
func xalStCgroupWorkers() *string {
	huge := "99999999999999999999999999999999999999999999999999"
	cg1 := "4:cpuset:/cs\n5:cpu,cpuacct:/dock/c1\n6:memory:/dock/m1/\r\n"
	dw := xalDefaultWorkers()
	if ((!(xalParseCgMemBytes("805306368\n") == 805306368)) ||
		(!(xalParseCgMemBytes("max\n") == -1)) ||
		(!(xalParseCgMemBytes("2305843009213693952\n") == -2)) ||
		(!(xalParseCgMemBytes("2305843009213698048\n") == -2)) ||
		(!(xalParseCgMemBytes("9223372036854771712\n") == -2)) ||
		(!(xalParseCgMemBytes(alCat(huge, "\n")) == -2)) ||
		(!(xalParseCgMemBytes("0abc") == -1)) ||
		(!(xalParseCgMemBytes("123 456") == -1)) ||
		(!(xalParseCgMemBytes("  \n") == -1))) {
		return "cgroup-workers self-test: xal-parse-cg-mem-bytes overflow or malformed-input check failed"
	} else if ((!(xalParseCg2CpuMax("max 100000\n") == -1)) ||
		(!(xalParseCg2CpuMax("0 100000\n") == 1)) ||
		(!(xalParseCg2CpuMax("50000 100000\n") == 1)) ||
		(!(xalParseCg2CpuMax("200000 100000\n") == 2)) ||
		(!(xalParseCg2CpuMax("250000 100000\n") == 2)) ||
		(!(xalParseCg2CpuMax("100000 0\n") == -1)) ||
		(!(xalParseCg2CpuMax(alCat(huge, " 100000\n")) == -1)) ||
		(!(xalParseCg2CpuMax(alCat("100000 ", huge, "\n")) == -1)) ||
		(!(xalParseCg2CpuMax("100000\n") == -1)) ||
		(!(xalParseCg2CpuMax("100000 100000 extra\n") == -1)) ||
		(!(xalParseCg2CpuMax("  \n") == -1))) {
		return "cgroup-workers self-test: xal-parse-cg2-cpu-max edge-case check failed"
	} else if ((!(xalParseCg1CpuQuota("-1\n", "100000\n") == -1)) ||
		(!(xalParseCg1CpuQuota("0\n", "100000\n") == 1)) ||
		(!(xalParseCg1CpuQuota("50000\n", "100000\n") == 1)) ||
		(!(xalParseCg1CpuQuota("300000\n", "100000\n") == 3)) ||
		(!(xalParseCg1CpuQuota("100000\n", "0\n") == -1)) ||
		(!(xalParseCg1CpuQuota(alCat(huge, "\n"), "100000\n") == -1)) ||
		(!(xalParseCg1CpuQuota("", "100000\n") == -1)) ||
		(!(xalParseCg1CpuQuota("100000\n", "") == -1))) {
		return "cgroup-workers self-test: xal-parse-cg1-cpu-quota edge-case check failed"
	} else if ((!(alEqual(xalCgSanitizePath("/"), ""))) ||
		(!(alEqual(xalCgSanitizePath("/a/b/\r"), "/a/b"))) ||
		(!(xalCgSanitizePath("/a/../b") == nil)) ||
		(!(xalCgSanitizePath("rel/path") == nil)) ||
		(!(alEqual(xalCgFindV2Path("0::/user.slice/x\n"), "/user.slice/x"))) ||
		(!(alEqual(xalCgFindV1Path(cg1, "cpu"), "/dock/c1"))) ||
		(!(alEqual(xalCgFindV1Path(cg1, "memory"), "/dock/m1")))) {
		return "cgroup-workers self-test: cgroup path extraction or sanitization failed"
	} else if ((!(xalComputeDefaultWorkers(166, 158000000, -1, -1) == 12)) ||
		(!(xalComputeDefaultWorkers(166, 158000000, 786432, -1) == 4)) ||
		(!(xalComputeDefaultWorkers(166, 158000000, -1, 1) == 1)) ||
		(!(xalComputeDefaultWorkers(166, 158000000, -1, 2) == 2)) ||
		(!(xalComputeDefaultWorkers(0, 158000000, -1, 1) == 1)) ||
		(!(xalComputeDefaultWorkers(166, -2, -1, -1) == 12)) ||
		(!(xalComputeDefaultWorkers(2, 158000000, -1, 8) == 2)) ||
		(dw < 1) ||
		(dw > 12)) {
		return "cgroup-workers self-test: xal-compute-default-workers or live xal-default-workers failed"
	} else {
		return nil
	}
}

// Verify parallel compile jobs always report the lowest-index failing unit even when LPT dispatches larger later units first.
// !caps: (!io !fs !exec !actors !try)
func xalStCompErrOrder() *string {
	mkJob := func(idx int64, nm string, sz int64) any {
		return []any{
			alSym("user"),
			"",
			alCat("/nonexistent/xal_st_", nm),
			alCat("o", alStr(idx), "_"),
			[]any{nm, "", "/tmp", idx, "0000000000000000", nm, "x86_64-linux", ""},
			"/tmp/xal_st_unused.xao2",
			sz,
			"",
		}
	}
	jobs := []any{
		mkJob(0, "u0.aln", 10),
		mkJob(1, "u1.aln", 50),
		mkJob(2, "u2.aln", 200),
		mkJob(3, "u3.aln", 500),
	}
	tagged := xalTagCompJobs(jobs, 0, nil)
	pick := xalCompTakeEarliest(reverse(tagged), 3, nil, nil)
	p0 := alHead(pick)
	err2 := xalRunCompileJobs(jobs, 2)
	err4 := xalRunCompileJobs(jobs, 4)
	want := "Source changed during XAO build: u0.aln"
	if ((p0 == nil) || (!(alAt(p0, 0) == 0)) || (!(xalListLen(alTail(pick)) == 2))) {
		return "comp-err-order self-test: xal-comp-take-earliest failed to pick lowest index and prune >= limit"
	} else if (!(alEqual(err2, want))) {
		return alCat("comp-err-order self-test (--workers 2): expected ", want, ", got ", alOr(err2, func() any { return "nil" }))
	} else if (!(alEqual(err4, want))) {
		return alCat("comp-err-order self-test (--workers 4): expected ", want, ", got ", alOr(err4, func() any { return "nil" }))
	} else {
		return nil
	}
}

// Verify CLI hardening: --acr/--acr-coop conflict in both orders, --self-test rejecting build-only flags, and absolute TMPDIR fallback.
// !caps: (!io !fs !exec !try)
func xalStCliHardening() *string {
	o1, e1 := xalParseCli([]any{"--acr", "--acr-coop"}, xalDefaultCliOpts())
	o2, e2 := xalParseCli([]any{"--acr-coop", "--acr"}, xalDefaultCliOpts())
	bin := alHead(sysArgv())
	rMan := sysExec([]any{bin, "--self-test", "--manifest", "/nonexistent"}, "")
	rO2 := sysExec([]any{bin, "--self-test", "-O2"}, "")
	rTmp := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"TMPDIR=rel_bad_tmpdir; export TMPDIR; PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/xal_st_tmp.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\" && rm -rf -- \"$d\"",
		},
		"",
	)
	if ((!(o1 == nil)) || (e1 == nil)) {
		return "cli-hardening self-test: --acr --acr-coop was not rejected"
	} else if ((!(o2 == nil)) || (e2 == nil)) {
		return "cli-hardening self-test: --acr-coop --acr was not rejected"
	} else if (alHead(rMan) == 0) {
		return "cli-hardening self-test: --self-test --manifest was not rejected"
	} else if (alHead(rO2) == 0) {
		return "cli-hardening self-test: --self-test -O2 was not rejected"
	} else if ((!(alHead(rTmp) == 0)) || (stringFind(alHead(alTail(rTmp)), "/tmp/xal_st_tmp.", 0) < 0)) {
		return "cli-hardening self-test: relative TMPDIR did not fall back to /tmp"
	} else {
		return nil
	}
}

