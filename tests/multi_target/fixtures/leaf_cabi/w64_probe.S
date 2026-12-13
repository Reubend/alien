/* tests/multi_target/fixtures/leaf_cabi/w64_probe.S -- Test #11 Win64 nonvolatile probe for the Linux x86-64 host that
 * executes Win64 leaf code (host_w64.c). w64_probe_f(fn, a, b, c, d) loads distinct patterns into rbx, rbp, rdi, rsi,
 * r12..r15 and BOTH 64-bit halves of xmm6..xmm15, calls fn with the Win64 convention (a..d in xmm0..xmm3, 32 B shadow
 * space, rsp 16 B aligned at the call), and sets w64_bad when any of them changed; the double result stays in xmm0. */
        .text
        .globl w64_probe_f
        .globl w64_probe_f8
        .globl w64_probe_i10
        .globl w64_probe_bad_rbx
        .globl w64_probe_bad_xmm6
        .globl w64_probe_bad_stk
        .globl w64_bad
w64_probe_i10:
        movq %rdi, %rax
        pushq %rbx
        pushq %rbp
        pushq %r12
        pushq %r13
        pushq %r14
        pushq %r15
        subq $88, %rsp
        movq %rsp, w64_sp0(%rip)
        movq 32(%rsi), %r10
        movq %r10, 32(%rsp)
        movq %r10, w64_stk_ref+0(%rip)
        movq 40(%rsi), %r10
        movq %r10, 40(%rsp)
        movq %r10, w64_stk_ref+8(%rip)
        movq 48(%rsi), %r10
        movq %r10, 48(%rsp)
        movq %r10, w64_stk_ref+16(%rip)
        movq 56(%rsi), %r10
        movq %r10, 56(%rsp)
        movq %r10, w64_stk_ref+24(%rip)
        movq 64(%rsi), %r10
        movq %r10, 64(%rsp)
        movq %r10, w64_stk_ref+32(%rip)
        movq 72(%rsi), %r10
        movq %r10, 72(%rsp)
        movq %r10, w64_stk_ref+40(%rip)
        movq 0(%rsi), %rcx
        movq 8(%rsi), %rdx
        movq 16(%rsi), %r8
        movq 24(%rsi), %r9
        movdqu w64_pat+0(%rip), %xmm6
        movdqu w64_pat+16(%rip), %xmm7
        movdqu w64_pat+32(%rip), %xmm8
        movdqu w64_pat+48(%rip), %xmm9
        movdqu w64_pat+64(%rip), %xmm10
        movdqu w64_pat+80(%rip), %xmm11
        movdqu w64_pat+96(%rip), %xmm12
        movdqu w64_pat+112(%rip), %xmm13
        movdqu w64_pat+128(%rip), %xmm14
        movdqu w64_pat+144(%rip), %xmm15
        movabsq $0x1111111111111111, %rbx
        movabsq $0x2222222222222222, %rbp
        movabsq $0x3333333333333333, %r12
        movabsq $0x4444444444444444, %r13
        movabsq $0x5555555555555555, %r14
        movabsq $0x6666666666666666, %r15
        movabsq $0x7777777777777777, %rdi
        movabsq $0x8888888888888888, %rsi
        call *%rax
        movq %rax, w64_ret(%rip)
        cmpq w64_sp0(%rip), %rsp
        jne 6f
        movq 32(%rsp), %r10
        cmpq w64_stk_ref+0(%rip), %r10
        jne 6f
        movq 40(%rsp), %r10
        cmpq w64_stk_ref+8(%rip), %r10
        jne 6f
        movq 48(%rsp), %r10
        cmpq w64_stk_ref+16(%rip), %r10
        jne 6f
        movq 56(%rsp), %r10
        cmpq w64_stk_ref+24(%rip), %r10
        jne 6f
        movq 64(%rsp), %r10
        cmpq w64_stk_ref+32(%rip), %r10
        jne 6f
        movq 72(%rsp), %r10
        cmpq w64_stk_ref+40(%rip), %r10
        jne 6f
        movabsq $0x1111111111111111, %r10
        cmpq %r10, %rbx
        jne 6f
        movabsq $0x2222222222222222, %r10
        cmpq %r10, %rbp
        jne 6f
        movabsq $0x3333333333333333, %r10
        cmpq %r10, %r12
        jne 6f
        movabsq $0x4444444444444444, %r10
        cmpq %r10, %r13
        jne 6f
        movabsq $0x5555555555555555, %r10
        cmpq %r10, %r14
        jne 6f
        movabsq $0x6666666666666666, %r10
        cmpq %r10, %r15
        jne 6f
        movabsq $0x7777777777777777, %r10
        cmpq %r10, %rdi
        jne 6f
        movabsq $0x8888888888888888, %r10
        cmpq %r10, %rsi
        jne 6f
        movdqu w64_pat+0(%rip), %xmm1
        pcmpeqb %xmm6, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+16(%rip), %xmm1
        pcmpeqb %xmm7, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+32(%rip), %xmm1
        pcmpeqb %xmm8, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+48(%rip), %xmm1
        pcmpeqb %xmm9, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+64(%rip), %xmm1
        pcmpeqb %xmm10, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+80(%rip), %xmm1
        pcmpeqb %xmm11, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+96(%rip), %xmm1
        pcmpeqb %xmm12, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+112(%rip), %xmm1
        pcmpeqb %xmm13, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+128(%rip), %xmm1
        pcmpeqb %xmm14, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 6f
        movdqu w64_pat+144(%rip), %xmm1
        pcmpeqb %xmm15, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        je 7f
6:      movl $1, w64_bad(%rip)
        movq w64_sp0(%rip), %rsp
7:      movq w64_ret(%rip), %rax
        addq $88, %rsp
        popq %r15
        popq %r14
        popq %r13
        popq %r12
        popq %rbp
        popq %rbx
        ret
w64_probe_bad_rbx:
        xorq $1, %rbx
        xorl %eax, %eax
        ret
w64_probe_bad_xmm6:
        pxor %xmm6, %xmm6
        xorl %eax, %eax
        ret
w64_probe_bad_stk:
        xorq $1, 40(%rsp)
        xorl %eax, %eax
        ret
w64_probe_f8:
        movq %rdi, %rax
        pushq %rbx
        pushq %rbp
        pushq %r12
        pushq %r13
        pushq %r14
        pushq %r15
        subq $72, %rsp
        movsd %xmm4, 32(%rsp)
        movsd %xmm5, 40(%rsp)
        movsd %xmm6, 48(%rsp)
        movsd %xmm7, 56(%rsp)
        movsd %xmm4, w64_stk_ref+0(%rip)
        movsd %xmm5, w64_stk_ref+8(%rip)
        movsd %xmm6, w64_stk_ref+16(%rip)
        movsd %xmm7, w64_stk_ref+24(%rip)
        movdqu w64_pat+0(%rip), %xmm6
        movdqu w64_pat+16(%rip), %xmm7
        movdqu w64_pat+32(%rip), %xmm8
        movdqu w64_pat+48(%rip), %xmm9
        movdqu w64_pat+64(%rip), %xmm10
        movdqu w64_pat+80(%rip), %xmm11
        movdqu w64_pat+96(%rip), %xmm12
        movdqu w64_pat+112(%rip), %xmm13
        movdqu w64_pat+128(%rip), %xmm14
        movdqu w64_pat+144(%rip), %xmm15
        movabsq $0x1111111111111111, %rbx
        movabsq $0x2222222222222222, %rbp
        movabsq $0x3333333333333333, %r12
        movabsq $0x4444444444444444, %r13
        movabsq $0x5555555555555555, %r14
        movabsq $0x6666666666666666, %r15
        movabsq $0x7777777777777777, %rdi
        movabsq $0x8888888888888888, %rsi
        call *%rax
        movq 32(%rsp), %r10
        cmpq w64_stk_ref+0(%rip), %r10
        jne 8f
        movq 40(%rsp), %r10
        cmpq w64_stk_ref+8(%rip), %r10
        jne 8f
        movq 48(%rsp), %r10
        cmpq w64_stk_ref+16(%rip), %r10
        jne 8f
        movq 56(%rsp), %r10
        cmpq w64_stk_ref+24(%rip), %r10
        jne 8f
        movabsq $0x1111111111111111, %r10
        cmpq %r10, %rbx
        jne 8f
        movabsq $0x2222222222222222, %r10
        cmpq %r10, %rbp
        jne 8f
        movabsq $0x3333333333333333, %r10
        cmpq %r10, %r12
        jne 8f
        movabsq $0x4444444444444444, %r10
        cmpq %r10, %r13
        jne 8f
        movabsq $0x5555555555555555, %r10
        cmpq %r10, %r14
        jne 8f
        movabsq $0x6666666666666666, %r10
        cmpq %r10, %r15
        jne 8f
        movabsq $0x7777777777777777, %r10
        cmpq %r10, %rdi
        jne 8f
        movabsq $0x8888888888888888, %r10
        cmpq %r10, %rsi
        jne 8f
        movdqu w64_pat+0(%rip), %xmm1
        pcmpeqb %xmm6, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+16(%rip), %xmm1
        pcmpeqb %xmm7, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+32(%rip), %xmm1
        pcmpeqb %xmm8, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+48(%rip), %xmm1
        pcmpeqb %xmm9, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+64(%rip), %xmm1
        pcmpeqb %xmm10, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+80(%rip), %xmm1
        pcmpeqb %xmm11, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+96(%rip), %xmm1
        pcmpeqb %xmm12, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+112(%rip), %xmm1
        pcmpeqb %xmm13, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+128(%rip), %xmm1
        pcmpeqb %xmm14, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 8f
        movdqu w64_pat+144(%rip), %xmm1
        pcmpeqb %xmm15, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        je 9f
8:      movl $1, w64_bad(%rip)
9:      addq $72, %rsp
        popq %r15
        popq %r14
        popq %r13
        popq %r12
        popq %rbp
        popq %rbx
        ret
w64_probe_f:
        movq %rdi, %rax
        pushq %rbx
        pushq %rbp
        pushq %r12
        pushq %r13
        pushq %r14
        pushq %r15
        subq $40, %rsp
        movdqu w64_pat+0(%rip), %xmm6
        movdqu w64_pat+16(%rip), %xmm7
        movdqu w64_pat+32(%rip), %xmm8
        movdqu w64_pat+48(%rip), %xmm9
        movdqu w64_pat+64(%rip), %xmm10
        movdqu w64_pat+80(%rip), %xmm11
        movdqu w64_pat+96(%rip), %xmm12
        movdqu w64_pat+112(%rip), %xmm13
        movdqu w64_pat+128(%rip), %xmm14
        movdqu w64_pat+144(%rip), %xmm15
        movabsq $0x1111111111111111, %rbx
        movabsq $0x2222222222222222, %rbp
        movabsq $0x3333333333333333, %r12
        movabsq $0x4444444444444444, %r13
        movabsq $0x5555555555555555, %r14
        movabsq $0x6666666666666666, %r15
        movabsq $0x7777777777777777, %rdi
        movabsq $0x8888888888888888, %rsi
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
        jne 2f
        movabsq $0x7777777777777777, %r10
        cmpq %r10, %rdi
        jne 2f
        movabsq $0x8888888888888888, %r10
        cmpq %r10, %rsi
        jne 2f
        movdqu w64_pat+0(%rip), %xmm1
        pcmpeqb %xmm6, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+16(%rip), %xmm1
        pcmpeqb %xmm7, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+32(%rip), %xmm1
        pcmpeqb %xmm8, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+48(%rip), %xmm1
        pcmpeqb %xmm9, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+64(%rip), %xmm1
        pcmpeqb %xmm10, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+80(%rip), %xmm1
        pcmpeqb %xmm11, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+96(%rip), %xmm1
        pcmpeqb %xmm12, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+112(%rip), %xmm1
        pcmpeqb %xmm13, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+128(%rip), %xmm1
        pcmpeqb %xmm14, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        jne 2f
        movdqu w64_pat+144(%rip), %xmm1
        pcmpeqb %xmm15, %xmm1
        pmovmskb %xmm1, %r10d
        cmpl $0xffff, %r10d
        je 3f
2:      movl $1, w64_bad(%rip)
3:      addq $40, %rsp
        popq %r15
        popq %r14
        popq %r13
        popq %r12
        popq %rbp
        popq %rbx
        ret
        .data
        .balign 16
w64_pat:
        .quad 0x0606060606060606, 0x6006600660066006
        .quad 0x0707070707070707, 0x7007700770077007
        .quad 0x0808080808080808, 0x8008800880088008
        .quad 0x0909090909090909, 0x9009900990099009
        .quad 0x0a0a0a0a0a0a0a0a, 0xa00aa00aa00aa00a
        .quad 0x0b0b0b0b0b0b0b0b, 0xb00bb00bb00bb00b
        .quad 0x0c0c0c0c0c0c0c0c, 0xc00cc00cc00cc00c
        .quad 0x0d0d0d0d0d0d0d0d, 0xd00dd00dd00dd00d
        .quad 0x0e0e0e0e0e0e0e0e, 0xe00ee00ee00ee00e
        .quad 0x0f0f0f0f0f0f0f0f, 0xf00ff00ff00ff00f
w64_stk_ref:
        .quad 0, 0, 0, 0, 0, 0
w64_ret: .quad 0
w64_sp0: .quad 0
w64_bad: .long 0
        .section .note.GNU-stack,"",@progbits
