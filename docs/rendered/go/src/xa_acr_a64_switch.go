// [Alien pure view (go) | 10 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }

// Emit a syscall-free switch preserving AAPCS64/Alien callee-saves and updating both x28 and TPIDR_EL0.
// Validate before touching either stack or TC; restore d8..d15 with paired loads.
func xaAcrA64SwitchIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_acr_a64_ctx_switch"},
		[]any{alSym("lbl"), "rt_acr_ctx_switch"},
		[]any{alSym("cbz"), 0, "rt_acr_a64_ctx_switch.fail"},
		[]any{alSym("cbz"), 1, "rt_acr_a64_ctx_switch.fail"},
		[]any{alSym("cbz"), 2, "rt_acr_a64_ctx_switch.fail"},
		[]any{alSym("orr-r"), 9, 0, 2},
		[]any{alSym("tst-bm"), 9, 0, 2},
		[]any{alSym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"},
		[]any{alSym("mov-rr"), 9, 31},
		[]any{alSym("orr-r"), 9, 9, 1},
		[]any{alSym("tst-bm"), 9, 0, 3},
		[]any{alSym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"},
		[]any{alSym("stp-pre"), 29, 30, 31, -20},
		[]any{alSym("stp-off"), 19, 20, 31, 2},
		[]any{alSym("stp-off"), 21, 22, 31, 4},
		[]any{alSym("stp-off"), 23, 24, 31, 6},
		[]any{alSym("stp-off"), 25, 26, 31, 8},
		[]any{alSym("stp-off"), 27, 31, 31, 10},
		[]any{alSym("stp-d-off"), 8, 9, 31, 12},
		[]any{alSym("stp-d-off"), 10, 11, 31, 14},
		[]any{alSym("stp-d-off"), 12, 13, 31, 16},
		[]any{alSym("stp-d-off"), 14, 15, 31, 18},
		[]any{alSym("mov-rr"), 9, 31},
		[]any{alSym("str-x"), 9, 0, 0},
		[]any{alSym("mov-rr"), 28, 2},
		[]any{alSym("msr-tpidr"), 28},
		[]any{alSym("mov-rr"), 31, 1},
		[]any{alSym("ldp-d-off"), 8, 9, 31, 12},
		[]any{alSym("ldp-d-off"), 10, 11, 31, 14},
		[]any{alSym("ldp-d-off"), 12, 13, 31, 16},
		[]any{alSym("ldp-d-off"), 14, 15, 31, 18},
		[]any{alSym("ldr-x"), 27, 31, 80},
		[]any{alSym("ldp-off"), 25, 26, 31, 8},
		[]any{alSym("ldp-off"), 23, 24, 31, 6},
		[]any{alSym("ldp-off"), 21, 22, 31, 4},
		[]any{alSym("ldp-off"), 19, 20, 31, 2},
		[]any{alSym("ldp-post"), 29, 30, 31, 20},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_a64_ctx_switch.fail"},
		[]any{alSym("movz"), 0, 125, 0},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("b"), "rt_acr_a64_ctx_switch.fail"},
	}
}

// Emit forward AArch64 assembler IR for rt_acr_a64_ctx_trampoline, which extracts (entry_fn, arg0)
// from (x19, x20), zeroes x29 (terminal FP), initializes Alien GC root registers (x19..x22) to
// canonical nil (7), invokes entry_fn(arg0) via blr, and fail-stops with exit_group(124) on return.
func xaAcrA64TrampolineIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_acr_a64_ctx_trampoline"},
		[]any{alSym("mov-rr"), 16, 19},
		[]any{alSym("mov-rr"), 0, 20},
		[]any{alSym("cbz"), 16, "rt_acr_a64_ctx_trampoline.trap"},
		[]any{alSym("movz"), 29, 0, 0},
		[]any{alSym("movz"), 19, 7, 0},
		[]any{alSym("movz"), 20, 7, 0},
		[]any{alSym("movz"), 21, 7, 0},
		[]any{alSym("movz"), 22, 7, 0},
		[]any{alSym("blr"), 16},
		[]any{alSym("lbl"), "rt_acr_a64_ctx_trampoline.trap"},
		[]any{alSym("movz"), 0, 124, 0},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("b"), "rt_acr_a64_ctx_trampoline.trap"},
	}
}

// Emit forward AArch64 assembler IR for rt_acr_a64_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=arg0, x3=tc_ptr).
// Validates stack_top (non-null, 16B aligned), entry_fn (non-null), and tc_ptr (non-null, 8B aligned),
// returning 0 on invalid inputs. On valid inputs, synthesizes a 160-byte 16B-aligned frame seeding
// x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn, x20=arg0, x21/x22=7, x26=[tc_ptr+24], x27=[tc_ptr+16],
// x29=0, and d8..d15=0, returning init_sp in x0.
func xaAcrA64InitFrameIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_acr_a64_ctx_init_frame"},
		[]any{alSym("cbz"), 0, "rt_acr_a64_ctx_init_frame.bad"},
		[]any{alSym("tst-bm"), 0, 0, 3},
		[]any{alSym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"},
		[]any{alSym("cbz"), 1, "rt_acr_a64_ctx_init_frame.bad"},
		[]any{alSym("cbz"), 3, "rt_acr_a64_ctx_init_frame.bad"},
		[]any{alSym("tst-bm"), 3, 0, 2},
		[]any{alSym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"},
		[]any{alSym("sub-i"), 9, 0, 160},
		[]any{alSym("adr-lbl"), 10, "rt_acr_a64_ctx_trampoline"},
		[]any{alSym("stp-off"), 31, 10, 9, 0},
		[]any{alSym("stp-off"), 1, 2, 9, 2},
		[]any{alSym("movz"), 10, 7, 0},
		[]any{alSym("stp-off"), 10, 10, 9, 4},
		[]any{alSym("stp-off"), 31, 31, 9, 6},
		[]any{alSym("ldr-x"), 11, 3, 24},
		[]any{alSym("stp-off"), 31, 11, 9, 8},
		[]any{alSym("ldr-x"), 12, 3, 16},
		[]any{alSym("stp-off"), 12, 31, 9, 10},
		[]any{alSym("stp-off"), 31, 31, 9, 12},
		[]any{alSym("stp-off"), 31, 31, 9, 14},
		[]any{alSym("stp-off"), 31, 31, 9, 16},
		[]any{alSym("stp-off"), 31, 31, 9, 18},
		[]any{alSym("mov-rr"), 0, 9},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_a64_ctx_init_frame.bad"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("ret")},
	}
}

// Emit forward AArch64 assembler IR for rt_acr_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=hp, x3=hl),
// matching the x86-64 ACR runtime 4-arg ABI used by acr-runtime.aln. Validates stack_top (non-null,
// 16B aligned) and entry_fn (non-null), fail-stopping with exit_group(125) on invalid inputs.
// Synthesizes a 160-byte 16B-aligned frame seeding x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn,
// x20=0, x21/x22=7, x26=hl, x27=hp, x29=0, and d8..d15=0, returning init_sp in x0.
func xaAcrA64RtInitFrameIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_acr_ctx_init_frame"},
		[]any{alSym("cbz"), 0, "rt_acr_ctx_init_frame.fail"},
		[]any{alSym("tst-bm"), 0, 0, 3},
		[]any{alSym("bcond"), "ne", "rt_acr_ctx_init_frame.fail"},
		[]any{alSym("cbz"), 1, "rt_acr_ctx_init_frame.fail"},
		[]any{alSym("sub-i"), 9, 0, 160},
		[]any{alSym("adr-lbl"), 10, "rt_acr_a64_ctx_trampoline"},
		[]any{alSym("stp-off"), 31, 10, 9, 0},
		[]any{alSym("stp-off"), 1, 31, 9, 2},
		[]any{alSym("movz"), 10, 7, 0},
		[]any{alSym("stp-off"), 10, 10, 9, 4},
		[]any{alSym("stp-off"), 31, 31, 9, 6},
		[]any{alSym("stp-off"), 31, 3, 9, 8},
		[]any{alSym("stp-off"), 2, 31, 9, 10},
		[]any{alSym("stp-off"), 31, 31, 9, 12},
		[]any{alSym("stp-off"), 31, 31, 9, 14},
		[]any{alSym("stp-off"), 31, 31, 9, 16},
		[]any{alSym("stp-off"), 31, 31, 9, 18},
		[]any{alSym("mov-rr"), 0, 9},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_ctx_init_frame.fail"},
		[]any{alSym("movz"), 0, 125, 0},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("b"), "rt_acr_ctx_init_frame.fail"},
	}
}

// Emit forward AArch64 assembler IR for the rt_acr_poll fast path.
// Decrements TC+122880 (30 << 12 = 122880) in x17 and tail-branches to rt_acr_poll_slow when <= 0.
func xaAcrA64PollIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_acr_poll"},
		[]any{alSym("add-i12"), 16, 28, 30},
		[]any{alSym("ldr-x"), 17, 16, 0},
		[]any{alSym("subs-i"), 17, 17, 1},
		[]any{alSym("str-x"), 17, 16, 0},
		[]any{alSym("bcond"), "gt", "rt_acr_poll.ok"},
		[]any{alSym("b"), "rt_acr_poll_slow"},
		[]any{alSym("lbl"), "rt_acr_poll.ok"},
		[]any{alSym("ret")},
	}
}

// Emit forward AArch64 assembler IR for rt_acr_madvise(x0=addr, x1=len, x2=advice) -> x0 and rt_acr_sys_mremap.
// Linux AArch64 SYS_madvise = 233, SYS_mremap = 216.
func xaAcrA64MadviseIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_acr_madvise"},
		[]any{alSym("movz"), 8, 233, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_mremap"},
		[]any{alSym("movz"), 8, 216, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
	}
}

// Release an actor pin with acquire/release exclusives; tail-call recycle on the last pin.
// local
func xaAcrA64DescReleaseIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_acr_desc_release"},
		[]any{alSym("add-i"), 9, 0, 208},
		[]any{alSym("lbl"), "rt_acr_desc_release.retry"},
		[]any{alSym("ldaxr-x"), 10, 9},
		[]any{alSym("sub-i"), 10, 10, 1},
		[]any{alSym("stlxr-x"), 11, 10, 9},
		[]any{alSym("cbnz"), 11, "rt_acr_desc_release.retry"},
		[]any{alSym("cbnz"), 10, "rt_acr_desc_release.done"},
		[]any{alSym("b"), "rt_acr_desc_recycle"},
		[]any{alSym("lbl"), "rt_acr_desc_release.done"},
		[]any{alSym("ret")},
	}
}

// Prepend the exact number of zero pairs for one region, with no clear-loop overhead.
// local
func xaAcrA64ClearPairs(reg any, n any, tail any) any {
	if (n == 0) {
		return tail
	} else {
		return xaAcrA64ClearPairs(
			reg,
			(n - 1),
			alCons([]any{alSym("stp-off"), 31, 31, reg, (2 * (n - 1))}, tail),
		)
	}
}

// Clear a retired descriptor or only the live control/root regions of a TC before reuse.
// local
func xaAcrA64ClearIr() any {
	__th_1 := []any{[]any{alSym("ret")}}
	__th_2 := xaAcrA64ClearPairs(1, 8, __th_1)
	__th_3 := alCons([]any{alSym("add-i12"), 1, 0, 30}, __th_2)
	__th_4 := alCons([]any{alSym("str-x"), 31, 1, 160}, __th_3)
	__th_5 := xaAcrA64ClearPairs(1, 10, __th_4)
	__th_6 := alCons([]any{alSym("add-i12"), 1, 0, 17}, __th_5)
	__th_7 := xaAcrA64ClearPairs(1, 4, __th_6)
	__th_8 := alCons([]any{alSym("add-i"), 1, 1, 4032}, __th_7)
	__th_9 := alCons([]any{alSym("add-i12"), 1, 0, 15}, __th_8)
	__th_10 := xaAcrA64ClearPairs(1, 2, __th_9)
	__th_11 := alCons([]any{alSym("add-i"), 1, 1, 1952}, __th_10)
	__th_12 := alCons([]any{alSym("add-i12"), 1, 0, 15}, __th_11)
	__th_13 := xaAcrA64ClearPairs(0, 32, __th_12)
	__th_14 := alCons([]any{alSym("lbl"), "rt_acr_clear_tc"}, __th_13)
	__th_15 := alCons([]any{alSym("ret")}, __th_14)
	__th_16 := xaAcrA64ClearPairs(0, 16, __th_15)
	return alCons([]any{alSym("lbl"), "rt_acr_clear_desc"}, __th_16)
}

// Combine switch, polling, descriptor lifetime, and memory syscall stubs for the native backend.
func xaAcrA64SwitchRuntimeIr() any {
	return xaAppendFast(
		xaAcrA64SwitchIr(),
		xaAppendFast(
			xaAcrA64TrampolineIr(),
			xaAppendFast(
				xaAcrA64RtInitFrameIr(),
				xaAppendFast(
					xaAcrA64PollIr(),
					xaAppendFast(xaAcrA64DescReleaseIr(), xaAppendFast(xaAcrA64ClearIr(), xaAcrA64MadviseIr())),
				),
			),
		),
	)
}

