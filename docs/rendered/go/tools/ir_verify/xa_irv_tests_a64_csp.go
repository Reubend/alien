// [Alien pure view (go) | 70 fns, 0 structs | 3 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alApply(fn any, args any) any { _ = args; return fn }

// Build a `-v2` AArch64 MIR dump of one entry `(fname ngc 80 t insts nil ev)` without AIR-L.
// local
func xavA64CspV2(fname string, ngc int64, insts []any, ev any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-test",
		nil,
		nil,
		[]any{[]any{fname, ngc, 80, true, insts, nil, ev}},
	}
}

// `(IDX ORIGIN SP)` records of every call of `v` from `i`, re-derived by xav-a64-csp-origin.
// local
func xavA64CspTCalls(v []any, i int64, acc []any) []any {
	if (i >= alLen(v)) {
		return reverse(acc)
	} else if alTruthy(member(alHead(alAt(v, i)), []any{alSym("bl"), alSym("blr")})) {
		o := xavA64CspOrigin(v, i, alLen(v))
		return xavA64CspTCalls(
			v,
			alWrap((i + 1)),
			alCons([]any{i, alHead(parseLisp(alHead(o))), alTail(o)}, acc),
		)
	} else {
		return xavA64CspTCalls(v, alWrap((i + 1)), acc)
	}
}

// Evidence element of machine-only `insts` re-derived with the verifier's own rules (empty binding, no site).
func xavA64CspTEv(insts []any) []any {
	v := alApply(vec, insts)
	fr := xavA64CspFrame(v)
	return []any{
		alSym("ev"),
		1,
		[]any{
			alSym("csp-v1"),
			alHead(fr),
			alTail(fr),
			[]any{alSym("imap")},
			[]any{alSym("def")},
			[]any{alSym("use")},
			alCons(alSym("calls"), xavA64CspTCalls(v, 0, nil)),
		},
	}
}

// `-v2` dump of `insts` with its derived evidence.
// local
func xavA64CspTDump(fname string, ngc int64, insts []any) []any {
	return xavA64CspV2(fname, ngc, insts, xavA64CspTEv(insts))
}

// `xs` with the first element equal to `old` replaced by the elements of `new` (none: deleted).
// local
func xavA64CspSubst(xs []any, old any, new_2 []any) []any {
	return xavA64CspSubstAcc(xs, old, new_2, nil)
}

// Tail loop of xav-a64-csp-subst with the passed prefix reversed on `acc`.
// local
func xavA64CspSubstAcc(xs []any, old any, new_2 []any, acc []any) []any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), old) {
		return append(reverse(acc), append(new_2, alTail(xs)))
	} else {
		return xavA64CspSubstAcc(alTail(xs), old, new_2, alCons(alHead(xs), acc))
	}
}

// `ev` (an `(ev 1 (csp-v1 ...))` element) with its csp-v1 section transformed by `f`.
// local
func xavA64CspMapSec(ev []any, f func([]any) []any) []any {
	return []any{alSym("ev"), 1, f(nth(2, ev))}
}

// `trap user` fixture: two staged arguments, `bl rt_b_error`, the stage scrub and the forwarding epilogue.
// local
func xavA64CspFTrapu(fname string) []any {
	return append(
		[]any{[]any{alSym("lbl"), fname}},
		[]any{
			[]any{alSym("ldr-x"), 16, 28, 504},
			[]any{alSym("cmp-sp"), 31, 16},
			[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("sub-i"), 31, 31, 48},
			[]any{alSym("movz"), 16, 5, 0},
			[]any{alSym("movz"), 17, 7, 0},
			[]any{alSym("stp-off"), 17, 16, 29, -2},
			[]any{alSym("stp-off"), 17, 17, 29, -4},
			[]any{alSym("stp-off"), 17, 17, 29, -6},
			[]any{alSym("cmp-i"), 0, 0},
			[]any{alSym("bcond"), "le", 7},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("mov-rr"), 31, 29},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 7},
			[]any{alSym("adr-lbl-add"), 2, "xstr_9", 2},
			[]any{alSym("stp-off"), 2, 0, 29, -5},
			[]any{alSym("stur-x"), 1, 29, -24},
			[]any{alSym("movz"), 0, 3, 0},
			[]any{alSym("sub-i"), 1, 29, 40},
			[]any{alSym("bl"), "rt_b_error"},
			[]any{alSym("movz"), 16, 7, 0},
			[]any{alSym("stp-off"), 16, 16, 29, -4},
			[]any{alSym("stur-x"), 16, 29, -40},
			[]any{alSym("ldr-x"), 16, 28, 224},
			[]any{alSym("cmp-r"), 16, 29},
			[]any{alSym("bcond"), "ne", 10},
			[]any{alSym("ldr-x"), 16, 29, 0},
			[]any{alSym("str-x"), 16, 28, 224},
			[]any{alSym("lbl"), 10},
			[]any{alSym("mov-rr"), 31, 29},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("ret")},
		},
	)
}

// Divide fixture: the hot `sdiv` / `msub` remainder with frameless `rt_div_zero` noreturn trap pads.
// local
func xavA64CspFDiv(fname string) []any {
	return append(
		[]any{[]any{alSym("lbl"), fname}},
		[]any{
			[]any{alSym("ldr-x"), 16, 28, 504},
			[]any{alSym("cmp-sp"), 31, 16},
			[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
			[]any{alSym("cbz"), 1, 13},
			[]any{alSym("sbfm"), 0, 0, 3, 63},
			[]any{alSym("sbfm"), 2, 1, 3, 63},
			[]any{alSym("cbz"), 2, 16},
			[]any{alSym("sdiv"), 3, 0, 2},
			[]any{alSym("msub"), 0, 3, 2, 0},
			[]any{alSym("ubfm"), 0, 0, 61, 60},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 13},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("bl"), "rt_div_zero"},
			[]any{alSym("brk"), 0},
			[]any{alSym("lbl"), 16},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("bl"), "rt_div_zero"},
			[]any{alSym("brk"), 0},
		},
	)
}

// The trap-user fixture with `ins` inserted after its counted prologue (before `(cmp-i 0 0)`).
// local
func xavA64CspFBody(fname string, ins []any) []any {
	return xavA64CspSubst(
		xavA64CspFTrapu(fname),
		[]any{alSym("cmp-i"), 0, 0},
		append(ins, []any{[]any{alSym("cmp-i"), 0, 0}}),
	)
}

// The trap-user fixture with an explicit, continuing `rt_b_error` call followed by `ins`.
// local
func xavA64CspFCall(fname string, ins []any) []any {
	return xavA64CspSubst(
		xavA64CspFTrapu(fname),
		[]any{alSym("movz"), 16, 7, 0},
		append(ins, []any{[]any{alSym("movz"), 0, 7, 0}, []any{alSym("movz"), 16, 7, 0}}),
	)
}

// Positive machine-only csp-v1 fixtures.
// local
func xavA64CspPosCases() []any {
	return append(
		xavA64CspPosR1074Cases(),
		append(
			[]any{
				[]any{"a64-csp-pos-trap-user", nil, xavA64CspTDump("xfn_csp3", 5, xavA64CspFTrapu("xfn_csp3"))},
				[]any{
					"a64-csp-pos-trap-user-far-scrub",
					nil,
					xavA64CspTDump(
						"xfn_csp3f",
						5,
						xavA64CspSubst(
							xavA64CspFTrapu("xfn_csp3f"),
							[]any{alSym("stur-x"), 16, 29, -40},
							[]any{[]any{alSym("sub-i"), 17, 29, 40}, []any{alSym("str-x"), 16, 17, 0}},
						),
					),
				},
				[]any{
					"a64-pos-x27-dyn-bounded-aligned",
					nil,
					xavA64CspTDump(
						"xfn_x27_dyn_ok",
						0,
						[]any{
							[]any{alSym("lbl"), "xfn_x27_dyn_ok"},
							[]any{alSym("movz"), 16, 8192, 1},
							[]any{alSym("cmp-r"), 0, 16},
							[]any{alSym("bcond"), "hi", ".Lslow"},
							[]any{alSym("cmp-i"), 0, 0},
							[]any{alSym("bcond"), "gt", ".Lnz"},
							[]any{alSym("movz"), 0, 8, 0},
							[]any{alSym("lbl"), ".Lnz"},
							[]any{alSym("add-i"), 0, 0, 7},
							[]any{alSym("and-bm"), 0, 0, 61, 60},
							[]any{alSym("add-r"), 16, 27, 0},
							[]any{alSym("cmp-r"), 16, 26},
							[]any{alSym("bcond"), "hi", ".Lslow"},
							[]any{alSym("mov-rr"), 27, 16},
							[]any{alSym("movz"), 0, 0, 0},
							[]any{alSym("ret")},
							[]any{alSym("lbl"), ".Lslow"},
							[]any{alSym("movz"), 0, 0, 0},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{"a64-csp-pos-div-trap", nil, xavA64CspTDump("xfn_csp4", 0, xavA64CspFDiv("xfn_csp4"))},
				[]any{
					"a64-csp-pos-x16-across-lbl",
					nil,
					xavA64CspTDump(
						"xfn_csp7",
						5,
						xavA64CspFBody(
							"xfn_csp7",
							[]any{[]any{alSym("movz"), 16, 9, 0}, []any{alSym("lbl"), 98}, []any{alSym("mov-rr"), 3, 16}},
						),
					),
				},
				[]any{
					"a64-csp-pos-frame-store",
					nil,
					xavA64CspTDump(
						"xfn_csp6",
						5,
						xavA64CspFBody(
							"xfn_csp6",
							[]any{[]any{alSym("sub-i"), 8, 29, 24}, []any{alSym("stur-x"), 0, 8, 0}},
						),
					),
				},
				[]any{
					"a64-csp-pos-air-rt-b-error",
					nil,
					xavA64CspTDump("xfn_csp5", 5, xavA64CspFCall("xfn_csp5", nil)),
				},
				[]any{
					"a64-r14-pos-counted-nil-root",
					nil,
					xavA64CspTDump(
						"xfn_r14p1",
						3,
						[]any{
							[]any{alSym("lbl"), "xfn_r14p1"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 48},
							[]any{alSym("movz"), 16, 3, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stp-off"), 16, 16, 29, -4},
							[]any{alSym("tst-bm"), 0, 0, 2},
							[]any{alSym("bcond"), "ne", ".Lskip"},
							[]any{alSym("add-i"), 19, 0, 8},
							[]any{alSym("stur-x"), 19, 29, -24},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r14-pos-fixnum-guard-mul",
					nil,
					xavA64CspTDump(
						"xfn_r14p2",
						2,
						[]any{
							[]any{alSym("lbl"), "xfn_r14p2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stur-x"), 16, 29, -24},
							[]any{alSym("tst-bm"), 0, 0, 2},
							[]any{alSym("bcond"), "ne", ".Lskip"},
							[]any{alSym("movz"), 11, 3, 0},
							[]any{alSym("mul"), 19, 0, 11},
							[]any{alSym("stur-x"), 19, 29, -24},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r14-pos-neon-nil-fill",
					nil,
					xavA64CspTDump(
						"xfn_r14p3",
						5,
						[]any{
							[]any{alSym("lbl"), "xfn_r14p3"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 64},
							[]any{alSym("movz"), 16, 5, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("v-dup-gpr"), alSym("d2"), 31, 16},
							[]any{alSym("stp-q-off"), 31, 31, 29, -3},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{"a64-csp-pos-lit-i64", nil, xavA64CspLitI64Dump("xfn_liti64_ok", 40, true)},
				[]any{"a64-r14-pos-air-phi-fixret", nil, xavA64R14PhiDump("xfn_phip", alSym("ok"))},
				[]any{
					"a64-r14-pos-ubfiz-shift3",
					nil,
					xavA64CspTDump(
						"xfn_r525p1",
						6,
						[]any{
							[]any{alSym("lbl"), "xfn_r525p1"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 64},
							[]any{alSym("movz"), 16, 6, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stp-off"), 16, 16, 29, -4},
							[]any{alSym("stp-off"), 16, 16, 29, -6},
							[]any{alSym("stur-x"), 16, 29, -56},
							[]any{alSym("movz"), 1, 5, 0},
							[]any{alSym("ubfm"), 1, 1, 61, 0},
							[]any{alSym("stur-x"), 1, 29, -56},
							[]any{alSym("bl"), "rt_fbip_i64_vec_ecc"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r14-pos-sbfm-keeps-gpr-tag",
					nil,
					xavA64CspTDump(
						"xfn_r525p2",
						2,
						[]any{
							[]any{alSym("lbl"), "xfn_r525p2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stur-x"), 16, 29, -24},
							[]any{alSym("and-bm"), 10, 2, 0, 2},
							[]any{alSym("sbfm"), 11, 3, 3, 63},
							[]any{alSym("cbnz"), 10, ".Lskip"},
							[]any{alSym("add-i"), 19, 2, 8},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r14-pos-popcnt-fixret",
					nil,
					xavA64CspTDump(
						"xfn_r525p3",
						2,
						[]any{
							[]any{alSym("lbl"), "xfn_r525p3"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stur-x"), 16, 29, -24},
							[]any{alSym("bl"), "rt_b_i64_popcnt"},
							[]any{alSym("add-r"), 19, 0, 0},
							[]any{alSym("movz"), 1, 7, 0},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r14-pos-ccmp-fixnum-guard",
					nil,
					xavA64CspTDump(
						"xfn_r581p1",
						3,
						[]any{
							[]any{alSym("lbl"), "xfn_r581p1"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 48},
							[]any{alSym("movz"), 16, 3, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("stp-off"), 21, 20, 29, -4},
							[]any{alSym("mov-rr"), 19, 0},
							[]any{alSym("tst-bm"), 19, 0, 2},
							[]any{alSym("ccmp-i"), 19, 0, 4, "eq"},
							[]any{alSym("bcond"), "le", ".Lskip"},
							[]any{alSym("sbfm"), 1, 19, 3, 63},
							[]any{alSym("mul"), 1, 1, 19},
							[]any{alSym("add-r-lsl"), 21, 1, 1, 1},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("ldp-off"), 20, 19, 29, -3},
							[]any{alSym("ldur-x"), 21, 29, -32},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r14-pos-x25-copy-fixnum-guard",
					nil,
					xavA64CspTDump(
						"xfn_r581p2",
						2,
						[]any{
							[]any{alSym("lbl"), "xfn_r581p2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 48},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stur-x"), 16, 29, -24},
							[]any{alSym("stur-x"), 25, 29, -32},
							[]any{alSym("mov-rr"), 25, 2},
							[]any{alSym("tst-bm"), 2, 0, 2},
							[]any{alSym("bcond"), "ne", ".Lskip"},
							[]any{alSym("add-i"), 19, 25, 8},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("ldur-x"), 25, 29, -32},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r672-pos-tcb-store-keeps-slot-alias",
					nil,
					xavA64CspTDump(
						"xfn_r672p1",
						2,
						[]any{
							[]any{alSym("lbl"), "xfn_r672p1"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stur-x"), 16, 29, -24},
							[]any{alSym("stur-x"), 0, 29, -24},
							[]any{alSym("ldur-x"), 1, 29, -24},
							[]any{alSym("str-x"), 31, 28, 200},
							[]any{alSym("tst-bm"), 1, 0, 2},
							[]any{alSym("bcond"), "ne", ".Lskip"},
							[]any{alSym("ldur-x"), 2, 29, -24},
							[]any{alSym("add-i"), 19, 2, 8},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r672-pos-movz-csel-pfix",
					nil,
					xavA64CspTDump(
						"xfn_r672p2",
						2,
						[]any{
							[]any{alSym("lbl"), "xfn_r672p2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stur-x"), 16, 29, -24},
							[]any{alSym("tst-bm"), 0, 0, 2},
							[]any{alSym("movz"), 2, 0, 0},
							[]any{alSym("csel"), 0, 0, 2, "eq"},
							[]any{alSym("add-i"), 19, 0, 8},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
				[]any{
					"a64-r672-pos-orrbm-tag0-gcslot",
					nil,
					xavA64CspTDump(
						"xfn_r672p3",
						2,
						[]any{
							[]any{alSym("lbl"), "xfn_r672p3"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("stur-x"), 16, 29, -24},
							[]any{alSym("orr-bm"), 16, 31, 61, 51},
							[]any{alSym("stur-x"), 16, 29, -24},
							[]any{alSym("bl"), "rt_b_cons"},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
			},
			xavA64PosR703Cases(),
		),
	)
}

// Build an AIR-bound `-v2` dump with a verified all-fixnum quote vector `xq_r703` for R703 bounds-checked load fixtures.
// local
func xavA64R703FxvDump(fname string, tail []any) []any {
	ins := append(
		[]any{
			[]any{alSym("lbl"), fname},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("sub-i"), 31, 31, 32},
			[]any{alSym("movz"), 16, 2, 0},
			[]any{alSym("stp-off"), 19, 16, 29, -2},
			[]any{alSym("movz"), 16, 7, 0},
			[]any{alSym("stur-x"), 16, 29, -24},
			[]any{alSym("adr-ldr-x"), 0, "xq_r703"},
		},
		tail,
		[]any{
			[]any{alSym("lbl"), ".Lskip"},
			[]any{alSym("ldur-x"), 19, 29, -16},
			[]any{alSym("mov-rr"), 31, 29},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("ret")},
		},
	)
	ni := xavListLen(ins)
	ci := xavListLen(append([]any{0, 0, 0, 0, 0, 0, 0, 0, 0}, tail))
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-r703fxv",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{alSym("data"), alSym("v_r703"), alSym("vec"), []any{8, 16, 24}},
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
					[]any{
						alSym("="),
						[]any{alSym("q"), alSym("val")},
						[]any{alSym("h.const"), []any{alSym("data"), alSym("v_r703")}},
					},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("q"), alSym("b")},
					},
					[]any{alSym("ret"), alSym("r")},
				},
			},
		},
		[]any{
			[]any{
				fname,
				2,
				48,
				true,
				ins,
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 8, 9},
							[]any{0, 1, alSym("main"), 9, ci},
							[]any{0, 2, alSym("main"), ci, ni},
						},
						[]any{
							alSym("def"),
							[]any{"a", []any{[]any{alSym("main"), -2, 0}}, "x0"},
							[]any{"b", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"q", []any{[]any{alSym("main"), 8, 0}}, "x0"},
							[]any{"r", []any{[]any{alSym("main"), alWrap((ci - 1)), 0}}, "x0"},
						},
						[]any{alSym("use")},
						[]any{alSym("calls"), []any{alWrap((ci - 1)), []any{alSym("air"), 0, 1, alSym("main")}, 1}},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("val")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("val"), alSym("gpr"), 1},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Build an AIR-bound 2-fn `-v2` dump testing GFP `raw-mv` fixnum return propagation into A-CSP (`x23` across safepoint).
// local
func xavA64R703RawmvDump(fname string, nonfixP bool) []any {
	cnm := alCat(fname, "_cal")
	cins := []any{
		[]any{alSym("lbl"), cnm},
		[]any{alSym("cbnz"), 1, ".Lb1"},
		[]any{alSym("movz"), 0, 8, 0},
		[]any{alSym("movz"), 1, 16, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".Lb1"},
		[]any{alSym("movz"), 0, 8, 0},
		func() any { if alTruthy(nonfixP) { return []any{alSym("mov-rr"), 1, 0} }; return []any{alSym("movz"), 1, 24, 0} }(),
		[]any{alSym("ret")},
	}
	minss := []any{
		[]any{alSym("lbl"), fname},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("movz"), 16, 2, 0},
		[]any{alSym("stp-off"), 19, 16, 29, -2},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -24},
		[]any{alSym("stur-x"), 23, 29, -40},
		[]any{alSym("mov-rr"), 19, 0},
		[]any{alSym("bl"), cnm},
		[]any{alSym("stur-x"), 1, 29, -24},
		[]any{alSym("mov-rr"), 23, 1},
		[]any{alSym("mov-rr"), 0, 19},
		[]any{alSym("mov-rr"), 1, 19},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("ldur-x"), 1, 29, -24},
		[]any{alSym("mov-rr"), 0, 19},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("add-i"), 0, 23, 8},
		[]any{alSym("ldur-x"), 19, 29, -16},
		[]any{alSym("ldur-x"), 23, 29, -40},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-r703mv",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(cnm),
				[]any{[]any{alSym("p"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
				alSym("->"),
				[]any{alSym("val"), alSym("val")},
				[]any{alSym("attrs"), alSym("raw-mv")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("p"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
					[]any{alSym("br"), alSym("c"), alSym("b1"), alSym("b0")},
				},
				[]any{
					alSym("block"),
					alSym("b0"),
					nil,
					[]any{
						alSym("="),
						[]any{alSym("a"), alSym("val")},
						[]any{alSym("h.const"), []any{alSym("i"), 1}},
						[]any{alSym("facts"), alSym("fix")},
					},
					[]any{
						alSym("="),
						[]any{alSym("b"), alSym("val")},
						[]any{alSym("h.const"), []any{alSym("i"), 2}},
						[]any{alSym("facts"), alSym("fix")},
					},
					[]any{alSym("ret"), alSym("a"), alSym("b")},
				},
				func() any {
					if alTruthy(nonfixP) {
						return []any{
							alSym("block"),
							alSym("b1"),
							nil,
							[]any{
								alSym("="),
								[]any{alSym("a2"), alSym("val")},
								[]any{alSym("h.const"), []any{alSym("i"), 1}},
								[]any{alSym("facts"), alSym("fix")},
							},
							[]any{alSym("ret"), alSym("a2"), alSym("p")},
						}
					} else {
						return []any{
							alSym("block"),
							alSym("b1"),
							nil,
							[]any{
								alSym("="),
								[]any{alSym("a2"), alSym("val")},
								[]any{alSym("h.const"), []any{alSym("i"), 1}},
								[]any{alSym("facts"), alSym("fix")},
							},
							[]any{
								alSym("="),
								[]any{alSym("b2"), alSym("val")},
								[]any{alSym("h.const"), []any{alSym("i"), 3}},
								[]any{alSym("facts"), alSym("fix")},
							},
							[]any{alSym("ret"), alSym("a2"), alSym("b2")},
						}
					}
				}(),
			},
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
					[]any{
						alSym("="),
						[]any{[]any{alSym("r0"), alSym("val")}, []any{alSym("r1"), alSym("val")}},
						[]any{alSym("call"), []any{alSym("sym"), alSym(cnm)}, alSym("x"), alSym("c")},
						[]any{alSym("attr"), alSym("mv-exact"), true},
						[]any{
							alSym("attr"),
							alSym("abi"),
							[]any{
								[]any{alSym("raw-mv")},
								[]any{alSym("params"), "val", "b1"},
								[]any{alSym("rets"), "val", "val"},
							},
						},
					},
					[]any{alSym("="), []any{alSym("b1"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("r1")}},
					[]any{
						alSym("="),
						[]any{alSym("k"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("x"), alSym("x")},
					},
					[]any{
						alSym("="),
						[]any{alSym("k2"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("x"), alSym("r1")},
					},
					[]any{
						alSym("="),
						[]any{alSym("b2"), alSym("i64")},
						[]any{alSym("l.add"), alSym("b1"), []any{alSym("i"), 8}},
					},
					[]any{
						alSym("="),
						[]any{alSym("v"), alSym("val")},
						[]any{alSym("l.fix.word"), alSym("b2")},
						[]any{alSym("attr"), alSym("tag0"), true},
					},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			[]any{
				cnm,
				0,
				16,
				true,
				cins,
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						0,
						-1,
						append(
							[]any{
								alSym("imap"),
								[]any{alSym("fn"), cnm},
								[]any{0, 0, alSym("main"), 1, 2},
								[]any{1, 0, alSym("main"), 2, 3},
								[]any{1, 1, alSym("main"), 3, 4},
								[]any{1, 2, alSym("main"), 4, 5},
								[]any{2, 0, alSym("main"), 5, 7},
							},
							func() any { if alTruthy(nonfixP) { return []any{[]any{2, 1, alSym("main"), 7, 9}} }; return []any{[]any{2, 1, alSym("main"), 7, 8}, []any{2, 2, alSym("main"), 8, 9}} }(),
						),
						func() any {
							if alTruthy(nonfixP) {
								return []any{
									alSym("def"),
									[]any{"p", []any{[]any{alSym("main"), -2, 0}}, "x0"},
									[]any{"c", []any{[]any{alSym("main"), -2, 0}}, "x1"},
									[]any{"a", []any{[]any{alSym("main"), 2, 0}}, "x0"},
									[]any{"b", []any{[]any{alSym("main"), 3, 0}}, "x1"},
									[]any{"a2", []any{[]any{alSym("main"), 6, 0}}, "x0"},
								}
							} else {
								return []any{
									alSym("def"),
									[]any{"p", []any{[]any{alSym("main"), -2, 0}}, "x0"},
									[]any{"c", []any{[]any{alSym("main"), -2, 0}}, "x1"},
									[]any{"a", []any{[]any{alSym("main"), 2, 0}}, "x0"},
									[]any{"b", []any{[]any{alSym("main"), 3, 0}}, "x1"},
									[]any{"a2", []any{[]any{alSym("main"), 6, 0}}, "x0"},
									[]any{"b2", []any{[]any{alSym("main"), 7, 0}}, "x1"},
								}
							}
						}(),
						[]any{alSym("use")},
						[]any{alSym("calls")},
					},
					[]any{alSym("air-fn"), cnm},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("b1")},
							[]any{alSym("rets"), alSym("val"), alSym("val")},
							[]any{alSym("raw-mv")},
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("b1"), alSym("gpr"), 1},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
			[]any{
				fname,
				2,
				64,
				true,
				minss,
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 9, 12},
							[]any{0, 1, alSym("main"), 12, 13},
							[]any{0, 2, alSym("main"), 13, 16},
							[]any{0, 3, alSym("main"), 16, 19},
							[]any{0, 4, alSym("main"), 19, 20},
							[]any{0, 5, alSym("main"), 20, 20},
							[]any{0, 6, alSym("main"), 20, 25},
						},
						[]any{
							alSym("def"),
							[]any{"x", []any{[]any{alSym("main"), -2, 0}}, "x19"},
							[]any{"c", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"r0", []any{[]any{alSym("main"), 10, 0}}, "x0"},
							[]any{"r1", []any{[]any{alSym("main"), 10, 1}}, "x1"},
							[]any{"b1", []any{[]any{alSym("main"), 12, 0}}, "x23"},
							[]any{"k", []any{[]any{alSym("main"), 15, 0}}, "x0"},
							[]any{"k2", []any{[]any{alSym("main"), 18, 0}}, "x0"},
							[]any{"b2", []any{[]any{alSym("main"), 19, 0}}, "x0"},
							[]any{"v", []any{[]any{alSym("main"), -1, 0}}, "=b2"},
						},
						[]any{alSym("use")},
						[]any{
							alSym("calls"),
							[]any{10, []any{alSym("air"), 0, 0, alSym("main")}, 0},
							[]any{15, []any{alSym("air"), 0, 2, alSym("main")}, 1},
							[]any{18, []any{alSym("air"), 0, 3, alSym("main")}, 1},
						},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("b1")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("b1"), alSym("gpr"), 1},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// R703 positive fixtures for `N=0` bitmask `orr-bm0`/`and-bm0`, `SP`-adj preserving tag-tests, store between `orr-r`
// and `tst-bm`, bounds-checked quote-fixvec indexed load, and GFP `raw-mv` fixnum return across safepoint.
// local
func xavA64PosR703Cases() []any {
	return []any{
		[]any{
			"a64-r703-pos-orrbm0-es32-gcslot",
			nil,
			xavA64CspTDump(
				"xfn_r703p1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703p1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-bm0"), 16, 31, 29, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-r703-pos-orrbm0-es4-gcslot",
			nil,
			xavA64CspTDump(
				"xfn_r703p2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703p2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-bm0"), 16, 31, 1, 56},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-r703-pos-andbm0-es32-gcslot",
			nil,
			xavA64CspTDump(
				"xfn_r703p3",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703p3"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("and-bm0"), 16, 0, 29, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-r703-pos-sp-adj-keeps-tagtest",
			nil,
			xavA64CspTDump(
				"xfn_r703p4",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703p4"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("and-bm"), 12, 0, 0, 2},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("str-x"), 16, 31, 0},
					[]any{alSym("ldr-x"), 16, 31, 0},
					[]any{alSym("add-i"), 31, 31, 16},
					[]any{alSym("cbnz"), 12, ".Lskip"},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-r703-pos-orr-store-tstbm-mul",
			nil,
			xavA64CspTDump(
				"xfn_r703p5",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703p5"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 48},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-r"), 16, 0, 1},
					[]any{alSym("stur-x"), 16, 29, -40},
					[]any{alSym("tst-bm"), 16, 0, 2},
					[]any{alSym("bcond"), "ne", ".Lskip"},
					[]any{alSym("mul"), 16, 0, 1},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-r703-pos-fxv-bchk-ldur11",
			nil,
			xavA64R703FxvDump(
				"xfn_r703p6",
				[]any{
					[]any{alSym("ldur-x"), 2, 0, 3},
					[]any{alSym("movz"), 16, 0, 0},
					[]any{alSym("cmp-r-lsl"), 16, 2, 3},
					[]any{alSym("bcond"), "cs", ".Lskip"},
					[]any{alSym("add-r"), 16, 0, 16},
					[]any{alSym("ldur-x"), 0, 16, 11},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
				},
			),
		},
		[]any{"a64-r703-pos-rawmv-gfp-x23", nil, xavA64R703RawmvDump("xfn_r703p7", nil)},
		[]any{"a64-csp-pos-r5ub-fix-step8", nil, xavA64CspR5ubDump("xfn_r5ub_p1", true, 8, nil)},
		[]any{"a64-csp-pos-r5ub-fix-step1", nil, xavA64CspR5ubDump("xfn_r5ub_p2", true, 1, nil)},
		[]any{
			"a64-r14-pos-andbm-merge-intp",
			nil,
			xavA64CspTDump(
				"xfn_intp_p1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_intp_p1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("and-bm"), 10, 0, 0, 2},
					[]any{alSym("cbz"), 10, ".Ljoin"},
					[]any{alSym("cmp-i"), 10, 6},
					[]any{alSym("bcond"), "eq", ".Ljoin"},
					[]any{alSym("b"), ".Lskip"},
					[]any{alSym("lbl"), ".Ljoin"},
					[]any{alSym("cbnz"), 10, ".Lskip"},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-r14-pos-cmpi-cmni-fixconst",
			nil,
			xavA64CspTDump(
				"xfn_fxc_p1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_fxc_p1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("cmp-i"), 0, 64},
					[]any{alSym("bcond"), "eq", ".Lfx"},
					[]any{alSym("cmn-i"), 0, 32},
					[]any{alSym("bcond"), "ne", ".Lskip"},
					[]any{alSym("lbl"), ".Lfx"},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{"a64-csp-pos-andbm-gap-raw-spill", nil, xavA64CspAndbmGapDump("xfn_abgap_p1", nil)},
	}
}

// Build a `csp-v1` dump testing `and-bm r src 0 2` separated from `cbnz r` by unrelated instructions (`clob-src-p` nil)
// vs a clobber of `src` (`clob-src-p` t), followed by a raw-slot spill of `src` across a safepoint and reload into `x17`.
// local
func xavA64CspAndbmGapDump(fname string, clobSrcP bool) []any {
	mid := func() any { if alTruthy(clobSrcP) { return []any{alSym("mov-rr"), 1, 0} }; return []any{alSym("sub-i"), 16, 16, 8} }()
	insts := []any{
		[]any{alSym("lbl"), fname},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("movz"), 16, 2, 0},
		[]any{alSym("stp-off"), 19, 16, 29, -2},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -24},
		[]any{alSym("mov-rr"), 19, 0},
		[]any{alSym("and-bm"), 10, 1, 0, 2},
		mid,
		[]any{alSym("stur-x"), 16, 29, -40},
		[]any{alSym("cbnz"), 10, ".Ltrap"},
		[]any{alSym("stur-x"), 1, 29, -48},
		[]any{alSym("mov-rr"), 0, 19},
		[]any{alSym("mov-rr"), 1, 19},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("ldur-x"), 17, 29, -48},
		[]any{alSym("add-i"), 0, 17, 8},
		[]any{alSym("ldur-x"), 19, 29, -16},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".Ltrap"},
		[]any{alSym("mov-rr"), 0, 1},
		[]any{alSym("bl"), "rt_err_i64_val"},
		[]any{alSym("brk"), 0},
	}
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-abgap",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("p"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("p"), alSym("val")}},
					[]any{alSym("="), []any{alSym("b0"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("p")}},
					[]any{
						alSym("="),
						[]any{alSym("t0"), alSym("i64")},
						[]any{alSym("l.and"), alSym("b0"), []any{alSym("i"), 7}},
					},
					[]any{
						alSym("="),
						[]any{alSym("c0"), alSym("b1")},
						[]any{alSym("l.eq"), alSym("t0"), []any{alSym("i"), 0}},
					},
					[]any{alSym("br"), alSym("c0"), alSym("ok"), alSym("bad")},
				},
				[]any{
					alSym("block"),
					alSym("ok"),
					nil,
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("a"), alSym("a")},
					},
					[]any{
						alSym("="),
						[]any{alSym("s0"), alSym("i64")},
						[]any{alSym("l.add"), alSym("b0"), []any{alSym("i"), 8}},
					},
					[]any{
						alSym("="),
						[]any{alSym("rv"), alSym("val")},
						[]any{alSym("l.fix.word"), alSym("s0")},
						[]any{alSym("attr"), alSym("tag0"), true},
					},
					[]any{alSym("ret"), alSym("rv")},
				},
				[]any{
					alSym("block"),
					alSym("bad"),
					nil,
					[]any{alSym("attrs"), alSym("cold")},
					[]any{alSym("trap"), []any{alSym("sym"), alSym("i64")}, alSym("p")},
				},
			},
		},
		[]any{
			[]any{
				fname,
				2,
				64,
				true,
				insts,
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 9, 9},
							[]any{0, 1, alSym("main"), 9, 12},
							[]any{0, 2, alSym("main"), 12, 12},
							[]any{0, 3, alSym("main"), 12, 13},
							[]any{1, 0, alSym("main"), 13, 17},
							[]any{1, 1, alSym("main"), 17, 19},
							[]any{1, 2, alSym("main"), 19, 19},
							[]any{1, 3, alSym("main"), 19, 23},
							[]any{2, 0, alSym("main"), 23, 27},
						},
						[]any{
							alSym("def"),
							[]any{"a", []any{[]any{alSym("main"), -2, 0}}, "x19"},
							[]any{"p", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"b0", []any{[]any{alSym("main"), -1, 0}}, "=p"},
							[]any{"t0", []any{[]any{alSym("main"), 9, 0}}, "x10"},
							[]any{"r", []any{[]any{alSym("main"), 16, 0}}, "x0"},
							[]any{"s0", []any{[]any{alSym("main"), 18, 0}}, "x0"},
							[]any{"rv", []any{[]any{alSym("main"), -1, 0}}, "=s0"},
						},
						[]any{alSym("use")},
						[]any{
							alSym("calls"),
							[]any{16, []any{alSym("air"), 1, 0, alSym("main")}, 1},
							[]any{25, []any{alSym("rt"), alSym("trap")}, 0},
						},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("val")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("val"), alSym("gpr"), 1},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Build an AIR-bound `-v2` bottom-test loop dump exercising an R5-unboxed `l.val.bits` param (`fix-p`) carried in `x24`
// across a safepoint call with step `step` and optional GC-slot store (`spill-gc-p`).
// local
func xavA64CspR5ubDump(fname string, fixP bool, step int64, spillGcP bool) []any {
	pp := func() any { if alTruthy(fixP) { return []any{alSym("p"), alSym("val"), []any{[]any{alSym("range"), 0, 1000}, alSym("fix")}} }; return []any{alSym("p"), alSym("val")} }()
	spIns := func() any { if alTruthy(spillGcP) { return []any{[]any{alSym("stur-x"), 24, 29, -24}} }; return nil }()
	ci := func() any { if alTruthy(spillGcP) { return 16 }; return 15 }()
	subI := alWrap((ci + 2))
	hdrI := alWrap((subI + 1))
	doneI := alWrap((hdrI + 2))
	endI := alWrap((doneI + 7))
	insts := append(
		[]any{
			[]any{alSym("lbl"), fname},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("sub-i"), 31, 31, 48},
			[]any{alSym("movz"), 16, 2, 0},
			[]any{alSym("stp-off"), 19, 16, 29, -2},
			[]any{alSym("movz"), 16, 7, 0},
			[]any{alSym("stur-x"), 16, 29, -24},
			[]any{alSym("stur-x"), 24, 29, -40},
			[]any{alSym("mov-rr"), 19, 0},
			[]any{alSym("mov-rr"), 24, 1},
			[]any{alSym("b"), ".Lhdr"},
			[]any{alSym("lbl"), ".Lbody"},
			[]any{alSym("mov-rr"), 0, 19},
			[]any{alSym("mov-rr"), 1, 19},
		},
		spIns,
		[]any{
			[]any{alSym("bl"), "rt_b_cons"},
			[]any{alSym("mov-rr"), 19, 0},
			[]any{alSym("sub-i"), 24, 24, step},
			[]any{alSym("lbl"), ".Lhdr"},
			[]any{alSym("tbz"), 24, 63, ".Lbody"},
			[]any{alSym("lbl"), ".Ldone"},
			[]any{alSym("mov-rr"), 0, 19},
			[]any{alSym("ldur-x"), 19, 29, -16},
			[]any{alSym("ldur-x"), 24, 29, -40},
			[]any{alSym("mov-rr"), 31, 29},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("ret")},
		},
	)
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-r5ub",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{[]any{alSym("a"), alSym("val")}, pp},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("pre"),
					[]any{[]any{alSym("a"), alSym("val")}, pp},
					[]any{alSym("="), []any{alSym("_r5ub_0"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("p")}},
					[]any{alSym("jump"), alSym("entry"), alSym("a"), alSym("_r5ub_0")},
				},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("a1"), alSym("val")}, []any{alSym("l_0"), alSym("i64")}},
					[]any{
						alSym("="),
						[]any{alSym("c"), alSym("b1")},
						[]any{alSym("l.ge"), alSym("l_0"), []any{alSym("i"), 0}},
					},
					[]any{alSym("br"), alSym("c"), alSym("body"), alSym("done")},
				},
				[]any{
					alSym("block"),
					alSym("body"),
					nil,
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("a1"), alSym("a1")},
					},
					[]any{
						alSym("="),
						[]any{alSym("l_next"), alSym("i64")},
						[]any{alSym("l.sub"), alSym("l_0"), []any{alSym("i"), step}},
					},
					[]any{alSym("jump"), alSym("entry"), alSym("r"), alSym("l_next")},
				},
				[]any{alSym("block"), alSym("done"), nil, []any{alSym("ret"), alSym("a1")}},
			},
		},
		[]any{
			[]any{
				fname,
				2,
				64,
				true,
				insts,
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 10, 11},
							[]any{0, 1, alSym("main"), 11, 11},
							[]any{1, 0, alSym("main"), 11, 11},
							[]any{1, 1, alSym("main"), 11, 12},
							[]any{2, 0, alSym("main"), 12, alWrap((ci + 2))},
							[]any{2, 1, alSym("main"), alWrap((ci + 2)), doneI},
							[]any{2, 2, alSym("main"), doneI, doneI},
							[]any{3, 0, alSym("main"), doneI, endI},
						},
						[]any{
							alSym("def"),
							[]any{"a", []any{[]any{alSym("main"), -2, 0}}, "x19"},
							[]any{"p", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"a1", []any{[]any{alSym("main"), -2, 0}}, "x19"},
							[]any{"l_0", []any{[]any{alSym("main"), -2, 0}}, "x24"},
							[]any{"_r5ub_0", []any{[]any{alSym("main"), 10, 0}}, "x24"},
							[]any{"r", []any{[]any{alSym("main"), ci, 0}}, "x0"},
							[]any{"l_next", []any{[]any{alSym("main"), subI, 0}}, "x24"},
						},
						[]any{alSym("use")},
						[]any{alSym("calls"), []any{ci, []any{alSym("air"), 2, 0, alSym("main")}, 1}},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("val")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("val"), alSym("gpr"), 1},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Build an AIR-bound `-v2` dump passing a `gcok`-joined heap pointer in `x24` into a `(fix)` block parameter `tp` across
// a safepoint call, verifying `c0` never upgrades `gcok` to `tag0`.
// local
func xavA64CspC0GcokDump(fname string) []any {
	insts := []any{
		[]any{alSym("lbl"), fname},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("movz"), 16, 2, 0},
		[]any{alSym("stp-off"), 19, 16, 29, -2},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -24},
		[]any{alSym("stur-x"), 24, 29, -40},
		[]any{alSym("mov-rr"), 19, 0},
		[]any{alSym("cbnz"), 2, ".Lb1"},
		[]any{alSym("mov-rr"), 24, 1},
		[]any{alSym("b"), ".Lj1"},
		[]any{alSym("lbl"), ".Lb1"},
		[]any{alSym("mov-rr"), 24, 0},
		[]any{alSym("lbl"), ".Lj1"},
		[]any{alSym("b"), ".Lj2"},
		[]any{alSym("lbl"), ".Lj2"},
		[]any{alSym("mov-rr"), 0, 19},
		[]any{alSym("mov-rr"), 1, 19},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("mov-rr"), 0, 24},
		[]any{alSym("ldur-x"), 19, 29, -16},
		[]any{alSym("ldur-x"), 24, 29, -40},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-c0neg",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{
					[]any{alSym("a"), alSym("val")},
					[]any{alSym("b"), alSym("val")},
					[]any{alSym("c"), alSym("b1")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{
						[]any{alSym("a"), alSym("val")},
						[]any{alSym("b"), alSym("val")},
						[]any{alSym("c"), alSym("b1")},
					},
					[]any{alSym("br"), alSym("c"), alSym("b1"), alSym("b2")},
				},
				[]any{alSym("block"), alSym("b1"), nil, []any{alSym("jump"), alSym("j1"), alSym("a")}},
				[]any{alSym("block"), alSym("b2"), nil, []any{alSym("jump"), alSym("j1"), alSym("b")}},
				[]any{
					alSym("block"),
					alSym("j1"),
					[]any{[]any{alSym("m"), alSym("val")}},
					[]any{alSym("jump"), alSym("j2"), alSym("m")},
				},
				[]any{
					alSym("block"),
					alSym("j2"),
					[]any{[]any{alSym("tp"), alSym("val"), []any{alSym("fix")}}},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("a"), alSym("a")},
					},
					[]any{alSym("ret"), alSym("tp")},
				},
			},
		},
		[]any{
			[]any{
				fname,
				2,
				64,
				true,
				insts,
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 10, 11},
							[]any{2, 0, alSym("main"), 11, 13},
							[]any{1, 0, alSym("main"), 13, 15},
							[]any{3, 0, alSym("main"), 15, 17},
							[]any{4, 0, alSym("main"), 17, 21},
							[]any{4, 1, alSym("main"), 21, 27},
						},
						[]any{
							alSym("def"),
							[]any{"a", []any{[]any{alSym("main"), -2, 0}}, "x19"},
							[]any{"b", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"c", []any{[]any{alSym("main"), -2, 0}}, "x2"},
							[]any{"m", []any{[]any{alSym("main"), -2, 0}}, "x24"},
							[]any{"tp", []any{[]any{alSym("main"), -2, 0}}, "x24"},
							[]any{"r", []any{[]any{alSym("main"), 20, 0}}, "x0"},
						},
						[]any{alSym("use")},
						[]any{alSym("calls"), []any{20, []any{alSym("air"), 4, 0, alSym("main")}, 1}},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("val"), alSym("b1")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("val"), alSym("gpr"), 1},
							[]any{2, alSym("b1"), alSym("gpr"), 2},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Build an AIR-bound AArch64 MIR dump testing two-predecessor `(jump join b)` vs `(jump join (i 40))` with optional reload.
// local
func xavA64CspLitI64Dump(fname string, w int64, reloadP bool) []any {
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-liti64",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{
					[]any{alSym("a"), alSym("val")},
					[]any{alSym("b"), alSym("i64")},
					[]any{alSym("c"), alSym("b1")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{
						[]any{alSym("a"), alSym("val")},
						[]any{alSym("b"), alSym("i64")},
						[]any{alSym("c"), alSym("b1")},
					},
					[]any{alSym("br"), alSym("c"), alSym("b1"), alSym("b2")},
				},
				[]any{alSym("block"), alSym("b1"), nil, []any{alSym("jump"), alSym("join"), alSym("b")}},
				[]any{
					alSym("block"),
					alSym("b2"),
					nil,
					[]any{alSym("jump"), alSym("join"), []any{alSym("i"), 40}},
				},
				[]any{
					alSym("block"),
					alSym("join"),
					[]any{[]any{alSym("p"), alSym("i64")}},
					[]any{alSym("attrs"), alSym("cold")},
					[]any{
						alSym("="),
						[]any{alSym("v"), alSym("val")},
						[]any{alSym("l.fix.word"), alSym("p")},
						[]any{alSym("attr"), alSym("tag0"), true},
					},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("a"), alSym("a")},
					},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			[]any{
				fname,
				2,
				32,
				true,
				[]any{
					[]any{alSym("lbl"), fname},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("cbnz"), 2, ".Lb1"},
					[]any{alSym("lbl"), ".Lb2"},
					[]any{alSym("movz"), 3, w, 0},
					[]any{alSym("b"), ".Ljoin"},
					[]any{alSym("lbl"), ".Lb1"},
					[]any{alSym("mov-rr"), 3, 1},
					[]any{alSym("lbl"), ".Ljoin"},
					[]any{alSym("stur-x"), 3, 29, -24},
					[]any{alSym("mov-rr"), 1, 0},
					[]any{alSym("bl"), "rt_b_cons"},
					func() any { if alTruthy(reloadP) { return []any{alSym("ldur-x"), 3, 29, -24} }; return []any{alSym("movz"), 3, 0, 0} }(),
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("mov-rr"), 0, 3},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 8, 9},
							[]any{2, 0, alSym("main"), 9, 12},
							[]any{1, 0, alSym("main"), 12, 14},
							[]any{3, 0, alSym("main"), 14, 14},
							[]any{3, 1, alSym("main"), 14, 21},
							[]any{3, 2, alSym("main"), 21, 26},
						},
						[]any{
							alSym("def"),
							[]any{"a", []any{[]any{alSym("main"), -2, 0}}, "x0"},
							[]any{"b", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"c", []any{[]any{alSym("main"), -2, 0}}, "x2"},
							[]any{"p", []any{[]any{alSym("main"), -2, 0}}, "x3"},
							[]any{"v", []any{[]any{alSym("main"), -1, 0}}, "=p"},
							[]any{"r", []any{[]any{alSym("main"), 17, 0}}, "x0"},
						},
						[]any{alSym("use")},
						[]any{alSym("calls"), []any{17, []any{alSym("air"), 3, 1, alSym("main")}, 1}},
						[]any{alSym("site"), 17, []any{alSym("plan"), []any{"x3", alSym("val"), -24}}},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("i64"), alSym("b1")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("i64"), alSym("gpr"), 1},
							[]any{2, alSym("b1"), alSym("gpr"), 2},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Build a 2-function AArch64 R1-R4 dump where caller adds 8 to `h`'s return and stores into a GC slot.
// `mode`: `'ok` (fixnum join), `'nonfix` (mixed edge), `'handler` (`(attrs handler)`), `'entry` (entry backedge), `'switch`.
// local
func xavA64R14PhiDump(prefix string, mode AlSym) []any {
	hnm := alCat(prefix, "_h")
	cnm := alCat(prefix, "_c")
	hsym := alSym(hnm)
	hAir := func() any {
		if alEq(mode, alSym("entry")) {
			return []any{
				alSym("func"),
				hsym,
				[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
					[]any{
						alSym("="),
						[]any{alSym("z"), alSym("val")},
						[]any{alSym("h.const"), []any{alSym("i"), 0}},
					},
					[]any{
						alSym("br"),
						alSym("c"),
						[]any{alSym("done")},
						[]any{alSym("entry"), alSym("z"), alSym("c")},
					},
				},
				[]any{alSym("block"), alSym("done"), nil, []any{alSym("ret"), alSym("x")}},
			}
		} else if alEq(mode, alSym("switch")) {
			return []any{
				alSym("func"),
				hsym,
				[]any{
					[]any{alSym("x"), alSym("val"), []any{alSym("fix")}},
					[]any{alSym("y"), alSym("val")},
					[]any{alSym("k"), alSym("i64")},
					[]any{alSym("c"), alSym("b1")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{
						[]any{alSym("x"), alSym("val"), []any{alSym("fix")}},
						[]any{alSym("y"), alSym("val")},
						[]any{alSym("k"), alSym("i64")},
						[]any{alSym("c"), alSym("b1")},
					},
					[]any{alSym("br"), alSym("c"), []any{alSym("join"), alSym("x")}, alSym("swb")},
				},
				[]any{
					alSym("block"),
					alSym("swb"),
					nil,
					[]any{
						alSym("switch"),
						alSym("k"),
						[]any{[]any{[]any{alSym("i"), 1}, []any{alSym("join"), alSym("y")}}},
						[]any{alSym("default"), []any{alSym("join"), alSym("x")}},
					},
				},
				[]any{
					alSym("block"),
					alSym("join"),
					[]any{[]any{alSym("p"), alSym("val")}},
					[]any{alSym("ret"), alSym("p")},
				},
			}
		} else {
			return []any{
				alSym("func"),
				hsym,
				func() any {
					if alEq(mode, alSym("nonfix")) {
						return []any{
							[]any{alSym("x"), alSym("val"), []any{alSym("fix")}},
							[]any{alSym("y"), alSym("val")},
							[]any{alSym("c"), alSym("b1")},
						}
					} else {
						return []any{
							[]any{alSym("x"), alSym("val"), []any{alSym("fix")}},
							[]any{alSym("y"), alSym("val"), []any{alSym("fix")}},
							[]any{alSym("c"), alSym("b1")},
						}
					}
				}(),
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{
						[]any{alSym("x"), alSym("val")},
						[]any{alSym("y"), alSym("val")},
						[]any{alSym("c"), alSym("b1")},
					},
					[]any{
						alSym("br"),
						alSym("c"),
						[]any{alSym("join"), alSym("x")},
						[]any{alSym("join"), alSym("y")},
					},
				},
				func() any {
					if alEq(mode, alSym("handler")) {
						return []any{
							alSym("block"),
							alSym("join"),
							[]any{[]any{alSym("p"), alSym("val")}},
							[]any{alSym("attrs"), alSym("handler")},
							[]any{alSym("ret"), alSym("p")},
						}
					} else {
						return []any{
							alSym("block"),
							alSym("join"),
							[]any{[]any{alSym("p"), alSym("val")}},
							[]any{alSym("ret"), alSym("p")},
						}
					}
				}(),
			}
		}
	}()
	cAir := func() any {
		if alEq(mode, alSym("entry")) {
			return []any{
				alSym("func"),
				alSym(cnm),
				[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call"), []any{alSym("sym"), hsym}, alSym("x"), alSym("c")},
					},
					[]any{alSym("ret"), alSym("r")},
				},
			}
		} else if alEq(mode, alSym("switch")) {
			return []any{
				alSym("func"),
				alSym(cnm),
				[]any{
					[]any{alSym("x"), alSym("val"), []any{alSym("fix")}},
					[]any{alSym("y"), alSym("val")},
					[]any{alSym("k"), alSym("i64")},
					[]any{alSym("c"), alSym("b1")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{
						[]any{alSym("x"), alSym("val"), []any{alSym("fix")}},
						[]any{alSym("y"), alSym("val")},
						[]any{alSym("k"), alSym("i64")},
						[]any{alSym("c"), alSym("b1")},
					},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call"), []any{alSym("sym"), hsym}, alSym("x"), alSym("y"), alSym("k"), alSym("c")},
					},
					[]any{alSym("ret"), alSym("r")},
				},
			}
		} else {
			return []any{
				alSym("func"),
				alSym(cnm),
				[]any{
					[]any{alSym("x"), alSym("val"), []any{alSym("fix")}},
					[]any{alSym("y"), alSym("val")},
					[]any{alSym("c"), alSym("b1")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{
						[]any{alSym("x"), alSym("val"), []any{alSym("fix")}},
						[]any{alSym("y"), alSym("val")},
						[]any{alSym("c"), alSym("b1")},
					},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call"), []any{alSym("sym"), hsym}, alSym("x"), alSym("y"), alSym("c")},
					},
					[]any{alSym("ret"), alSym("r")},
				},
			}
		}
	}()
	return []any{
		alSym("xa-air-a64-mir-dump"),
		"a64-r14-phi",
		nil,
		[]any{alSym("air-module"), alSym("m"), hAir, cAir},
		[]any{
			[]any{hnm, 0, 16, true, []any{[]any{alSym("lbl"), hnm}, []any{alSym("ret")}}, nil},
			[]any{
				cnm,
				2,
				32,
				true,
				[]any{
					[]any{alSym("lbl"), cnm},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), hnm},
					[]any{alSym("add-i"), 1, 0, 8},
					[]any{alSym("stur-x"), 1, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
				nil,
			},
		},
	}
}

// Machine-fault negative with re-derived evidence (`want` the rejecting rule's message).
// local
func xavA64CspMfault(nm string, ngc int64, insts []any, want string) []any {
	return []any{nm, nil, xavA64CspTDump("xfn_cspm", ngc, insts), want}
}

// Negative machine-only fixtures: evidence shape, frame and prologue footprint stores (A-CSP-4).
// local
func xavA64NegCspCasesA() []any {
	f := xavA64CspFTrapu("xfn_cspn")
	ev := xavA64CspTEv(f)
	fm := xavA64CspFTrapu("xfn_cspm")
	pro := func(ins []any) []any {
		return xavA64CspSubst(
			fm,
			[]any{alSym("stp-off"), 17, 17, 29, -6},
			alCons([]any{alSym("stp-off"), 17, 17, 29, -6}, ins),
		)
	}
	return []any{
		[]any{
			"a64-csp-neg-no-ev",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump-v2"),
				"a64-test",
				nil,
				nil,
				[]any{[]any{"xfn_cspn", 5, 80, true, f, nil}},
			},
			"lacks its (ev 1",
		},
		[]any{
			"a64-csp-neg-no-csp-sec",
			nil,
			xavA64CspV2("xfn_cspn", 5, f, []any{alSym("ev"), 1, []any{alSym("tier2-v1")}}),
			"lacks its (csp-v1",
		},
		[]any{
			"a64-csp-neg-unknown-sec",
			nil,
			xavA64CspV2("xfn_cspn", 5, f, append(ev, []any{[]any{alSym("bogus-v9")}})),
			"unknown evidence section",
		},
		[]any{
			"a64-csp-neg-imap-claim",
			nil,
			xavA64CspV2(
				"xfn_cspn",
				5,
				f,
				xavA64CspMapSec(
					ev,
					func(s []any) []any {
						return xavA64CspSubst(
							s,
							[]any{alSym("imap")},
							[]any{[]any{alSym("imap"), []any{alSym("fn"), "f"}, []any{0, 0, alSym("main"), 0, 1}}},
						)
					},
				),
			),
			"bindings in a dump without AIR-L",
		},
		[]any{
			"a64-csp-neg-site-no-air",
			nil,
			xavA64CspV2(
				"xfn_cspn",
				5,
				f,
				xavA64CspMapSec(
					ev,
					func(s []any) []any {
						return append(s, []any{[]any{alSym("site"), 24, []any{alSym("plan")}}})
					},
				),
			),
			"site record on a noreturn trap call",
		},
		[]any{
			"a64-csp-neg-use-claim",
			nil,
			xavA64CspV2(
				"xfn_cspn",
				5,
				f,
				xavA64CspMapSec(
					ev,
					func(s []any) []any {
						return xavA64CspSubst(s, []any{alSym("use")}, []any{[]any{alSym("use"), []any{alSym("x")}}})
					},
				),
			),
			"malformed (csp-v1",
		},
		[]any{
			"a64-csp-neg-delete-call",
			nil,
			xavA64CspV2(
				"xfn_cspn",
				5,
				f,
				xavA64CspMapSec(
					ev,
					func(s []any) []any {
						return xavA64CspSubst(s, nth(6, s), []any{[]any{alSym("calls")}})
					},
				),
			),
			"has no call record",
		},
		[]any{
			"a64-csp-neg-pend",
			nil,
			xavA64CspV2(
				"xfn_cspn",
				5,
				f,
				xavA64CspMapSec(
					ev,
					func(s []any) []any {
						return alCons(nth(0, s), alCons(nth(1, s), alCons(3, xavA64CspDropN(s, 3))))
					},
				),
			),
			"differs from the prologue",
		},
		[]any{
			"a64-csp-neg-ngc",
			nil,
			xavA64CspV2("xfn_cspn", 4, f, ev),
			"differs from the entry's counted slots",
		},
		xavA64CspMfault(
			"a64-csp-neg-pro-stur-d",
			5,
			pro([]any{[]any{alSym("stur-d"), 8, 29, -24}}),
			"raw, FP or non-root word",
		),
		xavA64CspMfault(
			"a64-csp-neg-pro-stp-d",
			5,
			pro([]any{[]any{alSym("stp-d-off"), 8, 9, 29, -4}}),
			"raw, FP or non-root word",
		),
		xavA64CspMfault(
			"a64-csp-neg-pro-x23",
			5,
			pro([]any{[]any{alSym("stur-x"), 23, 29, -24}}),
			"raw, FP or non-root word",
		),
		xavA64CspMfault(
			"a64-csp-neg-pro-xzr",
			5,
			pro([]any{[]any{alSym("stur-x"), 31, 29, -48}}),
			"raw, FP or non-root word",
		),
		xavA64CspMfault(
			"a64-csp-neg-prologue-count",
			5,
			xavA64CspSubst(fm, []any{alSym("movz"), 16, 5, 0}, []any{[]any{alSym("movz"), 16, 2, 0}}),
			"differs from the entry's counted slots",
		),
	}
}

// Negative machine-only fixtures: body stores through x29-derived registers, the count header, raw words in GC slots
// and clobbered scratch reads (A-CSP-4/6).
// local
func xavA64NegCspCasesB() []any {
	bd := func(ins []any) []any {
		return xavA64CspFBody("xfn_cspm", ins)
	}
	return []any{
		xavA64CspMfault(
			"a64-csp-neg-str-d-top",
			5,
			bd([]any{[]any{alSym("stur-d"), 0, 29, -16}}),
			"into the GC slot footprint",
		),
		xavA64CspMfault(
			"a64-csp-neg-str-d-bottom",
			5,
			bd([]any{[]any{alSym("stur-d"), 0, 29, -48}}),
			"into the GC slot footprint",
		),
		xavA64CspMfault(
			"a64-csp-neg-str-w-slot",
			5,
			bd([]any{[]any{alSym("stur-w"), 3, 29, -40}}),
			"into the GC slot footprint",
		),
		xavA64CspMfault(
			"a64-csp-neg-hdr-store",
			5,
			bd([]any{[]any{alSym("stur-x"), 2, 29, -8}}),
			"store to the count header",
		),
		xavA64CspMfault(
			"a64-csp-neg-mov-x29-d",
			5,
			bd([]any{[]any{alSym("mov-rr"), 8, 29}, []any{alSym("stur-d"), 0, 8, -16}}),
			"into the GC slot footprint",
		),
		xavA64CspMfault(
			"a64-csp-neg-sub-i-x29-d",
			5,
			bd([]any{[]any{alSym("sub-i"), 8, 29, 16}, []any{alSym("stur-d"), 0, 8, 0}}),
			"into the GC slot footprint",
		),
		xavA64CspMfault(
			"a64-csp-neg-sub-r-hdr",
			5,
			bd([]any{
				[]any{alSym("movz"), 17, 8, 0},
				[]any{alSym("sub-r"), 17, 29, 17},
				[]any{alSym("stur-x"), 0, 17, 0},
			}),
			"store to the count header",
		),
		xavA64CspMfault(
			"a64-csp-neg-sub-i12-slot",
			5,
			bd([]any{
				[]any{alSym("sub-i12"), 17, 29, 1},
				[]any{alSym("add-i"), 17, 17, 4080},
				[]any{alSym("stur-d"), 0, 17, 0},
			}),
			"into the GC slot footprint",
		),
		xavA64CspMfault(
			"a64-csp-neg-sub-r-unknown",
			5,
			bd([]any{[]any{alSym("sub-r"), 17, 29, 9}, []any{alSym("stur-x"), 0, 17, 0}}),
			"unknown-offset",
		),
		xavA64CspMfault(
			"a64-csp-neg-clob-into-slot",
			5,
			xavA64CspFCall("xfn_cspm", []any{[]any{alSym("stur-x"), 9, 29, -24}}),
			"a clobbered register",
		),
		xavA64CspMfault(
			"a64-csp-neg-x16-after-call",
			5,
			xavA64CspFCall("xfn_cspm", []any{[]any{alSym("mov-rr"), 3, 16}}),
			"x16 read after a call",
		),
		xavA64CspMfault(
			"a64-csp-neg-x16-fallthrough-lbl",
			5,
			xavA64CspFCall("xfn_cspm", []any{[]any{alSym("lbl"), 99}, []any{alSym("mov-rr"), 3, 16}}),
			"x16 read after a call",
		),
		xavA64CspMfault(
			"a64-csp-neg-x9-after-call",
			5,
			xavA64CspFCall("xfn_cspm", []any{[]any{alSym("mov-rr"), 3, 9}}),
			"x9 read after a call",
		),
	}
}

// Negatives over the trap fixtures: forwarding-trap and noreturn-trap origins must match their machine shapes.
// local
func xavA64NegCspCasesC() []any {
	tu := xavA64CspFTrapu("xfn_cspt")
	dv := xavA64CspFDiv("xfn_cspt")
	evTu := xavA64CspTEv(tu)
	evDv := xavA64CspTEv(dv)
	ab := xavA64CspFCall("xfn_cspt", nil)
	cs := func(ev []any, c []any) []any {
		return xavA64CspMapSec(
			ev,
			func(s []any) []any {
				return xavA64CspSubst(s, nth(6, s), c)
			},
		)
	}
	return []any{
		[]any{
			"a64-csp-neg-trap-user-as-trap",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				5,
				tu,
				cs(evTu, []any{[]any{alSym("calls"), []any{24, []any{alSym("rt"), alSym("trap")}, 0}}}),
			),
			"does not match its machine shape",
		},
		[]any{
			"a64-csp-neg-trap-user-brk",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				5,
				xavA64CspSubst(
					tu,
					[]any{alSym("movz"), 16, 7, 0},
					[]any{[]any{alSym("brk"), 0}, []any{alSym("movz"), 16, 7, 0}},
				),
				evTu,
			),
			"does not match its machine shape",
		},
		[]any{
			"a64-csp-neg-trap-user-no-ret",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				5,
				xavA64CspSubst(
					tu,
					[]any{alSym("lbl"), 10},
					[]any{[]any{alSym("lbl"), 10}, []any{alSym("b"), 10}},
				),
				evTu,
			),
			"does not match its machine shape",
		},
		[]any{
			"a64-csp-neg-trap-user-bne-target",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				5,
				xavA64CspSubst(
					xavA64CspSubst(tu, []any{alSym("bcond"), "ne", 10}, []any{[]any{alSym("bcond"), "ne", 11}}),
					[]any{alSym("lbl"), 10},
					[]any{[]any{alSym("lbl"), 10}, []any{alSym("lbl"), 11}},
				),
				evTu,
			),
			"does not match its machine shape",
		},
		[]any{
			"a64-csp-neg-trap-user-no-forward",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				5,
				xavA64CspSubst(tu, []any{alSym("str-x"), 16, 28, 224}, []any{[]any{alSym("nop")}}),
				evTu,
			),
			"does not match its machine shape",
		},
		[]any{
			"a64-csp-neg-air-rt-b-error-as-trap-user",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				5,
				ab,
				cs(xavA64CspTEv(ab), []any{[]any{alSym("calls"), []any{24, []any{alSym("rt"), alSym("trap-user")}, 0}}}),
			),
			"does not match its machine shape",
		},
		[]any{
			"a64-csp-neg-div-trap-as-call",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				0,
				dv,
				cs(evDv, []any{
					[]any{
						alSym("calls"),
						[]any{16, []any{alSym("call"), "rt_div_zero"}, 1},
						[]any{21, []any{alSym("rt"), alSym("trap")}, 0},
					},
				}),
			),
			"does not match its machine shape",
		},
		[]any{
			"a64-csp-neg-div-trap-as-trap-user",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				0,
				dv,
				cs(evDv, []any{
					[]any{
						alSym("calls"),
						[]any{16, []any{alSym("rt"), alSym("trap-user")}, 0},
						[]any{21, []any{alSym("rt"), alSym("trap")}, 0},
					},
				}),
			),
			"does not match its machine shape",
		},
		[]any{
			"a64-csp-neg-sp-bit",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				5,
				ab,
				cs(xavA64CspTEv(ab), []any{[]any{alSym("calls"), []any{24, []any{alSym("call"), "rt_b_error"}, 0}}}),
			),
			"recorded safepoint bit",
		},
		[]any{
			"a64-csp-neg-dup-call",
			nil,
			xavA64CspV2(
				"xfn_cspt",
				5,
				ab,
				cs(xavA64CspTEv(ab), []any{
					[]any{
						alSym("calls"),
						[]any{24, []any{alSym("call"), "rt_b_error"}, 1},
						[]any{24, []any{alSym("call"), "rt_b_error"}, 1},
					},
				}),
			),
			"duplicate call record",
		},
	}
}

// Build an unprivileged AIR-bound AArch64 MIR dump with one function `fname` and instruction list `insts`.
// local
func xavA64L2AirDump(fname string, insts []any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"l2-neg",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{[]any{alSym("a"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("b0"),
					[]any{[]any{alSym("a"), alSym("val")}},
					[]any{alSym("ret"), alSym("a")},
				},
			},
		},
		[]any{[]any{fname, 0, 16, true, insts, nil, []any{alSym("ev"), 1}}},
	}
}

// L2-Opus (privileged D4a/system opcodes in unprivileged AArch64 AIR-bound MIR) and L1-Opus (large rt_alloc > 32768 B).
// local
func xavA64NegL2Cases() []any {
	return []any{
		[]any{
			"l2-neg-a64-unpriv-air-msr",
			nil,
			xavA64L2AirDump(
				"xfn_a64l2_1",
				[]any{
					[]any{alSym("lbl"), "xfn_a64l2_1"},
					[]any{alSym("msr-sysreg"), 0, 24345},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_a64l2_1@1: forbidden privileged/system instruction in unprivileged AIR-bound MIR: msr-sysreg",
		},
		[]any{
			"l2-neg-a64-unpriv-air-dc-ivac",
			nil,
			xavA64L2AirDump(
				"xfn_a64l2_2",
				[]any{
					[]any{alSym("lbl"), "xfn_a64l2_2"},
					[]any{alSym("dc-ivac"), 0},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_a64l2_2@1: forbidden privileged/system instruction in unprivileged AIR-bound MIR: dc-ivac",
		},
		[]any{
			"l2-neg-a64-unpriv-air-wfi-dead",
			nil,
			xavA64L2AirDump(
				"xfn_a64l2_3",
				[]any{
					[]any{alSym("lbl"), "xfn_a64l2_3"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("wfi")},
				},
			),
			"xfn_a64l2_3@3: forbidden privileged/system instruction in unprivileged AIR-bound MIR: wfi",
		},
		[]any{
			"l1-neg-a64-x27-large-rt-alloc",
			nil,
			xavA64CspTDump(
				"xfn_a64l1_1",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_a64l1_1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("movz"), 0, 16, 1},
					[]any{alSym("bl"), "rt_alloc"},
					[]any{alSym("add-i"), 27, 0, 8},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"xfn_a64l1_1@6: unaligned or unchecked batch bump on x27 after rt_alloc",
		},
		[]any{
			"a64-neg-x27-unbounded-add-r",
			nil,
			xavA64CspTDump(
				"xfn_x27_n1",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_n1"},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Lslow"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lslow"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_n1@4: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-neg-const-add-r",
			nil,
			xavA64CspTDump(
				"xfn_x27_n2",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_n2"},
					[]any{alSym("movn"), 1, 7, 0},
					[]any{alSym("add-r"), 16, 27, 1},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Lslow"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lslow"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_n2@5: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-unaligned-add-i",
			nil,
			xavA64CspTDump(
				"xfn_x27_n3",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_n3"},
					[]any{alSym("add-i"), 16, 27, 3},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Lslow"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lslow"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_n3@4: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-bounded-unaligned-add-r",
			nil,
			xavA64CspTDump(
				"xfn_x27_n4",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_n4"},
					[]any{alSym("movz"), 16, 8192, 1},
					[]any{alSym("cmp-r"), 0, 16},
					[]any{alSym("bcond"), "hi", ".Lslow"},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Lslow"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lslow"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_n4@7: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-stale-hp-pre-across-call",
			nil,
			xavA64CspTDump(
				"xfn_x27_n6",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_n6"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("stp-off"), 19, 20, 31, 0},
					[]any{alSym("add-i"), 19, 27, 16},
					[]any{alSym("movz"), 0, 16, 0},
					[]any{alSym("bl"), "rt_alloc"},
					[]any{alSym("cmp-r"), 19, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 19},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("ldp-off"), 19, 20, 31, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_n6@10: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-stale-dyn-hp-pre-across-call",
			nil,
			xavA64CspTDump(
				"xfn_x27_n7",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_n7"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("stp-off"), 19, 20, 31, 0},
					[]any{alSym("movz"), 16, 64, 0},
					[]any{alSym("cmp-r"), 0, 16},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("and-bm"), 0, 0, 61, 60},
					[]any{alSym("add-r"), 19, 27, 0},
					[]any{alSym("movz"), 0, 16, 0},
					[]any{alSym("bl"), "rt_alloc"},
					[]any{alSym("cmp-r"), 19, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 19},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("ldp-off"), 19, 20, 31, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_n7@14: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-stale-hp-cand-across-call",
			nil,
			xavA64CspTDump(
				"xfn_x27_n8",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_n8"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("stp-off"), 19, 20, 31, 0},
					[]any{alSym("add-i"), 19, 27, 16},
					[]any{alSym("cmp-r"), 19, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("movz"), 0, 16, 0},
					[]any{alSym("bl"), "rt_alloc"},
					[]any{alSym("mov-rr"), 27, 19},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("ldp-off"), 19, 20, 31, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_n8@10: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-aligned-unbounded-add-r",
			nil,
			xavA64CspTDump(
				"xfn_x27_n5",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_n5"},
					[]any{alSym("and-bm"), 0, 0, 61, 60},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Lslow"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lslow"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_n5@5: corrupted heap pointer x27",
		},
		[]any{
			"t2-neg-a64-raw-mv-stur-tc216",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump-v2"),
				"a64-t2",
				nil,
				[]any{
					alSym("air-module"),
					"m",
					[]any{
						alSym("func"),
						"f_rmv",
						[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("y"), alSym("val")}},
						alSym("->"),
						[]any{alSym("val"), alSym("val")},
						[]any{alSym("attrs"), []any{alSym("conv"), alSym("raw-mv")}},
						[]any{
							alSym("block"),
							alSym("entry"),
							[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("y"), alSym("val")}},
							[]any{alSym("ret"), alSym("x"), alSym("y")},
						},
					},
				},
				[]any{
					[]any{
						"xfn_f_rmv",
						0,
						16,
						nil,
						[]any{
							[]any{alSym("lbl"), "xfn_f_rmv"},
							[]any{alSym("stur-x"), 31, 28, 216},
							[]any{alSym("ret")},
						},
						nil,
						[]any{
							alSym("ev"),
							1,
							[]any{
								alSym("csp-v1"),
								0,
								-1,
								[]any{alSym("imap"), []any{alSym("fn"), "f_rmv"}, []any{0, 0, alSym("main"), 1, 3}},
								[]any{
									alSym("def"),
									[]any{"x", []any{[]any{alSym("main"), -2, 0}}, "x0"},
									[]any{"y", []any{[]any{alSym("main"), -2, 0}}, "x1"},
								},
								[]any{alSym("use")},
								[]any{alSym("calls")},
							},
							[]any{alSym("air-fn"), "f_rmv"},
							[]any{
								alSym("tier2-v1"),
								[]any{
									alSym("sig"),
									[]any{alSym("params"), alSym("val"), alSym("val")},
									[]any{alSym("rets"), alSym("val"), alSym("val")},
									[]any{alSym("raw-mv")},
								},
								[]any{
									alSym("layout"),
									[]any{0, alSym("val"), alSym("gpr"), 0},
									[]any{1, alSym("val"), alSym("gpr"), 1},
								},
								0,
								0,
								[]any{alSym("entry-copy"), 0, 0},
								[]any{alSym("calls")},
							},
						},
					},
				},
			},
			"xfn_f_rmv@1: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)",
		},
	}
}

// Pin fixtures for AArch64 x27 bump bounds/alignment/merge, raw-mv TC with call, and non-x28 TC copy stores.
// local
func xavA64NegX27PinCases() []any {
	return []any{
		[]any{
			"a64-neg-x27-cmp-r-signed-gt",
			nil,
			xavA64CspTDump(
				"xfn_x27_c04",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_c04"},
					[]any{alSym("movz"), 16, 64, 0},
					[]any{alSym("cmp-r"), 0, 16},
					[]any{alSym("bcond"), "gt", ".Ls"},
					[]any{alSym("and-bm"), 0, 0, 61, 60},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_c04@8: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-cmp-r-1g-hi",
			nil,
			xavA64CspTDump(
				"xfn_x27_h02",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h02"},
					[]any{alSym("movz"), 16, 16384, 1},
					[]any{alSym("cmp-r"), 0, 16},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("and-bm"), 0, 0, 61, 60},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h02@8: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-cmp-r-flag-collision",
			nil,
			xavA64CspTDump(
				"xfn_x27_c02",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_c02"},
					[]any{alSym("movz"), 16, 4, 0},
					[]any{alSym("movk"), 16, 32768, 1},
					[]any{alSym("cmp-r"), 0, 16},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("and-bm"), 0, 0, 61, 60},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_c02@9: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-const-unaligned-add-r",
			nil,
			xavA64CspTDump(
				"xfn_x27_h04",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h04"},
					[]any{alSym("movz"), 1, 12, 0},
					[]any{alSym("add-r"), 16, 27, 1},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h04@5: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-chain-unaligned-step",
			nil,
			xavA64CspTDump(
				"xfn_x27_h10",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h10"},
					[]any{alSym("add-i"), 16, 27, 8},
					[]any{alSym("add-i"), 17, 16, 7},
					[]any{alSym("cmp-r"), 17, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 17},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h10@5: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-aligned-plus-add-i4",
			nil,
			xavA64CspTDump(
				"xfn_x27_h12",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h12"},
					[]any{alSym("movz"), 16, 64, 0},
					[]any{alSym("and-bm"), 0, 0, 61, 60},
					[]any{alSym("add-i"), 0, 0, 4},
					[]any{alSym("cmp-r"), 0, 16},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h12@9: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-ubfm-lsl2",
			nil,
			xavA64CspTDump(
				"xfn_x27_h14",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h14"},
					[]any{alSym("movz"), 16, 64, 0},
					[]any{alSym("cmp-r"), 0, 16},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("ubfm"), 0, 0, 62, 61},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h14@8: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-movrr-unaligned",
			nil,
			xavA64CspTDump(
				"xfn_x27_h15",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h15"},
					[]any{alSym("add-i"), 17, 27, 8},
					[]any{alSym("mov-rr"), 1, 0},
					[]any{alSym("movz"), 16, 64, 0},
					[]any{alSym("cmp-r"), 1, 16},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("add-r"), 16, 27, 1},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h15@9: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-andbm-lowmask",
			nil,
			xavA64CspTDump(
				"xfn_x27_h16",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h16"},
					[]any{alSym("add-i"), 17, 27, 8},
					[]any{alSym("and-bm"), 0, 0, 0, 5},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h16@6: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-aligned-then-ldrb",
			nil,
			xavA64CspTDump(
				"xfn_x27_h17",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h17"},
					[]any{alSym("add-i"), 17, 27, 8},
					[]any{alSym("and-bm"), 0, 0, 61, 60},
					[]any{alSym("ldr-b"), 0, 1, 0},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h17@7: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-merge-nonempty-align",
			nil,
			xavA64CspTDump(
				"xfn_x27_h18",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h18"},
					[]any{alSym("add-i"), 17, 27, 8},
					[]any{alSym("and-bm"), 1, 1, 61, 60},
					[]any{alSym("movz"), 16, 64, 0},
					[]any{alSym("cmp-r"), 0, 16},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("cbz"), 2, ".Lj"},
					[]any{alSym("and-bm"), 0, 0, 61, 60},
					[]any{alSym("lbl"), ".Lj"},
					[]any{alSym("add-r"), 16, 27, 0},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h18@12: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-merge-left-delta",
			nil,
			xavA64CspTDump(
				"xfn_x27_h19",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h19"},
					[]any{alSym("cbz"), 2, ".La"},
					[]any{alSym("add-i"), 16, 27, 8},
					[]any{alSym("b"), ".Lj"},
					[]any{alSym("lbl"), ".La"},
					[]any{alSym("add-i"), 17, 27, 8},
					[]any{alSym("sub-i"), 16, 27, 64},
					[]any{alSym("lbl"), ".Lj"},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h19@10: corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-x27-merge-right-delta",
			nil,
			xavA64CspTDump(
				"xfn_x27_h19b",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_x27_h19b"},
					[]any{alSym("cbz"), 2, ".La"},
					[]any{alSym("add-i"), 17, 27, 8},
					[]any{alSym("sub-i"), 16, 27, 64},
					[]any{alSym("b"), ".Lj"},
					[]any{alSym("lbl"), ".La"},
					[]any{alSym("add-i"), 16, 27, 8},
					[]any{alSym("lbl"), ".Lj"},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Ls"},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ls"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_x27_h19b@10: corrupted heap pointer x27",
		},
		[]any{
			"t2-neg-a64-raw-mv-xzr216-with-call",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump-v2"),
				"a64-t2",
				nil,
				[]any{
					alSym("air-module"),
					"m",
					[]any{
						alSym("func"),
						"f_rmv2",
						[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("y"), alSym("val")}},
						alSym("->"),
						[]any{alSym("val"), alSym("val")},
						[]any{alSym("attrs"), []any{alSym("conv"), alSym("raw-mv")}},
						[]any{
							alSym("block"),
							alSym("entry"),
							[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("y"), alSym("val")}},
							[]any{alSym("ret"), alSym("x"), alSym("y")},
						},
					},
				},
				[]any{
					[]any{
						"xfn_f_rmv2",
						0,
						16,
						nil,
						[]any{
							[]any{alSym("lbl"), "xfn_f_rmv2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stur-x"), 31, 28, 216},
							[]any{alSym("movz"), 0, 16, 0},
							[]any{alSym("bl"), "rt_alloc"},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("movz"), 1, 7, 0},
							[]any{alSym("add-i"), 31, 31, 16},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
						nil,
						[]any{
							alSym("ev"),
							1,
							[]any{
								alSym("csp-v1"),
								0,
								-1,
								[]any{alSym("imap"), []any{alSym("fn"), "f_rmv2"}, []any{0, 0, alSym("main"), 1, 12}},
								[]any{
									alSym("def"),
									[]any{"x", []any{[]any{alSym("main"), -2, 0}}, "x0"},
									[]any{"y", []any{[]any{alSym("main"), -2, 0}}, "x1"},
								},
								[]any{alSym("use")},
								[]any{alSym("calls"), []any{6, []any{alSym("rt"), alSym("alloc")}, 1}},
							},
							[]any{alSym("air-fn"), "f_rmv2"},
							[]any{
								alSym("tier2-v1"),
								[]any{
									alSym("sig"),
									[]any{alSym("params"), alSym("val"), alSym("val")},
									[]any{alSym("rets"), alSym("val"), alSym("val")},
									[]any{alSym("raw-mv")},
								},
								[]any{
									alSym("layout"),
									[]any{0, alSym("val"), alSym("gpr"), 0},
									[]any{1, alSym("val"), alSym("gpr"), 1},
								},
								0,
								0,
								[]any{alSym("entry-copy"), 0, 0},
								[]any{alSym("calls")},
							},
						},
					},
				},
			},
			"xfn_f_rmv2@4: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)",
		},
		[]any{
			"t2-neg-a64-raw-mv-tc232-copy",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump-v2"),
				"a64-t2",
				nil,
				[]any{
					alSym("air-module"),
					"m",
					[]any{
						alSym("func"),
						"f_rmv3",
						[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("y"), alSym("val")}},
						alSym("->"),
						[]any{alSym("val"), alSym("val")},
						[]any{alSym("attrs"), []any{alSym("conv"), alSym("raw-mv")}},
						[]any{
							alSym("block"),
							alSym("entry"),
							[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("y"), alSym("val")}},
							[]any{alSym("ret"), alSym("x"), alSym("y")},
						},
					},
				},
				[]any{
					[]any{
						"xfn_f_rmv3",
						0,
						16,
						nil,
						[]any{
							[]any{alSym("lbl"), "xfn_f_rmv3"},
							[]any{alSym("add-i"), 5, 28, 232},
							[]any{alSym("stur-x"), 31, 5, 0},
							[]any{alSym("ret")},
						},
						nil,
						[]any{
							alSym("ev"),
							1,
							[]any{
								alSym("csp-v1"),
								0,
								-1,
								[]any{alSym("imap"), []any{alSym("fn"), "f_rmv3"}, []any{0, 0, alSym("main"), 1, 4}},
								[]any{
									alSym("def"),
									[]any{"x", []any{[]any{alSym("main"), -2, 0}}, "x0"},
									[]any{"y", []any{[]any{alSym("main"), -2, 0}}, "x1"},
								},
								[]any{alSym("use")},
								[]any{alSym("calls")},
							},
							[]any{alSym("air-fn"), "f_rmv3"},
							[]any{
								alSym("tier2-v1"),
								[]any{
									alSym("sig"),
									[]any{alSym("params"), alSym("val"), alSym("val")},
									[]any{alSym("rets"), alSym("val"), alSym("val")},
									[]any{alSym("raw-mv")},
								},
								[]any{
									alSym("layout"),
									[]any{0, alSym("val"), alSym("gpr"), 0},
									[]any{1, alSym("val"), alSym("gpr"), 1},
								},
								0,
								0,
								[]any{alSym("entry-copy"), 0, 0},
								[]any{alSym("calls")},
							},
						},
					},
				},
			},
			"xfn_f_rmv3@2: raw-mv function must not write TC mv-count/mv-marker/mv-roots through non-x28 TC copy [x28 + 232]",
		},
		[]any{
			"t2-neg-a64-raw-mv-tc240-strx-copy",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump-v2"),
				"a64-t2",
				nil,
				[]any{
					alSym("air-module"),
					"m",
					[]any{
						alSym("func"),
						"f_rmv4",
						[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("y"), alSym("val")}},
						alSym("->"),
						[]any{alSym("val"), alSym("val")},
						[]any{alSym("attrs"), []any{alSym("conv"), alSym("raw-mv")}},
						[]any{
							alSym("block"),
							alSym("entry"),
							[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("y"), alSym("val")}},
							[]any{alSym("ret"), alSym("x"), alSym("y")},
						},
					},
				},
				[]any{
					[]any{
						"xfn_f_rmv4",
						0,
						16,
						nil,
						[]any{
							[]any{alSym("lbl"), "xfn_f_rmv4"},
							[]any{alSym("add-i"), 5, 28, 8},
							[]any{alSym("str-x"), 0, 5, 240},
							[]any{alSym("ret")},
						},
						nil,
						[]any{
							alSym("ev"),
							1,
							[]any{
								alSym("csp-v1"),
								0,
								-1,
								[]any{alSym("imap"), []any{alSym("fn"), "f_rmv4"}, []any{0, 0, alSym("main"), 1, 4}},
								[]any{
									alSym("def"),
									[]any{"x", []any{[]any{alSym("main"), -2, 0}}, "x0"},
									[]any{"y", []any{[]any{alSym("main"), -2, 0}}, "x1"},
								},
								[]any{alSym("use")},
								[]any{alSym("calls")},
							},
							[]any{alSym("air-fn"), "f_rmv4"},
							[]any{
								alSym("tier2-v1"),
								[]any{
									alSym("sig"),
									[]any{alSym("params"), alSym("val"), alSym("val")},
									[]any{alSym("rets"), alSym("val"), alSym("val")},
									[]any{alSym("raw-mv")},
								},
								[]any{
									alSym("layout"),
									[]any{0, alSym("val"), alSym("gpr"), 0},
									[]any{1, alSym("val"), alSym("gpr"), 1},
								},
								0,
								0,
								[]any{alSym("entry-copy"), 0, 0},
								[]any{alSym("calls")},
							},
						},
					},
				},
			},
			"xfn_f_rmv4@2: raw-mv function must not write TC mv-count/mv-marker/mv-roots through non-x28 TC copy [x28 + 248]",
		},
	}
}

// Helper building a `-v1` AArch64 MIR dump with explicit `ngc` so `xav-a64-gc-r14-verify-mod` is exercised directly.
// local
func xavA64R14V1(fname string, ngc int64, insts []any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump"),
		"a64-test",
		nil,
		nil,
		[]any{[]any{fname, ngc, 64, true, insts}},
	}
}

// P9-2 AArch64 GC-root value-kind R1-R4 negative fault-injection fixtures (13 cases covering R1, R2, R3, R4).
// local
func xavA64NegGcR14Cases() []any {
	return []any{
		[]any{
			"a64-r14-neg-r1-uninit-slot",
			nil,
			xavA64CspTDump(
				"xfn_r14n1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-raw-alu-slot",
			nil,
			xavA64CspTDump(
				"xfn_r14n2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("add-i"), 1, 0, 1},
					[]any{alSym("stur-x"), 1, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-raw-x19",
			nil,
			xavA64CspTDump(
				"xfn_r14n3",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n3"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("sbfm"), 19, 0, 3, 63},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-fmov-x20",
			nil,
			xavA64CspTDump(
				"xfn_r14n4",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n4"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 20, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("fmov-xd"), 20, 0},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 20, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x20",
		},
		[]any{
			"a64-r14-neg-r1-raw-stack-smuggle",
			nil,
			xavA64CspTDump(
				"xfn_r14n5",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n5"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 48},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("add-i"), 1, 0, 1},
					[]any{alSym("stur-x"), 1, 29, -32},
					[]any{alSym("ldur-x"), 2, 29, -32},
					[]any{alSym("stur-x"), 2, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r3-post-call-scratch",
			nil,
			xavA64CspTDump(
				"xfn_r14n6",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n6"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("stur-x"), 1, 29, -24},
					[]any{alSym("movz"), 1, 7, 0},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r2-fp-in-gc-slot",
			nil,
			xavA64R14V1(
				"xfn_r14n7",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n7"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("str-d"), 0, 31, 8},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R2 violation: unboxed float/narrow write",
		},
		[]any{
			"a64-r14-neg-r2-simd-in-gc-slot",
			nil,
			xavA64R14V1(
				"xfn_r14n8",
				3,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n8"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 48},
					[]any{alSym("movz"), 16, 3, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stp-off"), 16, 16, 29, -4},
					[]any{alSym("str-q"), 0, 31, 16},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R2 violation: unboxed SIMD write",
		},
		[]any{
			"a64-r14-neg-r2-narrow-in-gc-slot",
			nil,
			xavA64R14V1(
				"xfn_r14n9",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n9"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("str-w"), 0, 31, 8},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R2 violation: unboxed float/narrow write",
		},
		[]any{
			"a64-r14-neg-r3-corrupt-hdr",
			nil,
			xavA64R14V1(
				"xfn_r14n10",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n10"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("str-x"), 0, 31, 24},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R3/R4 violation: non-constant or invalid GC frame header",
		},
		[]any{
			"a64-r14-neg-r4-missing-hdr",
			nil,
			xavA64R14V1(
				"xfn_r14n11",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n11"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R4 violation: GC-capable call rt_b_cons without counted frame header",
		},
		[]any{
			"a64-r14-neg-r4-hdr-too-small",
			nil,
			xavA64R14V1(
				"xfn_r14n12",
				3,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n12"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 48},
					[]any{alSym("movz"), 16, 1, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R4 violation: GC frame header count N=1 < required 3",
		},
		[]any{
			"a64-r14-neg-r4-csroot-in-raw",
			nil,
			xavA64R14V1(
				"xfn_r14n13",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n13"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 48},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stur-x"), 16, 29, -8},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stp-off"), 16, 16, 29, -3},
					[]any{alSym("stur-x"), 19, 29, -32},
					[]any{alSym("mov-rr"), 19, 0},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -32},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R4 violation: modified callee-saved GC root reg x19 not saved in counted GC slot",
		},
		[]any{
			"a64-r14-neg-r1-unguarded-param-add",
			nil,
			xavA64R14V1(
				"xfn_r14n14",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n14"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("add-r"), 1, 0, 0},
					[]any{alSym("stur-x"), 1, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-unrelated-cbz-tst",
			nil,
			xavA64R14V1(
				"xfn_r14n15",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n15"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 8, 1, 0},
					[]any{alSym("movz"), 1, 0, 0},
					[]any{alSym("tst-bm"), 8, 0, 2},
					[]any{alSym("cbz"), 1, ".Ltaken"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Ltaken"},
					[]any{alSym("stur-x"), 8, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r2-unaligned-stur-gc",
			nil,
			xavA64R14V1(
				"xfn_r14n16",
				3,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n16"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 48},
					[]any{alSym("movz"), 16, 3, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stp-off"), 16, 16, 29, -4},
					[]any{alSym("movz"), 8, 1, 0},
					[]any{alSym("stur-x"), 8, 29, -31},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R2/R3 violation: unaligned store (stur-x) overlaps GC-root or header slots",
		},
		[]any{
			"a64-r14-neg-r4-uncounted-csroot",
			nil,
			xavA64R14V1(
				"xfn_r14n17",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n17"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("stur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 19, 0},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R4 violation: modified callee-saved GC root reg x19 not saved in counted GC slot",
		},
		[]any{
			"a64-r14-neg-r2-movrr-fp-alias",
			nil,
			xavA64R14V1(
				"xfn_r14n18",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n18"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("mov-rr"), 8, 29},
					[]any{alSym("stur-d"), 0, 8, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R2 violation: unboxed float/narrow write",
		},
	}
}

// Extra P9-2 R1-R4 negative fixtures pinning strict pfix closure on ubfm/lslv/madd/and-r-lsl & killed mod-8 aliases.
// local
func xavA64NegGcR14CasesB() []any {
	return []any{
		[]any{
			"a64-r14-neg-r1-copied-fp-alias-kill",
			nil,
			xavA64CspTDump(
				"xfn_r14n5b",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n5b"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("stur-x"), 0, 29, -24},
					[]any{alSym("ldur-x"), 10, 29, -24},
					[]any{alSym("mov-rr"), 11, 29},
					[]any{alSym("movz"), 12, 7, 0},
					[]any{alSym("stur-x"), 12, 11, -24},
					[]any{alSym("tst-bm"), 10, 0, 2},
					[]any{alSym("bcond"), "ne", 1},
					[]any{alSym("ldur-x"), 13, 29, -24},
					[]any{alSym("ubfm"), 13, 13, 63, 62},
					[]any{alSym("stur-x"), 13, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), 1},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-cmprlsl-clobbers-tst",
			nil,
			xavA64CspTDump(
				"xfn_r14n5c",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n5c"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("ldur-x"), 10, 29, -24},
					[]any{alSym("tst-bm"), 10, 0, 2},
					[]any{alSym("movz"), 11, 0, 0},
					[]any{alSym("cmp-r-lsl"), 11, 11, 1},
					[]any{alSym("bcond"), "ne", 1},
					[]any{alSym("ldur-x"), 13, 29, -24},
					[]any{alSym("ubfm"), 13, 13, 63, 62},
					[]any{alSym("stur-x"), 13, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), 1},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-ubfm-lsl1-raw",
			nil,
			xavA64R14V1(
				"xfn_r14n17",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n17"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 8, 1, 0},
					[]any{alSym("ubfm"), 8, 8, 63, 62},
					[]any{alSym("stur-x"), 8, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-lslv-raw",
			nil,
			xavA64R14V1(
				"xfn_r14n18",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n18"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 8, 1, 0},
					[]any{alSym("movz"), 1, 3, 0},
					[]any{alSym("lslv"), 8, 8, 1},
					[]any{alSym("stur-x"), 8, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-madd-raw-acc",
			nil,
			xavA64R14V1(
				"xfn_r14n19",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n19"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 1, 8, 0},
					[]any{alSym("movz"), 2, 3, 0},
					[]any{alSym("movz"), 8, 1, 0},
					[]any{alSym("madd"), 8, 1, 2, 8},
					[]any{alSym("stur-x"), 8, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-and-r-lsl-raw",
			nil,
			xavA64R14V1(
				"xfn_r14n20",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n20"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 8, 5, 0},
					[]any{alSym("movz"), 1, 1, 0},
					[]any{alSym("and-r-lsl"), 8, 8, 1, 2},
					[]any{alSym("stur-x"), 8, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-mod8-alias-killed",
			nil,
			xavA64R14V1(
				"xfn_r14n21",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r14n21"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("add-i"), 3, 0, 32},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("tst-bm"), 0, 0, 2},
					[]any{alSym("bcond"), "ne", ".Ltrap"},
					[]any{alSym("stur-x"), 3, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Ltrap"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-csp-neg-lit-i64-drop-reload",
			nil,
			xavA64CspLitI64Dump("xfn_liti64_bad", 40, nil),
			"differs from the machine saves",
		},
		[]any{
			"a64-r14-neg-air-phi-nonfix",
			nil,
			xavA64R14PhiDump("xfn_phin1", alSym("nonfix")),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-air-phi-handler",
			nil,
			xavA64R14PhiDump("xfn_phin2", alSym("handler")),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-air-entry-backedge",
			nil,
			xavA64R14PhiDump("xfn_phin3", alSym("entry")),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-air-switch-nonfix",
			nil,
			xavA64R14PhiDump("xfn_phin4", alSym("switch")),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-ubfiz-shift2-raw",
			nil,
			xavA64R14V1(
				"xfn_r525n1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r525n1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 8, 1, 0},
					[]any{alSym("ubfm"), 8, 8, 62, 0},
					[]any{alSym("stur-x"), 8, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-ubfx-61-61-raw",
			nil,
			xavA64R14V1(
				"xfn_r525n2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r525n2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 8, 1, 0},
					[]any{alSym("ubfm"), 8, 8, 61, 61},
					[]any{alSym("stur-x"), 8, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r14-neg-r1-sbfm-clobbers-tag",
			nil,
			xavA64R14V1(
				"xfn_r525n3",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r525n3"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("and-bm"), 10, 2, 0, 2},
					[]any{alSym("sbfm"), 10, 3, 3, 63},
					[]any{alSym("cbnz"), 10, ".Lskip"},
					[]any{alSym("add-i"), 19, 2, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-csel-unverified-mv",
			nil,
			xavA64R14V1(
				"xfn_r525n4",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r525n4"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 5, 8, 0},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("csel"), 5, 5, 16, "gt"},
					[]any{alSym("add-i"), 19, 5, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-ccmp-wrong-nzcv",
			nil,
			xavA64R14V1(
				"xfn_r581n1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r581n1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("mov-rr"), 19, 0},
					[]any{alSym("tst-bm"), 19, 0, 2},
					[]any{alSym("ccmp-i"), 19, 0, 0, "eq"},
					[]any{alSym("bcond"), "le", ".Lskip"},
					[]any{alSym("add-i"), 19, 19, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-ccmp-wrong-cond",
			nil,
			xavA64R14V1(
				"xfn_r581n2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r581n2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("mov-rr"), 19, 0},
					[]any{alSym("tst-bm"), 19, 0, 2},
					[]any{alSym("ccmp-i"), 19, 0, 4, "ne"},
					[]any{alSym("bcond"), "le", ".Lskip"},
					[]any{alSym("add-i"), 19, 19, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-x30-lr-fixnum-guard",
			nil,
			xavA64R14V1(
				"xfn_r581n3",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r581n3"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("tst-bm"), 30, 0, 2},
					[]any{alSym("bcond"), "ne", ".Lskip"},
					[]any{alSym("add-i"), 19, 30, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
	}
}

// Negative R1-R4 GC-root fixtures for `csinc`/`csinv`: reject invalid-tag constants (8+1=9, ~8=-9), non-constant r2,
// and treating a `nil|1` `csinc` result as a fixnum (`pfix`).
// local
func xavA64NegGcCsopCases() []any {
	return []any{
		[]any{
			"a64-r14-neg-r1-csinc-bad-tag",
			nil,
			xavA64R14V1(
				"xfn_csopn1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_csopn1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 5, 8, 0},
					[]any{alSym("csinc"), 19, 5, 5, "eq"},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-csinv-bad-tag",
			nil,
			xavA64R14V1(
				"xfn_csopn2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_csopn2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 5, 8, 0},
					[]any{alSym("csinv"), 19, 5, 5, "eq"},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-csinc-nonconst",
			nil,
			xavA64R14V1(
				"xfn_csopn3",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_csopn3"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("csinc"), 19, 0, 0, "eq"},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-csinc-nil-not-pfix",
			nil,
			xavA64R14V1(
				"xfn_csopn4",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_csopn4"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("movz"), 5, 7, 0},
					[]any{alSym("csinc"), 5, 5, 5, "eq"},
					[]any{alSym("add-i"), 19, 5, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
	}
}

// R672 negative soundness pins for stack-alias kill, wrong `csel` cc after `tst-bm`, and non-tag0 `orr-bm` in GC slot.
// local
func xavA64NegR672Cases() []any {
	return []any{
		[]any{
			"a64-r672-neg-stk-store-kills-slot-alias",
			nil,
			xavA64R14V1(
				"xfn_r672n1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r672n1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("stur-x"), 0, 29, -24},
					[]any{alSym("ldur-x"), 1, 29, -24},
					[]any{alSym("movz"), 5, 5, 0},
					[]any{alSym("stur-x"), 5, 29, -24},
					[]any{alSym("tst-bm"), 1, 0, 2},
					[]any{alSym("bcond"), "ne", ".Lskip"},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r672-neg-csel-wrong-cc-raw",
			nil,
			xavA64R14V1(
				"xfn_r672n2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r672n2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("tst-bm"), 0, 0, 2},
					[]any{alSym("movz"), 2, 0, 0},
					[]any{alSym("csel"), 0, 0, 2, "ne"},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r672-neg-orrbm-tag7-gcslot",
			nil,
			xavA64CspTDump(
				"xfn_r672n3",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r672n3"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-bm"), 16, 31, 0, 51},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"stur-x stores the raw constant 4503599627370495 into a GC slot",
		},
		[]any{
			"a64-r14-neg-andbm-src-clobber",
			nil,
			xavA64R14V1(
				"xfn_intp_n1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_intp_n1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("and-bm"), 10, 0, 0, 2},
					[]any{alSym("mov-rr"), 0, 1},
					[]any{alSym("cbnz"), 10, ".Lskip"},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-cmpi-nonfixconst",
			nil,
			xavA64R14V1(
				"xfn_fxc_n1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_fxc_n1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("cmp-i"), 0, 7},
					[]any{alSym("bcond"), "ne", ".Lskip"},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-cmpi-fixconst-wrong-pol",
			nil,
			xavA64R14V1(
				"xfn_fxc_n2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_fxc_n2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("cmp-i"), 0, 64},
					[]any{alSym("bcond"), "eq", ".Lskip"},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
	}
}

// Negative AArch64 GC-root & indirect-call fixtures for `orr-bm0`, fixnum-guarded `csel`, and static-closure `adr-lbl-add`.
// local
func xavA64NegGcBm0CselCases() []any {
	return []any{
		[]any{
			"a64-r14-neg-r1-orrbm0-bad-tag",
			nil,
			xavA64R14V1(
				"xfn_bm0n1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_bm0n1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-bm0"), 19, 31, 0, 0},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-csel-wrong-cc",
			nil,
			xavA64R14V1(
				"xfn_csfxn1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_csfxn1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("tst-bm"), 0, 0, 2},
					[]any{alSym("csel"), 1, 31, 0, "eq"},
					[]any{alSym("add-i"), 19, 1, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r14-neg-r1-csel-untested-reg",
			nil,
			xavA64R14V1(
				"xfn_csfxn2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_csfxn2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("tst-bm"), 0, 0, 2},
					[]any{alSym("csel"), 1, 31, 2, "ne"},
					[]any{alSym("add-i"), 19, 1, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-neg-adr-lbl-add-nonclo-blr",
			nil,
			xavA64R14V1(
				"xfn_adrcn1",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_adrcn1"},
					[]any{alSym("adr-lbl-add"), 9, "xstr_1", 4},
					[]any{alSym("ldur-x"), 16, 9, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("ret")},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-adr-lbl-add-wrong-tag-blr",
			nil,
			xavA64R14V1(
				"xfn_adrcn2",
				0,
				[]any{
					[]any{alSym("lbl"), "xfn_adrcn2"},
					[]any{alSym("adr-lbl-add"), 9, "xclo_lam_1", 2},
					[]any{alSym("ldur-x"), 16, 9, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("ret")},
				},
			),
			"unvalidated indirect call blr x16",
		},
	}
}

// R703 hostile negative soundness pins for N=0 bitmask masks, SP-adj tag-test clobber, store-skipping clobber,
// quote-fixvec bounds/offset/cc/clobber attacks, and non-fixnum `raw-mv` lane across safepoint.
// local
func xavA64NegR703Cases() []any {
	return []any{
		[]any{
			"a64-r703-neg-orrbm0-tag4-gcslot",
			nil,
			xavA64R14V1(
				"xfn_r703n1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703n1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-bm0"), 16, 31, 30, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r703-neg-orrbm0-es4-s1-gcslot",
			nil,
			xavA64R14V1(
				"xfn_r703n2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703n2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-bm0"), 16, 31, 1, 57},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r703-neg-orrbm0-es2-gcslot",
			nil,
			xavA64R14V1(
				"xfn_r703n3",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703n3"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-bm0"), 16, 31, 1, 60},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r703-neg-orrbm0-nonfix-src",
			nil,
			xavA64R14V1(
				"xfn_r703n4",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703n4"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-bm0"), 16, 0, 29, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r703-neg-sp-adj-clob-src",
			nil,
			xavA64R14V1(
				"xfn_r703n5",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703n5"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("and-bm"), 12, 0, 0, 2},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("movz"), 0, 5, 0},
					[]any{alSym("add-i"), 31, 31, 16},
					[]any{alSym("cbnz"), 12, ".Lskip"},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r703-neg-orr-movz-tstbm-mul",
			nil,
			xavA64CspTDump(
				"xfn_r703n6",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r703n6"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("orr-r"), 16, 0, 1},
					[]any{alSym("movz"), 1, 5, 0},
					[]any{alSym("tst-bm"), 16, 0, 2},
					[]any{alSym("bcond"), "ne", ".Lskip"},
					[]any{alSym("mul"), 16, 0, 1},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"a64-r703-neg-fxv-unchecked-add",
			nil,
			xavA64R703FxvDump(
				"xfn_r703n7",
				[]any{
					[]any{alSym("movn"), 16, 7, 0},
					[]any{alSym("add-r"), 16, 0, 16},
					[]any{alSym("ldur-x"), 0, 16, 11},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r703-neg-fxv-wrong-cc",
			nil,
			xavA64R703FxvDump(
				"xfn_r703n8",
				[]any{
					[]any{alSym("ldur-x"), 2, 0, 3},
					[]any{alSym("movn"), 16, 7, 0},
					[]any{alSym("cmp-r-lsl"), 16, 2, 3},
					[]any{alSym("bcond"), "cc", ".Lskip"},
					[]any{alSym("add-r"), 16, 0, 16},
					[]any{alSym("ldur-x"), 0, 16, 11},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r703-neg-fxv-wrong-off19",
			nil,
			xavA64R703FxvDump(
				"xfn_r703n9",
				[]any{
					[]any{alSym("ldur-x"), 2, 0, 3},
					[]any{alSym("movz"), 16, 0, 0},
					[]any{alSym("cmp-r-lsl"), 16, 2, 3},
					[]any{alSym("bcond"), "cs", ".Lskip"},
					[]any{alSym("add-r"), 16, 0, 16},
					[]any{alSym("ldur-x"), 0, 16, 19},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r703-neg-fxv-movrr-kills-rv",
			nil,
			xavA64R703FxvDump(
				"xfn_r703n10",
				[]any{
					[]any{alSym("ldur-x"), 2, 0, 3},
					[]any{alSym("mov-rr"), 0, 2},
					[]any{alSym("movz"), 16, 0, 0},
					[]any{alSym("cmp-r-lsl"), 16, 0, 3},
					[]any{alSym("bcond"), "cs", ".Lskip"},
					[]any{alSym("add-r"), 16, 0, 16},
					[]any{alSym("ldur-x"), 0, 16, 11},
					[]any{alSym("add-i"), 19, 0, 8},
					[]any{alSym("bl"), "rt_b_cons"},
				},
			),
			"R1 violation: raw unboxed value in callee-saved GC root reg x19",
		},
		[]any{
			"a64-r703-neg-rawmv-nonfix-x23",
			nil,
			xavA64R703RawmvDump("xfn_r703n11", true),
			"x23 read after a safepoint left it stale",
		},
		[]any{
			"a64-csp-neg-r5ub-nonfix-stale",
			nil,
			xavA64CspR5ubDump("xfn_r5ub_n1", nil, 8, nil),
			"x24 read after a safepoint left it stale",
		},
		[]any{
			"a64-csp-neg-r5ub-step1-gcslot",
			nil,
			xavA64CspR5ubDump("xfn_r5ub_n2", true, 1, true),
			"stores a word of unproven type",
		},
		[]any{
			"a64-csp-neg-c0-gcok-tag0-param",
			nil,
			xavA64CspC0GcokDump("xfn_r5ub_n3"),
			"x24 read after a safepoint left it stale",
		},
		[]any{
			"a64-csp-neg-andbm-gap-src-clob",
			nil,
			xavA64CspAndbmGapDump("xfn_abgap_n1", true),
			"x17 read after a safepoint left it stale",
		},
	}
}

// Build an A-CSP dump testing slot-scoped constant edge-rename: `x1` holds raw `i64` `l_1` refined to `(k . 7)` while
// `x5` carries `h.const 7` for `val` param `mr`; when `bad-p`, `x5` omits `7` and only `x1` holds `7`.
// local
func xavA64CspR1074ConstRenDump(fname string, badP bool) []any {
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-r1074-cren",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("x"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("x"), alSym("i64")}},
					[]any{
						alSym("="),
						[]any{alSym("c"), alSym("b1")},
						[]any{alSym("l.eq"), alSym("x"), []any{alSym("i"), 7}},
					},
					[]any{alSym("br"), alSym("c"), alSym("b1"), alSym("b2")},
				},
				[]any{
					alSym("block"),
					alSym("b1"),
					nil,
					[]any{
						alSym("="),
						[]any{alSym("k"), alSym("val")},
						[]any{alSym("h.const"), []any{alSym("i"), 7}},
					},
					[]any{alSym("jump"), alSym("j1"), alSym("k")},
				},
				[]any{alSym("block"), alSym("b2"), nil, []any{alSym("jump"), alSym("j1"), alSym("a")}},
				[]any{
					alSym("block"),
					alSym("j1"),
					[]any{[]any{alSym("mr"), alSym("val")}},
					[]any{alSym("attrs"), alSym("cold")},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("a"), alSym("a")},
					},
					[]any{
						alSym("="),
						[]any{alSym("sh"), alSym("i64")},
						[]any{alSym("l.shl"), alSym("x"), []any{alSym("i"), 3}},
					},
					[]any{
						alSym("="),
						[]any{alSym("fv"), alSym("val")},
						[]any{alSym("l.fix.word"), alSym("sh")},
						[]any{alSym("attr"), alSym("tag0"), true},
					},
					[]any{alSym("ret"), alSym("fv")},
				},
			},
		},
		[]any{
			[]any{
				fname,
				2,
				48,
				true,
				[]any{
					[]any{alSym("lbl"), fname},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 48},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("cmp-i"), 1, 7},
					[]any{alSym("bcond"), "eq", ".Lb1"},
					[]any{alSym("mov-rr"), 5, 0},
					[]any{alSym("b"), ".Lj1"},
					[]any{alSym("lbl"), ".Lb1"},
					func() any { if alTruthy(badP) { return []any{alSym("movz"), 5, 0, 0} }; return []any{alSym("movz"), 5, 7, 0} }(),
					[]any{alSym("lbl"), ".Lj1"},
					[]any{alSym("stur-x"), 1, 29, -32},
					[]any{alSym("stur-x"), 5, 29, -24},
					[]any{alSym("mov-rr"), 1, 0},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 1, 29, -32},
					[]any{alSym("ldur-x"), 5, 29, -24},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("ubfm"), 0, 1, 61, 60},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 8, 8},
							[]any{0, 1, alSym("main"), 8, 10},
							[]any{2, 0, alSym("main"), 10, 12},
							[]any{1, 0, alSym("main"), 12, 14},
							[]any{1, 1, alSym("main"), 14, 14},
							[]any{3, 0, alSym("main"), 14, 23},
							[]any{3, 1, alSym("main"), 23, 24},
							[]any{3, 2, alSym("main"), 24, 24},
							[]any{3, 3, alSym("main"), 24, 28},
						},
						[]any{
							alSym("def"),
							[]any{"a", []any{[]any{alSym("main"), -2, 0}}, "x0"},
							[]any{"x", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"mr", []any{[]any{alSym("main"), -2, 0}}, "x5"},
							[]any{"k", []any{[]any{alSym("main"), 13, 0}}, "x5"},
							[]any{"r", []any{[]any{alSym("main"), 18, 0}}, "x0"},
							[]any{"sh", []any{[]any{alSym("main"), 23, 0}}, "x0"},
							[]any{"fv", []any{[]any{alSym("main"), -1, 0}}, "=sh"},
						},
						[]any{alSym("use")},
						[]any{alSym("calls"), []any{18, []any{alSym("air"), 3, 0, alSym("main")}, 1}},
						[]any{
							alSym("site"),
							18,
							[]any{alSym("plan"), []any{"x1", alSym("raw"), -32}, []any{"x5", alSym("val"), -24}},
						},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("i64")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("i64"), alSym("gpr"), 1},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Build an A-CSP dump testing empty-range `tj`-clamped watch: `bl rt_b_cons` followed by fused `cbnz 0 ".Lret"` inside
// block 1's call range before merge label `.Lm` (also reached from block 0 skipping the call); `clob-p` clobbers `x0`.
// local
func xavA64CspR1074TjClampDump(fname string, clobP bool) []any {
	body := func() any {
		if alTruthy(clobP) {
			return []any{
				[]any{alSym("lbl"), fname},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
				[]any{alSym("sub-i"), 31, 31, 32},
				[]any{alSym("movz"), 16, 2, 0},
				[]any{alSym("stp-off"), 19, 16, 29, -2},
				[]any{alSym("movz"), 16, 7, 0},
				[]any{alSym("stur-x"), 16, 29, -24},
				[]any{alSym("cbnz"), 1, ".Lm"},
				[]any{alSym("mov-rr"), 1, 0},
				[]any{alSym("bl"), "rt_b_cons"},
				[]any{alSym("movz"), 0, 0, 0},
				[]any{alSym("cbnz"), 0, ".Lret"},
				[]any{alSym("lbl"), ".Lm"},
				[]any{alSym("movz"), 0, 7, 0},
				[]any{alSym("lbl"), ".Lret"},
				[]any{alSym("ldur-x"), 19, 29, -16},
				[]any{alSym("mov-rr"), 31, 29},
				[]any{alSym("ldp-post"), 29, 30, 31, 2},
				[]any{alSym("ret")},
			}
		} else {
			return []any{
				[]any{alSym("lbl"), fname},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
				[]any{alSym("sub-i"), 31, 31, 32},
				[]any{alSym("movz"), 16, 2, 0},
				[]any{alSym("stp-off"), 19, 16, 29, -2},
				[]any{alSym("movz"), 16, 7, 0},
				[]any{alSym("stur-x"), 16, 29, -24},
				[]any{alSym("cbnz"), 1, ".Lm"},
				[]any{alSym("mov-rr"), 1, 0},
				[]any{alSym("bl"), "rt_b_cons"},
				[]any{alSym("cbnz"), 0, ".Lret"},
				[]any{alSym("lbl"), ".Lm"},
				[]any{alSym("movz"), 0, 7, 0},
				[]any{alSym("lbl"), ".Lret"},
				[]any{alSym("ldur-x"), 19, 29, -16},
				[]any{alSym("mov-rr"), 31, 29},
				[]any{alSym("ldp-post"), 29, 30, 31, 2},
				[]any{alSym("ret")},
			}
		}
	}()
	me := func() any { if alTruthy(clobP) { return 13 }; return 12 }()
	ee := func() any { if alTruthy(clobP) { return 20 }; return 19 }()
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-r1074-tj",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("c"), alSym("b1")}},
					[]any{alSym("br"), alSym("c"), alSym("bm"), alSym("b1")},
				},
				[]any{
					alSym("block"),
					alSym("b1"),
					nil,
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("a"), alSym("a")},
					},
					[]any{alSym("="), []any{alSym("rb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("r")}},
					[]any{
						alSym("="),
						[]any{alSym("rz"), alSym("b1")},
						[]any{alSym("l.eq"), alSym("rb"), []any{alSym("i"), 0}},
					},
					[]any{alSym("br"), alSym("rz"), alSym("bm"), alSym("bret")},
				},
				[]any{alSym("block"), alSym("bret"), nil, []any{alSym("ret"), alSym("r")}},
				[]any{
					alSym("block"),
					alSym("bm"),
					nil,
					[]any{
						alSym("="),
						[]any{alSym("z"), alSym("val")},
						[]any{alSym("h.const"), []any{alSym("i"), 7}},
					},
					[]any{alSym("ret"), alSym("z")},
				},
			},
		},
		[]any{
			[]any{
				fname,
				2,
				32,
				true,
				body,
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 8, 9},
							[]any{1, 0, alSym("main"), 9, me},
							[]any{1, 1, alSym("main"), me, me},
							[]any{1, 2, alSym("main"), me, me},
							[]any{1, 3, alSym("main"), me, me},
							[]any{3, 0, alSym("main"), me, alWrap((me + 2))},
							[]any{3, 1, alSym("main"), alWrap((me + 2)), ee},
							[]any{2, 0, alSym("main"), ee, ee},
						},
						[]any{
							alSym("def"),
							[]any{"a", []any{[]any{alSym("main"), -2, 0}}, "x0"},
							[]any{"c", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"r", []any{[]any{alSym("main"), 10, 0}}, "x0"},
							[]any{"rb", []any{[]any{alSym("main"), -1, 0}}, "=r"},
							[]any{"z", []any{[]any{alSym("main"), alWrap((me + 1)), 0}}, "x0"},
						},
						[]any{alSym("use")},
						[]any{alSym("calls"), []any{10, []any{alSym("air"), 1, 0, alSym("main")}, 1}},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("b1")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("b1"), alSym("gpr"), 1},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Build an A-CSP negative twin of `xav-a64-csp-r1074-const-ren-dump`: when `x` is a `val` (not `i64`) saved in raw
// slot `[x29-32]` across `bl rt_b_cons`, reading `x1` after the safepoint MUST still be rejected as stale.
// local
func xavA64CspR1074ConstValNeg(fname string) []any {
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-r1074-cvaln",
		nil,
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym(fname),
				[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("x"), alSym("val")}},
					[]any{alSym("="), []any{alSym("xb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("x")}},
					[]any{
						alSym("="),
						[]any{alSym("c"), alSym("b1")},
						[]any{alSym("l.eq"), alSym("xb"), []any{alSym("i"), 7}},
					},
					[]any{alSym("br"), alSym("c"), alSym("b1"), alSym("b2")},
				},
				[]any{
					alSym("block"),
					alSym("b1"),
					nil,
					[]any{
						alSym("="),
						[]any{alSym("k"), alSym("val")},
						[]any{alSym("h.const"), []any{alSym("i"), 7}},
					},
					[]any{alSym("jump"), alSym("j1"), alSym("k")},
				},
				[]any{alSym("block"), alSym("b2"), nil, []any{alSym("jump"), alSym("j1"), alSym("a")}},
				[]any{
					alSym("block"),
					alSym("j1"),
					[]any{[]any{alSym("mr"), alSym("val")}},
					[]any{alSym("attrs"), alSym("cold")},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("a"), alSym("a")},
					},
					[]any{alSym("ret"), alSym("x")},
				},
			},
		},
		[]any{
			[]any{
				fname,
				2,
				48,
				true,
				[]any{
					[]any{alSym("lbl"), fname},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 48},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("cmp-i"), 1, 7},
					[]any{alSym("bcond"), "eq", ".Lb1"},
					[]any{alSym("mov-rr"), 5, 0},
					[]any{alSym("b"), ".Lj1"},
					[]any{alSym("lbl"), ".Lb1"},
					[]any{alSym("movz"), 5, 7, 0},
					[]any{alSym("lbl"), ".Lj1"},
					[]any{alSym("stur-x"), 1, 29, -32},
					[]any{alSym("stur-x"), 5, 29, -24},
					[]any{alSym("mov-rr"), 1, 0},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 1, 29, -32},
					[]any{alSym("ldur-x"), 5, 29, -24},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -24},
					[]any{alSym("mov-rr"), 0, 1},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						2,
						7,
						[]any{
							alSym("imap"),
							[]any{alSym("fn"), fname},
							[]any{0, 0, alSym("main"), 8, 8},
							[]any{0, 1, alSym("main"), 8, 8},
							[]any{0, 2, alSym("main"), 8, 10},
							[]any{2, 0, alSym("main"), 10, 12},
							[]any{1, 0, alSym("main"), 12, 14},
							[]any{1, 1, alSym("main"), 14, 14},
							[]any{3, 0, alSym("main"), 14, 23},
							[]any{3, 1, alSym("main"), 23, 28},
						},
						[]any{
							alSym("def"),
							[]any{"a", []any{[]any{alSym("main"), -2, 0}}, "x0"},
							[]any{"x", []any{[]any{alSym("main"), -2, 0}}, "x1"},
							[]any{"xb", []any{[]any{alSym("main"), -1, 0}}, "=x"},
							[]any{"mr", []any{[]any{alSym("main"), -2, 0}}, "x5"},
							[]any{"k", []any{[]any{alSym("main"), 13, 0}}, "x5"},
							[]any{"r", []any{[]any{alSym("main"), 18, 0}}, "x0"},
						},
						[]any{alSym("use")},
						[]any{alSym("calls"), []any{18, []any{alSym("air"), 3, 0, alSym("main")}, 1}},
						[]any{
							alSym("site"),
							18,
							[]any{alSym("plan"), []any{"x1", alSym("raw"), -32}, []any{"x5", alSym("val"), -24}},
						},
					},
					[]any{alSym("air-fn"), fname},
					[]any{
						alSym("tier2-v1"),
						[]any{
							alSym("sig"),
							[]any{alSym("params"), alSym("val"), alSym("val")},
							[]any{alSym("rets"), alSym("val")},
							alSym("legacy"),
						},
						[]any{
							alSym("layout"),
							[]any{0, alSym("val"), alSym("gpr"), 0},
							[]any{1, alSym("val"), alSym("gpr"), 1},
						},
						0,
						0,
						[]any{alSym("entry-copy"), 0, 0},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Positive A-CSP fixtures for R1074 (slot-scoped constant edge-rename and empty-range `tj`-clamped watches).
// local
func xavA64CspPosR1074Cases() []any {
	return []any{
		[]any{
			"a64-csp-pos-r1074-const-ren-scoped",
			nil,
			xavA64CspR1074ConstRenDump("xfn_r1074crp", nil),
		},
		[]any{
			"a64-csp-pos-r1074-empty-use-tj-clamp",
			nil,
			xavA64CspR1074TjClampDump("xfn_r1074tjp", nil),
		},
	}
}

// Negative A-CSP fixtures for R1074 (val-in-raw-slot still stale and clobbered value before `tj`-clamped watch).
// local
func xavA64CspNegR1074Cases() []any {
	return []any{
		[]any{
			"a64-csp-neg-r1074-const-ren-val-stale",
			nil,
			xavA64CspR1074ConstValNeg("xfn_r1074crn"),
			"val x live across a cold safepoint is in no root register or GC slot",
		},
		[]any{
			"a64-csp-neg-r1074-empty-use-clob-tj",
			nil,
			xavA64CspR1074TjClampDump("xfn_r1074tjn", true),
			"no longer held anywhere",
		},
	}
}

// All machine-only csp-v1, P9-2 R1-R4 GC-root, and L2-Opus AIR-bound negative fixtures.
// local
func xavA64NegCspCases() []any {
	return append(
		xavA64NegCspCasesA(),
		append(
			xavA64NegCspCasesB(),
			append(
				xavA64NegCspCasesC(),
				append(
					xavA64NegGcR14Cases(),
					append(
						xavA64NegGcR14CasesB(),
						append(
							xavA64NegGcCsopCases(),
							append(
								xavA64NegR672Cases(),
								append(
									xavA64NegGcBm0CselCases(),
									append(
										xavA64NegR703Cases(),
										append(xavA64NegL2Cases(), append(xavA64CspNegR1074Cases(), xavA64NegX27PinCases())),
									),
								),
							),
						),
					),
				),
			),
		),
	)
}

// `xs` without its first `k` elements.
// local
func xavA64CspDropN(xs []any, k int64) []any {
	if ((k <= 0) || (xs == nil)) {
		return xs
	} else {
		return xavA64CspDropN(alTail(xs), alWrap((k - 1)))
	}
}

// Cold-call kernel compiled for the real-dump csp fixtures: `val` values live across cold `call.rt` slow paths.
// local
func xavA64CspRealSrc() string {
	return alCat("(def walk (xs k acc big)\n", "  (if (null xs) (list acc big k)\n", "    (let* ((s (car xs)) (b2 (+ big (* big 3))) (k2 (+ k (len s))))\n", "      (walk (cdr xs) k2 (+ acc (len s)) (if (> b2 100000000000000000000000000000) 7 b2)))))\n", "(def main () !io (print (walk (list \"a\" \"bb\") 0 0 4611686018427387000)) 0)\n(main)\n")
}

// Far-offset kernel: 48 `val` values live across a cold `rt_mul2` call, so its save slots lie below `x29 - 256`; `usemv`
// keeps two `val`s across the cold slow path of an argument and receives eight results of a branching `values` call.
// local
func xavA64CspFarSrc() string {
	return alCat("(def big (a b) (let* (", xavA64CspFarBinds(0, nil), " (s (+ b (* b 3)))) (list ", xavA64CspFarUses(0, nil), " s)))\n", "(def mv8 (a) (if (> a 5) (values a 1 2 3 4 5 6 7) (values 7 6 5 4 3 2 1 a)))\n", "(def usemv (a b) (let* ((x (cons a b)) (y (cons b a)))\n", "  (bind (p0 p1 p2 p3 p4 p5 p6 p7) (mv8 (+ a (* b 4611686018427387000))) (list x y p0 p7))))\n", "(def main () !io (print (len (big 1 4611686018427387000))) (print (usemv 3 4)) 0)\n(main)\n")
}

// Binding text `(v0 (cons a 0)) ...` of the far-offset kernel from `i` to 47.
// local
func xavA64CspFarBinds(i int64, acc []any) string {
	if (i >= 48) {
		return bytesConcat(reverse(acc))
	} else {
		return xavA64CspFarBinds(
			alWrap((i + 1)),
			alCons(alCat(" (v", alStr(i), " (cons a ", alStr(i), "))"), acc),
		)
	}
}

// Use text `v0 v1 ...` of the far-offset kernel from `i` to 47.
// local
func xavA64CspFarUses(i int64, acc []any) string {
	if (i >= 48) {
		return bytesConcat(reverse(acc))
	} else {
		return xavA64CspFarUses(alWrap((i + 1)), alCons(alCat(" v", alStr(i)), acc))
	}
}

// `(e k (REG CLASS OFF))` of the first site of `fents` with a plan entry below `x29 - 256`, or nil.
// local
func xavA64CspPickFar(fents []any, e int64) any {
	if (fents == nil) {
		return nil
	} else {
		hit := xavListFold(
			func(acc any, st any) any {
				if (!(acc == nil)) {
					return acc
				} else {
					p := xavListFold(
						func(a any, q any) any {
							if ((a == nil) && (nth(2, q) < -256)) {
								return q
							} else {
								return a
							}
						},
						nil,
						alTail(nth(2, st)),
					)
					if (p == nil) {
						return nil
					} else {
						return []any{e, nth(1, st), p}
					}
				}
			},
			nil,
			xavA64CspDropN(nth(2, nth(6, alHead(fents))), 7),
		)
		if (hit == nil) {
			return xavA64CspPickFar(alTail(fents), alWrap((e + 1)))
		} else {
			return hit
		}
	}
}

// Far-offset real-dump cases of dump `form`: `(pos negs)`; the negatives drop the far nil scrub of one save slot and
// reload one saved register from the neighbouring slot.
// local
func xavA64CspFarMuts(form []any, pick []any) []any {
	e := nth(0, pick)
	k := nth(1, pick)
	ent := nth(2, pick)
	v := alApply(vec, nth(4, nth(e, nth(4, form))))
	r := xavA64CspRnum(nth(0, ent))
	no := alWrap((0 - nth(2, ent)))
	ri := xavA64CspFind(
		v,
		alWrap((k + 1)),
		1,
		func(x []any) bool {
			return alEqual(x, []any{alSym("sub-i"), r, 29, no})
		},
	)
	sc := xavA64CspFind(
		v,
		alWrap((k + 1)),
		1,
		func(x []any) bool {
			return alEqual(x, []any{alSym("sub-i"), 17, 29, no})
		},
	)
	insF := func(g func([]any) []any) []any {
		return xavA64CspUpdEnt(
			form,
			e,
			func(x []any) []any {
				return xavA64CspSetNth(x, 4, g(nth(4, x)))
			},
		)
	}
	return []any{
		[]any{[]any{"a64-csp-real-pos-far", nil, form}},
		func() any {
			if ((ri < 0) || (sc < 0)) {
				return []any{[]any{"a64-csp-real-far-shape", nil, "far-offset kernel lacks its reload or scrub"}}
			} else {
				return []any{
					[]any{
						"a64-csp-real-neg-far-drop-scrub",
						insF(func(xs []any) []any {
							return xavA64CspSetNth(
								xavA64CspSetNth(xs, sc, []any{alSym("nop")}),
								alWrap((sc + 1)),
								[]any{alSym("nop")},
							)
						}),
						"without a nil scrub",
					},
					[]any{
						"a64-csp-real-neg-far-wrong-reload",
						insF(func(xs []any) []any {
							return xavA64CspSetNth(xs, ri, []any{alSym("sub-i"), r, 29, alWrap((no + 8))})
						}),
						"differs from the machine saves",
					},
				}
			}
		}(),
	}
}

// `xs` with element `i` replaced by `x`.
// local
func xavA64CspSetNth(xs []any, i int64, x any) []any {
	return xavA64CspSetNthAcc(xs, i, x, nil)
}

// Tail loop of xav-a64-csp-set-nth.
// local
func xavA64CspSetNthAcc(xs []any, i int64, x any, acc []any) []any {
	if (xs == nil) {
		return reverse(acc)
	} else if (i == 0) {
		return append(reverse(acc), alCons(x, alTail(xs)))
	} else {
		return xavA64CspSetNthAcc(alTail(xs), alWrap((i - 1)), x, alCons(alHead(xs), acc))
	}
}

// `xs` with `x` inserted before element `i`.
// local
func xavA64CspInsNth(xs []any, i int64, x any) []any {
	return append(xavA64CspTakeN(xs, i), alCons(x, xavA64CspDropN(xs, i)))
}

// The first `k` elements of `xs`.
// local
func xavA64CspTakeN(xs []any, k int64) []any {
	if ((k <= 0) || (xs == nil)) {
		return nil
	} else {
		return alCons(alHead(xs), xavA64CspTakeN(alTail(xs), alWrap((k - 1))))
	}
}

// Dump `form` with entry `e` transformed by `f`.
// local
func xavA64CspUpdEnt(form []any, e int64, f func([]any) []any) []any {
	return xavA64CspSetNth(form, 4, xavA64CspSetNth(nth(4, form), e, f(nth(e, nth(4, form)))))
}

// Entry `fe` with its csp-v1 section transformed by `f`.
// local
func xavA64CspUpdSec(fe []any, f func([]any) []any) []any {
	ev := nth(6, fe)
	return xavA64CspSetNth(fe, 6, xavA64CspSetNth(ev, 2, f(nth(2, ev))))
}

// Index `x` shifted for an instruction inserted before index `j`.
// local
func xavA64CspSh(x any, j int64) any {
	if (alTruthy(fixnump(x)) && (x >= j)) {
		return alWrap((x + 1))
	} else {
		return x
	}
}

// csp-v1 section `s` with every machine index shifted for an instruction inserted before `j`.
// local
func xavA64CspShiftSec(s []any, j int64) []any {
	im := nth(3, s)
	return append(
		[]any{
			nth(0, s),
			nth(1, s),
			nth(2, s),
			alCons(alSym("imap"), alCons(nth(1, im), xavA64CspLmap(
				func(r any) any {
					return []any{
						nth(0, r),
						nth(1, r),
						nth(2, r),
						func() any { if (nth(3, r) > j) { return alWrap((nth(3, r) + 1)) }; return nth(3, r) }(),
						func() any { if (nth(4, r) > j) { return alWrap((nth(4, r) + 1)) }; return nth(4, r) }(),
					}
				},
				alTail(alTail(im)),
			))),
			alCons(alSym("def"), xavA64CspLmap(
				func(d any) any {
					return []any{
						nth(0, d),
						xavA64CspLmap(
							func(a any) any {
								return []any{nth(0, a), xavA64CspSh(nth(1, a), j), nth(2, a)}
							},
							nth(1, d),
						),
						nth(2, d),
					}
				},
				alTail(nth(4, s)),
			)),
			nth(5, s),
			alCons(alSym("calls"), xavA64CspLmap(
				func(r any) any {
					return alCons(xavA64CspSh(nth(0, r), j), alTail(r))
				},
				alTail(nth(6, s)),
			)),
		},
		xavA64CspLmap(
			func(x any) any {
				return []any{alSym("site"), xavA64CspSh(nth(1, x), j), nth(2, x)}
			},
			xavA64CspDropN(s, 7),
		),
	)
}

// Entry `fe` with `ins` inserted before instruction `j` and its evidence shifted.
// local
func xavA64CspInsert(fe []any, j int64, ins []any) []any {
	return xavA64CspUpdSec(
		xavA64CspSetNth(fe, 4, xavA64CspInsNth(nth(4, fe), j, ins)),
		func(s []any) []any {
			return xavA64CspShiftSec(s, j)
		},
	)
}

// `(e k ent)` of the first entry with a site on an AIR-origin call whose plan holds the one `val` entry `ent` (a
// single-register save, reload and scrub), or nil.
// local
func xavA64CspPickSite(fents []any, e int64) any {
	if (fents == nil) {
		return nil
	} else {
		s := nth(2, nth(6, alHead(fents)))
		calls := alTail(nth(6, s))
		hit := xavListFold(
			func(acc any, st any) any {
				if ((!(acc == nil)) || (alTail(nth(2, st)) == nil) || pairp(alTail(alTail(nth(2, st))))) {
					return acc
				} else {
					rec := xavListFold(
						func(a any, r any) any {
							if alEqual(nth(0, r), nth(1, st)) {
								return r
							} else {
								return a
							}
						},
						nil,
						calls,
					)
					if (pairp(rec) && alEqual(xavA64CspHead(nth(1, rec)), "air")) {
						return []any{e, nth(1, st), alHead(alTail(nth(2, st)))}
					} else {
						return nil
					}
				}
			},
			nil,
			xavA64CspDropN(s, 7),
		)
		if (hit == nil) {
			return xavA64CspPickSite(alTail(fents), alWrap((e + 1)))
		} else {
			return hit
		}
	}
}

// Index of the first instruction of `insts` from `i` satisfying `p`, or -1 (scanning toward `step`).
// local
func xavA64CspFind(v []any, i int64, step int64, p func([]any) bool) int64 {
	if ((i < 0) || (i >= alLen(v))) {
		return -1
	} else if alTruthy(p(alAt(v, i))) {
		return i
	} else {
		return xavA64CspFind(v, alWrap((i + step)), step, p)
	}
}

// `f` applied to every element of `xs`, in order.
// local
func xavA64CspLmap(f func(any) any, xs any) []any {
	return reverse(
		xavListFold(
			func(acc []any, x any) []any {
				return alCons(f(x), acc)
			},
			nil,
			func() any { if pairp(xs) { return xs }; return nil }(),
		),
	)
}

// Register number of a plan register name ("x3" -> 3).
// local
func xavA64CspRnum(s string) int64 {
	return alInt(alSub(s, 1, alLen(s)))
}

// Real-dump mutations around the site `(e k (REG CLASS OFF))` of dump `form`: `(name dump want)` cases (nil when the
// machine shape a mutation needs is absent).
// local
func xavA64CspSiteMuts(form []any, pick []any) []any {
	e := nth(0, pick)
	k := nth(1, pick)
	ent := nth(2, pick)
	fe := nth(e, nth(4, form))
	v := alApply(vec, nth(4, fe))
	r := xavA64CspRnum(nth(0, ent))
	off := nth(2, ent)
	si := xavA64CspFind(
		v,
		alWrap((k - 1)),
		-1,
		func(x []any) bool {
			return alEqual(alTail(x), []any{r, 29, off})
		},
	)
	ri := xavA64CspFind(
		v,
		alWrap((k + 1)),
		1,
		func(x []any) bool {
			return (alTruthy(member(alHead(x), []any{alSym("ldur-x"), alSym("ldr-x")})) &&
				alEqual(alTail(x), []any{r, 29, off}))
		},
	)
	sc := func() any {
		if (ri < 0) {
			return -1
		} else {
			return xavA64CspFind(
				v,
				alWrap((ri + 1)),
				1,
				func(x []any) bool {
					return alEqual(alTail(x), []any{16, 29, off})
				},
			)
		}
	}()
	secF := func(f func([]any) []any) []any {
		return xavA64CspUpdEnt(
			form,
			e,
			func(x []any) []any {
				return xavA64CspUpdSec(x, f)
			},
		)
	}
	insF := func(g func([]any) []any) []any {
		return xavA64CspUpdEnt(
			form,
			e,
			func(x []any) []any {
				return xavA64CspSetNth(x, 4, g(nth(4, x)))
			},
		)
	}
	nop3 := func(xs []any) []any {
		return xavA64CspSetNth(
			xavA64CspSetNth(xavA64CspSetNth(xs, si, []any{alSym("nop")}), ri, []any{alSym("nop")}),
			sc,
			[]any{alSym("nop")},
		)
	}
	noSite := func(s []any) []any {
		return xavListFold(
			func(a []any, x any) []any {
				if (pairp(x) && alEqual(xavA64CspHead(x), "site") && alEqual(nth(1, x), k)) {
					return a
				} else {
					return append(a, []any{x})
				}
			},
			nil,
			s,
		)
	}
	return append(
		[]any{
			[]any{"a64-csp-real-neg-delete-site", secF(noSite), "has no site record"},
			[]any{
				"a64-csp-real-neg-sp-bit",
				secF(func(s []any) []any {
					return xavA64CspSetNth(
						s,
						6,
						alCons(alSym("calls"), xavA64CspLmap(
							func(c any) any {
								if alEqual(nth(0, c), k) {
									return []any{k, nth(1, c), 0}
								} else {
									return c
								}
							},
							alTail(nth(6, s)),
						)),
					)
				}),
				"recorded safepoint bit",
			},
			[]any{
				"a64-csp-real-neg-relabel",
				secF(func(s []any) []any {
					return xavA64CspSetNth(
						s,
						6,
						alCons(alSym("calls"), xavA64CspLmap(
							func(c any) any {
								if alEqual(nth(0, c), k) {
									return []any{k, []any{alSym("call"), nth(1, alAt(v, k))}, 1}
								} else {
									return c
								}
							},
							alTail(nth(6, s)),
						)),
					)
				}),
				"carries the backend origin",
			},
			[]any{
				"a64-csp-real-neg-plan-class",
				secF(func(s []any) []any {
					return xavA64CspLmap(
						func(x any) any {
							if (pairp(x) && alEqual(xavA64CspHead(x), "site") && alEqual(nth(1, x), k)) {
								return []any{
									alSym("site"),
									k,
									alCons(alSym("plan"), xavA64CspLmap(
										func(p any) any {
											if alEqual(p, ent) {
												return []any{nth(0, p), alSym("raw"), nth(2, p)}
											} else {
												return p
											}
										},
										alTail(nth(2, x)),
									)),
								}
							} else {
								return x
							}
						},
						s,
					)
				}),
				"differs from the machine saves",
			},
			[]any{
				"a64-csp-real-neg-plan-delete",
				secF(func(s []any) []any {
					return xavA64CspLmap(
						func(x any) any {
							if (pairp(x) && alEqual(xavA64CspHead(x), "site") && alEqual(nth(1, x), k)) {
								return []any{
									alSym("site"),
									k,
									alCons(alSym("plan"), xavListFold(
										func(a []any, p any) []any {
											if alEqual(p, ent) {
												return a
											} else {
												return append(a, []any{p})
											}
										},
										nil,
										alTail(nth(2, x)),
									)),
								}
							} else {
								return x
							}
						},
						s,
					)
				}),
				"differs from the machine saves",
			},
		},
		func() any {
			if ((si < 0) || (ri < 0) || (sc < 0)) {
				return nil
			} else {
				return []any{
					[]any{
						"a64-csp-real-neg-clob-into-slot",
						xavA64CspUpdEnt(
							form,
							e,
							func(x []any) []any {
								return xavA64CspInsert(x, alWrap((sc + 1)), []any{alSym("stur-x"), 9, 29, off})
							},
						),
						"a clobbered register",
					},
					[]any{
						"a64-csp-real-neg-x16-across-lbl",
						xavA64CspUpdEnt(
							form,
							e,
							func(x []any) []any {
								li := xavA64CspFind(
									v,
									alWrap((sc + 1)),
									1,
									func(y []any) bool {
										return alEq(alHead(y), alSym("lbl"))
									},
								)
								return xavA64CspInsert(
									xavA64CspInsert(x, alWrap((li + 1)), []any{alSym("mov-rr"), 16, 16}),
									li,
									[]any{alSym("movz"), 16, 9, 0},
								)
							},
						),
						"x16 read after a call clobbered it (live across the call or a label)",
					},
					[]any{
						"a64-csp-real-neg-drop-scrub",
						insF(func(xs []any) []any {
							return xavA64CspSetNth(xs, sc, []any{alSym("nop")})
						}),
						"without a nil scrub",
					},
					[]any{
						"a64-csp-real-neg-delete-site-and-saves",
						xavA64CspUpdEnt(
							secF(noSite),
							e,
							func(x []any) []any {
								return xavA64CspSetNth(x, 4, nop3(nth(4, x)))
							},
						),
						"has no site record",
					},
					[]any{
						"a64-csp-real-neg-wrong-reload-slot",
						insF(func(xs []any) []any {
							return xavA64CspSetNth(xs, ri, []any{alHead(alAt(v, ri)), r, 29, alWrap((off - 8))})
						}),
						"differs from the machine saves",
					},
					[]any{
						"a64-csp-real-neg-saved-reg-clobbered",
						xavA64CspUpdEnt(
							secF(func(s []any) []any {
								return xavA64CspLmap(
									func(x any) any {
										if (pairp(x) && alEqual(xavA64CspHead(x), "site") && alEqual(nth(1, x), k)) {
											return []any{
												alSym("site"),
												k,
												alCons(alSym("plan"), xavA64CspLmap(
													func(p any) any {
														if alEqual(p, ent) {
															return []any{"x9", nth(1, p), nth(2, p)}
														} else {
															return p
														}
													},
													alTail(nth(2, x)),
												)),
											}
										} else {
											return x
										}
									},
									s,
								)
							}),
							e,
							func(x []any) []any {
								return xavA64CspInsert(
									xavA64CspSetNth(
										x,
										4,
										xavA64CspSetNth(
											xavA64CspSetNth(nth(4, x), si, []any{alHead(alAt(v, si)), 9, 29, off}),
											ri,
											[]any{alHead(alAt(v, ri)), 9, 29, off},
										),
									),
									alWrap((k + 1)),
									[]any{alSym("movz"), 9, 0, 0},
								)
							},
						),
						"written between the call and its reload",
					},
				}
			}
		}(),
	)
}

// The reload-before-capture mutation of the site `(e k ...)`: when `x0` is saved and the call's result is captured by
// `mov Xd, x0` before the `x0` reload, the reload and the capture swap places (the result token is lost).
// local
func xavA64CspCaptureMut(form []any, pick []any) []any {
	e := nth(0, pick)
	k := nth(1, pick)
	fe := nth(e, nth(4, form))
	v := alApply(vec, nth(4, fe))
	site := xavListFold(
		func(a any, x any) any {
			if (pairp(x) && alEqual(xavA64CspHead(x), "site") && alEqual(nth(1, x), k)) {
				return x
			} else {
				return a
			}
		},
		nil,
		xavA64CspDropN(nth(2, nth(6, fe)), 7),
	)
	x0 := xavListFold(
		func(a any, p any) any {
			if alEqual(nth(0, p), "x0") {
				return p
			} else {
				return a
			}
		},
		nil,
		alTail(nth(2, site)),
	)
	ri := func() any {
		if (x0 == nil) {
			return -1
		} else {
			return xavA64CspFind(
				v,
				alWrap((k + 1)),
				1,
				func(x []any) bool {
					return (alTruthy(member(alHead(x), []any{alSym("ldur-x"), alSym("ldr-x")})) &&
						alEqual(alTail(x), []any{0, 29, nth(2, x0)}))
				},
			)
		}
	}()
	ci := func() any {
		if (ri < 0) {
			return -1
		} else {
			return xavA64CspFind(
				v,
				alWrap((k + 1)),
				1,
				func(x []any) bool {
					return (alEq(alHead(x), alSym("mov-rr")) && alEqual(nth(2, x), 0))
				},
			)
		}
	}()
	if ((ci < 0) || (ci > ri)) {
		return nil
	} else {
		return []any{
			[]any{
				"a64-csp-real-neg-reload-before-capture",
				xavA64CspUpdEnt(
					form,
					e,
					func(x []any) []any {
						return xavA64CspSetNth(
							x,
							4,
							xavA64CspSetNth(xavA64CspSetNth(nth(4, x), ci, alAt(v, ri)), ri, alAt(v, ci)),
						)
					},
				),
				"no longer held anywhere",
			},
		}
	}
}

// Binding mutations of entry `e` of dump `form`: a deleted or shifted imap range, a def bound outside its range, an
// unknown AIR function, a moved call origin.
// local
func xavA64CspBindMuts(form []any, e int64) []any {
	fe := nth(e, nth(4, form))
	s := nth(2, nth(6, fe))
	rs := alTail(alTail(nth(3, s)))
	secF := func(f func([]any) []any) []any {
		return xavA64CspUpdEnt(
			form,
			e,
			func(x []any) []any {
				return xavA64CspUpdSec(x, f)
			},
		)
	}
	ds := alTail(nth(4, s))
	d0 := xavListFold(
		func(a any, d any) any {
			if ((a == nil) && (!(alTruthy(xavStrStartsWithP(nth(2, d), "="))))) {
				return d
			} else {
				return a
			}
		},
		nil,
		ds,
	)
	ds_2 := xavListFold(
		func(a []any, d any) []any {
			if alEqual(d, d0) {
				return a
			} else {
				return append(a, []any{d})
			}
		},
		nil,
		ds,
	)
	far := xavListFold(
		func(a any, r any) any {
			if ((a == nil) && (nth(4, r) < nth(3, alHead(rs)))) {
				return r
			} else {
				return a
			}
		},
		nil,
		reverse(rs),
	)
	return []any{
		[]any{
			"a64-csp-real-neg-imap-delete",
			secF(func(x []any) []any {
				return xavA64CspSetNth(x, 3, alCons(alSym("imap"), alCons(nth(1, nth(3, x)), alTail(rs))))
			}),
			"imap",
		},
		[]any{
			"a64-csp-real-neg-imap-shift",
			secF(func(x []any) []any {
				r0 := alHead(rs)
				return xavA64CspSetNth(
					x,
					3,
					alCons(alSym("imap"), alCons(nth(1, nth(3, x)), alCons([]any{nth(0, r0), nth(1, r0), nth(2, r0), nth(3, r0), alWrap((nth(4, r0) + 1))}, alTail(rs)))),
				)
			}),
			"imap",
		},
		[]any{
			"a64-csp-real-neg-imap-fn",
			secF(func(x []any) []any {
				return xavA64CspSetNth(x, 3, alCons(alSym("imap"), alCons([]any{alSym("fn"), "no_such_fn"}, rs)))
			}),
			"names no AIR-L function",
		},
		[]any{
			"a64-csp-real-neg-def-anchor",
			secF(func(x []any) []any {
				return xavA64CspSetNth(
					x,
					4,
					alCons(alSym("def"), alCons([]any{
						nth(0, d0),
						[]any{[]any{alSym("main"), alWrap((nth(1, alHead(nth(1, d0))) + 1)), 0}},
						nth(2, d0),
					}, alTail(ds_2))),
				)
			}),
			"def",
		},
	}
}

// Kernel exercising -O2 PTW cold range traps (`rt_err_i32_rng`, `rt_err_u8_rng`) and nogc `u8-vec-u16-at` under [A-CSP].
// local
func xavA64CspPtwRngSrc() string {
	return alCat("(def noinl-id ((x i64)) -> i64 (if (fx= x 999999999) (fx+ x 1) x))\n", "(def i32-fill ((v !i32-vec) (i i64) (n i64) (b i64)) -> !i32-vec\n", "  (if (fx>= i n) v (i32-fill (i32-vec-set v i (fx- b (fx* i 17))) (fx+ i 1) n b)))\n", "(def u8-fill ((v !u8-vec) (i i64) (n i64) (b i64)) -> !u8-vec\n", "  (if (fx>= i n) v (u8-fill (u8-vec-set v i (fx+ b i)) (fx+ i 1) n b)))\n", "(def main () -> i64\n", "  (let ((a (i32-fill (i32-vec-make 8 0) 0 8 (noinl-id 77)))\n", "        (u (u8-fill (u8-vec-make 8 0) 0 8 (noinl-id 7))))\n", "    (fx+ (i32-vec-ref a 0) (u8-vec-u16-at u 0))))\n", "(main)\n")
}

// Kernel exercising -O2 R5-unboxed `(fix)` loop IV (`_r5ub_0` in `x24`) across a cold `rt_fbip_i32_vec_set` safepoint.
// local
func xavA64CspR5ubShiftSrc() string {
	return alCat("(def- shift-loop ((a !i32-vec) (ub i64) (j i64) (key i64) (ks i64)) -> !i32-vec\n", "  (if (and (fx>= j 0) (fx> (i32-vec-ref a (fx+ ub j)) ks))\n", "    (let ((uj (i32-vec-ref a (fx+ ub j))))\n", "      (shift-loop (i32-vec-set a (fx+ ub (fx+ j 1)) uj) ub (fx- j 1) key ks))\n", "    (i32-vec-set a (fx+ ub (fx+ j 1)) key)))\n", "(def main () -> i64\n", "  (let* (((a !i32-vec) (i32-vec-make 16 5))\n", "         ((b !i32-vec) (shift-loop a 0 10 1 2)))\n", "    (i32-vec-ref b 0)))\n", "(main)\n")
}

// Kernel exercising back-to-back fused `l.<cmp>` + `l.select` chains reusing `x0` under [A-CSP] (`xa-be-a64-ev-anchor`).
// local
func xavA64CspFusedSelChainSrc() string {
	return alCat("(def sink (ok a b) (if ok (len a) (len b)))\n", "(def probe ((s str) (n i64)) -> i64 (if (fx= n 999999999) 0 (fx+ (len s) n)))\n", "(def check-chain ((s str) b0 b1 b2)\n", "  (let* ((m (if (fx>= (len s) 4) (probe s (fx- (len s) 4)) -1))\n", "         (a8 (and (fx>= m 0) (fx= (fxand m 7) 0))))\n", "    (sink (and b0 b1 b2 a8) (cat \"x=\" (str m)) (cat (str b0) (str b1) (str b2) (str m)))))\n", "(def main () (check-chain \"0123456789\" t t t))\n", "(main)\n")
}

// Kernel exercising an SLP-vectorized function (`has-simd = t`, `ldur-q` + `v-dup-d`) whose `f64` call result is saved
// into a callee-saved FPR via `v-mov` across a second call and used afterwards under [A-CSP].
// local
func xavA64CspSimdVmovSrc() string {
	return alCat("(struct Pose (x f64) (y f64) (th f64))\n", "(def fcos-w (x)\n", "  (if (f64> x 100.0) (fcos-w (f64- x 1.0)) (f64- 1.0 (f64* 0.5 (f64* x x)))))\n", "(def fsin-w (x)\n", "  (if (f64> x 100.0) (fsin-w (f64- x 1.0)) (f64- x (f64* 0.16666666666666666 (f64* x (f64* x x))))))\n", "(def- wrap ((x f64)) -> f64 (if (f64> x 3.14) (wrap (f64- x 6.28)) x))\n", "(def- compose ((a Pose) (b Pose)) -> Pose\n", "  (let* ((u (wrap (Pose-th a))) (v (wrap (Pose-th b)))\n", "         (c (fcos-w u)) (s (fsin-w u)) (x (Pose-x b)) (y (Pose-y b)))\n", "    (make-Pose (f64+ (Pose-x a) (f64- (f64* c x) (f64* s y)))\n", "               (f64+ (Pose-y a) (f64+ (f64* s x) (f64* c y))) (wrap (f64+ u v)))))\n", "(def se2-compose ((a Pose) (b Pose)) -> Pose (compose a b))\n", "(def main () -> i64\n", "  (let* ((r1 (se2-compose (make-Pose 1.5 -2.0 0.25) (make-Pose 3.0 4.0 0.5)))\n", "         (r2 (se2-compose r1 (make-Pose -1.0 2.5 -0.3))))\n", "    (if (f64> (Pose-x r2) 0.0) 1 0)))\n", "(main)\n")
}

// Real-dump csp fixtures: `(pos negs strict-negs)` built from compiled `-v2` dumps, or a diagnostic string.
// !caps: (!fs !exec !try)
func xavA64CspRealCases(comp string, td string) any {
	fa := xavA64CspRealDump(comp, td, "a64_csp_real", xavA64CspRealSrc(), nil)
	fb := xavA64CspRealDump(comp, td, "a64_csp_far", xavA64CspFarSrc(), nil)
	fc := xavA64CspRealDump(comp, td, "a64_csp_ptw_rng", xavA64CspPtwRngSrc(), true)
	fd := xavA64CspRealDump(comp, td, "a64_csp_r5ub_shift", xavA64CspR5ubShiftSrc(), true)
	fe := xavA64CspRealDump(comp, td, "a64_csp_fused_sel", xavA64CspFusedSelChainSrc(), true)
	ff := xavA64CspRealDump(comp, td, "a64_csp_simd_vmov", xavA64CspSimdVmovSrc(), true)
	if stringp(fa) {
		return fa
	} else if stringp(fb) {
		return fb
	} else if stringp(fc) {
		return fc
	} else if stringp(fd) {
		return fd
	} else if stringp(fe) {
		return fe
	} else if stringp(ff) {
		return ff
	} else {
		pick := xavA64CspPickSite(nth(4, fa), 0)
		pfar := xavA64CspPickFar(nth(4, fb), 0)
		if (pick == nil) {
			return "real csp dump has no val cold-safepoint site"
		} else if (pfar == nil) {
			return "far-offset csp dump has no save slot below x29 - 256"
		} else {
			far := xavA64CspFarMuts(fb, pfar)
			return []any{
				alCons([]any{"a64-csp-real-pos", nil, fa}, alCons([]any{"a64-csp-real-ptw-rng-o2", nil, fc}, alCons([]any{"a64-csp-real-r5ub-shift-o2", nil, fd}, alCons([]any{"a64-csp-real-fused-sel-chain-o2", nil, fe}, alCons([]any{"a64-csp-real-simd-vmov-o2", nil, ff}, nth(0, far)))))),
				append(
					xavA64CspSiteMuts(fa, pick),
					append(xavA64CspCaptureMut(fa, pick), append(xavA64CspBindMuts(fa, nth(0, pick)), nth(1, far))),
				),
				[]any{
					[]any{
						"a64-csp-real-neg-v1-root",
						alCons(alSym("xa-air-a64-mir-dump"), alTail(xavA64CspTakeN(fa, 5))),
						"requires --legacy-dump",
					},
				},
			}
		}
	}
}

// Parsed `-v2` dump form of the kernel `src` compiled under the name `nm` in `td` (`o2` selects `-O2`), or a diagnostic.
// local
// !caps: (!fs !exec !try)
func xavA64CspRealDump(comp string, td string, nm string, src string, o2 bool) any {
	sp := xavPathJoin(td, alCat(nm, ".aln"))
	dp := xavPathJoin(td, alCat(nm, ".a64dump"))
	_w := writeFile(sp, src)
	fn := func() any { if alTruthy(o2) { return "xa-dump-air-a64-mir-o2-to" }; return "xa-dump-air-a64-mir-to" }()
	ok, msg := xavRunCmd([]any{comp, "--call", fn, "--aln-file-arg", sp, "--arg", dp}, alCat("dump-a64 ", nm))
	if (!alTruthy(ok)) {
		return msg
	} else {
		return alHead(parseLisp(readFile(dp)))
	}
}

// Run the real-dump csp fixtures (xav-a64-csp-real-cases) under Tier A with `--strict-binding` and without
// `--legacy-dump` (the -v1 root case): the number of cases, or the first failure.
// local
// !caps: (!fs !exec !try)
func xavA64CspRunReal(comp string, td string, rtA []any) any {
	rc := xavA64CspRealCases(comp, td)
	if stringp(rc) {
		return alCat("A64 csp real-dump fixtures: ", rc)
	} else {
		okp, np, errp := xavA64RunPosLoop(nth(0, rc), xavA64CspStrictTbls(rtA), rtA, 0)
		if (okp == nil) {
			return errp
		} else {
			okn, nn, errn := xavA64RunNegLoop(
	xavA64CspLmap(
		func(c any) any {
			return []any{nth(0, c), nil, nth(1, c), nth(2, c)}
		},
		append(nth(1, rc), nth(2, rc)),
	),
	xavA64CspStrictTbls(rtA),
	rtA,
	0,
)
			if (okn == nil) {
				return errn
			} else {
				return alWrap((np + nn))
			}
		}
	}
}

