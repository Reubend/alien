// [Alien pure view (go) | 53 fns, 0 structs | 2 effectful]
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

// Negative W7-4 fixtures (W6-A open R3): the sandbox fuel word [x28 + 328] takes only the compiler fuel tick (the
// current fuel minus a positive immediate, stored right after its subs-i and right before its b.lt trap), so guest
// code can neither reset nor raise its own budget nor run it past zero into a signed wraparound.
// local
func xavA64NegW7FuelCases() []any {
	return []any{
		[]any{
			"a64-neg-w7-fuel-const-reset",
			nil,
			xavA64Dump(
				"xfn_w7a1",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a1"},
					[]any{alSym("movz"), 16, 1000, 0},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-increment",
			nil,
			xavA64Dump(
				"xfn_w7a2",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a2"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("add-i"), 16, 16, 1000},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-noop-store",
			nil,
			xavA64Dump(
				"xfn_w7a3",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a3"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-fp-store",
			nil,
			xavA64Dump(
				"xfn_w7a4",
				[]any{[]any{alSym("lbl"), "xfn_w7a4"}, []any{alSym("str-d"), 0, 28, 328}, []any{alSym("ret")}},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-two-copies",
			nil,
			xavA64Dump(
				"xfn_w7a5",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a5"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("ldr-x"), 17, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 100},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("subs-i"), 17, 17, 1},
					[]any{alSym("str-x"), 17, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-tc-alias-store",
			nil,
			xavA64Dump(
				"xfn_w7a6",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a6"},
					[]any{alSym("add-i"), 1, 28, 328},
					[]any{alSym("movz"), 16, 1000, 0},
					[]any{alSym("str-x"), 16, 1, 0},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-sub-zero",
			nil,
			xavA64Dump(
				"xfn_w7a7",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a7"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 0},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-stale-across-bl",
			nil,
			xavA64Dump(
				"xfn_w7a8",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a8"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("stur-x"), 19, 29, -16},
					[]any{alSym("ldr-x"), 19, 28, 328},
					[]any{alSym("subs-i"), 19, 19, 1},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("str-x"), 19, 28, 328},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-pair-store",
			nil,
			xavA64Dump(
				"xfn_w7a9",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a9"},
					[]any{alSym("stp-off"), 0, 1, 28, 41},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to private TC slot [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-merge-forged",
			nil,
			xavA64Dump(
				"xfn_w7a10",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a10"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("cbz"), 0, ".Lw7f"},
					[]any{alSym("movz"), 16, 9, 0},
					[]any{alSym("lbl"), ".Lw7f"},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-sub-reg",
			nil,
			xavA64Dump(
				"xfn_w7a11",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a11"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("sub-r"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328]",
		},
		[]any{
			"a64-neg-w7-fuel-fd-loop-wrap",
			nil,
			xavA64Dump(
				"xfn_w7a12",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a12"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("lbl"), ".Lw7l"},
					[]any{alSym("subs-i"), 16, 16, 4095},
					[]any{alSym("cbnz"), 0, ".Lw7l"},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328] written",
		},
		[]any{
			"a64-neg-w7-fuel-store-no-trap",
			nil,
			xavA64Dump(
				"xfn_w7a13",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a13"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 4095},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("ret")},
				},
			),
			"not directly followed by the b.lt",
		},
		[]any{
			"a64-neg-w7-fuel-trap-bogus-label",
			nil,
			xavA64Dump(
				"xfn_w7a14",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a14"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", ".Lw7n"},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lw7n"},
					[]any{alSym("ret")},
				},
			),
			"not directly followed by the b.lt",
		},
		[]any{
			"a64-neg-w7-fuel-sub-not-adjacent",
			nil,
			xavA64Dump(
				"xfn_w7a15",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a15"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
			"not directly after the subs-i",
		},
		[]any{
			"a64-neg-w7-fuel-sub-no-flags",
			nil,
			xavA64Dump(
				"xfn_w7a16",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a16"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("sub-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
			"sandbox fuel [x28 + 328] written",
		},
		[]any{
			"a64-neg-w7-fuel-trap-not-lt",
			nil,
			xavA64Dump(
				"xfn_w7a17",
				[]any{
					[]any{alSym("lbl"), "xfn_w7a17"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "le", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
			"not directly followed by the b.lt",
		},
	}
}

// Negative W7-4 fixtures (closure environments, the AArch64 X8 port): a function that reads x9 on entry (its closure
// environment, an inter-procedural summary) is never entered by a direct, conditional or rt_tail_guard transfer with a
// forged x9 (since W9-3 such a transfer is refused unless it is the reader's own, keeping its entry x9).
// local
func xavA64NegW7EnvCases() []any {
	return []any{
		[]any{
			"a64-neg-w7-env-direct-tail",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e20",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e20"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("b"), "xfn_lam_w7e20"},
						},
					},
					[]any{
						"xfn_lam_w7e20",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e20"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("ldur-x"), 16, 0, 4},
							[]any{alSym("blr"), 16},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w7-env-direct-call",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e21",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e21"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("add-i"), 9, 0, 64},
							[]any{alSym("bl"), "xfn_lam_w7e21"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_lam_w7e21",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e21"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("ldur-x"), 16, 0, 4},
							[]any{alSym("blr"), 16},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w7-env-cond-tail",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e22",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e22"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("cbz"), 0, "xfn_lam_w7e22"},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_lam_w7e22",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e22"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("ldur-x"), 16, 0, 4},
							[]any{alSym("blr"), 16},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w7-env-tailguard-entry",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e23",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e23"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("adr-lbl"), 10, "xfn_lam_w7e23"},
							[]any{alSym("movz"), 11, 1, 0},
							[]any{alSym("b"), "rt_tail_guard"},
						},
					},
					[]any{
						"xfn_lam_w7e23",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e23"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("ldur-x"), 16, 0, 4},
							[]any{alSym("blr"), 16},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"rt_tail_guard target x10",
		},
		[]any{
			"a64-neg-w7-env-forward",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e24",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e24"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("b"), "xfn_w7e24f"},
						},
					},
					[]any{
						"xfn_w7e24f",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_w7e24f"}, []any{alSym("b"), "xfn_lam_w7e24"}},
					},
					[]any{
						"xfn_lam_w7e24",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e24"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("ldur-x"), 16, 0, 4},
							[]any{alSym("blr"), 16},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w7-env-spill-reload-read",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e25",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e25"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("b"), "xfn_lam_w7e25"},
						},
					},
					[]any{
						"xfn_lam_w7e25",
						0,
						48,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e25"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w7-env-spill-w-read",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e26",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e26"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("b"), "xfn_lam_w7e26"},
						},
					},
					[]any{
						"xfn_lam_w7e26",
						0,
						48,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e26"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("ldur-w"), 0, 29, -16},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w7-env-spill-alias-read",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e27",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e27"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("b"), "xfn_lam_w7e27"},
						},
					},
					[]any{
						"xfn_lam_w7e27",
						0,
						48,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e27"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("sub-i"), 1, 29, 16},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("ldr-x"), 0, 1, 0},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w7-env-spill-tailguard",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7e28",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e28"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("b"), "xfn_w7e28_fwd"},
						},
					},
					[]any{
						"xfn_w7e28_fwd",
						0,
						48,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7e28_fwd"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("adr-lbl"), 10, "xfn_lam_w7e28"},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("movz"), 11, 1, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("b"), "rt_tail_guard"},
						},
					},
					[]any{
						"xfn_lam_w7e28",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7e28"},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
	}
}

// Positive W7-4 fixtures: the compiler fuel tick at an entry, at a loop header, through a copy and through an exact
// TC pointer copy, and closure bodies re-entering themselves with their unmodified entry x9 (Tier A and Tier B).
// local
func xavA64W7FuelPosCases() []any {
	return []any{
		[]any{
			"a64-pos-w7-fuel-entry-tick",
			true,
			xavA64Dump(
				"xfn_w7ap1",
				[]any{
					[]any{alSym("lbl"), "xfn_w7ap1"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w7-fuel-loop-tick",
			true,
			xavA64Dump(
				"xfn_w7ap2",
				[]any{
					[]any{alSym("lbl"), "xfn_w7ap2"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("lbl"), ".Lw7h"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("add-i"), 0, 0, 8},
					[]any{alSym("cmp-i"), 0, 80},
					[]any{alSym("bcond"), "lt", ".Lw7h"},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w7-fuel-copy-tick",
			true,
			xavA64Dump(
				"xfn_w7ap3",
				[]any{
					[]any{alSym("lbl"), "xfn_w7ap3"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("mov-rr"), 17, 16},
					[]any{alSym("subs-i"), 17, 17, 4},
					[]any{alSym("str-x"), 17, 28, 328},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w7-fuel-tc-alias-tick",
			true,
			xavA64Dump(
				"xfn_w7ap4",
				[]any{
					[]any{alSym("lbl"), "xfn_w7ap4"},
					[]any{alSym("add-i"), 1, 28, 320},
					[]any{alSym("ldr-x"), 16, 1, 8},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 1, 8},
					[]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w7-env-self-tail",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_lam_w7ap5",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7ap5"},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("cbz"), 0, ".Lq"},
							[]any{alSym("b"), "xfn_lam_w7ap5"},
							[]any{alSym("lbl"), ".Lq"},
							[]any{alSym("ret")},
						},
					},
				},
			},
		},
		[]any{
			"a64-pos-w9-env-self-call",
			true,
			xavA64W87Call(
				"xfn_w7ap6",
				[]any{
					[]any{alSym("adr-lbl"), 0, "xfn_lam_w7ap6"},
					[]any{alSym("movz"), 1, 8, 0},
					[]any{alSym("movz"), 2, 1, 0},
					[]any{alSym("movz"), 3, 7, 0},
					[]any{alSym("bl"), "rt_alloc_clo"},
				},
				[]any{
					[]any{
						"xfn_lam_w7ap6",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w7ap6"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("cbz"), 0, ".Lq"},
							[]any{alSym("bl"), "xfn_lam_w7ap6"},
							[]any{alSym("lbl"), ".Lq"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			),
		},
		[]any{
			"a64-pos-w7-env-spill-slowpath",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w7ap7",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7ap7"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("b"), "xfn_w7ap7_callee"},
						},
					},
					[]any{
						"xfn_w7ap7_callee",
						0,
						48,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w7ap7_callee"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("movz"), 0, 24, 0},
							[]any{alSym("bl"), "rt_alloc"},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("movz"), 0, 0, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
		},
	}
}

// Negative W8-1 fixtures: a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from
// as the environment x9 (two guarded closures, a swapped or stale environment), a root entrypoint never reads x9, and
// a cold fuel trap stub only calls or branches to rt_sandbox_fuel_err.
// local
func xavA64NegW8Cases() []any {
	return []any{
		[]any{
			"a64-neg-w8-mixed-blr",
			nil,
			xavA64Dump(
				"xfn_w8a1",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"mixed closure code word and environment",
		},
		[]any{
			"a64-neg-w8-mixed-br",
			nil,
			xavA64Dump(
				"xfn_w8a2",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a2"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"mixed closure code word and environment",
		},
		[]any{
			"a64-neg-w8-mixed-tailguard",
			nil,
			xavA64Dump(
				"xfn_w8a3",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a3"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("ldur-x"), 10, 0, 4},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("movz"), 11, 1, 0},
					[]any{alSym("b"), "rt_tail_guard"},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"rt_tail_guard through x10 with the code word of a guarded closure other than the closure environment x9",
		},
		[]any{
			"a64-neg-w8-env-swap-after-load",
			nil,
			xavA64Dump(
				"xfn_w8a4",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a4"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 9, 4},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"mixed closure code word and environment",
		},
		[]any{
			"a64-neg-w8-stale-env-copy",
			nil,
			xavA64Dump(
				"xfn_w8a5",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a5"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("mov-rr"), 2, 9},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("ldur-x"), 16, 2, 4},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"mixed closure code word and environment",
		},
		[]any{
			"a64-neg-w8-root-reads-x9",
			nil,
			xavA64Dump(
				"xfn_w8a6",
				[]any{[]any{alSym("lbl"), "xfn_w8a6"}, []any{alSym("ldur-x"), 0, 9, 36}, []any{alSym("ret")}},
			),
			"root entrypoint reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w8-root-forward",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w8a7",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_w8a7"}, []any{alSym("b"), "xfn_lam_w8a7"}},
					},
					[]any{
						"xfn_lam_w8a7",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_w8a7"},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"xfn_w8a7@1: function xfn_lam_w8a7 reads x9 as its closure environment but is entered directly",
		},
		[]any{
			"a64-neg-w8-root-top-init",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn___air_top_init",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn___air_top_init"},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_w8a8",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w8a8"},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("b"), "xfn___air_top_init"},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"root entrypoint reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w8-fuel-stub-branch-back",
			nil,
			xavA64Dump(
				"xfn_w8a9",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a9"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("lbl"), ".Lw8h"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", ".Lsbf_w8"},
					[]any{alSym("add-i"), 0, 0, 8},
					[]any{alSym("cmp-i"), 0, 80},
					[]any{alSym("bcond"), "lt", ".Lw8h"},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lsbf_w8"},
					[]any{alSym("b"), ".Lw8h"},
				},
			),
			"not directly followed by the b.lt",
		},
		[]any{
			"a64-neg-w8-fuel-stub-cond-back",
			nil,
			xavA64Dump(
				"xfn_w8a10",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a10"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("lbl"), ".Lw8h"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", ".Lsbf_w8"},
					[]any{alSym("add-i"), 0, 0, 8},
					[]any{alSym("cmp-i"), 0, 80},
					[]any{alSym("bcond"), "lt", ".Lw8h"},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lsbf_w8"},
					[]any{alSym("cbz"), 0, ".Lw8h"},
					[]any{alSym("bl"), "rt_sandbox_fuel_err"},
					[]any{alSym("brk"), 0},
				},
			),
			"not directly followed by the b.lt",
		},
	}
}

// Negative W8-1 review R2 fixtures: a closure body that branches back to its entry with a forged x9, environment
// readers without a verified producer (a dead lambda stub, a reader-only cycle), csel or a CFG join putting another
// guarded closure in x9, and a cold fuel trap stub behind two labels.
// local
func xavA64NegW8r2Cases() []any {
	return []any{
		[]any{
			"a64-neg-w8-self-branch-env",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w8a11",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w8a11"},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("ldur-x"), 16, 0, 4},
							[]any{alSym("br"), 16},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_w8a11f",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w8a11f"},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("cbz"), 0, ".Lq"},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("b"), "xfn_w8a11f"},
							[]any{alSym("lbl"), ".Lq"},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"branch back to the entry of a function that reads x9",
		},
		[]any{
			"a64-neg-w8-dead-lambda-stub",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w8a12",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_w8a12"}, []any{alSym("ldur-x"), 0, 9, 36}, []any{alSym("ret")}},
					},
					[]any{
						"xfn_lam_w8a12",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_lam_w8a12"}, []any{alSym("b"), "xfn_w8a12"}},
					},
				},
			},
			"root entrypoint reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w8-mutual-recursion",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w8a13a",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w8a13a"},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("adr-lbl"), 1, "xfn_w8a13b"},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_w8a13b",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w8a13b"},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("adr-lbl"), 1, "xfn_w8a13a"},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"root entrypoint reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w8-csel-env",
			nil,
			xavA64Dump(
				"xfn_w8a14",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a14"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 9, 4},
					[]any{alSym("cmp-i"), 2, 0},
					[]any{alSym("csel"), 9, 0, 1, "eq"},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"closure environment",
		},
		[]any{
			"a64-neg-w8-merge-env",
			nil,
			xavA64Dump(
				"xfn_w8a15",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a15"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("cbz"), 2, ".La"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("b"), ".Lb"},
					[]any{alSym("lbl"), ".La"},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("lbl"), ".Lb"},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"mixed closure code word and environment",
		},
		[]any{
			"a64-neg-w8-fuel-stub-label-chain",
			nil,
			xavA64Dump(
				"xfn_w8a16",
				[]any{
					[]any{alSym("lbl"), "xfn_w8a16"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("lbl"), ".Lw8h"},
					[]any{alSym("ldr-x"), 16, 28, 328},
					[]any{alSym("subs-i"), 16, 16, 1},
					[]any{alSym("str-x"), 16, 28, 328},
					[]any{alSym("bcond"), "lt", ".Lsbf_w8"},
					[]any{alSym("add-i"), 0, 0, 8},
					[]any{alSym("cmp-i"), 0, 80},
					[]any{alSym("bcond"), "lt", ".Lw8h"},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lsbf_w8"},
					[]any{alSym("lbl"), ".Lsbf2_w8"},
					[]any{alSym("b"), ".Lw8h"},
				},
			),
			"not directly followed by the b.lt",
		},
	}
}

// Positive W8-1 fixtures: closure transfers whose environment x9 is the closure the code word came from (copied
// before the load, loaded through x9 itself, one of two guarded closures, through rt_tail_guard), and a dead closure
// body that reads x9 (no root entrypoint).
// local
func xavA64W8PosCases() []any {
	return []any{
		[]any{
			"a64-pos-w8-copy-then-load",
			true,
			xavA64Dump(
				"xfn_w8ap1",
				[]any{
					[]any{alSym("lbl"), "xfn_w8ap1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("ldur-x"), 16, 1, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w8-load-via-x9",
			true,
			xavA64Dump(
				"xfn_w8ap2",
				[]any{
					[]any{alSym("lbl"), "xfn_w8ap2"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 9, 4},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w8-tailguard-env",
			true,
			xavA64Dump(
				"xfn_w8ap3",
				[]any{
					[]any{alSym("lbl"), "xfn_w8ap3"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("ldur-x"), 10, 1, 4},
					[]any{alSym("movz"), 11, 1, 0},
					[]any{alSym("b"), "rt_tail_guard"},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w8-dead-lambda-reader",
			true,
			xavA64Dump(
				"xfn_lam_w8ap4",
				[]any{
					[]any{alSym("lbl"), "xfn_lam_w8ap4"},
					[]any{alSym("ldur-x"), 0, 9, 36},
					[]any{alSym("ret")},
				},
			),
		},
	}
}

// Build a W8-7 AArch64 fixture: function `fname` running `pre` (which leaves a closure in x0), then the guarded closure
// call through x0's code word with x0 as the environment x9, plus the extra function entries `more`.
// local
func xavA64W87Call(fname string, pre []any, more []any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump"),
		"a64-test",
		nil,
		nil,
		alCons([]any{
			fname,
			0,
			32,
			true,
			append(
				[]any{
					[]any{alSym("lbl"), fname},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
				},
				append(
					pre,
					[]any{
						[]any{alSym("and-bm"), 17, 0, 0, 2},
						[]any{alSym("cmp-i"), 17, 4},
						[]any{alSym("bcond"), "ne", ".Lx"},
						[]any{alSym("ldur-x"), 17, 0, 12},
						[]any{alSym("cmp-i"), 17, 1},
						[]any{alSym("bcond"), "ne", ".Lx"},
						[]any{alSym("mov-rr"), 9, 0},
						[]any{alSym("ldur-x"), 16, 0, 4},
						[]any{alSym("blr"), 16},
						[]any{alSym("lbl"), ".Lx"},
						[]any{alSym("mov-rr"), 31, 29},
						[]any{alSym("ldp-post"), 29, 30, 31, 2},
						[]any{alSym("ret")},
					},
				),
			),
		}, more),
	}
}

// A one-instruction-body AArch64 closure body `fname` reading its first captured slot `[x9 + 36]`.
// local
func xavA64W87Reader(fname string) []any {
	return []any{
		fname,
		0,
		32,
		true,
		[]any{[]any{alSym("lbl"), fname}, []any{alSym("ldur-x"), 0, 9, 36}, []any{alSym("ret")}},
	}
}

// Negative W8-7 fixtures: a static closure record (40 bytes, no captured slot) never reaches a closure body that reads
// its captured values from x9 (its own code word, rt_call_clo, another function, a direct, rt_tail_guard or back-edge
// transfer, a frame spill), and a same-unit record (or, in Tier B, any record) names a function of the dump.
// local
func xavA64NegW87Cases() []any {
	return []any{
		[]any{
			"a64-neg-w87-sclo-codeword-call",
			nil,
			xavA64W87Call(
				"xfn_w87a1",
				[]any{[]any{alSym("adr-lbl-add"), 0, "xclo_lam_t_8751", 4}},
				[]any{xavA64W87Reader("xfn_lam_8751")},
			),
			"xfn_w87a1: static closure record xclo_lam_t_8751 materialized for xfn_lam_8751, which reads x9",
		},
		[]any{
			"a64-neg-w87-sclo-callclo",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w87a2",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w87a2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl-add"), 0, "xclo_lam_f4_8752", 4},
							[]any{alSym("movz"), 1, 0, 0},
							[]any{alSym("bl"), "rt_call_clo"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("xfn_lam_8752"),
				},
			},
			"xfn_w87a2: static closure record xclo_lam_f4_8752 materialized for xfn_lam_8752, which reads x9",
		},
		[]any{
			"a64-neg-w87-sclo-pass-value",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w87a3",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w87a3"},
							[]any{alSym("adr-lbl-add"), 0, "xclo_lam_t_8753", 4},
							[]any{alSym("b"), "xfn_w87a3b"},
						},
					},
					nth(0, nth(4, xavA64W87Call("xfn_w87a3b", nil, nil))),
					xavA64W87Reader("xfn_lam_8753"),
				},
			},
			"xfn_w87a3: static closure record xclo_lam_t_8753 materialized for xfn_lam_8753, which reads x9",
		},
		[]any{
			"a64-neg-w87-sclo-direct-env",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w87a4",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w87a4"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl-add"), 0, "xclo_w87a4", 4},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("bl"), "xfn_lam_8754"},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("xfn_lam_8754"),
				},
			},
			"xfn_w87a4@8: function xfn_lam_8754 reads x9 as its closure environment but is entered with a static closure record in x9",
		},
		[]any{
			"a64-neg-w87-sclo-tailguard-entry",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w87a5",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w87a5"},
							[]any{alSym("adr-lbl-add"), 0, "xclo_w87a5", 4},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("adr-lbl"), 10, "xfn_lam_8755"},
							[]any{alSym("movz"), 11, 1, 0},
							[]any{alSym("b"), "rt_tail_guard"},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("xfn_lam_8755"),
				},
			},
			"xfn_w87a5@8: rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
		[]any{
			"a64-neg-w87-sclo-back-edge",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					nth(0, nth(4, xavA64W87Call("xfn_w87a6", nil, nil))),
					[]any{
						"xfn_w87a6p",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w87a6p"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Ly"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("ldur-x"), 16, 0, 4},
							[]any{alSym("blr"), 16},
							[]any{alSym("lbl"), ".Ly"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_lam_8756",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_lam_8756"},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("cbz"), 0, ".Lq"},
							[]any{alSym("adr-lbl-add"), 9, "xclo_w87a6", 4},
							[]any{alSym("and-bm"), 17, 9, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lq"},
							[]any{alSym("b"), "xfn_lam_8756"},
							[]any{alSym("lbl"), ".Lq"},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"xfn_lam_8756@7: branch back to the entry of a function that reads x9 as its closure environment with an x9 that is not a guarded closure (or is a static closure record)",
		},
		[]any{
			"a64-neg-w87-sclo-spill-env",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w87a7",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w87a7"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("adr-lbl-add"), 0, "xclo_w87a7", 4},
							[]any{alSym("stur-x"), 0, 29, -16},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("and-bm"), 17, 9, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("bl"), "xfn_lam_8757"},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("xfn_lam_8757"),
				},
			},
			"xfn_w87a7@10: function xfn_lam_8757 reads x9 as its closure environment but is entered with a static closure record in x9",
		},
		[]any{
			"a64-neg-w87-sclo-undefined",
			nil,
			xavA64W87Call("xfn_w87a8", []any{[]any{alSym("adr-lbl-add"), 0, "xclo_lam_t_8758", 4}}, nil),
			"xfn_w87a8: static closure record xclo_lam_t_8758 of a function this dump does not define",
		},
		[]any{
			"a64-neg-w87-sclo-objpfx-lambda",
			nil,
			xavA64Dump(
				"xfn_w87a9",
				[]any{
					[]any{alSym("lbl"), "xfn_w87a9"},
					[]any{alSym("adr-lbl-add"), 0, "o5a1_xclo_lam_f2_8759", 4},
					[]any{alSym("ret")},
				},
			),
			"xfn_w87a9: static closure record o5a1_xclo_lam_f2_8759 of a function this dump does not define",
		},
		[]any{
			"a64-neg-w87-sclo-toplevel-reader",
			nil,
			xavA64W87Call(
				"xfn_w87a10",
				[]any{[]any{alSym("adr-lbl-add"), 0, "xclo_w87a10r", 4}},
				[]any{
					xavA64W87Reader("xfn_w87a10r"),
					[]any{
						"xfn_w87a10p",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w87a10p"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Ly"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("bl"), "xfn_w87a10r"},
							[]any{alSym("lbl"), ".Ly"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			),
			"xfn_w87a10: static closure record xclo_w87a10r materialized for xfn_w87a10r, which reads x9",
		},
		[]any{
			"a64-neg-w87-sclo-forwarding-reader",
			nil,
			xavA64W87Call(
				"xfn_w87a11",
				[]any{[]any{alSym("adr-lbl-add"), 0, "xclo_lam_t_8760", 4}},
				[]any{
					[]any{
						"xfn_lam_8760",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_lam_8760"}, []any{alSym("b"), "xfn_lam_8761"}},
					},
					xavA64W87Reader("xfn_lam_8761"),
				},
			),
			"xfn_w87a11: static closure record xclo_lam_t_8760 materialized for xfn_lam_8760, which reads x9",
		},
		[]any{
			"a64-neg-w87-sclo-cross-unit-tier-b",
			true,
			xavA64Dump(
				"xfn_w87a12",
				[]any{
					[]any{alSym("lbl"), "xfn_w87a12"},
					[]any{alSym("adr-lbl-add"), 0, "xclo:w87ext", 4},
					[]any{alSym("ret")},
				},
			),
			"xfn_w87a12: static closure record xclo:w87ext of a function this dump does not define",
		},
		[]any{
			"a64-neg-r85-ext-xfn-colon-reader",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn:r85g1",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn:r85g1"},
							[]any{alSym("adr-lbl"), 11, "xfn:r85e1"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("xfn:r85e1"),
				},
			},
			"xfn:r85e1: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment",
		},
		[]any{
			"a64-neg-r85-ext-objpfx-reader",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"o5a1_xfn_r85g2",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "o5a1_xfn_r85g2"},
							[]any{alSym("adr-lbl"), 11, "o5a1_xfn_r85e2"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("o5a1_xfn_r85e2"),
				},
			},
			"o5a1_xfn_r85e2: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment",
		},
		[]any{
			"a64-neg-r85-ext-alien-reader",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_r85g3",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r85g3"},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("b"), "alien_r85e3"},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("alien_r85e3"),
				},
			},
			"forbidden AArch64 MIR function label outside the user code namespaces: alien_r85e3",
		},
		[]any{
			"a64-neg-r85-cross-unit-xfn-colon-tier-b",
			true,
			xavA64Dump(
				"xfn_r85a4",
				[]any{
					[]any{alSym("lbl"), "xfn_r85a4"},
					[]any{alSym("adr-lbl"), 0, "xfn:r85ext"},
					[]any{alSym("ret")},
				},
			),
			"xfn_r85a4@1: forbidden cross-unit code address under --strict-unpriv: xfn:r85ext",
		},
	}
}

// Negative R85b fixtures (HIGH-1, MED-1, LOW-1): caller-side cross-unit non-exported targets (`b`/`adr-lbl`/
// `rt_tail_guard`), AArch64 function-label namespace checks, non-canonical `<pfx>xclo_lam_*` unit-private records,
// and `adr-ldr-x` namespace-aware rejections.
// local
func xavA64NegR85bCases() []any {
	return []any{
		[]any{
			"a64-neg-r85b-b-plain-evil",
			nil,
			xavA64Dump(
				"xfn_r85b1",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b1"},
					[]any{alSym("movz"), 9, 42, 0},
					[]any{alSym("b"), "evil"},
				},
			),
			"xfn_r85b1@2: forbidden cross-unit call/jump to non-exported label: evil",
		},
		[]any{
			"a64-neg-r85b-b-pfxlam",
			nil,
			xavA64Dump(
				"xfn_r85b2",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b2"},
					[]any{alSym("movz"), 9, 42, 0},
					[]any{alSym("b"), "o5a1_xfn_lam_0"},
				},
			),
			"xfn_r85b2@2: forbidden cross-unit call/jump to non-exported label: o5a1_xfn_lam_0",
		},
		[]any{
			"a64-neg-r85b-b-bare-xfn",
			nil,
			xavA64Dump(
				"xfn_r85b3",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b3"},
					[]any{alSym("movz"), 9, 42, 0},
					[]any{alSym("b"), "xfn_evil"},
				},
			),
			"xfn_r85b3@2: forbidden cross-unit call/jump to non-exported label: xfn_evil",
		},
		[]any{
			"a64-neg-r85b-b-deadlam",
			nil,
			xavA64Dump(
				"xfn_r85b4",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b4"},
					[]any{alSym("movz"), 9, 42, 0},
					[]any{alSym("b"), "xfn_lam_78"},
				},
			),
			"xfn_r85b4@2: forbidden cross-unit call/jump to non-exported label: xfn_lam_78",
		},
		[]any{
			"a64-neg-r85b-tg-plain-evil",
			nil,
			xavA64Dump(
				"xfn_r85b5",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b5"},
					[]any{alSym("adr-lbl"), 10, "evil"},
					[]any{alSym("movz"), 9, 42, 0},
					[]any{alSym("b"), "rt_tail_guard"},
				},
			),
			"xfn_r85b5@3: rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
		[]any{
			"a64-neg-r85b-adr-pfxlam",
			nil,
			xavA64Dump(
				"xfn_r85b6",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b6"},
					[]any{alSym("adr-lbl"), 10, "o5a1_xfn_lam_0"},
					[]any{alSym("movz"), 9, 42, 0},
					[]any{alSym("b"), "rt_tail_guard"},
				},
			),
			"xfn_r85b6@1: forbidden cross-unit adr-lbl of non-exported code label: o5a1_xfn_lam_0",
		},
		[]any{
			"a64-neg-r85b-fn-lbl-plain",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"ground",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "ground"},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("b"), "evil"},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("evil"),
				},
			},
			"forbidden AArch64 MIR function label outside the user code namespaces: ground",
		},
		[]any{
			"a64-neg-r85b-fn-lbl-dash",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"o-5_xfn:g",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "o-5_xfn:g"},
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lx"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("b"), "o-5_xfn:evil"},
							[]any{alSym("lbl"), ".Lx"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("o-5_xfn:evil"),
				},
			},
			"forbidden AArch64 MIR function label outside the user code namespaces: o-5_xfn:g",
		},
		[]any{
			"a64-neg-r85b-ext-pfx-colon-reader",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"o5a1_xfn:r85g3",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "o5a1_xfn:r85g3"},
							[]any{alSym("adr-lbl"), 11, "o5a1_xfn:r85e3"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("o5a1_xfn:r85e3"),
				},
			},
			"o5a1_xfn:r85e3: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment",
		},
		[]any{
			"a64-neg-r85b-sclo-pfxlam-noncanon",
			nil,
			xavA64Dump(
				"xfn_r85b10",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b10"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl-add"), 0, "o5a1_xclo_lam_foo", 4},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"xfn_r85b10: static closure record o5a1_xclo_lam_foo of a function this dump does not define",
		},
		[]any{
			"a64-neg-r85b-adr-ldr-xfn-colon",
			nil,
			xavA64Dump(
				"xfn_r85b11",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b11"},
					[]any{alSym("adr-ldr-x"), 0, "xfn:foo"},
					[]any{alSym("ret")},
				},
			),
			"xfn_r85b11@1: forbidden adr-ldr-x of code or jump-table label: xfn:foo",
		},
		[]any{
			"a64-neg-r85b-adr-ldr-pfx-xfn",
			nil,
			xavA64Dump(
				"xfn_r85b12",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b12"},
					[]any{alSym("adr-ldr-x"), 0, "o5a1_xfn_foo"},
					[]any{alSym("ret")},
				},
			),
			"xfn_r85b12@1: forbidden adr-ldr-x of code or jump-table label: o5a1_xfn_foo",
		},
		[]any{
			"a64-neg-r85b-adr-ldr-pfx-jtbl",
			nil,
			xavA64Dump(
				"xfn_r85b13",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b13"},
					[]any{alSym("adr-ldr-x"), 0, "o5a1_xjtbl_3"},
					[]any{alSym("ret")},
				},
			),
			"xfn_r85b13@1: forbidden adr-ldr-x of code or jump-table label: o5a1_xjtbl_3",
		},
		[]any{
			"a64-neg-r85b-adr-ldr-alien",
			nil,
			xavA64Dump(
				"xfn_r85b14",
				[]any{
					[]any{alSym("lbl"), "xfn_r85b14"},
					[]any{alSym("adr-ldr-x"), 0, "alien_foo"},
					[]any{alSym("ret")},
				},
			),
			"xfn_r85b14@1: forbidden adr-ldr-x of code or jump-table label: alien_foo",
		},
		[]any{
			"a64-neg-r85c-xaotop-reader",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_r85c1",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r85c1"},
							[]any{alSym("adr-lbl"), 11, "xfn_xa_top_o9c3_"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("xfn_xa_top_o9c3_"),
				},
			},
			"xfn_xa_top_o9c3_: root entrypoint reads x9 as its closure environment on entry, but no verified caller in this dump passes it one",
		},
		[]any{
			"a64-neg-r85c-mid-xfn-colon-lbl",
			nil,
			xavA64Dump(
				"xfn:r85cg",
				[]any{
					[]any{alSym("lbl"), "xfn:r85cg"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("lbl"), "xfn:mid"},
					[]any{alSym("ldur-x"), 0, 9, 36},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"xfn:r85cg@5: forbidden AArch64 label definition outside local code namespaces: xfn:mid",
		},
		[]any{
			"a64-neg-r85d-wp-top-reader",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_r85d1",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r85d1"},
							[]any{alSym("adr-lbl"), 11, "xfn_r85d1e"},
							[]any{alSym("ret")},
						},
					},
					xavA64W87Reader("xfn_r85d1e"),
				},
			},
			"xfn_r85d1e: top-level function reads x9 as its closure environment on entry; the host enters it through its static closure record",
		},
		[]any{
			"a64-neg-r85d-wp-top-fwd",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_r85d2",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r85d2"},
							[]any{alSym("adr-lbl"), 11, "xfn_r85d2e"},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_r85d2e",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_r85d2e"}, []any{alSym("b"), "xfn_lam_85d2"}},
					},
					xavA64W87Reader("xfn_lam_85d2"),
				},
			},
			"xfn_r85d2e@1: function xfn_lam_85d2 reads x9 as its closure environment but is entered directly, not through the code word of its own closure (another closure may hold fewer captured slots)",
		},
	}
}

// Positive W8-7 fixtures: static closure records of functions that never read x9 (called through their code word,
// handed to rt_call_clo), a capturing lambda reached only through its heap closure, and (Tier A only) the exported
// record of another unit.
// local
func xavA64W87PosCases() []any {
	return []any{
		[]any{
			"a64-pos-w87-sclo-codeword-call",
			true,
			xavA64W87Call(
				"xfn_w87ap1",
				[]any{[]any{alSym("adr-lbl-add"), 0, "xclo_lam_t_8771", 4}},
				[]any{
					[]any{
						"xfn_lam_8771",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_lam_8771"}, []any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}},
					},
				},
			),
		},
		[]any{
			"a64-pos-w87-sclo-callclo",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_w87ap2",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_w87ap2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl-add"), 0, "xclo_lam_f4_8772", 4},
							[]any{alSym("movz"), 1, 0, 0},
							[]any{alSym("bl"), "rt_call_clo"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_lam_8772",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_lam_8772"}, []any{alSym("movz"), 0, 8, 0}, []any{alSym("ret")}},
					},
				},
			},
		},
		[]any{
			"a64-pos-w87-sclo-heap-capturing-sibling",
			true,
			xavA64W87Call(
				"xfn_w87ap3",
				[]any{
					[]any{alSym("adr-lbl"), 0, "xfn_lam_8773"},
					[]any{alSym("movz"), 1, 8, 0},
					[]any{alSym("movz"), 2, 8, 0},
					[]any{alSym("movz"), 3, 7, 0},
					[]any{alSym("bl"), "rt_alloc_clo"},
					[]any{alSym("adr-lbl-add"), 1, "xclo_lam_t_8774", 4},
				},
				[]any{
					xavA64W87Reader("xfn_lam_8773"),
					[]any{
						"xfn_lam_8774",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_lam_8774"}, []any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}},
					},
				},
			),
		},
		[]any{
			"a64-pos-w87-sclo-cross-unit-export",
			nil,
			xavA64Dump(
				"xfn_w87ap4",
				[]any{
					[]any{alSym("lbl"), "xfn_w87ap4"},
					[]any{alSym("adr-lbl-add"), 0, "xclo:w87ext", 4},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-r85-sclo-xclo-colon-call",
			true,
			xavA64W87Call(
				"xfn:r85ap5",
				[]any{[]any{alSym("adr-lbl-add"), 0, "xclo:r85h5", 4}},
				[]any{
					[]any{
						"xfn:r85h5",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn:r85h5"}, []any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}},
					},
				},
			),
		},
	}
}

// W9-3 AArch64 dump: function `fname` allocating a heap closure for `code` with `nenv` captured slots (rt_alloc_clo),
// guarding it into x9 and then running `tail` (the transfer under test, from instruction 12) inside its frame, plus
// the extra function entries `more`.
// local
func xavA64W93Heap(fname string, code string, nenv int64, tail []any, more []any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump"),
		"a64-test",
		nil,
		nil,
		alCons([]any{
			fname,
			0,
			32,
			true,
			append(
				[]any{
					[]any{alSym("lbl"), fname},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl"), 0, code},
					[]any{alSym("movz"), 1, 8, 0},
					[]any{alSym("movz"), 2, nenv, 0},
					[]any{alSym("movz"), 3, 7, 0},
					[]any{alSym("bl"), "rt_alloc_clo"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lw93x"},
					[]any{alSym("mov-rr"), 9, 0},
				},
				append(
					tail,
					[]any{
						[]any{alSym("lbl"), ".Lw93x"},
						[]any{alSym("mov-rr"), 31, 29},
						[]any{alSym("ldp-post"), 29, 30, 31, 2},
						[]any{alSym("ret")},
					},
				),
			),
		}, more),
	}
}

// W9-3 AArch64 function entry `fname` whose body is `insts` after its entry label.
// local
func xavA64W93Fn(fname string, insts []any) []any {
	return []any{fname, 0, 32, true, alCons([]any{alSym("lbl"), fname}, insts)}
}

// W9-3 AArch64 closure body `fname` that copies x9 into x4 (as compiled lambdas do), calls its first captured slot as a
// closure after an arity-`k` guard and dereferences the result: x4 is an argument of that call only when `k` is at
// least 5 (xav-env-a-clo-use).
// local
func xavA64W93CloReader(fname string, k int64) []any {
	return xavA64W93Fn(
		fname,
		[]any{
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("mov-rr"), 4, 9},
			[]any{alSym("ldur-x"), 1, 9, 36},
			[]any{alSym("and-bm"), 17, 1, 0, 2},
			[]any{alSym("cmp-i"), 17, 4},
			[]any{alSym("bcond"), "ne", ".Lq"},
			[]any{alSym("ldur-x"), 17, 1, 12},
			[]any{alSym("cmp-i"), 17, k},
			[]any{alSym("bcond"), "ne", ".Lq"},
			[]any{alSym("mov-rr"), 9, 1},
			[]any{alSym("ldur-x"), 16, 1, 4},
			[]any{alSym("blr"), 16},
			[]any{alSym("ldur-x"), 2, 0, 7},
			[]any{alSym("lbl"), ".Lq"},
			[]any{alSym("mov-rr"), 31, 29},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("ret")},
		},
	)
}

// The closure call through x0's own code word (x9 its closure) that ends most W9-3 capture-count fixtures.
// local
func xavA64W93OwnCall() []any {
	return []any{
		[]any{alSym("ldur-x"), 17, 0, 12},
		[]any{alSym("cmp-i"), 17, 1},
		[]any{alSym("bcond"), "ne", ".Lw93x"},
		[]any{alSym("ldur-x"), 16, 0, 4},
		[]any{alSym("blr"), 16},
	}
}

// Negative W9-3 fixtures (direct entry): a function that reads x9 on entry is entered only through the code word of
// its own closure or by itself with its unmodified entry x9, so another function's guarded heap closure (a direct,
// conditional or rt_tail_guard transfer), a guarded parameter, a static record laundered through a call return or
// the heap, and a branch or call back to its own entry with another closure are refused.
// local
func xavA64NegW93EntryCases() []any {
	rd := "reads x9 as its closure environment but is entered directly, not through the code word of its own closure"
	other := func(nm string) []any {
		return xavA64W93Fn(nm, []any{[]any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}})
	}
	return []any{
		[]any{
			"a64-neg-w93-heap-other-direct-b",
			nil,
			xavA64W93Heap(
				"xfn_w93a1",
				"xfn_lam_9381o",
				0,
				[]any{
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("b"), "xfn_lam_9381"},
				},
				[]any{other("xfn_lam_9381o"), xavA64W87Reader("xfn_lam_9381")},
			),
			alCat("xfn_w93a1@14: function xfn_lam_9381 ", rd),
		},
		[]any{
			"a64-neg-w93-heap-other-direct-bl",
			nil,
			xavA64W93Heap(
				"xfn_w93a2",
				"xfn_lam_9382o",
				0,
				[]any{[]any{alSym("bl"), "xfn_lam_9382"}},
				[]any{other("xfn_lam_9382o"), xavA64W87Reader("xfn_lam_9382")},
			),
			alCat("xfn_w93a2@12: function xfn_lam_9382 ", rd),
		},
		[]any{
			"a64-neg-w93-heap-other-tailguard-entry",
			nil,
			xavA64W93Heap(
				"xfn_w93a3",
				"xfn_lam_9383o",
				0,
				[]any{
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("adr-lbl"), 10, "xfn_lam_9383"},
					[]any{alSym("movz"), 11, 1, 0},
					[]any{alSym("b"), "rt_tail_guard"},
				},
				[]any{other("xfn_lam_9383o"), xavA64W87Reader("xfn_lam_9383")},
			),
			"xfn_w93a3@16: rt_tail_guard target x10 is the entry of another function that reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-w93-heap-other-cond-branch",
			nil,
			xavA64W93Heap(
				"xfn_w93a4",
				"xfn_lam_9384o",
				0,
				[]any{
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("cbz"), 1, "xfn_lam_9384"},
					[]any{alSym("ret")},
				},
				[]any{other("xfn_lam_9384o"), xavA64W87Reader("xfn_lam_9384")},
			),
			alCat("xfn_w93a4@14: function xfn_lam_9384 ", rd),
		},
		[]any{
			"a64-neg-w93-param-direct-b",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93a5",
						[]any{
							[]any{alSym("and-bm"), 17, 0, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lq"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("b"), "xfn_lam_9385"},
							[]any{alSym("lbl"), ".Lq"},
							[]any{alSym("ret")},
						},
					),
					xavA64W87Reader("xfn_lam_9385"),
				},
			},
			alCat("xfn_w93a5@5: function xfn_lam_9385 ", rd),
		},
		[]any{
			"a64-neg-w93-launder-call-return",
			nil,
			xavA64W87Call(
				"xfn_w93a6",
				[]any{
					[]any{alSym("bl"), "xfn_w93a6r"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("bl"), "xfn_lam_9386"},
				},
				[]any{
					xavA64W93Fn(
						"xfn_w93a6r",
						[]any{[]any{alSym("adr-lbl-add"), 0, "xclo_w93a6r", 4}, []any{alSym("ret")}},
					),
					xavA64W87Reader("xfn_lam_9386"),
				},
			),
			"xfn_w93a6@8: function xfn_lam_9386 reads x9 as its closure environment but is entered with a static closure record in x9 (no captured slots)",
		},
		[]any{
			"a64-neg-w93-launder-heap-store",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93a7",
						[]any{
							[]any{alSym("adr-lbl-add"), 0, "xclo_w93a7", 4},
							[]any{alSym("stur-x"), 0, 1, 7},
							[]any{alSym("ldur-x"), 2, 1, 7},
							[]any{alSym("and-bm"), 17, 2, 0, 2},
							[]any{alSym("cmp-i"), 17, 4},
							[]any{alSym("bcond"), "ne", ".Lq"},
							[]any{alSym("mov-rr"), 9, 2},
							[]any{alSym("b"), "xfn_lam_9387"},
							[]any{alSym("lbl"), ".Lq"},
							[]any{alSym("ret")},
						},
					),
					xavA64W87Reader("xfn_lam_9387"),
				},
			},
			alCat("xfn_w93a7@8: function xfn_lam_9387 ", rd),
		},
		[]any{
			"a64-neg-w93-back-edge-other-closure",
			nil,
			xavA64Dump(
				"xfn_lam_9388",
				[]any{
					[]any{alSym("lbl"), "xfn_lam_9388"},
					[]any{alSym("ldur-x"), 0, 9, 36},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lq"},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("b"), "xfn_lam_9388"},
					[]any{alSym("lbl"), ".Lq"},
					[]any{alSym("ret")},
				},
			),
			"xfn_lam_9388@6: branch back to the entry of a function that reads x9 as its closure environment with an x9 other than its unmodified entry closure",
		},
		[]any{
			"a64-neg-w93-self-call-other-closure",
			nil,
			xavA64Dump(
				"xfn_lam_9389",
				[]any{
					[]any{alSym("lbl"), "xfn_lam_9389"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ldur-x"), 0, 9, 36},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lq"},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("bl"), "xfn_lam_9389"},
					[]any{alSym("lbl"), ".Lq"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"xfn_lam_9389@8: function xfn_lam_9389 reads x9 as its closure environment but is entered again with an x9 other than its unmodified entry closure",
		},
		[]any{
			"a64-neg-w93-self-tailguard-other-closure",
			nil,
			xavA64Dump(
				"xfn_lam_9390",
				[]any{
					[]any{alSym("lbl"), "xfn_lam_9390"},
					[]any{alSym("ldur-x"), 0, 9, 36},
					[]any{alSym("and-bm"), 17, 1, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lq"},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("adr-lbl"), 10, "xfn_lam_9390"},
					[]any{alSym("movz"), 11, 1, 0},
					[]any{alSym("b"), "rt_tail_guard"},
					[]any{alSym("lbl"), ".Lq"},
					[]any{alSym("ret")},
				},
			),
			"xfn_lam_9390@8: rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
	}
}

// Negative W9-3 fixtures (capture count, and the fxxor / movk audit of xa_irv_a64.aln): rt_alloc_clo must allocate
// at least the captured slots its closure body reads (a short or zero count, a count that is no constant, an
// unbounded extent, an undefined body, a tail transfer); a movk on a code-address marker is no exact constant (it made
// an `sub-ext sp` move sp by a whole code address while the verifier counted 16 bytes); a register in both unk-m and
// ctop-m stays in the pointer mask (`fxor` is bitwise OR there).
// local
func xavA64NegW93AllocCases() []any {
	wd := ", whose closure environment escapes or is read at an unknown offset"
	return []any{
		[]any{
			"a64-neg-w93-alloc-short",
			nil,
			xavA64W93Heap(
				"xfn_w93a11",
				"xfn_lam_9391",
				1,
				xavA64W93OwnCall(),
				[]any{xavA64W93Fn("xfn_lam_9391", []any{[]any{alSym("ldur-x"), 0, 9, 44}, []any{alSym("ret")}})},
			),
			"xfn_w93a11@7: rt_alloc_clo of xfn_lam_9391 allocates 1 captured slots, but its body reads 2",
		},
		[]any{
			"a64-neg-w93-alloc-zero",
			nil,
			xavA64W93Heap(
				"xfn_w93a12",
				"xfn_lam_9392",
				0,
				xavA64W93OwnCall(),
				[]any{xavA64W87Reader("xfn_lam_9392")},
			),
			"xfn_w93a12@7: rt_alloc_clo of xfn_lam_9392 allocates 0 captured slots, but its body reads 1",
		},
		[]any{
			"a64-neg-w93-alloc-nonconst-nenv",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93a13",
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl"), 0, "xfn_lam_9393"},
							[]any{alSym("movz"), 1, 8, 0},
							[]any{alSym("mov-rr"), 2, 5},
							[]any{alSym("movz"), 3, 7, 0},
							[]any{alSym("bl"), "rt_alloc_clo"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					xavA64W87Reader("xfn_lam_9393"),
				},
			},
			"xfn_w93a13@7: rt_alloc_clo of xfn_lam_9393 (its body reads 1 captured slots) with no same-block constant nenv in x2",
		},
		[]any{
			"a64-neg-w93-alloc-indexed-env",
			nil,
			xavA64W93Heap(
				"xfn_w93a14",
				"xfn_lam_9394",
				8,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9394",
						[]any{[]any{alSym("movz"), 1, 0, 0}, []any{alSym("ldr-rx"), 0, 9, 1, 1}, []any{alSym("ret")}},
					),
				},
			),
			alCat("xfn_w93a14@7: rt_alloc_clo of xfn_lam_9394", wd),
		},
		[]any{
			"a64-neg-w93-alloc-env-escape",
			nil,
			xavA64W93Heap(
				"xfn_w93a15",
				"xfn_lam_9395",
				8,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9395",
						[]any{[]any{alSym("stur-x"), 9, 1, 7}, []any{alSym("ldur-x"), 0, 9, 36}, []any{alSym("ret")}},
					),
				},
			),
			alCat("xfn_w93a15@7: rt_alloc_clo of xfn_lam_9395", wd),
		},
		[]any{
			"a64-neg-w93-alloc-env-launder-call",
			nil,
			xavA64W93Heap(
				"xfn_w93a16",
				"xfn_lam_9396",
				8,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9396",
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("mov-rr"), 0, 9},
							[]any{alSym("bl"), "xfn_w93a16i"},
							[]any{alSym("ldur-x"), 1, 0, 44},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					xavA64W93Fn("xfn_w93a16i", []any{[]any{alSym("ret")}}),
				},
			),
			alCat("xfn_w93a16@7: rt_alloc_clo of xfn_lam_9396", wd),
		},
		[]any{
			"a64-neg-w93-alloc-derived-offset",
			nil,
			xavA64W93Heap(
				"xfn_w93a17",
				"xfn_lam_9397",
				1,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9397",
						[]any{[]any{alSym("add-i"), 1, 9, 8}, []any{alSym("ldur-x"), 0, 1, 36}, []any{alSym("ret")}},
					),
				},
			),
			"xfn_w93a17@7: rt_alloc_clo of xfn_lam_9397 allocates 1 captured slots, but its body reads 2",
		},
		[]any{
			"a64-neg-w93-alloc-copy-read",
			nil,
			xavA64W93Heap(
				"xfn_w93a18",
				"xfn_lam_9398",
				2,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9398",
						[]any{[]any{alSym("mov-rr"), 1, 9}, []any{alSym("ldur-x"), 0, 1, 52}, []any{alSym("ret")}},
					),
				},
			),
			"xfn_w93a18@7: rt_alloc_clo of xfn_lam_9398 allocates 2 captured slots, but its body reads 3",
		},
		[]any{
			"a64-neg-w93-alloc-loop-pointer",
			nil,
			xavA64W93Heap(
				"xfn_w93a19",
				"xfn_lam_9399",
				8,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9399",
						[]any{
							[]any{alSym("add-i"), 1, 9, 36},
							[]any{alSym("lbl"), ".Lw93l"},
							[]any{alSym("ldur-x"), 0, 1, 0},
							[]any{alSym("add-i"), 1, 1, 8},
							[]any{alSym("cbnz"), 0, ".Lw93l"},
							[]any{alSym("ret")},
						},
					),
				},
			),
			alCat("xfn_w93a19@7: rt_alloc_clo of xfn_lam_9399", wd),
		},
		[]any{
			"a64-neg-w93-alloc-env-closure-arg",
			nil,
			xavA64W93Heap(
				"xfn_w93a25",
				"xfn_lam_9402",
				8,
				xavA64W93OwnCall(),
				[]any{xavA64W93CloReader("xfn_lam_9402", 5)},
			),
			alCat("xfn_w93a25@7: rt_alloc_clo of xfn_lam_9402", wd),
		},
		[]any{
			"a64-neg-w93-alloc-env-self-store",
			nil,
			xavA64W93Heap(
				"xfn_w93a26",
				"xfn_lam_9403",
				1,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9403",
						[]any{
							[]any{alSym("stur-x"), 9, 9, 36},
							[]any{alSym("ldur-x"), 1, 9, 36},
							[]any{alSym("ldur-x"), 0, 1, 44},
							[]any{alSym("ret")},
						},
					),
				},
			),
			alCat("xfn_w93a26@7: rt_alloc_clo of xfn_lam_9403", wd),
		},
		[]any{
			"a64-neg-w93-alloc-arity-short",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93a27",
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl"), 0, "xfn_lam_9404"},
							[]any{alSym("movz"), 1, 1, 0},
							[]any{alSym("movz"), 2, 0, 0},
							[]any{alSym("movz"), 3, 7, 0},
							[]any{alSym("bl"), "rt_alloc_clo"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					xavA64W93Fn("xfn_lam_9404", []any{[]any{alSym("mov-rr"), 0, 4}, []any{alSym("ret")}}),
				},
			},
			"xfn_w93a27@7: rt_alloc_clo of xfn_lam_9404 declares arity 1 in x1, but its body reads 5 argument registers",
		},
		[]any{
			"a64-neg-w93-alloc-arity-nonconst",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93a28",
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl"), 0, "xfn_lam_9405"},
							[]any{alSym("mov-rr"), 1, 5},
							[]any{alSym("movz"), 2, 0, 0},
							[]any{alSym("movz"), 3, 7, 0},
							[]any{alSym("bl"), "rt_alloc_clo"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					xavA64W93Fn("xfn_lam_9405", []any{[]any{alSym("add-i"), 0, 0, 8}, []any{alSym("ret")}}),
				},
			},
			"xfn_w93a28@7: rt_alloc_clo of xfn_lam_9405 declares arity <no same-block constant> in x1, but its body reads 1 argument registers",
		},
		[]any{
			"a64-neg-w93-alloc-undefined",
			nil,
			xavA64W93Heap("xfn_w93a20", "xfn_lam_9400", 8, xavA64W93OwnCall(), nil),
			"xfn_w93a20@3: forbidden cross-unit adr-lbl of non-exported code label: xfn_lam_9400",
		},
		[]any{
			"a64-neg-w93-alloc-tail-short",
			nil,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93a21",
						[]any{
							[]any{alSym("adr-lbl"), 0, "xfn_lam_9401"},
							[]any{alSym("movz"), 1, 8, 0},
							[]any{alSym("movz"), 2, 0, 0},
							[]any{alSym("movz"), 3, 7, 0},
							[]any{alSym("b"), "rt_alloc_clo"},
						},
					),
					xavA64W87Reader("xfn_lam_9401"),
				},
			},
			"xfn_w93a21@5: rt_alloc_clo of xfn_lam_9401 allocates 0 captured slots, but its body reads 1",
		},
		[]any{
			"a64-neg-w93-movk-mark-sp",
			nil,
			xavA64Dump(
				"xfn_w93a22",
				[]any{
					[]any{alSym("lbl"), "xfn_w93a22"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl"), 1, "xfn_w93a22"},
					[]any{alSym("movk"), 1, 16, 0},
					[]any{alSym("sub-ext"), 31, 31, 1},
					[]any{alSym("movz"), 2, 7, 0},
					[]any{alSym("stur-x"), 2, 31, 0},
					[]any{alSym("add-ext"), 31, 31, 1},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"xfn_w93a22@5: unknown dynamic sp adjustment",
		},
		[]any{
			"a64-neg-w93-ptrmask-overlap-adr-str",
			nil,
			xavA64Dump(
				"xfn_w93a23",
				[]any{
					[]any{alSym("lbl"), "xfn_w93a23"},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("adr-str-x"), 1, 16, "xglb_w93a23"},
					[]any{alSym("ret")},
				},
			),
			"xfn_w93a23@2: forbidden adr-str-x escaping TC/frame/stack pointer to global",
		},
		[]any{
			"a64-neg-w93-ptrmask-overlap-fmov",
			nil,
			xavA64Dump(
				"xfn_w93a24",
				[]any{
					[]any{alSym("lbl"), "xfn_w93a24"},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("fmov-dx"), 0, 1},
					[]any{alSym("ret")},
				},
			),
			"xfn_w93a24@2: forbidden move of TC/frame/stack pointer into FP/SIMD register",
		},
	}
}

// Positive W9-3 fixtures: rt_alloc_clo covering every captured slot the body reads (exactly, through a derived pointer,
// or none beyond the closure head), a body re-entering itself with its unmodified entry x9 (rt_tail_guard, a branch
// after a copy round trip), and a movk on a tracked constant that stays exact.
// local
func xavA64W93PosCases() []any {
	return []any{
		[]any{
			"a64-pos-w93-alloc-exact",
			true,
			xavA64W93Heap(
				"xfn_w93ap1",
				"xfn_lam_9411",
				3,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9411",
						[]any{
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("ldur-x"), 1, 9, 44},
							[]any{alSym("ldur-x"), 2, 9, 52},
							[]any{alSym("ret")},
						},
					),
				},
			),
		},
		[]any{
			"a64-pos-w93-alloc-head-only",
			true,
			xavA64W93Heap(
				"xfn_w93ap2",
				"xfn_lam_9412",
				0,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9412",
						[]any{[]any{alSym("ldur-x"), 0, 9, 4}, []any{alSym("ldur-x"), 1, 9, 28}, []any{alSym("ret")}},
					),
				},
			),
		},
		[]any{
			"a64-pos-w93-alloc-derived",
			true,
			xavA64W93Heap(
				"xfn_w93ap3",
				"xfn_lam_9413",
				2,
				xavA64W93OwnCall(),
				[]any{
					xavA64W93Fn(
						"xfn_lam_9413",
						[]any{[]any{alSym("add-i"), 1, 9, 8}, []any{alSym("ldur-x"), 0, 1, 36}, []any{alSym("ret")}},
					),
				},
			),
		},
		[]any{
			"a64-pos-w93-self-tailguard",
			true,
			xavA64Dump(
				"xfn_lam_9414",
				[]any{
					[]any{alSym("lbl"), "xfn_lam_9414"},
					[]any{alSym("ldur-x"), 0, 9, 36},
					[]any{alSym("cbz"), 0, ".Lq"},
					[]any{alSym("adr-lbl"), 10, "xfn_lam_9414"},
					[]any{alSym("movz"), 11, 1, 0},
					[]any{alSym("b"), "rt_tail_guard"},
					[]any{alSym("lbl"), ".Lq"},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w93-copy-round-trip-back-edge",
			true,
			xavA64Dump(
				"xfn_lam_9415",
				[]any{
					[]any{alSym("lbl"), "xfn_lam_9415"},
					[]any{alSym("mov-rr"), 1, 9},
					[]any{alSym("ldur-x"), 0, 9, 36},
					[]any{alSym("mov-rr"), 9, 1},
					[]any{alSym("cbz"), 0, ".Lq"},
					[]any{alSym("b"), "xfn_lam_9415"},
					[]any{alSym("lbl"), ".Lq"},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w93-stale-env-copy-closure-call",
			true,
			xavA64W93Heap(
				"xfn_w93ap7",
				"xfn_lam_9416",
				1,
				xavA64W93OwnCall(),
				[]any{xavA64W93CloReader("xfn_lam_9416", 1)},
			),
		},
		[]any{
			"a64-pos-w93-alloc-arity-exact",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93ap8",
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl"), 0, "xfn_lam_9417"},
							[]any{alSym("movz"), 1, 2, 0},
							[]any{alSym("movz"), 2, 0, 0},
							[]any{alSym("movz"), 3, 7, 0},
							[]any{alSym("bl"), "rt_alloc_clo"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					xavA64W93Fn("xfn_lam_9417", []any{[]any{alSym("add-r"), 0, 0, 1}, []any{alSym("ret")}}),
				},
			},
		},
		[]any{
			"a64-pos-w93-arity0-funcall-tail",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93ap9",
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl"), 0, "xfn_lam_9418"},
							[]any{alSym("movz"), 1, 0, 0},
							[]any{alSym("movz"), 2, 1, 0},
							[]any{alSym("movz"), 3, 7, 0},
							[]any{alSym("bl"), "rt_alloc_clo"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					xavA64W93Fn(
						"xfn_lam_9418",
						[]any{[]any{alSym("ldur-x"), 0, 9, 36}, []any{alSym("b"), "xfn_w93ap9f"}},
					),
					xavA64W93Fn(
						"xfn_w93ap9f",
						[]any{
							[]any{alSym("and-bm"), 1, 0, 0, 2},
							[]any{alSym("cmp-i"), 1, 4},
							[]any{alSym("bcond"), "ne", ".Lq"},
							[]any{alSym("ldur-x"), 17, 0, 12},
							[]any{alSym("cbnz"), 17, ".Lq"},
							[]any{alSym("mov-rr"), 9, 0},
							[]any{alSym("ldur-x"), 16, 9, 4},
							[]any{alSym("br"), 16},
							[]any{alSym("lbl"), ".Lq"},
							[]any{alSym("ret")},
						},
					),
				},
			},
		},
		[]any{
			"a64-pos-w93-mv2-return-arity0",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					xavA64W93Fn(
						"xfn_w93ap10",
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("adr-lbl"), 0, "xfn_lam_9419"},
							[]any{alSym("movz"), 1, 0, 0},
							[]any{alSym("movz"), 2, 1, 0},
							[]any{alSym("movz"), 3, 7, 0},
							[]any{alSym("bl"), "rt_alloc_clo"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					xavA64W93Fn(
						"xfn_lam_9419",
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("ldur-x"), 0, 9, 36},
							[]any{alSym("mov-rr"), 1, 0},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("str-x"), 16, 28, 216},
							[]any{alSym("ldr-x"), 16, 29, 0},
							[]any{alSym("str-x"), 16, 28, 224},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
				},
			},
		},
		[]any{
			"a64-pos-w93-movk-const-sp",
			true,
			xavA64Dump(
				"xfn_w93ap6",
				[]any{
					[]any{alSym("lbl"), "xfn_w93ap6"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("movz"), 1, 16, 0},
					[]any{alSym("movk"), 1, 0, 1},
					[]any{alSym("sub-ext"), 31, 31, 1},
					[]any{alSym("movz"), 2, 7, 0},
					[]any{alSym("stur-x"), 2, 31, 0},
					[]any{alSym("add-ext"), 31, 31, 1},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
	}
}

// Positive AArch64 ISR x9 save/reload regressions: single-exit, multi-exit, and tail-merged epilogues restoring
// an entry-block x9 save only at epilogue tails are not x9 closure-environment reads.
// local
func xavA64IsrX9PosCases() []any {
	return []any{
		[]any{
			"a64-pos-isr-x9-save-reload",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64p1a",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64p1a"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("bl"), "xfn_isr_a64p1b"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_isr_a64p1b",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64p1b"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("movz"), 9, 0, 0},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
		},
		[]any{
			"a64-pos-isr-x9-multi-exit",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64p2",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64p2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stp-off"), 9, 10, 29, -2},
							[]any{alSym("cmp-i"), 1, 8},
							[]any{alSym("bcond"), "lt", 29},
							[]any{alSym("movz"), 0, 29, 0},
							[]any{alSym("ldp-off"), 9, 10, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
							[]any{alSym("lbl"), 29},
							[]any{alSym("movn"), 0, 0, 0},
							[]any{alSym("ldp-off"), 9, 10, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
		},
		[]any{
			"a64-pos-isr-x9-tail-merged-epi",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64p3",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64p3"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stp-off"), 9, 10, 29, -2},
							[]any{alSym("cmp-i"), 1, 8},
							[]any{alSym("bcond"), "ge", ".Lge"},
							[]any{alSym("movn"), 0, 0, 0},
							[]any{alSym("ldp-off"), 9, 10, 29, -2},
							[]any{alSym("b"), ".Ltm_0"},
							[]any{alSym("lbl"), ".Lge"},
							[]any{alSym("movz"), 0, 0, 0},
							[]any{alSym("ldp-off"), 9, 10, 29, -2},
							[]any{alSym("lbl"), ".Ltm_0"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
		},
		[]any{
			"a64-pos-isr-arg-save-loop",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-alien-s",
				nil,
				nil,
				[]any{
					[]any{
						"isr_loop_p",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "isr_loop_p"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stp-off"), 19, 20, 29, -2},
							[]any{alSym("mov-rr"), 19, 0},
							[]any{alSym("movz"), 20, 0, 0},
							[]any{alSym("lbl"), 1},
							[]any{alSym("cmp-r"), 20, 19},
							[]any{alSym("bcond"), "ge", 2},
							[]any{alSym("mov-rr"), 0, 20},
							[]any{alSym("movz"), 1, 1, 0},
							[]any{alSym("bl"), "isr_hlp_p"},
							[]any{alSym("add-i"), 20, 20, 1},
							[]any{alSym("b"), 1},
							[]any{alSym("lbl"), 2},
							[]any{alSym("mov-rr"), 0, 20},
							[]any{alSym("ldp-off"), 19, 20, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"isr_hlp_p",
						0,
						48,
						true,
						[]any{
							[]any{alSym("lbl"), "isr_hlp_p"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 48},
							[]any{alSym("stp-off"), 3, 2, 29, -2},
							[]any{alSym("stp-off"), 5, 4, 29, -4},
							[]any{alSym("stp-off"), 7, 6, 29, -6},
							[]any{alSym("add-r"), 0, 0, 1},
							[]any{alSym("ldp-off"), 3, 2, 29, -2},
							[]any{alSym("ldp-off"), 5, 4, 29, -4},
							[]any{alSym("ldp-off"), 7, 6, 29, -6},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
		},
	}
}

// Negative AArch64 ISR x9 save/reload regressions: mid-body reload, sp-based ldp-off/ldr-w/ldp-post laundering,
// add-ext sp aliasing, and multi-exit closure-env reads must still mark the callee as an x9 closure-environment reader.
// local
func xavA64IsrX9NegCases() []any {
	return []any{
		[]any{
			"a64-neg-isr-x9-mid-reload",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64n1a",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n1a"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("bl"), "xfn_isr_a64n1b"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_isr_a64n1b",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n1b"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("ldur-x"), 0, 29, -16},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-isr-arg-mid-reload",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-alien-s",
				nil,
				nil,
				[]any{
					[]any{
						"isr_loop_n1",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "isr_loop_n1"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stp-off"), 19, 20, 29, -2},
							[]any{alSym("mov-rr"), 19, 0},
							[]any{alSym("movz"), 20, 0, 0},
							[]any{alSym("lbl"), 1},
							[]any{alSym("cmp-r"), 20, 19},
							[]any{alSym("bcond"), "ge", 2},
							[]any{alSym("mov-rr"), 0, 20},
							[]any{alSym("movz"), 1, 1, 0},
							[]any{alSym("bl"), "isr_hlp_n1"},
							[]any{alSym("add-i"), 20, 20, 1},
							[]any{alSym("b"), 1},
							[]any{alSym("lbl"), 2},
							[]any{alSym("mov-rr"), 0, 20},
							[]any{alSym("ldp-off"), 19, 20, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"isr_hlp_n1",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "isr_hlp_n1"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stp-off"), 3, 2, 29, -2},
							[]any{alSym("ldur-x"), 0, 29, -16},
							[]any{alSym("ldp-off"), 3, 2, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"call-clobbered dead register passed in x3 to isr_hlp_n1",
		},
		[]any{
			"a64-neg-isr-arg-mv-store",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-alien-s",
				nil,
				nil,
				[]any{
					[]any{
						"isr_loop_n2",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "isr_loop_n2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stp-off"), 19, 20, 29, -2},
							[]any{alSym("mov-rr"), 19, 0},
							[]any{alSym("movz"), 20, 0, 0},
							[]any{alSym("lbl"), 1},
							[]any{alSym("cmp-r"), 20, 19},
							[]any{alSym("bcond"), "ge", 2},
							[]any{alSym("mov-rr"), 0, 20},
							[]any{alSym("movz"), 1, 1, 0},
							[]any{alSym("bl"), "isr_hlp_n2"},
							[]any{alSym("add-i"), 20, 20, 1},
							[]any{alSym("b"), 1},
							[]any{alSym("lbl"), 2},
							[]any{alSym("mov-rr"), 0, 20},
							[]any{alSym("ldp-off"), 19, 20, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"isr_hlp_n2",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "isr_hlp_n2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stp-off"), 3, 2, 29, -2},
							[]any{alSym("movz"), 16, 4, 0},
							[]any{alSym("stur-x"), 16, 28, 216},
							[]any{alSym("add-r"), 0, 0, 1},
							[]any{alSym("ldp-off"), 3, 2, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"call-clobbered dead register passed in x2 to isr_hlp_n2",
		},
		[]any{
			"a64-neg-isr-x9-sp-ldpoff",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64n2a",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n2a"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("bl"), "xfn_isr_a64n2b"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_isr_a64n2b",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n2b"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("ldp-off"), 0, 1, 31, 0},
							[]any{alSym("ldur-x"), 2, 0, 36},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-isr-x9-sp-ldrw",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64n3a",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n3a"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("bl"), "xfn_isr_a64n3b"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_isr_a64n3b",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n3b"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("ldr-w"), 0, 31, 0},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-isr-x9-add-ext-sp",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64n4a",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n4a"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("bl"), "xfn_isr_a64n4b"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_isr_a64n4b",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n4b"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("movz"), 1, 0, 0},
							[]any{alSym("add-ext"), 0, 31, 1},
							[]any{alSym("ldur-x"), 2, 0, 0},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-isr-x9-ldp-post-sp",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64n5a",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n5a"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("movz"), 9, 4096, 0},
							[]any{alSym("bl"), "xfn_isr_a64n5b"},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_isr_a64n5b",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n5b"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stur-x"), 9, 29, -16},
							[]any{alSym("ldp-post"), 0, 1, 31, 2},
							[]any{alSym("ldur-x"), 9, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-isr-x9-multi-exit-env-read",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64n6",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n6"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stp-off"), 9, 10, 29, -2},
							[]any{alSym("cmp-i"), 1, 8},
							[]any{alSym("bcond"), "ge", ".Lge"},
							[]any{alSym("ldr-x"), 0, 9, 8},
							[]any{alSym("ldp-off"), 9, 10, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
							[]any{alSym("lbl"), ".Lge"},
							[]any{alSym("movz"), 0, 0, 0},
							[]any{alSym("ldp-off"), 9, 10, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
		[]any{
			"a64-neg-isr-x9-tail-merge-bad-jump",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_isr_a64n7",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_isr_a64n7"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("stp-off"), 9, 10, 29, -2},
							[]any{alSym("cmp-i"), 1, 8},
							[]any{alSym("bcond"), "ge", ".Lge"},
							[]any{alSym("ldp-off"), 9, 10, 29, -2},
							[]any{alSym("b"), ".Lbad"},
							[]any{alSym("lbl"), ".Lbad"},
							[]any{alSym("mov-rr"), 0, 9},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
							[]any{alSym("lbl"), ".Lge"},
							[]any{alSym("movz"), 0, 0, 0},
							[]any{alSym("ldp-off"), 9, 10, 29, -2},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
				},
			},
			"reads x9 as its closure environment",
		},
	}
}

// Frame-link negatives (R141): a load that may read a saved frame link (the own saved x29 through x29, its sp alias, a
// pair, a partial or misaligned word, a caller-frame word, a stale word below sp, the caller's frame record through x29
// of an unframed function or a catch record, a register-offset frame load) is an unknown-offset frame pointer, so the
// store through it into the caller's frame record (its saved x30 included), its escape and its return are refused, an
// FP/SIMD load of it is refused outright, and `ret` may not return a frame, stack or TC pointer in x0.
// local
func xavA64NegFrameLinkCases() []any {
	un := "store through unknown-offset frame/TC pointer x"
	rx := "ret returns a frame/stack/TC pointer in x0"
	fp := "saved frame link escapes into an FP/SIMD register"
	return []any{
		[]any{
			"a64-neg-link-saved-x29-store-x30",
			true,
			xavA64W6Framed(
				"xfn_lnka01",
				[]any{
					[]any{alSym("ldr-x"), 9, 29, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_lnka01@6: ", un, "9"),
		},
		[]any{
			"a64-neg-link-saved-x29-sp-alias",
			true,
			xavA64W6Framed(
				"xfn_lnka02",
				[]any{
					[]any{alSym("ldr-x"), 9, 31, 32},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_lnka02@6: ", un, "9"),
		},
		[]any{
			"a64-neg-link-below-sp-return",
			true,
			xavA64W6Framed("xfn_lnka03", []any{[]any{alSym("ldur-x"), 0, 31, -16}}),
			alCat("xfn_lnka03@7: ", rx),
		},
		[]any{
			"a64-neg-link-caller-frame-word",
			true,
			xavA64W6Framed(
				"xfn_lnka04",
				[]any{
					[]any{alSym("ldr-x"), 9, 29, 16},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_lnka04@6: ", un, "9"),
		},
		[]any{
			"a64-neg-link-unframed-caller-record",
			true,
			xavA64Dump(
				"xfn_lnka05",
				[]any{
					[]any{alSym("lbl"), "xfn_lnka05"},
					[]any{alSym("ldr-x"), 9, 29, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
					[]any{alSym("ret")},
				},
			),
			alCat("xfn_lnka05@3: ", un, "9"),
		},
		[]any{
			"a64-neg-link-ldp-pair",
			true,
			xavA64W6Framed(
				"xfn_lnka06",
				[]any{
					[]any{alSym("ldp-off"), 9, 10, 29, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_lnka06@6: ", un, "9"),
		},
		[]any{
			"a64-neg-link-fp-load-d",
			true,
			xavA64W6Framed(
				"xfn_lnka07",
				[]any{
					[]any{alSym("ldr-d"), 0, 29, 0},
					[]any{alSym("fmov-xd"), 9, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_lnka07@4: ", fp),
		},
		[]any{
			"a64-neg-link-fp-load-q",
			true,
			xavA64W6Framed(
				"xfn_lnka08",
				[]any{
					[]any{alSym("ldr-q"), 0, 29, 0},
					[]any{alSym("fmov-xd"), 9, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_lnka08@4: ", fp),
		},
		[]any{
			"a64-neg-link-partial-w",
			true,
			xavA64W6Framed(
				"xfn_lnka09",
				[]any{
					[]any{alSym("ldr-w"), 9, 29, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_lnka09@6: ", un, "9"),
		},
		[]any{
			"a64-neg-link-two-hop",
			true,
			xavA64W6Framed(
				"xfn_lnka10",
				[]any{
					[]any{alSym("ldr-x"), 9, 29, 0},
					[]any{alSym("ldr-x"), 10, 9, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 10, 8},
				},
			),
			alCat("xfn_lnka10@7: ", un, "10"),
		},
		[]any{
			"a64-neg-link-copy",
			true,
			xavA64W6Framed(
				"xfn_lnka11",
				[]any{
					[]any{alSym("ldr-x"), 9, 29, 0},
					[]any{alSym("mov-rr"), 10, 9},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 10, 8},
				},
			),
			alCat("xfn_lnka11@7: ", un, "10"),
		},
		[]any{
			"a64-neg-link-add",
			true,
			xavA64W6Framed(
				"xfn_lnka12",
				[]any{
					[]any{alSym("ldr-x"), 9, 29, 0},
					[]any{alSym("add-i"), 10, 9, 8},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 10, 0},
				},
			),
			alCat("xfn_lnka12@7: ", un, "10"),
		},
		[]any{
			"a64-neg-link-escape-store",
			true,
			xavA64W6Framed(
				"xfn_lnka13",
				[]any{[]any{alSym("ldr-x"), 9, 29, 0}, []any{alSym("str-x"), 9, 31, 0}},
			),
			"xfn_lnka13@5: forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-link-misaligned",
			true,
			xavA64W6Framed(
				"xfn_lnka14",
				[]any{
					[]any{alSym("ldur-x"), 9, 29, 4},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_lnka14@6: ", un, "9"),
		},
		[]any{
			"a64-neg-link-unframed-sp-caller-word",
			true,
			xavA64Dump(
				"xfn_lnka15",
				[]any{
					[]any{alSym("lbl"), "xfn_lnka15"},
					[]any{alSym("ldr-x"), 9, 31, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
					[]any{alSym("ret")},
				},
			),
			alCat("xfn_lnka15@3: ", un, "9"),
		},
		[]any{
			"a64-neg-link-catch-record-x29",
			true,
			xavA64W6Framed(
				"xfn_lnka16",
				[]any{
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("ldr-x"), 10, 9, 8},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 10, 8},
				},
			),
			alCat("xfn_lnka16@7: ", un, "10"),
		},
		[]any{
			"a64-neg-link-reg-offset-return",
			true,
			xavA64W6Framed(
				"xfn_lnka17",
				[]any{[]any{alSym("movz"), 10, 0, 0}, []any{alSym("ldr-rx"), 0, 29, 10, 0}},
			),
			alCat("xfn_lnka17@8: ", rx),
		},
		[]any{
			"a64-neg-ret-saved-x29",
			true,
			xavA64Dump(
				"xfn_lnka18",
				[]any{
					[]any{alSym("lbl"), "xfn_lnka18"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ldr-x"), 0, 29, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			alCat("xfn_lnka18@6: ", rx),
		},
		[]any{
			"a64-neg-ret-x29",
			true,
			xavA64Dump(
				"xfn_lnka19",
				[]any{[]any{alSym("lbl"), "xfn_lnka19"}, []any{alSym("mov-rr"), 0, 29}, []any{alSym("ret")}},
			),
			alCat("xfn_lnka19@2: ", rx),
		},
		[]any{
			"a64-neg-ret-sp",
			true,
			xavA64Dump(
				"xfn_lnka20",
				[]any{[]any{alSym("lbl"), "xfn_lnka20"}, []any{alSym("mov-rr"), 0, 31}, []any{alSym("ret")}},
			),
			alCat("xfn_lnka20@2: ", rx),
		},
		[]any{
			"a64-neg-ret-tc",
			true,
			xavA64Dump(
				"xfn_lnka21",
				[]any{[]any{alSym("lbl"), "xfn_lnka21"}, []any{alSym("mov-rr"), 0, 28}, []any{alSym("ret")}},
			),
			alCat("xfn_lnka21@2: ", rx),
		},
	}
}

// Frame-link positives (R141): the saved x30 and own stack words still load, a heap word still spills, a saved x29 only
// compared with x29 stays harmless, and the compiled multi-value publication of the caller's frame pointer (a load of
// the saved x29 stored as the multi-value marker [x28 + 224]) still verifies.
// local
func xavA64FrameLinkPosCases() []any {
	return []any{
		[]any{
			"a64-pos-link-saved-x30-compare",
			true,
			xavA64W6Framed(
				"xfn_lnkb01",
				[]any{[]any{alSym("ldr-x"), 9, 29, 8}, []any{alSym("cmp-i"), 9, 0}},
			),
		},
		[]any{
			"a64-pos-link-own-slot-reload",
			true,
			xavA64W6Framed(
				"xfn_lnkb02",
				[]any{
					[]any{alSym("movz"), 9, 7, 0},
					[]any{alSym("str-x"), 9, 31, 0},
					[]any{alSym("ldr-x"), 10, 31, 0},
					[]any{alSym("mov-rr"), 0, 10},
				},
			),
		},
		[]any{
			"a64-pos-link-heap-load-spill",
			true,
			xavA64W6Framed(
				"xfn_lnkb03",
				[]any{[]any{alSym("ldr-x"), 9, 0, 0}, []any{alSym("str-x"), 9, 31, 0}},
			),
		},
		[]any{
			"a64-pos-link-saved-x29-compare",
			true,
			xavA64W6Framed(
				"xfn_lnkb04",
				[]any{[]any{alSym("ldr-x"), 9, 29, 0}, []any{alSym("cmp-r"), 9, 29}},
			),
		},
		[]any{
			"a64-pos-link-mv-marker-caller-fp",
			true,
			xavA64W6Framed(
				"xfn_lnkb05",
				[]any{
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("str-x"), 16, 28, 216},
					[]any{alSym("ldr-x"), 16, 29, 0},
					[]any{alSym("str-x"), 16, 28, 224},
				},
			),
		},
	}
}

// TC-link negatives (R141b): the multi-value marker [x28 + 224] holds the caller's frame pointer (any function may
// publish its saved x29 there), so every reload of it, and of any other private TC word, is an unknown-offset pointer
// or refused: an FP/SIMD load whose span leaves the plain-data TC ranges (single, pair, partial, through x28, a TC
// pointer or a register offset, own x29, the TC base, the unwind record), an acquire or exclusive load through a TC
// pointer, a register-offset load with x28, a TC pointer or an unknown-offset pointer as base or index, and GPR loads of
// the xa-try / sandbox unwind record [344, 400) or of spans crossing a plain range's end.
// local
func xavA64NegTcLinkCases() []any {
	un := "store through unknown-offset frame/TC pointer x"
	rx := "ret returns a frame/stack/TC pointer in x0"
	es := "forbidden store escaping TC/frame/stack pointer to memory"
	fp := "private thread-context word escapes into an FP/SIMD register"
	pub := []any{[]any{alSym("ldr-x"), 16, 29, 0}, []any{alSym("str-x"), 16, 28, 224}}
	return []any{
		[]any{
			"a64-neg-tcl-fp-ldr-d-marker",
			true,
			xavA64W6Framed(
				"xfn_tcla01",
				append(
					pub,
					[]any{
						[]any{alSym("ldr-d"), 0, 28, 224},
						[]any{alSym("fmov-xd"), 9, 0},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 9, 8},
					},
				),
			),
			alCat("xfn_tcla01@6: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-ldr-d-marker-ret",
			true,
			xavA64W6Framed(
				"xfn_tcla02",
				append(pub, []any{[]any{alSym("ldr-d"), 0, 28, 224}, []any{alSym("fmov-xd"), 0, 0}}),
			),
			alCat("xfn_tcla02@6: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-ldp-d-span",
			true,
			xavA64W6Framed(
				"xfn_tcla03",
				append(
					pub,
					[]any{
						[]any{alSym("ldp-d-off"), 0, 1, 28, 27},
						[]any{alSym("fmov-xd"), 9, 1},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 9, 8},
					},
				),
			),
			alCat("xfn_tcla03@6: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-ldur-q-span",
			true,
			xavA64W6Framed(
				"xfn_tcla04",
				append(
					pub,
					[]any{
						[]any{alSym("ldur-q"), 0, 28, 216},
						[]any{alSym("v-umov-d"), 9, 0, 1},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 9, 8},
					},
				),
			),
			alCat("xfn_tcla04@6: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-ldur-s-halves",
			true,
			xavA64W6Framed(
				"xfn_tcla05",
				append(
					pub,
					[]any{
						[]any{alSym("ldur-s"), 0, 28, 224},
						[]any{alSym("ldur-s"), 1, 28, 228},
						[]any{alSym("fmov-xs"), 9, 0},
						[]any{alSym("fmov-xs"), 10, 1},
						[]any{alSym("orr-r-lsl"), 0, 9, 10, 32},
					},
				),
			),
			alCat("xfn_tcla05@6: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-tc-alias",
			true,
			xavA64W6Framed(
				"xfn_tcla06",
				[]any{
					[]any{alSym("ldr-x"), 16, 29, 0},
					[]any{alSym("add-i"), 11, 28, 224},
					[]any{alSym("str-x"), 16, 11, 0},
					[]any{alSym("ldr-d"), 0, 11, 0},
					[]any{alSym("fmov-xd"), 9, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			"xfn_tcla06@6: forbidden MV count/marker store through non-x28 TC copy [x28 + 224]",
		},
		[]any{
			"a64-neg-tcl-fp-tc-alias-load",
			true,
			xavA64W6Framed(
				"xfn_tcla06b",
				[]any{
					[]any{alSym("ldr-x"), 16, 29, 0},
					[]any{alSym("str-x"), 16, 28, 224},
					[]any{alSym("add-i"), 11, 28, 224},
					[]any{alSym("ldr-d"), 0, 11, 0},
					[]any{alSym("fmov-xd"), 9, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_tcla06b@7: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-own-x29",
			true,
			xavA64W6Framed(
				"xfn_tcla07",
				[]any{
					[]any{alSym("str-x"), 29, 28, 224},
					[]any{alSym("ldr-d"), 0, 28, 224},
					[]any{alSym("fmov-xd"), 9, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_tcla07@5: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-tc-base",
			true,
			xavA64W6Framed(
				"xfn_tcla08",
				[]any{
					[]any{alSym("ldr-d"), 0, 28, 0},
					[]any{alSym("fmov-xd"), 9, 0},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("str-x"), 0, 9, 208},
				},
			),
			alCat("xfn_tcla08@4: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-ldp-q-span",
			true,
			xavA64W6Framed(
				"xfn_tcla09",
				append(
					pub,
					[]any{
						[]any{alSym("ldp-q-off"), 0, 1, 28, 13},
						[]any{alSym("fmov-xd"), 9, 1},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 9, 8},
					},
				),
			),
			alCat("xfn_tcla09@6: ", fp),
		},
		[]any{
			"a64-neg-tcl-fp-unwind-record",
			true,
			xavA64W6Framed(
				"xfn_tcla10",
				[]any{
					[]any{alSym("ldr-d"), 0, 28, 344},
					[]any{alSym("fmov-xd"), 9, 0},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_tcla10@4: ", fp),
		},
		[]any{
			"a64-neg-tcl-ldar-marker",
			true,
			xavA64W6Framed(
				"xfn_tclb01",
				append(
					pub,
					[]any{
						[]any{alSym("add-i"), 10, 28, 224},
						[]any{alSym("ldar-x"), 9, 10},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 9, 8},
					},
				),
			),
			alCat("xfn_tclb01@9: ", un, "9"),
		},
		[]any{
			"a64-neg-tcl-ldaxr-marker",
			true,
			xavA64W6Framed(
				"xfn_tclb02",
				append(
					pub,
					[]any{
						[]any{alSym("add-i"), 10, 28, 224},
						[]any{alSym("ldaxr-x"), 9, 10},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 9, 8},
					},
				),
			),
			alCat("xfn_tclb02@9: ", un, "9"),
		},
		[]any{
			"a64-neg-tcl-ldar-w-halves",
			true,
			xavA64W6Framed(
				"xfn_tclb03",
				append(
					pub,
					[]any{
						[]any{alSym("add-i"), 10, 28, 224},
						[]any{alSym("ldar-w"), 9, 10},
						[]any{alSym("add-i"), 11, 28, 228},
						[]any{alSym("ldar-w"), 12, 11},
						[]any{alSym("orr-r-lsl"), 9, 9, 12, 32},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 9, 8},
					},
				),
			),
			alCat("xfn_tclb03@12: ", un, "9"),
		},
		[]any{
			"a64-neg-tcl-ldar-ret",
			true,
			xavA64W6Framed(
				"xfn_tclb04",
				append(pub, []any{[]any{alSym("add-i"), 10, 28, 224}, []any{alSym("ldar-x"), 0, 10}}),
			),
			alCat("xfn_tclb04@10: ", rx),
		},
		[]any{
			"a64-neg-tcl-ldar-tc-base",
			true,
			xavA64W6Framed(
				"xfn_tclb05",
				[]any{
					[]any{alSym("ldar-x"), 9, 28},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("str-x"), 0, 9, 208},
				},
			),
			alCat("xfn_tclb05@6: ", un, "9"),
		},
		[]any{
			"a64-neg-tcl-ldr-rx-base-ret",
			true,
			xavA64W6Framed(
				"xfn_tclc01",
				append(pub, []any{[]any{alSym("movz"), 10, 224, 0}, []any{alSym("ldr-rx"), 0, 28, 10, 0}}),
			),
			alCat("xfn_tclc01@10: ", rx),
		},
		[]any{
			"a64-neg-tcl-ldr-rx-index-ret",
			true,
			xavA64W6Framed(
				"xfn_tclc02",
				append(pub, []any{[]any{alSym("movz"), 10, 224, 0}, []any{alSym("ldr-rx"), 0, 10, 28, 0}}),
			),
			alCat("xfn_tclc02@10: ", rx),
		},
		[]any{
			"a64-neg-tcl-ldr-rx-heap-launder",
			true,
			xavA64W6Framed(
				"xfn_tclc03",
				append(
					pub,
					[]any{
						[]any{alSym("movz"), 10, 224, 0},
						[]any{alSym("ldr-rx"), 9, 28, 10, 0},
						[]any{alSym("str-x"), 9, 0, 0},
						[]any{alSym("ldr-x"), 11, 0, 0},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 11, 8},
					},
				),
			),
			alCat("xfn_tclc03@8: ", es),
		},
		[]any{
			"a64-neg-tcl-ldr-rd-heap-launder",
			true,
			xavA64W6Framed(
				"xfn_tclc04",
				append(
					pub,
					[]any{
						[]any{alSym("movz"), 10, 224, 0},
						[]any{alSym("ldr-rd"), 0, 28, 10, 0},
						[]any{alSym("fmov-xd"), 9, 0},
						[]any{alSym("str-x"), 9, 0, 0},
						[]any{alSym("ldr-x"), 11, 0, 0},
						[]any{alSym("movz"), 0, 4096, 0},
						[]any{alSym("str-x"), 0, 11, 8},
					},
				),
			),
			alCat("xfn_tclc04@7: ", fp),
		},
		[]any{
			"a64-neg-tcl-ldr-rx-tc-alias-ret",
			true,
			xavA64W6Framed(
				"xfn_tclc05",
				append(
					pub,
					[]any{
						[]any{alSym("add-i"), 11, 28, 200},
						[]any{alSym("movz"), 10, 24, 0},
						[]any{alSym("ldr-rx"), 0, 11, 10, 0},
					},
				),
			),
			alCat("xfn_tclc05@11: ", rx),
		},
		[]any{
			"a64-neg-tcl-ldr-rx-unk-index-ret",
			true,
			xavA64W6Framed(
				"xfn_tclc06",
				append(
					pub,
					[]any{
						[]any{alSym("ldr-x"), 12, 28, 224},
						[]any{alSym("movz"), 10, 0, 0},
						[]any{alSym("ldr-rx"), 0, 10, 12, 0},
					},
				),
			),
			alCat("xfn_tclc06@11: ", rx),
		},
		[]any{
			"a64-neg-tcl-unwind-host-x29",
			true,
			xavA64W6Framed(
				"xfn_tcld01",
				[]any{
					[]any{alSym("ldr-x"), 9, 28, 344},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("str-x"), 0, 9, 8},
				},
			),
			alCat("xfn_tcld01@6: ", un, "9"),
		},
		[]any{
			"a64-neg-tcl-unwind-host-sp-ret",
			true,
			xavA64W6Framed("xfn_tcld02", []any{[]any{alSym("ldr-x"), 0, 28, 352}}),
			alCat("xfn_tcld02@7: ", rx),
		},
		[]any{
			"a64-neg-tcl-span-crosses-344",
			true,
			xavA64W6Framed(
				"xfn_tcld03",
				[]any{
					[]any{alSym("add-i"), 11, 28, 320},
					[]any{alSym("ldur-x"), 9, 11, 20},
					[]any{alSym("str-x"), 9, 0, 0},
				},
			),
			alCat("xfn_tcld03@6: ", es),
		},
		[]any{
			"a64-neg-tcl-span-crosses-8704",
			true,
			xavA64W6Framed(
				"xfn_tcld04",
				[]any{
					[]any{alSym("add-i"), 11, 28, 4095},
					[]any{alSym("add-i"), 11, 11, 4095},
					[]any{alSym("add-i"), 11, 11, 510},
					[]any{alSym("ldur-x"), 9, 11, 0},
					[]any{alSym("str-x"), 9, 0, 0},
				},
			),
			alCat("xfn_tcld04@8: ", es),
		},
	}
}

// TC-link positives (R141b): plain-data TC words still load into GPR and FP/SIMD registers (single, pair, partial and
// acquire loads, spans ending exactly at a range's end) and spill to the heap, and a GPR reload of the multi-value
// marker may still be compared.
// local
func xavA64TcLinkPosCases() []any {
	return []any{
		[]any{
			"a64-pos-tcl-fp-plain",
			true,
			xavA64W6Framed(
				"xfn_tclp01",
				[]any{
					[]any{alSym("ldr-d"), 0, 28, 232},
					[]any{alSym("ldr-q"), 1, 28, 512},
					[]any{alSym("ldp-d-off"), 2, 3, 28, 29},
					[]any{alSym("ldur-s"), 4, 28, 216},
					[]any{alSym("ldr-d"), 5, 28, 328},
					[]any{alSym("ldp-q-off"), 6, 7, 28, 33},
				},
			),
		},
		[]any{
			"a64-pos-tcl-acquire-plain",
			true,
			xavA64W6Framed(
				"xfn_tclp02",
				[]any{
					[]any{alSym("add-i"), 10, 28, 232},
					[]any{alSym("ldar-x"), 9, 10},
					[]any{alSym("str-x"), 9, 0, 0},
					[]any{alSym("add-i"), 11, 28, 512},
					[]any{alSym("ldaxr-w"), 12, 11},
					[]any{alSym("str-x"), 12, 0, 8},
				},
			),
		},
		[]any{
			"a64-pos-tcl-gpr-plain",
			true,
			xavA64W6Framed(
				"xfn_tclp03",
				[]any{
					[]any{alSym("ldr-x"), 9, 28, 216},
					[]any{alSym("str-x"), 9, 0, 0},
					[]any{alSym("ldr-x"), 10, 28, 336},
					[]any{alSym("str-x"), 10, 0, 8},
					[]any{alSym("ldr-x"), 11, 28, 320},
					[]any{alSym("str-x"), 11, 0, 16},
					[]any{alSym("add-i12"), 13, 28, 15},
					[]any{alSym("ldr-x"), 12, 13, 4056},
					[]any{alSym("str-x"), 12, 0, 24},
				},
			),
		},
		[]any{
			"a64-pos-tcl-span-edges",
			true,
			xavA64W6Framed(
				"xfn_tclp04",
				[]any{
					[]any{alSym("ldr-x"), 9, 28, 256},
					[]any{alSym("str-x"), 9, 0, 0},
					[]any{alSym("ldr-x"), 10, 28, 8696},
					[]any{alSym("str-x"), 10, 0, 8},
					[]any{alSym("ldr-x"), 11, 28, 496},
					[]any{alSym("str-x"), 11, 0, 16},
					[]any{alSym("ldr-x"), 12, 28, 168},
					[]any{alSym("str-x"), 12, 0, 24},
				},
			),
		},
		[]any{
			"a64-pos-tcl-marker-compare",
			true,
			xavA64W6Framed(
				"xfn_tclp05",
				[]any{[]any{alSym("ldr-x"), 16, 28, 224}, []any{alSym("cmp-r"), 16, 29}},
			),
		},
	}
}

// Negatives (R141c): an `adr-lbl` result holds a symbolic code-address marker, never a byte offset, so adding one
// label address to x28, x29, sp or an exact stack pointer and subtracting another (both markers cancel in the verifier,
// not at run time) yields an unknown-offset pointer; and a catch handler starts with x9 (the popped record), x19..x25
// and every x8..x27 that held a frame, TC or catch pointer before the throw as unknown-offset pointers, and x16 (the
// handler address) static-address tainted.
// local
func xavA64NegR141cCases() []any {
	un := "store through unknown-offset frame/TC pointer x"
	rx := "ret returns a frame/stack/TC pointer in x0"
	es := "forbidden store escaping TC/frame/stack pointer to memory"
	pub := []any{[]any{alSym("ldr-x"), 16, 29, 0}, []any{alSym("str-x"), 16, 28, 224}}
	lb := []any{
		[]any{alSym("lbl"), ".L1"},
		[]any{alSym("nop")},
		[]any{alSym("nop")},
		[]any{alSym("lbl"), ".L2"},
		[]any{alSym("adr-lbl"), 11, ".L1"},
		[]any{alSym("adr-lbl"), 12, ".L2"},
	}
	ld := []any{
		[]any{alSym("str-x"), 9, 0, 0},
		[]any{alSym("ldr-x"), 11, 0, 0},
		[]any{alSym("movz"), 0, 4096, 0},
		[]any{alSym("str-x"), 0, 11, 8},
	}
	return []any{
		[]any{
			"a64-neg-r141c-lbl-tc-marker-ret",
			true,
			xavA64W6Framed(
				"xfn_r141c01",
				append(
					pub,
					append(
						lb,
						[]any{
							[]any{alSym("add-r"), 10, 28, 11},
							[]any{alSym("sub-r"), 10, 10, 12},
							[]any{alSym("ldr-x"), 0, 10, 232},
						},
					),
				),
			),
			alCat("xfn_r141c01@17: ", rx),
		},
		[]any{
			"a64-neg-r141c-lbl-tc-marker-launder",
			true,
			xavA64W6Framed(
				"xfn_r141c02",
				append(
					pub,
					append(
						lb,
						append(
							[]any{
								[]any{alSym("add-r"), 10, 28, 11},
								[]any{alSym("sub-r"), 10, 10, 12},
								[]any{alSym("ldr-x"), 9, 10, 232},
							},
							ld,
						),
					),
				),
			),
			alCat("xfn_r141c02@15: ", es),
		},
		[]any{
			"a64-neg-r141c-lbl-tc-marker-fp",
			true,
			xavA64W6Framed(
				"xfn_r141c03",
				append(
					pub,
					append(
						lb,
						[]any{
							[]any{alSym("add-r"), 10, 28, 11},
							[]any{alSym("sub-r"), 10, 10, 12},
							[]any{alSym("ldr-d"), 0, 10, 232},
							[]any{alSym("fmov-xd"), 0, 0},
						},
					),
				),
			),
			"xfn_r141c03@14: saved frame link escapes into an FP/SIMD register",
		},
		[]any{
			"a64-neg-r141c-lbl-x29-link",
			true,
			xavA64W6Framed(
				"xfn_r141c04",
				append(
					lb,
					append(
						[]any{
							[]any{alSym("add-r"), 10, 29, 12},
							[]any{alSym("sub-r"), 10, 10, 11},
							[]any{alSym("ldur-x"), 9, 10, -8},
						},
						ld,
					),
				),
			),
			alCat("xfn_r141c04@13: ", es),
		},
		[]any{
			"a64-neg-r141c-lbl-unwind-record",
			true,
			xavA64W6Framed(
				"xfn_r141c05",
				append(
					lb,
					append(
						[]any{
							[]any{alSym("add-r"), 10, 28, 12},
							[]any{alSym("sub-r"), 10, 10, 11},
							[]any{alSym("ldr-x"), 9, 10, 336},
						},
						ld,
					),
				),
			),
			alCat("xfn_r141c05@13: ", es),
		},
		[]any{
			"a64-neg-r141c-lbl-fn-entry",
			true,
			xavA64Dump2(
				"xfn_r141c06",
				[]any{
					[]any{alSym("lbl"), "xfn_r141c06"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ldr-x"), 16, 29, 0},
					[]any{alSym("str-x"), 16, 28, 224},
					[]any{alSym("adr-lbl"), 11, "xfn_w6sib"},
					[]any{alSym("adr-lbl"), 12, "xfn_r141c06"},
					[]any{alSym("add-r"), 10, 28, 11},
					[]any{alSym("sub-r"), 10, 10, 12},
					[]any{alSym("ldr-x"), 0, 10, 232},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			alCat("xfn_r141c06@11: ", rx),
		},
		[]any{
			"a64-neg-r141c-lbl-sp-ext",
			true,
			xavA64Dump(
				"xfn_r141c07",
				alCons([]any{alSym("lbl"), "xfn_r141c07"}, alCons([]any{alSym("sub-i"), 31, 31, 16}, append(
					lb,
					[]any{
						[]any{alSym("add-ext"), 10, 31, 12},
						[]any{alSym("sub-ext"), 10, 10, 11},
						[]any{alSym("ldr-x"), 0, 10, 8},
						[]any{alSym("add-i"), 31, 31, 16},
						[]any{alSym("ret")},
					},
				))),
			),
			alCat("xfn_r141c07@12: ", rx),
		},
		[]any{
			"a64-neg-r141c-catch-x19-link",
			true,
			xavA64W6CatchFn(
				"xfn_r141c08",
				[]any{[]any{alSym("ldr-x"), 19, 29, 0}, []any{alSym("b"), "rt_prim_oob"}},
				[]any{[]any{alSym("movz"), 0, 4096, 0}, []any{alSym("str-x"), 0, 19, 8}},
			),
			alCat("xfn_r141c08@38: ", un, "19"),
		},
		[]any{
			"a64-neg-r141c-catch-x20-tc",
			true,
			xavA64W6CatchFn(
				"xfn_r141c09",
				[]any{[]any{alSym("mov-rr"), 20, 28}, []any{alSym("b"), "rt_prim_oob"}},
				[]any{[]any{alSym("movz"), 0, 0, 0}, []any{alSym("str-x"), 0, 20, 496}},
			),
			alCat("xfn_r141c09@38: ", un, "20"),
		},
		[]any{
			"a64-neg-r141c-catch-x19-ret",
			true,
			xavA64W6CatchFn(
				"xfn_r141c10",
				[]any{
					[]any{alSym("ldr-x"), 19, 29, 0},
					[]any{alSym("bl"), "rt_b_car"},
					[]any{alSym("ldur-x"), 19, 29, -16},
				},
				[]any{[]any{alSym("mov-rr"), 0, 19}},
			),
			alCat("xfn_r141c10@50: ", rx),
		},
		[]any{
			"a64-neg-r141c-catch-x9-record",
			true,
			xavA64R141cX9Catch(
				"xfn_r141c11",
				[]any{[]any{alSym("movz"), 0, 0, 0}, []any{alSym("str-x"), 0, 9, 24}},
			),
			alCat("xfn_r141c11@38: ", un, "9"),
		},
		[]any{
			"a64-neg-r141c-catch-x22-thrower",
			true,
			xavA64W6CatchFn(
				"xfn_r141c16",
				[]any{[]any{alSym("bl"), "rt_b_car"}},
				[]any{[]any{alSym("movz"), 0, 0, 0}, []any{alSym("str-x"), 0, 22, 0}},
			),
			alCat("xfn_r141c16@37: ", un, "22"),
		},
		[]any{
			"a64-neg-r141c-catch-x10-scratch",
			true,
			xavA64W6CatchFn(
				"xfn_r141c12",
				[]any{[]any{alSym("ldr-x"), 10, 29, 0}, []any{alSym("bl"), "rt_b_car"}},
				[]any{[]any{alSym("movz"), 0, 4096, 0}, []any{alSym("str-x"), 0, 10, 8}},
			),
			alCat("xfn_r141c12@38: ", un, "10"),
		},
		[]any{
			"a64-neg-r141c-catch-x11-trap",
			true,
			xavA64W6CatchFn(
				"xfn_r141c13",
				[]any{[]any{alSym("add-i"), 11, 29, 0}, []any{alSym("cbz"), 4, "rt_prim_oob"}},
				[]any{[]any{alSym("movz"), 0, 0, 0}, []any{alSym("str-x"), 0, 11, 8}},
			),
			alCat("xfn_r141c13@38: ", un, "11"),
		},
		[]any{
			"a64-neg-r141c-catch-x21-stack",
			true,
			xavA64W6CatchFn(
				"xfn_r141c14",
				[]any{
					[]any{alSym("add-i"), 21, 31, 0},
					[]any{alSym("bl"), "rt_b_car"},
					[]any{alSym("ldur-x"), 21, 29, -32},
				},
				[]any{[]any{alSym("movz"), 0, 0, 0}, []any{alSym("str-x"), 0, 21, 0}},
			),
			alCat("xfn_r141c14@39: ", un, "21"),
		},
		[]any{
			"a64-neg-r141c-catch-x16-label",
			true,
			xavA64W6CatchFn(
				"xfn_r141c15",
				[]any{[]any{alSym("bl"), "rt_b_car"}},
				[]any{[]any{alSym("movz"), 0, 0, 0}, []any{alSym("str-x"), 0, 16, 0}},
			),
			"xfn_r141c15@37: forbidden store through static code/data label address x16",
		},
	}
}

// Build `xav-a64-w6-catch-fn` around the protected call `bl rt_b_car` with an x9 write ahead of the prologue, so a
// handler that reads x9 does not make the function an entry reader of a closure environment.
// local
func xavA64R141cX9Catch(fname string, hnd []any) []any {
	is := nth(4, alHead(nth(4, xavA64W6CatchFn(fname, []any{[]any{alSym("bl"), "rt_b_car"}}, hnd))))
	return xavA64Dump(fname, alCons(alHead(is), alCons([]any{alSym("movz"), 9, 0, 0}, alTail(is))))
}

// Positives (R141c): non-negative constants still give exact TC and frame offsets, and a handler may use the delivered
// x0 and rewrite x9 and the callee-saved registers while pre-throw pointers it never reads stay unused.
// local
func xavA64R141cPosCases() []any {
	return []any{
		[]any{
			"a64-pos-r141c-const-offsets",
			true,
			xavA64W6Framed(
				"xfn_r141cp1",
				[]any{
					[]any{alSym("movz"), 11, 232, 0},
					[]any{alSym("add-r"), 10, 28, 11},
					[]any{alSym("ldr-x"), 0, 10, 0},
					[]any{alSym("movz"), 11, 16, 0},
					[]any{alSym("add-r"), 10, 31, 11},
					[]any{alSym("str-x"), 0, 10, 0},
					[]any{alSym("movz"), 11, 8, 0},
					[]any{alSym("sub-r"), 10, 29, 11},
					[]any{alSym("str-x"), 0, 10, 0},
				},
			),
		},
		[]any{
			"a64-pos-r141c-catch-handler",
			true,
			xavA64R141cX9Catch(
				"xfn_r141cp2",
				[]any{
					[]any{alSym("mov-rr"), 3, 0},
					[]any{alSym("movz"), 9, 1, 0},
					[]any{alSym("movz"), 19, 0, 0},
					[]any{alSym("orr-r"), 0, 19, 9},
					[]any{alSym("str-x"), 3, 31, 0},
				},
			),
		},
		[]any{
			"a64-pos-r141c-catch-unused-ptrs",
			true,
			xavA64W6CatchFn(
				"xfn_r141cp3",
				[]any{
					[]any{alSym("ldr-x"), 1, 29, 0},
					[]any{alSym("add-i"), 11, 29, 0},
					[]any{alSym("mov-rr"), 12, 28},
					[]any{alSym("bl"), "rt_b_car"},
				},
				[]any{[]any{alSym("mov-rr"), 3, 0}},
			),
		},
		[]any{
			"a64-pos-r141c-catch-mv-receive",
			true,
			xavA64W6CatchFn(
				"xfn_r141cp4",
				[]any{[]any{alSym("bl"), "rt_b_car"}},
				[]any{
					[]any{alSym("ldp-off"), 17, 16, 28, 27},
					[]any{alSym("cmp-r"), 16, 29},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("ccmp-i"), 17, 1, 4, "eq"},
					[]any{alSym("csel"), 1, 1, 16, "gt"},
					[]any{alSym("ccmp-i"), 17, 2, 4, "gt"},
					[]any{alSym("csel"), 2, 2, 16, "gt"},
					[]any{alSym("str-x"), 31, 28, 224},
					[]any{alSym("stp-off"), 1, 2, 0, 0},
				},
			),
		},
	}
}

// Run all synthetic positive AArch64 fixtures under Tier A (and Tier B where marked).
// local
func xavA64RunPosLoop(cases []any, rtA []any, rtB []any, cnt int64) (bool, int64, *string) {
	if (cases == nil) {
		return true, cnt, nil
	} else {
		c := alHead(cases)
		nm := nth(0, c)
		alsoB := nth(1, c)
		dump := nth(2, c)
		ok1, m1, _, _, _ := xavA64VerifyFormRt(dump, rtA)
		if (ok1 == nil) {
			return nil, cnt, alCat("A64 positive failed (Tier A): ", nm, " -> ", m1)
		} else if alTruthy(alsoB) {
			ok2, m2, _, _, _ := xavA64VerifyFormRt(dump, rtB)
			if (ok2 == nil) {
				return nil, cnt, alCat("A64 positive failed (Tier B): ", nm, " -> ", m2)
			} else {
				return xavA64RunPosLoop(alTail(cases), rtA, rtB, alWrap((cnt + 1)))
			}
		} else {
			return xavA64RunPosLoop(alTail(cases), rtA, rtB, alWrap((cnt + 1)))
		}
	}
}

// Run all synthetic negative AArch64 fixtures and verify every case fails with its expected substring.
// local
func xavA64RunNegLoop(cases []any, rtA []any, rtB []any, cnt int64) (bool, int64, *string) {
	if (cases == nil) {
		return true, cnt, nil
	} else {
		c := alHead(cases)
		nm := nth(0, c)
		strictOnly := nth(1, c)
		dump := nth(2, c)
		want := nth(3, c)
		tbls := func() any { if alTruthy(strictOnly) { return rtB }; return rtA }()
		ok, msg, _, _, _ := xavA64VerifyFormRt(dump, tbls)
		if alTruthy(ok) {
			return nil, cnt, alCat("A64 negative unexpectedly passed: ", nm)
		} else if (!(alTruthy(xavStrContainsP(msg, want)))) {
			return nil, cnt, alCat("A64 negative wrong reason: ", nm, " (want \"", want, "\", got \"", msg, "\")")
		} else {
			return xavA64RunNegLoop(alTail(cases), rtA, rtB, alWrap((cnt + 1)))
		}
	}
}

// Extract the quoted Typed Alien-S module list from `(def xa-os-s-kernel-mod-src () '(...))` in `forms`.
// local
func xavA64FindOsSMod(forms any) any {
	if (!pairp(forms)) {
		return nil
	} else if alTruthy(func() any {
		f := alHead(forms)
		return (pairp(f) &&
			(xavListLen(f) >= 4) &&
			alEqual(xavAirId(nth(0, f)), "def") &&
			alEqual(xavAirId(nth(1, f)), "xa-os-s-kernel-mod-src") &&
			pairp(nth(3, f)) &&
			alEqual(xavAirId(alHead(nth(3, f))), "quote"))
	}()) {
		return nth(1, nth(3, alHead(forms)))
	} else {
		return xavA64FindOsSMod(alTail(forms))
	}
}

// Serialize a list of top-level forms into newline-separated S-expression source text.
// local
func xavA64FormsToSrcLoop(xs []any, acc []any) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xavA64FormsToSrcLoop(alTail(xs), alCons("\n", alCons(formatSexp(alHead(xs)), acc)))
	}
}

// Verify real compiled AArch64 MIR dumps of `examples/hello_pure.aln`, `examples/alien_os/os_kernel.aln`
// (Tier B --strict-unpriv), and `tests/alien_s_os_selftest.aln` Layer-0 kernel module (Tier B --strict-unpriv).
// local
// !caps: (!fs !exec !try)
func xavA64RunRealDumps(comp string, td string, rtA []any, rtB []any, verbose any) (bool, int64, int64, []any, *string) {
	osPath := "examples/alien_os/os_kernel.aln"
	sPath := "tests/alien_s_os_selftest.aln"
	hpPath := "examples/hello_pure.aln"
	osBundle := xavPathJoin(td, "a64_os_kernel_bundle.aln")
	sModFile := xavPathJoin(td, "a64_alien_s_os_mod.aln")
	if (!(alTruthy(xavFileExistsP(hpPath)) &&
		alTruthy(xavFileExistsP(osPath)) &&
		alTruthy(xavFileExistsP(sPath)) &&
		alTruthy(xavFileExistsP("lib/json_scan.aln")) &&
		alTruthy(xavFileExistsP("lib/json.aln")) &&
		alTruthy(xavFileExistsP("lib/str.aln")) &&
		alTruthy(xavFileExistsP("lib/os_sys.aln")) &&
		alTruthy(xavFileExistsP("lib/os_vfs.aln")))) {
		return nil, 0, 0, nil, "missing real AArch64 self-test source file"
	} else {
		osSrc := bytesConcat(
			[]any{
				readFile("lib/json_scan.aln"),
				"\n",
				readFile("lib/json.aln"),
				"\n",
				readFile("lib/str.aln"),
				"\n",
				readFile("lib/os_sys.aln"),
				"\n",
				readFile("lib/os_vfs.aln"),
				"\n",
				readFile(osPath),
			},
		)
		_w1 := writeFile(osBundle, osSrc)
		sParsed := parseLisp(readFile(sPath))
		sMod := xavA64FindOsSMod(sParsed)
		if (!pairp(sMod)) {
			return nil, 0, 0, nil, "could not extract xa-os-s-kernel-mod-src from tests/alien_s_os_selftest.aln"
		} else {
			_w2 := writeFile(sModFile, xavA64FormsToSrcLoop(sMod, nil))
			ok1, m1, _, mf1, mi1 := xavA64VerifyLispRt(comp, hpPath, td, "st_a64_hp", nil, rtA)
			if (ok1 == nil) {
				return nil, 0, 0, nil, alCat("A64 real dump hello_pure -O1 failed: ", m1)
			} else {
				ok2, m2, _, mf2, mi2 := xavA64VerifyLispRt(comp, osBundle, td, "st_a64_os_o1", nil, rtB)
				if (ok2 == nil) {
					return nil, 0, 0, nil, alCat("A64 real dump os_kernel -O1 (--strict-unpriv) failed: ", m2)
				} else {
					ok3, m3, _, mf3, mi3 := xavA64VerifyLispRt(comp, osBundle, td, "st_a64_os_o2", true, rtB)
					if (ok3 == nil) {
						return nil, 0, 0, nil, alCat("A64 real dump os_kernel -O2 (--strict-unpriv) failed: ", m3)
					} else {
						ok4, m4, _, mf4, mi4 := xavA64VerifySLispRt(comp, sModFile, td, "st_a64_s_os", rtB)
						if (ok4 == nil) {
							return nil, 0, 0, nil, alCat("A64 real dump alien_s_os_selftest (--strict-unpriv) failed: ", m4)
						} else {
							totF := alWrap((mf1 + alWrap((mf2 + alWrap((mf3 + mf4))))))
							totI := alWrap((mi1 + alWrap((mi2 + alWrap((mi3 + mi4))))))
							logs := func() any {
								if alTruthy(verbose) {
									return []any{
										alCat("  [OK] A64 hello_pure -O1: fns=", alStr(mf1), " insts=", alStr(mi1)),
										alCat("  [OK] A64 os_kernel -O1 (--strict-unpriv): fns=", alStr(mf2), " insts=", alStr(mi2)),
										alCat("  [OK] A64 os_kernel -O2 (--strict-unpriv): fns=", alStr(mf3), " insts=", alStr(mi3)),
										alCat("  [OK] A64 alien_s_os_selftest (--strict-unpriv): fns=", alStr(mf4), " insts=", alStr(mi4)),
									}
								} else {
									return nil
								}
							}()
							return true, totF, totI, logs, nil
						}
					}
				}
			}
		}
	}
}

// AArch64 negative cases refusing the x86-64-only raw-pointer vector scratch helpers (direct `bl` and `adr-lbl`).
// local
func xavA64NegVscrCases() []any {
	return []any{
		[]any{
			"a64-neg-vscr-fma-v2f64",
			true,
			xavA64W6Framed(
				"xfn_a64vscr1",
				[]any{
					[]any{alSym("add-i"), 0, 29, 0},
					[]any{alSym("bl"), "rt_fma_soft_v2f64"},
					[]any{alSym("movz"), 0, 7, 0},
				},
			),
			"x86-64-only scratch helper on AArch64: rt_fma_soft_v2f64",
		},
		[]any{
			"a64-neg-vscr-fma-v4f32",
			true,
			xavA64W6Framed(
				"xfn_a64vscr2",
				[]any{
					[]any{alSym("add-i"), 0, 29, 0},
					[]any{alSym("bl"), "rt_fma_soft_v4f32"},
					[]any{alSym("movz"), 0, 7, 0},
				},
			),
			"x86-64-only scratch helper on AArch64: rt_fma_soft_v4f32",
		},
		[]any{
			"a64-neg-vscr-f16-narrow",
			true,
			xavA64W6Framed(
				"xfn_a64vscr3",
				[]any{
					[]any{alSym("mov-rr"), 0, 28},
					[]any{alSym("bl"), "rt_f16_narrow_v"},
					[]any{alSym("movz"), 0, 7, 0},
				},
			),
			"x86-64-only scratch helper on AArch64: rt_f16_narrow_v",
		},
		[]any{
			"a64-neg-vscr-f16-widen",
			true,
			xavA64W6Framed(
				"xfn_a64vscr4",
				[]any{
					[]any{alSym("add-i"), 0, 29, 0},
					[]any{alSym("movz"), 1, 999, 0},
					[]any{alSym("bl"), "rt_f16_widen_v"},
					[]any{alSym("movz"), 0, 7, 0},
				},
			),
			"x86-64-only scratch helper on AArch64: rt_f16_widen_v",
		},
		[]any{
			"a64-neg-vscr-adr-lbl",
			true,
			xavA64W6Framed(
				"xfn_a64vscr5",
				[]any{[]any{alSym("adr-lbl"), 10, "rt_fma_soft_v2f64"}, []any{alSym("movz"), 0, 7, 0}},
			),
			"forbidden adr-lbl of runtime data or internal label: rt_fma_soft_v2f64",
		},
		[]any{
			"a64-neg-x64-wr-slow",
			true,
			xavA64W6Framed(
				"xfn_a64wrs1",
				[]any{[]any{alSym("bl"), "rt_x64_wr_slow"}, []any{alSym("movz"), 0, 7, 0}},
			),
			"x86-64-only helper on AArch64: rt_x64_wr_slow",
		},
		[]any{
			"a64-neg-x64-wr-slow-adr-lbl",
			true,
			xavA64W6Framed(
				"xfn_a64wrs2",
				[]any{[]any{alSym("adr-lbl"), 10, "rt_x64_wr_slow"}, []any{alSym("movz"), 0, 7, 0}},
			),
			"forbidden adr-lbl of runtime data or internal label: rt_x64_wr_slow",
		},
	}
}

// Synthetic AArch64 CT-verifier SIMD taint cases: secret in vn (pos 3) or vm (pos 4) must taint public vd (pos 2)
// through v-smin/v-smax/v-sub/v-and and trip the cbz sink, and v-fsub must reject a secret operand as an FP sink.
// local
func xavA64CtSimdCases() []any {
	return []any{
		[]any{
			"a64-ct-v-smin-vn",
			"xfn_ct_smin1",
			"secret",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_smin1"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-smin"), alSym("s4"), 3, 1, 2},
				[]any{alSym("fmov-xd"), 2, 3},
				[]any{alSym("cbz"), 2, ".L1"},
				[]any{alSym("lbl"), ".L1"},
				[]any{alSym("ret")},
			},
		},
		[]any{
			"a64-ct-v-smin-vm",
			"xfn_ct_smin2",
			"secret",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_smin2"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-smin"), alSym("s4"), 3, 2, 1},
				[]any{alSym("fmov-xd"), 2, 3},
				[]any{alSym("cbz"), 2, ".L1"},
				[]any{alSym("lbl"), ".L1"},
				[]any{alSym("ret")},
			},
		},
		[]any{
			"a64-ct-v-smax-vn",
			"xfn_ct_smax1",
			"secret",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_smax1"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-smax"), alSym("s4"), 3, 1, 2},
				[]any{alSym("fmov-xd"), 2, 3},
				[]any{alSym("cbz"), 2, ".L1"},
				[]any{alSym("lbl"), ".L1"},
				[]any{alSym("ret")},
			},
		},
		[]any{
			"a64-ct-v-smax-vm",
			"xfn_ct_smax2",
			"secret",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_smax2"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-smax"), alSym("s4"), 3, 2, 1},
				[]any{alSym("fmov-xd"), 2, 3},
				[]any{alSym("cbz"), 2, ".L1"},
				[]any{alSym("lbl"), ".L1"},
				[]any{alSym("ret")},
			},
		},
		[]any{
			"a64-ct-v-sub-vn",
			"xfn_ct_sub1",
			"secret",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_sub1"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-sub"), alSym("s4"), 3, 1, 2},
				[]any{alSym("fmov-xd"), 2, 3},
				[]any{alSym("cbz"), 2, ".L1"},
				[]any{alSym("lbl"), ".L1"},
				[]any{alSym("ret")},
			},
		},
		[]any{
			"a64-ct-v-sub-vm",
			"xfn_ct_sub2",
			"secret",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_sub2"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-sub"), alSym("s4"), 3, 2, 1},
				[]any{alSym("fmov-xd"), 2, 3},
				[]any{alSym("cbz"), 2, ".L1"},
				[]any{alSym("lbl"), ".L1"},
				[]any{alSym("ret")},
			},
		},
		[]any{
			"a64-ct-v-and-vn",
			"xfn_ct_and1",
			"secret",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_and1"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-and"), alSym("b16"), 3, 1, 2},
				[]any{alSym("fmov-xd"), 2, 3},
				[]any{alSym("cbz"), 2, ".L1"},
				[]any{alSym("lbl"), ".L1"},
				[]any{alSym("ret")},
			},
		},
		[]any{
			"a64-ct-v-and-vm",
			"xfn_ct_and2",
			"secret",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_and2"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-and"), alSym("b16"), 3, 2, 1},
				[]any{alSym("fmov-xd"), 2, 3},
				[]any{alSym("cbz"), 2, ".L1"},
				[]any{alSym("lbl"), ".L1"},
				[]any{alSym("ret")},
			},
		},
		[]any{
			"a64-ct-v-fsub-fp-sink",
			"xfn_ct_fsub1",
			"floating-point MIR opcode v-fsub",
			[]any{
				[]any{alSym("lbl"), "xfn_ct_fsub1"},
				[]any{alSym("fmov-dx"), 1, 0},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-fsub"), alSym("s4"), 3, 1, 2},
				[]any{alSym("ret")},
			},
		},
	}
}

// Run every AArch64 CT SIMD taint case via `xcb-check-mir`, asserting each rejects with its expected violation substring.
// local
func xavA64RunCtSimdLoop(cases []any, rtA []any, cnt int64) (bool, int64, *string) {
	if (cases == nil) {
		return true, cnt, nil
	} else {
		c := alHead(cases)
		nm := nth(0, c)
		lbl := nth(1, c)
		want := nth(2, c)
		insts := nth(3, c)
		mir := []any{[]any{lbl, 0, 0, true, insts}}
		ok, msg, viols := xcbCheckMir(nil, mir, lbl, []any{0}, map[any]any{}, nil, rtA, "a64")
		joined := bytesConcat(
			xavListFold(
				func(acc []any, v any) []any {
					return alCons(alStr(v), alCons(" ", acc))
				},
				nil,
				viols,
			),
		)
		if alTruthy(ok) {
			return nil, cnt, alCat("A64 CT SIMD negative unexpectedly passed: ", nm)
		} else if (!(alTruthy(xavStrContainsP(joined, want)))) {
			return nil, cnt, alCat("A64 CT SIMD wrong reason: ", nm, " (want \"", want, "\", got \"", joined, "\" / ", msg, ")")
		} else {
			return xavA64RunCtSimdLoop(alTail(cases), rtA, alWrap((cnt + 1)))
		}
	}
}

// Positive A64-W2 D4a fixtures: fixed-op TTBR0_EL1, TLBI ASIDE1IS/VAE1IS, DAIFSet/Clr #2, SGI, CNTVCT in non-strict mode.
// local
func xavA64W2D4aPosCases() []any {
	return []any{
		[]any{
			"a64-pos-d4a-ttbr0",
			nil,
			xavA64Dump(
				"xfn_a64w2p1",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2p1"},
					[]any{alSym("mrs-sysreg"), 1, 16640},
					[]any{alSym("msr-sysreg"), 0, 16640},
					[]any{alSym("isb")},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-d4a-tlbi-asid",
			nil,
			xavA64Dump(
				"xfn_a64w2p2",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2p2"},
					[]any{alSym("dsb-ishst")},
					[]any{alSym("tlbi-aside1is"), 0},
					[]any{alSym("dsb-ish")},
					[]any{alSym("isb")},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-d4a-tlbi-va",
			nil,
			xavA64Dump(
				"xfn_a64w2p3",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2p3"},
					[]any{alSym("dsb-ishst")},
					[]any{alSym("tlbi-vae1is"), 0},
					[]any{alSym("dsb-ish")},
					[]any{alSym("isb")},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-d4a-daif-irq",
			nil,
			xavA64Dump(
				"xfn_a64w2p4",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2p4"},
					[]any{alSym("msr-daifset"), 2},
					[]any{alSym("msr-daifclr"), 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-d4a-sgi-cntvct",
			nil,
			xavA64Dump(
				"xfn_a64w2p5",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2p5"},
					[]any{alSym("mrs-sysreg"), 0, 24322},
					[]any{alSym("dsb-ishst")},
					[]any{alSym("msr-sysreg"), 1, 18013},
					[]any{alSym("isb")},
					[]any{alSym("ret")},
				},
			),
		},
	}
}

// Negative A64-W2 D4a fixtures: operand/allowlist checks in non-strict mode and strict rejection (reachable + dead).
// local
func xavA64W2D4aNegCases() []any {
	sp := "forbidden privileged/system instruction under --strict-unpriv: "
	return []any{
		[]any{
			"a64-neg-d4a-strict-tlbi-asid",
			true,
			xavA64Dump(
				"xfn_a64w2n1",
				[]any{[]any{alSym("lbl"), "xfn_a64w2n1"}, []any{alSym("tlbi-aside1is"), 0}, []any{alSym("ret")}},
			),
			alCat("xfn_a64w2n1@1: ", sp, "tlbi-aside1is"),
		},
		[]any{
			"a64-neg-d4a-strict-tlbi-va",
			true,
			xavA64Dump(
				"xfn_a64w2n2",
				[]any{[]any{alSym("lbl"), "xfn_a64w2n2"}, []any{alSym("tlbi-vae1is"), 0}, []any{alSym("ret")}},
			),
			alCat("xfn_a64w2n2@1: ", sp, "tlbi-vae1is"),
		},
		[]any{
			"a64-neg-d4a-strict-daifset",
			true,
			xavA64Dump(
				"xfn_a64w2n3",
				[]any{[]any{alSym("lbl"), "xfn_a64w2n3"}, []any{alSym("msr-daifset"), 2}, []any{alSym("ret")}},
			),
			alCat("xfn_a64w2n3@1: ", sp, "msr-daifset"),
		},
		[]any{
			"a64-neg-d4a-strict-daifclr",
			true,
			xavA64Dump(
				"xfn_a64w2n4",
				[]any{[]any{alSym("lbl"), "xfn_a64w2n4"}, []any{alSym("msr-daifclr"), 2}, []any{alSym("ret")}},
			),
			alCat("xfn_a64w2n4@1: ", sp, "msr-daifclr"),
		},
		[]any{
			"a64-neg-d4a-strict-dead-tlbi",
			true,
			xavA64Dump(
				"xfn_a64w2n5",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n5"},
					[]any{alSym("movz"), 0, 1, 0},
					[]any{alSym("ret")},
					[]any{alSym("tlbi-aside1is"), 0},
				},
			),
			alCat("xfn_a64w2n5@3: ", sp, "tlbi-aside1is"),
		},
		[]any{
			"a64-neg-d4a-strict-dead-daif",
			true,
			xavA64Dump(
				"xfn_a64w2n6",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n6"},
					[]any{alSym("movz"), 0, 1, 0},
					[]any{alSym("ret")},
					[]any{alSym("msr-daifclr"), 2},
				},
			),
			alCat("xfn_a64w2n6@3: ", sp, "msr-daifclr"),
		},
		[]any{
			"a64-neg-d4a-strict-ttbr0",
			true,
			xavA64Dump(
				"xfn_a64w2n7",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n7"},
					[]any{alSym("msr-sysreg"), 0, 16640},
					[]any{alSym("ret")},
				},
			),
			alCat("xfn_a64w2n7@1: ", sp, "msr-sysreg"),
		},
		[]any{
			"a64-neg-d4a-tlbi-asid-x28",
			nil,
			xavA64Dump(
				"xfn_a64w2n8",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n8"},
					[]any{alSym("tlbi-aside1is"), 28},
					[]any{alSym("ret")},
				},
			),
			"forbidden tlbi-aside1is from x28",
		},
		[]any{
			"a64-neg-d4a-tlbi-asid-badreg",
			nil,
			xavA64Dump(
				"xfn_a64w2n9",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n9"},
					[]any{alSym("tlbi-aside1is"), 31},
					[]any{alSym("ret")},
				},
			),
			"invalid tlbi-aside1is register operand",
		},
		[]any{
			"a64-neg-d4a-tlbi-va-x28",
			nil,
			xavA64Dump(
				"xfn_a64w2n10",
				[]any{[]any{alSym("lbl"), "xfn_a64w2n10"}, []any{alSym("tlbi-vae1is"), 28}, []any{alSym("ret")}},
			),
			"forbidden tlbi-vae1is from x28",
		},
		[]any{
			"a64-neg-d4a-daifset-imm15",
			nil,
			xavA64Dump(
				"xfn_a64w2n11",
				[]any{[]any{alSym("lbl"), "xfn_a64w2n11"}, []any{alSym("msr-daifset"), 15}, []any{alSym("ret")}},
			),
			"disallowed msr-daifset immediate (only #2 IRQ mask allowed): 15",
		},
		[]any{
			"a64-neg-d4a-daifclr-imm0",
			nil,
			xavA64Dump(
				"xfn_a64w2n12",
				[]any{[]any{alSym("lbl"), "xfn_a64w2n12"}, []any{alSym("msr-daifclr"), 0}, []any{alSym("ret")}},
			),
			"disallowed msr-daifclr immediate (only #2 IRQ mask allowed): 0",
		},
		[]any{
			"a64-neg-d4a-daifset-oob",
			nil,
			xavA64Dump(
				"xfn_a64w2n13",
				[]any{[]any{alSym("lbl"), "xfn_a64w2n13"}, []any{alSym("msr-daifset"), 16}, []any{alSym("ret")}},
			),
			"invalid msr-daifset immediate",
		},
		[]any{
			"a64-neg-d4a-ttbr0-x28",
			nil,
			xavA64Dump(
				"xfn_a64w2n14",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n14"},
					[]any{alSym("msr-sysreg"), 28, 16640},
					[]any{alSym("ret")},
				},
			),
			"forbidden msr-sysreg from x28",
		},
		[]any{
			"a64-neg-d4a-tlbi-asid-tc-derived",
			nil,
			xavA64Dump(
				"xfn_a64w2n15",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n15"},
					[]any{alSym("mov-rr"), 0, 28},
					[]any{alSym("tlbi-aside1is"), 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden tlbi-aside1is from TC/unknown pointer x0",
		},
		[]any{
			"a64-neg-d4a-tlbi-va-tc-derived",
			nil,
			xavA64Dump(
				"xfn_a64w2n16",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n16"},
					[]any{alSym("add-i"), 0, 28, 16},
					[]any{alSym("tlbi-vae1is"), 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden tlbi-vae1is from TC/unknown pointer x0",
		},
		[]any{
			"a64-neg-d4a-ttbr0-tc-derived",
			nil,
			xavA64Dump(
				"xfn_a64w2n17",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n17"},
					[]any{alSym("mov-rr"), 0, 28},
					[]any{alSym("msr-sysreg"), 0, 16640},
					[]any{alSym("ret")},
				},
			),
			"forbidden msr-sysreg from TC/unknown pointer x0",
		},
		[]any{
			"a64-neg-d4a-ttbr0-unk-derived",
			nil,
			xavA64Dump(
				"xfn_a64w2n18",
				[]any{
					[]any{alSym("lbl"), "xfn_a64w2n18"},
					[]any{alSym("add-r"), 0, 28, 1},
					[]any{alSym("msr-sysreg"), 0, 16640},
					[]any{alSym("ret")},
				},
			),
			"forbidden msr-sysreg from TC/unknown pointer x0",
		},
	}
}

// Positive R181b fixtures: valid 32-bit unsigned division `udiv32` accepted under both Tier A and `--strict-unpriv`.
// local
func xavA64R181bPosCases() []any {
	return []any{
		[]any{
			"a64-pos-r181b-udiv32",
			true,
			xavA64Dump(
				"xfn_r181bp1",
				[]any{
					[]any{alSym("lbl"), "xfn_r181bp1"},
					[]any{alSym("movz"), 1, 7, 0},
					[]any{alSym("udiv32"), 0, 0, 1},
					[]any{alSym("ret")},
				},
			),
		},
	}
}

// Negative R181b fixtures: unreachable dead-block D4a privileged ops rejected under `--strict-unpriv` (single and
// multi-function dumps) and `udiv32` operand, reserved-reg, pointer-taint, static-label-taint, and closure-eligibility checks.
// local
func xavA64NegR181bCases() []any {
	sp := "forbidden privileged/system instruction under --strict-unpriv: "
	return []any{
		[]any{
			"a64-neg-r181b-dead-hvc",
			true,
			xavA64Dump(
				"xfn_r181b01",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b01"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("hvc"), 0},
				},
			),
			alCat("xfn_r181b01@3: ", sp, "hvc"),
		},
		[]any{
			"a64-neg-r181b-dead-smc",
			true,
			xavA64Dump(
				"xfn_r181b02",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b02"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("smc"), 0},
				},
			),
			alCat("xfn_r181b02@3: ", sp, "smc"),
		},
		[]any{
			"a64-neg-r181b-dead-wfi",
			true,
			xavA64Dump(
				"xfn_r181b03",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b03"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("wfi")},
				},
			),
			alCat("xfn_r181b03@3: ", sp, "wfi"),
		},
		[]any{
			"a64-neg-r181b-dead-mrs",
			true,
			xavA64Dump(
				"xfn_r181b04",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b04"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("mrs-sysreg"), 0, 24322},
				},
			),
			alCat("xfn_r181b04@3: ", sp, "mrs-sysreg"),
		},
		[]any{
			"a64-neg-r181b-dead-msr",
			true,
			xavA64Dump(
				"xfn_r181b05",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b05"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("msr-sysreg"), 0, 24345},
				},
			),
			alCat("xfn_r181b05@3: ", sp, "msr-sysreg"),
		},
		[]any{
			"a64-neg-r181b-dead-dc-cvac",
			true,
			xavA64Dump(
				"xfn_r181b06",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b06"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("dc-cvac"), 0},
				},
			),
			alCat("xfn_r181b06@3: ", sp, "dc-cvac"),
		},
		[]any{
			"a64-neg-r181b-dead-dc-civac",
			true,
			xavA64Dump(
				"xfn_r181b07",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b07"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("dc-civac"), 0},
				},
			),
			alCat("xfn_r181b07@3: ", sp, "dc-civac"),
		},
		[]any{
			"a64-neg-r181b-dead-dc-ivac",
			true,
			xavA64Dump(
				"xfn_r181b08",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b08"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("dc-ivac"), 0},
				},
			),
			alCat("xfn_r181b08@3: ", sp, "dc-ivac"),
		},
		[]any{
			"a64-neg-r181b-dead-ic-ivau",
			true,
			xavA64Dump(
				"xfn_r181b09",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b09"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("ic-ivau"), 0},
				},
			),
			alCat("xfn_r181b09@3: ", sp, "ic-ivau"),
		},
		[]any{
			"a64-neg-r181b-dead-multifn-hvc",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_r181b10a",
						0,
						32,
						true,
						[]any{[]any{alSym("lbl"), "xfn_r181b10a"}, []any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}},
					},
					[]any{
						"xfn_r181b10b",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r181b10b"},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("ret")},
							[]any{alSym("hvc"), 0},
							[]any{alSym("smc"), 0},
							[]any{alSym("wfi")},
						},
					},
				},
			},
			alCat("xfn_r181b10b@3: ", sp, "hvc"),
		},
		[]any{
			"a64-neg-r181b-udiv32-ptr-taint",
			true,
			xavA64Dump(
				"xfn_r181b11",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b11"},
					[]any{alSym("movz"), 1, 2, 0},
					[]any{alSym("udiv32"), 0, 28, 1},
					[]any{alSym("ret")},
				},
			),
			"xfn_r181b11@3: ret returns a frame/stack/TC pointer in x0",
		},
		[]any{
			"a64-neg-r181b-udiv32-rm-ptr-taint",
			true,
			xavA64Dump(
				"xfn_r181b16",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b16"},
					[]any{alSym("movz"), 1, 2, 0},
					[]any{alSym("udiv32"), 0, 1, 28},
					[]any{alSym("ret")},
				},
			),
			"xfn_r181b16@3: ret returns a frame/stack/TC pointer in x0",
		},
		[]any{
			"a64-neg-r181b-udiv32-sa-taint",
			true,
			xavA64Dump(
				"xfn_r181b12",
				[]any{
					[]any{alSym("lbl"), "xfn_r181b12"},
					[]any{alSym("adr-lbl"), 2, "xglb_u32"},
					[]any{alSym("movz"), 1, 2, 0},
					[]any{alSym("udiv32"), 2, 2, 1},
					[]any{alSym("str-x"), 0, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"xfn_r181b12@4: forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-r181b-udiv32-forged-clo",
			true,
			xavA64W6CloCall(
				"xfn_r181b13",
				[]any{[]any{alSym("movz"), 1, 2, 0}, []any{alSym("udiv32"), 0, 0, 1}},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-r181b-udiv32-bad-reg",
			true,
			xavA64Dump(
				"xfn_r181b14",
				[]any{[]any{alSym("lbl"), "xfn_r181b14"}, []any{alSym("udiv32"), 0, 32, 1}, []any{alSym("ret")}},
			),
			"xfn_r181b14@1: invalid 3-reg operand",
		},
		[]any{
			"a64-neg-r181b-udiv32-x18",
			true,
			xavA64Dump(
				"xfn_r181b15",
				[]any{[]any{alSym("lbl"), "xfn_r181b15"}, []any{alSym("udiv32"), 18, 0, 1}, []any{alSym("ret")}},
			),
			"xfn_r181b15@1: forbidden write to platform register x18",
		},
	}
}

// Negative AArch64 fixtures: inter-procedural live-in argument-mask leaks across `bl` and tail `b`,
// call-clobbered dead argument leaks into user callees, and `raw-mv` `ret` returning a call-clobbered dead `x1`.
// local
func xavA64NegM8InterprocCases() []any {
	calleeX1 := []any{
		"xfn_m8_c1",
		0,
		0,
		nil,
		[]any{[]any{alSym("lbl"), "xfn_m8_c1"}, []any{alSym("mov-rr"), 0, 1}, []any{alSym("ret")}},
	}
	calleeX2 := []any{
		"xfn_m8_c2",
		0,
		0,
		nil,
		[]any{[]any{alSym("lbl"), "xfn_m8_c2"}, []any{alSym("mov-rr"), 0, 2}, []any{alSym("ret")}},
	}
	clob := []any{
		"xfn_m8_w",
		0,
		0,
		nil,
		[]any{[]any{alSym("lbl"), "xfn_m8_w"}, []any{alSym("movz"), 0, 8, 0}, []any{alSym("ret")}},
	}
	return []any{
		[]any{
			"a64-neg-m8-interproc-bl-ptr",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_m8_01",
						0,
						16,
						nil,
						[]any{
							[]any{alSym("lbl"), "xfn_m8_01"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("movz"), 0, 8, 0},
							[]any{alSym("mov-rr"), 1, 29},
							[]any{alSym("bl"), "xfn_m8_c1"},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					calleeX1,
				},
			},
			"frame/stack/TC pointer passed in x1 to xfn_m8_c1",
		},
		[]any{
			"a64-neg-m8-interproc-tail-b-ptr",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_m8_02",
						0,
						0,
						nil,
						[]any{
							[]any{alSym("lbl"), "xfn_m8_02"},
							[]any{alSym("movz"), 0, 8, 0},
							[]any{alSym("mov-rr"), 2, 28},
							[]any{alSym("b"), "xfn_m8_c2"},
						},
					},
					calleeX2,
				},
			},
			"frame/stack/TC pointer passed in x2 to xfn_m8_c2",
		},
		[]any{
			"a64-neg-m8-interproc-bl-cd",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_m8_03",
						0,
						16,
						nil,
						[]any{
							[]any{alSym("lbl"), "xfn_m8_03"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("movz"), 0, 8, 0},
							[]any{alSym("bl"), "xfn_m8_w"},
							[]any{alSym("mov-rr"), 1, 3},
							[]any{alSym("bl"), "xfn_m8_c1"},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					clob,
					calleeX1,
				},
			},
			"call-clobbered dead register passed in x1 to xfn_m8_c1",
		},
		[]any{
			"a64-neg-m8-raw-mv-ret-cd",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-o2",
				nil,
				[]any{
					alSym("air-module"),
					alSym("module"),
					[]any{alSym("attrs"), alSym("target-independent")},
					[]any{
						alSym("func"),
						alSym("rmv_leak"),
						nil,
						alSym("->"),
						[]any{alSym("val"), alSym("val")},
						[]any{alSym("attrs"), alSym("raw-mv"), alSym("closed-world")},
						[]any{
							alSym("block"),
							alSym("entry"),
							nil,
							[]any{
								alSym("="),
								[]any{alSym("v0"), alSym("val")},
								[]any{alSym("h.const"), []any{alSym("i"), 1}},
							},
							[]any{
								alSym("="),
								[]any{alSym("v1"), alSym("val")},
								[]any{alSym("h.const"), []any{alSym("i"), 2}},
							},
							[]any{alSym("ret"), alSym("v0"), alSym("v1")},
						},
					},
					[]any{
						alSym("func"),
						alSym("helper"),
						nil,
						alSym("->"),
						[]any{alSym("val")},
						[]any{alSym("attrs"), alSym("loop-opt")},
						[]any{
							alSym("block"),
							alSym("entry"),
							nil,
							[]any{
								alSym("="),
								[]any{alSym("v0"), alSym("val")},
								[]any{alSym("h.const"), []any{alSym("i"), 1}},
							},
							[]any{alSym("ret"), alSym("v0")},
						},
					},
				},
				[]any{
					[]any{
						"xfn_m8_04",
						0,
						16,
						nil,
						[]any{
							[]any{alSym("lbl"), "xfn_m8_04"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("bl"), "xfn_m8_w"},
							[]any{alSym("movz"), 0, 8, 0},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
						nil,
						[]any{
							alSym("ev"),
							1,
							[]any{alSym("air-fn"), "rmv_leak"},
							[]any{
								alSym("tier2-v1"),
								[]any{
									alSym("sig"),
									[]any{alSym("params")},
									[]any{alSym("rets"), alSym("val"), alSym("val")},
									[]any{alSym("raw-mv")},
								},
								[]any{alSym("layout")},
								0,
								0,
								[]any{alSym("entry-copy"), 0, 0},
								[]any{alSym("calls")},
							},
						},
					},
					clob,
				},
			},
			"ret returns a call-clobbered dead register in x1",
		},
		[]any{
			"a64-neg-rt-clo-name-adr",
			true,
			xavA64Dump(
				"xfn_a64_rtclonm1",
				[]any{
					[]any{alSym("lbl"), "xfn_a64_rtclonm1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl-add"), 0, "rt_clo_name", 4},
					[]any{alSym("movz"), 1, 0, 0},
					[]any{alSym("bl"), "rt_call_clo"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-lbl of runtime data or internal label: rt_clo_name",
		},
		[]any{
			"a64-neg-rt-clo-name-table-blr",
			true,
			xavA64Dump(
				"xfn_a64_rtclonm2",
				[]any{
					[]any{alSym("lbl"), "xfn_a64_rtclonm2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl-add"), 0, "rt_clo_name_in_table", 4},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lerr"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lerr"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-lbl of runtime data or internal label: rt_clo_name_in_table",
		},
	}
}

// Build a minimal x86-64 MIR dump wrapping `insts` under `xfn_fsp`.
// local
func xavFsX64Dump(insts []any) []any {
	return []any{
		alSym("xa-air-mir-dump"),
		"fs-x64",
		nil,
		nil,
		[]any{[]any{"xfn_fsp", 0, 0, true, alCons([]any{0, "xfn_fsp"}, insts)}},
	}
}

// Build a minimal versioned AArch64 `-v2` MIR dump wrapping `insts` under `leaf_fsa`.
// local
func xavFsA64V2Dump(insts []any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump-v2"),
		"a64-alien-s",
		nil,
		nil,
		[]any{
			[]any{
				"leaf_fsa",
				0,
				32,
				true,
				alCons([]any{alSym("lbl"), "leaf_fsa"}, insts),
				nil,
				[]any{
					alSym("ev"),
					1,
					[]any{
						alSym("csp-v1"),
						0,
						-1,
						[]any{alSym("imap")},
						[]any{alSym("def")},
						[]any{alSym("use")},
						[]any{alSym("calls")},
					},
				},
			},
		},
	}
}

// Verify every `(label dump want-ok substr)` row in `rows` using `xav-verify-dump-form-bound-rt` with `rt-tbls`, `req-arch`, and `fs-p`.
// local
func xavFsRunRows(rows []any, rtTbls []any, reqArch any, fsP bool) *string {
	if (rows == nil) {
		return nil
	} else {
		r := alHead(rows)
		lbl := nth(0, r)
		dump := nth(1, r)
		wantOk := nth(2, r)
		subS := nth(3, r)
		ok, msg, _, _, _ := xavVerifyDumpFormBoundRt(dump, rtTbls, reqArch, fsP)
		if (alTruthy(wantOk) && (!alTruthy(ok))) {
			return alCat("fs-irv positive failed [", lbl, "]: ", msg)
		} else if ((!alTruthy(wantOk)) && alTruthy(ok)) {
			return alCat("fs-irv negative unexpectedly passed [", lbl, "]")
		} else if ((!alTruthy(wantOk)) && stringp(subS) && (!(alTruthy(xavStrContainsP(msg, subS))))) {
			return alCat("fs-irv negative wrong msg [", lbl, "]: got '", msg, "' expected '", subS, "'")
		} else {
			return xavFsRunRows(alTail(rows), rtTbls, reqArch, fsP)
		}
	}
}

// Check every x86-64 0-arg privileged opcode in `ops` fails under `rt-b` and passes under `rt-bp`.
// local
func xavFsCheckX64Ops(ops []any, rtB []any, rtBp []any) *string {
	if (ops == nil) {
		return nil
	} else {
		op := alHead(ops)
		d := xavFsX64Dump([]any{[]any{op}, []any{4, 0, 7}, []any{21}})
		ok1, _, _, _, _ := xavVerifyAirFormRt(d, rtB)
		ok2, m2, _, _, _ := xavVerifyAirFormRt(d, rtBp)
		if alTruthy(ok1) {
			return alCat("fs-irv x64 op ", alStr(op), " unexpectedly passed --strict-unpriv")
		} else if (!alTruthy(ok2)) {
			return alCat("fs-irv x64 op ", alStr(op), " failed --strict-unpriv --allow-priv-isa: ", m2)
		} else {
			return xavFsCheckX64Ops(alTail(ops), rtB, rtBp)
		}
	}
}

// Test x86-64 `--strict-unpriv` vs `--strict-unpriv --allow-priv-isa` allowlist and negative security boundaries.
// local
func xavFsTestX64PrivIsa(rtB []any, rtBp []any) *string {
	e0 := xavFsCheckX64Ops([]any{227, 228, 229, 230, 231, 232, 233, 234, 237}, rtB, rtBp)
	if (!(e0 == nil)) {
		return e0
	} else {
		return xavFsRunRows(
			[]any{
				[]any{"x64-pos-rdtsc", xavFsX64Dump([]any{[]any{68}, []any{4, 0, 7}, []any{21}}), true, nil},
				[]any{
					"x64-pos-cpuid",
					xavFsX64Dump(
						[]any{
							[]any{18, 3},
							[]any{4, 0, 0},
							[]any{4, 1, 0},
							[]any{103},
							[]any{19, 3},
							[]any{4, 0, 7},
							[]any{21},
						},
					),
					true,
					nil,
				},
				[]any{
					"x64-pos-cpuid-slot-reuse",
					xavFsX64Dump(
						[]any{
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 48},
							[]any{3, 5, -32, 3},
							[]any{4, 0, 0},
							[]any{4, 1, 0},
							[]any{103},
							[]any{2, 3, 5, -32},
							[]any{3, 5, -32, 1},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					),
					true,
					nil,
				},
				[]any{
					"x64-neg-cpuid-clobber-after-restore",
					xavFsX64Dump(
						[]any{
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 48},
							[]any{3, 5, -32, 3},
							[]any{4, 0, 0},
							[]any{4, 1, 0},
							[]any{103},
							[]any{2, 3, 5, -32},
							[]any{4, 3, 1},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					),
					nil,
					"unsaved callee-saved reg rbx",
				},
				[]any{
					"x64-pos-rdrand",
					xavFsX64Dump([]any{[]any{235, 0}, []any{4, 0, 7}, []any{21}}),
					true,
					nil,
				},
				[]any{
					"x64-pos-rdseed",
					xavFsX64Dump([]any{[]any{236, 0}, []any{4, 0, 7}, []any{21}}),
					true,
					nil,
				},
				[]any{
					"x64-neg-syscall",
					xavFsX64Dump([]any{[]any{53}, []any{4, 0, 7}, []any{21}}),
					nil,
					"forbidden raw syscall",
				},
				[]any{
					"x64-neg-rdgsbase",
					xavFsX64Dump([]any{[]any{177, 0}, []any{4, 0, 7}, []any{21}}),
					nil,
					"forbidden rdgsbase",
				},
				[]any{
					"x64-neg-wrgsbase",
					xavFsX64Dump([]any{[]any{178, 0}, []any{4, 0, 7}, []any{21}}),
					nil,
					"forbidden wrgsbase",
				},
				[]any{
					"x64-neg-ind-call",
					xavFsX64Dump(
						[]any{
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{59, 0},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					),
					nil,
					"call",
				},
				[]any{"x64-neg-ind-jmp", xavFsX64Dump([]any{[]any{60, 0}}), nil, "jmp"},
				[]any{
					"x64-neg-gs-write",
					xavFsX64Dump([]any{[]any{71, 0, 0}, []any{4, 0, 7}, []any{21}}),
					nil,
					"gs:",
				},
				[]any{
					"x64-neg-rt-ffi",
					xavFsX64Dump(
						[]any{
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{9, "rt_b_ffi_call"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					),
					nil,
					"rt_b_ffi_call",
				},
				[]any{
					"x64-neg-rt-io",
					xavFsX64Dump(
						[]any{
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{9, "rt_b_read_file"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					),
					nil,
					"rt_b_read_file",
				},
				[]any{
					"x64-neg-rt-fd-open",
					xavFsX64Dump(
						[]any{
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{9, "rt_b_fd_open"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					),
					nil,
					"rt_b_fd_open",
				},
				[]any{
					"x64-neg-cross-unit",
					xavFsX64Dump(
						[]any{
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{9, "xfn_ext_other"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					),
					nil,
					"cross-unit",
				},
				[]any{
					"x64-neg-cpuid-rbx",
					xavFsX64Dump([]any{[]any{4, 0, 0}, []any{103}, []any{4, 0, 7}, []any{21}}),
					nil,
					"rbx",
				},
			},
			rtBp,
			"x86-64",
			true,
		)
	}
}

// Check every sysreg encoding in `encs` with `op` (`mrs-sysreg` or `msr-sysreg`) fails under `rt-b` and passes under `rt-bp`.
// local
func xavFsCheckA64Sysregs(op any, encs []any, rtB []any, rtBp []any) *string {
	if (encs == nil) {
		return nil
	} else {
		enc := alHead(encs)
		d := xavFsA64V2Dump([]any{[]any{op, 0, enc}, []any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}})
		ok1, _, _, _, _ := xavA64VerifyFormRt(d, rtB)
		ok2, m2, _, _, _ := xavA64VerifyFormRt(d, rtBp)
		if alTruthy(ok1) {
			return alCat("fs-irv a64 ", alStr(op), " ", alStr(enc), " unexpectedly passed --strict-unpriv")
		} else if (!alTruthy(ok2)) {
			return alCat("fs-irv a64 ", alStr(op), " ", alStr(enc), " failed --strict-unpriv --allow-priv-isa: ", m2)
		} else {
			return xavFsCheckA64Sysregs(op, alTail(encs), rtB, rtBp)
		}
	}
}

// Check every AArch64 instruction in `ins-list` fails under plain `--strict-unpriv` (`rt-b`) and passes under `rt-bp`.
// local
func xavFsCheckA64PrivOps(insList []any, rtB []any, rtBp []any) *string {
	if (insList == nil) {
		return nil
	} else {
		ins := alHead(insList)
		d := xavFsA64V2Dump([]any{ins, []any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}})
		ok1, _, _, _, _ := xavA64VerifyFormRt(d, rtB)
		ok2, m2, _, _, _ := xavA64VerifyFormRt(d, rtBp)
		if alTruthy(ok1) {
			return alCat("fs-irv a64 ", alStr(alHead(ins)), " unexpectedly passed --strict-unpriv")
		} else if (!alTruthy(ok2)) {
			return alCat("fs-irv a64 ", alStr(alHead(ins)), " failed --strict-unpriv --allow-priv-isa: ", m2)
		} else {
			return xavFsCheckA64PrivOps(alTail(insList), rtB, rtBp)
		}
	}
}

// Test AArch64 `--strict-unpriv` vs `--strict-unpriv --allow-priv-isa` (all 27 sysregs, `hvc/smc #0`, barriers, and negatives).
// local
func xavFsTestA64PrivIsa(rtB []any, rtBp []any) *string {
	roRw := []any{
		16389,
		16432,
		16944,
		17984,
		17986,
		17987,
		18011,
		18016,
		18018,
		18019,
		18020,
		18021,
		18022,
		18023,
		22816,
		22817,
		24320,
		24322,
		24344,
		24345,
		24346,
	}
	woRw := []any{
		16944,
		17985,
		17987,
		18009,
		18013,
		18014,
		18015,
		18017,
		18019,
		18020,
		18021,
		18022,
		18023,
		24344,
		24345,
		24346,
	}
	e1 := xavFsCheckA64Sysregs(alSym("mrs-sysreg"), roRw, rtB, rtBp)
	e2 := func() any { if (e1 == nil) { return xavFsCheckA64Sysregs(alSym("msr-sysreg"), woRw, rtB, rtBp) }; return e1 }()
	e3 := func() any {
		if (e2 == nil) {
			return xavFsCheckA64PrivOps(
				[]any{
					[]any{alSym("hvc"), 0},
					[]any{alSym("smc"), 0},
					[]any{alSym("wfi")},
					[]any{alSym("dc-cvac"), 0},
					[]any{alSym("dc-civac"), 0},
					[]any{alSym("dc-ivac"), 0},
					[]any{alSym("ic-ivau"), 0},
				},
				rtB,
				rtBp,
			)
		} else {
			return e2
		}
	}()
	if (!(e3 == nil)) {
		return e3
	} else {
		return xavFsRunRows(
			[]any{
				[]any{
					"a64-pos-fences",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("dmb-oshld")},
							[]any{alSym("dmb-osh")},
							[]any{alSym("dsb-sy")},
							[]any{alSym("dsb-ish")},
							[]any{alSym("dsb-ishst")},
							[]any{alSym("isb")},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("ret")},
						},
					),
					true,
					nil,
				},
				[]any{
					"a64-pos-llsc-stp-pre-x13x14",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stp-pre"), 13, 14, 31, -2},
							[]any{alSym("movz"), 13, 1, 0},
							[]any{alSym("movz"), 14, 2, 0},
							[]any{alSym("ldp-post"), 13, 14, 31, 2},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					true,
					nil,
				},
				[]any{
					"a64-neg-llsc-stp-pre-x13-ret",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 32},
							[]any{alSym("stp-pre"), 13, 14, 31, -2},
							[]any{alSym("movz"), 13, 1, 0},
							[]any{alSym("movz"), 14, 2, 0},
							[]any{alSym("ldp-post"), 13, 14, 31, 2},
							[]any{alSym("mov-rr"), 0, 13},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					nil,
					"call-clobbered dead register",
				},
				[]any{
					"a64-neg-mrs-16640",
					xavFsA64V2Dump([]any{[]any{alSym("mrs-sysreg"), 0, 16640}, []any{alSym("ret")}}),
					nil,
					"disallowed mrs-sysreg encoding: 16640",
				},
				[]any{
					"a64-neg-msr-16640",
					xavFsA64V2Dump([]any{[]any{alSym("msr-sysreg"), 0, 16640}, []any{alSym("ret")}}),
					nil,
					"disallowed msr-sysreg encoding: 16640",
				},
				[]any{
					"a64-neg-mrs-unlisted",
					xavFsA64V2Dump([]any{[]any{alSym("mrs-sysreg"), 0, 16512}, []any{alSym("ret")}}),
					nil,
					"disallowed mrs-sysreg encoding: 16512",
				},
				[]any{
					"a64-neg-mrs-wo",
					xavFsA64V2Dump([]any{[]any{alSym("mrs-sysreg"), 0, 18013}, []any{alSym("ret")}}),
					nil,
					"disallowed mrs-sysreg encoding: 18013",
				},
				[]any{
					"a64-neg-msr-ro",
					xavFsA64V2Dump([]any{[]any{alSym("msr-sysreg"), 0, 24322}, []any{alSym("ret")}}),
					nil,
					"disallowed msr-sysreg encoding: 24322",
				},
				[]any{
					"a64-neg-msr-x28",
					xavFsA64V2Dump([]any{[]any{alSym("msr-sysreg"), 28, 24345}, []any{alSym("ret")}}),
					nil,
					"forbidden msr-sysreg from x28",
				},
				[]any{
					"a64-neg-msr-tc-copy",
					xavFsA64V2Dump([]any{[]any{alSym("mov-rr"), 0, 28}, []any{alSym("msr-sysreg"), 0, 24345}, []any{alSym("ret")}}),
					nil,
					"TC/unknown pointer",
				},
				[]any{
					"a64-neg-dc-cvac-x28",
					xavFsA64V2Dump([]any{[]any{alSym("dc-cvac"), 28}, []any{alSym("ret")}}),
					nil,
					"forbidden dc-cvac from x28",
				},
				[]any{
					"a64-neg-dc-civac-x28",
					xavFsA64V2Dump([]any{[]any{alSym("dc-civac"), 28}, []any{alSym("ret")}}),
					nil,
					"forbidden dc-civac from x28",
				},
				[]any{
					"a64-neg-dc-ivac-x28",
					xavFsA64V2Dump([]any{[]any{alSym("dc-ivac"), 28}, []any{alSym("ret")}}),
					nil,
					"forbidden dc-ivac from x28",
				},
				[]any{
					"a64-neg-ic-ivau-x28",
					xavFsA64V2Dump([]any{[]any{alSym("ic-ivau"), 28}, []any{alSym("ret")}}),
					nil,
					"forbidden ic-ivau from x28",
				},
				[]any{
					"a64-neg-dc-cvac-tc",
					xavFsA64V2Dump([]any{[]any{alSym("mov-rr"), 0, 28}, []any{alSym("dc-cvac"), 0}, []any{alSym("ret")}}),
					nil,
					"TC/unknown pointer",
				},
				[]any{
					"a64-neg-dc-civac-tc",
					xavFsA64V2Dump([]any{[]any{alSym("add-i"), 0, 28, 16}, []any{alSym("dc-civac"), 0}, []any{alSym("ret")}}),
					nil,
					"TC/unknown pointer",
				},
				[]any{
					"a64-pos-dc-cvac-sp-derived",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("add-i"), 0, 31, 0},
							[]any{alSym("dc-cvac"), 0},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("ret")},
						},
					),
					true,
					nil,
				},
				[]any{
					"a64-neg-dc-ivac-x29-frame",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("dc-ivac"), 29},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					nil,
					"frame pointer x29",
				},
				[]any{
					"a64-neg-dc-ivac-sp-derived",
					xavFsA64V2Dump([]any{[]any{alSym("add-i"), 0, 31, 0}, []any{alSym("dc-ivac"), 0}, []any{alSym("ret")}}),
					nil,
					"frame/stack/TC/unknown pointer",
				},
				[]any{
					"a64-neg-dc-ivac-unk",
					xavFsA64V2Dump([]any{[]any{alSym("add-r"), 0, 28, 1}, []any{alSym("dc-ivac"), 0}, []any{alSym("ret")}}),
					nil,
					"TC/unknown pointer",
				},
				[]any{
					"a64-neg-ic-ivau-unk",
					xavFsA64V2Dump([]any{[]any{alSym("add-r"), 0, 28, 1}, []any{alSym("ic-ivau"), 0}, []any{alSym("ret")}}),
					nil,
					"TC/unknown pointer",
				},
				[]any{
					"a64-neg-hvc-1",
					xavFsA64V2Dump([]any{[]any{alSym("hvc"), 1}, []any{alSym("ret")}}),
					nil,
					"only #0 allowed",
				},
				[]any{
					"a64-neg-smc-1",
					xavFsA64V2Dump([]any{[]any{alSym("smc"), 1}, []any{alSym("ret")}}),
					nil,
					"only #0 allowed",
				},
				[]any{
					"a64-neg-dead-hvc-1",
					xavFsA64V2Dump([]any{[]any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}, []any{alSym("hvc"), 1}}),
					nil,
					"only #0 allowed",
				},
				[]any{
					"a64-neg-tlbi-asid",
					xavFsA64V2Dump([]any{[]any{alSym("tlbi-aside1is"), 0}, []any{alSym("ret")}}),
					nil,
					"tlbi-aside1is",
				},
				[]any{
					"a64-neg-tlbi-va",
					xavFsA64V2Dump([]any{[]any{alSym("tlbi-vae1is"), 0}, []any{alSym("ret")}}),
					nil,
					"tlbi-vae1is",
				},
				[]any{
					"a64-neg-daifset",
					xavFsA64V2Dump([]any{[]any{alSym("msr-daifset"), 2}, []any{alSym("ret")}}),
					nil,
					"msr-daifset",
				},
				[]any{
					"a64-neg-daifclr",
					xavFsA64V2Dump([]any{[]any{alSym("msr-daifclr"), 2}, []any{alSym("ret")}}),
					nil,
					"msr-daifclr",
				},
				[]any{
					"a64-neg-dead-tlbi",
					xavFsA64V2Dump([]any{[]any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}, []any{alSym("tlbi-aside1is"), 0}}),
					nil,
					"tlbi-aside1is",
				},
				[]any{
					"a64-neg-svc",
					xavFsA64V2Dump([]any{[]any{alSym("svc"), 0}, []any{alSym("ret")}}),
					nil,
					"forbidden privileged/system instruction: svc",
				},
				[]any{
					"a64-neg-blr",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("blr"), 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					nil,
					"unvalidated indirect call blr",
				},
				[]any{
					"a64-neg-rt-io",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("bl"), "rt_b_read_file"},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					nil,
					"rt_b_read_file",
				},
				[]any{
					"a64-neg-rt-fd-open",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("bl"), "rt_b_fd_open"},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					nil,
					"rt_b_fd_open",
				},
				[]any{
					"a64-neg-rt-ffi",
					xavFsA64V2Dump(
						[]any{
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("bl"), "rt_b_ffi_call"},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					),
					nil,
					"rt_b_ffi_call",
				},
			},
			rtBp,
			"aarch64",
			true,
		)
	}
}

// Verify all hosted and freestanding `--target` aliases parse to the expected `(arch arch-explicit fs-target)` triple.
// local
func xavFsCheckTargetAliases(cases []any) *string {
	if (cases == nil) {
		return nil
	} else {
		c := alHead(cases)
		tr := nth(0, c)
		wa := nth(1, c)
		wfs := nth(2, c)
		argv := func() any { if alTruthy(wfs) { return []any{"--target", tr, "--strict-unpriv", "--allow-priv-isa"} }; return []any{"--target", tr, "--strict-unpriv"} }()
		pr := xavParseArgsLoop(argv, xavDefaultCfg())
		if (alHead(pr) == nil) {
			return alCat("fs-irv target parse failed for ", tr, ": ", alStr(alTail(pr)))
		} else if (!(alEqual(alGet(alTail(pr), "arch"), wa))) {
			return alCat("fs-irv wrong arch for ", tr)
		} else if (!(alTruthy(alGet(alTail(pr), "arch-explicit")))) {
			return alCat("fs-irv missing arch-explicit for ", tr)
		} else if (!(alEq((!(alGet(alTail(pr), "fs-target") == nil)), wfs))) {
			return alCat("fs-irv wrong fs-target for ", tr)
		} else if (!(alTruthy(alGet(alTail(pr), "strict-unpriv")))) {
			return alCat("fs-irv missing strict-unpriv for ", tr)
		} else if (!(alEq((!(alGet(alTail(pr), "allow-priv-isa") == nil)), wfs))) {
			return alCat("fs-irv wrong allow-priv-isa for ", tr)
		} else {
			return xavFsCheckTargetAliases(alTail(cases))
		}
	}
}

// Test CLI `--target` aliases and format-preserving `(isa, kind)` dump-root ISA binding (matching, cross-ISA, standalone AIR, auto-detect).
// local
func xavFsTestTargetAndRootBinding(rtA []any, rtB []any) *string {
	e0 := xavFsCheckTargetAliases(
		[]any{
			[]any{"x86-64-none", "x86-64", true},
			[]any{"x86_64-none", "x86-64", true},
			[]any{"x86_64-unknown-none", "x86-64", true},
			[]any{"x86-64-unknown-none", "x86-64", true},
			[]any{"x86_64-none-elf", "x86-64", true},
			[]any{"aarch64-none", "aarch64", true},
			[]any{"arm64-none", "aarch64", true},
			[]any{"aarch64-unknown-none", "aarch64", true},
			[]any{"aarch64-none-elf", "aarch64", true},
			[]any{"x86_64-linux", "x86-64", nil},
			[]any{"x86-64-linux", "x86-64", nil},
			[]any{"aarch64-linux", "aarch64", nil},
		},
	)
	badT := xavParseArgsLoop([]any{"--target", "riscv64-none"}, xavDefaultCfg())
	x64V1 := xavFsX64Dump([]any{[]any{4, 0, 7}, []any{21}})
	x64V2 := []any{
		alSym("xa-air-mir-dump-v2"),
		"fs-v2",
		nil,
		nil,
		[]any{
			[]any{
				"xfn_fsv2",
				0,
				0,
				true,
				[]any{[]any{0, "xfn_fsv2"}, []any{4, 0, 7}, []any{21}},
				nil,
				[]any{alSym("ev"), 1, alSym("sec")},
			},
		},
	}
	a64V2 := xavFsA64V2Dump([]any{[]any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}})
	a64V1 := []any{
		alSym("xa-air-a64-mir-dump"),
		"a64-alien-s",
		nil,
		nil,
		[]any{
			[]any{
				"leaf_v1",
				0,
				32,
				true,
				[]any{[]any{alSym("lbl"), "leaf_v1"}, []any{alSym("movz"), 0, 7, 0}, []any{alSym("ret")}},
			},
		},
	}
	airOk := []any{
		alSym("air-module"),
		alSym("m"),
		[]any{
			alSym("func"),
			alSym("f"),
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("block"), alSym("entry"), nil, []any{alSym("ret"), nil}},
		},
	}
	rtLeg := xavA64CspLegacyTbls(rtB)
	if (!(e0 == nil)) {
		return e0
	} else if alTruthy(alHead(badT)) {
		return "fs-irv invalid --target riscv64-none unexpectedly parsed"
	} else {
		return alOr(
			xavFsRunRows(
				[]any{
					[]any{"bind-fs-x64-v1", x64V1, true, nil},
					[]any{"bind-fs-x64-v2", x64V2, true, nil},
					[]any{"bind-fs-x64-rej-a64v2", a64V2, nil, "does not match"},
					[]any{"bind-fs-x64-rej-a64v1", a64V1, nil, "does not match"},
					[]any{"bind-fs-x64-rej-air", airOk, nil, "requires a MIR dump"},
				},
				rtB,
				"x86-64",
				true,
			),
			func() any {
				return alOr(
					xavFsRunRows(
						[]any{
							[]any{"bind-fs-a64-v2", a64V2, true, nil},
							[]any{"bind-fs-a64-v1-noleg", a64V1, nil, "requires --legacy-dump"},
							[]any{"bind-fs-a64-rej-x64v1", x64V1, nil, "does not match"},
							[]any{"bind-fs-a64-rej-x64v2", x64V2, nil, "does not match"},
							[]any{"bind-fs-a64-rej-air", airOk, nil, "requires a MIR dump"},
						},
						rtB,
						"aarch64",
						true,
					),
					func() any {
						return alOr(
							xavFsRunRows([]any{[]any{"bind-fs-a64-v1-leg", a64V1, true, nil}}, rtLeg, "aarch64", true),
							func() any {
								return alOr(
									xavFsRunRows(
										[]any{
											[]any{"bind-hosted-x64-v2", x64V2, true, nil},
											[]any{"bind-hosted-x64-air", airOk, true, nil},
											[]any{"bind-hosted-x64-rej-a64", a64V2, nil, "does not match"},
										},
										rtA,
										"x86-64",
										nil,
									),
									func() any {
										return alOr(
											xavFsRunRows(
												[]any{
													[]any{"bind-hosted-a64-v2", a64V2, true, nil},
													[]any{"bind-hosted-a64-rej-x64", x64V2, nil, "does not match"},
												},
												rtA,
												"aarch64",
												nil,
											),
											func() any {
												return xavFsRunRows(
													[]any{
														[]any{"bind-auto-x64-v1", x64V1, true, nil},
														[]any{"bind-auto-x64-v2", x64V2, true, nil},
														[]any{"bind-auto-a64-v2", a64V2, true, nil},
														[]any{"bind-auto-air", airOk, true, nil},
													},
													rtA,
													nil,
													nil,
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

// Test CLI flag guards: --target/--arch disagreement or freestanding override (L1), --allow-priv-isa / *-none --target
// requiring --strict-unpriv (L2/L-b), and duplicate --target / --arch rejection (L-c).
// local
func xavFsTestCliGuards() *string {
	c1 := xavParseArgsLoop(
		[]any{"--target", "x86-64-none", "--arch", "aarch64", "--strict-unpriv"},
		xavDefaultCfg(),
	)
	c2 := xavParseArgsLoop(
		[]any{"--arch", "aarch64", "--target", "x86-64-none", "--strict-unpriv"},
		xavDefaultCfg(),
	)
	c3 := xavParseArgsLoop(
		[]any{"--target", "x86-64-none", "--arch", "x86-64", "--strict-unpriv"},
		xavDefaultCfg(),
	)
	c4 := xavParseArgsLoop(
		[]any{"--arch", "x86-64", "--target", "x86-64-none", "--strict-unpriv"},
		xavDefaultCfg(),
	)
	c5 := xavParseArgsLoop([]any{"--target", "x86_64-linux", "--arch", "aarch64"}, xavDefaultCfg())
	c6 := xavParseArgsLoop([]any{"--target", "x86_64-linux", "--arch", "x86-64"}, xavDefaultCfg())
	c7 := xavParseArgsLoop([]any{"--allow-priv-isa"}, xavDefaultCfg())
	c8 := xavParseArgsLoop([]any{"--target", "aarch64-none", "--allow-priv-isa"}, xavDefaultCfg())
	c9 := xavParseArgsLoop(
		[]any{"--target", "aarch64-none", "--strict-unpriv", "--allow-priv-isa"},
		xavDefaultCfg(),
	)
	c10 := xavParseArgsLoop([]any{"--target", "x86-64-none"}, xavDefaultCfg())
	c11 := xavParseArgsLoop([]any{"--target", "aarch64-none"}, xavDefaultCfg())
	c12 := xavParseArgsLoop(
		[]any{"--target", "x86-64-none", "--target", "aarch64-none", "--strict-unpriv"},
		xavDefaultCfg(),
	)
	c13 := xavParseArgsLoop([]any{"--arch", "x86-64", "--arch", "aarch64"}, xavDefaultCfg())
	c14 := xavParseArgsLoop(
		[]any{"--target", "x86-64-linux", "--strict-unpriv", "--allow-priv-isa"},
		xavDefaultCfg(),
	)
	c15 := xavParseArgsLoop(
		[]any{"--target", "aarch64-linux", "--strict-unpriv", "--allow-priv-isa"},
		xavDefaultCfg(),
	)
	c16 := xavParseArgsLoop([]any{"--strict-unpriv", "--allow-priv-isa"}, xavDefaultCfg())
	c17 := xavParseArgsLoop([]any{"--jobs", "2305843009213693953"}, xavDefaultCfg())
	c18 := xavParseArgsLoop([]any{"--jobs", "99999999999999999999999"}, xavDefaultCfg())
	c19 := xavParseArgsLoop([]any{"--jobs", "8"}, xavDefaultCfg())
	if alTruthy(alHead(c1)) {
		return "fs-irv L1 failed: --target x86-64-none --arch aarch64 unexpectedly parsed"
	} else if alTruthy(alHead(c2)) {
		return "fs-irv L1 failed: --arch aarch64 --target x86-64-none unexpectedly parsed"
	} else if alTruthy(alHead(c3)) {
		return "fs-irv L1 failed: --target x86-64-none --arch x86-64 unexpectedly parsed"
	} else if alTruthy(alHead(c4)) {
		return "fs-irv L1 failed: --arch x86-64 --target x86-64-none unexpectedly parsed"
	} else if alTruthy(alHead(c5)) {
		return "fs-irv L1 failed: --target x86_64-linux --arch aarch64 unexpectedly parsed"
	} else if ((alHead(c6) == nil) ||
		(!(alEqual(alGet(alTail(c6), "arch"), "x86-64"))) ||
		alTruthy(alGet(alTail(c6), "fs-target"))) {
		return "fs-irv L1 failed: agreeing hosted --target/--arch rejected"
	} else if alTruthy(alHead(c7)) {
		return "fs-irv L2 failed: bare --allow-priv-isa unexpectedly parsed"
	} else if alTruthy(alHead(c8)) {
		return "fs-irv L2 failed: --allow-priv-isa without --strict-unpriv unexpectedly parsed"
	} else if (alHead(c9) == nil) {
		return "fs-irv L2 failed: --strict-unpriv --allow-priv-isa rejected"
	} else if alTruthy(alHead(c10)) {
		return "fs-irv L-b failed: --target x86-64-none without --strict-unpriv unexpectedly parsed"
	} else if alTruthy(alHead(c11)) {
		return "fs-irv L-b failed: --target aarch64-none without --strict-unpriv unexpectedly parsed"
	} else if alTruthy(alHead(c12)) {
		return "fs-irv L-c failed: duplicate --target unexpectedly parsed"
	} else if alTruthy(alHead(c13)) {
		return "fs-irv L-c failed: duplicate --arch unexpectedly parsed"
	} else if alTruthy(alHead(c14)) {
		return "fs-irv L4 failed: hosted --target x86-64-linux --strict-unpriv --allow-priv-isa unexpectedly parsed"
	} else if alTruthy(alHead(c15)) {
		return "fs-irv L4 failed: hosted --target aarch64-linux --strict-unpriv --allow-priv-isa unexpectedly parsed"
	} else if alTruthy(alHead(c16)) {
		return "fs-irv L4 failed: --strict-unpriv --allow-priv-isa without *-none --target unexpectedly parsed"
	} else if alTruthy(alHead(c17)) {
		return "cli-jobs failed: 61-bit wraparound --jobs 2305843009213693953 unexpectedly parsed"
	} else if alTruthy(alHead(c18)) {
		return "cli-jobs failed: huge --jobs unexpectedly parsed"
	} else if ((alHead(c19) == nil) || (!(alGet(alTail(c19), "jobs") == 8))) {
		return "cli-jobs failed: valid --jobs 8 rejected"
	} else {
		return nil
	}
}

// Run all Wave-2a freestanding target, dump-root ISA binding, and `--strict-unpriv --allow-priv-isa` regression tests.
func xavRunFsIrvTests(rtA []any, rtB []any) *string {
	rtBp := xavRtWithAllowPrivIsa(rtB)
	return alOr(
		xavFsTestX64PrivIsa(rtB, rtBp),
		func() any {
			return alOr(
				xavFsTestA64PrivIsa(rtB, rtBp),
				func() any {
					return alOr(xavFsTestTargetAndRootBinding(rtA, rtB), func() any { return xavFsTestCliGuards() })
				},
			)
		},
	)
}

// Run the complete AArch64 MIR verifier self-test suite (positives + negatives + CT SIMD taint + real compiled dumps).
// Returns a result vector `#(ok-p n-neg n-pos logs err-or-summary)` for the parallel self-test pool.
// !caps: (!fs !exec !try)
func xavRunA64Selftest(comp string, td string, rtA []any, verbose any) []any {
	rtB := xavMakeRtTablesOpts(true)
	negs := xavA64AcrNeg(
		xavPolAcrInternal(),
		append(
			xavA64NegPrivCases(),
			append(
				xavA64NegFrameCases(),
				append(
					xavA64NegPolicyCases(),
					append(
						xavA64NegHardeningCases(),
						append(
							xavA64NegRound2Cases(),
							append(
								xavA64NegB4CasesA(),
								append(
									xavA64NegB4CasesB(),
									append(
										xavA64NegW6A7CasesA(),
										append(
											xavA64NegW6A7CasesB(),
											append(
												xavA64NegW6A6Cases(),
												append(
													xavA64NegW6BCases(),
													append(
														xavA64NegW6CatchCases(),
														append(
															xavA64NegW6ReviewCases(),
															append(
																xavA64NegVecCases(),
																append(
																	xavA64NegW7FuelCases(),
																	append(
																		xavA64NegW7EnvCases(),
																		append(
																			xavA64NegW8Cases(),
																			append(
																				xavA64NegW8r2Cases(),
																				append(
																					xavA64NegW87Cases(),
																					append(
																						xavA64NegR85bCases(),
																						append(
																							xavA64NegW93EntryCases(),
																							append(
																								xavA64NegW93AllocCases(),
																								append(
																									xavA64IsrX9NegCases(),
																									append(
																										xavA64NegFrameLinkCases(),
																										append(
																											xavA64NegTcLinkCases(),
																											append(
																												xavA64NegR141cCases(),
																												append(
																													xavA64NegVscrCases(),
																													append(
																														xavA64NegR159Cases(),
																														append(
																															xavA64NegR159CasesB(),
																															append(
																																xavA64NegR159bCases(),
																																append(
																																	xavA64NegR159bCasesB(),
																																	append(
																																		xavA64NegR159cCases(),
																																		append(
																																			xavA64NegR159cCasesB(),
																																			append(
																																				xavA64NegR181bCases(),
																																				append(
																																					xavA64W2D4aNegCases(),
																																					append(
																																						xavA64NegR191StagedCases(),
																																						append(
																																							xavA64NegR191UnwrittenCases(),
																																							append(
																																								xavA64NegR191bCdCases(),
																																								append(
																																									xavA64NegR191cCasesA(),
																																									append(
																																										xavA64NegR191cCasesB(),
																																										append(
																																											xavA64NegR191dCasesA(),
																																											append(
																																												xavA64NegR191dCasesB(),
																																												append(
																																													xavA64NegR191eCasesA(),
																																													append(
																																														xavA64NegR191eCasesB(),
																																														append(
																																															xavA64NegR191fCasesA(),
																																															append(
																																																xavA64NegR191fCasesB(),
																																																append(
																																																	xavA64NegR191gCasesA(),
																																																	append(
																																																		xavA64NegR191gCasesB(),
																																																		append(
																																																			xavA64NegR191hCasesA(),
																																																			append(
																																																				xavA64NegR191hCasesB(),
																																																				append(
																																																					xavA64NegR191hCasesC(),
																																																					append(
																																																						xavA64NegR191iCases(),
																																																						append(xavA64NegM8InterprocCases(), append(xavA64NegR1074Cases(), xavA64NegCspCases())),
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
							),
						),
					),
				),
			),
		),
	)
	poss := xavA64AcrPos(
		xavPolAcrPublic(),
		append(
			xavA64PosCases(),
			append(
				xavA64B4PosCases(),
				append(
					xavA64W6PosCases(),
					append(
						xavA64W7FuelPosCases(),
						append(
							xavA64W8PosCases(),
							append(
								xavA64W87PosCases(),
								append(
									xavA64W93PosCases(),
									append(
										xavA64IsrX9PosCases(),
										append(
											xavA64FrameLinkPosCases(),
											append(
												xavA64TcLinkPosCases(),
												append(
													xavA64R141cPosCases(),
													append(
														xavA64R159PosCases(),
														append(
															xavA64R159bPosCases(),
															append(
																xavA64R159cPosCases(),
																append(
																	xavA64R181bPosCases(),
																	append(
																		xavA64W2D4aPosCases(),
																		append(
																			xavA64R191PosCases(),
																			append(
																				xavA64R191dPosCases(),
																				append(
																					xavA64R191ePosCases(),
																					append(
																						xavA64R191fPosCases(),
																						append(
																							xavA64R191gPosCases(),
																							append(xavA64R191hPosCases(), append(xavA64PosR1074Cases(), xavA64CspPosCases())),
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
	)
	okp, np, errp := xavA64RunPosLoop(poss, xavA64CspLegacyTbls(rtA), xavA64CspLegacyTbls(rtB), 0)
	if (okp == nil) {
		return []any{nil, 0, np, nil, errp}
	} else {
		okn, nn, errn := xavA64RunNegLoop(negs, xavA64CspLegacyTbls(rtA), xavA64CspLegacyTbls(rtB), 0)
		if (okn == nil) {
			return []any{nil, nn, np, nil, errn}
		} else {
			fse := xavRunFsIrvTests(rtA, rtB)
			if (!(fse == nil)) {
				return []any{nil, nn, np, nil, fse}
			} else {
				rc := xavA64CspRunReal(comp, td, rtA)
				if stringp(rc) {
					return []any{nil, nn, np, nil, rc}
				} else {
					okct, nct, errct := xavA64RunCtSimdLoop(xavA64CtSimdCases(), rtA, 0)
					if (okct == nil) {
						return []any{nil, nn, np, nil, errct}
					} else {
						okr, rf, ri, logs, errr := xavA64RunRealDumps(comp, td, rtA, rtB, verbose)
						if (okr == nil) {
							return []any{nil, nn, np, logs, errr}
						} else {
							return []any{
								true,
								alWrap((alWrap((nn + nct)) + rc)),
								np,
								logs,
								alCat("a64_fns=", alStr(rf), " a64_insts=", alStr(ri)),
							}
						}
					}
				}
			}
		}
	}
}

