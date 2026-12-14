// [Alien pure view (ts) | 10 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/**
 * Emit a syscall-free switch preserving AAPCS64/Alien callee-saves and updating both x28 and TPIDR_EL0.
 * Validate before touching either stack or TC; restore d8..d15 with paired loads.
 */
export function xaAcrA64SwitchIr(): unknown {
  return [
    [sym("lbl"), "rt_acr_a64_ctx_switch"],
    [sym("lbl"), "rt_acr_ctx_switch"],
    [sym("cbz"), 0n, "rt_acr_a64_ctx_switch.fail"],
    [sym("cbz"), 1n, "rt_acr_a64_ctx_switch.fail"],
    [sym("cbz"), 2n, "rt_acr_a64_ctx_switch.fail"],
    [sym("orr-r"), 9n, 0n, 2n],
    [sym("tst-bm"), 9n, 0n, 2n],
    [sym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"],
    [sym("mov-rr"), 9n, 31n],
    [sym("orr-r"), 9n, 9n, 1n],
    [sym("tst-bm"), 9n, 0n, 3n],
    [sym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"],
    [sym("stp-pre"), 29n, 30n, 31n, -20n],
    [sym("stp-off"), 19n, 20n, 31n, 2n],
    [sym("stp-off"), 21n, 22n, 31n, 4n],
    [sym("stp-off"), 23n, 24n, 31n, 6n],
    [sym("stp-off"), 25n, 26n, 31n, 8n],
    [sym("stp-off"), 27n, 31n, 31n, 10n],
    [sym("stp-d-off"), 8n, 9n, 31n, 12n],
    [sym("stp-d-off"), 10n, 11n, 31n, 14n],
    [sym("stp-d-off"), 12n, 13n, 31n, 16n],
    [sym("stp-d-off"), 14n, 15n, 31n, 18n],
    [sym("mov-rr"), 9n, 31n],
    [sym("str-x"), 9n, 0n, 0n],
    [sym("mov-rr"), 28n, 2n],
    [sym("msr-tpidr"), 28n],
    [sym("mov-rr"), 31n, 1n],
    [sym("ldp-d-off"), 8n, 9n, 31n, 12n],
    [sym("ldp-d-off"), 10n, 11n, 31n, 14n],
    [sym("ldp-d-off"), 12n, 13n, 31n, 16n],
    [sym("ldp-d-off"), 14n, 15n, 31n, 18n],
    [sym("ldr-x"), 27n, 31n, 80n],
    [sym("ldp-off"), 25n, 26n, 31n, 8n],
    [sym("ldp-off"), 23n, 24n, 31n, 6n],
    [sym("ldp-off"), 21n, 22n, 31n, 4n],
    [sym("ldp-off"), 19n, 20n, 31n, 2n],
    [sym("ldp-post"), 29n, 30n, 31n, 20n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_a64_ctx_switch.fail"],
    [sym("movz"), 0n, 125n, 0n],
    [sym("movz"), 8n, 94n, 0n],
    [sym("svc"), 0n],
    [sym("b"), "rt_acr_a64_ctx_switch.fail"]
  ];
}

/**
 * Emit forward AArch64 assembler IR for rt_acr_a64_ctx_trampoline, which extracts (entry_fn, arg0)
 * from (x19, x20), zeroes x29 (terminal FP), initializes Alien GC root registers (x19..x22) to
 * canonical nil (7), invokes entry_fn(arg0) via blr, and fail-stops with exit_group(124) on return.
 */
export function xaAcrA64TrampolineIr(): unknown {
  return [
    [sym("lbl"), "rt_acr_a64_ctx_trampoline"],
    [sym("mov-rr"), 16n, 19n],
    [sym("mov-rr"), 0n, 20n],
    [sym("cbz"), 16n, "rt_acr_a64_ctx_trampoline.trap"],
    [sym("movz"), 29n, 0n, 0n],
    [sym("movz"), 19n, 7n, 0n],
    [sym("movz"), 20n, 7n, 0n],
    [sym("movz"), 21n, 7n, 0n],
    [sym("movz"), 22n, 7n, 0n],
    [sym("blr"), 16n],
    [sym("lbl"), "rt_acr_a64_ctx_trampoline.trap"],
    [sym("movz"), 0n, 124n, 0n],
    [sym("movz"), 8n, 94n, 0n],
    [sym("svc"), 0n],
    [sym("b"), "rt_acr_a64_ctx_trampoline.trap"]
  ];
}

/**
 * Emit forward AArch64 assembler IR for rt_acr_a64_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=arg0, x3=tc_ptr).
 * Validates stack_top (non-null, 16B aligned), entry_fn (non-null), and tc_ptr (non-null, 8B aligned),
 * returning 0 on invalid inputs. On valid inputs, synthesizes a 160-byte 16B-aligned frame seeding
 * x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn, x20=arg0, x21/x22=7, x26=[tc_ptr+24], x27=[tc_ptr+16],
 * x29=0, and d8..d15=0, returning init_sp in x0.
 */
export function xaAcrA64InitFrameIr(): unknown {
  return [
    [sym("lbl"), "rt_acr_a64_ctx_init_frame"],
    [sym("cbz"), 0n, "rt_acr_a64_ctx_init_frame.bad"],
    [sym("tst-bm"), 0n, 0n, 3n],
    [sym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"],
    [sym("cbz"), 1n, "rt_acr_a64_ctx_init_frame.bad"],
    [sym("cbz"), 3n, "rt_acr_a64_ctx_init_frame.bad"],
    [sym("tst-bm"), 3n, 0n, 2n],
    [sym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"],
    [sym("sub-i"), 9n, 0n, 160n],
    [sym("adr-lbl"), 10n, "rt_acr_a64_ctx_trampoline"],
    [sym("stp-off"), 31n, 10n, 9n, 0n],
    [sym("stp-off"), 1n, 2n, 9n, 2n],
    [sym("movz"), 10n, 7n, 0n],
    [sym("stp-off"), 10n, 10n, 9n, 4n],
    [sym("stp-off"), 31n, 31n, 9n, 6n],
    [sym("ldr-x"), 11n, 3n, 24n],
    [sym("stp-off"), 31n, 11n, 9n, 8n],
    [sym("ldr-x"), 12n, 3n, 16n],
    [sym("stp-off"), 12n, 31n, 9n, 10n],
    [sym("stp-off"), 31n, 31n, 9n, 12n],
    [sym("stp-off"), 31n, 31n, 9n, 14n],
    [sym("stp-off"), 31n, 31n, 9n, 16n],
    [sym("stp-off"), 31n, 31n, 9n, 18n],
    [sym("mov-rr"), 0n, 9n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_a64_ctx_init_frame.bad"],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")]
  ];
}

/**
 * Emit forward AArch64 assembler IR for rt_acr_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=hp, x3=hl),
 * matching the x86-64 ACR runtime 4-arg ABI used by acr-runtime.aln. Validates stack_top (non-null,
 * 16B aligned) and entry_fn (non-null), fail-stopping with exit_group(125) on invalid inputs.
 * Synthesizes a 160-byte 16B-aligned frame seeding x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn,
 * x20=0, x21/x22=7, x26=hl, x27=hp, x29=0, and d8..d15=0, returning init_sp in x0.
 */
export function xaAcrA64RtInitFrameIr(): unknown {
  return [
    [sym("lbl"), "rt_acr_ctx_init_frame"],
    [sym("cbz"), 0n, "rt_acr_ctx_init_frame.fail"],
    [sym("tst-bm"), 0n, 0n, 3n],
    [sym("bcond"), "ne", "rt_acr_ctx_init_frame.fail"],
    [sym("cbz"), 1n, "rt_acr_ctx_init_frame.fail"],
    [sym("sub-i"), 9n, 0n, 160n],
    [sym("adr-lbl"), 10n, "rt_acr_a64_ctx_trampoline"],
    [sym("stp-off"), 31n, 10n, 9n, 0n],
    [sym("stp-off"), 1n, 31n, 9n, 2n],
    [sym("movz"), 10n, 7n, 0n],
    [sym("stp-off"), 10n, 10n, 9n, 4n],
    [sym("stp-off"), 31n, 31n, 9n, 6n],
    [sym("stp-off"), 31n, 3n, 9n, 8n],
    [sym("stp-off"), 2n, 31n, 9n, 10n],
    [sym("stp-off"), 31n, 31n, 9n, 12n],
    [sym("stp-off"), 31n, 31n, 9n, 14n],
    [sym("stp-off"), 31n, 31n, 9n, 16n],
    [sym("stp-off"), 31n, 31n, 9n, 18n],
    [sym("mov-rr"), 0n, 9n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_ctx_init_frame.fail"],
    [sym("movz"), 0n, 125n, 0n],
    [sym("movz"), 8n, 94n, 0n],
    [sym("svc"), 0n],
    [sym("b"), "rt_acr_ctx_init_frame.fail"]
  ];
}

/**
 * Emit forward AArch64 assembler IR for the rt_acr_poll fast path.
 * Decrements TC+122880 (30 << 12 = 122880) in x17 and tail-branches to rt_acr_poll_slow when <= 0.
 */
export function xaAcrA64PollIr(): unknown {
  return [
    [sym("lbl"), "rt_acr_poll"],
    [sym("add-i12"), 16n, 28n, 30n],
    [sym("ldr-x"), 17n, 16n, 0n],
    [sym("subs-i"), 17n, 17n, 1n],
    [sym("str-x"), 17n, 16n, 0n],
    [sym("bcond"), "gt", "rt_acr_poll.ok"],
    [sym("b"), "rt_acr_poll_slow"],
    [sym("lbl"), "rt_acr_poll.ok"],
    [sym("ret")]
  ];
}

/**
 * Emit forward AArch64 assembler IR for rt_acr_madvise(x0=addr, x1=len, x2=advice) -> x0 and rt_acr_sys_mremap.
 * Linux AArch64 SYS_madvise = 233, SYS_mremap = 216.
 */
export function xaAcrA64MadviseIr(): unknown {
  return [
    [sym("lbl"), "rt_acr_madvise"],
    [sym("movz"), 8n, 233n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_mremap"],
    [sym("movz"), 8n, 216n, 0n],
    [sym("svc"), 0n],
    [sym("ret")]
  ];
}

/** Release an actor pin with acquire/release exclusives; tail-call recycle on the last pin. */
// local
function xaAcrA64DescReleaseIr(): unknown {
  return [
    [sym("lbl"), "rt_acr_desc_release"],
    [sym("add-i"), 9n, 0n, 208n],
    [sym("lbl"), "rt_acr_desc_release.retry"],
    [sym("ldaxr-x"), 10n, 9n],
    [sym("sub-i"), 10n, 10n, 1n],
    [sym("stlxr-x"), 11n, 10n, 9n],
    [sym("cbnz"), 11n, "rt_acr_desc_release.retry"],
    [sym("cbnz"), 10n, "rt_acr_desc_release.done"],
    [sym("b"), "rt_acr_desc_recycle"],
    [sym("lbl"), "rt_acr_desc_release.done"],
    [sym("ret")]
  ];
}

/** Prepend the exact number of zero pairs for one region, with no clear-loop overhead. */
// local
function xaAcrA64ClearPairs(reg: unknown, n: unknown, tail_2: unknown): unknown {
  if ((n === 0n)) {
    return tail_2;
  } else {
    return xaAcrA64ClearPairs(reg, (n - 1n), cons([sym("stp-off"), 31n, 31n, reg, (2n * (n - 1n))], tail_2));
  }
}

/** Clear a retired descriptor or only the live control/root regions of a TC before reuse. */
// local
function xaAcrA64ClearIr(): unknown {
  const __th_1 = [[sym("ret")]];
  const __th_2 = xaAcrA64ClearPairs(1n, 8n, __th_1);
  const __th_3 = cons([sym("add-i12"), 1n, 0n, 30n], __th_2);
  const __th_4 = cons([sym("str-x"), 31n, 1n, 160n], __th_3);
  const __th_5 = xaAcrA64ClearPairs(1n, 10n, __th_4);
  const __th_6 = cons([sym("add-i12"), 1n, 0n, 17n], __th_5);
  const __th_7 = xaAcrA64ClearPairs(1n, 4n, __th_6);
  const __th_8 = cons([sym("add-i"), 1n, 1n, 4032n], __th_7);
  const __th_9 = cons([sym("add-i12"), 1n, 0n, 15n], __th_8);
  const __th_10 = xaAcrA64ClearPairs(1n, 2n, __th_9);
  const __th_11 = cons([sym("add-i"), 1n, 1n, 1952n], __th_10);
  const __th_12 = cons([sym("add-i12"), 1n, 0n, 15n], __th_11);
  const __th_13 = xaAcrA64ClearPairs(0n, 32n, __th_12);
  const __th_14 = cons([sym("lbl"), "rt_acr_clear_tc"], __th_13);
  const __th_15 = cons([sym("ret")], __th_14);
  const __th_16 = xaAcrA64ClearPairs(0n, 16n, __th_15);
  return cons([sym("lbl"), "rt_acr_clear_desc"], __th_16);
}

/** Combine switch, polling, descriptor lifetime, and memory syscall stubs for the native backend. */
export function xaAcrA64SwitchRuntimeIr(): unknown {
  return xaAppendFast(
    xaAcrA64SwitchIr(),
    xaAppendFast(
      xaAcrA64TrampolineIr(),
      xaAppendFast(
        xaAcrA64RtInitFrameIr(),
        xaAppendFast(
          xaAcrA64PollIr(),
          xaAppendFast(xaAcrA64DescReleaseIr(), xaAppendFast(xaAcrA64ClearIr(), xaAcrA64MadviseIr()))
        )
      )
    )
  );
}

