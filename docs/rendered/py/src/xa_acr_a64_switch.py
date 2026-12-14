# [Alien pure view (python) | 10 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)

# Emit a syscall-free switch preserving AAPCS64/Alien callee-saves and updating both x28 and TPIDR_EL0.
# Validate before touching either stack or TC; restore d8..d15 with paired loads.
def xa_acr_a64_switch_ir():
    return [
        [sym("lbl"), "rt_acr_a64_ctx_switch"],
        [sym("lbl"), "rt_acr_ctx_switch"],
        [sym("cbz"), 0, "rt_acr_a64_ctx_switch.fail"],
        [sym("cbz"), 1, "rt_acr_a64_ctx_switch.fail"],
        [sym("cbz"), 2, "rt_acr_a64_ctx_switch.fail"],
        [sym("orr-r"), 9, 0, 2],
        [sym("tst-bm"), 9, 0, 2],
        [sym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"],
        [sym("mov-rr"), 9, 31],
        [sym("orr-r"), 9, 9, 1],
        [sym("tst-bm"), 9, 0, 3],
        [sym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"],
        [sym("stp-pre"), 29, 30, 31, -20],
        [sym("stp-off"), 19, 20, 31, 2],
        [sym("stp-off"), 21, 22, 31, 4],
        [sym("stp-off"), 23, 24, 31, 6],
        [sym("stp-off"), 25, 26, 31, 8],
        [sym("stp-off"), 27, 31, 31, 10],
        [sym("stp-d-off"), 8, 9, 31, 12],
        [sym("stp-d-off"), 10, 11, 31, 14],
        [sym("stp-d-off"), 12, 13, 31, 16],
        [sym("stp-d-off"), 14, 15, 31, 18],
        [sym("mov-rr"), 9, 31],
        [sym("str-x"), 9, 0, 0],
        [sym("mov-rr"), 28, 2],
        [sym("msr-tpidr"), 28],
        [sym("mov-rr"), 31, 1],
        [sym("ldp-d-off"), 8, 9, 31, 12],
        [sym("ldp-d-off"), 10, 11, 31, 14],
        [sym("ldp-d-off"), 12, 13, 31, 16],
        [sym("ldp-d-off"), 14, 15, 31, 18],
        [sym("ldr-x"), 27, 31, 80],
        [sym("ldp-off"), 25, 26, 31, 8],
        [sym("ldp-off"), 23, 24, 31, 6],
        [sym("ldp-off"), 21, 22, 31, 4],
        [sym("ldp-off"), 19, 20, 31, 2],
        [sym("ldp-post"), 29, 30, 31, 20],
        [sym("ret")],
        [sym("lbl"), "rt_acr_a64_ctx_switch.fail"],
        [sym("movz"), 0, 125, 0],
        [sym("movz"), 8, 94, 0],
        [sym("svc"), 0],
        [sym("b"), "rt_acr_a64_ctx_switch.fail"]
    ]

# Emit forward AArch64 assembler IR for rt_acr_a64_ctx_trampoline, which extracts (entry_fn, arg0)
# from (x19, x20), zeroes x29 (terminal FP), initializes Alien GC root registers (x19..x22) to
# canonical nil (7), invokes entry_fn(arg0) via blr, and fail-stops with exit_group(124) on return.
def xa_acr_a64_trampoline_ir():
    return [
        [sym("lbl"), "rt_acr_a64_ctx_trampoline"],
        [sym("mov-rr"), 16, 19],
        [sym("mov-rr"), 0, 20],
        [sym("cbz"), 16, "rt_acr_a64_ctx_trampoline.trap"],
        [sym("movz"), 29, 0, 0],
        [sym("movz"), 19, 7, 0],
        [sym("movz"), 20, 7, 0],
        [sym("movz"), 21, 7, 0],
        [sym("movz"), 22, 7, 0],
        [sym("blr"), 16],
        [sym("lbl"), "rt_acr_a64_ctx_trampoline.trap"],
        [sym("movz"), 0, 124, 0],
        [sym("movz"), 8, 94, 0],
        [sym("svc"), 0],
        [sym("b"), "rt_acr_a64_ctx_trampoline.trap"]
    ]

# Emit forward AArch64 assembler IR for rt_acr_a64_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=arg0, x3=tc_ptr).
# Validates stack_top (non-null, 16B aligned), entry_fn (non-null), and tc_ptr (non-null, 8B aligned),
# returning 0 on invalid inputs. On valid inputs, synthesizes a 160-byte 16B-aligned frame seeding
# x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn, x20=arg0, x21/x22=7, x26=[tc_ptr+24], x27=[tc_ptr+16],
# x29=0, and d8..d15=0, returning init_sp in x0.
def xa_acr_a64_init_frame_ir():
    return [
        [sym("lbl"), "rt_acr_a64_ctx_init_frame"],
        [sym("cbz"), 0, "rt_acr_a64_ctx_init_frame.bad"],
        [sym("tst-bm"), 0, 0, 3],
        [sym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"],
        [sym("cbz"), 1, "rt_acr_a64_ctx_init_frame.bad"],
        [sym("cbz"), 3, "rt_acr_a64_ctx_init_frame.bad"],
        [sym("tst-bm"), 3, 0, 2],
        [sym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"],
        [sym("sub-i"), 9, 0, 160],
        [sym("adr-lbl"), 10, "rt_acr_a64_ctx_trampoline"],
        [sym("stp-off"), 31, 10, 9, 0],
        [sym("stp-off"), 1, 2, 9, 2],
        [sym("movz"), 10, 7, 0],
        [sym("stp-off"), 10, 10, 9, 4],
        [sym("stp-off"), 31, 31, 9, 6],
        [sym("ldr-x"), 11, 3, 24],
        [sym("stp-off"), 31, 11, 9, 8],
        [sym("ldr-x"), 12, 3, 16],
        [sym("stp-off"), 12, 31, 9, 10],
        [sym("stp-off"), 31, 31, 9, 12],
        [sym("stp-off"), 31, 31, 9, 14],
        [sym("stp-off"), 31, 31, 9, 16],
        [sym("stp-off"), 31, 31, 9, 18],
        [sym("mov-rr"), 0, 9],
        [sym("ret")],
        [sym("lbl"), "rt_acr_a64_ctx_init_frame.bad"],
        [sym("movz"), 0, 0, 0],
        [sym("ret")]
    ]

# Emit forward AArch64 assembler IR for rt_acr_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=hp, x3=hl),
# matching the x86-64 ACR runtime 4-arg ABI used by acr-runtime.aln. Validates stack_top (non-null,
# 16B aligned) and entry_fn (non-null), fail-stopping with exit_group(125) on invalid inputs.
# Synthesizes a 160-byte 16B-aligned frame seeding x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn,
# x20=0, x21/x22=7, x26=hl, x27=hp, x29=0, and d8..d15=0, returning init_sp in x0.
def xa_acr_a64_rt_init_frame_ir():
    return [
        [sym("lbl"), "rt_acr_ctx_init_frame"],
        [sym("cbz"), 0, "rt_acr_ctx_init_frame.fail"],
        [sym("tst-bm"), 0, 0, 3],
        [sym("bcond"), "ne", "rt_acr_ctx_init_frame.fail"],
        [sym("cbz"), 1, "rt_acr_ctx_init_frame.fail"],
        [sym("sub-i"), 9, 0, 160],
        [sym("adr-lbl"), 10, "rt_acr_a64_ctx_trampoline"],
        [sym("stp-off"), 31, 10, 9, 0],
        [sym("stp-off"), 1, 31, 9, 2],
        [sym("movz"), 10, 7, 0],
        [sym("stp-off"), 10, 10, 9, 4],
        [sym("stp-off"), 31, 31, 9, 6],
        [sym("stp-off"), 31, 3, 9, 8],
        [sym("stp-off"), 2, 31, 9, 10],
        [sym("stp-off"), 31, 31, 9, 12],
        [sym("stp-off"), 31, 31, 9, 14],
        [sym("stp-off"), 31, 31, 9, 16],
        [sym("stp-off"), 31, 31, 9, 18],
        [sym("mov-rr"), 0, 9],
        [sym("ret")],
        [sym("lbl"), "rt_acr_ctx_init_frame.fail"],
        [sym("movz"), 0, 125, 0],
        [sym("movz"), 8, 94, 0],
        [sym("svc"), 0],
        [sym("b"), "rt_acr_ctx_init_frame.fail"]
    ]

# Emit forward AArch64 assembler IR for the rt_acr_poll fast path.
# Decrements TC+122880 (30 << 12 = 122880) in x17 and tail-branches to rt_acr_poll_slow when <= 0.
def xa_acr_a64_poll_ir():
    return [
        [sym("lbl"), "rt_acr_poll"],
        [sym("add-i12"), 16, 28, 30],
        [sym("ldr-x"), 17, 16, 0],
        [sym("subs-i"), 17, 17, 1],
        [sym("str-x"), 17, 16, 0],
        [sym("bcond"), "gt", "rt_acr_poll.ok"],
        [sym("b"), "rt_acr_poll_slow"],
        [sym("lbl"), "rt_acr_poll.ok"],
        [sym("ret")]
    ]

# Emit forward AArch64 assembler IR for rt_acr_madvise(x0=addr, x1=len, x2=advice) -> x0 and rt_acr_sys_mremap.
# Linux AArch64 SYS_madvise = 233, SYS_mremap = 216.
def xa_acr_a64_madvise_ir():
    return [
        [sym("lbl"), "rt_acr_madvise"],
        [sym("movz"), 8, 233, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_mremap"],
        [sym("movz"), 8, 216, 0],
        [sym("svc"), 0],
        [sym("ret")]
    ]

# Release an actor pin with acquire/release exclusives; tail-call recycle on the last pin.
# local
def xa_acr_a64_desc_release_ir():
    return [
        [sym("lbl"), "rt_acr_desc_release"],
        [sym("add-i"), 9, 0, 208],
        [sym("lbl"), "rt_acr_desc_release.retry"],
        [sym("ldaxr-x"), 10, 9],
        [sym("sub-i"), 10, 10, 1],
        [sym("stlxr-x"), 11, 10, 9],
        [sym("cbnz"), 11, "rt_acr_desc_release.retry"],
        [sym("cbnz"), 10, "rt_acr_desc_release.done"],
        [sym("b"), "rt_acr_desc_recycle"],
        [sym("lbl"), "rt_acr_desc_release.done"],
        [sym("ret")]
    ]

# Prepend the exact number of zero pairs for one region, with no clear-loop overhead.
# local
def xa_acr_a64_clear_pairs(reg, n, tail_2):
    if al_num_eq(n, 0):
        return tail_2
    else:
        return xa_acr_a64_clear_pairs(reg, (n - 1), cons([sym("stp-off"), 31, 31, reg, (2 * (n - 1))], tail_2))

# Clear a retired descriptor or only the live control/root regions of a TC before reuse.
# local
def xa_acr_a64_clear_ir():
    __th_1 = [[sym("ret")]]
    __th_2 = xa_acr_a64_clear_pairs(1, 8, __th_1)
    __th_3 = cons([sym("add-i12"), 1, 0, 30], __th_2)
    __th_4 = cons([sym("str-x"), 31, 1, 160], __th_3)
    __th_5 = xa_acr_a64_clear_pairs(1, 10, __th_4)
    __th_6 = cons([sym("add-i12"), 1, 0, 17], __th_5)
    __th_7 = xa_acr_a64_clear_pairs(1, 4, __th_6)
    __th_8 = cons([sym("add-i"), 1, 1, 4032], __th_7)
    __th_9 = cons([sym("add-i12"), 1, 0, 15], __th_8)
    __th_10 = xa_acr_a64_clear_pairs(1, 2, __th_9)
    __th_11 = cons([sym("add-i"), 1, 1, 1952], __th_10)
    __th_12 = cons([sym("add-i12"), 1, 0, 15], __th_11)
    __th_13 = xa_acr_a64_clear_pairs(0, 32, __th_12)
    __th_14 = cons([sym("lbl"), "rt_acr_clear_tc"], __th_13)
    __th_15 = cons([sym("ret")], __th_14)
    __th_16 = xa_acr_a64_clear_pairs(0, 16, __th_15)
    return cons([sym("lbl"), "rt_acr_clear_desc"], __th_16)

# Combine switch, polling, descriptor lifetime, and memory syscall stubs for the native backend.
def xa_acr_a64_switch_runtime_ir():
    return xa_append_fast(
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

