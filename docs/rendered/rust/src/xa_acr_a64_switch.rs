// [Alien pure view (rust) | 10 fns, 0 structs | 0 effectful]

/// Emit a syscall-free switch preserving AAPCS64/Alien callee-saves and updating both x28 and TPIDR_EL0.
/// Validate before touching either stack or TC; restore d8..d15 with paired loads.
pub fn xa_acr_a64_switch_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_acr_a64_ctx_switch"],
        vec![sym("lbl"), "rt_acr_ctx_switch"],
        vec![sym("cbz"), 0, "rt_acr_a64_ctx_switch.fail"],
        vec![sym("cbz"), 1, "rt_acr_a64_ctx_switch.fail"],
        vec![sym("cbz"), 2, "rt_acr_a64_ctx_switch.fail"],
        vec![sym("orr-r"), 9, 0, 2],
        vec![sym("tst-bm"), 9, 0, 2],
        vec![sym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"],
        vec![sym("mov-rr"), 9, 31],
        vec![sym("orr-r"), 9, 9, 1],
        vec![sym("tst-bm"), 9, 0, 3],
        vec![sym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"],
        vec![sym("stp-pre"), 29, 30, 31, -20],
        vec![sym("stp-off"), 19, 20, 31, 2],
        vec![sym("stp-off"), 21, 22, 31, 4],
        vec![sym("stp-off"), 23, 24, 31, 6],
        vec![sym("stp-off"), 25, 26, 31, 8],
        vec![sym("stp-off"), 27, 31, 31, 10],
        vec![sym("stp-d-off"), 8, 9, 31, 12],
        vec![sym("stp-d-off"), 10, 11, 31, 14],
        vec![sym("stp-d-off"), 12, 13, 31, 16],
        vec![sym("stp-d-off"), 14, 15, 31, 18],
        vec![sym("mov-rr"), 9, 31],
        vec![sym("str-x"), 9, 0, 0],
        vec![sym("mov-rr"), 28, 2],
        vec![sym("msr-tpidr"), 28],
        vec![sym("mov-rr"), 31, 1],
        vec![sym("ldp-d-off"), 8, 9, 31, 12],
        vec![sym("ldp-d-off"), 10, 11, 31, 14],
        vec![sym("ldp-d-off"), 12, 13, 31, 16],
        vec![sym("ldp-d-off"), 14, 15, 31, 18],
        vec![sym("ldr-x"), 27, 31, 80],
        vec![sym("ldp-off"), 25, 26, 31, 8],
        vec![sym("ldp-off"), 23, 24, 31, 6],
        vec![sym("ldp-off"), 21, 22, 31, 4],
        vec![sym("ldp-off"), 19, 20, 31, 2],
        vec![sym("ldp-post"), 29, 30, 31, 20],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_a64_ctx_switch.fail"],
        vec![sym("movz"), 0, 125, 0],
        vec![sym("movz"), 8, 94, 0],
        vec![sym("svc"), 0],
        vec![sym("b"), "rt_acr_a64_ctx_switch.fail"]
    ]
}

/// Emit forward AArch64 assembler IR for rt_acr_a64_ctx_trampoline, which extracts (entry_fn, arg0)
/// from (x19, x20), zeroes x29 (terminal FP), initializes Alien GC root registers (x19..x22) to
/// canonical nil (7), invokes entry_fn(arg0) via blr, and fail-stops with exit_group(124) on return.
pub fn xa_acr_a64_trampoline_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_acr_a64_ctx_trampoline"],
        vec![sym("mov-rr"), 16, 19],
        vec![sym("mov-rr"), 0, 20],
        vec![sym("cbz"), 16, "rt_acr_a64_ctx_trampoline.trap"],
        vec![sym("movz"), 29, 0, 0],
        vec![sym("movz"), 19, 7, 0],
        vec![sym("movz"), 20, 7, 0],
        vec![sym("movz"), 21, 7, 0],
        vec![sym("movz"), 22, 7, 0],
        vec![sym("blr"), 16],
        vec![sym("lbl"), "rt_acr_a64_ctx_trampoline.trap"],
        vec![sym("movz"), 0, 124, 0],
        vec![sym("movz"), 8, 94, 0],
        vec![sym("svc"), 0],
        vec![sym("b"), "rt_acr_a64_ctx_trampoline.trap"]
    ]
}

/// Emit forward AArch64 assembler IR for rt_acr_a64_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=arg0, x3=tc_ptr).
/// Validates stack_top (non-null, 16B aligned), entry_fn (non-null), and tc_ptr (non-null, 8B aligned),
/// returning 0 on invalid inputs. On valid inputs, synthesizes a 160-byte 16B-aligned frame seeding
/// x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn, x20=arg0, x21/x22=7, x26=[tc_ptr+24], x27=[tc_ptr+16],
/// x29=0, and d8..d15=0, returning init_sp in x0.
pub fn xa_acr_a64_init_frame_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_acr_a64_ctx_init_frame"],
        vec![sym("cbz"), 0, "rt_acr_a64_ctx_init_frame.bad"],
        vec![sym("tst-bm"), 0, 0, 3],
        vec![sym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"],
        vec![sym("cbz"), 1, "rt_acr_a64_ctx_init_frame.bad"],
        vec![sym("cbz"), 3, "rt_acr_a64_ctx_init_frame.bad"],
        vec![sym("tst-bm"), 3, 0, 2],
        vec![sym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"],
        vec![sym("sub-i"), 9, 0, 160],
        vec![sym("adr-lbl"), 10, "rt_acr_a64_ctx_trampoline"],
        vec![sym("stp-off"), 31, 10, 9, 0],
        vec![sym("stp-off"), 1, 2, 9, 2],
        vec![sym("movz"), 10, 7, 0],
        vec![sym("stp-off"), 10, 10, 9, 4],
        vec![sym("stp-off"), 31, 31, 9, 6],
        vec![sym("ldr-x"), 11, 3, 24],
        vec![sym("stp-off"), 31, 11, 9, 8],
        vec![sym("ldr-x"), 12, 3, 16],
        vec![sym("stp-off"), 12, 31, 9, 10],
        vec![sym("stp-off"), 31, 31, 9, 12],
        vec![sym("stp-off"), 31, 31, 9, 14],
        vec![sym("stp-off"), 31, 31, 9, 16],
        vec![sym("stp-off"), 31, 31, 9, 18],
        vec![sym("mov-rr"), 0, 9],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_a64_ctx_init_frame.bad"],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")]
    ]
}

/// Emit forward AArch64 assembler IR for rt_acr_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=hp, x3=hl),
/// matching the x86-64 ACR runtime 4-arg ABI used by acr-runtime.aln. Validates stack_top (non-null,
/// 16B aligned) and entry_fn (non-null), fail-stopping with exit_group(125) on invalid inputs.
/// Synthesizes a 160-byte 16B-aligned frame seeding x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn,
/// x20=0, x21/x22=7, x26=hl, x27=hp, x29=0, and d8..d15=0, returning init_sp in x0.
pub fn xa_acr_a64_rt_init_frame_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_acr_ctx_init_frame"],
        vec![sym("cbz"), 0, "rt_acr_ctx_init_frame.fail"],
        vec![sym("tst-bm"), 0, 0, 3],
        vec![sym("bcond"), "ne", "rt_acr_ctx_init_frame.fail"],
        vec![sym("cbz"), 1, "rt_acr_ctx_init_frame.fail"],
        vec![sym("sub-i"), 9, 0, 160],
        vec![sym("adr-lbl"), 10, "rt_acr_a64_ctx_trampoline"],
        vec![sym("stp-off"), 31, 10, 9, 0],
        vec![sym("stp-off"), 1, 31, 9, 2],
        vec![sym("movz"), 10, 7, 0],
        vec![sym("stp-off"), 10, 10, 9, 4],
        vec![sym("stp-off"), 31, 31, 9, 6],
        vec![sym("stp-off"), 31, 3, 9, 8],
        vec![sym("stp-off"), 2, 31, 9, 10],
        vec![sym("stp-off"), 31, 31, 9, 12],
        vec![sym("stp-off"), 31, 31, 9, 14],
        vec![sym("stp-off"), 31, 31, 9, 16],
        vec![sym("stp-off"), 31, 31, 9, 18],
        vec![sym("mov-rr"), 0, 9],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_ctx_init_frame.fail"],
        vec![sym("movz"), 0, 125, 0],
        vec![sym("movz"), 8, 94, 0],
        vec![sym("svc"), 0],
        vec![sym("b"), "rt_acr_ctx_init_frame.fail"]
    ]
}

/// Emit forward AArch64 assembler IR for the rt_acr_poll fast path.
/// Decrements TC+122880 (30 << 12 = 122880) in x17 and tail-branches to rt_acr_poll_slow when <= 0.
pub fn xa_acr_a64_poll_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_acr_poll"],
        vec![sym("add-i12"), 16, 28, 30],
        vec![sym("ldr-x"), 17, 16, 0],
        vec![sym("subs-i"), 17, 17, 1],
        vec![sym("str-x"), 17, 16, 0],
        vec![sym("bcond"), "gt", "rt_acr_poll.ok"],
        vec![sym("b"), "rt_acr_poll_slow"],
        vec![sym("lbl"), "rt_acr_poll.ok"],
        vec![sym("ret")]
    ]
}

/// Emit forward AArch64 assembler IR for rt_acr_madvise(x0=addr, x1=len, x2=advice) -> x0 and rt_acr_sys_mremap.
/// Linux AArch64 SYS_madvise = 233, SYS_mremap = 216.
pub fn xa_acr_a64_madvise_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_acr_madvise"],
        vec![sym("movz"), 8, 233, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_mremap"],
        vec![sym("movz"), 8, 216, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")]
    ]
}

/// Release an actor pin with acquire/release exclusives; tail-call recycle on the last pin.
// local
fn xa_acr_a64_desc_release_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_acr_desc_release"],
        vec![sym("add-i"), 9, 0, 208],
        vec![sym("lbl"), "rt_acr_desc_release.retry"],
        vec![sym("ldaxr-x"), 10, 9],
        vec![sym("sub-i"), 10, 10, 1],
        vec![sym("stlxr-x"), 11, 10, 9],
        vec![sym("cbnz"), 11, "rt_acr_desc_release.retry"],
        vec![sym("cbnz"), 10, "rt_acr_desc_release.done"],
        vec![sym("b"), "rt_acr_desc_recycle"],
        vec![sym("lbl"), "rt_acr_desc_release.done"],
        vec![sym("ret")]
    ]
}

/// Prepend the exact number of zero pairs for one region, with no clear-loop overhead.
// local
fn xa_acr_a64_clear_pairs(reg: Val, n: Val, tail_2: Val) -> Val {
    if (n == 0) {
        tail_2
    } else {
        xa_acr_a64_clear_pairs(reg, (n - 1), cons(vec![sym("stp-off"), 31, 31, reg, (2 * (n - 1))], tail_2))
    }
}

/// Clear a retired descriptor or only the live control/root regions of a TC before reuse.
// local
fn xa_acr_a64_clear_ir() -> Val {
    let __th_1 = vec![vec![sym("ret")]];
    let __th_2 = xa_acr_a64_clear_pairs(1, 8, __th_1);
    let __th_3 = cons(vec![sym("add-i12"), 1, 0, 30], __th_2);
    let __th_4 = cons(vec![sym("str-x"), 31, 1, 160], __th_3);
    let __th_5 = xa_acr_a64_clear_pairs(1, 10, __th_4);
    let __th_6 = cons(vec![sym("add-i12"), 1, 0, 17], __th_5);
    let __th_7 = xa_acr_a64_clear_pairs(1, 4, __th_6);
    let __th_8 = cons(vec![sym("add-i"), 1, 1, 4032], __th_7);
    let __th_9 = cons(vec![sym("add-i12"), 1, 0, 15], __th_8);
    let __th_10 = xa_acr_a64_clear_pairs(1, 2, __th_9);
    let __th_11 = cons(vec![sym("add-i"), 1, 1, 1952], __th_10);
    let __th_12 = cons(vec![sym("add-i12"), 1, 0, 15], __th_11);
    let __th_13 = xa_acr_a64_clear_pairs(0, 32, __th_12);
    let __th_14 = cons(vec![sym("lbl"), "rt_acr_clear_tc"], __th_13);
    let __th_15 = cons(vec![sym("ret")], __th_14);
    let __th_16 = xa_acr_a64_clear_pairs(0, 16, __th_15);
    cons(vec![sym("lbl"), "rt_acr_clear_desc"], __th_16)
}

/// Combine switch, polling, descriptor lifetime, and memory syscall stubs for the native backend.
pub fn xa_acr_a64_switch_runtime_ir() -> Val {
    xa_append_fast(
        xa_acr_a64_switch_ir(),
        xa_append_fast(
            xa_acr_a64_trampoline_ir(),
            xa_append_fast(
                xa_acr_a64_rt_init_frame_ir(),
                xa_append_fast(
                    xa_acr_a64_poll_ir(),
                    xa_append_fast(
                        xa_acr_a64_desc_release_ir(),
                        xa_append_fast(xa_acr_a64_clear_ir(), xa_acr_a64_madvise_ir())
                    )
                )
            )
        )
    )
}

