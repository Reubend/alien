// [Alien pure view (ts) | 5 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.

/** Return the 5-byte machine encoding of `wrgsbase rdx` (F3 48 0F AE DA). */
// local
function xaAcrX64WrgsbaseRdxBytes(): unknown {
  return bytesConcat([bytesByte(243n), bytesByte(72n), bytesByte(15n), bytesByte(174n), bytesByte(218n)]);
}

/** Emit forward normalized Alien x86-64 assembler IR for rt_acr_ctx_switch(rdi=out_sp_ptr, rsi=in_sp, rdx=in_tc). */
export function xaAcrX64SwitchIr(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_ctx_switch"),
      testRr(7n, 7n),
      jcc("e", "rt_acr_ctx_switch.fail"),
      testRr(2n, 2n),
      jcc("e", "rt_acr_ctx_switch.fail"),
      movRr(0n, 7n),
      orRr(0n, 2n),
      testRi(0n, 7n),
      jcc("ne", "rt_acr_ctx_switch.fail"),
      leaRm(0n, 6n, -8n),
      leaRm(8n, 4n, -8n),
      orRr(0n, 8n),
      testRi(0n, 15n),
      jcc("ne", "rt_acr_ctx_switch.fail"),
      push(5n),
      push(3n),
      push(12n),
      push(13n),
      push(14n),
      push(15n),
      movMr(7n, 0n, 4n),
      movRrip(11n, "acr_use_fsgsbase"),
      testRr(11n, 11n),
      jcc("e", "rt_acr_ctx_switch.prctl"),
      ascii(xaAcrX64WrgsbaseRdxBytes()),
      label("rt_acr_ctx_switch.gs_done"),
      movRr(4n, 6n),
      pop(15n),
      pop(14n),
      pop(13n),
      pop(12n),
      pop(3n),
      pop(5n),
      ret(),
      label("rt_acr_ctx_switch.prctl"),
      movRr(9n, 6n),
      movRi(0n, 158n),
      movRi(7n, 4097n),
      movRr(6n, 2n),
      syscall(),
      testRr(0n, 0n),
      jcc("ne", "rt_acr_ctx_switch.fail"),
      movRr(6n, 9n),
      jmp("rt_acr_ctx_switch.gs_done"),
      label("rt_acr_ctx_switch.fail"),
      movRi(0n, 231n),
      movRi(7n, 125n),
      syscall(),
      jmp("rt_acr_ctx_switch.fail")
    )
  );
}

/**
 * Emit forward normalized x86-64 IR for the tc-r15 rt_acr_ctx_switch (x86-64 Android): the same contract checks and
 * saved frame, but the incoming TC is installed by `mov r15, rdx` after the callee-save restore instead of a GS base
 * write, so it never executes wrgsbase, arch_prctl or any %gs access (Bionic owns the thread's TLS).
 */
export function xaAcrX64SwitchIrR15(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_ctx_switch"),
      testRr(7n, 7n),
      jcc("e", "rt_acr_ctx_switch.fail"),
      testRr(2n, 2n),
      jcc("e", "rt_acr_ctx_switch.fail"),
      movRr(0n, 7n),
      orRr(0n, 2n),
      testRi(0n, 7n),
      jcc("ne", "rt_acr_ctx_switch.fail"),
      leaRm(0n, 6n, -8n),
      leaRm(8n, 4n, -8n),
      orRr(0n, 8n),
      testRi(0n, 15n),
      jcc("ne", "rt_acr_ctx_switch.fail"),
      push(5n),
      push(3n),
      push(12n),
      push(13n),
      push(14n),
      push(15n),
      movMr(7n, 0n, 4n),
      movRr(4n, 6n),
      pop(15n),
      pop(14n),
      pop(13n),
      pop(12n),
      pop(3n),
      pop(5n),
      movRr(15n, 2n),
      ret(),
      label("rt_acr_ctx_switch.fail"),
      movRi(0n, 231n),
      movRi(7n, 125n),
      syscall(),
      jmp("rt_acr_ctx_switch.fail")
    )
  );
}

/**
 * Emit forward normalized x86-64 IR for rt_acr_ctx_trampoline, which invokes a fresh context entry_fn
 * with SysV 16-byte stack alignment and fail-stops deterministically if entry_fn ever returns.
 */
export function xaAcrX64TrampolineIr(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_ctx_trampoline"),
      movRm(0n, 4n, 8n),
      testRr(0n, 0n),
      jcc("e", "rt_acr_ctx_trampoline.trap"),
      callR(0n),
      label("rt_acr_ctx_trampoline.trap"),
      movRi(0n, 231n),
      movRi(7n, 124n),
      syscall(),
      jmp("rt_acr_ctx_trampoline.trap")
    )
  );
}

/**
 * Emit forward normalized x86-64 IR for rt_acr_ctx_init_frame(rdi=stack_top, rsi=entry_fn, rdx=hp, rcx=hl)
 * returning saved_rsp (stack_top - 72, 8 mod 16) in rax, or fail-stopping with exit code 125 on bad inputs.
 */
export function xaAcrX64InitFrameIr(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_ctx_init_frame"),
      testRr(7n, 7n),
      jcc("e", "rt_acr_ctx_init_frame.fail"),
      testRi(7n, 15n),
      jcc("ne", "rt_acr_ctx_init_frame.fail"),
      testRr(6n, 6n),
      jcc("e", "rt_acr_ctx_init_frame.fail"),
      movMr(7n, -8n, 6n),
      movRi(8n, 0n),
      movMr(7n, -16n, 8n),
      leaRip(9n, "rt_acr_ctx_trampoline"),
      movMr(7n, -24n, 9n),
      movMr(7n, -32n, 8n),
      movRi(10n, 7n),
      movMr(7n, -40n, 10n),
      movMr(7n, -48n, 2n),
      movMr(7n, -56n, 1n),
      movMr(7n, -64n, 10n),
      movMr(7n, -72n, 10n),
      leaRm(0n, 7n, -72n),
      ret(),
      label("rt_acr_ctx_init_frame.fail"),
      movRi(0n, 231n),
      movRi(7n, 125n),
      syscall(),
      jmp("rt_acr_ctx_init_frame.fail")
    )
  );
}

