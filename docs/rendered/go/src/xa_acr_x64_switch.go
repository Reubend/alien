// [Alien pure view (go) | 5 fns, 0 structs | 0 effectful]
package alien

// Return the 5-byte machine encoding of `wrgsbase rdx` (F3 48 0F AE DA).
// local
func xaAcrX64WrgsbaseRdxBytes() any {
	return bytesConcat([]any{bytesByte(243), bytesByte(72), bytesByte(15), bytesByte(174), bytesByte(218)})
}

// Emit forward normalized Alien x86-64 assembler IR for rt_acr_ctx_switch(rdi=out_sp_ptr, rsi=in_sp, rdx=in_tc).
func xaAcrX64SwitchIr() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_ctx_switch"),
			testRr(7, 7),
			jcc("e", "rt_acr_ctx_switch.fail"),
			testRr(2, 2),
			jcc("e", "rt_acr_ctx_switch.fail"),
			movRr(0, 7),
			orRr(0, 2),
			testRi(0, 7),
			jcc("ne", "rt_acr_ctx_switch.fail"),
			leaRm(0, 6, -8),
			leaRm(8, 4, -8),
			orRr(0, 8),
			testRi(0, 15),
			jcc("ne", "rt_acr_ctx_switch.fail"),
			push(5),
			push(3),
			push(12),
			push(13),
			push(14),
			push(15),
			movMr(7, 0, 4),
			movRrip(11, "acr_use_fsgsbase"),
			testRr(11, 11),
			jcc("e", "rt_acr_ctx_switch.prctl"),
			ascii(xaAcrX64WrgsbaseRdxBytes()),
			label("rt_acr_ctx_switch.gs_done"),
			movRr(4, 6),
			pop(15),
			pop(14),
			pop(13),
			pop(12),
			pop(3),
			pop(5),
			ret(),
			label("rt_acr_ctx_switch.prctl"),
			movRr(9, 6),
			movRi(0, 158),
			movRi(7, 4097),
			movRr(6, 2),
			syscall(),
			testRr(0, 0),
			jcc("ne", "rt_acr_ctx_switch.fail"),
			movRr(6, 9),
			jmp("rt_acr_ctx_switch.gs_done"),
			label("rt_acr_ctx_switch.fail"),
			movRi(0, 231),
			movRi(7, 125),
			syscall(),
			jmp("rt_acr_ctx_switch.fail"),
		),
	)
}

// Emit forward normalized x86-64 IR for the tc-r15 rt_acr_ctx_switch (x86-64 Android): the same contract checks and
// saved frame, but the incoming TC is installed by `mov r15, rdx` after the callee-save restore instead of a GS base
// write, so it never executes wrgsbase, arch_prctl or any %gs access (Bionic owns the thread's TLS).
func xaAcrX64SwitchIrR15() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_ctx_switch"),
			testRr(7, 7),
			jcc("e", "rt_acr_ctx_switch.fail"),
			testRr(2, 2),
			jcc("e", "rt_acr_ctx_switch.fail"),
			movRr(0, 7),
			orRr(0, 2),
			testRi(0, 7),
			jcc("ne", "rt_acr_ctx_switch.fail"),
			leaRm(0, 6, -8),
			leaRm(8, 4, -8),
			orRr(0, 8),
			testRi(0, 15),
			jcc("ne", "rt_acr_ctx_switch.fail"),
			push(5),
			push(3),
			push(12),
			push(13),
			push(14),
			push(15),
			movMr(7, 0, 4),
			movRr(4, 6),
			pop(15),
			pop(14),
			pop(13),
			pop(12),
			pop(3),
			pop(5),
			movRr(15, 2),
			ret(),
			label("rt_acr_ctx_switch.fail"),
			movRi(0, 231),
			movRi(7, 125),
			syscall(),
			jmp("rt_acr_ctx_switch.fail"),
		),
	)
}

// Emit forward normalized x86-64 IR for rt_acr_ctx_trampoline, which invokes a fresh context entry_fn
// with SysV 16-byte stack alignment and fail-stops deterministically if entry_fn ever returns.
func xaAcrX64TrampolineIr() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_ctx_trampoline"),
			movRm(0, 4, 8),
			testRr(0, 0),
			jcc("e", "rt_acr_ctx_trampoline.trap"),
			callR(0),
			label("rt_acr_ctx_trampoline.trap"),
			movRi(0, 231),
			movRi(7, 124),
			syscall(),
			jmp("rt_acr_ctx_trampoline.trap"),
		),
	)
}

// Emit forward normalized x86-64 IR for rt_acr_ctx_init_frame(rdi=stack_top, rsi=entry_fn, rdx=hp, rcx=hl)
// returning saved_rsp (stack_top - 72, 8 mod 16) in rax, or fail-stopping with exit code 125 on bad inputs.
func xaAcrX64InitFrameIr() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_ctx_init_frame"),
			testRr(7, 7),
			jcc("e", "rt_acr_ctx_init_frame.fail"),
			testRi(7, 15),
			jcc("ne", "rt_acr_ctx_init_frame.fail"),
			testRr(6, 6),
			jcc("e", "rt_acr_ctx_init_frame.fail"),
			movMr(7, -8, 6),
			movRi(8, 0),
			movMr(7, -16, 8),
			leaRip(9, "rt_acr_ctx_trampoline"),
			movMr(7, -24, 9),
			movMr(7, -32, 8),
			movRi(10, 7),
			movMr(7, -40, 10),
			movMr(7, -48, 2),
			movMr(7, -56, 1),
			movMr(7, -64, 10),
			movMr(7, -72, 10),
			leaRm(0, 7, -72),
			ret(),
			label("rt_acr_ctx_init_frame.fail"),
			movRi(0, 231),
			movRi(7, 125),
			syscall(),
			jmp("rt_acr_ctx_init_frame.fail"),
		),
	)
}

