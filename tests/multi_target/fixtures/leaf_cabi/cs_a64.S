/* tests/multi_target/fixtures/leaf_cabi/cs_a64.S -- Test #11 callee-saved probe for AArch64 hosts: loads distinct
 * patterns into x19..x28 and d8..d15, calls fn, and sets cs_bad when any of them changed (x18 is left alone).
 * cs_probe4(fn, a, b, c, d) passes four integer arguments; cs_probe_f(fn, d0..d3) leaves the doubles in d0..d3. */
        .text
        .globl cs_probe4
        .globl cs_probe_f
        .globl cs_bad
cs_probe4:
        mov x16, x0
        mov x0, x1
        mov x1, x2
        mov x2, x3
        mov x3, x4
        b 1f
cs_probe_f:
        mov x16, x0
1:      stp x29, x30, [sp, #-16]!
        mov x29, sp
        sub sp, sp, #160
        stp x19, x20, [sp, #0]
        stp x21, x22, [sp, #16]
        stp x23, x24, [sp, #32]
        stp x25, x26, [sp, #48]
        stp x27, x28, [sp, #64]
        stp d8, d9, [sp, #80]
        stp d10, d11, [sp, #96]
        stp d12, d13, [sp, #112]
        stp d14, d15, [sp, #128]
        movz x19, #0x1919
        movz x20, #0x2020
        movz x21, #0x2121
        movz x22, #0x2222
        movz x23, #0x2323
        movz x24, #0x2424
        movz x25, #0x2525
        movz x26, #0x2626
        movz x27, #0x2727
        movz x28, #0x2828
        movz x9, #0x0808, lsl #48
        fmov d8, x9
        movz x9, #0x0909, lsl #48
        fmov d9, x9
        movz x9, #0x1010, lsl #48
        fmov d10, x9
        movz x9, #0x1111, lsl #48
        fmov d11, x9
        movz x9, #0x1212, lsl #48
        fmov d12, x9
        movz x9, #0x1313, lsl #48
        fmov d13, x9
        movz x9, #0x1414, lsl #48
        fmov d14, x9
        movz x9, #0x1515, lsl #48
        fmov d15, x9
        blr x16
        mov x10, #0
        movz x9, #0x1919
        cmp x19, x9
        cinc x10, x10, ne
        movz x9, #0x2020
        cmp x20, x9
        cinc x10, x10, ne
        movz x9, #0x2121
        cmp x21, x9
        cinc x10, x10, ne
        movz x9, #0x2222
        cmp x22, x9
        cinc x10, x10, ne
        movz x9, #0x2323
        cmp x23, x9
        cinc x10, x10, ne
        movz x9, #0x2424
        cmp x24, x9
        cinc x10, x10, ne
        movz x9, #0x2525
        cmp x25, x9
        cinc x10, x10, ne
        movz x9, #0x2626
        cmp x26, x9
        cinc x10, x10, ne
        movz x9, #0x2727
        cmp x27, x9
        cinc x10, x10, ne
        movz x9, #0x2828
        cmp x28, x9
        cinc x10, x10, ne
        fmov x11, d8
        movz x9, #0x0808, lsl #48
        cmp x11, x9
        cinc x10, x10, ne
        fmov x11, d9
        movz x9, #0x0909, lsl #48
        cmp x11, x9
        cinc x10, x10, ne
        fmov x11, d10
        movz x9, #0x1010, lsl #48
        cmp x11, x9
        cinc x10, x10, ne
        fmov x11, d11
        movz x9, #0x1111, lsl #48
        cmp x11, x9
        cinc x10, x10, ne
        fmov x11, d12
        movz x9, #0x1212, lsl #48
        cmp x11, x9
        cinc x10, x10, ne
        fmov x11, d13
        movz x9, #0x1313, lsl #48
        cmp x11, x9
        cinc x10, x10, ne
        fmov x11, d14
        movz x9, #0x1414, lsl #48
        cmp x11, x9
        cinc x10, x10, ne
        fmov x11, d15
        movz x9, #0x1515, lsl #48
        cmp x11, x9
        cinc x10, x10, ne
        sub x9, x29, #160
        mov x11, sp
        cmp x11, x9
        cinc x10, x10, ne
        cbz x10, 3f
2:      adrp x9, cs_bad
        mov w11, #1
        str w11, [x9, :lo12:cs_bad]
3:      ldp x19, x20, [sp, #0]
        ldp x21, x22, [sp, #16]
        ldp x23, x24, [sp, #32]
        ldp x25, x26, [sp, #48]
        ldp x27, x28, [sp, #64]
        ldp d8, d9, [sp, #80]
        ldp d10, d11, [sp, #96]
        ldp d12, d13, [sp, #112]
        ldp d14, d15, [sp, #128]
        mov sp, x29
        ldp x29, x30, [sp], #16
        ret
        .data
        .p2align 2
cs_bad: .word 0
