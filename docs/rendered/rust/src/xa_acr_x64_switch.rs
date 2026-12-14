// [Alien pure view (rust) | 5 fns, 0 structs | 0 effectful]

/// Return the 5-byte machine encoding of `wrgsbase rdx` (F3 48 0F AE DA).
// local
fn xa_acr_x64_wrgsbase_rdx_bytes() -> Val {
    bytes_concat(vec![bytes_byte(243), bytes_byte(72), bytes_byte(15), bytes_byte(174), bytes_byte(218)])
}

/// Emit forward normalized Alien x86-64 assembler IR for rt_acr_ctx_switch(rdi=out_sp_ptr, rsi=in_sp, rdx=in_tc).
pub fn xa_acr_x64_switch_ir() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_acr_ctx_switch"),
            test_rr(7, 7),
            jcc("e", "rt_acr_ctx_switch.fail"),
            test_rr(2, 2),
            jcc("e", "rt_acr_ctx_switch.fail"),
            mov_rr(0, 7),
            or_rr(0, 2),
            test_ri(0, 7),
            jcc("ne", "rt_acr_ctx_switch.fail"),
            lea_rm(0, 6, -8),
            lea_rm(8, 4, -8),
            or_rr(0, 8),
            test_ri(0, 15),
            jcc("ne", "rt_acr_ctx_switch.fail"),
            push(5),
            push(3),
            push(12),
            push(13),
            push(14),
            push(15),
            mov_mr(7, 0, 4),
            mov_rrip(11, "acr_use_fsgsbase"),
            test_rr(11, 11),
            jcc("e", "rt_acr_ctx_switch.prctl"),
            ascii(xa_acr_x64_wrgsbase_rdx_bytes()),
            label("rt_acr_ctx_switch.gs_done"),
            mov_rr(4, 6),
            pop(15),
            pop(14),
            pop(13),
            pop(12),
            pop(3),
            pop(5),
            ret(),
            label("rt_acr_ctx_switch.prctl"),
            mov_rr(9, 6),
            mov_ri(0, 158),
            mov_ri(7, 4097),
            mov_rr(6, 2),
            syscall(),
            test_rr(0, 0),
            jcc("ne", "rt_acr_ctx_switch.fail"),
            mov_rr(6, 9),
            jmp("rt_acr_ctx_switch.gs_done"),
            label("rt_acr_ctx_switch.fail"),
            mov_ri(0, 231),
            mov_ri(7, 125),
            syscall(),
            jmp("rt_acr_ctx_switch.fail")
        )
    )
}

/// Emit forward normalized x86-64 IR for the tc-r15 rt_acr_ctx_switch (x86-64 Android): the same contract checks and
/// saved frame, but the incoming TC is installed by `mov r15, rdx` after the callee-save restore instead of a GS base
/// write, so it never executes wrgsbase, arch_prctl or any %gs access (Bionic owns the thread's TLS).
pub fn xa_acr_x64_switch_ir_r15() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_acr_ctx_switch"),
            test_rr(7, 7),
            jcc("e", "rt_acr_ctx_switch.fail"),
            test_rr(2, 2),
            jcc("e", "rt_acr_ctx_switch.fail"),
            mov_rr(0, 7),
            or_rr(0, 2),
            test_ri(0, 7),
            jcc("ne", "rt_acr_ctx_switch.fail"),
            lea_rm(0, 6, -8),
            lea_rm(8, 4, -8),
            or_rr(0, 8),
            test_ri(0, 15),
            jcc("ne", "rt_acr_ctx_switch.fail"),
            push(5),
            push(3),
            push(12),
            push(13),
            push(14),
            push(15),
            mov_mr(7, 0, 4),
            mov_rr(4, 6),
            pop(15),
            pop(14),
            pop(13),
            pop(12),
            pop(3),
            pop(5),
            mov_rr(15, 2),
            ret(),
            label("rt_acr_ctx_switch.fail"),
            mov_ri(0, 231),
            mov_ri(7, 125),
            syscall(),
            jmp("rt_acr_ctx_switch.fail")
        )
    )
}

/// Emit forward normalized x86-64 IR for rt_acr_ctx_trampoline, which invokes a fresh context entry_fn
/// with SysV 16-byte stack alignment and fail-stops deterministically if entry_fn ever returns.
pub fn xa_acr_x64_trampoline_ir() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_acr_ctx_trampoline"),
            mov_rm(0, 4, 8),
            test_rr(0, 0),
            jcc("e", "rt_acr_ctx_trampoline.trap"),
            call_r(0),
            label("rt_acr_ctx_trampoline.trap"),
            mov_ri(0, 231),
            mov_ri(7, 124),
            syscall(),
            jmp("rt_acr_ctx_trampoline.trap")
        )
    )
}

/// Emit forward normalized x86-64 IR for rt_acr_ctx_init_frame(rdi=stack_top, rsi=entry_fn, rdx=hp, rcx=hl)
/// returning saved_rsp (stack_top - 72, 8 mod 16) in rax, or fail-stopping with exit code 125 on bad inputs.
pub fn xa_acr_x64_init_frame_ir() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_acr_ctx_init_frame"),
            test_rr(7, 7),
            jcc("e", "rt_acr_ctx_init_frame.fail"),
            test_ri(7, 15),
            jcc("ne", "rt_acr_ctx_init_frame.fail"),
            test_rr(6, 6),
            jcc("e", "rt_acr_ctx_init_frame.fail"),
            mov_mr(7, -8, 6),
            mov_ri(8, 0),
            mov_mr(7, -16, 8),
            lea_rip(9, "rt_acr_ctx_trampoline"),
            mov_mr(7, -24, 9),
            mov_mr(7, -32, 8),
            mov_ri(10, 7),
            mov_mr(7, -40, 10),
            mov_mr(7, -48, 2),
            mov_mr(7, -56, 1),
            mov_mr(7, -64, 10),
            mov_mr(7, -72, 10),
            lea_rm(0, 7, -72),
            ret(),
            label("rt_acr_ctx_init_frame.fail"),
            mov_ri(0, 231),
            mov_ri(7, 125),
            syscall(),
            jmp("rt_acr_ctx_init_frame.fail")
        )
    )
}

