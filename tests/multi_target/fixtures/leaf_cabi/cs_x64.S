/* tests/multi_target/fixtures/leaf_cabi/cs_x64.S -- Test #11 callee-saved probe for x86-64 SysV hosts: loads distinct
 * patterns into rbx, rbp, and r12..r15, calls fn, and sets cs_bad when any of them changed. cs_probe4(fn, a, b, c, d)
 * passes four integer arguments; cs_probe_f(fn, x0..x3) leaves the four double arguments in xmm0..xmm3. Both carry CFI,
 * so a debugger stopped inside fn unwinds through the probe to its caller and recovers the six patterns (Test #12). */
        .text
        .globl cs_probe4
        .globl cs_probe_f
        .globl cs_bad
cs_probe4:
        .cfi_startproc
        movq %rdi, %rax
        movq %rsi, %rdi
        movq %rdx, %rsi
        movq %rcx, %rdx
        movq %r8, %rcx
        jmp 1f
        .cfi_endproc
cs_probe_f:
        .cfi_startproc
        movq %rdi, %rax
1:      pushq %rbx
        .cfi_adjust_cfa_offset 8
        .cfi_offset %rbx, -16
        pushq %rbp
        .cfi_adjust_cfa_offset 8
        .cfi_offset %rbp, -24
        pushq %r12
        .cfi_adjust_cfa_offset 8
        .cfi_offset %r12, -32
        pushq %r13
        .cfi_adjust_cfa_offset 8
        .cfi_offset %r13, -40
        pushq %r14
        .cfi_adjust_cfa_offset 8
        .cfi_offset %r14, -48
        pushq %r15
        .cfi_adjust_cfa_offset 8
        .cfi_offset %r15, -56
        subq $8, %rsp
        .cfi_adjust_cfa_offset 8
        movabsq $0x1111111111111111, %rbx
        movabsq $0x2222222222222222, %rbp
        movabsq $0x3333333333333333, %r12
        movabsq $0x4444444444444444, %r13
        movabsq $0x5555555555555555, %r14
        movabsq $0x6666666666666666, %r15
        call *%rax
        movabsq $0x1111111111111111, %r10
        cmpq %r10, %rbx
        jne 2f
        movabsq $0x2222222222222222, %r10
        cmpq %r10, %rbp
        jne 2f
        movabsq $0x3333333333333333, %r10
        cmpq %r10, %r12
        jne 2f
        movabsq $0x4444444444444444, %r10
        cmpq %r10, %r13
        jne 2f
        movabsq $0x5555555555555555, %r10
        cmpq %r10, %r14
        jne 2f
        movabsq $0x6666666666666666, %r10
        cmpq %r10, %r15
        je 3f
2:      movl $1, cs_bad(%rip)
3:      addq $8, %rsp
        .cfi_adjust_cfa_offset -8
        popq %r15
        .cfi_adjust_cfa_offset -8
        .cfi_restore %r15
        popq %r14
        .cfi_adjust_cfa_offset -8
        .cfi_restore %r14
        popq %r13
        .cfi_adjust_cfa_offset -8
        .cfi_restore %r13
        popq %r12
        .cfi_adjust_cfa_offset -8
        .cfi_restore %r12
        popq %rbp
        .cfi_adjust_cfa_offset -8
        .cfi_restore %rbp
        popq %rbx
        .cfi_adjust_cfa_offset -8
        .cfi_restore %rbx
        ret
        .cfi_endproc
        .data
cs_bad: .long 0
        .section .note.GNU-stack,"",@progbits
