% [Alien pure view (erlang) | 10 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_a64_switch_ir/0, xa_acr_a64_trampoline_ir/0, xa_acr_a64_init_frame_ir/0, xa_acr_a64_rt_init_frame_ir/0, xa_acr_a64_poll_ir/0, xa_acr_a64_madvise_ir/0, xa_acr_a64_switch_runtime_ir/0]).

%% Emit a syscall-free switch preserving AAPCS64/Alien callee-saves and updating both x28 and TPIDR_EL0.
%% Validate before touching either stack or TC; restore d8..d15 with paired loads.
xa_acr_a64_switch_ir() ->
    [
        [lbl, "rt_acr_a64_ctx_switch"],
        [lbl, "rt_acr_ctx_switch"],
        [cbz, 0, "rt_acr_a64_ctx_switch.fail"],
        [cbz, 1, "rt_acr_a64_ctx_switch.fail"],
        [cbz, 2, "rt_acr_a64_ctx_switch.fail"],
        ['orr-r', 9, 0, 2],
        ['tst-bm', 9, 0, 2],
        [bcond, "ne", "rt_acr_a64_ctx_switch.fail"],
        ['mov-rr', 9, 31],
        ['orr-r', 9, 9, 1],
        ['tst-bm', 9, 0, 3],
        [bcond, "ne", "rt_acr_a64_ctx_switch.fail"],
        ['stp-pre', 29, 30, 31, -20],
        ['stp-off', 19, 20, 31, 2],
        ['stp-off', 21, 22, 31, 4],
        ['stp-off', 23, 24, 31, 6],
        ['stp-off', 25, 26, 31, 8],
        ['stp-off', 27, 31, 31, 10],
        ['stp-d-off', 8, 9, 31, 12],
        ['stp-d-off', 10, 11, 31, 14],
        ['stp-d-off', 12, 13, 31, 16],
        ['stp-d-off', 14, 15, 31, 18],
        ['mov-rr', 9, 31],
        ['str-x', 9, 0, 0],
        ['mov-rr', 28, 2],
        ['msr-tpidr', 28],
        ['mov-rr', 31, 1],
        ['ldp-d-off', 8, 9, 31, 12],
        ['ldp-d-off', 10, 11, 31, 14],
        ['ldp-d-off', 12, 13, 31, 16],
        ['ldp-d-off', 14, 15, 31, 18],
        ['ldr-x', 27, 31, 80],
        ['ldp-off', 25, 26, 31, 8],
        ['ldp-off', 23, 24, 31, 6],
        ['ldp-off', 21, 22, 31, 4],
        ['ldp-off', 19, 20, 31, 2],
        ['ldp-post', 29, 30, 31, 20],
        [ret],
        [lbl, "rt_acr_a64_ctx_switch.fail"],
        [movz, 0, 125, 0],
        [movz, 8, 94, 0],
        [svc, 0],
        [b, "rt_acr_a64_ctx_switch.fail"]
    ].

%% Emit forward AArch64 assembler IR for rt_acr_a64_ctx_trampoline, which extracts (entry_fn, arg0)
%% from (x19, x20), zeroes x29 (terminal FP), initializes Alien GC root registers (x19..x22) to
%% canonical nil (7), invokes entry_fn(arg0) via blr, and fail-stops with exit_group(124) on return.
xa_acr_a64_trampoline_ir() ->
    [
        [lbl, "rt_acr_a64_ctx_trampoline"],
        ['mov-rr', 16, 19],
        ['mov-rr', 0, 20],
        [cbz, 16, "rt_acr_a64_ctx_trampoline.trap"],
        [movz, 29, 0, 0],
        [movz, 19, 7, 0],
        [movz, 20, 7, 0],
        [movz, 21, 7, 0],
        [movz, 22, 7, 0],
        [blr, 16],
        [lbl, "rt_acr_a64_ctx_trampoline.trap"],
        [movz, 0, 124, 0],
        [movz, 8, 94, 0],
        [svc, 0],
        [b, "rt_acr_a64_ctx_trampoline.trap"]
    ].

%% Emit forward AArch64 assembler IR for rt_acr_a64_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=arg0, x3=tc_ptr).
%% Validates stack_top (non-null, 16B aligned), entry_fn (non-null), and tc_ptr (non-null, 8B aligned),
%% returning 0 on invalid inputs. On valid inputs, synthesizes a 160-byte 16B-aligned frame seeding
%% x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn, x20=arg0, x21/x22=7, x26=[tc_ptr+24], x27=[tc_ptr+16],
%% x29=0, and d8..d15=0, returning init_sp in x0.
xa_acr_a64_init_frame_ir() ->
    [
        [lbl, "rt_acr_a64_ctx_init_frame"],
        [cbz, 0, "rt_acr_a64_ctx_init_frame.bad"],
        ['tst-bm', 0, 0, 3],
        [bcond, "ne", "rt_acr_a64_ctx_init_frame.bad"],
        [cbz, 1, "rt_acr_a64_ctx_init_frame.bad"],
        [cbz, 3, "rt_acr_a64_ctx_init_frame.bad"],
        ['tst-bm', 3, 0, 2],
        [bcond, "ne", "rt_acr_a64_ctx_init_frame.bad"],
        ['sub-i', 9, 0, 160],
        ['adr-lbl', 10, "rt_acr_a64_ctx_trampoline"],
        ['stp-off', 31, 10, 9, 0],
        ['stp-off', 1, 2, 9, 2],
        [movz, 10, 7, 0],
        ['stp-off', 10, 10, 9, 4],
        ['stp-off', 31, 31, 9, 6],
        ['ldr-x', 11, 3, 24],
        ['stp-off', 31, 11, 9, 8],
        ['ldr-x', 12, 3, 16],
        ['stp-off', 12, 31, 9, 10],
        ['stp-off', 31, 31, 9, 12],
        ['stp-off', 31, 31, 9, 14],
        ['stp-off', 31, 31, 9, 16],
        ['stp-off', 31, 31, 9, 18],
        ['mov-rr', 0, 9],
        [ret],
        [lbl, "rt_acr_a64_ctx_init_frame.bad"],
        [movz, 0, 0, 0],
        [ret]
    ].

%% Emit forward AArch64 assembler IR for rt_acr_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=hp, x3=hl),
%% matching the x86-64 ACR runtime 4-arg ABI used by acr-runtime.aln. Validates stack_top (non-null,
%% 16B aligned) and entry_fn (non-null), fail-stopping with exit_group(125) on invalid inputs.
%% Synthesizes a 160-byte 16B-aligned frame seeding x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn,
%% x20=0, x21/x22=7, x26=hl, x27=hp, x29=0, and d8..d15=0, returning init_sp in x0.
xa_acr_a64_rt_init_frame_ir() ->
    [
        [lbl, "rt_acr_ctx_init_frame"],
        [cbz, 0, "rt_acr_ctx_init_frame.fail"],
        ['tst-bm', 0, 0, 3],
        [bcond, "ne", "rt_acr_ctx_init_frame.fail"],
        [cbz, 1, "rt_acr_ctx_init_frame.fail"],
        ['sub-i', 9, 0, 160],
        ['adr-lbl', 10, "rt_acr_a64_ctx_trampoline"],
        ['stp-off', 31, 10, 9, 0],
        ['stp-off', 1, 31, 9, 2],
        [movz, 10, 7, 0],
        ['stp-off', 10, 10, 9, 4],
        ['stp-off', 31, 31, 9, 6],
        ['stp-off', 31, 3, 9, 8],
        ['stp-off', 2, 31, 9, 10],
        ['stp-off', 31, 31, 9, 12],
        ['stp-off', 31, 31, 9, 14],
        ['stp-off', 31, 31, 9, 16],
        ['stp-off', 31, 31, 9, 18],
        ['mov-rr', 0, 9],
        [ret],
        [lbl, "rt_acr_ctx_init_frame.fail"],
        [movz, 0, 125, 0],
        [movz, 8, 94, 0],
        [svc, 0],
        [b, "rt_acr_ctx_init_frame.fail"]
    ].

%% Emit forward AArch64 assembler IR for the rt_acr_poll fast path.
%% Decrements TC+122880 (30 << 12 = 122880) in x17 and tail-branches to rt_acr_poll_slow when <= 0.
xa_acr_a64_poll_ir() ->
    [
        [lbl, "rt_acr_poll"],
        ['add-i12', 16, 28, 30],
        ['ldr-x', 17, 16, 0],
        ['subs-i', 17, 17, 1],
        ['str-x', 17, 16, 0],
        [bcond, "gt", "rt_acr_poll.ok"],
        [b, "rt_acr_poll_slow"],
        [lbl, "rt_acr_poll.ok"],
        [ret]
    ].

%% Emit forward AArch64 assembler IR for rt_acr_madvise(x0=addr, x1=len, x2=advice) -> x0 and rt_acr_sys_mremap.
%% Linux AArch64 SYS_madvise = 233, SYS_mremap = 216.
xa_acr_a64_madvise_ir() ->
    [
        [lbl, "rt_acr_madvise"],
        [movz, 8, 233, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_mremap"],
        [movz, 8, 216, 0],
        [svc, 0],
        [ret]
    ].

%% Release an actor pin with acquire/release exclusives; tail-call recycle on the last pin.
% local
xa_acr_a64_desc_release_ir() ->
    [
        [lbl, "rt_acr_desc_release"],
        ['add-i', 9, 0, 208],
        [lbl, "rt_acr_desc_release.retry"],
        ['ldaxr-x', 10, 9],
        ['sub-i', 10, 10, 1],
        ['stlxr-x', 11, 10, 9],
        [cbnz, 11, "rt_acr_desc_release.retry"],
        [cbnz, 10, "rt_acr_desc_release.done"],
        [b, "rt_acr_desc_recycle"],
        [lbl, "rt_acr_desc_release.done"],
        [ret]
    ].

%% Prepend the exact number of zero pairs for one region, with no clear-loop overhead.
% local
xa_acr_a64_clear_pairs(Reg, N, Tail) ->
    case (N == 0) of
        true -> Tail;
        false -> xa_acr_a64_clear_pairs(Reg, (N - 1), al_cons(['stp-off', 31, 31, Reg, (2 * (N - 1))], Tail))
    end.

%% Clear a retired descriptor or only the live control/root regions of a TC before reuse.
% local
xa_acr_a64_clear_ir() ->
    _Th1 = [[ret]],
    _Th2 = xa_acr_a64_clear_pairs(1, 8, _Th1),
    _Th3 = al_cons(['add-i12', 1, 0, 30], _Th2),
    _Th4 = al_cons(['str-x', 31, 1, 160], _Th3),
    _Th5 = xa_acr_a64_clear_pairs(1, 10, _Th4),
    _Th6 = al_cons(['add-i12', 1, 0, 17], _Th5),
    _Th7 = xa_acr_a64_clear_pairs(1, 4, _Th6),
    _Th8 = al_cons(['add-i', 1, 1, 4032], _Th7),
    _Th9 = al_cons(['add-i12', 1, 0, 15], _Th8),
    _Th10 = xa_acr_a64_clear_pairs(1, 2, _Th9),
    _Th11 = al_cons(['add-i', 1, 1, 1952], _Th10),
    _Th12 = al_cons(['add-i12', 1, 0, 15], _Th11),
    _Th13 = xa_acr_a64_clear_pairs(0, 32, _Th12),
    _Th14 = al_cons([lbl, "rt_acr_clear_tc"], _Th13),
    _Th15 = al_cons([ret], _Th14),
    _Th16 = xa_acr_a64_clear_pairs(0, 16, _Th15),
    al_cons([lbl, "rt_acr_clear_desc"], _Th16).

%% Combine switch, polling, descriptor lifetime, and memory syscall stubs for the native backend.
xa_acr_a64_switch_runtime_ir() ->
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
    ).

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

