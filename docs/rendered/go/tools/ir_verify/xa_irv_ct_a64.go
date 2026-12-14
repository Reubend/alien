// [Alien pure view (go) | 84 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alValues(xs ...any) []any { return xs }

// True when r is an encodable AArch64 register index in 0..31.
func xcaRegOkP(r any) bool {
	return (alTruthy(fixnump(r)) && (r >= 0) && (r <= 31))
}

// True when k is a fixnum in [lo, hi].
func xcaImmOkP(k any, lo int64, hi int64) bool {
	return (alTruthy(fixnump(k)) && (k >= lo) && (k <= hi))
}

// Value of operand register r where 31 encodes xzr.
func xcaRz(st any, r int64) any {
	if (r == 31) {
		return xctConst(0)
	} else {
		return xcbReg(st, r)
	}
}

// Write register r (31 = xzr, discarded) with a value number.
func xcaWz(st any, r int64, av any, vn any) any {
	if (r == 31) {
		return st
	} else {
		return xcbSetVn(st, r, av, vn)
	}
}

// Current sp offset relative to the entry sp, or nil when untracked.
func xcaSp(st any) any {
	return xctSo(xcbReg(st, 31))
}

// Key of vector register n.
func xcaV(n int64) int64 {
	return alWrap((32 + n))
}

// Abstract value of the thread control block pointer held in x28 (position 0 tracks offsets added to it).
func xcaTcAv() any {
	return xctWithPo(xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, "tcb", true), nil), 0)
}

// Exact thread-control-block byte offset of base value b plus disp, or nil when b is not the TCB pointer.
func xcaTcOff(b any, disp int64) any {
	rs := xctRs(b)
	if ((!(rs == nil)) &&
		alHas(rs, "tcb") &&
		(xavListLen(mapKeys(rs)) == 1) &&
		numberp(xctPo(b)) &&
		(xctSo(b) == nil)) {
		return xcbFxAdd(xctPo(b), disp)
	} else {
		return nil
	}
}

// Canonical x86-64 condition name for an AArch64 condition after a compare (al is kept as "al").
func xcaCc(cc string) string {
	if alEqual(cc, "eq") {
		return "e"
	} else if (alEqual(cc, "cs") || alEqual(cc, "hs")) {
		return "ae"
	} else if (alEqual(cc, "cc") || alEqual(cc, "lo")) {
		return "b"
	} else if alEqual(cc, "mi") {
		return "s"
	} else if alEqual(cc, "pl") {
		return "ns"
	} else if alEqual(cc, "vs") {
		return "o"
	} else if alEqual(cc, "vc") {
		return "no"
	} else if alEqual(cc, "hi") {
		return "a"
	} else if alEqual(cc, "ls") {
		return "be"
	} else if alEqual(cc, "lt") {
		return "l"
	} else if alEqual(cc, "gt") {
		return "g"
	} else {
		return cc
	}
}

// Decide AArch64 condition cc from the current flags source: 1 always, 0 never, -1 data dependent.
func xcaDecide(cc string, src any) int64 {
	k := xcaCc(cc)
	if (alEqual(k, "al") || alEqual(k, "nv")) {
		return 1
	} else if (pairp(src) && alEqual(alHead(src), "nzcv")) {
		return xcaNzcvDecide(cc, nth(1, src))
	} else {
		return xcbDecide(k, src)
	}
}

// Flags source of a logical result r (ands/tst set C = V = 0, so only Z is decided).
func xcaLogicSrc(r any) any {
	if (alTruthy(xctKnownP(r)) && (xctKo(r) == 0)) {
		return []any{"zf", 1}
	} else if (!(xctKo(r) == 0)) {
		return []any{"zf", 0}
	} else {
		return nil
	}
}

// Element size of a logical immediate (N, imms): 64 when N = 1, else 32/16/8/4/2 from the leading ones of imms.
func xcaBmEsize(n int64, imms int64) int64 {
	if (n == 1) {
		return 64
	} else if ((imms & 32) == 0) {
		return 32
	} else if ((imms & 16) == 0) {
		return 16
	} else if ((imms & 8) == 0) {
		return 8
	} else if ((imms & 4) == 0) {
		return 4
	} else {
		return 2
	}
}

// Bit i (0..63) of the decoded logical immediate (N, immr, imms): an element of S+1 ones rotated right by R.
func xcaBmBit(n int64, immr int64, imms int64, i int64) bool {
	e := xcaBmEsize(n, imms)
	m := alWrap((e - 1))
	j := (i & m)
	return ((alWrap((j + (immr & m))) & m) <= (imms & m))
}

// Low-16-bit pattern of the logical immediate from bit i (accumulated into acc).
func xcaBmLo(n int64, immr int64, imms int64, i int64, acc int64) int64 {
	if (i >= 16) {
		return acc
	} else {
		return xcaBmLo(
			n,
			immr,
			imms,
			alWrap((i + 1)),
			func() any { if alTruthy(xcaBmBit(n, immr, imms, i)) { return (acc | alWrap(alShl(1, i))) }; return acc }(),
		)
	}
}

// True when any bit i..hi of the logical immediate is set.
func xcaBmAny(n int64, immr int64, imms int64, i int64, hi int64) bool {
	if (i > hi) {
		return nil
	} else if alTruthy(xcaBmBit(n, immr, imms, i)) {
		return true
	} else {
		return xcaBmAny(n, immr, imms, alWrap((i + 1)), hi)
	}
}

// Public abstract value of a logical immediate: exact low 16 bits, hz when bits 16..63 are clear, a fixnum when bits
// 60..63 agree, nn when bit 63 is clear.
func xcaBmAv(n int64, immr int64, imms int64) any {
	lo := xcaBmLo(n, immr, imms, 0, 0)
	hz := (!(alTruthy(xcaBmAny(n, immr, imms, 16, 63))))
	top := xcaBmBit(n, immr, imms, 63)
	fx_2 := alOr(
		hz,
		func() any {
			return (alEq(top, xcaBmBit(n, immr, imms, 62)) &&
				alEq(top, xcaBmBit(n, immr, imms, 61)) &&
				alEq(top, xcaBmBit(n, immr, imms, 60)))
		},
	)
	v := xctMk(nil, (lo ^ 65535), lo, hz, fx_2, nil, nil)
	if (alTruthy(hz) || (!(alTruthy(xcaBmBit(n, immr, imms, 63))))) {
		return xctWithNn(v)
	} else {
		return v
	}
}

// 2^(16*hw) for a wide-move halfword index.
func xcaPow16(hw int64) int64 {
	if (hw == 0) {
		return 1
	} else if (hw == 1) {
		return 65536
	} else if (hw == 2) {
		return 4294967296
	} else {
		return 281474976710656
	}
}

// movk into bits 48..63 with imm: the low 16 bits of old are kept, and imm alone fixes the sign and magnitude class, so
// the result is a fixnum when bits 60..63 all agree (imm <= 0x0fff or imm >= 0xf000) and non-negative when bit 63
// is clear.
func xcaMovkTop(old any, imm int64) any {
	r := xctMk(xctS(old), xctKz(old), xctKo(old), nil, ((imm <= 4095) || (imm >= 61440)), nil, nil)
	if (imm <= 32767) {
		return xctWithNn(r)
	} else {
		return r
	}
}

// Public value of a wide constant u (any integer, read as the signed 64-bit register value it denotes): exact when
// that value is a fixnum, else only its low 16 bits lo.
func xcaWideAv(u any, lo int64) any {
	w := xcaWrap64(u)
	if alTruthy(xctFixP(w)) {
		return xctConst(w)
	} else {
		return xctMk(nil, (lo ^ 65535), lo, nil, nil, nil, nil)
	}
}

// The signed 64-bit two's-complement value of the integer u (e.g. a movn result -1 - imm * 2^(16 hw)).
func xcaWrap64(u any) any {
	m := alMod(u, alBigInt("18446744073709551616"))
	if (m >= alBigInt("9223372036854775808")) {
		return (m - alBigInt("18446744073709551616"))
	} else {
		return m
	}
}

// Carry the pointer provenance of source a onto a partial rewrite r (movk, sbfm): a stack pointer whose offset is
// lost becomes unattributed, and the exact offset positions are dropped (a TCB pointer then fails closed).
func xcaKeepRs(r any, a any) any {
	rs := xctMemRs(a)
	if (rs == nil) {
		return r
	} else {
		return xctWithPo(xctWithRs(r, rs, nil), nil)
	}
}

// movz / movn / movk rd, imm, lsl #16*hw.
func xcaStepMovw(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	d := nth(1, ins)
	imm := nth(2, ins)
	hw := nth(3, ins)
	if (!((xavListLen(ins) == 4) &&
		alTruthy(xcaRegOkP(d)) &&
		alTruthy(xcaImmOkP(imm, 0, 65535)) &&
		alTruthy(xcaImmOkP(hw, 0, 3)))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 register or wide-move operand in ", alStr(op), " (fail closed)"),
		), st, 3, nil
	} else {
		u := (imm * xcaPow16(hw))
		old := xcaRz(st, d)
		r := func() any {
			if alEq(op, alSym("movz")) {
				return xcaWideAv(u, func() any { if (hw == 0) { return imm }; return 0 }())
			} else if alEq(op, alSym("movn")) {
				return xcaWideAv((-1 - u), func() any { if (hw == 0) { return (imm ^ 65535) }; return 65535 }())
			} else if ((hw == 0) && alTruthy(xctHz(old))) {
				return xcaKeepRs(xctConst(imm), old)
			} else if (hw == 0) {
				return xcaKeepRs(xctMk(xctS(old), (imm ^ 65535), imm, nil, nil, nil, nil), old)
			} else if alTruthy(xctKnownP(old)) {
				return xcaKeepRs(xcaWideAv((xctKo(old) + u), xctKo(old)), old)
			} else if (hw == 3) {
				return xcaKeepRs(xcaMovkTop(old, imm), old)
			} else {
				return xcaKeepRs(xctMk(xctS(old), xctKz(old), xctKo(old), nil, nil, nil, nil), old)
			}
		}()
		return c, xcaWz(st, d, r, xcbFresh(idx)), 0, nil
	}
}

// Apply a constant shift kind ("lsl" / "lsr" / "asr") by k to av; a known small constant stays an exact constant. A
// shifted stack address loses its offset, so its region set becomes unattributed (xct-mem-rs).
func xcaShiftAv(av any, kind string, k int64) any {
	if (k == 0) {
		return av
	} else if (alTruthy(xctKnownP(av)) && alEqual(kind, "lsl") && (alWrap((k + 16)) < 60)) {
		return xctWithRs(xctConst(alWrap(alShl(xctKo(av), k))), xctMemRs(av), nil)
	} else if (alTruthy(xctKnownP(av)) && (!(alEqual(kind, "lsl")))) {
		return xctWithRs(xctConst(alShr(xctKo(av), k)), xctMemRs(av), nil)
	} else if alEqual(kind, "lsl") {
		return xctShlK(av, k)
	} else if alEqual(kind, "lsr") {
		return xctWithNn(xctShrK(av, k, nil))
	} else {
		return xctShrK(av, k, true)
	}
}

// Shift kind of a shifted-register mnemonic suffix, or nil for the plain register form.
func xcaShKind(op any) any {
	s := alStr(op)
	if alTruthy(xavStrEndsWithP(s, "-lsl")) {
		return "lsl"
	} else if alTruthy(xavStrEndsWithP(s, "-lsr")) {
		return "lsr"
	} else if alTruthy(xavStrEndsWithP(s, "-asr")) {
		return "asr"
	} else {
		return nil
	}
}

// Result of a two-operand integer op family (add/sub/and/bic/orr/orn/eor) on abstract values a and b.
func xcaAlu2(fam string, a any, b any) any {
	if alEqual(fam, "add") {
		return xctAddsub(a, b, nil)
	} else if alEqual(fam, "sub") {
		return xctAddsub(a, b, true)
	} else if alEqual(fam, "and") {
		return xctAnd(a, b)
	} else if alEqual(fam, "bic") {
		return xctAnd(a, xctNot(b))
	} else if alEqual(fam, "orr") {
		return xctOr(a, b)
	} else if alEqual(fam, "orn") {
		return xctOr(a, xctNot(b))
	} else {
		return xctXor(a, b)
	}
}

// Operation family of a register ALU mnemonic.
func xcaAluFam(op any) string {
	s := alStr(op)
	if alTruthy(xavStrStartsWithP(s, "adds")) {
		return "add"
	} else if alTruthy(xavStrStartsWithP(s, "add")) {
		return "add"
	} else if alTruthy(xavStrStartsWithP(s, "subs")) {
		return "sub"
	} else if alTruthy(xavStrStartsWithP(s, "sub")) {
		return "sub"
	} else if alTruthy(xavStrStartsWithP(s, "and")) {
		return "and"
	} else if alTruthy(xavStrStartsWithP(s, "bic")) {
		return "bic"
	} else if alTruthy(xavStrStartsWithP(s, "orr")) {
		return "orr"
	} else if alTruthy(xavStrStartsWithP(s, "orn")) {
		return "orn"
	} else {
		return "eor"
	}
}

// Register ALU forms (add/sub/adds/subs/and/bic/orr/orn/eor, shifted forms, add-ext/sub-ext, mvn, neg). x - x and
// x ^ x are public zeros; adds/subs set the flags (subs with compare semantics).
func xcaStepAlu(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	d := nth(1, ins)
	unary := (alEq(op, alSym("mvn-r")) || alEq(op, alSym("neg-r")))
	ext := (alEq(op, alSym("add-ext")) || alEq(op, alSym("sub-ext")))
	n := func() any { if alTruthy(unary) { return 31 }; return nth(2, ins) }()
	m := func() any { if alTruthy(unary) { return nth(2, ins) }; return nth(3, ins) }()
	kind := xcaShKind(op)
	ok := alAnd(
		(xavListLen(ins) == func() any {
			if alTruthy(unary) {
				return 3
			} else if (!(kind == nil)) {
				return 5
			} else {
				return 4
			}
		}()),
		func() any {
			return alAnd(
				xcaRegOkP(d),
				func() any {
					return alAnd(
						xcaRegOkP(n),
						func() any {
							return alAnd(
								xcaRegOkP(m),
								func() any {
									return alOr((kind == nil), func() any { return xcaImmOkP(nth(4, ins), 0, 63) })
								},
							)
						},
					)
				},
			)
		},
	)
	if (!alTruthy(ok)) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 register or shift operand in ", alStr(op), " (fail closed)"),
		), st, 3, nil
	} else {
		fam := func() any {
			if alEq(op, alSym("mvn-r")) {
				return "orn"
			} else if alEq(op, alSym("neg-r")) {
				return "sub"
			} else {
				return xcaAluFam(op)
			}
		}()
		a := func() any { if alTruthy(ext) { return xcbReg(st, n) }; return xcaRz(st, n) }()
		b := func() any { if (kind == nil) { return xcaRz(st, m) }; return xcaShiftAv(xcaRz(st, m), kind, nth(4, ins)) }()
		same := ((kind == nil) &&
			(!alTruthy(ext)) &&
			(!alTruthy(unary)) &&
			(n == m) &&
			(!(n == 31)) &&
			(alEqual(fam, "sub") || alEqual(fam, "eor")))
		r := func() any { if alTruthy(same) { return xctConst(0) }; return xcaAlu2(fam, a, b) }()
		st1 := func() any { if (alTruthy(ext) && (d == 31)) { return xcbSet(st, 31, r) }; return xcaWz(st, d, r, xcbFresh(idx)) }()
		if alEq(op, alSym("subs-r")) {
			va0 := func() any { if ((n == 31) || (d == n)) { return nil }; return xcbVn(st, n) }()
			needVn := ((!(n == 31)) && (!(d == n)) && (va0 == nil))
			va := func() any { if alTruthy(needVn) { return alCat("n", alStr(idx)) }; return va0 }()
			st2 := func() any { if alTruthy(needVn) { return xcbSetVn(st1, n, a, va) }; return st1 }()
			return c, xcbSetFlagsXk(
				st2,
				alOr(xctS(a), func() any { return xctS(b) }),
				xcbCmpSrc(a, b, same),
				func() any { if (va == nil) { return nil }; return alCons(va, xcbBnd(b)) }(),
				xcbSmallK(b),
			), 0, nil
		} else if alEq(op, alSym("adds-r")) {
			return c, xcbSetFlags(st1, alOr(xctS(a), func() any { return xctS(b) }), xcbArithSrc(r)), 0, nil
		} else {
			return c, st1, 0, nil
		}
	}
}

// Immediate add/sub (rn and rd 31 = sp; the flag-setting forms write xzr), with exact stack-offset tracking
// and strict AArch64 0..4095 imm12 and 0..31 register validation before scaling or negation.
func xcaStepAddi(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	s := alStr(op)
	d := nth(1, ins)
	rn := nth(2, ins)
	imm := nth(3, ins)
	if (!((xavListLen(ins) == 4) &&
		alTruthy(xcaRegOkP(d)) &&
		alTruthy(xcaRegOkP(rn)) &&
		alTruthy(xcaImmOkP(imm, 0, 4095)))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid register or imm12 out of AArch64 0..4095 range in ", s, " (fail closed)"),
		), st, 3, nil
	} else {
		fl := (alEq(op, alSym("adds-i")) ||
			alEq(op, alSym("adds-i12")) ||
			alEq(op, alSym("subs-i")) ||
			alEq(op, alSym("subs-i12")))
		subP := xavStrStartsWithP(s, "sub")
		k0 := func() any { if alTruthy(xavStrEndsWithP(s, "12")) { return alWrap((imm * 4096)) }; return imm }()
		k := func() any { if alTruthy(subP) { return alWrap((0 - k0)) }; return k0 }()
		a := xcbReg(st, rn)
		b := xctConst(k0)
		iv := alGet(c, "iv")
		nx := func() any { if (alWrap((idx + 1)) < alLen(iv)) { return alAt(iv, alWrap((idx + 1))) }; return nil }()
		deferAl := alAnd(
			xavStrEndsWithP(s, "12"),
			func() any {
				return alAnd(
					pairp(nx),
					func() any {
						return alAnd(
							(xavListLen(nx) == 4),
							func() any {
								return alAnd(
									alOr(
										alAnd(subP, func() any { return alEq(alHead(nx), alSym("sub-i")) }),
										func() any {
											return ((!alTruthy(subP)) && alEq(alHead(nx), alSym("add-i")))
										},
									),
									func() any {
										return (alEqual(nth(1, nx), d) && alEqual(nth(2, nx), d))
									},
								)
							},
						)
					},
				)
			},
		)
		c2, alv := func() any { if (alTruthy(fl) || (d == 31) || alTruthy(deferAl)) { return alValues(c, nil) }; return xcbTryAllocaMat(c, a, k) }()
		if (!(alv == nil)) {
			return c2, xcbSetVn(st, d, alv, xcbFresh(idx)), 0, nil
		} else {
			r := xcbSoImm(xctAddsub(a, b, subP), a, k)
			if ((!alTruthy(fl)) && (d == 31) && (!(xctSo(a) == nil)) && (xctSo(r) == nil)) {
				return xctViol(c, alCat(xcbWhere(c, idx), ": sp arithmetic offset overflow (fail closed)")), st, 3, nil
			} else {
				st1 := func() any {
					if alTruthy(fl) {
						return xcaWz(st, d, r, xcbFresh(idx))
					} else if (d == 31) {
						return xcbSet(st, 31, r)
					} else {
						return xcbOffVn(
							xcbSetVn(st, d, r, xcbFresh(idx)),
							func() any { if (rn == 31) { return nil }; return xcbVn(st, rn) }(),
							k,
							idx,
						)
					}
				}()
				if alTruthy(fl) {
					va0 := func() any { if ((rn == 31) || (d == rn)) { return nil }; return xcbVn(st, rn) }()
					needVn := alAnd(subP, func() any { return ((!(rn == 31)) && (!(d == rn)) && (va0 == nil)) })
					va := func() any { if alTruthy(needVn) { return alCat("n", alStr(idx)) }; return va0 }()
					st2 := func() any { if alTruthy(needVn) { return xcbSetVn(st1, rn, a, va) }; return st1 }()
					return c, xcbSetFlagsXk(
						st2,
						xctS(a),
						func() any { if alTruthy(subP) { return xcbCmpSrc(a, b, nil) }; return xcbArithSrc(r) }(),
						func() any { if (alTruthy(subP) && (!(va == nil))) { return alCons(va, xcbBnd(b)) }; return nil }(),
						func() any { if alTruthy(subP) { return xcbSmallK(b) }; return nil }(),
					), 0, nil
				} else {
					return c, st1, 0, nil
				}
			}
		}
	}
}

// Logical immediates (and/orr/eor with N = 1 or the replicated N = 0 forms). Rd = 31 encodes sp here, so such a
// write replaces the stack pointer with an untracked value (fail closed on later stack accesses).
func xcaStepBm(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	s := alStr(op)
	d := nth(1, ins)
	rn := nth(2, ins)
	immr := nth(3, ins)
	imms := nth(4, ins)
	if (!((xavListLen(ins) == 5) &&
		alTruthy(xcaRegOkP(d)) &&
		alTruthy(xcaRegOkP(rn)) &&
		alTruthy(xcaImmOkP(immr, 0, 63)) &&
		alTruthy(xcaImmOkP(imms, 0, 63)))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 logical bitmask operand in ", s, " (fail closed)"),
		), st, 3, nil
	} else {
		n := func() any { if alTruthy(xavStrEndsWithP(s, "0")) { return 0 }; return 1 }()
		mask := xcaBmAv(n, immr, imms)
		a := xcaRz(st, rn)
		r := func() any {
			if alTruthy(xavStrStartsWithP(s, "and")) {
				return xctAnd(a, mask)
			} else if alTruthy(xavStrStartsWithP(s, "orr")) {
				return xctOr(a, mask)
			} else {
				return xctXor(a, mask)
			}
		}()
		return c, func() any { if (d == 31) { return xcbSet(st, 31, xctWithRs(r, xctRs(r), nil)) }; return xcbSetVn(st, d, r, xcbFresh(idx)) }(), 0, nil
	}
}

// ubfm/sbfm: lsr/asr/lsl aliases are exact shifts (with the block-local (asr (lsl x 3) 3) == x identity and
// non-wrapping public pure-scalar source VN minting for lsl #3 UB back-propagation), ubfx and ubfiz are masks plus
// shifts, sign extensions keep their low known bits, and other bitfields are plain data flow.
func xcaStepBfm(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	sg := alEq(alHead(ins), alSym("sbfm"))
	d := nth(1, ins)
	s := nth(2, ins)
	immr := nth(3, ins)
	imms := nth(4, ins)
	if (!((xavListLen(ins) == 5) &&
		alTruthy(xcaRegOkP(d)) &&
		alTruthy(xcaRegOkP(s)) &&
		alTruthy(xcaImmOkP(immr, 0, 63)) &&
		alTruthy(xcaImmOkP(imms, 0, 63)))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 bitfield operand in ", alStr(alHead(ins)), " (fail closed)"),
		), st, 3, nil
	} else {
		a := xcaRz(st, s)
		vn0 := func() any { if (s == 31) { return nil }; return xcbVn(st, s) }()
		lslK := func() any { if ((!alTruthy(sg)) && (imms < 63) && (alWrap((imms + 1)) == immr)) { return alWrap((64 - immr)) }; return -1 }()
		mint := alAnd(
			(lslK == 3),
			func() any {
				return alAnd(
					(vn0 == nil),
					func() any {
						return alAnd(
							(!(s == 31)),
							func() any {
								return alAnd(
									(!(d == 31)),
									func() any {
										return alAnd(
											(!(d == s)),
											func() any {
												return alAnd(
													xctNn(a),
													func() any {
														return alAnd(
															xctFx(a),
															func() any {
																return alAnd((!alTruthy(xctS(a))), func() any { return xctScalarP(a) })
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
		vn := func() any { if alTruthy(mint) { return alCat("s", alStr(idx)) }; return vn0 }()
		st0 := func() any { if alTruthy(mint) { return xcbSetVn(st, s, a, vn) }; return st }()
		orig := func() any { if (alTruthy(sg) && (imms == 63) && (immr == 3) && (!(vn == nil))) { return alGet(alAt(st0, 3), alCat("h", alStr(vn))) }; return nil }()
		nvn := func() any { if (orig == nil) { return xcbFresh(idx) }; return orig }()
		r := func() any {
			if ((imms == 63) && alTruthy(sg)) {
				return xctShrK(a, immr, true)
			} else if (imms == 63) {
				return xcaShiftAv(a, "lsr", immr)
			} else if (lslK >= 0) {
				return xctShlK(a, lslK)
			} else if alTruthy(sg) {
				return xcaSext(a, immr, imms)
			} else if (imms >= immr) {
				return xcaUbfx(xcaShiftAv(a, "lsr", immr), alWrap((alWrap((imms - immr)) + 1)))
			} else {
				return xctShlK(xcaUbfx(a, alWrap((imms + 1))), alWrap((64 - immr)))
			}
		}()
		st1 := xcaWz(st0, d, r, nvn)
		return c, func() any { if ((lslK == 3) && alTruthy(xctFx(a)) && (!(vn == nil)) && (!(d == 31))) { return xcbSetSh3(st1, nvn, vn) }; return st1 }(), 0, nil
	}
}

// Keep the low w bits of a (ubfx / uxtb / uxth / uxtw): non-negative, and a fixnum when w <= 60; a stack address
// loses its offset (xct-mem-rs).
func xcaUbfx(a any, w int64) any {
	r := func() any {
		if (w <= 16) {
			return xctAnd(a, xctConst(alWrap((alWrap(alShl(1, w)) - 1))))
		} else {
			return xctMk(xctS(a), xctKz(a), xctKo(a), nil, (w <= 60), xctMemRs(a), nil)
		}
	}()
	return xctWithNn(r)
}

// Signed bitfield extract: sxtb/sxth/sxtw (immr = 0) keep the low imms+1 known bits; the result of a field no wider
// than 61 bits is a fixnum (a signed 61-bit field spans exactly the fixnum range).
func xcaSext(a any, immr int64, imms int64) any {
	w := alWrap((alWrap((imms - immr)) + 1))
	fx_2 := ((imms >= immr) && (w <= 61))
	if (immr == 0) {
		m := func() any { if (w >= 16) { return 65535 }; return alWrap((alWrap(alShl(1, w)) - 1)) }()
		return xcaKeepRs(xctMk(xctS(a), (xctKz(a) & m), (xctKo(a) & m), nil, fx_2, nil, nil), a)
	} else {
		return xcaKeepRs(xctMk(xctS(a), 0, 0, nil, fx_2, nil, nil), a)
	}
}

// Constant rotates (ror-i32 zero-extends), bit reversal, byte reversal and count-leading-zeros: data flow.
func xcaStepBits(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	d := nth(1, ins)
	s := nth(2, ins)
	rot := (alEq(op, alSym("ror-i32")) || alEq(op, alSym("ror-i64")))
	lim := func() any { if alEq(op, alSym("ror-i32")) { return 31 }; return 63 }()
	if (!(alTruthy(xcaRegOkP(d)) &&
		alTruthy(xcaRegOkP(s)) &&
		alTruthy(func() any { if alTruthy(rot) { return alAnd((xavListLen(ins) == 4), func() any { return xcaImmOkP(nth(3, ins), 0, lim) }) }; return (xavListLen(ins) == 3) }()))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 register or rotate operand in ", alStr(op), " (fail closed)"),
		), st, 3, nil
	} else {
		a := xcaRz(st, s)
		r := func() any {
			if alEq(op, alSym("clz")) {
				return xctMk(xctS(a), 65408, 0, true, true, nil, nil)
			} else if (alEq(op, alSym("ror-i32")) || alEq(op, alSym("rev32"))) {
				return xctZext(xctData([]any{a}), 32)
			} else {
				return xctData([]any{a})
			}
		}()
		return c, xcaWz(st, d, r, xcbFresh(idx)), 0, nil
	}
}

// Record block-local fixnum*k (0..8) multiply tag so smulh+mul+cmp-r-asr63 proves no signed 64-bit overflow.
func xcaMulFixTag(st any, rn int64, a any, rm int64, b any) any {
	vn := func() any { if (rn == 31) { return nil }; return xcbVn(st, rn) }()
	vm := func() any { if (rm == 31) { return nil }; return xcbVn(st, rm) }()
	if ((!(vn == nil)) && alTruthy(xctFixMulNoOvfP(a, b))) {
		return []any{vn, xctKo(b)}
	} else if ((!(vm == nil)) && alTruthy(xctFixMulNoOvfP(b, a))) {
		return []any{vm, xctKo(a)}
	} else {
		return nil
	}
}

// Multiply, multiply-add/sub, high multiplies (constant time on AArch64), divisions (a sink on secrets), variable
// shifts and rotates (a secret count is a sink, matching the x86-64 cl rule) and CRC32C (data flow).
func xcaStepMul(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	d := nth(1, ins)
	rn := nth(2, ins)
	rm := nth(3, ins)
	m4 := (alEq(op, alSym("madd")) || alEq(op, alSym("msub")))
	if (!(alTruthy(xcaRegOkP(d)) &&
		alTruthy(xcaRegOkP(rn)) &&
		alTruthy(xcaRegOkP(rm)) &&
		alTruthy(func() any { if alTruthy(m4) { return alAnd((xavListLen(ins) == 5), func() any { return xcaRegOkP(nth(4, ins)) }) }; return (xavListLen(ins) == 4) }()))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 register operand in ", alStr(op), " (fail closed)"),
		), st, 3, nil
	} else {
		a := xcaRz(st, rn)
		b := xcaRz(st, rm)
		acc := func() any { if alTruthy(m4) { return xcaRz(st, nth(4, ins)) }; return nil }()
		div := (alEq(op, alSym("sdiv")) || alEq(op, alSym("udiv")) || alEq(op, alSym("udiv32")))
		vsh := (alEq(op, alSym("lslv")) ||
			alEq(op, alSym("lsrv")) ||
			alEq(op, alSym("asrv")) ||
			alEq(op, alSym("rorv")) ||
			alEq(op, alSym("rorv32")))
		c1 := func() any {
			if (alTruthy(div) && (alTruthy(xctS(a)) || alTruthy(xctS(b)))) {
				return xctViol(c, alCat(xcbWhere(c, idx), ": secret operand to variable-latency ", alStr(op)))
			} else if (alTruthy(vsh) && alTruthy(xctS(b))) {
				return xctViol(c, alCat(xcbWhere(c, idx), ": secret variable shift count in ", alStr(op)))
			} else {
				return c
			}
		}()
		ftag := func() any { if (alEq(op, alSym("mul")) || alEq(op, alSym("smulh"))) { return xcaMulFixTag(st, rn, a, rm, b) }; return nil }()
		r := func() any {
			if alEq(op, alSym("mul")) {
				if (alTruthy(xctKnownP(b)) && (xctKo(b) == 8)) {
					return xctShlK(a, 3)
				} else if (alTruthy(xctKnownP(a)) && (xctKo(a) == 8)) {
					return xctShlK(b, 3)
				} else {
					return xctMul(a, b)
				}
			} else if alEq(op, alSym("madd")) {
				return xctAddsub(acc, xctMul(a, b), nil)
			} else if alEq(op, alSym("msub")) {
				return xctAddsub(acc, xctMul(a, b), true)
			} else if (alTruthy(vsh) && alTruthy(xctKnownP(b))) {
				return xcaVshiftK(
					op,
					a,
					(xctKo(b) & func() any { if alEq(op, alSym("rorv32")) { return 31 }; return 63 }()),
				)
			} else if (alEq(op, alSym("asrv")) && alTruthy(xctFx(a))) {
				return alPut(xctData([]any{a, b}), 4, true)
			} else if (alEq(op, alSym("udiv32")) ||
				alEq(op, alSym("rorv32")) ||
				alTruthy(xavStrStartsWithP(alStr(op), "crc32c"))) {
				return xctZext(xctData([]any{a, b}), 32)
			} else {
				return xctData([]any{a, b})
			}
		}()
		nvn := xcbFresh(idx)
		st1 := xcaWz(st, d, r, nvn)
		st2 := func() any {
			if ((!(ftag == nil)) && (!(d == 31))) {
				return []any{
					alAt(st1, 0),
					alAt(st1, 1),
					alAt(st1, 2),
					alPut(alAt(st1, 3), alCat(func() any { if alEq(op, alSym("smulh")) { return "mh" }; return "ml" }(), alStr(nvn)), ftag),
				}
			} else {
				return st1
			}
		}()
		return c1, st2, 0, nil
	}
}

// A variable shift whose count is a known constant k.
func xcaVshiftK(op any, a any, k int64) any {
	if alEq(op, alSym("lslv")) {
		return xcaShiftAv(a, "lsl", k)
	} else if alEq(op, alSym("lsrv")) {
		return xcaShiftAv(a, "lsr", k)
	} else if alEq(op, alSym("asrv")) {
		return xcaShiftAv(a, "asr", k)
	} else if alEq(op, alSym("rorv32")) {
		return xctZext(xctData([]any{a}), 32)
	} else {
		return xctData([]any{a})
	}
}

// Register moves: mov-rr with operand 31 moves to or from sp; pure public scalar copies mint a block-local VN if absent.
func xcaStepMov(c XaiCfgMap, st any, ins any, idx int64) any {
	d := nth(1, ins)
	s := nth(2, ins)
	if (!((xavListLen(ins) == 3) && alTruthy(xcaRegOkP(d)) && alTruthy(xcaRegOkP(s)))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 register operand in mov-rr (fail closed)"),
		), st, 3, nil)
	} else if (d == 31) {
		return alValues(c, xcbSet(st, 31, xcbReg(st, s)), 0, nil)
	} else if ((s == 27) && alTruthy(xctHpRegP(xcbReg(st, 27)))) {
		c2, st2 := xcbHpCopy(c, st, d, 27, idx)
		return alValues(c2, st2, 0, nil)
	} else {
		v := xcbReg(st, s)
		vn0 := xcbVn(st, s)
		mint := alAnd(
			(vn0 == nil),
			func() any {
				return alAnd(
					(!(d == s)),
					func() any {
						return alAnd(
							(!(s == 31)),
							func() any {
								return alAnd(
									(!alTruthy(xctHpRegP(v))),
									func() any {
										return alAnd((!alTruthy(xctS(v))), func() any { return xctScalarP(v) })
									},
								)
							},
						)
					},
				)
			},
		)
		vn := func() any { if alTruthy(mint) { return xcbFresh(idx) }; return vn0 }()
		st0 := func() any { if alTruthy(mint) { return xcbSetVn(st, s, v, vn) }; return st }()
		return alValues(c, xcbSetVn(st0, d, v, vn), 0, nil)
	}
}

// Validate AArch64 cmp/cmn/tst/ccmp operand registers and encodable immediate ranges; returns nil or diagnostic suffix.
func xcaCmpOpErr(op any, ins []any) *string {
	al := xavListLen(ins)
	n := nth(1, ins)
	kind := xcaShKind(op)
	if (!alTruthy(xcaRegOkP(n))) {
		return "invalid AArch64 register in compare (fail closed)"
	} else if (alEq(op, alSym("cmp-i")) ||
		alEq(op, alSym("cmp-i12")) ||
		alEq(op, alSym("cmn-i")) ||
		alEq(op, alSym("cmn-i12"))) {
		if ((al == 3) && alTruthy(xcaImmOkP(nth(2, ins), 0, 4095))) {
			return nil
		} else {
			return "compare immediate out of AArch64 0..4095 range (fail closed)"
		}
	} else if alEq(op, alSym("ccmp-i")) {
		if ((al == 5) &&
			alTruthy(xcaImmOkP(nth(2, ins), 0, 31)) &&
			alTruthy(xcaImmOkP(nth(3, ins), 0, 15)) &&
			stringp(nth(4, ins))) {
			return nil
		} else {
			return "invalid AArch64 ccmp-i operand (fail closed)"
		}
	} else if (alEq(op, alSym("tst-bm")) || alEq(op, alSym("tst-bm0"))) {
		if ((al == 4) &&
			alTruthy(xcaImmOkP(nth(2, ins), 0, 63)) &&
			alTruthy(xcaImmOkP(nth(3, ins), 0, 63))) {
			return nil
		} else {
			return "invalid AArch64 tst-bm operand (fail closed)"
		}
	} else if (!(kind == nil)) {
		if ((al == 4) && alTruthy(xcaRegOkP(nth(2, ins))) && alTruthy(xcaImmOkP(nth(3, ins), 0, 63))) {
			return nil
		} else {
			return "invalid AArch64 shifted compare operand (fail closed)"
		}
	} else if (!((al == 3) && alTruthy(xcaRegOkP(nth(2, ins))))) {
		return "invalid AArch64 register in compare (fail closed)"
	} else {
		return nil
	}
}

// cmp/cmn/tst (register, shifted, immediate, sp, bitmask) and ccmp: flags only. The compare (asr (lsl x 3) 3)
// == x of a fixnum range check is decided through the block-local identity map.
func xcaStepCmp(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	cerr := xcaCmpOpErr(op, ins)
	if (!(cerr == nil)) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": ", cerr)), st, 3, nil
	} else {
		s := alStr(op)
		immP := (alEq(op, alSym("cmp-i")) ||
			alEq(op, alSym("cmp-i12")) ||
			alEq(op, alSym("cmn-i")) ||
			alEq(op, alSym("cmn-i12")) ||
			alEq(op, alSym("ccmp-i")))
		bmP := (alEq(op, alSym("tst-bm")) || alEq(op, alSym("tst-bm0")))
		n := nth(1, ins)
		spN := alAnd(
			alOr(immP, func() any { return alEq(op, alSym("cmp-sp")) }),
			func() any {
				return (!(alEq(op, alSym("ccmp-i"))))
			},
		)
		a := func() any { if alTruthy(spN) { return xcbReg(st, n) }; return xcaRz(st, n) }()
		kind := func() any {
			if alEq(op, alSym("cmp-r-asr63")) {
				return "asr"
			} else {
				return xcaShKind(op)
			}
		}()
		k := func() any {
			if alEq(op, alSym("cmp-r-asr63")) {
				return 63
			} else if (kind == nil) {
				return 0
			} else {
				return nth(3, ins)
			}
		}()
		b := func() any {
			if alTruthy(xavStrEndsWithP(s, "12")) {
				return xctConst(alWrap((nth(2, ins) * 4096)))
			} else if alTruthy(immP) {
				return xctConst(nth(2, ins))
			} else if alTruthy(bmP) {
				return xcaBmAv(
					func() any { if alEq(op, alSym("tst-bm0")) { return 0 }; return 1 }(),
					nth(2, ins),
					nth(3, ins),
				)
			} else {
				return xcaShiftAv(
					xcaRz(st, nth(2, ins)),
					func() any { if (kind == nil) { return "lsl" }; return kind }(),
					k,
				)
			}
		}()
		va := func() any { if ((n == 31) && (!alTruthy(spN))) { return nil }; return xcbVn(st, n) }()
		vm := func() any { if (alTruthy(immP) || alTruthy(bmP) || (nth(2, ins) == 31)) { return nil }; return xcbVn(st, nth(2, ins)) }()
		sh3 := (alEqual(kind, "asr") &&
			(k == 3) &&
			(!(vm == nil)) &&
			(!(va == nil)) &&
			alEqual(alGet(alAt(st, 3), alCat("h", alStr(vm))), va))
		mh := func() any { if (alEq(op, alSym("cmp-r-asr63")) && (!(va == nil))) { return alGet(alAt(st, 3), alCat("mh", alStr(va))) }; return nil }()
		ml := func() any { if (alEq(op, alSym("cmp-r-asr63")) && (!(vm == nil))) { return alGet(alAt(st, 3), alCat("ml", alStr(vm))) }; return nil }()
		movf := ((!(mh == nil)) && alEqual(mh, ml))
		same := alOr(
			sh3,
			func() any {
				return alOr(
					movf,
					func() any {
						return (((!alTruthy(immP)) && (!alTruthy(bmP)) && (kind == nil) && (n == nth(2, ins)) && (!(n == 31))) ||
							((kind == nil) && (!(va == nil)) && alEqual(va, vm)))
					},
				)
			},
		)
		fs := alOr(xctS(a), func() any { return xctS(b) })
		if alEq(op, alSym("ccmp-i")) {
			return xcaStepCcmp(c, st, ins, a, b, same, fs)
		} else if (alEq(op, alSym("cmn-i")) || alEq(op, alSym("cmn-i12"))) {
			return c, xcbSetFlags(st, fs, xcbArithSrc(xctAddsub(a, b, nil))), 0, nil
		} else if alTruthy(xavStrStartsWithP(s, "tst")) {
			return c, xcbSetFlags(
				st,
				fs,
				xcaLogicSrc(func() any { if alTruthy(same) { return a }; return xctAnd(a, b) }()),
			), 0, nil
		} else {
			needVn := ((va == nil) && (!(n == 31)))
			va1 := func() any { if alTruthy(needVn) { return xcbFresh(idx) }; return va }()
			st1 := func() any { if alTruthy(needVn) { return xcbSetVn(st, n, a, va1) }; return st }()
			return c, xcbSetFlagsXk(
				st1,
				fs,
				xcbCmpSrc(a, b, same),
				func() any { if (va1 == nil) { return nil }; return alCons(va1, xcbBnd(b)) }(),
				xcbSmallK(b),
			), 0, nil
		}
	}
}

// ccmp-i rn #imm #nzcv cond: when cond is decided on the current flags the result is either the compare of rn with
// imm or the constant NZCV nibble (both carry only their own taint); an undecided cond joins both and the flags taint.
func xcaStepCcmp(c XaiCfgMap, st any, ins any, a any, b any, same bool, fs bool) any {
	fl := xcbFlags(st)
	dec := xcaDecide(nth(4, ins), alAt(fl, 1))
	if (dec == 1) {
		return alValues(c, xcbSetFlags(st, fs, xcbCmpSrc(a, b, same)), 0, nil)
	} else if (dec == 0) {
		return alValues(c, xcbSetFlags(st, nil, []any{"nzcv", nth(3, ins)}), 0, nil)
	} else {
		return alValues(c, xcbSetFlags(st, alOr(fs, func() any { return alAt(fl, 0) }), nil), 0, nil)
	}
}

// Decision of AArch64 condition cc on the constant flags nibble nz (N = 8, Z = 4, C = 2, V = 1): 1, 0, or -1 when
// cc is not a condition name.
func xcaNzcvDecide(cc string, nz int64) int64 {
	n := ((nz & 8) == 8)
	z := ((nz & 4) == 4)
	cf := ((nz & 2) == 2)
	v := ((nz & 1) == 1)
	r := func() any {
		if alEqual(cc, "eq") {
			return z
		} else if alEqual(cc, "ne") {
			return (!alTruthy(z))
		} else if (alEqual(cc, "cs") || alEqual(cc, "hs")) {
			return cf
		} else if (alEqual(cc, "cc") || alEqual(cc, "lo")) {
			return (!alTruthy(cf))
		} else if alEqual(cc, "mi") {
			return n
		} else if alEqual(cc, "pl") {
			return (!alTruthy(n))
		} else if alEqual(cc, "vs") {
			return v
		} else if alEqual(cc, "vc") {
			return (!alTruthy(v))
		} else if alEqual(cc, "hi") {
			return alAnd(cf, func() any { return (!alTruthy(z)) })
		} else if alEqual(cc, "ls") {
			return alOr((!alTruthy(cf)), func() any { return z })
		} else if alEqual(cc, "ge") {
			return alEq(n, v)
		} else if alEqual(cc, "lt") {
			return (!(alEq(n, v)))
		} else if alEqual(cc, "gt") {
			return ((!alTruthy(z)) && alEq(n, v))
		} else if alEqual(cc, "le") {
			return alOr(z, func() any { return (!(alEq(n, v))) })
		} else if (alEqual(cc, "al") || alEqual(cc, "nv")) {
			return true
		} else {
			return alSym("unk")
		}
	}()
	if alEq(r, alSym("unk")) {
		return -1
	} else if alTruthy(r) {
		return 1
	} else {
		return 0
	}
}

// csel/csinc/csinv/csneg and cset: constant-time selects whose result joins both arms and the flags taint.
func xcaStepCsel(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	d := nth(1, ins)
	csetP := alEq(op, alSym("cset"))
	cc := func() any { if alTruthy(csetP) { return nth(2, ins) }; return nth(4, ins) }()
	ok := alAnd(
		xcaRegOkP(d),
		func() any {
			return alAnd(
				stringp(cc),
				func() any {
					return func() any {
						if alTruthy(csetP) {
							return (xavListLen(ins) == 3)
						} else {
							return alAnd(
								(xavListLen(ins) == 5),
								func() any {
									return alAnd(xcaRegOkP(nth(2, ins)), func() any { return xcaRegOkP(nth(3, ins)) })
								},
							)
						}
					}()
				},
			)
		},
	)
	if (!alTruthy(ok)) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 select operand in ", alStr(op), " (fail closed)"),
		), st, 3, nil
	} else {
		fl := xcbFlags(st)
		fs := alAt(fl, 0)
		dec := xcaDecide(cc, alAt(fl, 1))
		a := func() any { if alTruthy(csetP) { return xctConst(1) }; return xcaRz(st, nth(2, ins)) }()
		m := func() any { if alTruthy(csetP) { return xctConst(0) }; return xcaRz(st, nth(3, ins)) }()
		b := func() any {
			if alEq(op, alSym("csinc")) {
				return xctAddsub(m, xctConst(1), nil)
			} else if alEq(op, alSym("csinv")) {
				return xctNot(m)
			} else if alEq(op, alSym("csneg")) {
				return xctAddsub(xctConst(0), m, true)
			} else {
				return m
			}
		}()
		r := func() any {
			if (dec == 1) {
				return a
			} else if (dec == 0) {
				return b
			} else if alTruthy(csetP) {
				return xctMk(fs, 65534, 0, true, true, nil, nil)
			} else {
				j := xctJoin(a, b)
				return xctWithS(j, alOr(xctS(j), func() any { return fs }))
			}
		}()
		return c, xcaWz(st, d, r, xcbFresh(idx)), 0, nil
	}
}

// Access shape of a single-register load/store mnemonic: (list width signed-p vector-p) or nil.
func xcaMemShape(op any) any {
	s := alStr(op)
	if (alTruthy(xavStrEndsWithP(s, "sw-x")) || alTruthy(xavStrEndsWithP(s, "sw-rx"))) {
		return []any{4, true, nil}
	} else if (alTruthy(xavStrEndsWithP(s, "sh-x")) || alTruthy(xavStrEndsWithP(s, "sh-rx"))) {
		return []any{2, true, nil}
	} else if (alTruthy(xavStrEndsWithP(s, "sb-x")) || alTruthy(xavStrEndsWithP(s, "sb-rx"))) {
		return []any{1, true, nil}
	} else if (alTruthy(xavStrEndsWithP(s, "-x")) || alTruthy(xavStrEndsWithP(s, "-rx"))) {
		return []any{8, nil, nil}
	} else if (alTruthy(xavStrEndsWithP(s, "-w")) || alTruthy(xavStrEndsWithP(s, "-rw"))) {
		return []any{4, nil, nil}
	} else if (alTruthy(xavStrEndsWithP(s, "-h")) || alTruthy(xavStrEndsWithP(s, "-rh"))) {
		return []any{2, nil, nil}
	} else if (alTruthy(xavStrEndsWithP(s, "-b")) || alTruthy(xavStrEndsWithP(s, "-rb"))) {
		return []any{1, nil, nil}
	} else if (alTruthy(xavStrEndsWithP(s, "-d")) || alTruthy(xavStrEndsWithP(s, "-rd"))) {
		return []any{8, nil, true}
	} else if (alTruthy(xavStrEndsWithP(s, "-s")) || alTruthy(xavStrEndsWithP(s, "-rs"))) {
		return []any{4, nil, true}
	} else if (alTruthy(xavStrEndsWithP(s, "-q")) || alTruthy(xavStrEndsWithP(s, "-rq"))) {
		return []any{16, nil, true}
	} else {
		return nil
	}
}

// Register key of transfer register rt for a GPR (31 = xzr) or vector access.
func xcaRtKey(rt int64, vecP bool) int64 {
	if alTruthy(vecP) {
		return xcaV(rt)
	} else {
		return rt
	}
}

// Value stored from transfer register rt.
func xcaStVal(st any, rt int64, vecP bool) any {
	if alTruthy(vecP) {
		return xcbReg(st, xcaV(rt))
	} else {
		return xcaRz(st, rt)
	}
}

// Load w bytes into key dst from [b + ix*sc + disp] (ix -1 = none) as dynamic value number vn, routing x28-relative
// accesses to the TCB map.
func xcaLd(c XaiCfgMap, st any, idx int64, dst int64, b int64, ix int64, sc int64, disp int64, w int64, signedP bool, vn string) any {
	tco := func() any { if (ix < 0) { return xcaTcOff(xcbReg(st, b), disp) }; return nil }()
	if (!(tco == nil)) {
		c1, v := xcbTcLoadW(c, st, tco, w, signedP, xcbWhere(c, idx))
		return alValues(xcbAddrCheck(c1, st, b, ix, idx), func() any { if (dst == 31) { return st }; return xcbSetVn(st, dst, v, vn) }(), 0, nil)
	} else {
		c2, av := xcbLoadSc(c, st, b, ix, sc, disp, w, signedP, idx)
		return alValues(c2, func() any {
			if (dst == 31) {
				return st
			} else if (dst < 31) {
				return xcbBindStackLdVn(c2, st, dst, b, ix, disp, w, av, vn)
			} else {
				return xcbSetVn(st, dst, av, vn)
			}
		}(), 0, nil)
	}
}

// An exact TCB slot value joined with the taint the "tcb" region record collected from stores through TCB pointers
// (read raw here: xct-rg-get reads the region as fully secret) and with sticky "unkst" for unattributed secret
// stores, so the "gs" map and region store never disagree or launder an unattributed secret store through TCB.
func xcaTcRegionJoin(c XaiCfgMap, v any) any {
	r := alGet(alGet(c, "store"), "tcb")
	if (alTruthy(alGet(c, "unkst")) ||
		((!(r == nil)) && (!(alOr(alAt(r, 0), func() any { return alAt(r, 1) }) == nil)))) {
		return xctJoin(v, xctMk(true, 0, 0, nil, nil, nil, nil))
	} else {
		return v
	}
}

// True when base value b may point into the thread control block.
func xcaTcP(b any) bool {
	rs := xctRs(b)
	return ((!(rs == nil)) && alHas(rs, "tcb"))
}

// Store w bytes of v to [b + ix*sc + disp]. Any store through a pointer that may reach the thread control block
// (exact, indexed via either base or index reg, computed or joined) passes the TCB sink check (xcb-tc-store-check: a
// secret value is a sink unless it is an exact 8-byte write of a tagged fixnum or of a public pointer into a GC-scanned
// value slot, whose region taint the slot carries back to its reader as a GC frame slot would; a stack address only
// as the multi-value marker; never over the self-pointer word); exact offsets update "gs" and the path-tracked slots,
// and any other offset may land anywhere, so xcb-store treats it as an unattributed store.
func xcaSt(c XaiCfgMap, st any, idx int64, b int64, ix int64, sc int64, disp int64, w int64, v any) any {
	base := xcbReg(st, b)
	tco := func() any { if (ix < 0) { return xcaTcOff(base, disp) }; return nil }()
	tcP := alOr(
		xcaTcP(base),
		func() any {
			return alAnd((ix >= 0), func() any { return xcaTcP(xcbReg(st, ix)) })
		},
	)
	c1 := func() any { if alTruthy(tcP) { return xcbTcStoreCheck(c, tco, w, v, xcbWhere(c, idx)) }; return c }()
	if (!(tco == nil)) {
		c2 := xcbAddrCheck(c1, st, b, ix, idx)
		return alValues(xcbTcGsStore(c2, tco, w, v), xcbTcStorePath(st, tco, w, v), 0, nil)
	} else {
		c2, st2 := xcbStoreSc(c1, st, b, ix, sc, disp, w, v, idx)
		return alValues(c2, func() any { if alTruthy(tcP) { return xcbDropTc(st2) }; return st2 }(), 0, nil)
	}
}

// True when single-register AArch64 memory mnemonic string s is a register-offset form (ldr-r* / str-r*).
func xcaRegMemP(s string) bool {
	return (alTruthy(xavStrEndsWithP(s, "-rx")) ||
		alTruthy(xavStrEndsWithP(s, "-rw")) ||
		alTruthy(xavStrEndsWithP(s, "-rh")) ||
		alTruthy(xavStrEndsWithP(s, "-rb")) ||
		alTruthy(xavStrEndsWithP(s, "-rd")) ||
		alTruthy(xavStrEndsWithP(s, "-rs")) ||
		alTruthy(xavStrEndsWithP(s, "-rq")))
}

// Validate AArch64 single-register memory operands (registers 0..31 and encodable offset/shift); nil or diagnostic suffix.
func xcaMemOpErr(s string, w int64, ins []any) *string {
	al := xavListLen(ins)
	rt := nth(1, ins)
	b := nth(2, ins)
	regP := xcaRegMemP(s)
	acq := alOr(xavStrStartsWithP(s, "ldar"), func() any { return xavStrStartsWithP(s, "stlr") })
	unsc := alOr(xavStrStartsWithP(s, "ldur"), func() any { return xavStrStartsWithP(s, "stur") })
	if ((!alTruthy(xcaRegOkP(rt))) || (!alTruthy(xcaRegOkP(b)))) {
		return "invalid AArch64 register in memory operand (fail closed)"
	} else if alTruthy(acq) {
		if (al == 3) {
			return nil
		} else {
			return "malformed AArch64 acquire/release memory operand (fail closed)"
		}
	} else if alTruthy(regP) {
		if ((al == 5) && alTruthy(xcaRegOkP(nth(3, ins))) && alTruthy(xcaImmOkP(nth(4, ins), 0, 1))) {
			return nil
		} else {
			return "invalid AArch64 register-offset memory operand (fail closed)"
		}
	} else if alTruthy(unsc) {
		if ((al == 4) && alTruthy(xcaImmOkP(nth(3, ins), -256, 255))) {
			return nil
		} else {
			return "unscaled memory offset out of AArch64 -256..255 simm9 range (fail closed)"
		}
	} else if (!((al == 4) &&
		alTruthy(xcaImmOkP(nth(3, ins), 0, alWrap((4095 * w)))) &&
		(alMod(nth(3, ins), w) == 0))) {
		return "scaled memory offset out of AArch64 range or unaligned (fail closed)"
	} else {
		return nil
	}
}

// Single-register loads and stores: unscaled (ldur/stur), scaled (ldr/str byte offset), register offset
// (ldr-r*/str-r*, index 31 = xzr, shift 1 scales index by access width w) and acquire/release (ldar/stlr at [rn]).
func xcaStepMem(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	s := alStr(op)
	sh := xcaMemShape(op)
	w := nth(0, sh)
	merr := xcaMemOpErr(s, w, ins)
	if (!(merr == nil)) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": ", merr)), xcbDropSv(st), 3, nil
	} else {
		vecP := nth(2, sh)
		rt := nth(1, ins)
		b := nth(2, ins)
		regP := xcaRegMemP(s)
		acq := alOr(xavStrStartsWithP(s, "ldar"), func() any { return xavStrStartsWithP(s, "stlr") })
		ix := func() any { if (alTruthy(regP) && (!(nth(3, ins) == 31))) { return nth(3, ins) }; return -1 }()
		sc := func() any { if (alTruthy(regP) && (ix >= 0) && (nth(4, ins) == 1)) { return w }; return 1 }()
		disp := func() any {
			if alTruthy(regP) {
				return 0
			} else if alTruthy(acq) {
				return 0
			} else {
				return nth(3, ins)
			}
		}()
		loadP := xavStrStartsWithP(s, "ld")
		if alTruthy(loadP) {
			jtlbl := func() any { if (alEq(op, alSym("ldr-rx")) && (sc == 8) && (ix >= 0) && (!(rt == 31))) { return xcbJtblLoadLbl(c, st, b, ix) }; return nil }()
			c2, st2, ctl, tgt := xcaLd(c, st, idx, xcaRtKey(rt, vecP), b, ix, sc, disp, w, nth(1, sh), xcbFresh(idx))
			return c2, func() any { if (jtlbl == nil) { return st2 }; return xcbMarkJtt(st2, rt, jtlbl) }(), ctl, tgt
		} else {
			return xcaSt(c, st, idx, b, ix, sc, disp, w, xcaStVal(st, rt, vecP))
		}
	}
}

// Register pairs: ldp/stp with signed imm7 (-64..63) scaled by register size, stp-pre / ldp-post with writeback.
func xcaStepPair(c XaiCfgMap, st any, ins any, idx int64) any {
	op := alHead(ins)
	s := alStr(op)
	w := func() any {
		if alTruthy(xavStrStartsWithP(s, "ldp-q")) {
			return 16
		} else if alTruthy(xavStrStartsWithP(s, "stp-q")) {
			return 16
		} else {
			return 8
		}
	}()
	vecP := alOr(xavStrEndsWithP(s, "-d-off"), func() any { return xavStrEndsWithP(s, "-q-off") })
	r1 := nth(1, ins)
	r2 := nth(2, ins)
	b := nth(3, ins)
	imm7 := nth(4, ins)
	ldpP := xavStrStartsWithP(s, "ldp")
	if (!((xavListLen(ins) == 5) &&
		alTruthy(xcaRegOkP(r1)) &&
		alTruthy(xcaRegOkP(r2)) &&
		alTruthy(xcaRegOkP(b)) &&
		alTruthy(xcaImmOkP(imm7, -64, 63)))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid register or imm7 out of AArch64 -64..63 range in ", s, " (fail closed)"),
		), xcbDropSv(st), 3, nil)
	} else if (alTruthy(ldpP) && (r1 == r2)) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": AArch64 ldp destination registers must differ (fail closed)"),
		), st, 3, nil)
	} else if (alEq(op, alSym("ldp-post")) && (!(b == 31)) && ((r1 == b) || (r2 == b))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": AArch64 ldp-post writeback base cannot alias destination (fail closed)"),
		), st, 3, nil)
	} else {
		off := alWrap((imm7 * w))
		if alEq(op, alSym("stp-pre")) {
			bv := xcbReg(st, b)
			nbv := xcbSoImm(xctAddsub(bv, xctConst(off), nil), bv, off)
			if ((!(xctSo(bv) == nil)) && (xctSo(nbv) == nil)) {
				return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": stp-pre stack offset overflow (fail closed)")), xcbDropSv(st), 3, nil)
			} else {
				st1 := xcbSet(st, b, nbv)
				c1, st2, _, _ := xcaSt(c, st1, idx, b, -1, 1, 0, 8, xcaRz(st, r1))
				return xcaSt(c1, st2, idx, b, -1, 1, 8, 8, xcaRz(st, r2))
			}
		} else if alEq(op, alSym("ldp-post")) {
			c1, st1 := xcaLdPair(c, st, idx, r1, r2, b, 0, 8)
			bv := xcbReg(st1, b)
			nbv := xcbSoImm(xctAddsub(bv, xctConst(off), nil), bv, off)
			if ((!(xctSo(bv) == nil)) && (xctSo(nbv) == nil)) {
				return alValues(xctViol(c1, alCat(xcbWhere(c, idx), ": ldp-post stack offset overflow (fail closed)")), xcbDropSv(st1), 3, nil)
			} else {
				return alValues(c1, xcbSet(st1, b, nbv), 0, nil)
			}
		} else if alTruthy(xavStrStartsWithP(s, "stp")) {
			c1, st1, _, _ := xcaSt(c, st, idx, b, -1, 1, off, w, xcaStVal(st, r1, vecP))
			return xcaSt(c1, st1, idx, b, -1, 1, alWrap((off + w)), w, xcaStVal(st, r2, vecP))
		} else {
			c1, st1 := xcaLdPair(c, st, idx, xcaRtKey(r1, vecP), xcaRtKey(r2, vecP), b, off, w)
			return alValues(c1, st1, 0, nil)
		}
	}
}

// Load a register pair from [b + off] and [b + off + w], both addressed through the base value before the pair
// writes it, with distinct value numbers for the two loaded words: (values c st).
func xcaLdPair(c XaiCfgMap, st any, idx int64, k1 int64, k2 int64, b int64, off int64, w int64) (any, any) {
	c1, st1, _, _ := xcaLd(c, st, idx, k1, b, -1, 1, off, w, nil, xcbFresh(idx))
	c2, st2, _, _ := xcaLd(c1, st, idx, k2, b, -1, 1, alWrap((off + w)), w, nil, alCat(xcbFresh(idx), "p"))
	return c2, func() any { if (k1 == 31) { return st2 }; return xcbSetVn(st2, k1, xcbReg(st1, k1), xcbVn(st1, k1)) }()
}

// PC-relative address materialization and literal-pool style global loads/stores.
func xcaStepAdr(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	al := xavListLen(ins)
	r1 := nth(1, ins)
	lbl := nth(2, ins)
	ok := func() any {
		if (alEq(op, alSym("adr-lbl")) || alEq(op, alSym("adr-ldr-x"))) {
			return alAnd(
				(al == 3),
				func() any {
					return alAnd(xcaRegOkP(r1), func() any { return (!(lbl == nil)) })
				},
			)
		} else if alEq(op, alSym("adr-lbl-add")) {
			return alAnd(
				(al == 4),
				func() any {
					return alAnd(
						xcaRegOkP(r1),
						func() any {
							return alAnd((!(lbl == nil)), func() any { return xcaImmOkP(nth(3, ins), 0, 7) })
						},
					)
				},
			)
		} else {
			return alAnd(
				(al == 4),
				func() any {
					return alAnd(
						xcaRegOkP(r1),
						func() any {
							return alAnd(xcaRegOkP(nth(2, ins)), func() any { return (!(nth(3, ins) == nil)) })
						},
					)
				},
			)
		}
	}()
	if (!alTruthy(ok)) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 operand in ", alStr(op), " (fail closed)"),
		), st, 3, nil
	} else {
		codeP := alOr(xavA64LocalLblP(lbl), func() any { return (!stringp(lbl)) })
		p := func() any { if alTruthy(codeP) { return xctPub() }; return xctPtrAv(alCat("g:", alStr(lbl)), "obj") }()
		if alEq(op, alSym("adr-lbl")) {
			st1 := xcaWz(st, r1, p, xcbFresh(idx))
			return c, func() any { if ((!(r1 == 31)) && alTruthy(xcbFnHasJtblP(c, lbl))) { return xcbMarkJtb(st1, r1, lbl) }; return st1 }(), 0, nil
		} else if alEq(op, alSym("adr-lbl-add")) {
			return c, xcaWz(st, r1, xctAddsub(p, xctConst(nth(3, ins)), nil), xcbFresh(idx)), 0, nil
		} else if alEq(op, alSym("adr-ldr-x")) {
			return c, xcaWz(st, r1, xctCellLoadAv(c, lbl), xcbFresh(idx)), 0, nil
		} else {
			lbl3 := nth(3, ins)
			return xctRgWriteLoop(c, []any{alCat("g:", alStr(lbl3))}, nil, xctStoreTaint(c, xcaRz(st, r1)), nil), xcaWz(st, nth(2, ins), xctPtrAv(alCat("g:", alStr(lbl3)), "obj"), nil), 0, nil
		}
	}
}

// Floating-point scalar/vector mnemonics (variable latency on subnormals and division: a sink on secrets).
func xcaFloatOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("scvtf-dx"), alSym("fcvtzs-xd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("v-faddp-d"):
		return true
	default:
		return nil
	}
}

// True when arr is an encodable AArch64 NEON arrangement for opcode op.
func xcaVArrP(op any, arr any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("v-fmls"):
		return (alEq(arr, alSym("s4")) || alEq(arr, alSym("d2")))
	case alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fcmeq"), alSym("v-fcmgt"):
		return (alEq(arr, alSym("s2")) || alEq(arr, alSym("s4")) || alEq(arr, alSym("d2")))
	case alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"):
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s2")) ||
			alEq(arr, alSym("s4")))
	case alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"):
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s4")))
	case alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"):
		return (alEq(arr, alSym("b8")) || alEq(arr, alSym("b16")))
	default:
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s2")) ||
			alEq(arr, alSym("s4")) ||
			alEq(arr, alSym("d2")))
	}
}

// Element bit-width of a NEON arrangement symbol, or 0 if invalid.
func xcaVEbits(arr any) int64 {
	__xar_case_k := arr
	switch __xar_case_k {
	case alSym("b8"), alSym("b16"):
		return 8
	case alSym("h4"), alSym("h8"):
		return 16
	case alSym("s2"), alSym("s4"):
		return 32
	case alSym("d2"):
		return 64
	default:
		return 0
	}
}

// True when idx is a valid lane index for an ebits-bit element in a 128-bit NEON register.
func xcaVLaneP(ebits int64, idx any) bool {
	return xcaImmOkP(
		idx,
		0,
		func() any {
			__xar_case_k := ebits
			switch __xar_case_k {
			case 8:
				return 15
			case 16:
				return 7
			case 32:
				return 3
			case 64:
				return 1
			default:
				return -1
			}
		}(),
	)
}

// Validate exact arity, 0..31 vector/GPR register indices, arrangements, and shift/lane bounds for every FP/SIMD op.
func xcaSimdOpErr(op any, ins []any) *string {
	al := xavListLen(ins)
	a1 := nth(1, ins)
	a2 := nth(2, ins)
	a3 := nth(3, ins)
	a4 := nth(4, ins)
	ok := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("v-movi0"):
			return alAnd((al == 2), func() any { return xcaRegOkP(a1) })
		case alSym("fmov-dd"), alSym("fmov-ss"), alSym("fmov-dx"), alSym("fmov-sx"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("scvtf-dx"), alSym("fcvtzs-xd"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fsqrt-s"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-rev32"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256su0"), alSym("v-saddlp-s4"):
			return alAnd(
				(al == 3),
				func() any {
					return alAnd(xcaRegOkP(a1), func() any { return xcaRegOkP(a2) })
				},
			)
		case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su1"), alSym("v-sdot-s4"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-zip1-d"):
			return alAnd(
				(al == 4),
				func() any {
					return alAnd(
						xcaRegOkP(a1),
						func() any {
							return alAnd(xcaRegOkP(a2), func() any { return xcaRegOkP(a3) })
						},
					)
				},
			)
		case alSym("fmadd-d"), alSym("fmsub-d"), alSym("fmadd-s"), alSym("fmsub-s"):
			return alAnd(
				(al == 5),
				func() any {
					return alAnd(
						xcaRegOkP(a1),
						func() any {
							return alAnd(
								xcaRegOkP(a2),
								func() any {
									return alAnd(xcaRegOkP(a3), func() any { return xcaRegOkP(a4) })
								},
							)
						},
					)
				},
			)
		case alSym("v-eor"):
			return alOr(
				alAnd(
					(al == 4),
					func() any {
						return alAnd(
							xcaRegOkP(a1),
							func() any {
								return alAnd(xcaRegOkP(a2), func() any { return xcaRegOkP(a3) })
							},
						)
					},
				),
				func() any {
					return alAnd(
						(al == 5),
						func() any {
							return alAnd(
								xcaVArrP(op, a1),
								func() any {
									return alAnd(
										xcaRegOkP(a2),
										func() any {
											return alAnd(xcaRegOkP(a3), func() any { return xcaRegOkP(a4) })
										},
									)
								},
							)
						},
					)
				},
			)
		case alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-bsl"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"):
			return alAnd(
				(al == 5),
				func() any {
					return alAnd(
						xcaVArrP(op, a1),
						func() any {
							return alAnd(
								xcaRegOkP(a2),
								func() any {
									return alAnd(xcaRegOkP(a3), func() any { return xcaRegOkP(a4) })
								},
							)
						},
					)
				},
			)
		case alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-gpr"), alSym("v-fsqrt"):
			return alAnd(
				(al == 4),
				func() any {
					return alAnd(
						xcaVArrP(op, a1),
						func() any {
							return alAnd(xcaRegOkP(a2), func() any { return xcaRegOkP(a3) })
						},
					)
				},
			)
		case alSym("v-ushr"), alSym("v-usra"):
			return alAnd(
				(al == 5),
				func() any {
					return alAnd(
						xcaVArrP(op, a1),
						func() any {
							return alAnd(
								xcaRegOkP(a2),
								func() any {
									return alAnd(xcaRegOkP(a3), func() any { return xcaImmOkP(a4, 1, xcaVEbits(a1)) })
								},
							)
						},
					)
				},
			)
		case alSym("v-dup-elt"):
			return alAnd(
				(al == 5),
				func() any {
					return alAnd(
						xcaVArrP(op, a1),
						func() any {
							return alAnd(
								xcaRegOkP(a2),
								func() any {
									return alAnd(xcaRegOkP(a3), func() any { return xcaVLaneP(xcaVEbits(a1), a4) })
								},
							)
						},
					)
				},
			)
		case alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
			eb := func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case alSym("v-umov-b"), alSym("v-smov-b"):
					return 8
				case alSym("v-umov-h"), alSym("v-smov-h"):
					return 16
				case alSym("v-dup-s"), alSym("v-umov-s"), alSym("v-smov-s"):
					return 32
				default:
					return 64
				}
			}()
			return alAnd(
				(al == 4),
				func() any {
					return alAnd(
						xcaRegOkP(a1),
						func() any {
							return alAnd(xcaRegOkP(a2), func() any { return xcaVLaneP(eb, a3) })
						},
					)
				},
			)
		default:
			return nil
		}
	}()
	if alTruthy(ok) {
		return nil
	} else {
		return alCat("invalid AArch64 FP/SIMD operand in ", alStr(op), " (fail closed)")
	}
}

// Source register keys read by an FP/SIMD instruction (destination included when it accumulates or `v-fcvtn2-h`
// inserts into it). v-eor has 5-operand (arr vd vn vm) and 4-operand 16B forms; either reads exactly vn and vm.
func xcaSimdSrcs(ins []any) []any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("v-eor"):
		if (xavListLen(ins) == 4) {
			return []any{xcaV(nth(2, ins)), xcaV(nth(3, ins))}
		} else {
			return []any{xcaV(nth(3, ins)), xcaV(nth(4, ins))}
		}
	case alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fcmeq"), alSym("v-fcmgt"):
		return []any{xcaV(nth(3, ins)), xcaV(nth(4, ins))}
	case alSym("v-mla"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-bsl"):
		return []any{xcaV(nth(2, ins)), xcaV(nth(3, ins)), xcaV(nth(4, ins))}
	case alSym("v-ushr"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-elt"), alSym("v-fsqrt"):
		return []any{xcaV(nth(3, ins))}
	case alSym("v-usra"):
		return []any{xcaV(nth(2, ins)), xcaV(nth(3, ins))}
	case alSym("v-dup-gpr"):
		return []any{nth(3, ins)}
	case alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su1"), alSym("v-sdot-s4"):
		return []any{xcaV(nth(1, ins)), xcaV(nth(2, ins)), xcaV(nth(3, ins))}
	case alSym("v-sha1su1"), alSym("v-sha256su0"), alSym("v-fcvtn2-h"):
		return []any{xcaV(nth(1, ins)), xcaV(nth(2, ins))}
	case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-zip1-d"):
		return []any{xcaV(nth(2, ins)), xcaV(nth(3, ins))}
	case alSym("fmadd-d"), alSym("fmsub-d"), alSym("fmadd-s"), alSym("fmsub-s"):
		return []any{xcaV(nth(2, ins)), xcaV(nth(3, ins)), xcaV(nth(4, ins))}
	case alSym("fcmp-d"), alSym("fcmp-s"):
		return []any{xcaV(nth(1, ins)), xcaV(nth(2, ins))}
	case alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
		return []any{nth(2, ins)}
	case alSym("v-movi0"):
		return nil
	default:
		return []any{xcaV(nth(2, ins))}
	}
}

// Destination key of an FP/SIMD instruction (GPR for fmov-xd/fmov-xs/fcvtzs-xd/umov/smov), or -1 for fcmp.
func xcaSimdDst(ins []any) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("v-eor"):
		return xcaV(nth(func() any { if (xavListLen(ins) == 4) { return 1 }; return 2 }(), ins))
	case alSym("fcmp-d"), alSym("fcmp-s"):
		return -1
	case alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		return nth(1, ins)
	case alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-bsl"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-gpr"), alSym("v-dup-elt"), alSym("v-fdiv"), alSym("v-fsqrt"):
		return xcaV(nth(2, ins))
	default:
		return xcaV(nth(1, ins))
	}
}

// FP/SIMD transfer: integer SIMD and register moves are data flow (xzr reads as zero for fmov from a GPR);
// floating-point arithmetic, compares and conversions on secrets are sinks; fcmp writes the flags.
func xcaStepSimd(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	serr := xcaSimdOpErr(op, ins)
	if (!(serr == nil)) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": ", serr)), st, 3, nil
	} else {
		avs := xavListFold(
			func(acc []any, k int64) []any {
				return alCons(func() any { if (k < 32) { return xcaRz(st, k) }; return xcbReg(st, k) }(), acc)
			},
			nil,
			xcaSimdSrcs(ins),
		)
		r0 := func() any { if (avs == nil) { return xctConst(0) }; return xctData(avs) }()
		r := func() any {
			if (alEq(op, alSym("v-mov")) ||
				alEq(op, alSym("fmov-dd")) ||
				alEq(op, alSym("fmov-dx")) ||
				alEq(op, alSym("fmov-xd"))) {
				if (avs == nil) {
					return r0
				} else {
					return alHead(avs)
				}
			} else if (alEq(op, alSym("fmov-xs")) ||
				alEq(op, alSym("v-umov-b")) ||
				alEq(op, alSym("v-umov-h")) ||
				alEq(op, alSym("v-umov-s"))) {
				return xctZext(r0, 32)
			} else {
				return r0
			}
		}()
		c1 := func() any { if (alTruthy(xcaFloatOpP(op)) && alTruthy(xctS(r0))) { return xctViol(c, alCat(xcbWhere(c, idx), ": secret operand to floating-point MIR opcode ", alStr(op))) }; return c }()
		d := xcaSimdDst(ins)
		if (d < 0) {
			return c1, xcbSetFlags(st, xctS(r0), nil), 0, nil
		} else {
			return c1, xcaWz(st, d, r, xcbFresh(idx)), 0, nil
		}
	}
}

// Argument registers of the AArch64 runtime helper ABI (x0..x7).
func xcaArgAvs(st any) []any {
	return []any{
		xcbReg(st, 0),
		xcbReg(st, 1),
		xcbReg(st, 2),
		xcbReg(st, 3),
		xcbReg(st, 4),
		xcbReg(st, 5),
		xcbReg(st, 6),
		xcbReg(st, 7),
	}
}

// State after a runtime helper call: x0..x17, x30 and every vector register become fail-closed top.
func xcaClobber(st any, k int64) any {
	if (k >= 64) {
		return st
	} else if ((k <= 17) || (k == 30) || (k >= 32)) {
		return xcaClobber(xcbSet(st, k, xctTop()), alWrap((k + 1)))
	} else {
		return xcaClobber(st, alWrap((k + 1)))
	}
}

// Audited runtime helper call: (values c st-after-or-nil). Unaudited helpers fail closed (no blind whitelist).
func xcaRtCall(c XaiCfgMap, st any, name string, idx int64) any {
	where := xcbWhere(c, idx)
	baseArgs := xcaArgAvs(st)
	site := alCat(alGet(c, "fn"), "@", alStr(idx))
	c1, args := func() any {
	nex := xcbRtExtraArgN(name, "a64")
	if (nex > 0) {
		return xcbRtLoadExtra(c, st, 0, nex, where, baseArgs)
	} else {
		return alValues(c, baseArgs)
	}
}()
	c2, r, handled := xctRtApply(c1, name, args, site, where)
	if (!alTruthy(handled)) {
		return alValues(xctViol(c2, alCat(where, ": call to unaudited runtime helper ", name, " (fail closed)")), nil)
	} else if (r == nil) {
		return alValues(c2, nil)
	} else {
		c3, st3 := xcbRtUnkWrite(c2, xcaClobber(st, 0), name, args, where)
		c4, st4, r4 := xcbRtConsume(c3, st3, name, args, r, site, where)
		return alValues(c4, xcbDropSv(
			xcbKillBelowSp(
				xcbDropTcWords(xcbSetFlags(xcbSet(xcbSet(st4, 0, r4), 30, xctPub()), true, nil)),
				xcaSp(st4),
			),
		))
	}
}

// bl: module function (callee entry sp = caller sp, x30 = public return address), audited helper, or fail closed.
func xcaStepCall(c XaiCfgMap, st any, ins any, idx int64) any {
	tgt := nth(1, ins)
	sp := xcaSp(st)
	if (sp == nil) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": call with untracked stack pointer")), st, 3, nil)
	} else if (sp > 0) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": call with stack pointer above entry frame (fail closed)")), st, 3, nil)
	} else if (stringp(tgt) && alHas(alGet(c, "mfns"), tgt)) {
		c2, st2 := xcbUserCall(c, xcbSet(st, 30, xctPub()), tgt, sp, nil, idx)
		if (st2 == nil) {
			return alValues(c2, st, 3, nil)
		} else {
			return alValues(c2, xcbSet(st2, 30, xctPub()), 0, nil)
		}
	} else if (stringp(tgt) && alTruthy(xcbRtTargetP(c, tgt))) {
		c2, st2 := xcaRtCall(c, st, tgt, idx)
		if (st2 == nil) {
			return alValues(c2, st, 3, nil)
		} else {
			return alValues(c2, st2, 0, nil)
		}
	} else if (stringp(tgt) &&
		alTruthy(alGet(c, "rt-mode")) &&
		(alEqual(tgt, "getenv") || alEqual(tgt, "getauxval"))) {
		c2, st2 := xcbRtExtCall(c, st, tgt, idx, true)
		if (st2 == nil) {
			return alValues(c2, st, 3, nil)
		} else {
			return alValues(c2, st2, 0, nil)
		}
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": call to unknown target ", alStr(tgt), " (fail closed)")), st, 3, nil)
	}
}

// Tail transfer to an external label (b / conditional branch to xfn_N or rt_x): the callee's exit is this function's
// exit. Returning transfers require a public balanced stack pointer (sp == 0) and a public link register x30
// (matching ret); noreturn abort traps permit an active private frame (sp <= 0) while still rejecting an untracked,
// secret, or above-entry stack pointer.
func xcaTail(c XaiCfgMap, st any, tgt string, idx int64) any {
	spv := xcbReg(st, 31)
	sp := xctSo(spv)
	mfnP := alHas(alGet(c, "mfns"), tgt)
	abortP := xcbRtAbortTgtP(c, tgt)
	if ((sp == nil) || alTruthy(xctS(spv))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": tail transfer with untracked or secret stack pointer (fail closed)"),
		)
	} else if (sp > 0) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": tail transfer with stack pointer above entry frame (fail closed)"),
		)
	} else if ((!alTruthy(abortP)) && (!(sp == 0))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": tail transfer with unbalanced stack pointer (fail closed)"),
		)
	} else if ((!alTruthy(abortP)) && alTruthy(xctS(xcaRz(st, 30)))) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": tail transfer on secret link register x30"))
	} else if alTruthy(mfnP) {
		c2, ex := xcbUserCall(c, st, tgt, sp, true, idx)
		return xcbAddExit(c2, ex)
	} else if alTruthy(xcbRtTargetP(c, tgt)) {
		c2, st2 := xcaRtCall(c, st, tgt, idx)
		return xcbAddExit(c2, st2)
	} else {
		return xctViol(c, alCat(xcbWhere(c, idx), ": jump to unknown target ", alStr(tgt), " (fail closed)"))
	}
}

// True when the instructions from i form a declassified result-selection tail: constant/register/stack moves, constant
// data loads, frame teardown, public TCB zero stores and a ret (following local jumps), with no data-dependent access (depth-bounded).
func xcaPureTailP(c XaiCfgMap, i int64, n int64) bool {
	iv := alGet(c, "iv")
	ins := func() any { if (i < alLen(iv)) { return alAt(iv, i) }; return nil }()
	al := func() any { if (ins == nil) { return -1 }; return xavListLen(ins) }()
	op := func() any { if (al >= 1) { return alHead(ins) }; return nil }()
	if ((ins == nil) || (al < 1) || (n > 32)) {
		return nil
	} else if alEq(op, alSym("ret")) {
		return (al == 1)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("movz"), alSym("movn"), alSym("mov-rr"), alSym("ldp-post"), alSym("nop"), alSym("adr-ldr-x"), alSym("adr-lbl"), alSym("adr-lbl-add"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaPureTailP(c, alWrap((i + 1)), alWrap((n + 1)))
	} else if ((alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) &&
		(al == 4) &&
		(alEqual(nth(2, ins), 29) || alEqual(nth(2, ins), 31))) {
		return xcaPureTailP(c, alWrap((i + 1)), alWrap((n + 1)))
	} else if (alEq(op, alSym("ldp-off")) &&
		(al == 5) &&
		(alEqual(nth(3, ins), 29) || alEqual(nth(3, ins), 31))) {
		return xcaPureTailP(c, alWrap((i + 1)), alWrap((n + 1)))
	} else if (alEq(op, alSym("str-x")) && (al == 4) && alEqual(nth(1, ins), 31) && alEqual(nth(2, ins), 28)) {
		return xcaPureTailP(c, alWrap((i + 1)), alWrap((n + 1)))
	} else if (alEq(op, alSym("b")) && (al == 2) && alTruthy(xcbLocalTgtP(c, nth(1, ins)))) {
		return xcaPureTailP(c, alGet(alGet(c, "lmap"), nth(1, ins)), alWrap((n + 1)))
	} else {
		return nil
	}
}

// Control result of a conditional branch given its decision (local edge or external tail/trap via xca-tail).
func xcaCondOut(c XaiCfgMap, sts any, idx int64, dec int64, tgt any) any {
	local := xcbLocalTgtP(c, tgt)
	st := alHead(sts)
	if (dec == 0) {
		return alValues(c, st, 0, nil)
	} else if (alTruthy(local) && (dec == 1)) {
		return alValues(c, alTail(sts), 2, alGet(alGet(c, "lmap"), tgt))
	} else if alTruthy(local) {
		return alValues(xcbPropagate(c, alGet(alGet(c, "lmap"), tgt), alTail(sts)), st, 0, nil)
	} else if stringp(tgt) {
		return alValues(xcaTail(c, alTail(sts), tgt, idx), st, func() any { if (dec == 1) { return 3 }; return 0 }(), nil)
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": branch to unknown label ", alStr(tgt))), st, 3, nil)
	}
}

// Decision of cbz/cbnz (zero test) or tbz/tbnz (bit test) on abstract value v: 1 taken, 0 not taken, -1 unknown.
func xcaTestDecide(op any, v any, bit int64) int64 {
	z := func() any {
		if (alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) {
			if (alTruthy(xctKnownP(v)) && (xctKo(v) == 0)) {
				return 1
			} else if (!(xctKo(v) == 0)) {
				return 0
			} else {
				return -1
			}
		} else if (bit < 16) {
			if ((alShr(xctKz(v), bit) & 1) == 1) {
				return 1
			} else if ((alShr(xctKo(v), bit) & 1) == 1) {
				return 0
			} else {
				return -1
			}
		} else if alTruthy(xctHz(v)) {
			return 1
		} else {
			return -1
		}
	}()
	if (z < 0) {
		return -1
	} else if (alEq(op, alSym("cbz")) || alEq(op, alSym("tbz"))) {
		return z
	} else {
		return alWrap((1 - z))
	}
}

// Conditional branches (b.cond, cbz/cbnz, tbz/tbnz): decided conditions prune an edge; an undecided secret condition
// is a sink unless the function result is declassified and both successors are pure result-selection tails.
func xcaStepCond(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := alHead(ins)
	al := xavListLen(ins)
	bc := alEq(op, alSym("bcond"))
	tb := (alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz")))
	ok := func() any {
		if alTruthy(bc) {
			return ((al == 3) && stringp(nth(1, ins)) && (!(nth(2, ins) == nil)))
		} else if alTruthy(tb) {
			return alAnd(
				(al == 4),
				func() any {
					return alAnd(
						xcaRegOkP(nth(1, ins)),
						func() any {
							return alAnd(xcaImmOkP(nth(2, ins), 0, 63), func() any { return (!(nth(3, ins) == nil)) })
						},
					)
				},
			)
		} else {
			return alAnd(
				(al == 3),
				func() any {
					return alAnd(xcaRegOkP(nth(1, ins)), func() any { return (!(nth(2, ins) == nil)) })
				},
			)
		}
	}()
	if (!alTruthy(ok)) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid AArch64 branch operand in ", alStr(op), " (fail closed)"),
		), st, 3, nil
	} else {
		fl := xcbFlags(st)
		v := func() any { if alTruthy(bc) { return nil }; return xcaRz(st, nth(1, ins)) }()
		dec := func() any { if alTruthy(bc) { return xcaDecide(nth(1, ins), alAt(fl, 1)) }; return xcaTestDecide(op, v, func() any { if alTruthy(tb) { return nth(2, ins) }; return 0 }()) }()
		tgt := nth(func() any { if alTruthy(tb) { return 3 }; return 2 }(), ins)
		secret := func() any { if alTruthy(bc) { return alAt(fl, 0) }; return xctS(v) }()
		local := xcbLocalTgtP(c, tgt)
		sel := alAnd(
			local,
			func() any {
				return alAnd(
					xctDeclassP(c, alGet(c, "fnname")),
					func() any {
						return alAnd(
							xcaPureTailP(c, alGet(alGet(c, "lmap"), tgt), 0),
							func() any {
								return xcaPureTailP(c, alWrap((idx + 1)), 0)
							},
						)
					},
				)
			},
		)
		c1 := func() any {
			if ((dec >= 0) || (!alTruthy(secret)) || alTruthy(sel)) {
				return c
			} else if alTruthy(bc) {
				return xctViol(
					c,
					alCat(xcbWhere(c, idx), ": b.", alStr(nth(1, ins)), " on secret NZCV flags (secret branch)"),
				)
			} else {
				return xctViol(
					c,
					alCat(xcbWhere(c, idx), ": ", alStr(op), " on secret register x", alStr(nth(1, ins)), " (secret branch)"),
				)
			}
		}()
		sg := alAnd(
			(!alTruthy(secret)),
			func() any {
				return alAnd(tb, func() any { return ((nth(2, ins) == 63) && (!(xcbVn(st, nth(1, ins)) == nil))) })
			},
		)
		sp := xcaSp(st)
		sts := func() any {
			if alTruthy(bc) {
				return xcbEdgeStates(st, sp, xcaCc(nth(1, ins)), fl)
			} else if (alTruthy(sg) && alEq(op, alSym("tbnz"))) {
				return alCons(xcbSgnRefine(st, sp, xcbVn(st, nth(1, ins))), st)
			} else if alTruthy(sg) {
				return alCons(st, xcbSgnRefine(st, sp, xcbVn(st, nth(1, ins))))
			} else {
				return alCons(st, st)
			}
		}()
		return xcaCondOut(c1, sts, idx, dec, tgt)
	}
}

// Unconditional and indirect transfers: b (local or tail), ret (balanced sp), br through a public register to every
// target of the function's jump-table manifest, blr and secret targets (fail closed), brk (trap stop).
func xcaStepJmp(c XaiCfgMap, st any, ins any, idx int64) any {
	op := alHead(ins)
	al := xavListLen(ins)
	if alEq(op, alSym("ret")) {
		if (!(al == 1)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed AArch64 ret instruction (fail closed)")), st, 3, nil)
		} else if alTruthy(xctS(xcaRz(st, 30))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": ret on secret link register x30")), st, 3, nil)
		} else if ((!(xcaSp(st) == nil)) && (xcaSp(st) == 0)) {
			return alValues(xcbAddExit(c, st), st, 3, nil)
		} else {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": ret with unbalanced or untracked stack (fail closed)")), st, 3, nil)
		}
	} else if alEq(op, alSym("b")) {
		tgt := nth(1, ins)
		if (!((al == 2) && (!(tgt == nil)))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed AArch64 b instruction (fail closed)")), st, 3, nil)
		} else if alTruthy(xcbLocalTgtP(c, tgt)) {
			return alValues(c, st, 2, alGet(alGet(c, "lmap"), tgt))
		} else if stringp(tgt) {
			return alValues(xcaTail(c, st, tgt, idx), st, 3, nil)
		} else {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": jump to unknown target ", alStr(tgt), " (fail closed)")), st, 3, nil)
		}
	} else if alEq(op, alSym("brk")) {
		if ((al == 2) && alTruthy(xcaImmOkP(nth(1, ins), 0, 65535))) {
			return alValues(c, st, 3, nil)
		} else {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed AArch64 brk instruction (fail closed)")), st, 3, nil)
		}
	} else if (alEq(op, alSym("br")) || alEq(op, alSym("blr"))) {
		if (!((al == 2) && alTruthy(xcaRegOkP(nth(1, ins))))) {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": invalid AArch64 target register in ", alStr(op), " (fail closed)"),
			), st, 3, nil)
		} else if alTruthy(xctS(xcaRz(st, nth(1, ins)))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": indirect ", alStr(op), " on secret target register")), st, 3, nil)
		} else if alEq(op, alSym("blr")) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": indirect blr (unaudited control transfer, fail closed)")), st, 3, nil)
		} else {
			tlbl := xcbJttOf(st, nth(1, ins))
			js := func() any { if ((tlbl == nil) || alTruthy(alGet(c, "unkwr")) || alHas(alGet(c, "store"), alCat("g:", tlbl))) { return nil }; return xcbJtblIdxsFor(c, tlbl) }()
			if (alEq(js, alSym("bad")) || (js == nil)) {
				return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": indirect br without audited jump table (fail closed)")), st, 3, nil)
			} else {
				return alValues(xavListFold(
					func(acc XaiCfgMap, j int64) XaiCfgMap {
						return xcbPropagate(acc, j, st)
					},
					c,
					js,
				), st, 3, nil)
			}
		}
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed branch")), st, 3, nil)
	}
}

// Dispatch one AArch64 MIR instruction: (values c st ctl tgt) as in xcb-step. Unmodeled opcodes fail closed, and so
// does any write that changes x28: the runtime reaches its thread control block through x28 (compiled code never
// writes it), so a helper called after a rewrite would read and write thread state the model never sees.
func xcaStep(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	c2, st2, ctl, tgt := xcaStepOp(c, st, ins, idx)
	if ((st2 == nil) || alTruthy(xctSameP(xcbReg(st, 28), xcbReg(st2, 28)))) {
		return c2, st2, ctl, tgt
	} else {
		return xctViol(c2, alCat(xcbWhere(c, idx), ": write to the TCB register x28 (fail closed)")), st2, ctl, tgt
	}
}

// Per-opcode dispatch of xca-step.
func xcaStepOp(c XaiCfgMap, st any, ins any, idx int64) any {
	op := func() any { if (xavListLen(ins) >= 1) { return alHead(ins) }; return nil }()
	if (!symbolp(op)) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed AArch64 MIR instruction")), st, 3, nil)
	} else if alEq(op, alSym("align32")) {
		if ((idx == 0) && (xavListLen(ins) == 1)) {
			return alValues(c, st, 0, nil)
		} else {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": invalid AArch64 align32 placement or arity (fail closed)"),
			), st, 3, nil)
		}
	} else if alTruthy(xcaNopP(op)) {
		return alValues(c, st, 0, nil)
	} else if alTruthy(xcaAluOpP(op)) {
		return xcaStepAlu(c, st, ins, idx)
	} else if alTruthy(xcaAddiOpP(op)) {
		return xcaStepAddi(c, st, ins, idx)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaStepBm(c, st, ins, idx)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("movz"), alSym("movn"), alSym("movk"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaStepMovw(c, st, ins, idx)
	} else if alEq(op, alSym("mov-rr")) {
		return xcaStepMov(c, st, ins, idx)
	} else if (alEq(op, alSym("ubfm")) || alEq(op, alSym("sbfm"))) {
		return xcaStepBfm(c, st, ins, idx)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("ror-i32"), alSym("ror-i64"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaStepBits(c, st, ins, idx)
	} else if alTruthy(xcaMulOpP(op)) {
		return xcaStepMul(c, st, ins, idx)
	} else if alTruthy(xcaCmpOpP(op)) {
		return xcaStepCmp(c, st, ins, idx)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("cset"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaStepCsel(c, st, ins, idx)
	} else if alTruthy(xcaMemOpP(op)) {
		return xcaStepMem(c, st, ins, idx)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("stp-pre"), alSym("ldp-post"), alSym("stp-off"), alSym("ldp-off"), alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaStepPair(c, st, ins, idx)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-str-x"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaStepAdr(c, st, ins, idx)
	} else if alEq(op, alSym("bl")) {
		return xcaStepCall(c, st, ins, idx)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaStepCond(c, st, ins, idx)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("b"), alSym("ret"), alSym("br"), alSym("blr"), alSym("brk"):
			return true
		default:
			return nil
		}
	}()) {
		return xcaStepJmp(c, st, ins, idx)
	} else if alTruthy(xcaSimdOpP(op)) {
		return xcaStepSimd(c, st, ins, idx)
	} else {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": unmodeled AArch64 MIR opcode ", alStr(op), " (fail closed)"),
		), st, 3, nil)
	}
}

// Barriers, hints, entry alignment and labels: no data or control effect on the taint state.
func xcaNopP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("nop"), alSym("align32"), alSym("dmb-ish"), alSym("dmb-ishld"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dsb-ish"), alSym("dsb-sy"), alSym("isb"), alSym("yield"), alSym("clrex"):
		return true
	default:
		return nil
	}
}

// Register ALU mnemonics handled by xca-step-alu.
func xcaAluOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("add-r"), alSym("adds-r"), alSym("sub-r"), alSym("subs-r"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mvn-r"), alSym("neg-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"):
		return true
	default:
		return nil
	}
}

// Immediate add/sub mnemonics handled by xca-step-addi.
func xcaAddiOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("add-i"), alSym("add-i12"), alSym("sub-i"), alSym("sub-i12"), alSym("adds-i"), alSym("adds-i12"), alSym("subs-i"), alSym("subs-i12"):
		return true
	default:
		return nil
	}
}

// Multiply/divide/variable-shift/CRC mnemonics handled by xca-step-mul.
func xcaMulOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("mul"), alSym("madd"), alSym("msub"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("crc32cb"), alSym("crc32ch"), alSym("crc32cw"), alSym("crc32cx"):
		return true
	default:
		return nil
	}
}

// Compare/test mnemonics handled by xca-step-cmp.
func xcaCmpOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("cmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("tst-bm"), alSym("tst-bm0"), alSym("ccmp-i"):
		return true
	default:
		return nil
	}
}

// Single-register load/store mnemonics handled by xca-step-mem (exclusive and LSE atomics are not modeled).
func xcaMemOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldur-x"), alSym("stur-x"), alSym("ldur-w"), alSym("stur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("stur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("stur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("stur-d"), alSym("ldur-s"), alSym("stur-s"), alSym("ldur-q"), alSym("stur-q"), alSym("ldr-x"), alSym("str-x"), alSym("ldr-w"), alSym("str-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("str-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("str-b"), alSym("ldrsb-x"), alSym("ldr-d"), alSym("str-d"), alSym("ldr-s"), alSym("str-s"), alSym("ldr-q"), alSym("str-q"), alSym("ldr-rx"), alSym("str-rx"), alSym("ldr-rw"), alSym("str-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("str-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("str-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("str-rd"), alSym("ldr-rs"), alSym("str-rs"), alSym("ldr-rq"), alSym("str-rq"), alSym("ldar-x"), alSym("stlr-x"), alSym("ldar-w"), alSym("stlr-w"), alSym("ldar-h"), alSym("stlr-h"), alSym("ldar-b"), alSym("stlr-b"):
		return true
	default:
		return nil
	}
}

// FP/SIMD mnemonics handled by xca-step-simd.
func xcaSimdOpP(op any) bool {
	return (alTruthy(xcaFloatOpP(op)) ||
		alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("fmov-dd"), alSym("fmov-dx"), alSym("fmov-xd"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fmov-xs"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-mov"), alSym("v-sxtl"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-addp-d"), alSym("v-dup-gpr"), alSym("v-dup-elt"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"), alSym("v-sdot-s4"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-zip1-d"):
				return true
			default:
				return nil
			}
		}()))
}

// Entry register file: integer arguments in x0..x7 and FP arguments in v0..v7 (keys 32..39) according to AIR-L
// parameter types (positional GPRs when ps is nil); x28 is TC, x27 is pinned heap, sp at offset 0, caller-owned
// NZCV flags start secret/undefined, "tcself" ([x28, #0] holds the TCB address) and an empty "sbfree" set.
func xcaEntryState(avs []any, ps any) any {
	regs := xcaEntryPubLoop(0, map[any]any{})
	regs2 := xcbBindTypedArgs(
		regs,
		[]any{0, 1, 2, 3, 4, 5, 6, 7},
		[]any{32, 33, 34, 35, 36, 37, 38, 39},
		ps,
		avs,
	)
	return []any{
		alPut(alPut(alPut(alPut(alPut(regs2, 27, xctHpEntryAv()), 28, xcaTcAv()), 31, xctMk(nil, 0, 0, nil, nil, nil, 0)), "tcself", xcaTcAv()), "sbfree", xcbSbfree0()),
		[]any{true, nil, nil},
		map[any]any{},
		map[any]any{},
	}
}

// Public values for register keys k..63.
func xcaEntryPubLoop(k int64, m XctAmap) XctAmap {
	if (k >= 64) {
		return m
	} else {
		return xcaEntryPubLoop(alWrap((k + 1)), alPut(m, k, xctPub()))
	}
}

