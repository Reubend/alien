// [Alien pure view (go) | 30 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Build a 5-element AArch64 MIR dump fixture (no jump-table metadata).
// local
func xavA64Dump(fname string, insts []any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump"),
		"a64-test",
		nil,
		nil,
		[]any{[]any{fname, 0, 32, true, insts}},
	}
}

// Build a two-function AArch64 MIR dump fixture (a verified sibling entry `xfn_w6sib` for tail-guard / closure targets).
// local
func xavA64Dump2(fname string, insts []any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump"),
		"a64-test",
		nil,
		nil,
		[]any{
			[]any{fname, 0, 32, true, insts},
			[]any{"xfn_w6sib", 0, 32, true, []any{[]any{alSym("lbl"), "xfn_w6sib"}, []any{alSym("ret")}}},
		},
	}
}

// Build a 6-element AArch64 MIR dump fixture with explicit ordered jump-table metadata.
// local
func xavA64JtblDump(fname string, insts []any, jtbls []any) []any {
	return []any{
		alSym("xa-air-a64-mir-dump"),
		"a64-test",
		nil,
		nil,
		[]any{[]any{fname, 0, 32, true, insts, jtbls}},
	}
}

// Drive the shared ACR policy through the AArch64 verifier's direct call path.
// local
func xavA64AcrCall(tgt string) []any {
	return xavA64Dump(
		"xfn_a64_acr_policy",
		append(
			[]any{
				[]any{alSym("lbl"), "xfn_a64_acr_policy"},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
			},
			alCons([]any{alSym("bl"), tgt}, []any{
				[]any{alSym("mov-rr"), 31, 29},
				[]any{alSym("ldp-post"), 29, 30, 31, 2},
				[]any{alSym("ret")},
			}),
		),
	)
}

// Check AArch64 label admission only. The shared policy test asserts the arity table separately.
// local
func xavA64AcrPos(specs []struct{ Head string; Tail int64 }, acc []any) []any {
	if (specs == nil) {
		return acc
	} else {
		tgt := alHead(alHead(specs))
		return xavA64AcrPos(
			alTail(specs),
			alCons([]any{alCat("a64-acr-public-", tgt), nil, xavA64AcrCall(tgt)}, acc),
		)
	}
}

// Check that AArch64 cannot call the same internal labels rejected on x86-64.
// local
func xavA64AcrNeg(targets []string, acc []any) []any {
	if (targets == nil) {
		return acc
	} else {
		tgt := alHead(targets)
		return xavA64AcrNeg(
			alTail(targets),
			alCons([]any{
				alCat("a64-acr-internal-", tgt),
				nil,
				xavA64AcrCall(tgt),
				alCat("non-user-callable runtime routine: ", tgt),
			}, acc),
		)
	}
}

// Positive AArch64 MIR fixtures `(name strict-also-p dump)`.
// local
func xavA64PosCases() []any {
	return []any{
		[]any{
			"a64-pos-frameless-leaf",
			true,
			xavA64Dump(
				"xfn_a64p1",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p1"},
					[]any{alSym("add-i"), 0, 0, 8},
					[]any{alSym("dmb-ish")},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-framed-cs-call",
			true,
			xavA64Dump(
				"xfn_a64p2",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stur-x"), 16, 29, -8},
					[]any{alSym("stp-off"), 20, 19, 29, -3},
					[]any{alSym("mov-rr"), 19, 0},
					[]any{alSym("mov-rr"), 20, 1},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldp-off"), 20, 19, 29, -3},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-jtbl-cmp-cs",
			true,
			xavA64JtblDump(
				"xfn_a64p3",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p3"},
					[]any{alSym("cmp-i"), 0, 2},
					[]any{alSym("bcond"), "cs", "xjtd_p3"},
					[]any{alSym("adr-lbl"), 16, "xjtbl_p3"},
					[]any{alSym("ldr-rx"), 16, 16, 0, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_p3"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_p3"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_p3", "xjta_p3", "xjtd_p3"}},
			),
		},
		[]any{
			"a64-pos-jtbl-and-bm",
			true,
			xavA64JtblDump(
				"xfn_a64p4",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p4"},
					[]any{alSym("and-bm"), 1, 0, 0, 1},
					[]any{alSym("adr-lbl"), 16, "xjtbl_p4"},
					[]any{alSym("ldr-rx"), 16, 16, 1, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_p4"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_p4"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_p4", "xjta_p4", "xjtd_p4", "xjtd_p4", "xjtd_p4"}},
			),
		},
		[]any{
			"a64-pos-heap-bump-alloc",
			true,
			xavA64Dump(
				"xfn_a64p5",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p5"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("add-i"), 16, 27, 24},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Lslow"},
					[]any{alSym("mov-rr"), 0, 27},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("b"), ".Ldone"},
					[]any{alSym("lbl"), ".Lslow"},
					[]any{alSym("movz"), 0, 24, 0},
					[]any{alSym("bl"), "rt_alloc"},
					[]any{alSym("lbl"), ".Ldone"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-verified-clo-blr",
			true,
			xavA64Dump(
				"xfn_a64p6",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p6"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lslow"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 9, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("b"), ".Ldone"},
					[]any{alSym("lbl"), ".Lslow"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("lbl"), ".Ldone"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-strict-pure-clo",
			true,
			xavA64Dump(
				"xfn_a64p7",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p7"},
					[]any{alSym("adr-lbl-add"), 0, "rt_clo_car", 4},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-tierA-ffi",
			nil,
			xavA64Dump(
				"xfn_a64p8",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p8"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), "rt_ffi_read_u8"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-strict-u64-helpers",
			true,
			xavA64Dump(
				"xfn_a64p9",
				[]any{
					[]any{alSym("lbl"), "xfn_a64p9"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), "rt_w1d_val_to_low_u64"},
					[]any{alSym("bl"), "rt_w1d_u64_to_val"},
					[]any{alSym("adr-lbl-add"), 0, "rt_clo_u64_add", 4},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
	}
}

// Negative AArch64 MIR fixtures group 1: privileged/system ops, standalone brk, x18, and unvalidated br/blr.
// local
func xavA64NegPrivCases() []any {
	return []any{
		[]any{
			"a64-neg-priv-svc",
			nil,
			xavA64Dump(
				"xfn_a64n1",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n1"},
					[]any{alSym("movz"), 8, 93, 0},
					[]any{alSym("svc"), 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden privileged/system instruction: svc",
		},
		[]any{
			"a64-neg-priv-hvc",
			true,
			xavA64Dump(
				"xfn_a64n2",
				[]any{[]any{alSym("lbl"), "xfn_a64n2"}, []any{alSym("hvc"), 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction under --strict-unpriv: hvc",
		},
		[]any{
			"a64-neg-priv-smc",
			true,
			xavA64Dump(
				"xfn_a64n3",
				[]any{[]any{alSym("lbl"), "xfn_a64n3"}, []any{alSym("smc"), 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction under --strict-unpriv: smc",
		},
		[]any{
			"a64-neg-priv-msr-tpidr",
			nil,
			xavA64Dump(
				"xfn_a64n4",
				[]any{[]any{alSym("lbl"), "xfn_a64n4"}, []any{alSym("msr-tpidr"), 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: msr-tpidr",
		},
		[]any{
			"a64-neg-priv-mrs-tpidr",
			nil,
			xavA64Dump(
				"xfn_a64n5",
				[]any{[]any{alSym("lbl"), "xfn_a64n5"}, []any{alSym("mrs-tpidr"), 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: mrs-tpidr",
		},
		[]any{
			"a64-neg-priv-dc-cvau",
			nil,
			xavA64Dump(
				"xfn_a64n6",
				[]any{[]any{alSym("lbl"), "xfn_a64n6"}, []any{alSym("dc-cvau"), 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: dc-cvau",
		},
		[]any{
			"a64-neg-standalone-brk",
			nil,
			xavA64Dump(
				"xfn_a64n7",
				[]any{[]any{alSym("lbl"), "xfn_a64n7"}, []any{alSym("brk"), 0}, []any{alSym("ret")}},
			),
			"forbidden standalone brk",
		},
		[]any{
			"a64-neg-write-x18",
			nil,
			xavA64Dump(
				"xfn_a64n8",
				[]any{[]any{alSym("lbl"), "xfn_a64n8"}, []any{alSym("movz"), 18, 1, 0}, []any{alSym("ret")}},
			),
			"forbidden write to platform register x18",
		},
		[]any{
			"a64-neg-unvalidated-br",
			nil,
			xavA64Dump("xfn_a64n9", []any{[]any{alSym("lbl"), "xfn_a64n9"}, []any{alSym("br"), 0}}),
			"unvalidated indirect branch br x0",
		},
		[]any{
			"a64-neg-unvalidated-blr",
			nil,
			xavA64Dump(
				"xfn_a64n10",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n10"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("blr"), 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unvalidated indirect call blr x0",
		},
		[]any{
			"a64-neg-d4a-mrs-disallowed-sysreg",
			nil,
			xavA64Dump(
				"xfn_a64n11",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n11"},
					[]any{alSym("mrs-sysreg"), 0, 16512},
					[]any{alSym("ret")},
				},
			),
			"disallowed mrs-sysreg encoding: 16512",
		},
		[]any{
			"a64-neg-d4a-msr-readonly-sysreg",
			nil,
			xavA64Dump(
				"xfn_a64n12",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n12"},
					[]any{alSym("msr-sysreg"), 0, 22816},
					[]any{alSym("ret")},
				},
			),
			"disallowed msr-sysreg encoding: 22816",
		},
		[]any{
			"a64-neg-d4a-msr-from-x28",
			nil,
			xavA64Dump(
				"xfn_a64n13",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n13"},
					[]any{alSym("msr-sysreg"), 28, 24345},
					[]any{alSym("ret")},
				},
			),
			"forbidden msr-sysreg from x28",
		},
	}
}

// Negative AArch64 MIR fixtures group 2: stack alignment, frame pairing, below-SP writes, x29/x30 & callee-saved.
// local
func xavA64NegFrameCases() []any {
	return []any{
		[]any{
			"a64-neg-unaligned-sp",
			nil,
			xavA64Dump(
				"xfn_a64n11",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n11"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 8},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unaligned stack pointer sp",
		},
		[]any{
			"a64-neg-write-below-sp",
			nil,
			xavA64Dump(
				"xfn_a64n12",
				[]any{[]any{alSym("lbl"), "xfn_a64n12"}, []any{alSym("stur-x"), 0, 31, -8}, []any{alSym("ret")}},
			),
			"write below stack pointer sp",
		},
		[]any{
			"a64-neg-x29-clobber-saved-lr",
			nil,
			xavA64Dump(
				"xfn_a64n13",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n13"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-x"), 0, 29, 8},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"overwrites saved x29/x30",
		},
		[]any{
			"a64-neg-x29-below-sp",
			nil,
			xavA64Dump(
				"xfn_a64n14",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n14"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-x"), 0, 29, -32},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"write below stack pointer sp",
		},
		[]any{
			"a64-neg-corrupt-x29",
			nil,
			xavA64Dump(
				"xfn_a64n15",
				[]any{[]any{alSym("lbl"), "xfn_a64n15"}, []any{alSym("movz"), 29, 0, 0}, []any{alSym("ret")}},
			),
			"corrupted frame pointer x29",
		},
		[]any{
			"a64-neg-corrupt-x30",
			nil,
			xavA64Dump(
				"xfn_a64n16",
				[]any{[]any{alSym("lbl"), "xfn_a64n16"}, []any{alSym("movz"), 30, 0, 0}, []any{alSym("ret")}},
			),
			"corrupted link register x30",
		},
		[]any{
			"a64-neg-unbalanced-ret",
			nil,
			xavA64Dump(
				"xfn_a64n17",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n17"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ret")},
				},
			),
			"unbalanced x29/x30 frame",
		},
		[]any{
			"a64-neg-call-unsaved-x30",
			nil,
			xavA64Dump(
				"xfn_a64n18",
				[]any{[]any{alSym("lbl"), "xfn_a64n18"}, []any{alSym("bl"), "rt_b_cons"}, []any{alSym("ret")}},
			),
			"clobbers unsaved link register x30",
		},
		[]any{
			"a64-neg-unrestored-x19",
			nil,
			xavA64Dump(
				"xfn_a64n19",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n19"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("movz"), 19, 42, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register",
		},
	}
}

// Negative AArch64 MIR fixtures group 3: heap/TC integrity (x26/x27/x28), Tier A/B call policy, and branches/jtbls.
// local
func xavA64NegPolicyCases() []any {
	return []any{
		[]any{
			"a64-neg-clobber-x28",
			nil,
			xavA64Dump(
				"xfn_a64n20",
				[]any{[]any{alSym("lbl"), "xfn_a64n20"}, []any{alSym("movz"), 28, 0, 0}, []any{alSym("ret")}},
			),
			"forbidden modification of TC register x28",
		},
		[]any{
			"a64-neg-private-tc-store",
			nil,
			xavA64Dump(
				"xfn_a64n21",
				[]any{[]any{alSym("lbl"), "xfn_a64n21"}, []any{alSym("str-x"), 0, 28, 504}, []any{alSym("ret")}},
			),
			"forbidden write to private TC slot [x28 + 504]",
		},
		[]any{
			"a64-neg-clobber-x26",
			nil,
			xavA64Dump(
				"xfn_a64n22",
				[]any{[]any{alSym("lbl"), "xfn_a64n22"}, []any{alSym("movz"), 26, 0, 0}, []any{alSym("ret")}},
			),
			"forbidden modification of heap-limit register x26",
		},
		[]any{
			"a64-neg-corrupt-x27",
			nil,
			xavA64Dump(
				"xfn_a64n23",
				[]any{[]any{alSym("lbl"), "xfn_a64n23"}, []any{alSym("movz"), 27, 0, 0}, []any{alSym("ret")}},
			),
			"corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-unaligned-x27",
			nil,
			xavA64Dump(
				"xfn_a64n24",
				[]any{[]any{alSym("lbl"), "xfn_a64n24"}, []any{alSym("add-i"), 27, 27, 3}, []any{alSym("ret")}},
			),
			"unaligned or non-positive heap pointer bump on x27",
		},
		[]any{
			"a64-neg-unguarded-x27-mov",
			nil,
			xavA64Dump(
				"xfn_a64n25",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n25"},
					[]any{alSym("add-i"), 16, 27, 24},
					[]any{alSym("mov-rr"), 27, 16},
					[]any{alSym("ret")},
				},
			),
			"corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-call-rt-pal",
			nil,
			xavA64Dump(
				"xfn_a64n26",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n26"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), "rt_pal_mprotect"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"non-user-callable runtime routine: rt_pal_mprotect",
		},
		[]any{
			"a64-neg-call-rt-gc-run",
			nil,
			xavA64Dump(
				"xfn_a64n27",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n27"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), "rt_gc_run"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"non-user-callable runtime routine: rt_gc_run",
		},
		[]any{
			"a64-neg-strict-write-file",
			true,
			xavA64Dump(
				"xfn_a64n28",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n28"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), "rt_b_write_file"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file",
		},
		[]any{
			"a64-neg-strict-ffi",
			true,
			xavA64Dump(
				"xfn_a64n29",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n29"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), "rt_ffi_read_u8"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8",
		},
		[]any{
			"a64-neg-strict-clo-write",
			true,
			xavA64Dump(
				"xfn_a64n30",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n30"},
					[]any{alSym("adr-lbl-add"), 0, "rt_clo_write_file", 4},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-lbl of effectful builtin closure under --strict-unpriv: rt_clo_write_file",
		},
		[]any{
			"a64-neg-strict-cross-unit",
			true,
			xavA64Dump(
				"xfn_a64n31",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n31"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), "xfn_external_unverified"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden cross-unit call/jump under --strict-unpriv: xfn_external_unverified",
		},
		[]any{
			"a64-neg-undef-local-br",
			nil,
			xavA64Dump(
				"xfn_a64n32",
				[]any{[]any{alSym("lbl"), "xfn_a64n32"}, []any{alSym("b"), ".Lmissing_target"}},
			),
			"branch to undefined local label: .Lmissing_target",
		},
		[]any{
			"a64-neg-jtbl-oob",
			nil,
			xavA64JtblDump(
				"xfn_a64n33",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n33"},
					[]any{alSym("cmp-i"), 0, 3},
					[]any{alSym("bcond"), "cs", "xjtd_n33"},
					[]any{alSym("adr-lbl"), 16, "xjtbl_n33"},
					[]any{alSym("ldr-rx"), 16, 16, 0, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_n33"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_n33"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_n33", "xjta_n33", "xjtd_n33"}},
			),
			"exceeds table span 2",
		},
		[]any{
			"a64-neg-jtbl-signed-ge",
			nil,
			xavA64JtblDump(
				"xfn_a64n34",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n34"},
					[]any{alSym("cmp-i"), 0, 2},
					[]any{alSym("bcond"), "ge", "xjtd_n34"},
					[]any{alSym("adr-lbl"), 16, "xjtbl_n34"},
					[]any{alSym("ldr-rx"), 16, 16, 0, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_n34"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_n34"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_n34", "xjta_n34", "xjtd_n34"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"a64-neg-jtbl-nometa",
			nil,
			xavA64Dump(
				"xfn_a64n35",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n35"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("adr-lbl"), 16, "xjtbl_n35"},
					[]any{alSym("ldr-rx"), 16, 16, 0, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_n35"},
					[]any{alSym("ret")},
				},
			),
			"missing jump-table metadata for xjtbl_n35",
		},
		[]any{
			"a64-neg-fp-copy-clobber-lr",
			nil,
			xavA64Dump(
				"xfn_a64n36",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n36"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("add-i"), 17, 29, 8},
					[]any{alSym("str-x"), 0, 17, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"overwrites saved x29/x30",
		},
		[]any{
			"a64-neg-fp-copy-below-sp",
			nil,
			xavA64Dump(
				"xfn_a64n37",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n37"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("sub-i"), 17, 29, 512},
					[]any{alSym("str-x"), 0, 17, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"write below stack pointer sp",
		},
		[]any{
			"a64-neg-tc-copy-private-store",
			nil,
			xavA64Dump(
				"xfn_a64n38",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n38"},
					[]any{alSym("add-i"), 17, 28, 504},
					[]any{alSym("str-x"), 0, 17, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to private TC slot [x28 + 504]",
		},
		[]any{
			"a64-neg-adr-str-rt-global",
			nil,
			xavA64Dump(
				"xfn_a64n39",
				[]any{
					[]any{alSym("lbl"), "xfn_a64n39"},
					[]any{alSym("adr-str-x"), 0, 17, "rt_sa_main_tc"},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-str-x to non-global/counter label: rt_sa_main_tc",
		},
	}
}

// Negative AArch64 MIR fixtures group 4: adversarial red-team hardening (C1-C4, H1-H3, M1-M4).
// local
func xavA64NegHardeningCases() []any {
	return []any{
		[]any{
			"a64-neg-c1-stp-pre-x28",
			nil,
			xavA64Dump(
				"xfn_a64c1a",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c1a"},
					[]any{alSym("stp-pre"), 0, 1, 28, 8},
					[]any{alSym("ret")},
				},
			),
			"forbidden stp-pre writeback on non-sp base x28",
		},
		[]any{
			"a64-neg-c1-ldp-post-x28",
			nil,
			xavA64Dump(
				"xfn_a64c1b",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c1b"},
					[]any{alSym("ldp-post"), 0, 1, 28, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden ldp-post writeback on non-sp base x28",
		},
		[]any{
			"a64-neg-c2-launder-orr-x28",
			nil,
			xavA64Dump(
				"xfn_a64c2a",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c2a"},
					[]any{alSym("orr-r"), 0, 31, 28},
					[]any{alSym("str-x"), 1, 0, 504},
					[]any{alSym("ret")},
				},
			),
			"store through unknown-offset frame/TC pointer x0",
		},
		[]any{
			"a64-neg-c2-launder-add-lsl-x28",
			nil,
			xavA64Dump(
				"xfn_a64c2b",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c2b"},
					[]any{alSym("movz"), 1, 0, 0},
					[]any{alSym("add-r-lsl"), 0, 28, 1, 0},
					[]any{alSym("str-x"), 1, 0, 504},
					[]any{alSym("ret")},
				},
			),
			"store through unknown-offset frame/TC pointer x0",
		},
		[]any{
			"a64-neg-c2-launder-csel-x29",
			nil,
			xavA64Dump(
				"xfn_a64c2c",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c2c"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("csel"), 0, 29, 1, "eq"},
					[]any{alSym("str-x"), 2, 0, 8},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"store through unknown-offset frame/TC pointer x0",
		},
		[]any{
			"a64-neg-c2-launder-fmov-x28",
			nil,
			xavA64Dump(
				"xfn_a64c2d",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c2d"},
					[]any{alSym("fmov-dx"), 0, 28},
					[]any{alSym("fmov-xd"), 1, 0},
					[]any{alSym("str-x"), 2, 1, 504},
					[]any{alSym("ret")},
				},
			),
			"forbidden move of TC/frame/stack pointer into FP/SIMD",
		},
		[]any{
			"a64-neg-c2-escape-x28-mem",
			nil,
			xavA64Dump(
				"xfn_a64c2e",
				[]any{[]any{alSym("lbl"), "xfn_a64c2e"}, []any{alSym("str-x"), 28, 0, 0}, []any{alSym("ret")}},
			),
			"forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-c2-tc-base-reload",
			nil,
			xavA64Dump(
				"xfn_a64c2f",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c2f"},
					[]any{alSym("ldr-x"), 0, 28, 0},
					[]any{alSym("str-x"), 1, 0, 504},
					[]any{alSym("ret")},
				},
			),
			"store through unknown-offset frame/TC pointer x0",
		},
		[]any{
			"a64-neg-c3-unframed-sp-alias",
			nil,
			xavA64Dump(
				"xfn_a64c3",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c3"},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("stur-x"), 1, 0, -16},
					[]any{alSym("ret")},
				},
			),
			"write below stack pointer sp",
		},
		[]any{
			"a64-neg-c4-onesided-ptr-merge",
			nil,
			xavA64Dump(
				"xfn_a64c4",
				[]any{
					[]any{alSym("lbl"), "xfn_a64c4"},
					[]any{alSym("cbz"), 1, ".Lc4_b"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("b"), ".Lc4_m"},
					[]any{alSym("lbl"), ".Lc4_b"},
					[]any{alSym("mov-rr"), 0, 28},
					[]any{alSym("lbl"), ".Lc4_m"},
					[]any{alSym("str-x"), 2, 0, 504},
					[]any{alSym("ret")},
				},
			),
			"store through unknown-offset frame/TC pointer x0",
		},
		[]any{
			"a64-neg-h1-sp-clobber-saved-fp",
			nil,
			xavA64Dump(
				"xfn_a64h1a",
				[]any{
					[]any{alSym("lbl"), "xfn_a64h1a"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("str-x"), 0, 31, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"overwrites saved x29/x30 or caller frame",
		},
		[]any{
			"a64-neg-h1-sp-clobber-cs-save",
			nil,
			xavA64Dump(
				"xfn_a64h1b",
				[]any{
					[]any{alSym("lbl"), "xfn_a64h1b"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-x"), 19, 29, -16},
					[]any{alSym("movz"), 19, 99, 0},
					[]any{alSym("str-x"), 0, 31, 0},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register",
		},
		[]any{
			"a64-neg-h2-unk-x2-store",
			nil,
			xavA64Dump(
				"xfn_a64h2",
				[]any{
					[]any{alSym("lbl"), "xfn_a64h2"},
					[]any{alSym("orr-r"), 2, 31, 28},
					[]any{alSym("str-x"), 0, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"store through unknown-offset frame/TC pointer x2",
		},
		[]any{
			"a64-neg-h3-flag-sp-escape",
			nil,
			xavA64Dump(
				"xfn_a64h3a",
				[]any{
					[]any{alSym("lbl"), "xfn_a64h3a"},
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("cbz"), 9, ".Lh3a"},
					[]any{alSym("ldr-x"), 29, 9, 8},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lh3a"},
					[]any{alSym("ret")},
				},
			),
			"corrupted frame pointer x29",
		},
		[]any{
			"a64-neg-h3-fake-unwind-tail",
			nil,
			xavA64Dump(
				"xfn_a64h3b",
				[]any{
					[]any{alSym("lbl"), "xfn_a64h3b"},
					[]any{alSym("ldr-x"), 29, 9, 8},
					[]any{alSym("ldr-x"), 16, 9, 16},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ldr-x"), 16, 9, 24},
					[]any{alSym("br"), 16},
				},
			),
			"catch unwind tail without verified non-null catch-top in x9",
		},
		[]any{
			"a64-neg-m1-unchecked-x27-bump",
			nil,
			xavA64Dump(
				"xfn_a64m1",
				[]any{[]any{alSym("lbl"), "xfn_a64m1"}, []any{alSym("add-i"), 27, 27, 16}, []any{alSym("ret")}},
			),
			"unchecked heap pointer bump on x27 without x26 limit proof",
		},
		[]any{
			"a64-neg-m3-paciasp",
			nil,
			xavA64Dump(
				"xfn_a64m3a",
				[]any{[]any{alSym("lbl"), "xfn_a64m3a"}, []any{alSym("paciasp")}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: paciasp",
		},
		[]any{
			"a64-neg-m3-autiasp",
			nil,
			xavA64Dump(
				"xfn_a64m3b",
				[]any{[]any{alSym("lbl"), "xfn_a64m3b"}, []any{alSym("autiasp")}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: autiasp",
		},
		[]any{
			"a64-neg-m3-bti",
			nil,
			xavA64Dump(
				"xfn_a64m3c",
				[]any{[]any{alSym("lbl"), "xfn_a64m3c"}, []any{alSym("bti")}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: bti",
		},
		[]any{
			"a64-neg-m3-retaa",
			nil,
			xavA64Dump("xfn_a64m3d", []any{[]any{alSym("lbl"), "xfn_a64m3d"}, []any{alSym("retaa")}}),
			"forbidden privileged/system instruction: retaa",
		},
		[]any{
			"a64-neg-m3-braa",
			nil,
			xavA64Dump("xfn_a64m3e", []any{[]any{alSym("lbl"), "xfn_a64m3e"}, []any{alSym("braa"), 0, 1}}),
			"forbidden privileged/system instruction: braa",
		},
		[]any{
			"a64-neg-m3-dc-zva",
			nil,
			xavA64Dump(
				"xfn_a64m3f",
				[]any{[]any{alSym("lbl"), "xfn_a64m3f"}, []any{alSym("dc-zva"), 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: dc-zva",
		},
		[]any{
			"a64-neg-m3-dc-civac",
			true,
			xavA64Dump(
				"xfn_a64m3g",
				[]any{[]any{alSym("lbl"), "xfn_a64m3g"}, []any{alSym("dc-civac"), 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction under --strict-unpriv: dc-civac",
		},
		[]any{
			"a64-neg-m3-mrs-cntvct",
			nil,
			xavA64Dump(
				"xfn_a64m3h",
				[]any{[]any{alSym("lbl"), "xfn_a64m3h"}, []any{alSym("mrs-cntvct"), 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: mrs-cntvct",
		},
		[]any{
			"a64-neg-m3-sys",
			nil,
			xavA64Dump(
				"xfn_a64m3i",
				[]any{[]any{alSym("lbl"), "xfn_a64m3i"}, []any{alSym("sys"), 0, 0, 0, 0}, []any{alSym("ret")}},
			),
			"forbidden privileged/system instruction: sys",
		},
		[]any{
			"a64-neg-m4-and-bm-sp",
			nil,
			xavA64Dump(
				"xfn_a64m4",
				[]any{
					[]any{alSym("lbl"), "xfn_a64m4"},
					[]any{alSym("and-bm"), 31, 0, 0, 3},
					[]any{alSym("ret")},
				},
			),
			"invalid logical bitmask operand (rd=31 writes sp)",
		},
		[]any{
			"a64-neg-tc-wide-stp-spill",
			nil,
			xavA64Dump(
				"xfn_a64tw",
				[]any{
					[]any{alSym("lbl"), "xfn_a64tw"},
					[]any{alSym("stp-q-off"), 0, 1, 28, 16},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to private TC slot [x28 + 256]",
		},
		[]any{
			"a64-neg-clo-self-clobber-and",
			nil,
			xavA64Dump(
				"xfn_a64csc",
				[]any{
					[]any{alSym("lbl"), "xfn_a64csc"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("and-bm"), 0, 0, 0, 2},
					[]any{alSym("cmp-i"), 0, 4},
					[]any{alSym("bcond"), "ne", ".Lbad"},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lbad"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unvalidated indirect call blr x16",
		},
	}
}

// Negative AArch64 MIR fixtures group 5: Round-2 adversarial fixes (A-1..A-3, B-H1, B-H2).
// local
func xavA64NegRound2Cases() []any {
	return []any{
		[]any{
			"a64-neg-a1-crec-merge-launder",
			nil,
			xavA64Dump(
				"xfn_a64a1",
				[]any{
					[]any{alSym("lbl"), "xfn_a64a1"},
					[]any{alSym("cbz"), 1, ".La1_b"},
					[]any{alSym("movz"), 17, 8704, 0},
					[]any{alSym("add-r"), 2, 28, 17},
					[]any{alSym("b"), ".La1_m"},
					[]any{alSym("lbl"), ".La1_b"},
					[]any{alSym("movz"), 2, 0, 0},
					[]any{alSym("lbl"), ".La1_m"},
					[]any{alSym("str-x"), 0, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"unverified catch record field store at [x28 + 8704]",
		},
		[]any{
			"a64-neg-a2-adr-str-escape-x28",
			nil,
			xavA64Dump(
				"xfn_a64a2",
				[]any{
					[]any{alSym("lbl"), "xfn_a64a2"},
					[]any{alSym("adr-str-x"), 28, 17, "xglb_leak"},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-str-x escaping TC/frame/stack pointer",
		},
		[]any{
			"a64-neg-a3-casal-clobber-x28",
			nil,
			xavA64Dump(
				"xfn_a64a3a",
				[]any{[]any{alSym("lbl"), "xfn_a64a3a"}, []any{alSym("casal-x"), 28, 0, 1}, []any{alSym("ret")}},
			),
			"forbidden modification of TC register x28",
		},
		[]any{
			"a64-neg-a3-casal-clobber-x19",
			nil,
			xavA64Dump(
				"xfn_a64a3c",
				[]any{[]any{alSym("lbl"), "xfn_a64a3c"}, []any{alSym("casal-x"), 19, 0, 1}, []any{alSym("ret")}},
			),
			"unrestored callee-saved register",
		},
		[]any{
			"a64-neg-a3-casal-escape-x28",
			nil,
			xavA64Dump(
				"xfn_a64a3b",
				[]any{[]any{alSym("lbl"), "xfn_a64a3b"}, []any{alSym("casal-x"), 0, 28, 1}, []any{alSym("ret")}},
			),
			"forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-bh1-stale-hp-pre",
			nil,
			xavA64Dump(
				"xfn_a64bh1",
				[]any{
					[]any{alSym("lbl"), "xfn_a64bh1"},
					[]any{alSym("add-i"), 16, 27, 2048},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Lbh1_s"},
					[]any{alSym("add-i"), 27, 27, 2048},
					[]any{alSym("cmp-r"), 16, 26},
					[]any{alSym("bcond"), "hi", ".Lbh1_s"},
					[]any{alSym("add-i"), 27, 27, 2048},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lbh1_s"},
					[]any{alSym("ret")},
				},
			),
			"unchecked heap pointer bump on x27 without x26 limit proof",
		},
		[]any{
			"a64-neg-bh2-clobber-saved-x9",
			nil,
			xavA64Dump(
				"xfn_a64bh2",
				[]any{
					[]any{alSym("lbl"), "xfn_a64bh2"},
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("cbz"), 9, ".Lbh2_z"},
					[]any{alSym("stp-pre"), 9, 30, 31, -2},
					[]any{alSym("str-x"), 0, 31, 0},
					[]any{alSym("ldp-post"), 9, 30, 31, 2},
					[]any{alSym("ldr-x"), 29, 9, 8},
					[]any{alSym("ldr-x"), 16, 9, 16},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ldr-x"), 16, 9, 24},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lbh2_z"},
					[]any{alSym("ret")},
				},
			),
			"ldp-post reloads x29/x30 from an unverified stack slot",
		},
	}
}

// Negative AArch64 MIR fixtures group 6 (B4 red-team, part 1): the B4-1 ldp-post x29/x30 reload and B4-3 catch
// record head fixes, then LSE/exclusive/indexed stores, TC span edges, sp arithmetic and frame pairing shapes.
// local
func xavA64NegB4CasesA() []any {
	return []any{
		[]any{
			"a64-neg-b4-ldp-post-x30",
			nil,
			xavA64Dump(
				"xfn_b4n1",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n1"},
					[]any{alSym("stp-pre"), 0, 1, 31, -2},
					[]any{alSym("ldp-post"), 1, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"ldp-post reloads x29/x30 from an unverified stack slot",
		},
		[]any{
			"a64-neg-b4-ldp-post-x29",
			nil,
			xavA64Dump(
				"xfn_b4n2",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n2"},
					[]any{alSym("stp-pre"), 0, 1, 31, -2},
					[]any{alSym("ldp-post"), 29, 2, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"ldp-post reloads x29/x30 from an unverified stack slot",
		},
		[]any{
			"a64-neg-b4-ldp-post-9-30-unverified",
			nil,
			xavA64Dump(
				"xfn_b4n3",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n3"},
					[]any{alSym("stp-pre"), 9, 0, 31, -2},
					[]any{alSym("ldp-post"), 9, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"ldp-post reloads x29/x30 from an unverified stack slot",
		},
		[]any{
			"a64-neg-b4-fps-unframed-clobber-lr",
			true,
			xavA64Dump(
				"xfn_b4r1",
				[]any{
					[]any{alSym("lbl"), "xfn_b4r1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("str-x"), 0, 31, 8},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"store overwrites saved x29/x30 or caller frame",
		},
		[]any{
			"a64-neg-b4-forge-initial-frame-handler",
			true,
			xavA64Dump(
				"xfn_b4r2",
				[]any{
					[]any{alSym("lbl"), "xfn_b4r2"},
					[]any{alSym("add-i12"), 1, 28, 2},
					[]any{alSym("add-i"), 1, 1, 512},
					[]any{alSym("str-x"), 0, 1, 24},
					[]any{alSym("str-x"), 1, 28, 208},
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("cbz"), 9, ".Lb4r2"},
					[]any{alSym("ldr-x"), 29, 9, 8},
					[]any{alSym("ldr-x"), 16, 9, 16},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ldr-x"), 16, 9, 24},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lb4r2"},
					[]any{alSym("ret")},
				},
			),
			"unverified catch record field store at [x28 + 8728]",
		},
		[]any{
			"a64-neg-b4-catch-top-integer",
			true,
			xavA64Dump(
				"xfn_b4r3",
				[]any{
					[]any{alSym("lbl"), "xfn_b4r3"},
					[]any{alSym("movz"), 0, 4660, 0},
					[]any{alSym("str-x"), 0, 28, 208},
					[]any{alSym("ret")},
				},
			),
			"catch top [x28 + 208] set to an unverified catch record",
		},
		[]any{
			"a64-neg-b4-catch-top-str-w-212",
			true,
			xavA64Dump(
				"xfn_b4r6",
				[]any{
					[]any{alSym("lbl"), "xfn_b4r6"},
					[]any{alSym("movz"), 0, 4660, 0},
					[]any{alSym("str-w"), 0, 28, 212},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to private TC slot [x28 + 212]",
		},
		[]any{
			"a64-neg-b4-catch-top-str-b-209",
			true,
			xavA64Dump(
				"xfn_b4r7",
				[]any{
					[]any{alSym("lbl"), "xfn_b4r7"},
					[]any{alSym("movz"), 0, 52, 0},
					[]any{alSym("str-b"), 0, 28, 209},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to private TC slot [x28 + 209]",
		},
		[]any{
			"a64-neg-b4-catch-top-stur-204",
			true,
			xavA64Dump(
				"xfn_b4r8",
				[]any{
					[]any{alSym("lbl"), "xfn_b4r8"},
					[]any{alSym("movz"), 0, 52, 0},
					[]any{alSym("stur-x"), 0, 28, 204},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to private TC slot [x28 + 204]",
		},
		[]any{
			"a64-neg-b4-crec-handler-integer",
			true,
			xavA64Dump(
				"xfn_b4r4",
				[]any{
					[]any{alSym("lbl"), "xfn_b4r4"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("add-i"), 10, 9, 32},
					[]any{alSym("movz"), 12, 63392, 0},
					[]any{alSym("add-r"), 11, 28, 12},
					[]any{alSym("cmp-r"), 10, 11},
					[]any{alSym("bcond"), "cs", ".Lb4r4"},
					[]any{alSym("movz"), 0, 4660, 0},
					[]any{alSym("str-x"), 9, 10, 0},
					[]any{alSym("str-x"), 29, 10, 8},
					[]any{alSym("mov-rr"), 12, 31},
					[]any{alSym("str-x"), 12, 10, 16},
					[]any{alSym("str-x"), 0, 10, 24},
					[]any{alSym("str-x"), 10, 28, 208},
					[]any{alSym("lbl"), ".Lb4r4"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"catch record field store outside the verified catch-enter sequence",
		},
		[]any{
			"a64-neg-b4-stp-head-wrong-field",
			true,
			xavA64Dump(
				"xfn_b4r5",
				[]any{
					[]any{alSym("lbl"), "xfn_b4r5"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("add-i12"), 2, 28, 2},
					[]any{alSym("add-i"), 2, 2, 528},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unverified catch record field store at [x28 + 8720]",
		},
		[]any{
			"a64-neg-b4-crec-stp-head-plain",
			true,
			xavA64Dump(
				"xfn_b4n4",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n4"},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("movz"), 12, 63392, 0},
					[]any{alSym("add-r"), 11, 28, 12},
					[]any{alSym("cmp-r"), 2, 11},
					[]any{alSym("bcond"), "cs", ".Lf"},
					[]any{alSym("movz"), 0, 5, 0},
					[]any{alSym("stp-off"), 0, 29, 2, 0},
					[]any{alSym("lbl"), ".Lf"},
					[]any{alSym("ret")},
				},
			),
			"forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-b4-crec-stp-head-not-fp",
			true,
			xavA64Dump(
				"xfn_b4n5",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n5"},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("movz"), 12, 63392, 0},
					[]any{alSym("add-r"), 11, 28, 12},
					[]any{alSym("cmp-r"), 2, 11},
					[]any{alSym("bcond"), "cs", ".Lf"},
					[]any{alSym("stp-off"), 1, 29, 2, 1},
					[]any{alSym("lbl"), ".Lf"},
					[]any{alSym("ret")},
				},
			),
			"forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-b4-stlxr-x28",
			nil,
			xavA64Dump(
				"xfn_b4n6",
				[]any{[]any{alSym("lbl"), "xfn_b4n6"}, []any{alSym("stlxr-x"), 1, 0, 28}, []any{alSym("ret")}},
			),
			"forbidden indexed/atomic store through frame/stack/TC base x28",
		},
		[]any{
			"a64-neg-b4-ldaddal-sp",
			nil,
			xavA64Dump(
				"xfn_b4n7",
				[]any{[]any{alSym("lbl"), "xfn_b4n7"}, []any{alSym("ldaddal-x"), 0, 1, 31}, []any{alSym("ret")}},
			),
			"forbidden indexed/atomic store through frame/stack/TC base x31",
		},
		[]any{
			"a64-neg-b4-swpal-x29",
			nil,
			xavA64Dump(
				"xfn_b4n8",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n8"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("swpal-x"), 0, 1, 29},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden indexed/atomic store through frame/stack/TC base x29",
		},
		[]any{
			"a64-neg-b4-str-rx-sp",
			nil,
			xavA64Dump(
				"xfn_b4n9",
				[]any{[]any{alSym("lbl"), "xfn_b4n9"}, []any{alSym("str-rx"), 0, 31, 1, 0}, []any{alSym("ret")}},
			),
			"forbidden indexed/atomic store through frame/stack/TC base x31",
		},
		[]any{
			"a64-neg-b4-stur-neg-tc",
			nil,
			xavA64Dump(
				"xfn_b4n10",
				[]any{[]any{alSym("lbl"), "xfn_b4n10"}, []any{alSym("stur-x"), 0, 28, -8}, []any{alSym("ret")}},
			),
			"forbidden write to private TC slot [x28 + -8]",
		},
		[]any{
			"a64-neg-b4-tc-pair-span",
			nil,
			xavA64Dump(
				"xfn_b4n11",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n11"},
					[]any{alSym("stp-off"), 0, 1, 28, 32},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to private TC slot [x28 + 256]",
		},
		[]any{
			"a64-neg-b4-sp-add-ext-dyn",
			nil,
			xavA64Dump(
				"xfn_b4n12",
				[]any{[]any{alSym("lbl"), "xfn_b4n12"}, []any{alSym("add-ext"), 31, 31, 0}, []any{alSym("ret")}},
			),
			"unknown dynamic sp adjustment",
		},
		[]any{
			"a64-neg-b4-sp-mov-rr",
			nil,
			xavA64Dump(
				"xfn_b4n13",
				[]any{[]any{alSym("lbl"), "xfn_b4n13"}, []any{alSym("mov-rr"), 31, 0}, []any{alSym("ret")}},
			),
			"untracked modification of sp",
		},
		[]any{
			"a64-neg-b4-sp-from-gpr",
			nil,
			xavA64Dump(
				"xfn_b4n14",
				[]any{[]any{alSym("lbl"), "xfn_b4n14"}, []any{alSym("add-i"), 31, 0, 16}, []any{alSym("ret")}},
			),
			"sp set from non-sp base register",
		},
		[]any{
			"a64-neg-b4-sp-unaligned-sub12",
			nil,
			xavA64Dump(
				"xfn_b4n15",
				[]any{[]any{alSym("lbl"), "xfn_b4n15"}, []any{alSym("sub-i"), 31, 31, 24}, []any{alSym("ret")}},
			),
			"unaligned stack pointer sp (-24)",
		},
		[]any{
			"a64-neg-b4-sp-raise-unframed",
			nil,
			xavA64Dump(
				"xfn_b4n16",
				[]any{[]any{alSym("lbl"), "xfn_b4n16"}, []any{alSym("add-i"), 31, 31, 16}, []any{alSym("ret")}},
			),
			"stack pointer sp raised above frame base",
		},
		[]any{
			"a64-neg-b4-stp-pre-positive",
			nil,
			xavA64Dump(
				"xfn_b4n17",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n17"},
					[]any{alSym("stp-pre"), 0, 1, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unbalanced or out-of-frame stp-pre on sp",
		},
		[]any{
			"a64-neg-b4-ldp-post-above-entry",
			nil,
			xavA64Dump(
				"xfn_b4n18",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n18"},
					[]any{alSym("ldp-post"), 0, 1, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unbalanced ldp-post on sp",
		},
		[]any{
			"a64-neg-b4-x30-adr",
			nil,
			xavA64Dump(
				"xfn_b4n19",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n19"},
					[]any{alSym("adr-lbl"), 30, ".Lx"},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"corrupted link register x30",
		},
		[]any{
			"a64-neg-b4-x29-ldp-off",
			nil,
			xavA64Dump(
				"xfn_b4n20",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n20"},
					[]any{alSym("stp-pre"), 0, 1, 31, -2},
					[]any{alSym("ldp-off"), 29, 0, 31, 0},
					[]any{alSym("ldp-post"), 2, 3, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"corrupted frame pointer x29",
		},
		[]any{
			"a64-neg-b4-x25-ldp-post",
			nil,
			xavA64Dump(
				"xfn_b4n21",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n21"},
					[]any{alSym("stp-pre"), 0, 1, 31, -2},
					[]any{alSym("ldp-post"), 25, 0, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register",
		},
		[]any{
			"a64-neg-b4-cs-wrong-slot",
			nil,
			xavA64Dump(
				"xfn_b4n22",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n22"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-x"), 19, 29, -16},
					[]any{alSym("stur-x"), 0, 29, -8},
					[]any{alSym("movz"), 19, 1, 0},
					[]any{alSym("ldur-x"), 19, 29, -8},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register",
		},
		[]any{
			"a64-neg-b4-blr-frameless",
			nil,
			xavA64Dump(
				"xfn_b4n23",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n23"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"call clobbers unsaved link register x30",
		},
		[]any{
			"a64-neg-b4-x18-ldp-off",
			nil,
			xavA64Dump(
				"xfn_b4n24",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n24"},
					[]any{alSym("stp-pre"), 0, 1, 31, -2},
					[]any{alSym("ldp-off"), 18, 0, 31, 0},
					[]any{alSym("ldp-post"), 2, 3, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to platform register x18",
		},
	}
}

// Negative AArch64 MIR fixtures group 7 (B4 red-team, part 2): reserved registers, provenance laundering into FP and
// global stores, call/branch policy, operand shapes, and the B4-2 and-bm0 jump-table bound fix with table edges.
// local
func xavA64NegB4CasesB() []any {
	return []any{
		[]any{
			"a64-neg-b4-x28-ldaddal-rt",
			nil,
			xavA64Dump(
				"xfn_b4n25",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n25"},
					[]any{alSym("ldaddal-x"), 0, 28, 1},
					[]any{alSym("ret")},
				},
			),
			"forbidden modification of TC register x28",
		},
		[]any{
			"a64-neg-b4-x26-csel",
			nil,
			xavA64Dump(
				"xfn_b4n26",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n26"},
					[]any{alSym("csel"), 26, 0, 1, "eq"},
					[]any{alSym("ret")},
				},
			),
			"forbidden modification of heap-limit register x26",
		},
		[]any{
			"a64-neg-b4-x27-bump-12",
			nil,
			xavA64Dump(
				"xfn_b4n27",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n27"},
					[]any{alSym("movz"), 1, 12, 0},
					[]any{alSym("add-r"), 27, 27, 1},
					[]any{alSym("ret")},
				},
			),
			"unchecked heap pointer bump on x27 without x26 limit proof",
		},
		[]any{
			"a64-neg-b4-x27-ld-wrong-tc",
			nil,
			xavA64Dump(
				"xfn_b4n28",
				[]any{[]any{alSym("lbl"), "xfn_b4n28"}, []any{alSym("ldr-x"), 27, 28, 8}, []any{alSym("ret")}},
			),
			"corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-b4-adr-str-code",
			nil,
			xavA64Dump(
				"xfn_b4n29",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n29"},
					[]any{alSym("adr-str-x"), 0, 17, "xfn_b4n29"},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-str-x to non-global/counter label: xfn_b4n",
		},
		[]any{
			"a64-neg-b4-tc-add-r-unk",
			nil,
			xavA64Dump(
				"xfn_b4n30",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n30"},
					[]any{alSym("add-r"), 0, 28, 1},
					[]any{alSym("str-x"), 2, 0, 504},
					[]any{alSym("ret")},
				},
			),
			"store through unknown-offset frame/TC pointer x0",
		},
		[]any{
			"a64-neg-b4-fmov-sx-x28",
			nil,
			xavA64Dump(
				"xfn_b4n31",
				[]any{[]any{alSym("lbl"), "xfn_b4n31"}, []any{alSym("fmov-sx"), 0, 28}, []any{alSym("ret")}},
			),
			"forbidden move of TC/frame/stack pointer into FP/SIMD register",
		},
		[]any{
			"a64-neg-b4-scvtf-x29",
			nil,
			xavA64Dump(
				"xfn_b4n32",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n32"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("scvtf-dx"), 0, 29},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden move of TC/frame/stack pointer into FP/SIMD register",
		},
		[]any{
			"a64-neg-b4-vdup-x28",
			nil,
			xavA64Dump(
				"xfn_b4n33",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n33"},
					[]any{alSym("v-dup-gpr"), alSym("d2"), 0, 28},
					[]any{alSym("ret")},
				},
			),
			"forbidden move of TC/frame/stack pointer into FP/SIMD register",
		},
		[]any{
			"a64-neg-b4-bl-data",
			nil,
			xavA64Dump(
				"xfn_b4n34",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n34"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), "xstr_1"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden transfer to data/closure label: xstr_1",
		},
		[]any{
			"a64-neg-b4-b-rt-gc",
			nil,
			xavA64Dump("xfn_b4n35", []any{[]any{alSym("lbl"), "xfn_b4n35"}, []any{alSym("b"), "rt_gc_run"}}),
			"non-user-callable runtime routine: rt_gc_run",
		},
		[]any{
			"a64-neg-b4-tail-framed",
			nil,
			xavA64Dump(
				"xfn_b4n36",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n36"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("b"), "xfn:other"},
				},
			),
			"tail branch to xfn:other with unbalanced x29/x30 frame still active",
		},
		[]any{
			"a64-neg-b4-nested-frame",
			nil,
			xavA64Dump(
				"xfn_b4n37",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n37"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("ret")},
				},
			),
			"nested stp-pre x29/x30 while frame is active",
		},
		[]any{
			"a64-neg-b4-cond-fall-off",
			nil,
			xavA64Dump(
				"xfn_b4n38",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n38"},
					[]any{alSym("cbz"), 0, ".Lx"},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("cbz"), 1, ".Lx"},
				},
			),
			"conditional branch falls off end of function",
		},
		[]any{
			"a64-neg-b4-unknown-op",
			nil,
			xavA64Dump(
				"xfn_b4n39",
				[]any{[]any{alSym("lbl"), "xfn_b4n39"}, []any{alSym("frobnicate"), 1, 2}, []any{alSym("ret")}},
			),
			"unknown or disallowed AArch64 opcode: frobnicate",
		},
		[]any{
			"a64-neg-b4-ldp-post-same-reg",
			nil,
			xavA64Dump(
				"xfn_b4n40",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n40"},
					[]any{alSym("stp-pre"), 0, 1, 31, -2},
					[]any{alSym("ldp-post"), 0, 0, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"invalid ldp-post operand",
		},
		[]any{
			"a64-neg-b4-stlxr-status-alias",
			nil,
			xavA64Dump(
				"xfn_b4n41",
				[]any{[]any{alSym("lbl"), "xfn_b4n41"}, []any{alSym("stlxr-x"), 1, 1, 0}, []any{alSym("ret")}},
			),
			"invalid stlxr operand",
		},
		[]any{
			"a64-neg-b4-orr-bm0-sp",
			nil,
			xavA64Dump(
				"xfn_b4n42",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n42"},
					[]any{alSym("orr-bm0"), 31, 0, 0, 3},
					[]any{alSym("ret")},
				},
			),
			"invalid logical bitmask operand (rd=31 writes sp)",
		},
		[]any{
			"a64-neg-b4-cbz-xzr",
			nil,
			xavA64Dump(
				"xfn_b4n43",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n43"},
					[]any{alSym("cbz"), 31, ".Lx"},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"invalid cbz/cbnz operand",
		},
		[]any{
			"a64-neg-b4-no-entry-label",
			nil,
			xavA64Dump("xfn_b4n44", []any{[]any{alSym("lbl"), "xfn_other"}, []any{alSym("ret")}}),
			"AArch64 function must start with (lbl",
		},
		[]any{
			"a64-neg-b4-add-ext-sp-unaligned",
			nil,
			xavA64Dump(
				"xfn_b4n45",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n45"},
					[]any{alSym("movz"), 1, 24, 0},
					[]any{alSym("sub-ext"), 31, 31, 1},
					[]any{alSym("ret")},
				},
			),
			"unaligned or out-of-range sp ext adjustment",
		},
		[]any{
			"a64-neg-b4-stp-pre-out-of-frame",
			nil,
			xavA64Dump(
				"xfn_b4n46",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n46"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("stp-pre"), 0, 1, 31, 0},
					[]any{alSym("ret")},
				},
			),
			"unbalanced or out-of-frame stp-pre on sp",
		},
		[]any{
			"a64-neg-b4-tc-ffi-slot-strict",
			true,
			xavA64Dump(
				"xfn_b4n47",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n47"},
					[]any{alSym("add-i12"), 17, 28, 17},
					[]any{alSym("str-x"), 0, 17, 384},
					[]any{alSym("ret")},
				},
			),
			"forbidden write to private TC slot [x28 + 70016]",
		},
		[]any{
			"a64-neg-b4-x27-ld-ffi-strict",
			true,
			xavA64Dump(
				"xfn_b4n48",
				[]any{
					[]any{alSym("lbl"), "xfn_b4n48"},
					[]any{alSym("add-i12"), 17, 28, 17},
					[]any{alSym("ldr-x"), 27, 17, 384},
					[]any{alSym("ret")},
				},
			),
			"corrupted heap pointer x27",
		},
		[]any{
			"a64-neg-b4-jtbl-and-bm0",
			nil,
			xavA64JtblDump(
				"xfn_b4j1",
				[]any{
					[]any{alSym("lbl"), "xfn_b4j1"},
					[]any{alSym("and-bm0"), 1, 0, 0, 1},
					[]any{alSym("adr-lbl"), 16, "xjtbl_b4j1"},
					[]any{alSym("ldr-rx"), 16, 16, 1, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_b4j1"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_b4j1"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_b4j1", "xjta_b4j1", "xjtd_b4j1", "xjtd_b4j1", "xjtd_b4j1"}},
			),
			"index x1 not proven in [0, 4)",
		},
		[]any{
			"a64-neg-b4-jtbl-hi-span",
			nil,
			xavA64JtblDump(
				"xfn_b4j2",
				[]any{
					[]any{alSym("lbl"), "xfn_b4j2"},
					[]any{alSym("cmp-i"), 0, 3},
					[]any{alSym("bcond"), "hi", "xjtd_b4j2"},
					[]any{alSym("adr-lbl"), 16, "xjtbl_b4j2"},
					[]any{alSym("ldr-rx"), 16, 16, 0, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_b4j2"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_b4j2"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_b4j2", "xjta_b4j2", "xjtd_b4j2", "xjtd_b4j2"}},
			),
			"bound 4 exceeds table span 3",
		},
		[]any{
			"a64-neg-b4-jtbl-idx-is-base",
			nil,
			xavA64JtblDump(
				"xfn_b4j3",
				[]any{
					[]any{alSym("lbl"), "xfn_b4j3"},
					[]any{alSym("and-bm"), 16, 0, 0, 1},
					[]any{alSym("adr-lbl"), 16, "xjtbl_b4j3"},
					[]any{alSym("ldr-rx"), 16, 16, 16, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_b4j3"},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3"}},
			),
			"unvalidated indirect branch br x16",
		},
		[]any{
			"a64-neg-b4-jtbl-unscaled",
			nil,
			xavA64JtblDump(
				"xfn_b4j4",
				[]any{
					[]any{alSym("lbl"), "xfn_b4j4"},
					[]any{alSym("and-bm"), 1, 0, 0, 1},
					[]any{alSym("adr-lbl"), 16, "xjtbl_b4j4"},
					[]any{alSym("ldr-rx"), 16, 16, 1, 0},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_b4j4"},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4"}},
			),
			"unvalidated indirect branch br x16",
		},
		[]any{
			"a64-neg-b4-jtbl-nonlocal-slot",
			nil,
			xavA64JtblDump(
				"xfn_b4j5",
				[]any{
					[]any{alSym("lbl"), "xfn_b4j5"},
					[]any{alSym("and-bm"), 1, 0, 0, 0},
					[]any{alSym("adr-lbl"), 16, "xjtbl_b4j5"},
					[]any{alSym("ldr-rx"), 16, 16, 1, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_b4j5"},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_b4j5", "xjta_b4j5", "xfn_other"}},
			),
			"target xfn_other is not a local label",
		},
		[]any{
			"a64-neg-b4-jtbl-cbz-other-reg",
			nil,
			xavA64JtblDump(
				"xfn_b4j6",
				[]any{
					[]any{alSym("lbl"), "xfn_b4j6"},
					[]any{alSym("cbz"), 1, ".Lb4j6"},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), ".Lb4j6"},
					[]any{alSym("adr-lbl"), 16, "xjtbl_b4j6"},
					[]any{alSym("ldr-rx"), 16, 16, 0, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_b4j6"},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_b4j6", "xjta_b4j6"}},
			),
			"index x0 not proven in [0, 1)",
		},
	}
}

// B4 positive fixtures: the real h.catch.enter record head written as one {previous top, x29} pair (rejected as a
// pointer escape before B4-3; it returns nil, as a TC address left in x0 is a refused result) and the verified
// catch-top spill `stp-pre 9 30` / `ldp-post 9 30` around a call.
// local
func xavA64B4PosCases() []any {
	return []any{
		[]any{
			"a64-pos-b4-catch-enter-pair",
			true,
			xavA64Dump(
				"xfn_b4p1",
				[]any{
					[]any{alSym("lbl"), "xfn_b4p1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("cbz"), 1, ".Lb4p1i"},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("add-i12"), 0, 28, 15},
					[]any{alSym("add-i"), 0, 0, 1952},
					[]any{alSym("cmp-r"), 2, 0},
					[]any{alSym("bcond"), "cs", ".Lb4p1f"},
					[]any{alSym("b"), ".Lb4p1g"},
					[]any{alSym("lbl"), ".Lb4p1i"},
					[]any{alSym("add-i12"), 2, 28, 2},
					[]any{alSym("add-i"), 2, 2, 512},
					[]any{alSym("lbl"), ".Lb4p1g"},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("adr-lbl"), 0, ".Lb4p1h"},
					[]any{alSym("str-x"), 0, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
					[]any{alSym("ldr-x"), 16, 28, 208},
					[]any{alSym("ldr-x"), 16, 16, 0},
					[]any{alSym("str-x"), 16, 28, 208},
					[]any{alSym("lbl"), ".Lb4p1h"},
					[]any{alSym("lbl"), ".Lb4p1f"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-b4-catch-top-spill",
			true,
			xavA64Dump(
				"xfn_b4p2",
				[]any{
					[]any{alSym("lbl"), "xfn_b4p2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("cbz"), 9, "rt_unwind_return"},
					[]any{alSym("stp-pre"), 9, 30, 31, -2},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldp-post"), 9, 30, 31, 2},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
	}
}

// Build a framed function that runs `pre`, tag-4 guards x0, copies it into x9 and calls its code word with `blr`
// (the W6 closure-provenance fixtures vary only how x0 is produced).
// local
func xavA64W6CloCall(fname string, pre []any) []any {
	return xavA64Dump(
		fname,
		append(
			[]any{
				[]any{alSym("lbl"), fname},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
				[]any{alSym("sub-i"), 31, 31, 32},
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
	)
}

// Build a frameless function that runs `pre`, then tail-calls rt_tail_guard (guard code 1 in x11).
// local
func xavA64W6TailGuard(fname string, pre []any) []any {
	return xavA64Dump2(
		fname,
		append(
			[]any{[]any{alSym("lbl"), fname}},
			append(pre, []any{[]any{alSym("movz"), 11, 1, 0}, []any{alSym("b"), "rt_tail_guard"}}),
		),
	)
}

// Negative W6 fixtures (A7 closure provenance, part 1): forged values reaching the tag-4 guard through constants,
// label addresses, ALU results, merges, FP moves, own stack slots, thread-context words and static data loads.
// local
func xavA64NegW6A7CasesA() []any {
	return []any{
		[]any{
			"a64-neg-w6-a7-data-label-blr",
			true,
			xavA64Dump(
				"xfn_t",
				[]any{
					[]any{alSym("lbl"), "xfn_t"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl-add"), 0, "xstr_7", 4},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-movz-movk-blr",
			true,
			xavA64W6CloCall(
				"xfn_w6a2",
				[]any{[]any{alSym("movz"), 0, 4, 0}, []any{alSym("movk"), 0, 4096, 1}},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-data-label-br",
			true,
			xavA64Dump(
				"xfn_w6a3",
				[]any{
					[]any{alSym("lbl"), "xfn_w6a3"},
					[]any{alSym("adr-lbl-add"), 0, "xstr_7", 4},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"unvalidated indirect branch br x16",
		},
		[]any{
			"a64-neg-w6-a7-movz-movk-br",
			true,
			xavA64Dump(
				"xfn_w6a4",
				[]any{
					[]any{alSym("lbl"), "xfn_w6a4"},
					[]any{alSym("movz"), 0, 4, 0},
					[]any{alSym("movk"), 0, 4096, 1},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"unvalidated indirect branch br x16",
		},
		[]any{
			"a64-neg-w6-a7-alu-param",
			true,
			xavA64W6CloCall("xfn_w6a5", []any{[]any{alSym("add-i"), 0, 0, 4}}),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-local-label",
			nil,
			xavA64W6CloCall("xfn_w6a6", []any{[]any{alSym("adr-lbl-add"), 0, ".Lx", 4}}),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-fn-entry",
			true,
			xavA64W6CloCall("xfn_w6a7", []any{[]any{alSym("adr-lbl-add"), 0, "xfn_w6a7", 4}}),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-stack-launder",
			true,
			xavA64W6CloCall(
				"xfn_w6a8",
				[]any{
					[]any{alSym("movz"), 0, 4, 0},
					[]any{alSym("movk"), 0, 4096, 1},
					[]any{alSym("stur-x"), 0, 29, -16},
					[]any{alSym("ldur-x"), 0, 29, -16},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-stack-uninit",
			true,
			xavA64W6CloCall("xfn_w6a9", []any{[]any{alSym("ldur-x"), 0, 29, -16}}),
			"read of unwritten stack bytes",
		},
		[]any{
			"a64-neg-w6-a7-stack-partial",
			true,
			xavA64W6CloCall(
				"xfn_w6a10",
				[]any{
					[]any{alSym("stur-x"), 0, 29, -16},
					[]any{alSym("stur-w"), 1, 29, -12},
					[]any{alSym("ldur-x"), 0, 29, -16},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-stack-released",
			true,
			xavA64W6CloCall(
				"xfn_w6a11",
				[]any{
					[]any{alSym("stp-pre"), 0, 1, 31, -2},
					[]any{alSym("ldp-post"), 2, 3, 31, 2},
					[]any{alSym("ldur-x"), 0, 31, -16},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-tc-extra-arg",
			true,
			xavA64W6CloCall(
				"xfn_w6a12",
				[]any{
					[]any{alSym("movz"), 1, 4, 0},
					[]any{alSym("movk"), 1, 4096, 1},
					[]any{alSym("str-x"), 1, 28, 512},
					[]any{alSym("ldr-x"), 0, 28, 512},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-tc-mv-root",
			true,
			xavA64W6CloCall(
				"xfn_w6a13",
				[]any{
					[]any{alSym("movz"), 1, 4, 0},
					[]any{alSym("movk"), 1, 4096, 1},
					[]any{alSym("str-x"), 1, 28, 240},
					[]any{alSym("ldr-x"), 0, 28, 240},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-tc-partial",
			true,
			xavA64W6CloCall(
				"xfn_w6a14",
				[]any{[]any{alSym("str-w"), 1, 28, 512}, []any{alSym("ldr-x"), 0, 28, 512}},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-merge",
			true,
			xavA64W6CloCall(
				"xfn_w6a15",
				[]any{
					[]any{alSym("cbz"), 1, ".La"},
					[]any{alSym("movz"), 0, 4, 0},
					[]any{alSym("movk"), 0, 4096, 1},
					[]any{alSym("lbl"), ".La"},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-csel",
			true,
			xavA64W6CloCall(
				"xfn_w6a16",
				[]any{
					[]any{alSym("movz"), 2, 4, 0},
					[]any{alSym("movk"), 2, 4096, 1},
					[]any{alSym("csel"), 0, 0, 2, "eq"},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-fmov-launder",
			true,
			xavA64W6CloCall(
				"xfn_w6a17",
				[]any{
					[]any{alSym("movz"), 1, 4, 0},
					[]any{alSym("movk"), 1, 4096, 1},
					[]any{alSym("fmov-dx"), 0, 1},
					[]any{alSym("fmov-xd"), 0, 0},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-static-str-load",
			true,
			xavA64W6CloCall(
				"xfn_w6a18",
				[]any{[]any{alSym("adr-lbl-add"), 1, "xstr_7", 2}, []any{alSym("ldur-x"), 0, 1, 6}},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-static-pool-load",
			true,
			xavA64W6CloCall(
				"xfn_w6a19",
				[]any{
					[]any{alSym("adr-lbl"), 1, "xba_dfk_1"},
					[]any{alSym("add-i"), 1, 1, 0},
					[]any{alSym("ldr-x"), 0, 1, 0},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-partial-load",
			true,
			xavA64W6CloCall("xfn_w6a20", []any{[]any{alSym("ldr-w"), 0, 1, 0}}),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-x27-launder",
			true,
			xavA64W6CloCall(
				"xfn_w6a21",
				[]any{
					[]any{alSym("movz"), 1, 4, 0},
					[]any{alSym("movk"), 1, 4096, 1},
					[]any{alSym("str-x"), 1, 27, 0},
					[]any{alSym("ldr-x"), 0, 27, 0},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-unk-ptr-load",
			true,
			xavA64W6CloCall(
				"xfn_w6a22",
				[]any{[]any{alSym("orr-r"), 2, 31, 28}, []any{alSym("ldr-x"), 0, 2, 512}},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-a7-movz-tag4",
			true,
			xavA64W6CloCall("xfn_w6a23", []any{[]any{alSym("movz"), 0, 4100, 0}}),
			"unvalidated indirect call blr x16",
		},
	}
}

// Negative W6 fixtures (A7 closure provenance, part 2): the closure environment x9 and the runtime sinks that call a
// register-supplied closure or code address (rt_call_clo*, rt_b_funcall / rt_b_apply argv[0], rt_tail_guard x10,
// rt_alloc_clo code pointer).
// local
func xavA64NegW6A7CasesB() []any {
	return []any{
		[]any{
			"a64-neg-w6-a7-x9-env-blr",
			true,
			xavA64Dump(
				"xfn_w6b1",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("adr-lbl-add"), 9, "xstr_7", 4},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"closure call blr x16 without a guarded closure environment in x9",
		},
		[]any{
			"a64-neg-w6-a7-x9-env-br",
			true,
			xavA64Dump(
				"xfn_w6b2",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b2"},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("movz"), 9, 4, 0},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"closure tail br x16 without a guarded closure environment in x9",
		},
		[]any{
			"a64-neg-w6-a7-x9-env-clobbered",
			true,
			xavA64Dump(
				"xfn_w6b3",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b3"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", ".Lx"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("add-i"), 9, 9, 0},
					[]any{alSym("ldur-x"), 16, 0, 4},
					[]any{alSym("blr"), 16},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"closure call blr x16 without a guarded closure environment in x9",
		},
		[]any{
			"a64-neg-w6-a7-call-clo-forged",
			true,
			xavA64Dump(
				"xfn_w6b4",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b4"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("movz"), 0, 4, 0},
					[]any{alSym("movk"), 0, 4096, 1},
					[]any{alSym("movz"), 1, 0, 0},
					[]any{alSym("bl"), "rt_call_clo"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"closure dispatcher rt_call_clo called with an unverified closure value in x0",
		},
		[]any{
			"a64-neg-w6-a7-call-clo-data-label",
			nil,
			xavA64Dump(
				"xfn_w6b5",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b5"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl-add"), 0, "xstr_7", 4},
					[]any{alSym("bl"), "rt_call_clo"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"closure dispatcher rt_call_clo called with an unverified closure value in x0",
		},
		[]any{
			"a64-neg-w6-a7-funcall-argv-forged",
			true,
			xavA64Dump(
				"xfn_w6b6",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b6"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("movz"), 2, 4, 0},
					[]any{alSym("movk"), 2, 4096, 1},
					[]any{alSym("stur-x"), 2, 29, -16},
					[]any{alSym("movz"), 0, 1, 0},
					[]any{alSym("sub-i"), 1, 29, 16},
					[]any{alSym("bl"), "rt_b_funcall"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"closure dispatcher rt_b_funcall called with an unverified closure value in argv[0]",
		},
		[]any{
			"a64-neg-w6-a7-apply-argv-unknown",
			true,
			xavA64Dump(
				"xfn_w6b7",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b7"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("movz"), 0, 2, 0},
					[]any{alSym("bl"), "rt_b_apply"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"closure dispatcher rt_b_apply called with an unverified closure value in argv[0]",
		},
		[]any{
			"a64-neg-w6-a7-tail-guard-int",
			true,
			xavA64W6TailGuard("xfn_w6b8", []any{[]any{alSym("movz"), 10, 4096, 0}}),
			"rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
		[]any{
			"a64-neg-w6-a7-tail-guard-cond",
			true,
			xavA64Dump(
				"xfn_w6b9",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b9"},
					[]any{alSym("movz"), 10, 4096, 0},
					[]any{alSym("movz"), 11, 1, 0},
					[]any{alSym("cbz"), 0, "rt_tail_guard"},
					[]any{alSym("ret")},
				},
			),
			"rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
		[]any{
			"a64-neg-w6-a7-tail-guard-disp",
			true,
			xavA64W6TailGuard(
				"xfn_w6b10",
				[]any{
					[]any{alSym("adr-lbl"), 10, "rt_call_clo"},
					[]any{alSym("movz"), 0, 4, 0},
					[]any{alSym("movk"), 0, 4096, 1},
				},
			),
			"rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
		[]any{
			"a64-neg-w6-a7-tail-guard-trap",
			nil,
			xavA64W6TailGuard("xfn_w6b11", []any{[]any{alSym("adr-lbl"), 10, "rt_unwind_return"}}),
			"rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
		[]any{
			"a64-neg-w6-a7-tail-guard-self",
			nil,
			xavA64W6TailGuard("xfn_w6b12", []any{[]any{alSym("adr-lbl"), 10, "rt_tail_guard"}}),
			"rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
		[]any{
			"a64-neg-w6-a7-tail-guard-no-env",
			true,
			xavA64W6TailGuard(
				"xfn_w6b13",
				[]any{
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", "rt_err_notfn"},
					[]any{alSym("ldur-x"), 10, 0, 4},
				},
			),
			"rt_tail_guard target x10 is not a verified closure code word or function entry",
		},
		[]any{
			"a64-neg-w6-a7-alloc-clo-int",
			true,
			xavA64Dump(
				"xfn_w6b14",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b14"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("movz"), 0, 4096, 0},
					[]any{alSym("movz"), 1, 1, 0},
					[]any{alSym("movz"), 2, 1, 0},
					[]any{alSym("movz"), 3, 7, 0},
					[]any{alSym("bl"), "rt_alloc_clo"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"rt_alloc_clo code pointer x0 is not a verified function entry",
		},
		[]any{
			"a64-neg-w6-a7-alloc-clo-disp",
			true,
			xavA64Dump(
				"xfn_w6b15",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b15"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl"), 0, "rt_b_funcall"},
					[]any{alSym("bl"), "rt_alloc_clo"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"rt_alloc_clo code pointer x0 is not a verified function entry",
		},
		[]any{
			"a64-neg-w6-a7-alloc-clo-data",
			true,
			xavA64Dump(
				"xfn_w6b16",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b16"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl"), 0, "xstr_7"},
					[]any{alSym("bl"), "rt_alloc_clo"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"rt_alloc_clo code pointer x0 is not a verified function entry",
		},
		[]any{
			"a64-neg-w6-a7-alloc-clo-entry-plus",
			true,
			xavA64Dump2(
				"xfn_w6b17",
				[]any{
					[]any{alSym("lbl"), "xfn_w6b17"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl"), 0, "xfn_w6sib"},
					[]any{alSym("add-i"), 0, 0, 4},
					[]any{alSym("bl"), "rt_alloc_clo"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"rt_alloc_clo code pointer x0 is not a verified function entry",
		},
	}
}

// Negative W6 fixtures (A6): unsaved writes of the callee-saved FP/SIMD registers d8..d15 (scalar, load, NEON lane and
// vector destinations), wrong-slot / partial / overwritten restores, and tail exits with a dirty register.
// local
func xavA64NegW6A6Cases() []any {
	return []any{
		[]any{
			"a64-neg-w6-a6-fmov-dx-d8",
			true,
			xavA64Dump(
				"xfn_t",
				[]any{[]any{alSym("lbl"), "xfn_t"}, []any{alSym("fmov-dx"), 8, 0}, []any{alSym("ret")}},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-fadd-d8",
			true,
			xavA64Dump(
				"xfn_t",
				[]any{[]any{alSym("lbl"), "xfn_t"}, []any{alSym("fadd-d"), 8, 0, 1}, []any{alSym("ret")}},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-ldr-q8",
			true,
			xavA64Dump(
				"xfn_t",
				[]any{[]any{alSym("lbl"), "xfn_t"}, []any{alSym("ldr-q"), 8, 0, 0}, []any{alSym("ret")}},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-movi0-d8",
			true,
			xavA64Dump(
				"xfn_t",
				[]any{[]any{alSym("lbl"), "xfn_t"}, []any{alSym("v-movi0"), 8}, []any{alSym("ret")}},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-dup-elt-d15",
			true,
			xavA64Dump(
				"xfn_w6c5",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c5"},
					[]any{alSym("v-dup-elt"), alSym("s4"), 15, 0, 1},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=16384",
		},
		[]any{
			"a64-neg-w6-a6-v-add-d9",
			true,
			xavA64Dump(
				"xfn_w6c6",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c6"},
					[]any{alSym("v-add"), alSym("s4"), 9, 0, 1},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=256",
		},
		[]any{
			"a64-neg-w6-a6-scvtf-d12",
			true,
			xavA64Dump(
				"xfn_w6c7",
				[]any{[]any{alSym("lbl"), "xfn_w6c7"}, []any{alSym("scvtf-dx"), 12, 0}, []any{alSym("ret")}},
			),
			"unrestored callee-saved register(s) mask=2048",
		},
		[]any{
			"a64-neg-w6-a6-fmadd-d13",
			true,
			xavA64Dump(
				"xfn_w6c8",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c8"},
					[]any{alSym("fmadd-d"), 13, 0, 1, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=4096",
		},
		[]any{
			"a64-neg-w6-a6-ldp-d-unsaved",
			true,
			xavA64Dump(
				"xfn_w6c9",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c9"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stp-off"), 0, 1, 29, -2},
					[]any{alSym("ldp-d-off"), 10, 11, 29, -2},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=1536",
		},
		[]any{
			"a64-neg-w6-a6-wrong-slot",
			true,
			xavA64Dump(
				"xfn_w6c10",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c10"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-d"), 8, 29, -16},
					[]any{alSym("stur-x"), 0, 29, -8},
					[]any{alSym("fmov-dx"), 8, 0},
					[]any{alSym("ldur-d"), 8, 29, -8},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-partial-restore",
			true,
			xavA64Dump(
				"xfn_w6c11",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c11"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-d"), 8, 29, -16},
					[]any{alSym("fmov-dx"), 8, 0},
					[]any{alSym("ldur-s"), 8, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-save-overwritten",
			true,
			xavA64Dump(
				"xfn_w6c12",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c12"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-d"), 8, 29, -16},
					[]any{alSym("fmov-dx"), 8, 0},
					[]any{alSym("stur-x"), 0, 29, -16},
					[]any{alSym("ldur-d"), 8, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-dirty-save",
			true,
			xavA64Dump(
				"xfn_w6c13",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c13"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("fmov-dx"), 8, 0},
					[]any{alSym("stur-d"), 8, 29, -16},
					[]any{alSym("ldur-d"), 8, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-gpr-restore-keeps-fp",
			true,
			xavA64Dump(
				"xfn_w6c14",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c14"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-x"), 19, 29, -16},
					[]any{alSym("movz"), 19, 1, 0},
					[]any{alSym("fmov-dx"), 8, 0},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-q-save-clobbered",
			true,
			xavA64Dump(
				"xfn_w6c15",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c15"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("stur-q"), 8, 29, -32},
					[]any{alSym("v-add"), alSym("s4"), 8, 0, 1},
					[]any{alSym("stur-x"), 0, 29, -32},
					[]any{alSym("ldur-q"), 8, 29, -32},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-tail-dirty",
			nil,
			xavA64Dump(
				"xfn_w6c16",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c16"},
					[]any{alSym("fmov-dd"), 8, 0},
					[]any{alSym("b"), "xfn:other"},
				},
			),
			"tail branch to xfn:other with unrestored callee-saved register(s) mask=128",
		},
		[]any{
			"a64-neg-w6-a6-cond-tail-dirty",
			nil,
			xavA64Dump(
				"xfn_w6c17",
				[]any{
					[]any{alSym("lbl"), "xfn_w6c17"},
					[]any{alSym("fsqrt-d"), 14, 0},
					[]any{alSym("cbz"), 0, "xfn:other"},
					[]any{alSym("fmov-dd"), 14, 0},
					[]any{alSym("ret")},
				},
			),
			"conditional tail branch to xfn:other with unrestored callee-saved register(s) mask=8192",
		},
	}
}

// Negative W6 fixtures (A8 fused unwind tail, bonus red team): the fused `ldp-off 29 16 9 1` tail needs a verified
// catch top, runtime cells and code labels are not loadable by `adr-ldr-x`, and nothing may be stored through a static
// label address (jump tables, static closures, code and literals live in the writable image).
// local
func xavA64NegW6BCases() []any {
	return []any{
		[]any{
			"a64-neg-w6-a8-fused-tail-unverified",
			true,
			xavA64Dump(
				"xfn_w6d1",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d1"},
					[]any{alSym("ldp-off"), 29, 16, 9, 1},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ldr-x"), 16, 9, 24},
					[]any{alSym("br"), 16},
				},
			),
			"catch unwind tail without verified non-null catch-top in x9",
		},
		[]any{
			"a64-neg-w6-a8-fused-not-tail",
			true,
			xavA64Dump(
				"xfn_w6d2",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d2"},
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("cbz"), 9, "rt_unwind_return"},
					[]any{alSym("ldp-off"), 29, 16, 9, 1},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ret")},
				},
			),
			"corrupted frame pointer x29",
		},
		[]any{
			"a64-neg-w6-adr-ldr-main-tc",
			true,
			xavA64Dump(
				"xfn_w6d3",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d3"},
					[]any{alSym("adr-ldr-x"), 0, "rt_sa_main_tc"},
					[]any{alSym("str-x"), 1, 0, 504},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-ldr-x of runtime cell: rt_sa_main_tc",
		},
		[]any{
			"a64-neg-w6-adr-lbl-main-tc",
			nil,
			xavA64Dump(
				"xfn_w6d4",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d4"},
					[]any{alSym("adr-lbl"), 0, "rt_sa_main_tc"},
					[]any{alSym("ldr-x"), 0, 0, 0},
					[]any{alSym("str-x"), 1, 0, 504},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-lbl of runtime data or internal label: rt_sa_main_tc",
		},
		[]any{
			"a64-neg-w6-adr-lbl-rt-internal",
			nil,
			xavA64Dump(
				"xfn_w6d5",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d5"},
					[]any{alSym("adr-lbl"), 0, "rt_gc_run"},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-lbl of runtime data or internal label: rt_gc_run",
		},
		[]any{
			"a64-neg-w6-adr-ldr-jtbl",
			nil,
			xavA64Dump(
				"xfn_w6d6",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d6"},
					[]any{alSym("adr-ldr-x"), 0, "xjtbl_w6"},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-ldr-x of code or jump-table label: xjtbl_w6",
		},
		[]any{
			"a64-neg-w6-adr-ldr-fn-entry",
			nil,
			xavA64Dump(
				"xfn_w6d7",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d7"},
					[]any{alSym("adr-ldr-x"), 0, "xfn_w6d7"},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-ldr-x of code or jump-table label: xfn_w6d7",
		},
		[]any{
			"a64-neg-w6-adr-ldr-local",
			nil,
			xavA64Dump(
				"xfn_w6d8",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d8"},
					[]any{alSym("adr-ldr-x"), 0, ".Lx"},
					[]any{alSym("lbl"), ".Lx"},
					[]any{alSym("ret")},
				},
			),
			"forbidden adr-ldr-x of code or jump-table label: .Lx",
		},
		[]any{
			"a64-neg-w6-jtbl-overwrite",
			true,
			xavA64JtblDump(
				"xfn_w6d9",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d9"},
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6d9"},
					[]any{alSym("movz"), 2, 4096, 0},
					[]any{alSym("str-x"), 2, 1, 0},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("adr-lbl"), 16, "xjtbl_w6d9"},
					[]any{alSym("ldr-rx"), 16, 16, 0, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_w6d9"},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_w6d9", "xjta_w6d9"}},
			),
			"forbidden store through static code/data label address x1",
		},
		[]any{
			"a64-neg-w6-static-clo-overwrite",
			true,
			xavA64W6CloCall(
				"xfn_w6d10",
				[]any{
					[]any{alSym("adr-lbl"), 1, "xclo_w6"},
					[]any{alSym("movz"), 2, 4096, 0},
					[]any{alSym("str-x"), 2, 1, 8},
					[]any{alSym("adr-lbl-add"), 0, "xclo_w6", 4},
				},
			),
			"forbidden store through static code/data label address x1",
		},
		[]any{
			"a64-neg-w6-code-overwrite",
			true,
			xavA64Dump(
				"xfn_w6d11",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d11"},
					[]any{alSym("adr-lbl"), 0, "xfn_w6d11"},
					[]any{alSym("str-x"), 1, 0, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x0",
		},
		[]any{
			"a64-neg-w6-static-derived-store",
			true,
			xavA64Dump(
				"xfn_w6d12",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d12"},
					[]any{alSym("adr-lbl-add"), 1, "xclo_w6", 4},
					[]any{alSym("add-i"), 2, 1, 4},
					[]any{alSym("stp-off"), 3, 4, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-literal-store",
			true,
			xavA64Dump(
				"xfn_w6d13",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d13"},
					[]any{alSym("adr-lbl-add"), 1, "xstr_7", 2},
					[]any{alSym("str-b"), 0, 1, 14},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x1",
		},
		[]any{
			"a64-neg-w6-static-atomic",
			true,
			xavA64Dump(
				"xfn_w6d14",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d14"},
					[]any{alSym("adr-lbl"), 2, "xjtbl_w6"},
					[]any{alSym("ldaddal-x"), 0, 1, 2},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-static-loaded-base",
			true,
			xavA64Dump(
				"xfn_w6d15",
				[]any{
					[]any{alSym("lbl"), "xfn_w6d15"},
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("ldr-x"), 2, 1, 0},
					[]any{alSym("str-x"), 0, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x2",
		},
	}
}

// Build a real-shaped catch function: a 144-byte frame saving x19..x25 and d8..d15, the compiler catch-enter sequence
// installing handler `.Lh`, the protected code `mid`, the record pop, and a handler running `hnd` before restoring every
// callee-saved register and joining the epilogue.
// local
func xavA64W6CatchFn(fname string, mid []any, hnd []any) []any {
	return xavA64Dump(
		fname,
		append(
			[]any{[]any{alSym("lbl"), fname}},
			append(
				[]any{
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 144},
					[]any{alSym("stp-off"), 20, 19, 29, -3},
					[]any{alSym("stp-off"), 22, 21, 29, -5},
					[]any{alSym("stp-off"), 24, 23, 29, -7},
					[]any{alSym("stur-x"), 25, 29, -72},
					[]any{alSym("stp-d-off"), 9, 8, 29, -11},
					[]any{alSym("stp-d-off"), 11, 10, 29, -13},
					[]any{alSym("stp-d-off"), 13, 12, 29, -15},
					[]any{alSym("stp-d-off"), 15, 14, 29, -17},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("cbz"), 1, ".Li"},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("add-i12"), 0, 28, 15},
					[]any{alSym("add-i"), 0, 0, 1952},
					[]any{alSym("cmp-r"), 2, 0},
					[]any{alSym("bcond"), "cs", ".Lf"},
					[]any{alSym("b"), ".Lg"},
					[]any{alSym("lbl"), ".Li"},
					[]any{alSym("add-i12"), 2, 28, 2},
					[]any{alSym("add-i"), 2, 2, 512},
					[]any{alSym("lbl"), ".Lg"},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("adr-lbl"), 0, ".Lh"},
					[]any{alSym("str-x"), 0, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
				},
				append(
					mid,
					append(
						[]any{
							[]any{alSym("ldr-x"), 16, 28, 208},
							[]any{alSym("ldr-x"), 16, 16, 0},
							[]any{alSym("str-x"), 16, 28, 208},
							[]any{alSym("b"), ".Lj"},
							[]any{alSym("lbl"), ".Lh"},
						},
						append(
							hnd,
							[]any{
								[]any{alSym("ldp-off"), 20, 19, 29, -3},
								[]any{alSym("ldp-off"), 22, 21, 29, -5},
								[]any{alSym("ldp-off"), 24, 23, 29, -7},
								[]any{alSym("ldur-x"), 25, 29, -72},
								[]any{alSym("ldp-d-off"), 9, 8, 29, -11},
								[]any{alSym("ldp-d-off"), 11, 10, 29, -13},
								[]any{alSym("ldp-d-off"), 13, 12, 29, -15},
								[]any{alSym("ldp-d-off"), 15, 14, 29, -17},
								[]any{alSym("lbl"), ".Lj"},
								[]any{alSym("mov-rr"), 31, 29},
								[]any{alSym("ldp-post"), 29, 30, 31, 2},
								[]any{alSym("ret")},
								[]any{alSym("lbl"), ".Lf"},
								[]any{alSym("bl"), "rt_err_catch_depth"},
								[]any{alSym("brk"), 0},
							},
						),
					),
				),
			),
		),
	)
}

// Build a small framed function that installs a catch record with handler `.Lh` and then runs `tail-insts`.
// local
func xavA64W6InstallThen(fname string, tailInsts []any) []any {
	return xavA64Dump(
		fname,
		append(
			[]any{[]any{alSym("lbl"), fname}},
			append(
				[]any{
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("add-i12"), 0, 28, 15},
					[]any{alSym("add-i"), 0, 0, 1952},
					[]any{alSym("cmp-r"), 2, 0},
					[]any{alSym("bcond"), "cs", ".Lh"},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("adr-lbl"), 0, ".Lh"},
					[]any{alSym("str-x"), 0, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
				},
				append(
					tailInsts,
					[]any{
						[]any{alSym("lbl"), ".Lh"},
						[]any{alSym("mov-rr"), 31, 29},
						[]any{alSym("ldp-post"), 29, 30, 31, 2},
						[]any{alSym("ret")},
					},
				),
			),
		),
	)
}

// Negative W6 fixtures (catch handlers, bonus red team): a handler block entered only by the unwinder is verified with
// the unwind-entry state, record fields change only through the exact catch-enter sequence, an installed record pins
// the frame (no ret, tail exit or inline unwind tail), and every potential throw needs a known handler stack.
// local
func xavA64NegW6CatchCases() []any {
	return []any{
		[]any{
			"a64-neg-w6-handler-x18",
			true,
			xavA64W6CatchFn(
				"xfn_w6e1",
				[]any{[]any{alSym("bl"), "rt_b_car"}},
				[]any{[]any{alSym("movz"), 18, 0, 0}},
			),
			"forbidden write to platform register x18",
		},
		[]any{
			"a64-neg-w6-handler-private-tc",
			true,
			xavA64W6CatchFn(
				"xfn_w6e2",
				[]any{[]any{alSym("bl"), "rt_b_car"}},
				[]any{[]any{alSym("str-x"), 0, 28, 504}},
			),
			"forbidden write to private TC slot [x28 + 504]",
		},
		[]any{
			"a64-neg-w6-handler-below-sp",
			true,
			xavA64W6CatchFn(
				"xfn_w6e3",
				[]any{[]any{alSym("bl"), "rt_b_car"}},
				[]any{[]any{alSym("stur-x"), 0, 31, -16}},
			),
			"write below stack pointer sp",
		},
		[]any{
			"a64-neg-w6-handler-save-overwritten",
			true,
			xavA64W6CatchFn(
				"xfn_w6e4",
				[]any{[]any{alSym("stur-x"), 0, 29, -16}, []any{alSym("bl"), "rt_b_car"}},
				nil,
			),
			"ret with unrestored callee-saved register(s) mask=1",
		},
		[]any{
			"a64-neg-w6-handler-rewritten",
			true,
			xavA64W6CatchFn(
				"xfn_w6e5",
				[]any{
					[]any{alSym("add-i12"), 3, 28, 2},
					[]any{alSym("add-i"), 3, 3, 512},
					[]any{alSym("adr-lbl"), 0, ".Lj"},
					[]any{alSym("str-x"), 0, 3, 24},
					[]any{alSym("bl"), "rt_b_car"},
				},
				nil,
			),
			"catch record field store outside the verified catch-enter sequence",
		},
		[]any{
			"a64-neg-w6-record-sp-rewritten",
			true,
			xavA64W6CatchFn(
				"xfn_w6e6",
				[]any{
					[]any{alSym("sub-i"), 0, 31, 16},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("bl"), "rt_b_car"},
				},
				nil,
			),
			"forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-w6-throw-above-record-sp",
			true,
			xavA64W6CatchFn(
				"xfn_w6e7",
				[]any{
					[]any{alSym("add-i"), 31, 31, 16},
					[]any{alSym("bl"), "rt_b_car"},
					[]any{alSym("sub-i"), 31, 31, 16},
				},
				nil,
			),
			"potential throw outside the frame of its installed catch record",
		},
		[]any{
			"a64-neg-w6-handler-stack-unknown",
			true,
			xavA64W6CatchFn(
				"xfn_w6e8",
				[]any{
					[]any{alSym("ldr-x"), 5, 28, 208},
					[]any{alSym("str-x"), 5, 28, 208},
					[]any{alSym("bl"), "rt_b_car"},
				},
				nil,
			),
			"potential throw with an unknown catch handler stack",
		},
		[]any{
			"a64-neg-w6-ret-record-installed",
			true,
			xavA64W6InstallThen(
				"xfn_w6e9",
				[]any{
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"ret with own catch record still installed",
		},
		[]any{
			"a64-neg-w6-tail-record-installed",
			nil,
			xavA64W6InstallThen(
				"xfn_w6e10",
				[]any{
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("b"), "xfn:other"},
				},
			),
			"tail branch to xfn:other with own catch record still installed",
		},
		[]any{
			"a64-neg-w6-unwind-tail-record-installed",
			true,
			xavA64W6InstallThen(
				"xfn_w6e11",
				[]any{
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("cbz"), 9, "rt_unwind_return"},
					[]any{alSym("ldr-x"), 29, 9, 8},
					[]any{alSym("ldr-x"), 16, 9, 16},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ldr-x"), 16, 9, 24},
					[]any{alSym("br"), 16},
				},
			),
			"catch unwind tail with own catch record still installed",
		},
		[]any{
			"a64-neg-w6-handler-stack-merge",
			true,
			xavA64W6InstallThen(
				"xfn_w6e12",
				[]any{
					[]any{alSym("cbz"), 3, ".Lm"},
					[]any{alSym("ldr-x"), 16, 28, 208},
					[]any{alSym("ldr-x"), 16, 16, 0},
					[]any{alSym("str-x"), 16, 28, 208},
					[]any{alSym("lbl"), ".Lm"},
					[]any{alSym("nop")},
				},
			),
			"catch handler stack mismatch at CFG merge",
		},
		[]any{
			"a64-neg-w6-catch-enter-reordered",
			true,
			xavA64Dump(
				"xfn_w6e13",
				[]any{
					[]any{alSym("lbl"), "xfn_w6e13"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("add-i12"), 0, 28, 15},
					[]any{alSym("add-i"), 0, 0, 1952},
					[]any{alSym("cmp-r"), 2, 0},
					[]any{alSym("bcond"), "cs", ".Lh"},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("adr-lbl"), 3, ".Lh"},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("str-x"), 3, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
					[]any{alSym("lbl"), ".Lh"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"catch record field store outside the verified catch-enter sequence",
		},
		[]any{
			"a64-neg-w6-catch-enter-frameless",
			true,
			xavA64Dump(
				"xfn_w6e14",
				[]any{
					[]any{alSym("lbl"), "xfn_w6e14"},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("add-i12"), 0, 28, 15},
					[]any{alSym("add-i"), 0, 0, 1952},
					[]any{alSym("cmp-r"), 2, 0},
					[]any{alSym("bcond"), "cs", ".Lh"},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("adr-lbl"), 0, ".Lh"},
					[]any{alSym("str-x"), 0, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
					[]any{alSym("ldr-x"), 16, 28, 208},
					[]any{alSym("ldr-x"), 16, 16, 0},
					[]any{alSym("str-x"), 16, 28, 208},
					[]any{alSym("lbl"), ".Lh"},
					[]any{alSym("ret")},
				},
			),
			"catch record installed outside an active x29 frame",
		},
		[]any{
			"a64-neg-w6-paired-catch-enter-alias",
			true,
			xavA64Dump(
				"xfn_w6e15",
				[]any{
					[]any{alSym("lbl"), "xfn_w6e15"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("add-i12"), 0, 28, 15},
					[]any{alSym("add-i"), 0, 0, 1952},
					[]any{alSym("cmp-r"), 2, 0},
					[]any{alSym("bcond"), "cs", ".Lh"},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("adr-lbl"), 0, ".Lh"},
					[]any{alSym("stp-off"), 0, 0, 2, 2},
					[]any{alSym("str-x"), 2, 28, 208},
					[]any{alSym("lbl"), ".Lh"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"catch record field store outside the verified catch-enter sequence",
		},
	}
}

// Build a framed function (32-byte locals) running `body`; used by the review fixtures.
// local
func xavA64W6Framed(fname string, body []any) []any {
	return xavA64Dump(
		fname,
		append(
			[]any{
				[]any{alSym("lbl"), fname},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
				[]any{alSym("sub-i"), 31, 31, 32},
			},
			append(
				body,
				[]any{
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		),
	)
}

// Negative W6 fixtures (independent review of the W6 hardening): register-offset index operands, static-address taint
// laundered through stack/TC words or FP registers, and catch records re-installed while live or built from a stale top.
// local
func xavA64NegW6ReviewCases() []any {
	return []any{
		[]any{
			"a64-neg-w6-rv-ldr-rx-frame-index",
			true,
			xavA64W6CloCall(
				"xfn_w6f1",
				[]any{
					[]any{alSym("movz"), 2, 4, 0},
					[]any{alSym("movk"), 2, 4096, 1},
					[]any{alSym("stur-x"), 2, 29, -16},
					[]any{alSym("movz"), 1, 65520, 0},
					[]any{alSym("movk"), 1, 65535, 1},
					[]any{alSym("movk"), 1, 65535, 2},
					[]any{alSym("movk"), 1, 65535, 3},
					[]any{alSym("ldr-rx"), 0, 1, 29, 0},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-rv-ldr-rx-tc-index",
			true,
			xavA64W6CloCall(
				"xfn_w6f2",
				[]any{
					[]any{alSym("movz"), 2, 4, 0},
					[]any{alSym("movk"), 2, 4096, 1},
					[]any{alSym("str-x"), 2, 28, 512},
					[]any{alSym("movz"), 1, 512, 0},
					[]any{alSym("ldr-rx"), 0, 1, 28, 0},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-rv-ldr-rx-static-index",
			true,
			xavA64W6CloCall(
				"xfn_w6f3",
				[]any{
					[]any{alSym("adr-lbl-add"), 1, "xstr_7", 2},
					[]any{alSym("movz"), 2, 6, 0},
					[]any{alSym("ldr-rx"), 0, 2, 1, 0},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-rv-str-rx-frame-index",
			true,
			xavA64W6Framed(
				"xfn_w6f4",
				[]any{[]any{alSym("movz"), 1, 40, 0}, []any{alSym("str-rx"), 0, 1, 29, 0}},
			),
			"forbidden indexed store with frame/stack/TC index x29",
		},
		[]any{
			"a64-neg-w6-rv-str-rx-tc-index",
			true,
			xavA64Dump(
				"xfn_w6f5",
				[]any{
					[]any{alSym("lbl"), "xfn_w6f5"},
					[]any{alSym("movz"), 1, 504, 0},
					[]any{alSym("str-rx"), 0, 1, 28, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden indexed store with frame/stack/TC index x28",
		},
		[]any{
			"a64-neg-w6-rv-str-rx-stack-index",
			true,
			xavA64W6Framed(
				"xfn_w6f6",
				[]any{
					[]any{alSym("mov-rr"), 2, 31},
					[]any{alSym("movz"), 1, 48, 0},
					[]any{alSym("str-rw"), 0, 1, 2, 0},
				},
			),
			"forbidden indexed store with frame/stack/TC index x2",
		},
		[]any{
			"a64-neg-w6-rv-str-rx-static-index",
			true,
			xavA64Dump(
				"xfn_w6f7",
				[]any{
					[]any{alSym("lbl"), "xfn_w6f7"},
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("movz"), 2, 0, 0},
					[]any{alSym("str-rx"), 0, 2, 1, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x1",
		},
		[]any{
			"a64-neg-w6-rv-sa-stack-spill",
			true,
			xavA64W6Framed(
				"xfn_w6f8",
				[]any{
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("stur-x"), 1, 29, -16},
					[]any{alSym("ldur-x"), 2, 29, -16},
					[]any{alSym("str-x"), 0, 2, 0},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-tc-spill",
			true,
			xavA64Dump(
				"xfn_w6f9",
				[]any{
					[]any{alSym("lbl"), "xfn_w6f9"},
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("str-x"), 1, 28, 512},
					[]any{alSym("ldr-x"), 2, 28, 512},
					[]any{alSym("str-x"), 0, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-partial-spill",
			true,
			xavA64W6Framed(
				"xfn_w6f10",
				[]any{
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("stur-x"), 1, 29, -16},
					[]any{alSym("stur-w"), 3, 29, -16},
					[]any{alSym("ldur-x"), 2, 29, -16},
					[]any{alSym("str-x"), 0, 2, 0},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-below-sp",
			true,
			xavA64W6Framed(
				"xfn_w6f11",
				[]any{
					[]any{alSym("stp-pre"), 3, 4, 31, -2},
					[]any{alSym("ldp-post"), 3, 4, 31, 2},
					[]any{alSym("ldur-x"), 2, 31, -16},
					[]any{alSym("str-x"), 0, 2, 0},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-fmov",
			true,
			xavA64Dump(
				"xfn_w6f12",
				[]any{
					[]any{alSym("lbl"), "xfn_w6f12"},
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("fmov-dx"), 0, 1},
					[]any{alSym("fmov-xd"), 2, 0},
					[]any{alSym("str-x"), 0, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-scvtf",
			true,
			xavA64Dump(
				"xfn_w6f13",
				[]any{
					[]any{alSym("lbl"), "xfn_w6f13"},
					[]any{alSym("adr-lbl"), 1, "xclo_w6"},
					[]any{alSym("scvtf-dx"), 0, 1},
					[]any{alSym("fadd-d"), 3, 0, 4},
					[]any{alSym("fcvtzs-xd"), 2, 3},
					[]any{alSym("str-x"), 0, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-fp-reload",
			true,
			xavA64W6Framed(
				"xfn_w6f14",
				[]any{
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("stur-x"), 1, 29, -16},
					[]any{alSym("ldur-d"), 0, 29, -16},
					[]any{alSym("fmov-xd"), 2, 0},
					[]any{alSym("str-x"), 0, 2, 0},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-fp-spill",
			true,
			xavA64W6Framed(
				"xfn_w6f21",
				[]any{
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("fmov-dx"), 0, 1},
					[]any{alSym("stur-d"), 0, 29, -16},
					[]any{alSym("ldur-x"), 2, 29, -16},
					[]any{alSym("str-x"), 0, 2, 0},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-neon-lane",
			true,
			xavA64Dump(
				"xfn_w6f22",
				[]any{
					[]any{alSym("lbl"), "xfn_w6f22"},
					[]any{alSym("adr-lbl"), 1, "xjtbl_w6"},
					[]any{alSym("v-dup-gpr"), alSym("d2"), 0, 1},
					[]any{alSym("v-umov-d"), 2, 0, 1},
					[]any{alSym("str-x"), 0, 2, 0},
					[]any{alSym("ret")},
				},
			),
			"forbidden store through static code/data label address x2",
		},
		[]any{
			"a64-neg-w6-rv-sa-spill-static-load",
			true,
			xavA64W6CloCall(
				"xfn_w6f15",
				[]any{
					[]any{alSym("adr-lbl-add"), 1, "xstr_7", 2},
					[]any{alSym("stur-x"), 1, 29, -16},
					[]any{alSym("ldur-x"), 2, 29, -16},
					[]any{alSym("ldur-x"), 0, 2, 6},
				},
			),
			"unvalidated indirect call blr x16",
		},
		[]any{
			"a64-neg-w6-rv-reinstall-initial-frame",
			true,
			xavA64W6Framed(
				"xfn_w6f16",
				[]any{
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("cbz"), 1, ".Li"},
					[]any{alSym("b"), ".Lo"},
					[]any{alSym("lbl"), ".Li"},
					[]any{alSym("add-i12"), 2, 28, 2},
					[]any{alSym("add-i"), 2, 2, 512},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("adr-lbl"), 0, ".Lo"},
					[]any{alSym("str-x"), 0, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
					[]any{alSym("ldr-x"), 5, 28, 208},
					[]any{alSym("add-i12"), 3, 28, 2},
					[]any{alSym("add-i"), 3, 3, 512},
					[]any{alSym("stp-off"), 5, 29, 3, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 3, 16},
					[]any{alSym("adr-lbl"), 0, ".Lo"},
					[]any{alSym("str-x"), 0, 3, 24},
					[]any{alSym("str-x"), 3, 28, 208},
					[]any{alSym("lbl"), ".Lo"},
				},
			),
			"TC initial catch frame installed while the catch top may be non-null",
		},
		[]any{
			"a64-neg-w6-rv-reinstall-record",
			true,
			xavA64W6InstallThen(
				"xfn_w6f17",
				[]any{
					[]any{alSym("ldr-x"), 5, 28, 208},
					[]any{alSym("stp-off"), 5, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("adr-lbl"), 0, ".Lh"},
					[]any{alSym("str-x"), 0, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
				},
			),
			"forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-w6-rv-record-stale-top",
			true,
			xavA64W6InstallThen(
				"xfn_w6f18",
				[]any{
					[]any{alSym("add-i"), 3, 1, 32},
					[]any{alSym("movz"), 12, 63392, 0},
					[]any{alSym("add-r"), 11, 28, 12},
					[]any{alSym("cmp-r"), 3, 11},
					[]any{alSym("bcond"), "cs", "rt_err_catch_depth"},
					[]any{alSym("stp-off"), 1, 29, 3, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 3, 16},
					[]any{alSym("adr-lbl"), 0, ".Lh"},
					[]any{alSym("str-x"), 0, 3, 24},
					[]any{alSym("str-x"), 3, 28, 208},
				},
			),
			"forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-w6-rv-record-from-link",
			true,
			xavA64W6Framed(
				"xfn_w6f19",
				[]any{
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("ldr-x"), 4, 1, 0},
					[]any{alSym("add-i"), 2, 4, 32},
					[]any{alSym("movz"), 12, 63392, 0},
					[]any{alSym("add-r"), 11, 28, 12},
					[]any{alSym("cmp-r"), 2, 11},
					[]any{alSym("bcond"), "cs", ".Lo"},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("adr-lbl"), 0, ".Lo"},
					[]any{alSym("str-x"), 0, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
					[]any{alSym("lbl"), ".Lo"},
				},
			),
			"forbidden store escaping TC/frame/stack pointer to memory",
		},
		[]any{
			"a64-neg-w6-rv-initial-frame-after-call",
			true,
			xavA64W6Framed(
				"xfn_w6f20",
				[]any{
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("cbz"), 1, ".Li"},
					[]any{alSym("b"), ".Lo"},
					[]any{alSym("lbl"), ".Li"},
					[]any{alSym("bl"), "rt_b_car"},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("add-i12"), 2, 28, 2},
					[]any{alSym("add-i"), 2, 2, 512},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("str-x"), 0, 2, 16},
					[]any{alSym("adr-lbl"), 0, ".Lo"},
					[]any{alSym("str-x"), 0, 2, 24},
					[]any{alSym("str-x"), 2, 28, 208},
					[]any{alSym("lbl"), ".Lo"},
				},
			),
			"TC initial catch frame installed while the catch top may be non-null",
		},
		[]any{
			"a64-neg-w6-rv-unwind-sa-gpr",
			true,
			xavA64W6CatchFn(
				"xfn_w6f21",
				[]any{
					[]any{alSym("adr-lbl"), 19, "xjtbl_w6"},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("mov-rr"), 1, 31},
					[]any{alSym("bl"), "rt_b_error"},
				},
				[]any{[]any{alSym("str-x"), 0, 19, 0}},
			),
			"forbidden store through static code/data label address x19",
		},
		[]any{
			"a64-neg-w6-rv-unwind-sa-fp",
			true,
			xavA64W6CatchFn(
				"xfn_w6f22",
				[]any{
					[]any{alSym("adr-lbl"), 0, "xjtbl_w6"},
					[]any{alSym("fmov-dx"), 8, 0},
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("mov-rr"), 1, 31},
					[]any{alSym("bl"), "rt_b_error"},
				},
				[]any{[]any{alSym("fmov-xd"), 1, 8}, []any{alSym("str-x"), 0, 1, 0}},
			),
			"forbidden store through static code/data label address x1",
		},
	}
}

// Positive W6 fixtures: real closure provenance shapes (spill/reload across a call, static closure, csel with nil,
// TC extra argument, verified rt_tail_guard / rt_alloc_clo / rt_b_funcall uses), d8..d15 save/restore, and the
// fused multi-value catch-return unwind tail (A8).
// local
func xavA64W6PosCases() []any {
	return []any{
		[]any{
			"a64-pos-w6-a7-spill-reload",
			true,
			xavA64W6CloCall(
				"xfn_w6p1",
				[]any{
					[]any{alSym("stur-x"), 0, 29, -16},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldur-x"), 0, 29, -16},
				},
			),
		},
		[]any{
			"a64-pos-w6-a7-static-clo",
			true,
			xavA64W6CloCall("xfn_w6p2", []any{[]any{alSym("adr-lbl-add"), 0, "xclo_w6p2", 4}}),
		},
		[]any{
			"a64-pos-w6-a7-csel-nil",
			true,
			xavA64W6CloCall(
				"xfn_w6p3",
				[]any{[]any{alSym("movz"), 16, 7, 0}, []any{alSym("csel"), 0, 0, 16, "gt"}},
			),
		},
		[]any{
			"a64-pos-w6-a7-tc-extra-arg",
			true,
			xavA64W6CloCall("xfn_w6p4", []any{[]any{alSym("ldr-x"), 0, 28, 512}}),
		},
		[]any{
			"a64-pos-w6-a7-call-result",
			true,
			xavA64W6CloCall("xfn_w6p5", []any{[]any{alSym("bl"), "rt_b_car"}}),
		},
		[]any{
			"a64-pos-w6-a7-tail-guard-entry",
			true,
			xavA64W6TailGuard("xfn_w6p6", []any{[]any{alSym("adr-lbl"), 10, "xfn_w6sib"}}),
		},
		[]any{
			"a64-pos-w6-a7-tail-guard-clo",
			true,
			xavA64W6TailGuard(
				"xfn_w6p7",
				[]any{
					[]any{alSym("and-bm"), 17, 0, 0, 2},
					[]any{alSym("cmp-i"), 17, 4},
					[]any{alSym("bcond"), "ne", "rt_err_notfn"},
					[]any{alSym("mov-rr"), 9, 0},
					[]any{alSym("ldur-x"), 10, 9, 4},
				},
			),
		},
		[]any{
			"a64-pos-w6-a7-alloc-clo",
			true,
			xavA64Dump2(
				"xfn_w6p8",
				[]any{
					[]any{alSym("lbl"), "xfn_w6p8"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("adr-lbl"), 0, "xfn_w6sib"},
					[]any{alSym("movz"), 1, 1, 0},
					[]any{alSym("movz"), 2, 1, 0},
					[]any{alSym("movz"), 3, 7, 0},
					[]any{alSym("bl"), "rt_alloc_clo"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w6-a7-funcall-argv",
			true,
			xavA64Dump(
				"xfn_w6p9",
				[]any{
					[]any{alSym("lbl"), "xfn_w6p9"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stur-x"), 0, 29, -16},
					[]any{alSym("movz"), 0, 1, 0},
					[]any{alSym("sub-i"), 1, 29, 16},
					[]any{alSym("bl"), "rt_b_funcall"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w6-a6-pair-save-restore",
			true,
			xavA64Dump(
				"xfn_w6p10",
				[]any{
					[]any{alSym("lbl"), "xfn_w6p10"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("stp-d-off"), 9, 8, 29, -2},
					[]any{alSym("fmov-dx"), 8, 0},
					[]any{alSym("fadd-d"), 9, 8, 8},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("ldp-d-off"), 9, 8, 29, -2},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w6-a6-q-save-restore",
			true,
			xavA64Dump(
				"xfn_w6p11",
				[]any{
					[]any{alSym("lbl"), "xfn_w6p11"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("str-q"), 8, 31, 0},
					[]any{alSym("v-add"), alSym("s4"), 8, 0, 1},
					[]any{alSym("v-dup-elt"), alSym("s4"), 8, 8, 0},
					[]any{alSym("ldr-q"), 8, 31, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-w6-rv-literal-spill-across-call",
			true,
			xavA64W6Framed(
				"xfn_w6p15",
				[]any{
					[]any{alSym("adr-lbl-add"), 0, "xstr_7", 2},
					[]any{alSym("stur-x"), 0, 29, -16},
					[]any{alSym("bl"), "rt_b_car"},
					[]any{alSym("ldur-x"), 0, 29, -16},
					[]any{alSym("movz"), 1, 7, 0},
					[]any{alSym("bl"), "rt_b_cons"},
				},
			),
		},
		[]any{
			"a64-pos-w6-rv-ldr-rx-heap",
			true,
			xavA64W6CloCall("xfn_w6p16", []any{[]any{alSym("ldr-rx"), 0, 1, 2, 1}}),
		},
		[]any{
			"a64-pos-w6-rv-static-f64-scvtf",
			true,
			xavA64W6Framed(
				"xfn_w6p18",
				[]any{
					[]any{alSym("adr-lbl-add"), 0, "xba_df64_1", 5},
					[]any{alSym("tst-bm"), 0, 0, 2},
					[]any{alSym("bcond"), "ne", ".Lz"},
					[]any{alSym("sbfm"), 0, 0, 3, 63},
					[]any{alSym("scvtf-dx"), 0, 0},
					[]any{alSym("fmov-dd"), 1, 0},
					[]any{alSym("lbl"), ".Lz"},
				},
			),
		},
		[]any{
			"a64-pos-w6-rv-str-rx-heap",
			true,
			xavA64Dump(
				"xfn_w6p17",
				[]any{[]any{alSym("lbl"), "xfn_w6p17"}, []any{alSym("str-rx"), 3, 1, 2, 1}, []any{alSym("ret")}},
			),
		},
		[]any{
			"a64-pos-w6-catch-fn-call",
			true,
			xavA64W6CatchFn("xfn_w6p13", []any{[]any{alSym("bl"), "rt_b_car"}}, nil),
		},
		[]any{
			"a64-pos-w6-catch-fn-throw",
			true,
			xavA64W6CatchFn(
				"xfn_w6p14",
				[]any{
					[]any{alSym("movz"), 0, 0, 0},
					[]any{alSym("mov-rr"), 1, 31},
					[]any{alSym("bl"), "rt_b_error"},
				},
				nil,
			),
		},
		[]any{
			"a64-pos-w6-a8-fused-mv-catch-ret",
			true,
			xavA64Dump(
				"xfn_w6p12",
				[]any{
					[]any{alSym("lbl"), "xfn_w6p12"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("ldr-x"), 9, 28, 208},
					[]any{alSym("cbz"), 9, "rt_unwind_return"},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("str-x"), 16, 28, 216},
					[]any{alSym("ldr-x"), 16, 9, 8},
					[]any{alSym("str-x"), 16, 28, 224},
					[]any{alSym("ldr-x"), 16, 9, 0},
					[]any{alSym("str-x"), 16, 28, 208},
					[]any{alSym("ldp-off"), 29, 16, 9, 1},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ldr-x"), 16, 9, 24},
					[]any{alSym("br"), 16},
				},
			),
		},
		[]any{
			"a64-pos-w6-catch-enter-paired-5",
			true,
			xavA64Dump(
				"xfn_w6p19",
				[]any{
					[]any{alSym("lbl"), "xfn_w6p19"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 144},
					[]any{alSym("stp-off"), 20, 19, 29, -3},
					[]any{alSym("stp-off"), 22, 21, 29, -5},
					[]any{alSym("stp-off"), 24, 23, 29, -7},
					[]any{alSym("stur-x"), 25, 29, -72},
					[]any{alSym("stp-d-off"), 9, 8, 29, -11},
					[]any{alSym("stp-d-off"), 11, 10, 29, -13},
					[]any{alSym("stp-d-off"), 13, 12, 29, -15},
					[]any{alSym("stp-d-off"), 15, 14, 29, -17},
					[]any{alSym("ldr-x"), 1, 28, 208},
					[]any{alSym("cbz"), 1, ".Lz"},
					[]any{alSym("add-i"), 2, 1, 32},
					[]any{alSym("add-i12"), 0, 28, 15},
					[]any{alSym("add-i"), 0, 0, 1952},
					[]any{alSym("cmp-r"), 2, 0},
					[]any{alSym("bcond"), "cs", "rt_err_catch_depth"},
					[]any{alSym("b"), ".Lg"},
					[]any{alSym("lbl"), ".Lz"},
					[]any{alSym("add-i12"), 2, 28, 2},
					[]any{alSym("add-i"), 2, 2, 512},
					[]any{alSym("lbl"), ".Lg"},
					[]any{alSym("stp-off"), 1, 29, 2, 0},
					[]any{alSym("mov-rr"), 0, 31},
					[]any{alSym("adr-lbl"), 16, ".Lh"},
					[]any{alSym("stp-off"), 0, 16, 2, 2},
					[]any{alSym("str-x"), 2, 28, 208},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("bl"), "rt_b_car"},
					[]any{alSym("ldr-x"), 16, 28, 208},
					[]any{alSym("ldr-x"), 16, 16, 0},
					[]any{alSym("str-x"), 16, 28, 208},
					[]any{alSym("b"), ".Ld"},
					[]any{alSym("lbl"), ".Lh"},
					[]any{alSym("ldp-off"), 20, 19, 29, -3},
					[]any{alSym("ldp-off"), 22, 21, 29, -5},
					[]any{alSym("ldp-off"), 24, 23, 29, -7},
					[]any{alSym("ldur-x"), 25, 29, -72},
					[]any{alSym("ldp-d-off"), 9, 8, 29, -11},
					[]any{alSym("ldp-d-off"), 11, 10, 29, -13},
					[]any{alSym("ldp-d-off"), 13, 12, 29, -15},
					[]any{alSym("ldp-d-off"), 15, 14, 29, -17},
					[]any{alSym("lbl"), ".Ld"},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-vec-sub-bitwise-ishld",
			true,
			xavA64Dump(
				"xfn_w7p1",
				[]any{
					[]any{alSym("lbl"), "xfn_w7p1"},
					[]any{alSym("v-sub"), alSym("d2"), 0, 1, 2},
					[]any{alSym("v-fsub"), alSym("d2"), 3, 0, 1},
					[]any{alSym("v-fsub"), alSym("s4"), 4, 2, 3},
					[]any{alSym("v-and"), alSym("b16"), 5, 0, 1},
					[]any{alSym("v-eor"), alSym("b16"), 6, 5, 2},
					[]any{alSym("v-eor"), 7, 6, 3},
					[]any{alSym("dmb-ishld")},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-vec-sub-d8-save-restore",
			true,
			xavA64Dump(
				"xfn_w7p2",
				[]any{
					[]any{alSym("lbl"), "xfn_w7p2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("str-q"), 8, 31, 0},
					[]any{alSym("v-fsub"), alSym("d2"), 8, 0, 1},
					[]any{alSym("v-eor"), 8, 8, 2},
					[]any{alSym("ldr-q"), 8, 31, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-cmp-ne-fallthrough-staged-err",
			true,
			xavA64Dump(
				"xfn_a64_ne_ub1",
				[]any{
					[]any{alSym("lbl"), "xfn_a64_ne_ub1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 16},
					[]any{alSym("movz"), 16, 7, 0},
					[]any{alSym("stur-x"), 16, 29, -16},
					[]any{alSym("cmp-i"), 0, 1},
					[]any{alSym("bcond"), "ne", ".Lskip"},
					[]any{alSym("sub-i"), 1, 29, 16},
					[]any{alSym("bl"), "rt_b_error"},
					[]any{alSym("lbl"), ".Lskip"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
	}
}

// Negative AArch64 MIR fixtures for v-sub/v-fsub/v-and/v-eor operand validation, d8..d15 saves, and fsa-m taint.
// local
func xavA64NegVecCases() []any {
	return []any{
		[]any{
			"a64-neg-v-fsub-bad-arr",
			nil,
			xavA64Dump(
				"xfn_w7n1",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n1"},
					[]any{alSym("v-fsub"), alSym("b16"), 0, 1, 2},
					[]any{alSym("ret")},
				},
			),
			"invalid NEON 3-reg",
		},
		[]any{
			"a64-neg-v-and-bad-arr",
			nil,
			xavA64Dump(
				"xfn_w7n2",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n2"},
					[]any{alSym("v-and"), alSym("s4"), 0, 1, 2},
					[]any{alSym("ret")},
				},
			),
			"invalid NEON 3-reg",
		},
		[]any{
			"a64-neg-v-eor-bad-arr",
			nil,
			xavA64Dump(
				"xfn_w7n3",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n3"},
					[]any{alSym("v-eor"), alSym("d2"), 0, 1, 2},
					[]any{alSym("ret")},
				},
			),
			"invalid NEON v-eor",
		},
		[]any{
			"a64-neg-v-eor-4arg-bad-reg",
			nil,
			xavA64Dump(
				"xfn_w7n4",
				[]any{[]any{alSym("lbl"), "xfn_w7n4"}, []any{alSym("v-eor"), 32, 0, 1}, []any{alSym("ret")}},
			),
			"invalid NEON v-eor",
		},
		[]any{
			"a64-neg-v-sub-bad-reg",
			nil,
			xavA64Dump(
				"xfn_w7n5",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n5"},
					[]any{alSym("v-sub"), alSym("d2"), 32, 0, 1},
					[]any{alSym("ret")},
				},
			),
			"invalid NEON 3-reg",
		},
		[]any{
			"a64-neg-v-fsub-d8-clobber",
			nil,
			xavA64Dump(
				"xfn_w7n6",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n6"},
					[]any{alSym("v-fsub"), alSym("d2"), 8, 0, 1},
					[]any{alSym("ret")},
				},
			),
			"callee-saved",
		},
		[]any{
			"a64-neg-v-sub-d9-clobber",
			nil,
			xavA64Dump(
				"xfn_w7n7",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n7"},
					[]any{alSym("v-sub"), alSym("s4"), 9, 0, 1},
					[]any{alSym("ret")},
				},
			),
			"callee-saved",
		},
		[]any{
			"a64-neg-v-and-d10-clobber",
			nil,
			xavA64Dump(
				"xfn_w7n8",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n8"},
					[]any{alSym("v-and"), alSym("b16"), 10, 0, 1},
					[]any{alSym("ret")},
				},
			),
			"callee-saved",
		},
		[]any{
			"a64-neg-v-eor-5arg-d11-clobber",
			nil,
			xavA64Dump(
				"xfn_w7n9",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n9"},
					[]any{alSym("v-eor"), alSym("b16"), 11, 0, 1},
					[]any{alSym("ret")},
				},
			),
			"callee-saved",
		},
		[]any{
			"a64-neg-v-eor-4arg-d12-clobber",
			nil,
			xavA64Dump(
				"xfn_w7n10",
				[]any{[]any{alSym("lbl"), "xfn_w7n10"}, []any{alSym("v-eor"), 12, 0, 1}, []any{alSym("ret")}},
			),
			"callee-saved",
		},
		[]any{
			"a64-neg-v-eor-4arg-fsa-launder",
			nil,
			xavA64Dump(
				"xfn_w7n11",
				[]any{
					[]any{alSym("lbl"), "xfn_w7n11"},
					[]any{alSym("adr-lbl"), 0, "xglb_secret"},
					[]any{alSym("fmov-dx"), 0, 0},
					[]any{alSym("v-eor"), 1, 0, 2},
					[]any{alSym("fmov-xd"), 3, 1},
					[]any{alSym("str-x"), 4, 3, 0},
					[]any{alSym("ret")},
				},
			),
			"static code/data label",
		},
	}
}

// Positive AArch64 fixtures for R1074: jump-table `mov-rr` copy `ubnd`, GC stack-slot in-place `and-bm` tag-tests,
// and callee-saved `x19` `k48` discriminant propagation across `bl`.
func xavA64PosR1074Cases() []any {
	sink := []any{
		[]any{alSym("lbl"), "xfn_r1074s"},
		[]any{alSym("movz"), 5, 7, 0},
		[]any{alSym("stur-x"), 5, 0, -2},
		[]any{alSym("movz"), 0, 7, 0},
		[]any{alSym("ret")},
	}
	hlp := []any{
		[]any{alSym("lbl"), "xfn_r1074h"},
		[]any{alSym("adr-lbl-add"), 0, "xstr_7", 2},
		[]any{alSym("ret")},
	}
	return []any{
		[]any{
			"a64-pos-r1074-jtbl-mov-rr-copy-ubnd",
			nil,
			xavA64JtblDump(
				"xfn_r1074jp",
				[]any{
					[]any{alSym("lbl"), "xfn_r1074jp"},
					[]any{alSym("sbfm"), 16, 0, 3, 63},
					[]any{alSym("mov-rr"), 17, 16},
					[]any{alSym("cmp-i"), 16, 2},
					[]any{alSym("bcond"), "cs", "xjtd_r1074"},
					[]any{alSym("adr-lbl"), 16, "xjtbl_r1074"},
					[]any{alSym("ldr-rx"), 16, 16, 17, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_r1074"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_r1074"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_r1074", "xjta_r1074", "xjtd_r1074"}},
			),
		},
		[]any{
			"a64-pos-r1074-gc-slot-andbm-cbnz",
			nil,
			xavA64CspTDump(
				"xfn_r1074gp1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r1074gp1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("stur-x"), 0, 29, -24},
					[]any{alSym("ldur-x"), 6, 29, -24},
					[]any{alSym("and-bm"), 6, 6, 0, 2},
					[]any{alSym("cbnz"), 6, ".Lno"},
					[]any{alSym("ldur-x"), 0, 29, -24},
					[]any{alSym("ubfm"), 2, 0, 62, 61},
					[]any{alSym("stur-x"), 2, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lno"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-r1074-gc-slot-andbm-cmp-bne",
			nil,
			xavA64CspTDump(
				"xfn_r1074gp2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r1074gp2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("stur-x"), 0, 29, -24},
					[]any{alSym("ldur-x"), 6, 29, -24},
					[]any{alSym("and-bm"), 6, 6, 0, 2},
					[]any{alSym("cmp-i"), 6, 0},
					[]any{alSym("bcond"), "ne", ".Lno"},
					[]any{alSym("ldur-x"), 0, 29, -24},
					[]any{alSym("ubfm"), 2, 0, 62, 61},
					[]any{alSym("stur-x"), 2, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lno"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
		},
		[]any{
			"a64-pos-r1074-sa-find-k48-x19-bl",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_r1074kp",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r1074kp"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("str-x"), 31, 28, 224},
							[]any{alSym("bl"), "xfn_r1074kg"},
							[]any{alSym("ldp-off"), 17, 16, 28, 27},
							[]any{alSym("cmp-r"), 16, 29},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("ccmp-i"), 17, 1, 4, "eq"},
							[]any{alSym("csel"), 1, 1, 16, "gt"},
							[]any{alSym("movz"), 16, 12096, 0},
							[]any{alSym("movk"), 16, 341, 1},
							[]any{alSym("cmp-r"), 0, 16},
							[]any{alSym("bcond"), "ne", ".Lskip"},
							[]any{alSym("mov-rr"), 0, 1},
							[]any{alSym("bl"), "xfn_r1074s"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_r1074kg",
						1,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r1074kg"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("movz"), 16, 1, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("cbz"), 0, ".Lok"},
							[]any{alSym("movz"), 19, 12104, 0},
							[]any{alSym("movk"), 19, 341, 1},
							[]any{alSym("bl"), "xfn_r1074h"},
							[]any{alSym("mov-rr"), 1, 0},
							[]any{alSym("mov-rr"), 0, 19},
							[]any{alSym("b"), ".Ltm"},
							[]any{alSym("lbl"), ".Lok"},
							[]any{alSym("movz"), 0, 12096, 0},
							[]any{alSym("movk"), 0, 341, 1},
							[]any{alSym("movz"), 1, 7, 0},
							[]any{alSym("lbl"), ".Ltm"},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("str-x"), 16, 28, 216},
							[]any{alSym("ldr-x"), 16, 29, 0},
							[]any{alSym("str-x"), 16, 28, 224},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{"xfn_r1074h", 0, 32, true, hlp},
					[]any{"xfn_r1074s", 0, 32, true, sink},
				},
			},
		},
	}
}

// Negative AArch64 fixtures for R1074: clobbered/OOB `mov-rr` jump-table copies, clobbered stack-slot/NZCV tag-tests,
// and caller-saved `x9` or non-GC-safe `x19` `k48` across `bl`.
func xavA64NegR1074Cases() []any {
	sink := []any{
		[]any{alSym("lbl"), "xfn_r1074sn"},
		[]any{alSym("movz"), 5, 7, 0},
		[]any{alSym("stur-x"), 5, 0, -2},
		[]any{alSym("movz"), 0, 7, 0},
		[]any{alSym("ret")},
	}
	hlp := []any{
		[]any{alSym("lbl"), "xfn_r1074hn"},
		[]any{alSym("adr-lbl-add"), 0, "xstr_7", 2},
		[]any{alSym("ret")},
	}
	return []any{
		[]any{
			"a64-neg-r1074-jtbl-mov-rr-clob",
			nil,
			xavA64JtblDump(
				"xfn_r1074jn1",
				[]any{
					[]any{alSym("lbl"), "xfn_r1074jn1"},
					[]any{alSym("sbfm"), 16, 0, 3, 63},
					[]any{alSym("mov-rr"), 17, 16},
					[]any{alSym("add-i"), 17, 17, 1},
					[]any{alSym("cmp-i"), 16, 2},
					[]any{alSym("bcond"), "cs", "xjtd_r1074n1"},
					[]any{alSym("adr-lbl"), 16, "xjtbl_r1074n1"},
					[]any{alSym("ldr-rx"), 16, 16, 17, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_r1074n1"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_r1074n1"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_r1074n1", "xjta_r1074n1", "xjtd_r1074n1"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"a64-neg-r1074-jtbl-mov-rr-oob",
			nil,
			xavA64JtblDump(
				"xfn_r1074jn2",
				[]any{
					[]any{alSym("lbl"), "xfn_r1074jn2"},
					[]any{alSym("sbfm"), 16, 0, 3, 63},
					[]any{alSym("mov-rr"), 17, 16},
					[]any{alSym("cmp-i"), 16, 3},
					[]any{alSym("bcond"), "cs", "xjtd_r1074n2"},
					[]any{alSym("adr-lbl"), 16, "xjtbl_r1074n2"},
					[]any{alSym("ldr-rx"), 16, 16, 17, 1},
					[]any{alSym("br"), 16},
					[]any{alSym("lbl"), "xjta_r1074n2"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "xjtd_r1074n2"},
					[]any{alSym("movz"), 0, 15, 0},
					[]any{alSym("ret")},
				},
				[]any{[]any{"xjtbl_r1074n2", "xjta_r1074n2", "xjtd_r1074n2"}},
			),
			"exceeds table span 2",
		},
		[]any{
			"a64-neg-r1074-gc-slot-andbm-clob-slot",
			nil,
			xavA64CspTDump(
				"xfn_r1074gn1",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r1074gn1"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("stur-x"), 0, 29, -24},
					[]any{alSym("ldur-x"), 6, 29, -24},
					[]any{alSym("and-bm"), 6, 6, 0, 2},
					[]any{alSym("stur-x"), 1, 29, -24},
					[]any{alSym("cbnz"), 6, ".Lno"},
					[]any{alSym("ldur-x"), 0, 29, -24},
					[]any{alSym("ubfm"), 2, 0, 62, 61},
					[]any{alSym("stur-x"), 2, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lno"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation",
		},
		[]any{
			"a64-neg-r1074-gc-slot-andbm-clob-flags",
			nil,
			xavA64CspTDump(
				"xfn_r1074gn2",
				2,
				[]any{
					[]any{alSym("lbl"), "xfn_r1074gn2"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("sub-i"), 31, 31, 32},
					[]any{alSym("movz"), 16, 2, 0},
					[]any{alSym("stp-off"), 19, 16, 29, -2},
					[]any{alSym("stur-x"), 0, 29, -24},
					[]any{alSym("ldur-x"), 6, 29, -24},
					[]any{alSym("and-bm"), 6, 6, 0, 2},
					[]any{alSym("cmp-i"), 6, 0},
					[]any{alSym("cmp-i"), 1, 0},
					[]any{alSym("bcond"), "ne", ".Lno"},
					[]any{alSym("ldur-x"), 0, 29, -24},
					[]any{alSym("ubfm"), 2, 0, 62, 61},
					[]any{alSym("stur-x"), 2, 29, -24},
					[]any{alSym("bl"), "rt_b_cons"},
					[]any{alSym("lbl"), ".Lno"},
					[]any{alSym("ldur-x"), 19, 29, -16},
					[]any{alSym("mov-rr"), 31, 29},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
			),
			"R1 violation",
		},
		[]any{
			"a64-neg-r1074-sa-find-k48-x9-bl",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_r1074kn1",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r1074kn1"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("str-x"), 31, 28, 224},
							[]any{alSym("bl"), "xfn_r1074kg1"},
							[]any{alSym("ldp-off"), 17, 16, 28, 27},
							[]any{alSym("cmp-r"), 16, 29},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("ccmp-i"), 17, 1, 4, "eq"},
							[]any{alSym("csel"), 1, 1, 16, "gt"},
							[]any{alSym("movz"), 16, 12096, 0},
							[]any{alSym("movk"), 16, 341, 1},
							[]any{alSym("cmp-r"), 0, 16},
							[]any{alSym("bcond"), "ne", ".Lskip"},
							[]any{alSym("mov-rr"), 0, 1},
							[]any{alSym("bl"), "xfn_r1074sn"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_r1074kg1",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r1074kg1"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("cbz"), 0, ".Lok"},
							[]any{alSym("movz"), 9, 12104, 0},
							[]any{alSym("movk"), 9, 341, 1},
							[]any{alSym("bl"), "xfn_r1074hn"},
							[]any{alSym("mov-rr"), 1, 0},
							[]any{alSym("mov-rr"), 0, 9},
							[]any{alSym("b"), ".Ltm"},
							[]any{alSym("lbl"), ".Lok"},
							[]any{alSym("movz"), 0, 12096, 0},
							[]any{alSym("movk"), 0, 341, 1},
							[]any{alSym("movz"), 1, 7, 0},
							[]any{alSym("lbl"), ".Ltm"},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("str-x"), 16, 28, 216},
							[]any{alSym("ldr-x"), 16, 29, 0},
							[]any{alSym("str-x"), 16, 28, 224},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{"xfn_r1074hn", 0, 32, true, hlp},
					[]any{"xfn_r1074sn", 0, 32, true, sink},
				},
			},
			"forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)",
		},
		[]any{
			"a64-neg-r1074-sa-find-k48-x19-tag1-bl",
			true,
			[]any{
				alSym("xa-air-a64-mir-dump"),
				"a64-test",
				nil,
				nil,
				[]any{
					[]any{
						"xfn_r1074kn2",
						0,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r1074kn2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("str-x"), 31, 28, 224},
							[]any{alSym("bl"), "xfn_r1074kg2"},
							[]any{alSym("ldp-off"), 17, 16, 28, 27},
							[]any{alSym("cmp-r"), 16, 29},
							[]any{alSym("movz"), 16, 7, 0},
							[]any{alSym("ccmp-i"), 17, 1, 4, "eq"},
							[]any{alSym("csel"), 1, 1, 16, "gt"},
							[]any{alSym("movz"), 16, 12096, 0},
							[]any{alSym("movk"), 16, 341, 1},
							[]any{alSym("cmp-r"), 0, 16},
							[]any{alSym("bcond"), "ne", ".Lskip"},
							[]any{alSym("mov-rr"), 0, 1},
							[]any{alSym("bl"), "xfn_r1074sn"},
							[]any{alSym("lbl"), ".Lskip"},
							[]any{alSym("movz"), 0, 7, 0},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{
						"xfn_r1074kg2",
						1,
						32,
						true,
						[]any{
							[]any{alSym("lbl"), "xfn_r1074kg2"},
							[]any{alSym("stp-pre"), 29, 30, 31, -2},
							[]any{alSym("mov-rr"), 29, 31},
							[]any{alSym("sub-i"), 31, 31, 16},
							[]any{alSym("movz"), 16, 1, 0},
							[]any{alSym("stp-off"), 19, 16, 29, -2},
							[]any{alSym("cbz"), 0, ".Lok"},
							[]any{alSym("movz"), 19, 12105, 0},
							[]any{alSym("movk"), 19, 341, 1},
							[]any{alSym("bl"), "xfn_r1074hn"},
							[]any{alSym("mov-rr"), 1, 0},
							[]any{alSym("mov-rr"), 0, 19},
							[]any{alSym("b"), ".Ltm"},
							[]any{alSym("lbl"), ".Lok"},
							[]any{alSym("movz"), 0, 12096, 0},
							[]any{alSym("movk"), 0, 341, 1},
							[]any{alSym("movz"), 1, 7, 0},
							[]any{alSym("lbl"), ".Ltm"},
							[]any{alSym("movz"), 16, 2, 0},
							[]any{alSym("str-x"), 16, 28, 216},
							[]any{alSym("ldr-x"), 16, 29, 0},
							[]any{alSym("str-x"), 16, 28, 224},
							[]any{alSym("ldur-x"), 19, 29, -16},
							[]any{alSym("mov-rr"), 31, 29},
							[]any{alSym("ldp-post"), 29, 30, 31, 2},
							[]any{alSym("ret")},
						},
					},
					[]any{"xfn_r1074hn", 0, 32, true, hlp},
					[]any{"xfn_r1074sn", 0, 32, true, sink},
				},
			},
			"forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)",
		},
	}
}

