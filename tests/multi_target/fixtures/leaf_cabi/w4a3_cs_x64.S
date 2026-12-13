/* tests/multi_target/fixtures/leaf_cabi/w4a3_cs_x64.S -- Wave 4A-3 Test #11 SysV / Android x86-64 raw-slot
 * callee-saved & caller-stack immutability canary probe.
 * ctx = u64[27] = { fn, gp[6], fp[8], nstk, stk[8], out_rax, out_xmm0, bad }.
 * Copies nstk raw 8-byte stack slots verbatim (preserving dirty upper bits in narrow slots), loads distinct canary
 * patterns into rbx/rbp/r12..r15, calls fn, and checks rbx/rbp/r12..r15 (bits 0..5), rsp (bit 6), and every caller
 * stack slot (bit 7). Also exposes negative-control helpers proving the canary catches clobbers. */
        .data
        .p2align 3
w4a3_sv_ctx:  .quad 0
w4a3_sv_rsp0: .quad 0
        .text
        .globl w4a3_sv_call
        .globl w4a3_sv_bad_rbx
        .globl w4a3_sv_bad_stk
w4a3_sv_call:
        pushq %rbx
        pushq %rbp
        pushq %r12
        pushq %r13
        pushq %r14
        pushq %r15
        subq $72, %rsp
        movq %rdi, w4a3_sv_ctx(%rip)
        movq 120(%rdi), %rcx      /* nstk at 8*15 = 120 */
        xorq %rax, %rax
1:      cmpq %rcx, %rax
        jge 2f
        movq 128(%rdi,%rax,8), %rdx
        movq %rdx, (%rsp,%rax,8)
        incq %rax
        jmp 1b
2:      movq %rsp, w4a3_sv_rsp0(%rip)
        movq 56(%rdi), %xmm0
        movq 64(%rdi), %xmm1
        movq 72(%rdi), %xmm2
        movq 80(%rdi), %xmm3
        movq 88(%rdi), %xmm4
        movq 96(%rdi), %xmm5
        movq 104(%rdi), %xmm6
        movq 112(%rdi), %xmm7
        movq 0(%rdi), %r11
        movq 16(%rdi), %rsi
        movq 24(%rdi), %rdx
        movq 32(%rdi), %rcx
        movq 40(%rdi), %r8
        movq 48(%rdi), %r9
        movq 8(%rdi), %rdi
        movabsq $0x1111111111111111, %rbx
        movabsq $0x2222222222222222, %rbp
        movabsq $0x3333333333333333, %r12
        movabsq $0x4444444444444444, %r13
        movabsq $0x5555555555555555, %r14
        movabsq $0x6666666666666666, %r15
        movabsq $0x0BADC0DE0BADC0DE, %rax
        movabsq $0x0BADC0DE0BADC0DE, %r10
        call *%r11
        movq w4a3_sv_ctx(%rip), %r11
        movq %rax, 192(%r11)      /* out_rax at 8*24 */
        movq %xmm0, 200(%r11)     /* out_xmm0 at 8*25 */
        xorq %r10, %r10
        movabsq $0x1111111111111111, %rax
        cmpq %rax, %rbx
        je 3f
        orq $1, %r10
3:      movabsq $0x2222222222222222, %rax
        cmpq %rax, %rbp
        je 3f
        orq $2, %r10
3:      movabsq $0x3333333333333333, %rax
        cmpq %rax, %r12
        je 3f
        orq $4, %r10
3:      movabsq $0x4444444444444444, %rax
        cmpq %rax, %r13
        je 3f
        orq $8, %r10
3:      movabsq $0x5555555555555555, %rax
        cmpq %rax, %r14
        je 3f
        orq $16, %r10
3:      movabsq $0x6666666666666666, %rax
        cmpq %rax, %r15
        je 3f
        orq $32, %r10
3:      cmpq w4a3_sv_rsp0(%rip), %rsp
        je 3f
        orq $64, %r10
        movq w4a3_sv_rsp0(%rip), %rsp
3:      movq 120(%r11), %rcx
        xorq %rax, %rax
4:      cmpq %rcx, %rax
        jge 5f
        movq 128(%r11,%rax,8), %rdx
        cmpq %rdx, (%rsp,%rax,8)
        je 6f
        orq $128, %r10
6:      incq %rax
        jmp 4b
5:      movq %r10, 208(%r11)      /* bad at 8*26 */
        addq $72, %rsp
        popq %r15
        popq %r14
        popq %r13
        popq %r12
        popq %rbp
        popq %rbx
        ret

w4a3_sv_bad_rbx:
        xorq $1, %rbx
        xorq %rax, %rax
        ret

w4a3_sv_bad_stk:
        xorq $1, 8(%rsp)
        xorq %rax, %rax
        ret
        .section .note.GNU-stack,"",@progbits
