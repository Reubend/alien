/* tests/multi_target/fixtures/leaf_cabi/w4a3_cs_a64.S -- Wave 4A-3 Test #11 AArch64 raw-slot callee-saved,
 * caller-stack immutability, and below-SP canary probe.
 * ctx = u64[30] = { fn, gp[8], fp[8], nbytes, stk[8] (64 raw bytes), out_x0, out_d0, bad, frame_guard }.
 * Copies 64 raw stack bytes verbatim (preserving dirty upper bits in narrow slots), optionally paints a 256-byte
 * below-SP canary at [sp - frame_guard - 256, sp - frame_guard) when frame_guard != ~0ULL, loads distinct canary
 * patterns into x19..x29 and d8..d15, calls fn, and checks x19..x29 (bits 0..10), d8..d15 (bits 11..18), sp (bit 19),
 * all 64 caller stack bytes (bit 20), and the 256-byte below-SP canary (bit 21). Also exposes negative controls. */
        .data
        .p2align 3
        .globl w4a3_a64_sp0
w4a3_a64_ctx: .quad 0
w4a3_a64_sp0: .quad 0
        .text
        .globl w4a3_a64_call
        .globl w4a3_a64_bad_x19
        .globl w4a3_a64_bad_d8
        .globl w4a3_a64_bad_stk
        .globl w4a3_a64_bad_below_sp
        .globl w4a3_a64_bad_below_fp
        .p2align 2
w4a3_a64_call:
        stp x29, x30, [sp, #-16]!
        mov x29, sp
        stp x19, x20, [sp, #-16]!
        stp x21, x22, [sp, #-16]!
        stp x23, x24, [sp, #-16]!
        stp x25, x26, [sp, #-16]!
        stp x27, x28, [sp, #-16]!
        stp d8, d9, [sp, #-16]!
        stp d10, d11, [sp, #-16]!
        stp d12, d13, [sp, #-16]!
        stp d14, d15, [sp, #-16]!
        sub sp, sp, #64
        adrp x9, w4a3_a64_ctx
        str x0, [x9, :lo12:w4a3_a64_ctx]
        ldp x10, x11, [x0, #144]
        stp x10, x11, [sp, #0]
        ldp x10, x11, [x0, #160]
        stp x10, x11, [sp, #16]
        ldp x10, x11, [x0, #176]
        stp x10, x11, [sp, #32]
        ldp x10, x11, [x0, #192]
        stp x10, x11, [sp, #48]
        mov x10, sp
        adrp x9, w4a3_a64_sp0
        str x10, [x9, :lo12:w4a3_a64_sp0]
        ldr x12, [x0, #232]
        cmn x12, #1
        b.eq 2f
        sub sp, sp, x12
        sub sp, sp, #256
        ldr x13, =0xa5a5a5a5a5a5a5a5
        mov x14, #0
3:      str x13, [sp, x14]
        add x14, x14, #8
        cmp x14, #256
        b.lt 3b
        add sp, sp, #256
        add sp, sp, x12
2:
        ldp d0, d1, [x0, #72]
        ldp d2, d3, [x0, #88]
        ldp d4, d5, [x0, #104]
        ldp d6, d7, [x0, #120]
        ldr x16, [x0, #0]
        ldp x2, x3, [x0, #24]
        ldp x4, x5, [x0, #40]
        ldp x6, x7, [x0, #56]
        ldp x0, x1, [x0, #8]
        ldr x19, =0x1919191919191919
        ldr x20, =0x2020202020202020
        ldr x21, =0x2121212121212121
        ldr x22, =0x2222222222222222
        ldr x23, =0x2323232323232323
        ldr x24, =0x2424242424242424
        ldr x25, =0x2525252525252525
        ldr x26, =0x2626262626262626
        ldr x27, =0x2727272727272727
        ldr x28, =0x2828282828282828
        ldr x29, =0x2929292929292929
        ldr x9, =0x0808080808080808
        fmov d8, x9
        ldr x9, =0x0909090909090909
        fmov d9, x9
        ldr x9, =0x1010101010101010
        fmov d10, x9
        ldr x9, =0x1111111111111111
        fmov d11, x9
        ldr x9, =0x1212121212121212
        fmov d12, x9
        ldr x9, =0x1313131313131313
        fmov d13, x9
        ldr x9, =0x1414141414141414
        fmov d14, x9
        ldr x9, =0x1515151515151515
        fmov d15, x9
        blr x16
        adrp x9, w4a3_a64_ctx
        ldr x9, [x9, :lo12:w4a3_a64_ctx]
        str x0, [x9, #208]
        str d0, [x9, #216]
        mov x10, #0
        .macro W4A3_CHK reg, val, bit
        ldr x11, =\val
        cmp \reg, x11
        cset x12, ne
        orr x10, x10, x12, lsl #\bit
        .endm
        .macro W4A3_CHKD dreg, val, bit
        fmov x13, \dreg
        ldr x11, =\val
        cmp x13, x11
        cset x12, ne
        orr x10, x10, x12, lsl #\bit
        .endm
        W4A3_CHK x19, 0x1919191919191919, 0
        W4A3_CHK x20, 0x2020202020202020, 1
        W4A3_CHK x21, 0x2121212121212121, 2
        W4A3_CHK x22, 0x2222222222222222, 3
        W4A3_CHK x23, 0x2323232323232323, 4
        W4A3_CHK x24, 0x2424242424242424, 5
        W4A3_CHK x25, 0x2525252525252525, 6
        W4A3_CHK x26, 0x2626262626262626, 7
        W4A3_CHK x27, 0x2727272727272727, 8
        W4A3_CHK x28, 0x2828282828282828, 9
        W4A3_CHK x29, 0x2929292929292929, 10
        W4A3_CHKD d8, 0x0808080808080808, 11
        W4A3_CHKD d9, 0x0909090909090909, 12
        W4A3_CHKD d10, 0x1010101010101010, 13
        W4A3_CHKD d11, 0x1111111111111111, 14
        W4A3_CHKD d12, 0x1212121212121212, 15
        W4A3_CHKD d13, 0x1313131313131313, 16
        W4A3_CHKD d14, 0x1414141414141414, 17
        W4A3_CHKD d15, 0x1515151515151515, 18
        b 9f
        .ltorg
9:
        adrp x11, w4a3_a64_sp0
        ldr x11, [x11, :lo12:w4a3_a64_sp0]
        mov x13, sp
        cmp x13, x11
        cset x12, ne
        orr x10, x10, x12, lsl #19
        mov sp, x11
        mov x14, #0
1:      ldr x11, [sp, x14]
        add x15, x9, #144
        ldr x13, [x15, x14]
        cmp x11, x13
        cset x12, ne
        orr x10, x10, x12, lsl #20
        add x14, x14, #8
        cmp x14, #64
        b.lt 1b
        ldr x12, [x9, #232]
        cmn x12, #1
        b.eq 4f
        sub sp, sp, x12
        sub sp, sp, #256
        ldr x13, =0xa5a5a5a5a5a5a5a5
        mov x14, #0
5:      ldr x11, [sp, x14]
        cmp x11, x13
        cset x16, ne
        orr x10, x10, x16, lsl #21
        add x14, x14, #8
        cmp x14, #256
        b.lt 5b
        add sp, sp, #256
        add sp, sp, x12
4:
        str x10, [x9, #224]
        add sp, sp, #64
        ldp d14, d15, [sp], #16
        ldp d12, d13, [sp], #16
        ldp d10, d11, [sp], #16
        ldp d8, d9, [sp], #16
        ldp x27, x28, [sp], #16
        ldp x25, x26, [sp], #16
        ldp x23, x24, [sp], #16
        ldp x21, x22, [sp], #16
        ldp x19, x20, [sp], #16
        ldp x29, x30, [sp], #16
        ret

w4a3_a64_bad_x19:
        eor x19, x19, #1
        mov x0, #0
        ret

w4a3_a64_bad_d8:
        fmov x9, d8
        eor x9, x9, #1
        fmov d8, x9
        mov x0, #0
        ret

w4a3_a64_bad_stk:
        ldr x9, [sp]
        eor x9, x9, #1
        str x9, [sp]
        mov x0, #0
        ret

w4a3_a64_bad_below_sp:
        stur xzr, [sp, #-8]
        mov x0, #0
        ret

w4a3_a64_bad_below_fp:
        stur xzr, [x29, #-40]
        mov x0, #0
        ret
        .ltorg
