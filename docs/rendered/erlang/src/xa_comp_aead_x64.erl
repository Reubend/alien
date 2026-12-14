% [Alien pure view (erlang) | 276 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_aead_evp/8, xa_aead_push_n/3, xa_aead_sha512_rot/1, xa_pq_kk_rho/1, xa_rt_aead_needed_p/1, xa_rt_aead_x64_ir/0, xa_rt_ecc_needed_p/1, xa_rt_ecc_x64_ir/0, xa_rt_modexp_needed_p/1, xa_rt_modexp_x64_ir/0]).

%% Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
% local
xa_aead_emit_bytes(Acc, Bs) ->
    xa_asm(Acc, ascii(xa_md_bytes_loop(Bs, nil))).

%% Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
% local
xa_aead_store_u32s(Acc, Tmp, Off, Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            xa_aead_store_u32s(
                xa_asm(Acc, mov_ri(Tmp, al_car(Ws)), mov_mr32(4, Off, Tmp)),
                Tmp,
                (Off + 4),
                al_cdr(Ws)
            )
    end.

%% Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
% local
xa_aead_load_xmm128(Acc, Xmm, Tmp, Off, Ws) ->
    xa_asm(xa_aead_store_u32s(Acc, Tmp, Off, Ws), movdqu_xm(Xmm, 4, Off)).

%% Emit `66 [REX] 0F opc2 ModRM` (e.g., pand=0xDB, por=0xEB).
% local
xa_aead_sse2(Acc, Opc2, Dst, Src) ->
    Rex = xa_md_rex(Dst, Src),
    M = xa_md_modrm(Dst, Src),
    xa_aead_emit_bytes(
        Acc,
        case (Rex == 0) of
            true -> [102, 15, Opc2, M];
            false -> [102, Rex, 15, Opc2, M]
        end
    ).

%% Emit `66 [REX] 0F 38 opc3 ModRM` (aesenc=0xDC, aesenclast=0xDD).
% local
xa_aead_sse38(Acc, Opc3, Dst, Src) ->
    Rex = xa_md_rex(Dst, Src),
    M = xa_md_modrm(Dst, Src),
    xa_aead_emit_bytes(
        Acc,
        case (Rex == 0) of
            true -> [102, 15, 56, Opc3, M];
            false -> [102, Rex, 15, 56, Opc3, M]
        end
    ).

%% Emit `66 [REX] 0F 3A opc3 ModRM imm8` (aeskeygenassist=0xDF, pclmulqdq=0x44).
% local
xa_aead_sse3a_imm(Acc, Opc3, Dst, Src, Imm) ->
    Rex = xa_md_rex(Dst, Src),
    M = xa_md_modrm(Dst, Src),
    xa_aead_emit_bytes(
        Acc,
        case (Rex == 0) of
            true -> [102, 15, 58, Opc3, M, Imm];
            false -> [102, Rex, 15, 58, Opc3, M, Imm]
        end
    ).

%% Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslldq/psrldq/psllq/psrlq/psrad).
% local
xa_aead_sse_shift(Acc, Opc, Ext, Dst, Imm) ->
    Rex = xa_md_rex(0, Dst),
    M = xa_md_modrm(Ext, Dst),
    xa_aead_emit_bytes(
        Acc,
        case (Rex == 0) of
            true -> [102, 15, Opc, M, Imm];
            false -> [102, Rex, 15, Opc, M, Imm]
        end
    ).

%% Emit 3-byte VEX (L=1, pp=66, W=0) instruction with optional trailing imm8 (imm < 0 omits imm8).
% local
xa_aead_vex256(Acc, Mmmmm, Vvvv, Opc, Reg, Rm, Imm) ->
    RInv = case (Reg >= 8) of
        true -> 0;
        false -> 128
    end,
    BInv = case (Rm >= 8) of
        true -> 0;
        false -> 32
    end,
    B1 = (((RInv + 64) + BInv) + Mmmmm),
    B2 = (((15 - Vvvv) * 8) + 5),
    M = xa_md_modrm(Reg, Rm),
    xa_aead_emit_bytes(
        Acc,
        case (Imm < 0) of
            true -> [196, B1, B2, Opc, M];
            false -> [196, B1, B2, Opc, M, Imm]
        end
    ).

%% Emit `aesenc dst, src`.
% local
xa_aead_aesenc(Acc, Dst, Src) ->
    xa_aead_sse38(Acc, 220, Dst, Src).

%% Emit `aesenclast dst, src`.
% local
xa_aead_aesenclast(Acc, Dst, Src) ->
    xa_aead_sse38(Acc, 221, Dst, Src).

%% Emit `aeskeygenassist dst, src, imm8`.
% local
xa_aead_aeskeygen(Acc, Dst, Src, Imm) ->
    xa_aead_sse3a_imm(Acc, 223, Dst, Src, Imm).

%% Emit `pclmulqdq dst, src, imm8`.
% local
xa_aead_pclmul(Acc, Dst, Src, Imm) ->
    xa_aead_sse3a_imm(Acc, 68, Dst, Src, Imm).

%% Emit `pslldq dst, imm8` (byte shift left).
% local
xa_aead_pslldq(Acc, Dst, Imm) ->
    xa_aead_sse_shift(Acc, 115, 7, Dst, Imm).

%% Emit `psrldq dst, imm8` (byte shift right).
% local
xa_aead_psrldq(Acc, Dst, Imm) ->
    xa_aead_sse_shift(Acc, 115, 3, Dst, Imm).

%% Emit `psllq dst, imm8` (64-bit lane shift left).
% local
xa_aead_psllq(Acc, Dst, Imm) ->
    xa_aead_sse_shift(Acc, 115, 6, Dst, Imm).

%% Emit `psrlq dst, imm8` (64-bit lane shift right).
% local
xa_aead_psrlq(Acc, Dst, Imm) ->
    xa_aead_sse_shift(Acc, 115, 2, Dst, Imm).

%% Emit `psrad dst, imm8` (32-bit lane arithmetic shift right).
% local
xa_aead_psrad(Acc, Dst, Imm) ->
    xa_aead_sse_shift(Acc, 114, 4, Dst, Imm).

%% Emit `pand dst, src`.
% local
xa_aead_pand(Acc, Dst, Src) ->
    xa_aead_sse2(Acc, 219, Dst, Src).

%% Emit `por dst, src`.
% local
xa_aead_por(Acc, Dst, Src) ->
    xa_aead_sse2(Acc, 235, Dst, Src).

%% Emit `vpshufd dst, src, imm8` (256-bit AVX2).
% local
xa_aead_vpshufd(Acc, Dst, Src, Imm) ->
    xa_aead_vex256(Acc, 1, 0, 112, Dst, Src, Imm).

%% Emit `vpslld dst, src, imm8` (256-bit AVX2).
% local
xa_aead_vpslld(Acc, Dst, Src, Imm) ->
    xa_aead_vex256(Acc, 1, Dst, 114, 6, Src, Imm).

%% Emit `vpsrld dst, src, imm8` (256-bit AVX2).
% local
xa_aead_vpsrld(Acc, Dst, Src, Imm) ->
    xa_aead_vex256(Acc, 1, Dst, 114, 2, Src, Imm).

%% Emit `vpor dst, src1, src2` (256-bit AVX2).
% local
xa_aead_vpor(Acc, Dst, Src1, Src2) ->
    xa_aead_vex256(Acc, 1, Src1, 235, Dst, Src2, -1).

%% Emit `vinserti128 dst, src1, xmm_src2, imm8`.
% local
xa_aead_vinserti128(Acc, Dst, Src1, Src2, Imm) ->
    xa_aead_vex256(Acc, 3, Src1, 56, Dst, Src2, Imm).

%% Emit `vextracti128 xmm_dst, ymm_src, imm8`.
% local
xa_aead_vextracti128(Acc, Dst, Src, Imm) ->
    xa_aead_vex256(Acc, 3, 0, 57, Src, Dst, Imm).

%% Little-endian bytes of the displacement `v` as disp8 (`n` = 1) or disp32 (`n` = 4).
% local
xa_aead_le(V, N) ->
    case (N == 1) of
        true -> [(V band 255)];
        false -> [(V band 255), ((V bsr 8) band 255), ((V bsr 16) band 255), ((V bsr 24) band 255)]
    end.

%% ModRM [+ SIB] + displacement bytes for `[base + disp]` with ModRM.reg = `reg` (disp8 = disp / `sc` when that is
%% exact and fits, else disp32; `sc` is the EVEX disp8*N scale, 1 otherwise; an rsp/r12 base takes the SIB byte 0x24,
%% and rbp/r13 never use the displacement-free mod 00 form).
% local
xa_aead_memopn(Reg, Base, Disp, Sc) ->
    Rm = al_mod(Base, 8),
    Q = al_div(Disp, Sc),
    N = case (((Q * Sc) == Disp) andalso (Q >= -128) andalso (Q =< 127)) of
        true -> 1;
        false -> 4
    end,
    M = ((case (N == 1) of
    true -> 64;
    false -> 128
end + (al_mod(Reg, 8) * 8)) + Rm),
    D = case (N == 1) of
        true -> xa_aead_le(Q, 1);
        false -> xa_aead_le(Disp, 4)
    end,
    al_cons(M, case (Rm == 4) of
    true -> al_cons(36, D);
    false -> D
end).

%% ModRM [+ SIB] + displacement bytes for `[base + disp]` (legacy, VEX and GPR forms: unscaled disp8).
% local
xa_aead_memop(Reg, Base, Disp) ->
    xa_aead_memopn(Reg, Base, Disp, 1).

%% Emit a REX.W general-purpose instruction with opcode bytes `opcs`, ModRM.reg `reg`, a `[base + disp]` operand
%% and trailing bytes `tail` (an imm8 or nil).
% local
xa_aead_gm(Acc, Opcs, Reg, Base, Disp, Tail) ->
    xa_aead_emit_bytes(
        Acc,
        al_cons(((72 + case (Reg >= 8) of
            true -> 4;
            false -> 0
        end) + case (Base >= 8) of
            true -> 1;
            false -> 0
        end), (Opcs ++ (xa_aead_memop(Reg, Base, Disp) ++ Tail)))
    ).

%% Emit `mov r64, [base + disp]`.
% local
xa_aead_ldq(Acc, R, Base, Disp) ->
    xa_aead_gm(Acc, [139], R, Base, Disp, nil).

%% Emit `mov [base + disp], r64`.
% local
xa_aead_stq(Acc, Base, Disp, R) ->
    xa_aead_gm(Acc, [137], R, Base, Disp, nil).

%% Emit `add r64, [base + disp]`.
% local
xa_aead_addq_m(Acc, R, Base, Disp) ->
    xa_aead_gm(Acc, [3], R, Base, Disp, nil).

%% Emit `adc r64, [base + disp]`.
% local
xa_aead_adcq_m(Acc, R, Base, Disp) ->
    xa_aead_gm(Acc, [19], R, Base, Disp, nil).

%% Emit `xor r64, [base + disp]`.
% local
xa_aead_xorq_m(Acc, R, Base, Disp) ->
    xa_aead_gm(Acc, [51], R, Base, Disp, nil).

%% Emit `imul r64, [base + disp]` (low 64 bits of the product).
% local
xa_aead_imulq_m(Acc, R, Base, Disp) ->
    xa_aead_gm(Acc, [15, 175], R, Base, Disp, nil).

%% Emit `adc r64, imm8` (sign-extended imm8).
% local
xa_aead_adc_ri8(Acc, R, Imm) ->
    xa_aead_emit_bytes(
        Acc,
        [
            (72 + case (R >= 8) of
                true -> 1;
                false -> 0
            end),
            131,
            (208 + al_mod(R, 8)),
            (Imm band 255)
        ]
    ).

%% Emit a 3-byte VEX instruction: `l` = 0 (xmm) or 1 (ymm), `pp` (1 = 66, 2 = F3), map `mm` (1 = 0F, 2 = 0F38,
%% 3 = 0F3A), second source `v` (register 0 when unused), ModRM.reg `reg` and register `rm`; `imm` < 0 omits imm8.
% local
xa_aead_vx(Acc, L, Pp, Mm, V, Opc, Reg, Rm, Imm) ->
    B1 = (((case (Reg >= 8) of
    true -> 0;
    false -> 128
end + 64) + case (Rm >= 8) of
    true -> 0;
    false -> 32
end) + Mm),
    B2 = ((((15 - V) * 8) + (L * 4)) + Pp),
    M = xa_md_modrm(Reg, Rm),
    xa_aead_emit_bytes(
        Acc,
        case (Imm < 0) of
            true -> [196, B1, B2, Opc, M];
            false -> [196, B1, B2, Opc, M, Imm]
        end
    ).

%% As `xa-aead-vx` with a `[base + disp]` memory operand in place of the register `rm`.
% local
xa_aead_vxm(Acc, L, Pp, Mm, V, Opc, Reg, Base, Disp, Imm) ->
    B1 = (((case (Reg >= 8) of
    true -> 0;
    false -> 128
end + 64) + case (Base >= 8) of
    true -> 0;
    false -> 32
end) + Mm),
    B2 = ((((15 - V) * 8) + (L * 4)) + Pp),
    xa_aead_emit_bytes(
        Acc,
        [196 | [B1 | [B2 | al_cons(Opc, (xa_aead_memop(Reg, Base, Disp) ++ case (Imm < 0) of
            true -> nil;
            false -> [Imm]
        end))]]]
    ).

%% Emit `vmovdqu ymm, [base + disp]`.
% local
xa_aead_yld(Acc, Y, Base, Disp) ->
    xa_aead_vxm(Acc, 1, 2, 1, 0, 111, Y, Base, Disp, -1).

%% Emit `vmovdqu [base + disp], ymm`.
% local
xa_aead_yst(Acc, Base, Disp, Y) ->
    xa_aead_vxm(Acc, 1, 2, 1, 0, 127, Y, Base, Disp, -1).

%% Emit `vpaddd ymm_dst, ymm_src, [base + disp]`.
% local
xa_aead_ypaddd_m(Acc, Dst, Src, Base, Disp) ->
    xa_aead_vxm(Acc, 1, 1, 1, Src, 254, Dst, Base, Disp, -1).

%% Emit `vpxor ymm_dst, ymm_src, [base + disp]`.
% local
xa_aead_ypxor_m(Acc, Dst, Src, Base, Disp) ->
    xa_aead_vxm(Acc, 1, 1, 1, Src, 239, Dst, Base, Disp, -1).

%% Emit `vpshufb ymm_dst, ymm_src, [base + disp]`.
% local
xa_aead_ypshufb_m(Acc, Dst, Src, Base, Disp) ->
    xa_aead_vxm(Acc, 1, 1, 2, Src, 0, Dst, Base, Disp, -1).

%% Emit `vbroadcasti128 ymm, [base + disp]`.
% local
xa_aead_ybcast_m(Acc, Y, Base, Disp) ->
    xa_aead_vxm(Acc, 1, 1, 2, 0, 90, Y, Base, Disp, -1).

%% Emit `vperm2i128 ymm_dst, ymm_src1, ymm_src2, imm8`.
% local
xa_aead_vperm2i128(Acc, Dst, Src1, Src2, Imm) ->
    xa_aead_vx(Acc, 1, 1, 3, Src1, 70, Dst, Src2, Imm).

%% Emit EVEX `vprold ymm_dst, ymm_src, imm8` (AVX-512VL rotate left within 32-bit lanes; registers 0..15).
% local
xa_aead_vprold(Acc, Dst, Src, Imm) ->
    xa_aead_emit_bytes(
        Acc,
        [
            98,
            (209 + case (Src >= 8) of
                true -> 0;
                false -> 32
            end),
            (((15 - Dst) * 8) + 5),
            40,
            114,
            (200 + al_mod(Src, 8)),
            Imm
        ]
    ).

%% EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm), `pp`, map
%% `mm`, W bit `w`, second source `v` and ModRM.reg `reg` (registers 0..31); `rm` is a register, or a base GPR when
%% `mem` (EVEX.X stays set).
xa_aead_evp(Ll, Pp, Mm, W, V, Reg, Rm, Mem) ->
    [
        98,
        ((((case ((Reg band 8) == 0) of
            true -> 128;
            false -> 0
        end + case (al_truthy(Mem) orelse (Rm < 16)) of
            true -> 64;
            false -> 0
        end) + case ((Rm band 8) == 0) of
            true -> 32;
            false -> 0
        end) + case (Reg < 16) of
            true -> 16;
            false -> 0
        end) + Mm),
        ((((W * 128) + ((15 - (V band 15)) * 8)) + 4) + Pp),
        ((Ll * 32) + case (V < 16) of
            true -> 8;
            false -> 0
        end)
    ].

%% Emit an EVEX register-form instruction (fields as in `xa-aead-evp`); `imm` < 0 omits imm8.
% local
xa_aead_ev(Acc, Ll, Pp, Mm, W, V, Opc, Reg, Rm, Imm) ->
    xa_aead_emit_bytes(
        Acc,
        (xa_aead_evp(Ll, Pp, Mm, W, V, Reg, Rm, nil) ++ [Opc | al_cons(xa_md_modrm(Reg, Rm), case (Imm < 0) of
            true -> nil;
            false -> [Imm]
        end)])
    ).

%% As `xa-aead-ev` with a `[base + disp]` operand whose disp8 is compressed by the memory operand size `n`.
% local
xa_aead_evm(Acc, Ll, Pp, Mm, W, V, Opc, Reg, Base, Disp, N, Imm) ->
    xa_aead_emit_bytes(
        Acc,
        (xa_aead_evp(Ll, Pp, Mm, W, V, Reg, Base, true) ++ al_cons(Opc, (xa_aead_memopn(Reg, Base, Disp, N) ++ case (Imm < 0) of
            true -> nil;
            false -> [Imm]
        end)))
    ).

%% Emit a 512-bit EVEX.66 register-form `dst <- a op b` in map `mm` with W bit `w` (vpxord, vpaddd, vpshufb, vaesenc,
%% vpclmulqdq, vpternlogq, vshufi64x2).
% local
xa_aead_z3(Acc, Mm, W, Opc, Dst, A, B, Imm) ->
    xa_aead_ev(Acc, 2, 1, Mm, W, A, Opc, Dst, B, Imm).

%% Emit `vmovdqu64 zmm, [base + disp]`.
% local
xa_aead_zld(Acc, Z, Base, Disp) ->
    xa_aead_evm(Acc, 2, 2, 1, 1, 0, 111, Z, Base, Disp, 64, -1).

%% Emit `vmovdqu64 [base + disp], zmm`.
% local
xa_aead_zst(Acc, Base, Disp, Z) ->
    xa_aead_evm(Acc, 2, 2, 1, 1, 0, 127, Z, Base, Disp, 64, -1).

%% Emit `vpxord zmm_dst, zmm_a, zmm_b`.
% local
xa_aead_zxor(Acc, Dst, A, B) ->
    xa_aead_z3(Acc, 1, 0, 239, Dst, A, B, -1).

%% Emit `vbroadcasti32x4 zmm, [rsp + off]` (the 16 bytes into all 4 lanes).
% local
xa_aead_zbcast(Acc, Z, Off) ->
    xa_aead_evm(Acc, 2, 1, 2, 0, 0, 90, Z, 4, Off, 16, -1).

%% Emit BMI2 `mulx hi, lo, src` (hi:lo = rdx * src, flags untouched).
% local
xa_aead_mulx(Acc, Hi, Lo, Src) ->
    xa_aead_emit_bytes(
        Acc,
        [
            196,
            (((case (Hi >= 8) of
                true -> 0;
                false -> 128
            end + 64) + case (Src >= 8) of
                true -> 0;
                false -> 32
            end) + 2),
            ((128 + ((15 - Lo) * 8)) + 3),
            246,
            xa_md_modrm(Hi, Src)
        ]
    ).

%% Emit BMI2 `mulx hi, lo, [base + disp]`.
% local
xa_aead_mulx_m(Acc, Hi, Lo, Base, Disp) ->
    xa_aead_emit_bytes(
        Acc,
        [196 | [(((case (Hi >= 8) of
            true -> 0;
            false -> 128
        end + 64) + case (Base >= 8) of
            true -> 0;
            false -> 32
        end) + 2) | [((128 + ((15 - Lo) * 8)) + 3) | al_cons(246, xa_aead_memop(Hi, Base, Disp))]]]
    ).

%% Emit `vzeroall` (clears every ymm register, including key and keystream material).
% local
xa_aead_vzeroall(Acc) ->
    xa_aead_emit_bytes(Acc, [197, 252, 119]).

%% Store `n` zero 16-byte words (xmm1 must be zero) from `[rsp + off]` with legacy SSE stores.
% local
xa_aead_wipe16(Acc, Off, N) ->
    case (N == 0) of
        true -> Acc;
        false -> xa_aead_wipe16(xa_asm(Acc, movdqu_mx(4, Off, 1)), (Off + 16), (N - 1))
    end.

%% Zero xmm`i`..xmm15 with legacy `pxor` (no AVX requirement).
% local
xa_aead_zero_xmms(Acc, I) ->
    case (I > 15) of
        true -> Acc;
        false -> xa_aead_zero_xmms(xa_asm(Acc, pxor_xx(I, I)), (I + 1))
    end.

%% Store `n` zero ymm words (ymm0 must be zero) from `[rsp + off]`, wiping a stack frame region.
% local
xa_aead_wipe_frame(Acc, Off, N) ->
    case (N == 0) of
        true -> Acc;
        false -> xa_aead_wipe_frame(xa_aead_yst(Acc, 4, Off, 0), (Off + 32), (N - 1))
    end.

%% Emit `rt_aead_hw_probe(rdi=dummy) -> rax=flags` (bit layout above; 1 = portable only).
%% `ALIEN_NO_HW_AEAD=1` forces 1, `=2` clears bits 3, 4, 6 and 7 (4-block AES-NI / AVX2 leaves), `=3` clears bits
%% 6 and 7 (no 512-bit VAES/IFMA loops), and `=4` clears only bit 7 (AVX-512 vpmuludq instead of IFMA).
% local
xa_rt_aead_probe_onto(Acc) ->
    xa_asm(
        Acc,
        label("rt_aead_hw_probe"),
        mov_ri(7, -1),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", ".Laead_probe_cpuid"),
        sub_ri(4, 24),
        mov_ri(0, 1162431553),
        mov_mr32(4, 0, 0),
        mov_ri(0, 1330536270),
        mov_mr32(4, 4, 0),
        mov_ri(0, 1599555679),
        mov_mr32(4, 8, 0),
        mov_ri(0, 1145128257),
        mov_mr32(4, 12, 0),
        mov_ri(0, 61),
        mov_mr8(4, 16, 0),
        label(".Laead_env_lp"),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", ".Laead_env_none"),
        add_ri(8, 8),
        mov_rr(10, 4),
        mov_ri(11, 17),
        label(".Laead_env_cmp"),
        cmp_ri(11, 0),
        jcc("e", ".Laead_env_hit"),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", ".Laead_env_lp"),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp(".Laead_env_cmp"),
        label(".Laead_env_hit"),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 0),
        jcc("e", ".Laead_env_lp"),
        movzx_rm8(10, 9, 1),
        cmp_ri(10, 0),
        jcc("ne", ".Laead_env_lp"),
        cmp_ri(0, 49),
        jcc("e", ".Laead_env_sw"),
        mov_ri(7, -193),
        cmp_ri(0, 51),
        jcc("e", ".Laead_env_none"),
        mov_ri(7, -129),
        cmp_ri(0, 52),
        jcc("e", ".Laead_env_none"),
        mov_ri(7, -1),
        cmp_ri(0, 50),
        jcc("ne", ".Laead_env_lp"),
        mov_ri(7, -217),
        jmp(".Laead_env_none"),
        label(".Laead_env_sw"),
        add_ri(4, 24),
        mov_ri(0, 1),
        ret(),
        label(".Laead_env_none"),
        add_ri(4, 24),
        label(".Laead_probe_cpuid"),
        push(3),
        mov_ri(8, 1),
        mov_ri(0, 1),
        xor_rr(1, 1),
        cpuid(),
        mov_rr(9, 1),
        mov_rr(10, 9),
        and_ri(10, 33554946),
        cmp_ri(10, 33554946),
        jcc("ne", ".Laead_probe_chk_avx2"),
        or_ri(8, 2),
        label(".Laead_probe_chk_avx2"),
        mov_rr(10, 9),
        and_ri(10, 402653184),
        cmp_ri(10, 402653184),
        jcc("ne", ".Laead_probe_done"),
        xor_rr(1, 1),
        xgetbv(),
        mov_rr(11, 0),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", ".Laead_probe_done"),
        xor_rr(0, 0),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", ".Laead_probe_done"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        test_ri(3, 32),
        jcc("e", ".Laead_probe_done"),
        or_ri(8, 4),
        mov_rr(10, 1),
        and_ri(10, 1536),
        cmp_ri(10, 1536),
        jcc("ne", ".Laead_probe_avx512"),
        test_ri(8, 2),
        jcc("e", ".Laead_probe_avx512"),
        or_ri(8, 8),
        label(".Laead_probe_avx512"),
        mov_ri(9, 2147549440),
        mov_rr(10, 3),
        and_rr(10, 9),
        cmp_rr(10, 9),
        jcc("ne", ".Laead_probe_done"),
        and_ri(11, 230),
        cmp_ri(11, 230),
        jcc("ne", ".Laead_probe_done"),
        or_ri(8, 16),
        test_ri(3, 2097152),
        jcc("e", ".Laead_probe_bw"),
        or_ri(8, 128),
        label(".Laead_probe_bw"),
        test_ri(3, 1073741824),
        jcc("e", ".Laead_probe_done"),
        test_ri(8, 8),
        jcc("e", ".Laead_probe_done"),
        or_ri(8, 64),
        label(".Laead_probe_done"),
        and_rr(8, 7),
        xor_rr(11, 11),
        pop(3),
        mov_rr(0, 8),
        ret()
    ).

%% Expand one AES round key into xmm `dst` from lane `shuf` of aeskeygenassist(`src`, rcon) and store it to
%% `[rsp + off]` (clobbers xmm1, xmm2). AES-128 uses dst = src = xmm0 with lane 0xFF.
% local
xa_aead_rk_step(Acc, Dst, Src, Rcon, Shuf, Off) ->
    A1 = xa_aead_aeskeygen(Acc, 1, Src, Rcon),
    A2 = xa_asm(A1, pshufd_xxi(1, 1, Shuf), movdqa_xx(2, Dst)),
    A3 = xa_aead_pslldq(A2, 2, 4),
    A4 = xa_asm(A3, pxor_xx(Dst, 2)),
    A5 = xa_aead_pslldq(A4, 2, 4),
    A6 = xa_asm(A5, pxor_xx(Dst, 2)),
    A7 = xa_aead_pslldq(A6, 2, 4),
    xa_asm(A7, pxor_xx(Dst, 2), pxor_xx(Dst, 1), movdqu_mx(4, Off, Dst)).

%% Expand AES-128 round keys 1..10 from `xmm0` (key) into `[rsp + 16..175]`.
% local
xa_aead_aes128_expand_loop(Acc, Rcons, Off) ->
    case (Rcons =:= nil orelse Rcons =:= []) of
        true -> Acc;
        false ->
            xa_aead_aes128_expand_loop(
                xa_aead_rk_step(Acc, 0, 0, al_car(Rcons), 255, Off),
                al_cdr(Rcons),
                (Off + 16)
            )
    end.

%% Emit AES-128 key expansion from `[rdi]` (key_ptr) into `[rsp + 0..175]`.
% local
xa_aead_aes128_expand_onto(Acc) ->
    xa_aead_aes128_expand_loop(
        xa_asm(Acc, movdqu_xm(0, 7, 0), movdqu_mx(4, 0, 0)),
        [1, 2, 4, 8, 16, 32, 64, 128, 27, 54],
        16
    ).

%% Expand AES-256 round-key pairs into `[rsp + off]`: even keys take SubWord(RotWord) + rcon of xmm3's last word,
%% odd keys take SubWord of xmm0's last word (FIPS 197 section 5.2, Nk = 8).
% local
xa_aead_aes256_expand_loop(Acc, Rcons, Off) ->
    A1 = xa_aead_rk_step(Acc, 0, 3, al_car(Rcons), 255, Off),
    case al_null(al_cdr(Rcons)) of
        true -> A1;
        false -> xa_aead_aes256_expand_loop(xa_aead_rk_step(A1, 3, 0, 0, 170, (Off + 16)), al_cdr(Rcons), (Off + 32))
    end.

%% Emit AES-256 key expansion from `[rdi]` (32-byte key_ptr) into `[rsp + 0..239]`.
% local
xa_aead_aes256_expand_onto(Acc) ->
    xa_aead_aes256_expand_loop(
        xa_asm(Acc, movdqu_xm(0, 7, 0), movdqu_xm(3, 7, 16), movdqu_mx(4, 0, 0), movdqu_mx(4, 16, 3)),
        [1, 2, 4, 8, 16, 32, 64],
        32
    ).

%% Emit the AES-128 (`nr` = 10) or AES-256 (`nr` = 14) key schedule from `[rdi]` into `[rsp + 0 .. 16 * nr + 15]`.
% local
xa_aead_expand_onto(Acc, Nr) ->
    case (Nr == 14) of
        true -> xa_aead_aes256_expand_onto(Acc);
        false -> xa_aead_aes128_expand_onto(Acc)
    end.

%% Apply the remaining AES rounds to `xmm_blk` using round keys at `[rsp + rk-off .. last]` (clobbers xmm15).
% local
xa_aead_enc1_loop(Acc, Blk, RkOff, Last) ->
    case (RkOff == Last) of
        true -> xa_aead_aesenclast(xa_asm(Acc, movdqu_xm(15, 4, Last)), Blk, 15);
        false ->
            xa_aead_enc1_loop(
                xa_aead_aesenc(xa_asm(Acc, movdqu_xm(15, 4, RkOff)), Blk, 15),
                Blk,
                (RkOff + 16),
                Last
            )
    end.

%% Encrypt 1 block in `xmm_blk` with `nr` rounds using round keys at `[rsp + 0..]`.
% local
xa_aead_enc1(Acc, Blk, Nr) ->
    xa_aead_enc1_loop(xa_asm(Acc, movdqu_xm(15, 4, 0), pxor_xx(Blk, 15)), Blk, 16, (Nr * 16)).

%% Apply the remaining AES rounds to 4 independent blocks in `xmm0..xmm3` (4 aesenc chains in flight, clobbers xmm15).
% local
xa_aead_enc4_loop(Acc, RkOff, Last) ->
    case (RkOff == Last) of
        true ->
            A0 = xa_asm(Acc, movdqu_xm(15, 4, Last)),
            A1 = xa_aead_aesenclast(A0, 0, 15),
            A2 = xa_aead_aesenclast(A1, 1, 15),
            A3 = xa_aead_aesenclast(A2, 2, 15),
            xa_aead_aesenclast(A3, 3, 15);
        false ->
            A0_1 = xa_asm(Acc, movdqu_xm(15, 4, RkOff)),
            A1_1 = xa_aead_aesenc(A0_1, 0, 15),
            A2_1 = xa_aead_aesenc(A1_1, 1, 15),
            A3_1 = xa_aead_aesenc(A2_1, 2, 15),
            A4 = xa_aead_aesenc(A3_1, 3, 15),
            xa_aead_enc4_loop(A4, (RkOff + 16), Last)
    end.

%% Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
% local
xa_aead_enc4(Acc, Nr) ->
    xa_aead_enc4_loop(
        xa_asm(Acc, movdqu_xm(15, 4, 0), pxor_xx(0, 15), pxor_xx(1, 15), pxor_xx(2, 15), pxor_xx(3, 15)),
        16,
        (Nr * 16)
    ).

%% Encrypt 1 block in `xmm_blk` with AES-128 round keys at `[base + off..last]` (clobbers xmm15).
% local
xa_aead_enc1_base_loop(Acc, Base, Blk, Off, Last) ->
    A0 = xa_asm(Acc, movdqu_xm(15, Base, Off)),
    A1 = case (Off == Last) of
        true -> xa_aead_aesenclast(A0, Blk, 15);
        false -> xa_aead_aesenc(A0, Blk, 15)
    end,
    case (Off == Last) of
        true -> A1;
        false -> xa_aead_enc1_base_loop(A1, Base, Blk, (Off + 16), Last)
    end.

%% Emit `rt_aead_aes128_ecb_hw(rdi=ctx) -> 0`: ctx = {key_ptr, in_ptr, out_ptr, cache_ptr, cache_mode}.
%% On cache HIT (cache_mode == 2), encrypts directly from `[cache_ptr + 64..224]` with zero stack frame or key expansion.
% local
xa_rt_aead_ecb_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_aead_aes128_ecb_hw"),
        mov_rr(8, 7),
        mov_rm(0, 8, 32),
        cmp_ri(0, 2),
        jcc("ne", ".Lecb_slow"),
        mov_rm(10, 8, 24),
        mov_rm(6, 8, 8),
        mov_rm(2, 8, 16),
        movdqu_xm(3, 6, 0),
        movdqu_xm(15, 10, 64),
        pxor_xx(3, 15)
    ),
    A1 = xa_asm(
        xa_aead_enc1_base_loop(A0, 10, 3, 80, 224),
        movdqu_mx(2, 0, 3),
        pxor_xx(3, 3),
        pxor_xx(15, 15),
        xor_rr(0, 0),
        ret(),
        label(".Lecb_slow"),
        sub_ri(4, 184),
        mov_rm(7, 8, 0)
    ),
    A2 = xa_asm(
        xa_aead_aes128_expand_onto(A1),
        mov_rm(0, 8, 32),
        cmp_ri(0, 1),
        jcc("ne", ".Lecb_enc"),
        mov_rm(10, 8, 24)
    ),
    A3 = xa_asm(
        xa_aead_gcm_copy16(A2, 10, 64, 4, 0, 11),
        label(".Lecb_enc"),
        mov_rm(6, 8, 8),
        movdqu_xm(3, 6, 0)
    ),
    A4 = xa_aead_enc1(A3, 3, 10),
    xa_asm(
        xa_aead_zero_xmms(
            xa_aead_wipe16(xa_asm(A4, mov_rm(2, 8, 16), movdqu_mx(2, 0, 3), pxor_xx(1, 1)), 0, 11),
            0
        ),
        add_ri(4, 184),
        xor_rr(0, 0),
        ret()
    ).

%% Reduce the 256-bit product [xmm13 : xmm12] modulo the reflected GCM polynomial (xmm7) into xmm10
%% with two PCLMULQDQ folds (clobbers xmm12, xmm14).
% local
xa_aead_ghash_reduce(Acc) ->
    A8 = xa_asm(Acc, movdqa_xx(14, 12)),
    A9 = xa_aead_pclmul(A8, 14, 7, 0),
    A10 = xa_asm(A9, pshufd_xxi(12, 12, 78), pxor_xx(12, 14), movdqa_xx(14, 12)),
    A11 = xa_aead_pclmul(A10, 14, 7, 0),
    xa_asm(A11, pshufd_xxi(12, 12, 78), pxor_xx(12, 14), movdqa_xx(10, 13), pxor_xx(10, 12)).

%% Fold the accumulated Karatsuba middle (xmm14, before the lo/hi correction) into [xmm13 : xmm12], then reduce
%% into xmm10 (clobbers xmm12..xmm15). Reduction is linear, so 4 accumulated products need only one fold.
% local
xa_aead_ghash_fold(Acc) ->
    A4 = xa_asm(Acc, pxor_xx(14, 12), pxor_xx(14, 13), movdqa_xx(15, 14)),
    A5 = xa_aead_pslldq(A4, 15, 8),
    A6 = xa_aead_psrldq(A5, 14, 8),
    xa_aead_ghash_reduce(xa_asm(A6, pxor_xx(12, 15), pxor_xx(13, 14))).

%% Emit reflected GF(2^128) multiply-reduce: xmm10 = GHASH_mul(xmm10, xmm8=H1, xmm9=H_mid, xmm7=poly).
%% Clobbers xmm12, xmm13, xmm14, xmm15.
% local
xa_aead_ghash_mul(Acc) ->
    A0 = xa_asm(Acc, movdqa_xx(12, 10), movdqa_xx(13, 10), pshufd_xxi(14, 10, 78), pxor_xx(14, 10)),
    A1 = xa_aead_pclmul(A0, 12, 8, 0),
    A2 = xa_aead_pclmul(A1, 13, 8, 17),
    A3 = xa_aead_pclmul(A2, 14, 9, 0),
    xa_aead_ghash_fold(A3).

%% Emit `H1 = (H_ref << 1) mod P_r` from `xmm8 = H_ref`, and `xmm9 = pshufd(H1, 0x4E) ^ H1`.
%% Clobbers xmm12, xmm13, xmm14 and the `[rsp + 256]` scratch.
% local
xa_aead_ghash_init_h(Acc) ->
    A0 = xa_asm(Acc, pshufd_xxi(12, 8, 255)),
    A1 = xa_aead_psrad(A0, 12, 31),
    A2 = xa_asm(A1, movdqa_xx(13, 8), movdqa_xx(14, 8)),
    A3 = xa_aead_psllq(A2, 13, 1),
    A4 = xa_aead_psrlq(A3, 14, 63),
    A5 = xa_aead_pslldq(A4, 14, 8),
    A6 = xa_aead_por(A5, 13, 14),
    A7 = xa_aead_load_xmm128(A6, 14, 0, 256, [1, 0, 0, 3254779904]),
    A8 = xa_aead_pand(A7, 12, 14),
    xa_asm(A8, movdqa_xx(8, 13), pxor_xx(8, 12), pshufd_xxi(9, 8, 78), pxor_xx(9, 8)).

%% Store xmm10 as H^k' at `[rsp + hoff]` and its Karatsuba middle at `[rsp + hoff + 64]` (clobbers xmm12).
% local
xa_aead_store_hpow(Acc, Hoff) ->
    xa_asm(
        Acc,
        movdqu_mx(4, Hoff, 10),
        pshufd_xxi(12, 10, 78),
        pxor_xx(12, 10),
        movdqu_mx(4, (Hoff + 64), 12)
    ).

%% Precompute H^1'..H^4' (H^(k+1)' = GHASH_mul(H^k', H)) and their Karatsuba middles into `[rsp + 320..447]`.
% local
xa_aead_gcm_hpowers_onto(Acc) ->
    A0 = xa_asm(Acc, movdqu_mx(4, 320, 8), movdqu_mx(4, 384, 9), movdqa_xx(10, 8)),
    A1 = xa_aead_store_hpow(xa_aead_ghash_mul(A0), 336),
    A2 = xa_aead_store_hpow(xa_aead_ghash_mul(A1), 352),
    xa_aead_store_hpow(xa_aead_ghash_mul(A2), 368).

%% Emit GHASH feed of a single 16-byte big-endian block in `xmm_blk` into `xmm10` (clobbers xmm_blk, xmm12..15).
% local
xa_aead_ghash_block(Acc, Blk) ->
    xa_aead_ghash_mul(xa_asm(Acc, pshufb_xx(Blk, 6), pxor_xx(10, Blk))).

%% Accumulate the Karatsuba partial products of byte-swapped `xmm_blk` times H^k' (`[rsp + hoff]`, middle at
%% `[rsp + moff]`) into lo/hi/mid xmm12/xmm13/xmm14; `first` initializes them (clobbers xmm_blk, xmm4, xmm5, xmm15).
% local
xa_aead_ghash_acc(Acc, Blk, Hoff, Moff, First) ->
    A0 = xa_asm(Acc, movdqu_xm(15, 4, Hoff), movdqa_xx(4, Blk), movdqa_xx(5, Blk)),
    A1 = xa_aead_pclmul(xa_aead_pclmul(A0, 4, 15, 0), 5, 15, 17),
    A2 = xa_asm(A1, pshufd_xxi(15, Blk, 78), pxor_xx(15, Blk), movdqu_xm(Blk, 4, Moff)),
    A3 = xa_aead_pclmul(A2, 15, Blk, 0),
    case al_truthy(First) of
        true -> xa_asm(A3, movdqa_xx(12, 4), movdqa_xx(13, 5), movdqa_xx(14, 15));
        false -> xa_asm(A3, pxor_xx(12, 4), pxor_xx(13, 5), pxor_xx(14, 15))
    end.

%% Emit aggregated 4-block GHASH of big-endian blocks in `xmm0..xmm3`:
%% X = (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H with a single reduction (clobbers xmm0..xmm5, xmm12..xmm15).
% local
xa_aead_ghash4(Acc) ->
    A0 = xa_asm(Acc, pshufb_xx(0, 6), pshufb_xx(1, 6), pshufb_xx(2, 6), pshufb_xx(3, 6), pxor_xx(0, 10)),
    A1 = xa_aead_ghash_acc(A0, 0, 368, 432, true),
    A2 = xa_aead_ghash_acc(A1, 1, 352, 416, nil),
    A3 = xa_aead_ghash_acc(A2, 2, 336, 400, nil),
    A4 = xa_aead_ghash_acc(A3, 3, 320, 384, nil),
    xa_aead_ghash_fold(A4).

%% GHASH a zero-padded remainder (rsi=src, rcx=1..15). Exact 5/12-byte AAD loads pack in registers and may clobber xmm1.
%% The generic path uses `[rsp+256..271]`. Callers must not rely on the input cursor advancing.
% local
xa_aead_ghash_partial(Acc, LblPfx, FastAadP) ->
    A0 = case al_truthy(FastAadP) of
        true ->
            xa_asm(
                Acc,
                cmp_ri(1, 12),
                jcc("e", (LblPfx ++ "_12")),
                cmp_ri(1, 5),
                jcc("ne", (LblPfx ++ "_cp")),
                mov_rm32(0, 6, 0),
                movzx_rm8(2, 6, 4),
                shl_ri(2, 32),
                or_rr(0, 2),
                movq_xr(0, 0),
                jmp((LblPfx ++ "_gh")),
                label((LblPfx ++ "_cp"))
            );
        false -> Acc
    end,
    A1 = xa_asm(
        A0,
        pxor_xx(0, 0),
        movdqu_mx(4, 256, 0),
        xor_rr(2, 2),
        label((LblPfx ++ "_cpl")),
        movzx_rm8(0, 6, 0),
        mov_rr(10, 4),
        add_ri(10, 256),
        add_rr(10, 2),
        mov_mr8(10, 0, 0),
        add_ri(6, 1),
        add_ri(2, 1),
        cmp_rr(2, 1),
        jcc("b", (LblPfx ++ "_cpl")),
        movdqu_xm(0, 4, 256)
    ),
    A2 = case al_truthy(FastAadP) of
        true ->
            xa_asm(
                xa_aead_sse2(
                    xa_aead_emit_bytes(
                        xa_asm(A1, jmp((LblPfx ++ "_gh")), label((LblPfx ++ "_12"))),
                        [243, 15, 126, 6, 102, 15, 110, 78, 8]
                    ),
                    108,
                    0,
                    1
                ),
                label((LblPfx ++ "_gh"))
            );
        false -> A1
    end,
    xa_aead_ghash_block(A2, 0).

%% Emit `vaesenc ymm, ymm, [rsp + off]` (`last` selects vaesenclast).
% local
xa_aead_yaes_m(Acc, Y, Off, Last) ->
    xa_aead_vxm(
        Acc,
        1,
        1,
        2,
        Y,
        case al_truthy(Last) of
            true -> 221;
            false -> 220
        end,
        Y,
        4,
        Off,
        -1
    ).

%% Emit `vpclmulqdq ymm_dst, ymm_src, [rsp + off], imm8`.
% local
xa_aead_yclmul_m(Acc, Dst, Src, Off, Imm) ->
    xa_aead_vxm(Acc, 1, 1, 3, Src, 68, Dst, 4, Off, Imm).

%% Emit a VEX.128 `vpxor xmm_dst, xmm_a, xmm_b` (zeroes the upper lane of the destination).
% local
xa_aead_xvpxor(Acc, Dst, A, B) ->
    xa_aead_vx(Acc, 0, 1, 1, A, 239, Dst, B, -1).

%% Apply AES rounds r..nr to ymm0..ymm3 with the broadcast round keys at `[rsp + 448 + 32 r]`.
% local
xa_aead_yenc4_loop(Acc, R, Nr) ->
    Off = (448 + (32 * R)),
    Lst = (R == Nr),
    A0 = xa_aead_yaes_m(
        xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(Acc, 0, Off, Lst), 1, Off, Lst), 2, Off, Lst),
        3,
        Off,
        Lst
    ),
    case al_truthy(Lst) of
        true -> A0;
        false -> xa_aead_yenc4_loop(A0, (R + 1), Nr)
    end.

%% Encrypt the 8 counter blocks in ymm0..ymm3 with `nr` rounds (round 0 is the key whitening XOR).
% local
xa_aead_yenc4(Acc, Nr) ->
    xa_aead_yenc4_loop(
        xa_aead_ypxor_m(
            xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(Acc, 0, 0, 4, 448), 1, 1, 4, 448), 2, 2, 4, 448),
            3,
            3,
            4,
            448
        ),
        1,
        Nr
    ).

%% Accumulate the 4 carry-less products of block pair ymm `c` by H pair slot `j` into lo ymm12, hi ymm13 and middle
%% ymm14 (`first` initializes them; temporary ymm15, and `c` is consumed).
% local
xa_aead_yghash_acc(Acc, C, J, First) ->
    Off = (928 + (32 * J)),
    case al_truthy(First) of
        true ->
            xa_asm(
                xa_aead_yclmul_m(
                    xa_aead_yclmul_m(
                        xa_aead_yclmul_m(xa_aead_yclmul_m(Acc, 12, C, Off, 0), 13, C, Off, 17),
                        14,
                        C,
                        Off,
                        1
                    ),
                    15,
                    C,
                    Off,
                    16
                ),
                vpxor_yyy(14, 14, 15)
            );
        false ->
            A0 = xa_asm(xa_aead_yclmul_m(Acc, 15, C, Off, 0), vpxor_yyy(12, 12, 15)),
            A1 = xa_asm(xa_aead_yclmul_m(A0, 15, C, Off, 17), vpxor_yyy(13, 13, 15)),
            A2 = xa_asm(xa_aead_yclmul_m(A1, 15, C, Off, 1), vpxor_yyy(14, 14, 15)),
            xa_asm(xa_aead_yclmul_m(A2, C, C, Off, 16), vpxor_yyy(14, 14, C))
    end.

%% Fold the two 128-bit lanes of ymm `r` into xmm `r` (VEX.128, temporary xmm15).
% local
xa_aead_yfold_lanes(Acc, R) ->
    xa_aead_xvpxor(xa_aead_vextracti128(Acc, 15, R, 1), R, R, 15).

%% Emit the aggregated 8-block GHASH of the big-endian block pairs in ymm `c0`..`c3` (memory order) into xmm10:
%% X = (X ^ C0) * H^8 ^ C1 * H^7 ^ ... ^ C7 * H. The block products do not depend on X; X * H^8 is added after the
%% lane fold, so the loop-carried chain is one 128-bit multiply plus the reduction. VEX-encoded throughout.
% local
xa_aead_yghash8(Acc, C0, C1, C2, C3) ->
    A0 = xa_aead_ypshufb_m(
        xa_aead_ypshufb_m(
            xa_aead_ypshufb_m(xa_aead_ypshufb_m(Acc, C0, C0, 4, 1216), C1, C1, 4, 1216),
            C2,
            C2,
            4,
            1216
        ),
        C3,
        C3,
        4,
        1216
    ),
    A1 = xa_aead_yghash_acc(xa_aead_yghash_acc(A0, C0, 0, true), C1, 1, nil),
    A2 = xa_aead_yghash_acc(xa_aead_yghash_acc(A1, C2, 2, nil), C3, 3, nil),
    A3 = xa_aead_yfold_lanes(xa_aead_yfold_lanes(xa_aead_yfold_lanes(A2, 12), 13), 14),
    A4 = xa_aead_xvpxor(xa_aead_vxm(A3, 0, 1, 3, 10, 68, 15, 4, 928, 0), 12, 12, 15),
    A5 = xa_aead_xvpxor(xa_aead_vxm(A4, 0, 1, 3, 10, 68, 15, 4, 928, 17), 13, 13, 15),
    A6 = xa_aead_xvpxor(xa_aead_vxm(A5, 0, 1, 3, 10, 68, 15, 4, 928, 1), 14, 14, 15),
    A7 = xa_aead_xvpxor(xa_aead_vxm(A6, 0, 1, 3, 10, 68, 15, 4, 928, 16), 14, 14, 15),
    A8 = xa_aead_xvpxor(
        xa_aead_xvpxor(
            xa_aead_vx(xa_aead_vx(A7, 0, 1, 1, 15, 115, 7, 14, 8), 0, 1, 1, 14, 115, 3, 14, 8),
            12,
            12,
            15
        ),
        13,
        13,
        14
    ),
    A9 = xa_aead_xvpxor(
        xa_aead_vx(xa_aead_vx(A8, 0, 1, 3, 12, 68, 14, 7, 0), 0, 1, 1, 0, 112, 12, 12, 78),
        12,
        12,
        14
    ),
    A10 = xa_aead_xvpxor(
        xa_aead_vx(xa_aead_vx(A9, 0, 1, 3, 12, 68, 14, 7, 0), 0, 1, 1, 0, 112, 12, 12, 78),
        12,
        12,
        14
    ),
    xa_aead_xvpxor(A10, 10, 13, 12).

%% Move up to `k` instructions from the forward list `xs` onto the reverse accumulator `acc`; returns (acc . rest).
xa_aead_push_n(Acc, Xs, K) ->
    case ((K == 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> al_cons(Acc, Xs);
        false -> xa_aead_push_n(al_cons(al_car(Xs), Acc), al_cdr(Xs), (K - 1))
    end.

%% Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on ymm0..ymm3.
% local
xa_aead_yround(Acc, R, Nr) ->
    case (R == 0) of
        true ->
            xa_aead_ypxor_m(
                xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(Acc, 0, 0, 4, 448), 1, 1, 4, 448), 2, 2, 4, 448),
                3,
                3,
                4,
                448
            );
        false ->
            Off = (448 + (32 * R)),
            Lst = (R == Nr),
            xa_aead_yaes_m(
                xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(Acc, 0, Off, Lst), 1, Off, Lst), 2, Off, Lst),
                3,
                Off,
                Lst
            )
    end.

%% Emit AES rounds r..nr on ymm0..ymm3 (zmm0..zmm3 when `z`), each followed by the next `k` instructions of the
%% forward list `g` (the stitched GHASH), so the AES and carry-less multiply pipes overlap; any leftover instructions
%% follow the last round.
% local
xa_aead_ystitch(Acc, R, Nr, G, K, Z) ->
    Pr = xa_aead_push_n(
        case al_truthy(Z) of
            true -> xa_aead_zround(Acc, R, Nr);
            false -> xa_aead_yround(Acc, R, Nr)
        end,
        G,
        K
    ),
    case (R == Nr) of
        true -> al_car(xa_aead_push_n(al_car(Pr), al_cdr(Pr), 1000000));
        false -> xa_aead_ystitch(al_car(Pr), (R + 1), Nr, al_cdr(Pr), K, Z)
    end.

%% Emit 8 AES-CTR blocks with `nr` rounds stitched with the 8-block GHASH of ymm4, ymm5, ymm8, ymm9.
% local
xa_aead_yenc_ghash(Acc, Nr) ->
    G = lists:reverse(xa_aead_yghash8(nil, 4, 5, 8, 9)),
    K = al_div((al_len(G) + Nr), (Nr + 1)),
    xa_aead_ystitch(Acc, 0, Nr, G, K, nil).

%% Emit the 4 next counter-block pairs into ymm0..ymm3 (byte-swapped to big-endian) and advance ymm11 by 8.
% local
xa_aead_yctr(Acc) ->
    A0 = xa_aead_ypaddd_m(
        xa_aead_ypaddd_m(
            xa_aead_ypaddd_m(xa_aead_ypaddd_m(Acc, 0, 11, 4, 1056), 1, 11, 4, 1088),
            2,
            11,
            4,
            1120
        ),
        3,
        11,
        4,
        1152
    ),
    xa_aead_ypshufb_m(
        xa_aead_ypshufb_m(
            xa_aead_ypshufb_m(
                xa_aead_ypshufb_m(xa_aead_ypaddd_m(A0, 11, 11, 4, 1184), 0, 0, 4, 1216),
                1,
                1,
                4,
                1216
            ),
            2,
            2,
            4,
            1216
        ),
        3,
        3,
        4,
        1216
    ).

%% Emit `ymm(d_i) = ymm_i ^ [rsi + 32 i]; [rdx + 32 i] = ymm(d_i)` for the 4 keystream pairs into registers `ds`.
% local
xa_aead_yxor_out(Acc, Ds, I) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false ->
            xa_aead_yxor_out(
                xa_aead_yst(xa_aead_vxm(Acc, 1, 1, 1, I, 239, al_car(Ds), 6, (32 * I), -1), 2, (32 * I), al_car(Ds)),
                al_cdr(Ds),
                (I + 1)
            )
    end.

%% Emit `rsi += 128; rdx += 128; rcx -= 128`.
% local
xa_aead_yadvance(Acc) ->
    xa_asm(Acc, add_ri(6, 128), add_ri(2, 128), sub_ri(1, 128)).

%% Duplicate the 128-bit value at `[rsp + src]` into both lanes of the 32-byte slot at `[rsp + dst]` (clobbers xmm15).
% local
xa_aead_dup_slot(Acc, Src, Dst) ->
    xa_asm(Acc, movdqu_xm(15, 4, Src), movdqu_mx(4, Dst, 15), movdqu_mx(4, (Dst + 16), 15)).

%% Copy round keys rk[r..nr] into their broadcast slots.
% local
xa_aead_yrk_loop(Acc, R, Nr) ->
    case (R > Nr) of
        true -> Acc;
        false -> xa_aead_yrk_loop(xa_aead_dup_slot(Acc, (16 * R), (448 + (32 * R))), (R + 1), Nr)
    end.

%% Store the H^k' values at `[rsp + lo-src]` and `[rsp + hi-src]` as one 32-byte pair slot at `[rsp + dst]`.
% local
xa_aead_hpair(Acc, LoSrc, HiSrc, Dst) ->
    xa_asm(
        Acc,
        movdqu_xm(15, 4, LoSrc),
        movdqu_mx(4, Dst, 15),
        movdqu_xm(15, 4, HiSrc),
        movdqu_mx(4, (Dst + 16), 15)
    ).

%% Fill the VAES broadcast round keys, counter steps, and byte-swap mask in `[rsp + 448..1247]`.
% local
xa_aead_vaes_frame_tail(Acc, Nr) ->
    A6 = xa_aead_store_u32s(
        xa_aead_store_u32s(
            xa_aead_yrk_loop(Acc, 0, Nr),
            0,
            1056,
            [1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0]
        ),
        0,
        1120,
        [5, 0, 0, 0, 6, 0, 0, 0, 7, 0, 0, 0, 8, 0, 0, 0]
    ),
    A7 = xa_aead_store_u32s(A6, 0, 1184, [8, 0, 0, 0, 8, 0, 0, 0]),
    xa_aead_store_u32s(
        A7,
        0,
        1216,
        [202182159, 134810123, 67438087, 66051, 202182159, 134810123, 67438087, 66051]
    ).

%% With flags bit 3 (r8 = ctx, xmm10 = H^4'), compute H^5'..H^8' and fill the VAES frame: broadcast round keys,
%% H pairs, counter steps and the ymm byte-swap mask (label prefix `p`).
% local
xa_aead_vaes_setup(Acc, Nr, P) ->
    A0 = xa_asm(Acc, mov_rm(0, 8, 72), and_ri(0, 72), cmp_ri(0, 8), jcc("ne", (P ++ "_novaes"))),
    A1 = xa_asm(xa_aead_ghash_mul(A0), movdqu_mx(4, 1248, 10)),
    A2 = xa_asm(xa_aead_ghash_mul(A1), movdqu_mx(4, 1264, 10)),
    A3 = xa_asm(xa_aead_ghash_mul(A2), movdqu_mx(4, 1280, 10)),
    A4 = xa_asm(xa_aead_ghash_mul(A3), movdqu_mx(4, 1296, 10)),
    A5 = xa_aead_hpair(
        xa_aead_hpair(xa_aead_hpair(xa_aead_hpair(A4, 1296, 1280, 928), 1264, 1248, 960), 368, 352, 992),
        336,
        320,
        1024
    ),
    xa_asm(xa_aead_vaes_frame_tail(A5, Nr), label((P ++ "_novaes"))).

%% Emit the VAES CTR loops (128 bytes per iteration), entered with rsi = in, rdx = out, rcx = remaining,
%% r9 = is_decrypt, r8 = ctx; both fall through to the 4-block loop with fewer than 128 bytes left. Seal hashes the
%% previous iteration's ciphertext (kept in ymm4, ymm5, ymm8, ymm9) while encrypting the next 8 blocks; open hashes the
%% 8 ciphertext blocks it is decrypting.
% local
xa_aead_vaes_ctr(Acc, Nr, P) ->
    A0 = xa_asm(
        xa_aead_vinserti128(
            xa_asm(
                Acc,
                mov_rm(0, 8, 72),
                and_ri(0, 72),
                cmp_ri(0, 8),
                jcc("ne", (P ++ "_bulk4")),
                cmp_ri(1, 128),
                jcc("b", (P ++ "_bulk4")),
                vzeroupper()
            ),
            11,
            11,
            11,
            1
        ),
        cmp_ri(9, 0),
        jcc("ne", (P ++ "_v8o"))
    ),
    A1 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc4(xa_aead_yctr(A0), Nr), [4, 5, 8, 9], 0)),
    A2 = xa_asm(A1, label((P ++ "_v8s")), cmp_ri(1, 128), jcc("b", (P ++ "_v8s_end"))),
    A3 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc_ghash(xa_aead_yctr(A2), Nr), [4, 5, 8, 9], 0)),
    A4 = xa_aead_yghash8(xa_asm(A3, jmp((P ++ "_v8s")), label((P ++ "_v8s_end"))), 4, 5, 8, 9),
    A5 = xa_asm(A4, jmp((P ++ "_v8_end")), label((P ++ "_v8o")), cmp_ri(1, 128), jcc("b", (P ++ "_v8_end"))),
    A6 = xa_aead_yctr(xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(A5, 4, 6, 0), 5, 6, 32), 8, 6, 64), 9, 6, 96)),
    A7 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc_ghash(A6, Nr), [0, 1, 2, 3], 0)),
    xa_asm(
        A7,
        jmp((P ++ "_v8o")),
        label((P ++ "_v8_end")),
        vzeroupper(),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384)
    ).

%% Fold the middle zmm `mid` into zmm `lo` / `hi` and reduce every 128-bit lane into `hi` with the constant at
%% `[rsp + 1472]` (two folds, as in `xa-aead-ghash-reduce`; temporary `t`).
% local
xa_aead_zreduce(Acc, Lo, Hi, Mid, T) ->
    A0 = xa_aead_ev(xa_aead_ev(Acc, 2, 1, 1, 0, T, 115, 7, Mid, 8), 2, 1, 1, 0, Mid, 115, 3, Mid, 8),
    A1 = xa_aead_evm(
        xa_aead_zxor(xa_aead_zxor(A0, Lo, Lo, T), Hi, Hi, Mid),
        2,
        1,
        3,
        0,
        Lo,
        68,
        T,
        4,
        1472,
        64,
        0
    ),
    A2 = xa_aead_evm(
        xa_aead_zxor(xa_aead_ev(A1, 2, 1, 1, 0, 0, 112, Lo, Lo, 78), Lo, Lo, T),
        2,
        1,
        3,
        0,
        Lo,
        68,
        T,
        4,
        1472,
        64,
        0
    ),
    xa_aead_z3(xa_aead_ev(A2, 2, 1, 1, 0, 0, 112, Lo, Lo, 78), 3, 1, 37, Hi, Lo, T, 150).

%% Emit one 16-block paired Karatsuba GHASH part over big-endian block quads zmm4..zmm7 with H quads at `[r10 + q]`
%% and Karatsuba middles at `[r10 + qk]`: `init` starts new lo / hi / mid_k sums, `xin` folds X into the first block,
%% and `red` finishes `mid = mid_k ^ lo ^ hi`, reduces, and folds the 4 lanes into xmm10 (X).
% local
xa_aead_zghash_part(Acc, Nr, Q, Qk, Xin, Init, Red) ->
    A0 = xa_aead_gcm_zghash_k_pair(
        xa_aead_gcm_zghash_k_pair(Acc, 0, Init, Nr, Q, Qk, Xin),
        2,
        nil,
        Nr,
        Q,
        Qk,
        Xin
    ),
    case al_truthy(Red) of
        true ->
            xa_aead_xvpxor(
                xa_aead_vextracti128(
                    xa_aead_vx(
                        xa_aead_ev(
                            xa_aead_zreduce(xa_aead_z3(A0, 3, 1, 37, 14, 8, 9, 150), 8, 9, 14, 12),
                            2,
                            1,
                            3,
                            1,
                            0,
                            59,
                            9,
                            12,
                            1
                        ),
                        1,
                        1,
                        1,
                        9,
                        239,
                        9,
                        12,
                        -1
                    ),
                    12,
                    9,
                    1
                ),
                10,
                9,
                12
            );
        false -> A0
    end.

%% Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on zmm0..zmm3 with round key zmm(16 + r).
% local
xa_aead_zround(Acc, R, Nr) ->
    K = (16 + R),
    O = case (R == 0) of
        true -> 239;
        false -> case (R == Nr) of
            true -> 221;
            false -> 220
        end
    end,
    M = case (R == 0) of
        true -> 1;
        false -> 2
    end,
    xa_aead_z3(
        xa_aead_z3(
            xa_aead_z3(xa_aead_z3(Acc, M, 0, O, 0, 0, K, -1), M, 0, O, 1, 1, K, -1),
            M,
            0,
            O,
            2,
            2,
            K,
            -1
        ),
        M,
        0,
        O,
        3,
        3,
        K,
        -1
    ).

%% Emit the next 16 byte-swapped counter blocks into zmm0..zmm3 and advance zmm13 by 16.
% local
xa_aead_zctr(Acc) ->
    A0 = xa_aead_z3(xa_aead_z3(Acc, 1, 0, 254, 1, 13, 15, -1), 2, 0, 0, 0, 13, 31, -1),
    A1 = xa_aead_z3(xa_aead_z3(A0, 1, 0, 254, 2, 1, 15, -1), 2, 0, 0, 1, 1, 31, -1),
    A2 = xa_aead_z3(xa_aead_z3(A1, 1, 0, 254, 3, 2, 15, -1), 2, 0, 0, 2, 2, 31, -1),
    xa_aead_z3(xa_aead_z3(A2, 1, 0, 254, 13, 3, 15, -1), 2, 0, 0, 3, 3, 31, -1).

%% Emit `zmm(d_i) = zmm_i ^ [rsi + 64 i]; [rdx + 64 i] = zmm(d_i)` for the 4 keystream quads into registers `ds`,
%% then `rsi += 256; rdx += 256; rcx -= 256` once `ds` is exhausted.
% local
xa_aead_zxor_out(Acc, Ds, I) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> xa_asm(Acc, add_ri(6, 256), add_ri(2, 256), sub_ri(1, 256));
        false ->
            xa_aead_zxor_out(
                xa_aead_zst(
                    xa_aead_evm(Acc, 2, 1, 1, 0, I, 239, al_car(Ds), 6, (64 * I), 64, -1),
                    2,
                    (64 * I),
                    al_car(Ds)
                ),
                al_cdr(Ds),
                (I + 1)
            )
    end.

%% Emit one 256-byte iteration: the next 16 counter blocks, `nr` AES rounds stitched with the reverse instruction
%% list `g` (a GHASH part, or nil), and the output XOR into registers `ds`.
% local
xa_aead_zstep(Acc, Nr, G, Ds) ->
    Gl = lists:reverse(G),
    xa_aead_zxor_out(
        xa_aead_ystitch(xa_aead_zctr(Acc), 0, Nr, Gl, al_div((al_len(Gl) + Nr), (Nr + 1)), true),
        Ds,
        0
    ).

%% Load the 4 ciphertext quads at `[rsi]` into zmm4..zmm7.
% local
xa_aead_zld4(Acc) ->
    xa_aead_zld(xa_aead_zld(xa_aead_zld(xa_aead_zld(Acc, 4, 6, 0), 5, 6, 64), 6, 6, 128), 7, 6, 192).

%% Broadcast round keys rk[r..nr] from `[base + off0 + 16*r]` into zmm(16 + r).
% local
xa_aead_zrk_loop(Acc, Base, Off0, R, Nr) ->
    case (R > Nr) of
        true -> Acc;
        false ->
            xa_aead_zrk_loop(
                xa_aead_evm(Acc, 2, 1, 2, 0, 0, 90, (16 + R), Base, (Off0 + (16 * R)), 16, -1),
                Base,
                Off0,
                (R + 1),
                Nr
            )
    end.

%% Fill the zmm state: counters xmm11 + 1..4 in zmm13, byte-swap mask, reduction constant, counter step (zmm15),
%% round keys (directly from cache on cached calls to avoid store-to-load stalls), and base pointer r10.
% local
xa_aead_zsetup(Acc, Nr, P) ->
    A0 = xa_aead_vxm(
        xa_aead_vxm(
            xa_aead_vxm(xa_aead_vxm(Acc, 0, 1, 1, 11, 254, 0, 4, 304, -1), 0, 1, 1, 0, 254, 1, 4, 304, -1),
            0,
            1,
            1,
            1,
            254,
            2,
            4,
            304,
            -1
        ),
        0,
        1,
        1,
        2,
        254,
        3,
        4,
        304,
        -1
    ),
    A1 = xa_aead_ev(
        xa_aead_ev(xa_aead_ev(A0, 2, 1, 3, 0, 0, 56, 13, 1, 1), 2, 1, 3, 0, 13, 56, 13, 2, 2),
        2,
        1,
        3,
        0,
        13,
        56,
        13,
        3,
        3
    ),
    A2 = xa_aead_zbcast(xa_asm(A1, movdqu_mx(4, 1536, 6)), 31, 1536),
    A3 = xa_aead_zst(xa_aead_zbcast(xa_asm(A2, movdqu_mx(4, 256, 7)), 12, 256), 4, 1472, 12),
    A4 = xa_asm(A3, mov_rm(0, 8, 96), cmp_ri(0, 0), jcc("ne", (P ++ "_z_ch"))),
    A5 = xa_aead_gcm_zhpow_to(xa_aead_zrk_loop(A4, 4, 0, 0, Nr), 4),
    A6 = case (Nr == 10) of
        true ->
            xa_aead_ev(
                xa_aead_ev(
                    xa_aead_ev(xa_aead_ev(A5, 2, 1, 1, 1, 0, 111, 27, 8, -1), 2, 1, 1, 1, 0, 111, 28, 4, -1),
                    2,
                    1,
                    1,
                    1,
                    0,
                    111,
                    29,
                    2,
                    -1
                ),
                2,
                1,
                1,
                1,
                0,
                111,
                30,
                0,
                -1
            );
        false -> A5
    end,
    A7 = xa_aead_zrk_loop(
        xa_asm(A6, mov_rr(10, 4), jmp((P ++ "_z_hd")), label((P ++ "_z_ch")), mov_rm(10, 8, 88)),
        10,
        64,
        0,
        Nr
    ),
    A8 = case (Nr == 10) of
        true ->
            xa_aead_zld(
                xa_aead_zld(xa_aead_zld(xa_aead_zld(A7, 27, 10, 960), 28, 10, 1024), 29, 10, 1088),
                30,
                10,
                1152
            );
        false -> A7
    end,
    xa_aead_zbcast(xa_aead_store_u32s(xa_asm(A8, label((P ++ "_z_hd"))), 0, 256, [4, 0, 0, 0]), 15, 256).

%% Zero zmm`i`..zmm31 (vzeroupper does not reach them).
% local
xa_aead_zwipe_regs(Acc, I) ->
    case (I > 31) of
        true -> Acc;
        false -> xa_aead_zwipe_regs(xa_aead_zxor(Acc, I, I, I), (I + 1))
    end.

%% Leave the zmm path: last used counter into xmm11, clear the upper register state, reload the xmm constants
%% (mask, reduction constant, H^1' and its middle) and wipe zmm16..zmm31 (frame slots are wiped in xa-aead-gcm-wipe-any).
% local
xa_aead_zexit(Acc) ->
    A0 = xa_aead_vxm(xa_aead_ev(Acc, 2, 1, 3, 0, 0, 57, 13, 11, 0), 0, 1, 1, 11, 250, 11, 4, 304, -1),
    A1 = xa_asm(
        A0,
        vzeroupper(),
        movdqu_xm(6, 4, 1536),
        movdqu_xm(7, 4, 1472),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384)
    ),
    xa_aead_zwipe_regs(xa_aead_zxor(A1, 16, 16, 16), 17).

%% Emit the 16-block CTR loops for flags bit 6 with at least 256 bytes, entered like `xa-aead-vaes-ctr` and leaving
%% fewer than 64 bytes (draining 64..255 B remainders via `xa-aead-gcm-ztail`). Seal hashes each iteration's ciphertext
%% (zmm4..zmm7) during the next one: the first 16 blocks of each 32-block group by Q4..Q7, the second by Q0..Q3 with
%% the reduction; a pending group half is flushed after the loop. Open hashes 32 blocks per two iterations, last 16 by Q0..Q3.
% local
xa_aead_zaes_ctr(Acc, Nr, P) ->
    A0 = xa_asm(
        Acc,
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("e", (P ++ "_z_skip")),
        cmp_ri(1, 256),
        jcc("b", (P ++ "_z_skip")),
        vzeroupper()
    ),
    A1 = xa_asm(
        xa_aead_zstep(
            xa_asm(xa_aead_zsetup(A0, Nr, P), cmp_ri(9, 0), jcc("ne", (P ++ "_zo"))),
            Nr,
            nil,
            [4, 5, 6, 7]
        ),
        label((P ++ "_zs1")),
        cmp_ri(1, 256),
        jcc("b", (P ++ "_zf1"))
    ),
    A2 = xa_asm(
        xa_aead_zstep(A1, Nr, xa_aead_zghash_part(nil, Nr, 1216, 704, true, true, nil), [4, 5, 6, 7]),
        cmp_ri(1, 256),
        jcc("b", (P ++ "_zf2"))
    ),
    A3 = xa_asm(
        xa_aead_zstep(A2, Nr, xa_aead_zghash_part(nil, Nr, 960, 448, nil, nil, true), [4, 5, 6, 7]),
        jmp((P ++ "_zs1")),
        label((P ++ "_zf1"))
    ),
    A4 = xa_asm(
        xa_aead_zghash_part(A3, Nr, 960, 448, true, true, true),
        jmp((P ++ "_zx")),
        label((P ++ "_zf2")),
        cmp_ri(1, 176),
        jcc("b", (P ++ "_zf2p"))
    ),
    A4b = xa_asm(
        xa_aead_gcm_ztail11_stitched(A4, Nr, P, xa_aead_zghash_part(nil, Nr, 960, 448, nil, nil, true)),
        label((P ++ "_zf2p"))
    ),
    A5 = xa_asm(
        xa_aead_zghash_part(A4b, Nr, 960, 448, nil, nil, true),
        jmp((P ++ "_zx")),
        label((P ++ "_zo")),
        cmp_ri(1, 512),
        jcc("b", (P ++ "_zo1"))
    ),
    A6 = xa_aead_zstep(
        xa_aead_zld4(A5),
        Nr,
        xa_aead_zghash_part(nil, Nr, 1216, 704, true, true, nil),
        [0, 1, 2, 3]
    ),
    A7 = xa_asm(
        xa_aead_zstep(
            xa_aead_zld4(A6),
            Nr,
            xa_aead_zghash_part(nil, Nr, 960, 448, nil, nil, true),
            [0, 1, 2, 3]
        ),
        jmp((P ++ "_zo")),
        label((P ++ "_zo1")),
        cmp_ri(1, 256),
        jcc("b", (P ++ "_zx"))
    ),
    A8 = xa_aead_zstep(
        xa_aead_zld4(A7),
        Nr,
        xa_aead_zghash_part(nil, Nr, 960, 448, true, true, true),
        [0, 1, 2, 3]
    ),
    xa_asm(
        xa_aead_zexit(xa_aead_gcm_ztail(xa_asm(A8, label((P ++ "_zx"))), Nr, P)),
        label((P ++ "_z_skip"))
    ).

%% Emit the 4-block (64 B per iteration) AES-CTR + aggregated GHASH bulk loop with `nr` rounds and label prefix `p`.
%% On entry: rsi=in_ptr, rdx=out_ptr, rcx=rem_len, r9=is_decrypt.
% local
xa_aead_gcm_bulk4_onto(Acc, Nr, P) ->
    A0 = xa_asm(
        Acc,
        label((P ++ "_bulk4")),
        cmp_ri(1, 64),
        jcc("b", (P ++ "_bulk1")),
        movdqu_xm(12, 4, 304),
        paddd_xx(11, 12),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6),
        paddd_xx(11, 12),
        movdqa_xx(1, 11),
        pshufb_xx(1, 6),
        paddd_xx(11, 12),
        movdqa_xx(2, 11),
        pshufb_xx(2, 6),
        paddd_xx(11, 12),
        movdqa_xx(3, 11),
        pshufb_xx(3, 6)
    ),
    A1 = xa_aead_enc4(A0, Nr),
    A2 = xa_asm(
        A1,
        movdqu_xm(4, 6, 0),
        movdqu_xm(5, 6, 16),
        pxor_xx(0, 4),
        pxor_xx(1, 5),
        movdqu_mx(2, 0, 0),
        movdqu_mx(2, 16, 1),
        movdqu_xm(12, 6, 32),
        movdqu_xm(13, 6, 48),
        pxor_xx(2, 12),
        pxor_xx(3, 13),
        movdqu_mx(2, 32, 2),
        movdqu_mx(2, 48, 3),
        cmp_ri(9, 0),
        jcc("e", (P ++ "_bulk4_h")),
        movdqa_xx(0, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 12),
        movdqa_xx(3, 13),
        label((P ++ "_bulk4_h"))
    ),
    A3 = xa_aead_ghash4(A2),
    xa_asm(A3, add_ri(6, 64), add_ri(2, 64), sub_ri(1, 64), jmp((P ++ "_bulk4"))).

%% Emit the 1-block + partial-tail AES-CTR + GHASH epilogue with `nr` rounds and label prefix `p` (seal hashes the
%% ciphertext it writes, open the ciphertext it reads).
% local
xa_aead_gcm_tail_onto(Acc, Nr, P) ->
    A0 = xa_asm(
        Acc,
        label((P ++ "_bulk1")),
        cmp_ri(1, 16),
        jcc("b", (P ++ "_rem")),
        movdqu_xm(12, 4, 304),
        paddd_xx(11, 12),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6)
    ),
    A1 = xa_aead_enc1(A0, 0, Nr),
    A2 = xa_asm(
        A1,
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(2, 0, 0),
        cmp_ri(9, 0),
        jcc("e", (P ++ "_bulk1_h")),
        movdqa_xx(0, 4),
        label((P ++ "_bulk1_h"))
    ),
    A3 = xa_aead_ghash_block(A2, 0),
    A4 = xa_asm(
        A3,
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(1, 16),
        jmp((P ++ "_bulk1")),
        label((P ++ "_rem")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 104),
        cmp_ri(1, 0),
        jcc("ne", (P ++ "_rem_go")),
        cmp_ri(9, 0),
        jcc("ne", (P ++ "_payload_done")),
        cmp_ri(0, 0),
        jcc("e", (P ++ "_payload_done")),
        label((P ++ "_rem_go")),
        movdqu_xm(12, 4, 304),
        paddd_xx(11, 12),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6)
    ),
    A5 = xa_aead_enc1(A4, 0, Nr),
    A6 = xa_asm(
        A5,
        movdqu_mx(4, 256, 0),
        pxor_xx(1, 1),
        movdqu_mx(4, 288, 1),
        xor_rr(10, 10),
        cmp_ri(1, 0),
        jcc("e", (P ++ "_rem_tail")),
        label((P ++ "_rem_lp")),
        movzx_rm8(0, 6, 0),
        mov_rr(11, 4),
        add_ri(11, 256),
        add_rr(11, 10),
        movzx_rm8(8, 11, 0),
        xor_rr(8, 0),
        mov_mr8(2, 0, 8),
        cmp_ri(9, 0),
        cmovcc("ne", 8, 0),
        mov_rr(11, 4),
        add_ri(11, 288),
        add_rr(11, 10),
        mov_mr8(11, 0, 8),
        add_ri(6, 1),
        add_ri(2, 1),
        add_ri(10, 1),
        cmp_rr(10, 1),
        jcc("b", (P ++ "_rem_lp")),
        label((P ++ "_rem_tail")),
        cmp_ri(9, 0),
        jcc("ne", (P ++ "_rem_gh")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 104),
        cmp_ri(0, 0),
        jcc("e", (P ++ "_rem_gh")),
        and_ri(0, 255),
        mov_rr(11, 4),
        add_ri(11, 256),
        add_rr(11, 10),
        movzx_rm8(8, 11, 0),
        xor_rr(8, 0),
        mov_mr8(2, 0, 8),
        mov_rr(11, 4),
        add_ri(11, 288),
        add_rr(11, 10),
        mov_mr8(11, 0, 8),
        label((P ++ "_rem_gh")),
        movdqu_xm(0, 4, 288)
    ),
    xa_aead_ghash_block(A6, 0).

%% Build J0 in big-endian byte order into xmm11 (clobbers rax, rcx, rdx, rsi, r10, xmm0, xmm10, xmm12..15; keeps r8 = ctx).
%% Fast path when ctx[80] == 12: J0 = nonce(12) || 0x00000001; else NIST SP 800-38D §7.1 GHASH(H, iv || pad || len).
% local
xa_aead_gcm_j0_onto(Acc, P) ->
    A0 = xa_asm(
        Acc,
        mov_rm(6, 8, 8),
        mov_rm(1, 8, 80),
        cmp_ri(1, 12),
        jcc("ne", (P ++ "_j0_iv")),
        mov_rm(0, 6, 0),
        mov_mr(4, 256, 0),
        mov_rm32(0, 6, 8),
        mov_mr32(4, 264, 0),
        mov_ri(0, 16777216),
        mov_mr32(4, 268, 0),
        movdqu_xm(11, 4, 256),
        jmp((P ++ "_j0_done")),
        label((P ++ "_j0_iv")),
        pxor_xx(10, 10),
        label((P ++ "_iv_lp")),
        cmp_ri(1, 16),
        jcc("b", (P ++ "_iv_rem")),
        movdqu_xm(0, 6, 0)
    ),
    A1 = xa_aead_ghash_block(A0, 0),
    A2 = xa_asm(
        A1,
        add_ri(6, 16),
        sub_ri(1, 16),
        jmp((P ++ "_iv_lp")),
        label((P ++ "_iv_rem")),
        cmp_ri(1, 0),
        jcc("e", (P ++ "_iv_len"))
    ),
    A3 = xa_asm(
        xa_aead_ghash_partial(A2, (P ++ "_iv"), nil),
        label((P ++ "_iv_len")),
        mov_rm(0, 8, 80),
        shl_ri(0, 3),
        mov_mr(4, 256, 0),
        xor_rr(0, 0),
        mov_mr(4, 264, 0),
        movdqu_xm(0, 4, 256),
        pxor_xx(10, 0)
    ),
    A4 = xa_aead_ghash_mul(A3),
    xa_asm(A4, movdqa_xx(11, 10), pshufb_xx(11, 6), label((P ++ "_j0_done"))).

%% Emit GCM key-schedule + H-power setup with optional pre-expanded cache (ctx[88]=cache_ptr, ctx[96]=0 uncached /
%% 1 MISS populate / 2 HIT reuse). Leaves r8 = ctx, xmm6 = bswap, xmm7 = poly, xmm8 = H^1', xmm9 = H^1'_k.
% local
xa_aead_gcm_key_setup(Acc, Nr, P) ->
    A0 = xa_aead_load_xmm128(
        xa_aead_load_xmm128(
            xa_aead_store_u32s(Acc, 0, 304, [1, 0, 0, 0]),
            6,
            0,
            256,
            [202182159, 134810123, 67438087, 66051]
        ),
        7,
        0,
        256,
        [0, 3254779904, 0, 0]
    ),
    A1 = xa_asm(
        A0,
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 96),
        cmp_ri(0, 2),
        jcc("e", (P ++ "_chit")),
        mov_rm(7, 8, 0)
    ),
    A2 = xa_aead_enc1(xa_asm(xa_aead_expand_onto(A1, Nr), pxor_xx(8, 8)), 8, Nr),
    A3 = xa_aead_vaes_setup(
        xa_asm(
            xa_aead_gcm_hpowers_onto(xa_aead_ghash_init_h(xa_asm(A2, pshufb_xx(8, 6)))),
            mov_rm(8, 4, 272)
        ),
        Nr,
        P
    ),
    A4 = xa_asm(A3, mov_rm(0, 8, 96), cmp_ri(0, 1), jcc("ne", (P ++ "_sj0")), mov_rm(10, 8, 88)),
    A5 = xa_aead_gcm_copy16(xa_aead_gcm_copy16(A4, 10, 64, 4, 0, (Nr + 1)), 10, 320, 4, 320, 8),
    A6 = xa_asm(
        A5,
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("ne", (P ++ "_cmz")),
        and_ri(0, 72),
        cmp_ri(0, 8),
        jcc("ne", (P ++ "_sj0"))
    ),
    A7 = xa_asm(
        xa_aead_gcm_copy16(A6, 10, 1472, 4, 928, 8),
        jmp((P ++ "_sj0")),
        label((P ++ "_cmz")),
        vzeroupper(),
        movdqu_mx(4, 1536, 6),
        movdqu_mx(4, 256, 7)
    ),
    A8 = xa_aead_gcm_zhpow_to(xa_aead_zst(xa_aead_zbcast(A7, 12, 256), 4, 1472, 12), 10),
    A9 = xa_asm(
        A8,
        vzeroupper(),
        movdqu_xm(6, 4, 1536),
        movdqu_xm(7, 4, 1472),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384),
        jmp((P ++ "_sj0")),
        label((P ++ "_chit")),
        mov_rm(10, 8, 88)
    ),
    A10 = xa_asm(
        xa_aead_gcm_copy16(A9, 4, 0, 10, 64, (Nr + 1)),
        movdqu_xm(8, 10, 320),
        movdqu_xm(9, 10, 384),
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("e", (P ++ "_ch4")),
        mov_rm(0, 8, 40),
        cmp_ri(0, 256),
        jcc("b", (P ++ "_ch4")),
        movdqu_mx(4, 320, 8),
        movdqu_mx(4, 384, 9),
        jmp((P ++ "_sj0")),
        label((P ++ "_ch4"))
    ),
    A11 = xa_asm(
        xa_aead_gcm_copy16(A10, 4, 320, 10, 320, 8),
        mov_rm(0, 8, 72),
        and_ri(0, 72),
        cmp_ri(0, 8),
        jcc("ne", (P ++ "_sj0"))
    ),
    xa_asm(
        xa_aead_vaes_frame_tail(xa_aead_gcm_copy16(A11, 4, 928, 10, 1472, 8), Nr),
        label((P ++ "_sj0"))
    ).

%% Emit GCM setup for `nr` rounds: key schedule / cache load, constants, H^1..H^4, VAES setup, J0 and E(K, J0), zero X,
%% then GHASH AAD. Leaves r8 = ctx.
% local
xa_aead_gcm_setup_onto(Acc, Nr, P) ->
    A5 = xa_asm(xa_aead_gcm_j0_onto(xa_aead_gcm_key_setup(Acc, Nr, P), P), movdqa_xx(0, 11)),
    A6 = xa_aead_enc1(A5, 0, Nr),
    A7 = xa_asm(
        A6,
        movdqu_mx(4, 240, 0),
        pshufb_xx(11, 6),
        pxor_xx(10, 10),
        mov_rm(6, 8, 16),
        mov_rm(1, 8, 24),
        label((P ++ "_aad_lp")),
        cmp_ri(1, 16),
        jcc("b", (P ++ "_aad_rem")),
        movdqu_xm(0, 6, 0)
    ),
    A8 = xa_aead_ghash_block(A7, 0),
    A9 = xa_asm(
        A8,
        add_ri(6, 16),
        sub_ri(1, 16),
        jmp((P ++ "_aad_lp")),
        label((P ++ "_aad_rem")),
        cmp_ri(1, 0),
        jcc("e", (P ++ "_aad_done"))
    ),
    xa_asm(xa_aead_ghash_partial(A9, (P ++ "_aad"), true), label((P ++ "_aad_done")), mov_rm(8, 4, 272)).

%% Zero the first 1472 bytes of the GCM frame (round keys, H powers, Q/Qk, keystream and tag scratch) and xmm0..xmm15
%% before return (legacy SSE only, so the AES-NI path never needs AVX; the VAES loops already ran vzeroupper and the
%% zmm loop wiped zmm16..zmm31).
% local
xa_aead_gcm_wipe(Acc) ->
    xa_aead_zero_xmms(xa_aead_wipe16(xa_asm(Acc, pxor_xx(1, 1)), 0, 92), 0).

%% Zero the first 1472 frame bytes with 23 512-bit stores, then every zmm0..zmm15 (`vzeroall`), when flags bit 6 is set
%% (r8 = ctx), else run `xa-aead-gcm-wipe`; label prefix `p`.
% local
xa_aead_gcm_wipe_any(Acc, P) ->
    A0 = xa_asm(Acc, mov_rm(9, 8, 72), test_ri(9, 64), jcc("e", (P ++ "_wsse"))),
    xa_asm(
        xa_aead_gcm_wipe(
            xa_asm(
                xa_aead_vzeroall(xa_aead_zwipe_frame(xa_aead_zxor(A0, 0, 0, 0), 0, 23)),
                jmp((P ++ "_wdone")),
                label((P ++ "_wsse"))
            )
        ),
        label((P ++ "_wdone"))
    ).

%% Store `n` zero zmm words (zmm0 must be zero) from `[rsp + off]`.
% local
xa_aead_zwipe_frame(Acc, Off, N) ->
    case (N == 0) of
        true -> Acc;
        false -> xa_aead_zwipe_frame(xa_aead_zst(Acc, 4, Off, 0), (Off + 64), (N - 1))
    end.

%% Emit AES-NI/PCLMULQDQ GCM `name` with `nr` rounds and local label prefix `p`, one pass over the payload. Seal
%% writes the tag; open hashes the ciphertext while decrypting, compares the tag in constant time and wipes the output
%% on mismatch. Return 1 on success, 0 on tag mismatch.
% local
xa_rt_aead_gcm_onto(Acc, Nr, Name, P) ->
    A0 = xa_asm(Acc, label(Name), sub_ri(4, 1600), mov_mr(4, 272, 7)),
    A11 = xa_asm(
        xa_aead_gcm_setup_onto(A0, Nr, P),
        mov_rm(8, 4, 272),
        mov_rm(6, 8, 32),
        mov_rm(1, 8, 40),
        mov_rm(2, 8, 48),
        mov_rm(9, 8, 64)
    ),
    A13 = xa_aead_gcm_tail_onto(
        xa_aead_gcm_bulk4_onto(xa_aead_vaes_ctr(xa_aead_zaes_ctr(A11, Nr, P), Nr, P), Nr, P),
        Nr,
        P
    ),
    A14 = xa_asm(
        A13,
        label((P ++ "_payload_done")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 40),
        cmp_ri(9, 0),
        jcc("ne", (P ++ "_len_nt")),
        mov_rm(10, 8, 104),
        cmp_ri(10, 0),
        jcc("e", (P ++ "_len_nt")),
        add_ri(0, 1),
        label((P ++ "_len_nt")),
        shl_ri(0, 3),
        mov_mr(4, 256, 0),
        mov_rm(0, 8, 24),
        shl_ri(0, 3),
        mov_mr(4, 264, 0),
        movdqu_xm(0, 4, 256),
        pxor_xx(10, 0)
    ),
    A15 = xa_aead_ghash_mul(A14),
    A16 = xa_asm(
        A15,
        pshufb_xx(10, 6),
        movdqu_xm(0, 4, 240),
        pxor_xx(10, 0),
        mov_rm(2, 8, 56),
        cmp_ri(9, 0),
        jcc("e", (P ++ "_store_tag")),
        movdqu_xm(0, 2, 0),
        pxor_xx(10, 0),
        movdqu_mx(4, 256, 10),
        mov_rm(0, 4, 256),
        mov_rm(2, 4, 264),
        or_rr(0, 2),
        jcc("e", (P ++ "_success")),
        mov_rm(1, 8, 40),
        mov_rm(7, 8, 48),
        xor_rr(0, 0),
        ascii(xa_md_bytes_loop([243, 170], nil)),
        xor_rr(0, 0),
        jmp((P ++ "_exit")),
        label((P ++ "_store_tag")),
        movdqu_mx(2, 0, 10),
        label((P ++ "_success")),
        mov_ri(0, 1),
        label((P ++ "_exit")),
        mov_rm(8, 4, 272)
    ),
    xa_asm(xa_aead_gcm_wipe_any(A16, P), add_ri(4, 1600), ret()).

%% Emit the AES-128-GCM leaf `rt_aead_aes128_gcm_hw` (10 rounds).
% local
xa_rt_aead_gcm128_onto(Acc) ->
    xa_rt_aead_gcm_onto(Acc, 10, "rt_aead_aes128_gcm_hw", ".Lgcm").

%% Emit the AES-256-GCM leaf `rt_aead_aes256_gcm_hw` (14 rounds).
% local
xa_rt_aead_gcm256_onto(Acc) ->
    xa_rt_aead_gcm_onto(Acc, 14, "rt_aead_aes256_gcm_hw", ".Lg256").

%% Emit the Poly1305 multiply head for `h + m + 2^128` (m = 16 bytes at `[base + disp]`): with `bmi2` via mulx,
%% else via mul. Leaves d0 = r8:r14 = h0*r0 + h1*s1 and r10:r9 = h0*r1 + h1*r0 (clobbers rax, rdx).
% local
xa_aead_poly_head(Acc, Base, Disp, Bmi2) ->
    A0 = xa_aead_adc_ri8(xa_aead_adcq_m(xa_aead_addq_m(Acc, 14, Base, Disp), 3, Base, (Disp + 8)), 5, 1),
    case al_truthy(Bmi2) of
        true ->
            A1 = xa_aead_mulx_m(xa_aead_mulx(xa_asm(A0, mov_rr(2, 14)), 8, 14, 11), 10, 9, 4, 920),
            A2 = xa_aead_mulx_m(xa_asm(A1, mov_rr(2, 3)), 3, 0, 4, 928),
            xa_asm(xa_aead_mulx(xa_asm(A2, add_rr(14, 0), adc_rr(8, 3)), 3, 0, 11), add_rr(9, 0), adc_rr(10, 3));
        false ->
            A1_1 = xa_asm(
                xa_aead_ldq(A0, 0, 4, 920),
                mul_r(14),
                mov_rr(9, 0),
                mov_rr(10, 2),
                mov_rr(0, 11),
                mul_r(14),
                mov_rr(14, 0),
                mov_rr(8, 2),
                mov_rr(0, 11),
                mul_r(3),
                add_rr(9, 0),
                adc_rr(10, 2)
            ),
            xa_asm(xa_aead_ldq(A1_1, 0, 4, 928), mul_r(3), add_rr(14, 0), adc_rr(8, 2))
    end.

%% Emit one Poly1305 block `h = (h + m + 2^128) * r mod 2^130 - 5` (partially reduced, h2 <= 4) for the 16 bytes at
%% `[base + disp]` (clobbers rax, rdx, r8..r10).
% local
xa_aead_poly_blk(Acc, Base, Disp, Bmi2) ->
    A0 = xa_aead_adc_ri8(
        xa_asm(
            xa_aead_imulq_m(xa_asm(xa_aead_poly_head(Acc, Base, Disp, Bmi2), mov_rr(3, 5)), 3, 4, 928),
            add_rr(9, 3),
            mov_rr(3, 8)
        ),
        10,
        0
    ),
    xa_aead_adc_ri8(
        xa_aead_adc_ri8(
            xa_asm(
                A0,
                imul_rr(5, 11),
                add_rr(3, 9),
                mov_ri(0, -4),
                adc_rr(10, 5),
                and_rr(0, 10),
                mov_rr(5, 10),
                shr_ri(10, 2),
                and_ri(5, 3),
                add_rr(0, 10),
                add_rr(14, 0)
            ),
            3,
            0
        ),
        5,
        0
    ).

%% Emit a padded Poly1305 pass over `rsi` bytes at `rcx` (16-byte blocks, then a zero-padded final block built at
%% `[rsp + 896]` through the up-counting index rdi < rsi, so every stack store has a provable 16-byte bound);
%% label prefix `p` (advances rcx, clobbers rsi, rdi, rax, rdx, r8..r10).
% local
xa_aead_poly_buf(Acc, P) ->
    A0 = xa_asm(Acc, label((P ++ "_16")), cmp_ri(6, 16), jcc("b", (P ++ "_rem"))),
    A1 = xa_asm(
        xa_aead_poly_blk(A0, 1, 0, nil),
        add_ri(1, 16),
        sub_ri(6, 16),
        jmp((P ++ "_16")),
        label((P ++ "_rem")),
        cmp_ri(6, 0),
        jcc("e", (P ++ "_done")),
        xor_rr(0, 0)
    ),
    A2 = xa_asm(
        xa_aead_stq(xa_aead_stq(A1, 4, 896, 0), 4, 904, 0),
        xor_rr(7, 7),
        label((P ++ "_cp")),
        movzx_rm8(0, 1, 0),
        mov_rr(8, 4),
        add_ri(8, 896),
        add_rr(8, 7),
        mov_mr8(8, 0, 0),
        add_ri(1, 1),
        add_ri(7, 1),
        cmp_rr(7, 6),
        jcc("b", (P ++ "_cp"))
    ),
    xa_asm(xa_aead_poly_blk(A2, 4, 896, nil), label((P ++ "_done"))).

%% Emit `ymm_b <<<= n` within 32-bit lanes: one AVX-512VL vprold when `v512`, else shifts through `tmp`.
% local
xa_aead_yrot(Acc, B, Tmp, N, V512) ->
    case al_truthy(V512) of
        true -> xa_aead_vprold(Acc, B, B, N);
        false -> xa_aead_vpor(xa_aead_vpslld(xa_aead_vpsrld(Acc, Tmp, B, (32 - N)), B, B, N), B, B, Tmp)
    end.

%% Emit `a += b; d ^= a; d <<<= (16 or 8)` for all 4 groups: vprold when `v512`, else the vpshufb byte-rotate mask
%% at `[rsp + moff]` (224 for 16, 256 for 8).
% local
xa_aead_cc8_ad(Acc, Moff, V512) ->
    A0 = xa_asm(
        Acc,
        vpaddd_yyy(0, 0, 1),
        vpaddd_yyy(4, 4, 5),
        vpaddd_yyy(8, 8, 9),
        vpaddd_yyy(12, 12, 13),
        vpxor_yyy(3, 3, 0),
        vpxor_yyy(7, 7, 4),
        vpxor_yyy(11, 11, 8),
        vpxor_yyy(15, 15, 12)
    ),
    N = case (Moff == 224) of
        true -> 16;
        false -> 8
    end,
    case al_truthy(V512) of
        true ->
            xa_aead_vprold(
                xa_aead_vprold(xa_aead_vprold(xa_aead_vprold(A0, 3, 3, N), 7, 7, N), 11, 11, N),
                15,
                15,
                N
            );
        false ->
            xa_aead_ypshufb_m(
                xa_aead_ypshufb_m(
                    xa_aead_ypshufb_m(xa_aead_ypshufb_m(A0, 3, 3, 4, Moff), 7, 7, 4, Moff),
                    11,
                    11,
                    4,
                    Moff
                ),
                15,
                15,
                4,
                Moff
            )
    end.

%% Emit `c += d; b ^= c; b <<<= n` for all 4 groups; without `v512`, ymm11/ymm15 are spilled and borrowed as
%% rotate temporaries.
% local
xa_aead_cc8_cb(Acc, N, V512) ->
    A0 = xa_asm(
        Acc,
        vpaddd_yyy(2, 2, 3),
        vpaddd_yyy(6, 6, 7),
        vpaddd_yyy(10, 10, 11),
        vpaddd_yyy(14, 14, 15),
        vpxor_yyy(1, 1, 2),
        vpxor_yyy(5, 5, 6),
        vpxor_yyy(9, 9, 10),
        vpxor_yyy(13, 13, 14)
    ),
    case al_truthy(V512) of
        true ->
            xa_aead_yrot(
                xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(A0, 1, 0, N, true), 5, 0, N, true), 9, 0, N, true),
                13,
                0,
                N,
                true
            );
        false ->
            A1 = xa_aead_yst(xa_aead_yst(A0, 4, 320, 11), 4, 352, 15),
            A2 = xa_aead_yrot(
                xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(A1, 1, 11, N, nil), 5, 15, N, nil), 9, 11, N, nil),
                13,
                15,
                N,
                nil
            ),
            xa_aead_yld(xa_aead_yld(A2, 11, 4, 320), 15, 4, 352)
    end.

%% Emit `vpshufd` lane rotations `ib`, `ic`, `id` of rows b, c, d in all 4 groups (diagonalize / undiagonalize).
% local
xa_aead_cc8_shuf(Acc, Ib, Ic, Id) ->
    A0 = xa_aead_vpshufd(
        xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(Acc, 1, 1, Ib), 5, 5, Ib), 9, 9, Ib),
        13,
        13,
        Ib
    ),
    A1 = xa_aead_vpshufd(
        xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(A0, 2, 2, Ic), 6, 6, Ic), 10, 10, Ic),
        14,
        14,
        Ic
    ),
    xa_aead_vpshufd(
        xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(A1, 3, 3, Id), 7, 7, Id), 11, 11, Id),
        15,
        15,
        Id
    ).

%% Emit one Poly1305 block at `[rcx + disp]` when `poly` is true (interleaved with the vector rounds; mulx with
%% `fast`).
% local
xa_aead_cc8_maybe_poly(Acc, Poly, Disp, Fast) ->
    case al_truthy(Poly) of
        true -> xa_aead_poly_blk(Acc, 1, Disp, Fast);
        false -> Acc
    end.

%% Emit one ChaCha20 double round on all 8 blocks; with `poly`, also hash 3 ciphertext blocks at `[rcx + 0..47]`.
%% `fast` selects the AVX-512VL rotates and the BMI2 multiplies.
% local
xa_aead_cc8_dround(Acc, Poly, Fast) ->
    A0 = xa_aead_cc8_maybe_poly(xa_aead_cc8_cb(xa_aead_cc8_ad(Acc, 224, Fast), 12, Fast), Poly, 0, Fast),
    A1 = xa_aead_cc8_maybe_poly(xa_aead_cc8_cb(xa_aead_cc8_ad(A0, 256, Fast), 7, Fast), Poly, 16, Fast),
    A2 = xa_aead_cc8_cb(xa_aead_cc8_ad(xa_aead_cc8_shuf(A1, 57, 78, 147), 224, Fast), 12, Fast),
    A3 = xa_aead_cc8_cb(xa_aead_cc8_ad(xa_aead_cc8_maybe_poly(A2, Poly, 32, Fast), 256, Fast), 7, Fast),
    xa_aead_cc8_shuf(A3, 147, 78, 57).

%% Emit the feed-forward and output of group `g` using the temporary `t`: XOR with `[rsi]` into `[rdi]` (`ks` nil)
%% or store the raw keystream to `[rsp + 384]` (`ks` true). Block 2g lands at offset 128g, block 2g + 1 at 128g + 64.
% local
xa_aead_cc8_out(Acc, G, T, Ks) ->
    A = (4 * G),
    B = (A + 1),
    C = (A + 2),
    D = (A + 3),
    Off = (128 * G),
    A0 = xa_aead_ypaddd_m(
        xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(Acc, A, A, 4, 0), B, B, 4, 32), C, C, 4, 64),
        D,
        D,
        4,
        (96 + (32 * G))
    ),
    A1 = xa_aead_vperm2i128(
        xa_aead_vperm2i128(
            xa_aead_vperm2i128(xa_aead_vperm2i128(A0, T, A, B, 32), A, A, B, 49),
            B,
            C,
            D,
            32
        ),
        C,
        C,
        D,
        49
    ),
    case al_truthy(Ks) of
        true ->
            xa_aead_yst(
                xa_aead_yst(xa_aead_yst(xa_aead_yst(A1, 4, (384 + Off), T), 4, (416 + Off), B), 4, (448 + Off), A),
                4,
                (480 + Off),
                C
            );
        false ->
            X0 = xa_aead_yst(xa_aead_ypxor_m(A1, T, T, 6, Off), 7, Off, T),
            X1 = xa_aead_yst(xa_aead_ypxor_m(X0, B, B, 6, (Off + 32)), 7, (Off + 32), B),
            X2 = xa_aead_yst(xa_aead_ypxor_m(X1, A, A, 6, (Off + 64)), 7, (Off + 64), A),
            xa_aead_yst(xa_aead_ypxor_m(X2, C, C, 6, (Off + 96)), 7, (Off + 96), C)
    end.

%% Emit `[rsp + off] += 8 blocks` for the 4 row-3 counter words at `[rsp + 96..223]` (clobbers ymm0).
% local
xa_aead_cc8_step_ctrs(Acc, Off) ->
    case (Off > 192) of
        true -> Acc;
        false ->
            xa_aead_cc8_step_ctrs(
                xa_aead_yst(xa_aead_ypaddd_m(xa_aead_yld(Acc, 0, 4, Off), 0, 0, 4, 288), 4, Off, 0),
                (Off + 32)
            )
    end.

%% Emit one 512-byte ChaCha20 batch with label prefix `p`: 10 double rounds (hashing the 32 ciphertext blocks at
%% `[rcx]` when `poly`, advancing rcx by 512), output per `ks`, and the 4 row-3 counters advanced by 8 blocks.
% local
xa_aead_cc8_batch(Acc, P, Poly, Ks, Fast) ->
    A4 = xa_aead_cc8_dround(
        xa_asm(xa_aead_stq(xa_asm(xa_aead_cc8_ld(Acc), mov_ri(0, 10)), 4, 960, 0), label((P ++ "_rnd"))),
        Poly,
        Fast
    ),
    A5 = xa_aead_stq(
        xa_asm(
            xa_aead_ldq(
                case al_truthy(Poly) of
                    true -> xa_asm(A4, add_ri(1, 48));
                    false -> A4
                end,
                0,
                4,
                960
            ),
            sub_ri(0, 1)
        ),
        4,
        960,
        0
    ),
    A6 = xa_asm(A5, jcc("ne", (P ++ "_rnd"))),
    xa_aead_cc8_fin(
        case al_truthy(Poly) of
            true -> xa_asm(xa_aead_poly_blk(xa_aead_poly_blk(A6, 1, 0, Fast), 1, 16, Fast), add_ri(1, 32));
            false -> A6
        end,
        Ks
    ).

%% Emit the batch state load (rows 0..2 shared, row 3 per group) into ymm0..15.
% local
xa_aead_cc8_ld(Acc) ->
    A0 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(Acc, 0, 4, 0), 1, 4, 32), 2, 4, 64), 3, 4, 96),
    A1 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(A0, 4, 4, 0), 5, 4, 32), 6, 4, 64), 7, 4, 128),
    A2 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(A1, 8, 4, 0), 9, 4, 32), 10, 4, 64), 11, 4, 160),
    xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(A2, 12, 4, 0), 13, 4, 32), 14, 4, 64), 15, 4, 192).

%% Emit the feed-forward and output of all 4 groups (per `ks`) and step the counters by 8 blocks.
% local
xa_aead_cc8_fin(Acc, Ks) ->
    A8 = xa_aead_cc8_out(
        xa_aead_cc8_out(xa_aead_cc8_out(xa_aead_yst(Acc, 4, 320, 15), 0, 15, Ks), 1, 15, Ks),
        2,
        15,
        Ks
    ),
    xa_aead_cc8_step_ctrs(xa_aead_cc8_out(xa_aead_yld(A8, 15, 4, 320), 3, 0, Ks), 96).

%% Emit the Poly1305 key setup from the OTK r || s at `[rsp + off]`: clamped r0 in r11, r1 and s1 at `[rsp + 920/928]`,
%% pad s at `[rsp + 936..951]`, and h = 0.
% local
xa_aead_cc8_poly_key(Acc, Off) ->
    A0 = xa_aead_ldq(Acc, 11, 4, Off),
    A1 = xa_aead_ldq(xa_asm(A0, mov_ri(8, 1152921487695413247), and_rr(11, 8)), 9, 4, (Off + 8)),
    A2 = xa_aead_stq(xa_asm(A1, mov_ri(8, 1152921487695413244), and_rr(9, 8)), 4, 920, 9),
    A3 = xa_aead_stq(xa_asm(A2, mov_rr(10, 9), shr_ri(10, 2), add_rr(10, 9)), 4, 928, 10),
    A4 = xa_aead_stq(
        xa_aead_ldq(xa_aead_stq(xa_aead_ldq(A3, 8, 4, (Off + 16)), 4, 936, 8), 8, 4, (Off + 24)),
        4,
        944,
        8
    ),
    xa_asm(A4, xor_rr(14, 14), xor_rr(3, 3), xor_rr(5, 5)).

%% Emit the leaf prologue: callee-saved pushes, frame, ChaCha20 rows, counters and masks; then in_len <= 448 branches to
%% `.Lcc_small`, in_len >= 512 to `.Lcc_vg` (block 0 stitched into batch 0; an open goes on to `.Lcc_mb`), and 449..511
%% falls through (`.Lcc_mb`).
% local
xa_aead_cc8_setup(Acc) ->
    A0 = xa_aead_stq(
        xa_asm(Acc, label("rt_aead_chacha20_avx2"), push(3), push(5), push(14), sub_ri(4, 2272)),
        4,
        912,
        7
    ),
    A1 = xa_aead_store_u32s(
        A0,
        0,
        0,
        [1634760805, 857760878, 2036477234, 1797285236, 1634760805, 857760878, 2036477234, 1797285236]
    ),
    A2 = xa_aead_ybcast_m(xa_aead_ldq(A1, 0, 7, 0), 0, 0, 0),
    A3 = xa_aead_yst(xa_aead_ybcast_m(xa_aead_yst(A2, 4, 32, 0), 0, 0, 16), 4, 64, 0),
    A4 = xa_asm(
        xa_aead_ldq(A3, 6, 7, 8),
        mov_ri(0, 1),
        mov_mr32(4, 896, 0),
        mov_rm32(0, 6, 0),
        mov_mr32(4, 900, 0),
        mov_rm32(0, 6, 4),
        mov_mr32(4, 904, 0),
        mov_rm32(0, 6, 8),
        mov_mr32(4, 908, 0)
    ),
    A5 = xa_aead_ypaddd_m(
        xa_aead_store_u32s(xa_aead_ybcast_m(A4, 0, 4, 896), 0, 320, [0, 0, 0, 0, 1, 0, 0, 0]),
        0,
        0,
        4,
        320
    ),
    A6 = xa_aead_store_u32s(xa_aead_yst(A5, 4, 96, 0), 0, 320, [2, 0, 0, 0, 2, 0, 0, 0]),
    A7 = xa_aead_yst(
        xa_aead_ypaddd_m(xa_aead_yst(xa_aead_ypaddd_m(A6, 0, 0, 4, 320), 4, 128, 0), 0, 0, 4, 320),
        4,
        160,
        0
    ),
    A8 = xa_aead_yst(xa_aead_ypaddd_m(A7, 0, 0, 4, 320), 4, 192, 0),
    A9 = xa_aead_store_u32s(
        A8,
        0,
        224,
        [16777986, 84150022, 151522058, 218894094, 16777986, 84150022, 151522058, 218894094]
    ),
    A10 = xa_aead_store_u32s(
        A9,
        0,
        256,
        [33619971, 100992007, 168364043, 235736079, 33619971, 100992007, 168364043, 235736079]
    ),
    xa_asm(
        xa_aead_ldq(xa_aead_store_u32s(A10, 0, 288, [8, 0, 0, 0, 8, 0, 0, 0]), 8, 7, 40),
        cmp_ri(8, 448),
        jcc("be", ".Lcc_small"),
        cmp_ri(8, 512),
        jcc("ae", ".Lcc_vg")
    ).

%% in_len <= 448: block 7's counter 8 -> 0, so one keystream batch gives blocks 1..7 at `[rsp + 384..831]` and block 0
%% (the OTK) at `[rsp + 832]`; then the AAD pass and the shared tail XOR (zero scalar block-0 call).
% local
xa_aead_cc8_small(Acc) ->
    A0 = xa_aead_cc8_batch(
        xa_asm(Acc, label(".Lcc_small"), mov_ri(0, 0), mov_mr32(4, 208, 0)),
        ".Lcc_bs",
        nil,
        true,
        nil
    ),
    xa_asm(
        xa_aead_ldq(xa_aead_cc8_aad(xa_aead_cc8_poly_key(A0, 832), ".Lcc_saad"), 0, 4, 952),
        cmp_ri(0, 0),
        jcc("e", ".Lcc_hrest"),
        jmp(".Lcc_tgo")
    ).

%% Emit the AAD pass (label prefix `p`) and the CTR state: rsi = in, rdi = out, rcx = ciphertext base (in for open,
%% out for seal), remaining length at `[rsp + 952]`, ciphertext base at `[rsp + 968]`.
% local
xa_aead_cc8_aad(Acc, P) ->
    xa_aead_cc8_io(xa_aead_poly_buf(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(Acc, 7, 4, 912), 1, 7, 16), 6, 7, 24), P)).

%% Emit the CTR state only (rsi, rdi, rcx, `[rsp + 952]`, `[rsp + 968]` as above).
% local
xa_aead_cc8_io(Acc) ->
    A2 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(Acc, 0, 4, 912), 6, 0, 32), 7, 0, 48), 8, 0, 40),
    A3 = xa_aead_ldq(xa_asm(xa_aead_stq(A2, 4, 952, 8), mov_rr(1, 7)), 8, 0, 64),
    xa_aead_stq(xa_asm(A3, test_rr(8, 8), cmovcc("ne", 1, 6)), 4, 968, 1).

%% Emit `rsi += 512; rdi += 512; [rsp + 952] -= 512`.
% local
xa_aead_cc8_advance(Acc) ->
    xa_aead_stq(
        xa_asm(xa_aead_ldq(xa_asm(Acc, add_ri(6, 512), add_ri(7, 512)), 0, 4, 952), sub_ri(0, 512)),
        4,
        952,
        0
    ).

%% Emit a batch loop with label prefix `p` (`fast` = AVX-512VL + BMI2), entered after the stitched first batch
%% (`.Lcc_vg`): each batch hashes the previous batch's ciphertext; exits to `.Lcc_tail` with fewer than 512 bytes left.
% local
xa_aead_cc8_bulk(Acc, P, Fast) ->
    A2 = xa_asm(
        xa_aead_ldq(xa_asm(Acc, label((P ++ "_loop"))), 0, 4, 952),
        cmp_ri(0, 512),
        jcc("b", ".Lcc_tail")
    ),
    xa_asm(
        xa_aead_cc8_advance(xa_aead_cc8_batch(A2, (P ++ "_b1"), true, nil, Fast)),
        jmp((P ++ "_loop"))
    ).

%% Emit the 1..511-byte tail (one keystream batch into `[rsp + 384]`, XOR 8 then 1 bytes at a time), the remaining
%% ciphertext hash from rcx to the end, and the length block.
% local
xa_aead_cc8_tail(Acc) ->
    A0 = xa_asm(
        xa_aead_ldq(xa_asm(Acc, label(".Lcc_tail")), 0, 4, 952),
        cmp_ri(0, 0),
        jcc("e", ".Lcc_hrest")
    ),
    A2 = xa_simd_ks_tail(
        xa_aead_cc8_batch(A0, ".Lcc_bt", nil, true, nil),
        ".Lcc_txor",
        952,
        384,
        ".Lcc_hrest"
    ),
    A3 = xa_aead_ldq(xa_aead_addq_m(xa_aead_ldq(xa_aead_ldq(A2, 0, 4, 912), 6, 0, 40), 6, 4, 968), 0, 4, 912),
    A4 = xa_aead_poly_buf(xa_asm(A3, sub_rr(6, 1)), ".Lcc_ct"),
    A5 = xa_aead_ldq(xa_aead_stq(xa_aead_ldq(xa_aead_ldq(A4, 0, 4, 912), 8, 0, 24), 4, 896, 8), 8, 0, 40),
    xa_aead_poly_blk(xa_aead_stq(A5, 4, 904, 8), 4, 896, nil).

%% Emit the final reduction, tag store (seal) or constant-time compare (open: a match decrypts at `.Lcc_dec` and comes
%% back with r8 = 1, a mismatch returns 0 with the output untouched), frame wipe, `vzeroall`, GPR clears, epilogue.
% local
xa_aead_cc8_final(Acc) ->
    A0 = xa_aead_adc_ri8(xa_asm(Acc, mov_rr(8, 14), add_ri(8, 5), mov_rr(9, 3)), 9, 0),
    A1 = xa_asm(xa_aead_adc_ri8(A0, 5, 0), shr_ri(5, 2), cmovcc("ne", 14, 8), cmovcc("ne", 3, 9)),
    A2 = xa_aead_adcq_m(xa_aead_addq_m(A1, 14, 4, 936), 3, 4, 944),
    A3 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(A2, 0, 4, 912), 2, 0, 56), 8, 0, 64),
    A4 = xa_asm(
        xa_aead_stq(xa_aead_stq(xa_asm(A3, test_rr(8, 8), jcc("ne", ".Lcc_chk")), 2, 0, 14), 2, 8, 3),
        mov_ri(8, 1),
        jmp(".Lcc_exit"),
        label(".Lcc_chk")
    ),
    A5 = xa_asm(
        xa_aead_xorq_m(xa_aead_xorq_m(A4, 14, 2, 0), 3, 2, 8),
        xor_rr(8, 8),
        or_rr(14, 3),
        jcc("e", ".Lcc_dec")
    ),
    A7 = xa_aead_wipe_frame(xa_asm(A5, label(".Lcc_exit"), vpxor_yyy(0, 0, 0)), 0, 31),
    xa_asm(
        xa_aead_vzeroall(A7),
        mov_rr(0, 8),
        xor_rr(11, 11),
        xor_rr(10, 10),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(2, 2),
        xor_rr(1, 1),
        xor_rr(6, 6),
        xor_rr(7, 7),
        add_ri(4, 2272),
        pop(14),
        pop(5),
        pop(3),
        ret()
    ).

%% Emit the fused ChaCha20-Poly1305 leaf `rt_aead_chacha20_avx2(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
% local
xa_rt_aead_chacha20_onto(Acc) ->
    A0 = xa_simd_cc8_mid(xa_aead_cc8_setup(Acc)),
    xa_simd_cc8_dec(xa_simd_cc8_vg(xa_aead_cc8_small(xa_aead_cc8_final(xa_aead_cc8_tail(xa_aead_cc8_bulk(xa_aead_cc8_bulk(A0, ".Lcz", true), ".Lcc", nil)))))).

%% Emit BMI2 `rorx dst, src, imm8` (64-bit rotate right without flags).
% local
xa_aead_rorx(Acc, Dst, Src, Imm) ->
    xa_aead_emit_bytes(
        Acc,
        [
            196,
            (((case (Dst >= 8) of
                true -> 0;
                false -> 128
            end + 64) + case (Src >= 8) of
                true -> 0;
                false -> 32
            end) + 3),
            251,
            240,
            xa_md_modrm(Dst, Src),
            Imm
        ]
    ).

%% Emit BMI1 `andn dst, a, b` (dst = ~a & b).
% local
xa_aead_andn(Acc, Dst, A, B) ->
    xa_aead_emit_bytes(
        Acc,
        [
            196,
            (((case (Dst >= 8) of
                true -> 0;
                false -> 128
            end + 64) + case (B >= 8) of
                true -> 0;
                false -> 32
            end) + 2),
            (128 + ((15 - A) * 8)),
            242,
            xa_md_modrm(Dst, B)
        ]
    ).

%% Emit VEX.128 `vpsrlq` (`ext` 2) or `vpsllq` (`ext` 6) `xmm_dst, xmm_src, imm8`.
% local
xa_aead_xshq(Acc, Ext, Dst, Src, Imm) ->
    xa_aead_vx(Acc, 0, 1, 1, Dst, 115, Ext, Src, Imm).

%% Emit VEX.128 `vpaddq xmm_dst, xmm_a, xmm_b`.
% local
xa_aead_xpaddq(Acc, Dst, A, B) ->
    xa_aead_vx(Acc, 0, 1, 1, A, 212, Dst, B, -1).

%% Emit `t ^= rotr(x, r)` on both 64-bit lanes of xmm `x` (temporary `u`).
% local
xa_aead_xrotr_acc(Acc, T, U, X, R) ->
    xa_aead_xvpxor(
        xa_aead_xvpxor(xa_aead_xshq(xa_aead_xshq(Acc, 2, U, X, R), 6, 12, X, (64 - R)), T, T, U),
        T,
        T,
        12
    ).

%% Emit `t = rotr(x, r1) ^ rotr(x, r2) ^ (x >> s)` on both lanes of xmm `x` (temporaries `u`, xmm12): s0 or s1.
% local
xa_aead_xsigma(Acc, T, U, X, R1, R2, S) ->
    xa_aead_xrotr_acc(xa_aead_xrotr_acc(xa_aead_xshq(Acc, 2, T, X, S), T, U, X, R1), T, U, X, R2).

%% Emit schedule step `s` (0..31) for words 2s + 16 and 2s + 17 into the ring register xmm(s mod 8), then store
%% W + K for them at [rsp + 128 + 16 s] (K from its frame copy at [rsp + 704]).
% local
xa_aead_sha512_xsched(Acc, S) ->
    J = al_mod(S, 8),
    X0 = J,
    X1 = al_mod((J + 1), 8),
    X4 = al_mod((J + 4), 8),
    X5 = al_mod((J + 5), 8),
    X7 = al_mod((J + 7), 8),
    A0 = xa_aead_vx(xa_aead_vx(Acc, 0, 1, 3, X1, 15, 8, X0, 8), 0, 1, 3, X5, 15, 9, X4, 8),
    A1 = xa_aead_xsigma(xa_aead_xsigma(A0, 10, 11, 8, 1, 8, 7), 8, 11, X7, 19, 61, 6),
    A2 = xa_aead_xpaddq(xa_aead_xpaddq(xa_aead_xpaddq(A1, X0, X0, 10), X0, X0, 9), X0, X0, 8),
    xa_aead_vxm(
        xa_aead_vxm(A2, 0, 1, 1, X0, 212, 9, 4, (832 + (16 * S)), -1),
        0,
        2,
        1,
        0,
        127,
        9,
        4,
        (128 + (16 * S)),
        -1
    ).

%% Emit the 16 big-endian message words of the block at rsi into xmm0..xmm7 and W + K into [rsp + 0..127].
% local
xa_aead_sha512_xload(Acc, I) ->
    case (I > 7) of
        true -> Acc;
        false ->
            A0 = xa_aead_vxm(xa_aead_vxm(Acc, 0, 2, 1, 0, 111, I, 6, (16 * I), -1), 0, 1, 2, I, 0, I, 4, 640, -1),
            A1 = xa_aead_vxm(
                xa_aead_vxm(A0, 0, 1, 1, I, 212, 9, 4, (704 + (16 * I)), -1),
                0,
                2,
                1,
                0,
                127,
                9,
                4,
                (16 * I),
                -1
            ),
            xa_aead_sha512_xload(A1, (I + 1))
    end.

%% Emit round `t` on state registers `sv` = (a b c d e f g h); `bc` holds b ^ c and receives a ^ b for the next round
%% in `ab` (the two alternate), temporaries r10, r11.
% local
xa_aead_sha512_round(Acc, T, Sv, Bc, Ab) ->
    A = al_nth(0, Sv),
    B = al_nth(1, Sv),
    C = al_nth(2, Sv),
    D = al_nth(3, Sv),
    E = al_nth(4, Sv),
    F = al_nth(5, Sv),
    G = al_nth(6, Sv),
    H = al_nth(7, Sv),
    A0 = xa_aead_addq_m(xa_aead_rorx(xa_aead_rorx(Acc, 10, E, 14), 11, E, 18), H, 4, (8 * T)),
    A1 = xa_aead_andn(xa_asm(xa_aead_rorx(xa_asm(A0, xor_rr(10, 11)), 11, E, 41), xor_rr(10, 11)), 11, E, G),
    A2 = xa_asm(
        A1,
        add_rr(10, 11),
        mov_rr(11, E),
        and_rr(11, F),
        add_rr(10, 11),
        add_rr(H, 10),
        add_rr(D, H)
    ),
    A3 = xa_asm(
        xa_aead_rorx(
            xa_asm(xa_aead_rorx(xa_aead_rorx(A2, 10, A, 28), 11, A, 34), xor_rr(10, 11)),
            11,
            A,
            39
        ),
        xor_rr(10, 11)
    ),
    xa_asm(
        A3,
        add_rr(H, 10),
        mov_rr(Ab, A),
        xor_rr(Ab, B),
        and_rr(Bc, Ab),
        xor_rr(Bc, B),
        add_rr(H, Bc)
    ).

%% Move items alternately from the forward lists `r` (2 at a time) and `v` (1 at a time) onto the reverse
%% accumulator until both are empty.
% local
xa_aead_interleave(Acc, R, V) ->
    case ((R =:= nil orelse R =:= []) andalso (V =:= nil orelse V =:= [])) of
        true -> Acc;
        false ->
            Pr = xa_aead_push_n(Acc, R, 2),
            Pv = xa_aead_push_n(al_car(Pr), V, 1),
            xa_aead_interleave(al_car(Pv), al_cdr(Pr), al_cdr(Pv))
    end.

%% State register names after one round: (h a b c d e f g).
xa_aead_sha512_rot(Sv) ->
    [
        al_nth(7, Sv),
        al_nth(0, Sv),
        al_nth(1, Sv),
        al_nth(2, Sv),
        al_nth(3, Sv),
        al_nth(4, Sv),
        al_nth(5, Sv),
        al_nth(6, Sv)
    ].

%% Emit rounds t..79 two at a time; while t < 64 each pair is interleaved with schedule step t / 2.
% local
xa_aead_sha512_rounds(Acc, T, Sv, Bc, Ab) ->
    case (T > 79) of
        true -> Acc;
        false ->
            R = lists:reverse(xa_aead_sha512_round(
    xa_aead_sha512_round(nil, T, Sv, Bc, Ab),
    (T + 1),
    xa_aead_sha512_rot(Sv),
    Ab,
    Bc
)),
            V = case (T < 64) of
                true -> lists:reverse(xa_aead_sha512_xsched(nil, al_div(T, 2)));
                false -> nil
            end,
            xa_aead_sha512_rounds(
                xa_aead_interleave(Acc, R, V),
                (T + 2),
                xa_aead_sha512_rot(xa_aead_sha512_rot(Sv)),
                Bc,
                Ab
            )
    end.

%% Emit `[r14 + 8 i] += reg` for the state registers `regs` from word i (r14 = st).
% local
xa_aead_sha512_addback(Acc, Regs, I) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xa_aead_sha512_addback(xa_aead_gm(Acc, [1], al_car(Regs), 14, (8 * I), nil), al_cdr(Regs), (I + 1))
    end.

%% Emit `reg = [r14 + 8 i]` for the state registers `regs` from word i.
% local
xa_aead_sha512_loadst(Acc, Regs, I) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xa_aead_sha512_loadst(xa_aead_ldq(Acc, al_car(Regs), 14, (8 * I)), al_cdr(Regs), (I + 1))
    end.

%% Copy the 640-byte K table at rcx into [rsp + 704..1343] (16 bytes at a time through xmm8), so the interleaved
%% schedule addresses it from rsp while every other GPR holds round state.
% local
xa_aead_sha512_kcopy(Acc, I) ->
    case (I > 39) of
        true -> Acc;
        false ->
            xa_aead_sha512_kcopy(
                xa_asm(Acc, movdqu_xm(8, 1, (16 * I)), movdqu_mx(4, (704 + (16 * I)), 8)),
                (I + 1)
            )
    end.

%% Zero the 1344-byte SHA-512 frame (W + K, mask, saved pointers and K copy; xmm1 = 0) and then xmm0..xmm15.
% local
xa_aead_sha512_wipe(Acc) ->
    xa_aead_zero_xmms(xa_aead_wipe16(Acc, 0, 84), 0).

%% Emit `rt_sha512_blocks_hw` (state a..h in rax, rbx, rcx, rdx, rsi, rdi, r8, r9; after 80 rounds the names have
%% rotated back to the start, since 80 is a multiple of 8). The frame and every xmm register are zeroed before return.
% local
xa_rt_sha512_blocks_onto(Acc) ->
    Sv = [0, 3, 1, 2, 6, 7, 8, 9],
    A0 = xa_aead_sha512_kcopy(
        xa_asm(Acc, label("rt_sha512_blocks_hw"), push(3), push(5), push(14), sub_ri(4, 1344)),
        0
    ),
    A1 = xa_aead_stq(xa_aead_stq(xa_aead_stq(xa_aead_stq(A0, 4, 656, 7), 4, 664, 6), 4, 672, 2), 4, 680, 1),
    A2 = xa_aead_store_u32s(A1, 0, 640, [67438087, 66051, 202182159, 134810123]),
    A3 = xa_asm(A2, label(".Lsha512_blk"), mov_rm(6, 4, 664)),
    A4 = xa_aead_sha512_loadst(xa_asm(xa_aead_sha512_xload(A3, 0), mov_rm(14, 4, 656)), Sv, 0),
    A5 = xa_aead_sha512_rounds(xa_asm(A4, mov_rr(5, 3), xor_rr(5, 1)), 0, Sv, 5, 14),
    A6 = xa_aead_sha512_addback(xa_asm(A5, mov_rm(14, 4, 656)), Sv, 0),
    xa_asm(
        A6,
        mov_rm(0, 4, 664),
        add_ri(0, 128),
        mov_mr(4, 664, 0),
        mov_rm(0, 4, 672),
        sub_ri(0, 1),
        mov_mr(4, 672, 0),
        jcc("ne", ".Lsha512_blk"),
        pxor_xx(1, 1),
        fun xa_aead_sha512_wipe/1,
        xor_rr(10, 10),
        xor_rr(11, 11),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(7, 7),
        xor_rr(6, 6),
        xor_rr(2, 2),
        xor_rr(1, 1),
        mov_ri(0, 1),
        add_ri(4, 1344),
        pop(14),
        pop(5),
        pop(3),
        ret()
    ).

%% Emit `rt_sha512_hw_probe(rdi) -> rax`: 3 when AVX is usable, CPUID.7.0:EBX has BMI1 (bit 3) and BMI2 (bit 8) and
%% the environment has no `ALIEN_NO_HW_SHA=1`, else 1 (portable).
% local
xa_rt_sha512_probe_onto(Acc) ->
    xa_asm(
        Acc,
        label("rt_sha512_hw_probe"),
        xor_rr(11, 11),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", ".Lshap_cpuid"),
        sub_ri(4, 24),
        mov_ri(0, 1162431553),
        mov_mr32(4, 0, 0),
        mov_ri(0, 1330536270),
        mov_mr32(4, 4, 0),
        mov_ri(0, 1599555679),
        mov_mr32(4, 8, 0),
        mov_ri(0, 1027688531),
        mov_mr32(4, 12, 0),
        label(".Lshap_env_lp"),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", ".Lshap_env_none"),
        add_ri(8, 8),
        mov_rr(10, 4),
        mov_ri(11, 16),
        label(".Lshap_env_cmp"),
        cmp_ri(11, 0),
        jcc("e", ".Lshap_env_hit"),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", ".Lshap_env_lp"),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp(".Lshap_env_cmp"),
        label(".Lshap_env_hit"),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 49),
        jcc("ne", ".Lshap_env_chk2"),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("ne", ".Lshap_env_lp"),
        add_ri(4, 24),
        mov_ri(0, 1),
        ret(),
        label(".Lshap_env_chk2"),
        cmp_ri(0, 50),
        jcc("ne", ".Lshap_env_lp"),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("ne", ".Lshap_env_lp"),
        mov_ri(11, 1),
        jmp(".Lshap_env_done"),
        label(".Lshap_env_none"),
        xor_rr(11, 11),
        label(".Lshap_env_done"),
        add_ri(4, 24),
        label(".Lshap_cpuid"),
        push(3),
        mov_ri(8, 1),
        mov_ri(0, 1),
        xor_rr(1, 1),
        cpuid(),
        and_ri(1, 402653184),
        cmp_ri(1, 402653184),
        jcc("ne", ".Lshap_done"),
        xor_rr(1, 1),
        xgetbv(),
        mov_rr(10, 0),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", ".Lshap_done"),
        xor_rr(0, 0),
        xor_rr(1, 1),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", ".Lshap_done"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        mov_rr(9, 3),
        and_ri(3, 264),
        cmp_ri(3, 264),
        jcc("ne", ".Lshap_done"),
        mov_ri(8, 3),
        test_rr(11, 11),
        jcc("ne", ".Lshap_done"),
        and_ri(10, 230),
        cmp_ri(10, 230),
        jcc("ne", ".Lshap_done"),
        mov_ri(0, 3221291040),
        and_rr(9, 0),
        cmp_rr(9, 0),
        jcc("ne", ".Lshap_done"),
        mov_ri(8, 7),
        label(".Lshap_done"),
        pop(3),
        mov_rr(0, 8),
        ret()
    ).

%% Emit a VEX.256.66 register-form instruction `opc` in map mm (1 = 0F, 2 = 0F38, 3 = 0F3A): dst <- src1 op src2.
% local
xa_pq_v3(Acc, Mm, Opc, Dst, Src1, Src2, Imm) ->
    xa_aead_vx(Acc, 1, 1, Mm, Src1, Opc, Dst, Src2, Imm).

%% Emit a VEX.256.66.0F shift-by-immediate (opc 0x72 dword / 0x73 qword, ModRM.reg = ext) of src into dst.
% local
xa_pq_vsh(Acc, Opc, Ext, Dst, Src, Imm) ->
    xa_aead_vx(Acc, 1, 1, 1, Dst, Opc, Ext, Src, Imm).

%% Broadcast the 32-bit constant k into every dword of ymm y through eax (`vmovd` + `vpbroadcastd`).
% local
xa_pq_bcast(Acc, Y, K) ->
    xa_aead_vx(
        xa_aead_vx(xa_asm(Acc, mov_ri(0, K)), 0, 1, 1, 0, 110, Y, 0, -1),
        1,
        1,
        2,
        0,
        88,
        Y,
        Y,
        -1
    ).

%% Keccak rho rotation offset of lane i = x + 5y.
xa_pq_kk_rho(I) ->
    al_nth(I, [0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14]).

%% Theta column parities C[x] into ymm x (x..4) from the state at base register s.
% local
xa_pq_kk_cols(Acc, S, X) ->
    case (X > 4) of
        true -> Acc;
        false ->
            xa_pq_kk_cols(
                xa_aead_ypxor_m(
                    xa_aead_ypxor_m(
                        xa_aead_ypxor_m(
                            xa_aead_ypxor_m(xa_aead_yld(Acc, X, S, (32 * X)), X, X, S, (32 * (X + 5))),
                            X,
                            X,
                            S,
                            (32 * (X + 10))
                        ),
                        X,
                        X,
                        S,
                        (32 * (X + 15))
                    ),
                    X,
                    X,
                    S,
                    (32 * (X + 20))
                ),
                S,
                (X + 1)
            )
    end.

%% Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into ymm(5 + x) for x..4 (ymm10, ymm11 scratch).
% local
xa_pq_kk_ds(Acc, X) ->
    case (X > 4) of
        true -> Acc;
        false ->
            C1 = al_mod((X + 1), 5),
            C4 = al_mod((X + 4), 5),
            xa_pq_kk_ds(
                xa_pq_v3(
                    xa_pq_v3(
                        xa_pq_v3(xa_pq_vsh(Acc, 115, 2, 10, C1, 63), 1, 212, 11, C1, C1, -1),
                        1,
                        235,
                        10,
                        10,
                        11,
                        -1
                    ),
                    1,
                    239,
                    (5 + X),
                    10,
                    C4,
                    -1
                ),
                (X + 1)
            )
    end.

%% B[xo] into ymm xo for output row yo: source lane i = x + 5 xo with x = (3 yo + xo) mod 5 (the pi inverse),
%% theta-applied from memory and rotated by rho[i] (ymm10 scratch).
% local
xa_pq_kk_bload(Acc, S, Yo, Xo) ->
    Xs = al_mod(((3 * Yo) + Xo), 5),
    I = (Xs + (5 * Xo)),
    R = xa_pq_kk_rho(I),
    A1 = xa_aead_ypxor_m(Acc, Xo, (5 + Xs), S, (32 * I)),
    case (R == 0) of
        true -> A1;
        false ->
            xa_pq_v3(
                xa_pq_vsh(xa_pq_vsh(A1, 115, 6, 10, Xo, R), 115, 2, Xo, Xo, (64 - R)),
                1,
                235,
                Xo,
                Xo,
                10,
                -1
            )
    end.

%% Load B[xo..4] of output row yo.
% local
xa_pq_kk_bloads(Acc, S, Yo, Xo) ->
    case (Xo > 4) of
        true -> Acc;
        false -> xa_pq_kk_bloads(xa_pq_kk_bload(Acc, S, Yo, Xo), S, Yo, (Xo + 1))
    end.

%% Chi outputs B[x] ^ (~B[x + 1] & B[x + 2]) of row yo for x = xo..4 to base register d, iota (ymm12) on lane 0.
% local
xa_pq_kk_chi(Acc, D, Yo, Xo) ->
    case (Xo > 4) of
        true -> Acc;
        false ->
            A1 = xa_pq_v3(
                xa_pq_v3(Acc, 1, 223, 10, al_mod((Xo + 1), 5), al_mod((Xo + 2), 5), -1),
                1,
                239,
                10,
                10,
                Xo,
                -1
            ),
            A2 = case ((Yo == 0) andalso (Xo == 0)) of
                true -> xa_pq_v3(A1, 1, 239, 10, 10, 12, -1);
                false -> A1
            end,
            xa_pq_kk_chi(xa_aead_yst(A2, D, (32 * (Xo + (5 * Yo))), 10), D, Yo, (Xo + 1))
    end.

%% Rho, pi, chi and iota for output rows yo..4.
% local
xa_pq_kk_rows(Acc, S, D, Yo) ->
    case (Yo > 4) of
        true -> Acc;
        false -> xa_pq_kk_rows(xa_pq_kk_chi(xa_pq_kk_bloads(Acc, S, Yo, 0), D, Yo, 0), S, D, (Yo + 1))
    end.

%% One Keccak-f[1600] round on all four states, from base register s to base register d; rsi advances one constant.
% local
xa_pq_kk_round(Acc, S, D) ->
    A1 = xa_pq_kk_ds(xa_pq_kk_cols(Acc, S, 0), 0),
    xa_pq_kk_rows(xa_asm(xa_aead_vxm(A1, 1, 1, 2, 0, 89, 12, 6, 0, -1), add_ri(6, 8)), S, D, 0).

%% Emit `rt_keccak4x_hw`: 12 iterations of two rounds (rdi -> frame -> rdi), then wipe the frame and every ymm.
% local
xa_rt_keccak4x_onto(Acc) ->
    A0 = xa_asm(Acc, label("rt_keccak4x_hw"), sub_ri(4, 800), mov_ri(1, 12), label(".Lk4_loop")),
    A1 = xa_pq_kk_round(xa_pq_kk_round(A0, 7, 4), 4, 7),
    A2 = xa_asm(A1, sub_ri(1, 1), jcc("ne", ".Lk4_loop")),
    A3 = xa_aead_wipe_frame(xa_pq_v3(A2, 1, 239, 0, 0, 0, -1), 0, 25),
    xa_asm(xa_aead_vzeroall(A3), add_ri(4, 800), mov_ri(0, 1), ret()).

%% Scalar Keccak register of lane column x: B / C lanes in rax, rbx, rcx, rdx, rbp; D lanes in r8..r12.
% local
xa_pq_sk_b(X) ->
    al_nth(X, [0, 3, 1, 2, 5]).

%% Theta column parities C[x..4] into the B registers from the state at base register s.
% local
xa_pq_sk_cols(Acc, S, X) ->
    case (X > 4) of
        true -> Acc;
        false ->
            C = xa_pq_sk_b(X),
            xa_pq_sk_cols(
                xa_aead_xorq_m(
                    xa_aead_xorq_m(
                        xa_aead_xorq_m(
                            xa_aead_xorq_m(xa_aead_ldq(Acc, C, S, (8 * X)), C, S, (8 * (X + 5))),
                            C,
                            S,
                            (8 * (X + 10))
                        ),
                        C,
                        S,
                        (8 * (X + 15))
                    ),
                    C,
                    S,
                    (8 * (X + 20))
                ),
                S,
                (X + 1)
            )
    end.

%% Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into r(8 + x) for x..4.
% local
xa_pq_sk_ds(Acc, X) ->
    case (X > 4) of
        true -> Acc;
        false ->
            D = (8 + X),
            xa_pq_sk_ds(
                xa_asm(
                    Acc,
                    mov_rr(D, xa_pq_sk_b(al_mod((X + 1), 5))),
                    ror_ri64(D, 63),
                    xor_rr(D, xa_pq_sk_b(al_mod((X + 4), 5)))
                ),
                (X + 1)
            )
    end.

%% B[xo..4] of output row yo into the B registers: the pi-inverse source lane, theta-applied and rho-rotated.
% local
xa_pq_sk_bloads(Acc, S, Yo, Xo) ->
    case (Xo > 4) of
        true -> Acc;
        false ->
            Xs = al_mod(((3 * Yo) + Xo), 5),
            I = (Xs + (5 * Xo)),
            R = xa_pq_kk_rho(I),
            B = xa_pq_sk_b(Xo),
            A1 = xa_asm(xa_aead_ldq(Acc, B, S, (8 * I)), xor_rr(B, (8 + Xs))),
            xa_pq_sk_bloads(
                case (R == 0) of
                    true -> A1;
                    false -> xa_asm(A1, ror_ri64(B, (64 - R)))
                end,
                S,
                Yo,
                (Xo + 1)
            )
    end.

%% Chi outputs of row yo for x = xo..4 to base register d through r13, iota from [rsi] on lane 0.
% local
xa_pq_sk_chi(Acc, D, Yo, Xo) ->
    case (Xo > 4) of
        true -> Acc;
        false ->
            A1 = xa_asm(
                Acc,
                mov_rr(13, xa_pq_sk_b(al_mod((Xo + 1), 5))),
                not_r(13),
                and_rr(13, xa_pq_sk_b(al_mod((Xo + 2), 5))),
                xor_rr(13, xa_pq_sk_b(Xo))
            ),
            A2 = case ((Yo == 0) andalso (Xo == 0)) of
                true -> xa_aead_xorq_m(A1, 13, 6, 0);
                false -> A1
            end,
            xa_pq_sk_chi(xa_aead_stq(A2, D, (8 * (Xo + (5 * Yo))), 13), D, Yo, (Xo + 1))
    end.

%% Rho, pi, chi and iota for output rows yo..4.
% local
xa_pq_sk_rows(Acc, S, D, Yo) ->
    case (Yo > 4) of
        true -> Acc;
        false -> xa_pq_sk_rows(xa_pq_sk_chi(xa_pq_sk_bloads(Acc, S, Yo, 0), D, Yo, 0), S, D, (Yo + 1))
    end.

%% One scalar Keccak-f[1600] round from base register s to base register d; rsi advances one constant.
% local
xa_pq_sk_round(Acc, S, D) ->
    xa_asm(xa_pq_sk_rows(xa_pq_sk_ds(xa_pq_sk_cols(Acc, S, 0), 0), S, D, 0), add_ri(6, 8)).

%% Store rax (zero) over the 25 frame lanes i..24.
% local
xa_pq_sk_wipe(Acc, I) ->
    case (I > 24) of
        true -> Acc;
        false -> xa_pq_sk_wipe(xa_aead_stq(Acc, 4, (8 * I), 0), (I + 1))
    end.

%% Emit `rt_keccak1x_hw(rdi = 25-lane state, rsi = iota table) -> rax = 1`: scalar Keccak-f[1600] in 12 iterations of
%% two rounds (rdi -> 200-byte frame -> rdi); the frame and every scratch register are cleared before return.
% local
xa_rt_keccak1x_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_keccak1x_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 200),
        mov_ri(15, 12),
        label(".Lk1_loop")
    ),
    A1 = xa_pq_sk_round(xa_pq_sk_round(A0, 7, 4), 4, 7),
    A2 = xa_pq_sk_wipe(xa_asm(A1, sub_ri(15, 1), jcc("ne", ".Lk1_loop"), xor_rr(0, 0)), 0),
    xa_asm(
        A2,
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        add_ri(4, 200),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        mov_ri(0, 1),
        ret()
    ).

%% ML-DSA Montgomery reduction of the 64-bit products in ymm r: low dword of r = (x - t q) >> 32 (scratch t).
% local
xa_pq_dmont(Acc, R, T) ->
    xa_pq_vsh(
        xa_pq_v3(xa_pq_v3(xa_pq_v3(Acc, 2, 40, T, R, 14, -1), 2, 40, T, T, 15, -1), 1, 251, R, R, T, -1),
        115,
        2,
        R,
        R,
        32
    ).

%% ML-DSA reduce32 of the dwords of ymm r: r - ((r + 2^22) >> 23) q (scratch t).
% local
xa_pq_dred(Acc, R, T) ->
    xa_pq_v3(
        xa_pq_v3(xa_pq_vsh(xa_pq_v3(Acc, 1, 254, T, R, 13, -1), 114, 4, T, T, 23), 2, 64, T, T, 15, -1),
        1,
        250,
        R,
        R,
        T,
        -1
    ).

%% ML-KEM Montgomery reduction of the dword products in ymm r: (x - sext16(x q^-1) q) >> 16 (scratch t).
% local
xa_pq_kmont(Acc, R, T) ->
    xa_pq_vsh(
        xa_pq_v3(
            xa_pq_v3(
                xa_pq_vsh(xa_pq_vsh(xa_pq_v3(Acc, 2, 64, T, R, 14, -1), 114, 6, T, T, 16), 114, 4, T, T, 16),
                2,
                64,
                T,
                T,
                15,
                -1
            ),
            1,
            250,
            R,
            R,
            T,
            -1
        ),
        114,
        4,
        R,
        R,
        16
    ).

%% ML-KEM Barrett reduction of the dwords of ymm r: r - ((20159 r + 2^25) >> 26) q (scratch t).
% local
xa_pq_kbarrett(Acc, R, T) ->
    xa_pq_v3(
        xa_pq_v3(
            xa_pq_vsh(xa_pq_v3(xa_pq_v3(Acc, 2, 64, T, R, 12, -1), 1, 254, T, T, 13, -1), 114, 4, T, T, 26),
            2,
            64,
            T,
            T,
            15,
            -1
        ),
        1,
        250,
        R,
        R,
        T,
        -1
    ).

%% Sign-extend the low dword of every qword of ymm r (scratch t).
% local
xa_pq_fix(Acc, R, T) ->
    xa_pq_v3(
        xa_aead_vx(xa_pq_vsh(Acc, 114, 4, T, R, 31), 1, 1, 1, 0, 112, T, T, 160),
        3,
        2,
        R,
        R,
        T,
        170
    ).

%% One vector butterfly on A = ymm0, B = ymm1 into top ymm3 and bottom ymm4 (ymm2, ymm5 scratch, twiddles ymm11):
%% bf 0 = ML-DSA forward, 1 = ML-DSA inverse, 2 = ML-KEM forward, 3 = ML-KEM inverse, 4 = ML-KEM inverse with
%% Barrett on the sum.
% local
xa_pq_bf(Acc, Bf) ->
    case (Bf == 0) of
        true -> xa_pq_dred(
            xa_pq_dred(
                xa_pq_v3(
                    xa_pq_v3(xa_pq_dmont(xa_pq_v3(Acc, 2, 40, 1, 11, 1, -1), 1, 2), 1, 254, 3, 0, 1, -1),
                    1,
                    250,
                    4,
                    0,
                    1,
                    -1
                ),
                3,
                2
            ),
            4,
            5
        );
        false -> case (Bf == 1) of
            true -> xa_pq_dmont(
                xa_pq_v3(
                    xa_pq_v3(xa_pq_dred(xa_pq_v3(Acc, 1, 254, 3, 0, 1, -1), 3, 2), 1, 250, 4, 0, 1, -1),
                    2,
                    40,
                    4,
                    11,
                    4,
                    -1
                ),
                4,
                5
            );
            false -> case (Bf == 2) of
                true -> xa_pq_v3(
                    xa_pq_v3(xa_pq_kmont(xa_pq_v3(Acc, 2, 64, 1, 11, 1, -1), 1, 2), 1, 254, 3, 0, 1, -1),
                    1,
                    250,
                    4,
                    0,
                    1,
                    -1
                );
                false -> A1 = xa_pq_v3(Acc, 1, 254, 3, 0, 1, -1),
                xa_pq_kmont(
                    xa_pq_v3(
                        xa_pq_v3(
                            case (Bf == 4) of
                                true -> xa_pq_kbarrett(A1, 3, 2);
                                false -> A1
                            end,
                            1,
                            250,
                            4,
                            1,
                            0,
                            -1
                        ),
                        2,
                        64,
                        4,
                        11,
                        4,
                        -1
                    ),
                    4,
                    5
                )
            end
        end
    end.

%% Advance the twiddle pointer r9 by dz bytes (+4 forward, -4 inverse).
% local
xa_pq_zstep(Acc, Dz) ->
    case (Dz < 0) of
        true -> xa_asm(Acc, sub_ri(9, (0 - Dz)));
        false -> xa_asm(Acc, add_ri(9, Dz))
    end.

%% One layer with step s >= 4 coefficients: 128 / s blocks, each broadcasting its twiddle from [r9] (negated from
%% ymm10 = 0 when neg) and running s / 4 memory butterflies bf at distance 8 s bytes.
% local
xa_pq_ntt_layer(Acc, Lbl, S, Dz, Neg, Bf) ->
    A0 = xa_asm(Acc, mov_rr(8, 7), mov_ri(10, al_div(128, S)), label((Lbl ++ "b"))),
    A1 = xa_aead_vxm(A0, 1, 1, 2, 0, 88, 11, 9, 0, -1),
    A2 = xa_pq_zstep(
        case al_truthy(Neg) of
            true -> xa_pq_v3(A1, 1, 250, 11, 10, 11, -1);
            false -> A1
        end,
        Dz
    ),
    A3 = xa_asm(A2, mov_rr(0, 8), mov_ri(11, al_div(S, 4)), label((Lbl ++ "i"))),
    A4 = xa_pq_bf(xa_aead_yld(xa_aead_yld(A3, 0, 0, 0), 1, 0, (8 * S)), Bf),
    A5 = xa_aead_yst(xa_aead_yst(A4, 0, 0, 3), 0, (8 * S), 4),
    xa_asm(
        A5,
        add_ri(0, 32),
        sub_ri(11, 1),
        jcc("ne", (Lbl ++ "i")),
        add_ri(8, (16 * S)),
        sub_ri(10, 1),
        jcc("ne", (Lbl ++ "b"))
    ).

%% Regroup X = ymm5, Y = ymm6 into butterfly inputs ymm0 / ymm1 (kind 2: step 2 halves, kind 1: step 1 qwords).
% local
xa_pq_split(Acc, Kind) ->
    case (Kind == 2) of
        true -> xa_aead_vperm2i128(xa_aead_vperm2i128(Acc, 0, 5, 6, 32), 1, 5, 6, 49);
        false -> xa_pq_v3(xa_pq_v3(Acc, 1, 108, 0, 5, 6, -1), 1, 109, 1, 5, 6, -1)
    end.

%% Inverse of xa-pq-split from the butterfly outputs ymm3 / ymm4 back into X = ymm5, Y = ymm6.
% local
xa_pq_join(Acc, Kind) ->
    case (Kind == 2) of
        true -> xa_aead_vperm2i128(xa_aead_vperm2i128(Acc, 5, 3, 4, 32), 6, 3, 4, 49);
        false -> xa_pq_v3(xa_pq_v3(Acc, 1, 108, 5, 3, 4, -1), 1, 109, 6, 3, 4, -1)
    end.

%% One small-step layer (kind 2 = step 2, kind 1 = step 1) over 32 vector pairs with per-lane twiddles read
%% (vpmovsxdq) from the small-step table at rcx + aoff.
% local
xa_pq_ntt_small(Acc, Lbl, Kind, Aoff, Bf) ->
    A0 = xa_asm(Acc, mov_rr(0, 7), mov_rr(8, 1), add_ri(8, Aoff), mov_ri(10, 32), label(Lbl)),
    A1 = xa_pq_split(xa_aead_yld(xa_aead_yld(A0, 5, 0, 0), 6, 0, 32), Kind),
    A2 = xa_pq_join(xa_pq_bf(xa_aead_vxm(A1, 1, 1, 2, 0, 37, 11, 8, 0, -1), Bf), Kind),
    A3 = xa_aead_yst(xa_aead_yst(A2, 0, 0, 5), 0, 32, 6),
    xa_asm(A3, add_ri(0, 64), add_ri(8, 16), sub_ri(10, 1), jcc("ne", Lbl)).

%% Final pass over all 64 vectors: fin 0 = sign-extend only (ML-DSA forward), 1 = Montgomery scale by ymm11 (ML-DSA
%% inverse), 2 = Barrett (ML-KEM forward), each followed by the sign extension.
% local
xa_pq_ntt_final(Acc, Lbl, Fin) ->
    A0 = xa_aead_yld(xa_asm(Acc, mov_rr(0, 7), mov_ri(10, 64), label(Lbl)), 0, 0, 0),
    A1 = case (Fin == 0) of
        true -> A0;
        false -> case (Fin == 2) of
            true -> xa_pq_kbarrett(A0, 0, 2);
            false -> xa_pq_dmont(xa_pq_v3(A0, 2, 40, 0, 0, 11, -1), 0, 2)
        end
    end,
    A2 = xa_aead_yst(xa_pq_fix(A1, 0, 2), 0, 0, 0),
    xa_asm(A2, add_ri(0, 32), sub_ri(10, 1), jcc("ne", Lbl)).

%% ML-KEM inverse layer 128 fused with the scale: a' = mont(1441 (a + b)), b' = mont(1397 (b - a)), sign-extended.
% local
xa_pq_ntt_kem_last(Acc, Lbl) ->
    A0 = xa_asm(xa_pq_bcast(xa_pq_bcast(Acc, 11, 1441), 10, 1397), mov_rr(0, 7), mov_ri(10, 32), label(Lbl)),
    A1 = xa_pq_v3(
        xa_pq_v3(xa_aead_yld(xa_aead_yld(A0, 0, 0, 0), 1, 0, 1024), 1, 254, 3, 0, 1, -1),
        2,
        64,
        3,
        3,
        11,
        -1
    ),
    A2 = xa_pq_v3(xa_pq_v3(xa_pq_kmont(A1, 3, 2), 1, 250, 4, 1, 0, -1), 2, 64, 4, 4, 10, -1),
    A3 = xa_pq_fix(xa_pq_fix(xa_pq_kmont(A2, 4, 5), 3, 2), 4, 5),
    A4 = xa_aead_yst(xa_aead_yst(A3, 0, 0, 3), 0, 1024, 4),
    xa_asm(A4, add_ri(0, 32), sub_ri(10, 1), jcc("ne", Lbl)).

%% Load the ML-DSA (dsa) or ML-KEM modulus constants into ymm12..15.
% local
xa_pq_ntt_consts(Acc, Dsa) ->
    case al_truthy(Dsa) of
        true -> xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(Acc, 15, 8380417), 14, 58728449), 13, 4194304);
        false ->
            xa_pq_bcast(
                xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(Acc, 15, 3329), 14, 62209), 13, 33554432),
                12,
                20159
            )
    end.

%% Forward large-step layers s..4 (steps halving), twiddles from r9 = rdx + 4 onwards.
% local
xa_pq_ntt_fwd_layers(Acc, Pfx, S, Bf) ->
    case (S < 4) of
        true -> Acc;
        false -> xa_pq_ntt_fwd_layers(xa_pq_ntt_layer(Acc, (Pfx ++ al_str(S)), S, 4, nil, Bf), Pfx, al_div(S, 2), Bf)
    end.

%% Inverse large-step layers s..top (steps doubling), each starting at twiddle 256 / s - 1 and walking down; bf 3
%% layers of step 8 and 32 add the Barrett reduction (bf 4).
% local
xa_pq_ntt_inv_layers(Acc, Pfx, S, Top, Neg, Bf) ->
    case (S > Top) of
        true -> Acc;
        false ->
            xa_pq_ntt_inv_layers(
                xa_pq_ntt_layer(
                    xa_asm(Acc, mov_rr(9, 2), add_ri(9, (4 * (al_div(256, S) - 1)))),
                    (Pfx ++ al_str(S)),
                    S,
                    -4,
                    Neg,
                    case ((Bf == 3) andalso ((S == 8) orelse (S == 32))) of
                        true -> 4;
                        false -> Bf
                    end
                ),
                Pfx,
                (S * 2),
                Top,
                Neg,
                Bf
            )
    end.

%% The four transform programs of `rt_ntt_avx2` (labels .Lntt_m0 .. .Lntt_m3), each ending with a jump to the exit.
% local
xa_pq_ntt_modes(Acc) ->
    M0 = xa_pq_ntt_final(
        xa_pq_ntt_small(
            xa_pq_ntt_small(
                xa_pq_ntt_fwd_layers(
                    xa_asm(xa_pq_ntt_consts(xa_asm(Acc, label(".Lntt_m0")), true), mov_rr(9, 2), add_ri(9, 4)),
                    ".Lntt0_",
                    128,
                    0
                ),
                ".Lntt0_s2",
                2,
                0,
                0
            ),
            ".Lntt0_s1",
            1,
            512,
            0
        ),
        ".Lntt0_f",
        0
    ),
    M1a = xa_pq_ntt_small(
        xa_pq_ntt_small(
            xa_pq_v3(
                xa_pq_ntt_consts(xa_asm(M0, jmp(".Lntt_done"), label(".Lntt_m1")), true),
                1,
                239,
                10,
                10,
                10,
                -1
            ),
            ".Lntt1_s1",
            1,
            1024,
            1
        ),
        ".Lntt1_s2",
        2,
        1536,
        1
    ),
    M1 = xa_pq_ntt_final(
        xa_pq_bcast(xa_pq_ntt_inv_layers(M1a, ".Lntt1_", 4, 128, true, 1), 11, 41978),
        ".Lntt1_f",
        1
    ),
    M2 = xa_pq_ntt_final(
        xa_pq_ntt_small(
            xa_pq_ntt_fwd_layers(
                xa_asm(
                    xa_pq_ntt_consts(xa_asm(M1, jmp(".Lntt_done"), label(".Lntt_m2")), nil),
                    mov_rr(9, 2),
                    add_ri(9, 4)
                ),
                ".Lntt2_",
                128,
                2
            ),
            ".Lntt2_s2",
            2,
            2048,
            2
        ),
        ".Lntt2_f",
        2
    ),
    M3 = xa_pq_ntt_inv_layers(
        xa_pq_ntt_small(
            xa_pq_ntt_consts(xa_asm(M2, jmp(".Lntt_done"), label(".Lntt_m3")), nil),
            ".Lntt3_s2",
            2,
            2560,
            3
        ),
        ".Lntt3_",
        4,
        64,
        nil,
        3
    ),
    xa_pq_ntt_kem_last(M3, ".Lntt3_last").

%% Emit `vmovq xmm x, rax` (VEX.128.66.0F.W1 6E; x in 0..7).
% local
xa_pq_vmovq_rax(Acc, X) ->
    xa_aead_emit_bytes(Acc, [196, 225, 249, 110, (192 + (8 * X))]).

%% Range gate for mode label pfx: unless every lane x of the polynomial at rdi has -2^b <= x < 2^b, i.e. the logical
%% (x + 2^b) >> (b + 1) is zero (OR-accumulated in ymm8, one branch on the aggregate), jump to .Lntt_skip.
% local
xa_pq_ntt_gate(Acc, Pfx, B) ->
    A0 = xa_aead_vx(xa_pq_vmovq_rax(xa_asm(Acc, mov_ri(0, 1), shl_ri(0, B)), 1), 1, 1, 2, 0, 89, 9, 1, -1),
    A1 = xa_asm(xa_pq_v3(A0, 1, 239, 8, 8, 8, -1), mov_rr(0, 7), mov_ri(10, 64), label((Pfx ++ "g"))),
    A2 = xa_pq_v3(
        xa_pq_vsh(xa_pq_v3(xa_aead_yld(A1, 0, 0, 0), 1, 212, 0, 0, 9, -1), 115, 2, 0, 0, (B + 1)),
        1,
        235,
        8,
        8,
        0,
        -1
    ),
    xa_asm(
        xa_aead_vx(
            xa_asm(A2, add_ri(0, 32), sub_ri(10, 1), jcc("ne", (Pfx ++ "g"))),
            1,
            1,
            2,
            0,
            23,
            8,
            8,
            -1
        ),
        jcc("ne", ".Lntt_skip")
    ).

%% Emit `rt_ntt_avx2`: dispatch on the mode in rsi, gate the input range, run the program, clear every ymm and
%% return 1; an unknown mode or an out-of-range lane returns 0 with the polynomial untouched.
% local
xa_rt_ntt_avx2_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_ntt_avx2"),
        cmp_ri(6, 0),
        jcc("e", ".Lntt_g0"),
        cmp_ri(6, 1),
        jcc("e", ".Lntt_g1"),
        cmp_ri(6, 2),
        jcc("e", ".Lntt_g2"),
        cmp_ri(6, 3),
        jcc("e", ".Lntt_g3"),
        xor_rr(0, 0),
        ret()
    ),
    G0 = xa_asm(xa_pq_ntt_gate(xa_asm(A0, label(".Lntt_g0")), ".Lntt_g0", 30), jmp(".Lntt_m0")),
    G1 = xa_asm(xa_pq_ntt_gate(xa_asm(G0, label(".Lntt_g1")), ".Lntt_g1", 29), jmp(".Lntt_m1")),
    G2 = xa_asm(xa_pq_ntt_gate(xa_asm(G1, label(".Lntt_g2")), ".Lntt_g2", 15), jmp(".Lntt_m2")),
    G3 = xa_asm(xa_pq_ntt_gate(xa_asm(G2, label(".Lntt_g3")), ".Lntt_g3", 13), jmp(".Lntt_m3")),
    Sk = xa_asm(xa_aead_vzeroall(xa_asm(G3, label(".Lntt_skip"))), xor_rr(0, 0), ret()),
    xa_asm(xa_aead_vzeroall(xa_asm(xa_pq_ntt_modes(Sk), label(".Lntt_done"))), mov_ri(0, 1), ret()).

%% Range gate over the n vectors at base register base (rax and r10 scratch): OR-accumulate (x + 2^b) >> (b + 1)
%% per qword into ymm8 (ymm9 = 2^b broadcast); the caller tests ymm8 once after every gated operand.
% local
xa_pq_gate_loop(Acc, Pfx, Base, N, B) ->
    A1 = xa_asm(Acc, mov_rr(0, Base), mov_ri(10, N), label(Pfx)),
    xa_asm(
        xa_pq_v3(
            xa_pq_vsh(xa_pq_v3(xa_aead_yld(A1, 0, 0, 0), 1, 212, 0, 0, 9, -1), 115, 2, 0, 0, (B + 1)),
            1,
            235,
            8,
            8,
            0,
            -1
        ),
        add_ri(0, 32),
        sub_ri(10, 1),
        jcc("ne", Pfx)
    ).

%% Set ymm9 = 2^b in every qword and clear the ymm8 accumulator.
% local
xa_pq_gate_init(Acc, B) ->
    xa_pq_v3(
        xa_aead_vx(xa_pq_vmovq_rax(xa_asm(Acc, mov_ri(0, 1), shl_ri(0, B)), 1), 1, 1, 2, 0, 89, 9, 1, -1),
        1,
        239,
        8,
        8,
        8,
        -1
    ).

%% ML-DSA pointwise products over 64 vectors: d = mont(a b), or reduce32(mont(a b) + d) when acc (ymm13..15 hold
%% 2^22, q^-1 and q), each sign-extended into its qword.
% local
xa_pq_mul_dsa(Acc, Lbl, Accp) ->
    A0 = xa_asm(Acc, mov_ri(10, 64), label(Lbl)),
    A1 = xa_pq_dmont(xa_pq_v3(xa_aead_yld(xa_aead_yld(A0, 0, 6, 0), 1, 2, 0), 2, 40, 0, 0, 1, -1), 0, 2),
    A2 = case al_truthy(Accp) of
        true -> xa_pq_dred(xa_pq_v3(xa_aead_yld(A1, 1, 7, 0), 1, 254, 0, 0, 1, -1), 0, 2);
        false -> A1
    end,
    A3 = xa_aead_yst(xa_pq_fix(A2, 0, 2), 7, 0, 0),
    xa_asm(A3, add_ri(6, 32), add_ri(2, 32), add_ri(7, 32), sub_ri(10, 1), jcc("ne", Lbl)).

%% One ML-KEM BaseCaseMultiply term for the vector at rsi + r11 and rdx + r11 (two coefficient pairs): ymm3 += a b
%% (diagonal products) and ymm4 += a swap(b) (cross products), 64-bit lanes.
% local
xa_pq_kem_term(Acc) ->
    A0 = xa_aead_yld(xa_aead_yld(Acc, 0, 0, 0), 1, 10, 0),
    A1 = xa_pq_v3(xa_pq_v3(A0, 2, 40, 2, 0, 1, -1), 1, 212, 3, 3, 2, -1),
    xa_pq_v3(
        xa_pq_v3(xa_aead_vx(A1, 1, 1, 1, 0, 112, 1, 1, 78), 2, 40, 2, 0, 1, -1),
        1,
        212,
        4,
        4,
        2,
        -1
    ).

%% ML-KEM Montgomery reduction of the 64-bit sums in ymm r: low dword of r = (x - sext16(x q^-1) q) >> 16 (scratch t);
%% the 16 low bits of the difference are zero, so a logical qword shift keeps the exact low dword.
% local
xa_pq_kmont64(Acc, R, T) ->
    xa_pq_vsh(
        xa_pq_v3(
            xa_pq_v3(
                xa_pq_vsh(xa_pq_vsh(xa_pq_v3(Acc, 2, 64, T, R, 14, -1), 114, 6, T, T, 16), 114, 4, T, T, 16),
                2,
                40,
                T,
                T,
                15,
                -1
            ),
            1,
            251,
            R,
            R,
            T,
            -1
        ),
        115,
        2,
        R,
        R,
        16
    ).

%% ML-KEM BaseCaseMultiply over 64 vectors with k terms (rbx), a term stride r8 bytes, b term stride 2048 bytes and
%% per-vector twiddles [z 0 -z 0] read (vpmovsxdq) from the table at r9: r0 = mont(S00 + mont(S11) z) in the even lanes
%% and r1 = mont(S01) in the odd lanes.
% local
xa_pq_mul_kem(Acc, Lbl) ->
    A0 = xa_asm(Acc, mov_ri(11, 64), label(Lbl), mov_rr(0, 6), mov_rr(10, 2), mov_rr(1, 3)),
    A1 = xa_pq_v3(xa_pq_v3(A0, 1, 239, 3, 3, 3, -1), 1, 239, 4, 4, 4, -1),
    A2 = xa_asm(
        xa_pq_kem_term(xa_asm(A1, label((Lbl ++ "t")))),
        add_rr(0, 8),
        add_ri(10, 2048),
        sub_ri(1, 1),
        jcc("ne", (Lbl ++ "t"))
    ),
    A3 = xa_pq_v3(xa_aead_vx(A2, 1, 1, 1, 0, 112, 5, 4, 78), 1, 212, 4, 4, 5, -1),
    A4 = xa_aead_vx(xa_pq_kmont64(xa_pq_v3(A3, 1, 235, 5, 3, 3, -1), 5, 2), 1, 1, 1, 0, 112, 5, 5, 78),
    A5 = xa_pq_v3(
        xa_pq_v3(xa_aead_vxm(A4, 1, 1, 2, 0, 37, 6, 9, 0, -1), 2, 40, 5, 5, 6, -1),
        1,
        212,
        5,
        5,
        3,
        -1
    ),
    A6 = xa_pq_kmont64(xa_pq_kmont64(A5, 5, 2), 4, 2),
    A7 = xa_aead_yst(xa_pq_fix(xa_pq_v3(A6, 3, 2, 5, 5, 4, 204), 5, 2), 7, 0, 5),
    xa_asm(
        A7,
        add_ri(6, 32),
        add_ri(2, 32),
        add_ri(7, 32),
        add_ri(9, 16),
        sub_ri(11, 1),
        jcc("ne", Lbl)
    ).

%% ML-KEM range gate over the k a terms (stride r8 from rsi) and the k b terms (2048-byte stride from rdx), k in rbx;
%% rax, rcx, r10 and r11 are scratch.
% local
xa_pq_kem_gate(Acc) ->
    A1 = xa_asm(Acc, mov_rr(1, 6), mov_rr(11, 3), label(".Lpm_kga2")),
    A2 = xa_asm(
        xa_pq_gate_loop(A1, ".Lpm_kga", 1, 64, 15),
        add_rr(1, 8),
        sub_ri(11, 1),
        jcc("ne", ".Lpm_kga2"),
        mov_rr(1, 2),
        mov_rr(11, 3),
        label(".Lpm_kgb2")
    ),
    xa_asm(
        xa_pq_gate_loop(A2, ".Lpm_kgb", 1, 64, 15),
        add_ri(1, 2048),
        sub_ri(11, 1),
        jcc("ne", ".Lpm_kgb2")
    ).

%% Emit `rt_pqmul_avx2(rdi = d lanes, rsi = a lanes, rdx = b lanes, rcx = mode | k << 2, r8 = a term stride in bytes,
%% r9 = ML-KEM pair twiddle table) -> rax`: 1 after the product (the `i64-vec-pqmul` modes 0..2), or 0 with d untouched
%% when an operand lane is outside the exact range (|x| < 2^29 for ML-DSA a, b and, when accumulating, d; |x| < 2^15 for
%% every ML-KEM term); every ymm is cleared and rbx restored before return.
% local
xa_rt_pqmul_avx2_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_pqmul_avx2"),
        push(3),
        mov_rr(3, 1),
        shr_ri(3, 2),
        cmp_ri(1, 2),
        jcc("ae", ".Lpm_kem")
    ),
    G0 = xa_pq_gate_loop(
        xa_pq_gate_loop(xa_pq_gate_init(A0, 29), ".Lpm_ga", 6, 64, 29),
        ".Lpm_gb",
        2,
        64,
        29
    ),
    G1 = xa_asm(G0, cmp_ri(1, 0), jcc("e", ".Lpm_gd")),
    G2 = xa_asm(xa_pq_gate_loop(G1, ".Lpm_gc", 7, 64, 29), label(".Lpm_gd")),
    G3 = xa_asm(xa_aead_vx(G2, 1, 1, 2, 0, 23, 8, 8, -1), jcc("ne", ".Lpm_skip")),
    D0 = xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(G3, 15, 8380417), 14, 58728449), 13, 4194304),
    D1 = xa_asm(D0, cmp_ri(1, 0), jcc("ne", ".Lpm_dacc")),
    D2 = xa_asm(xa_pq_mul_dsa(D1, ".Lpm_d0", nil), jmp(".Lpm_done"), label(".Lpm_dacc")),
    D3 = xa_asm(xa_pq_mul_dsa(D2, ".Lpm_d1", true), jmp(".Lpm_done"), label(".Lpm_kem")),
    K1 = xa_pq_kem_gate(xa_pq_gate_init(D3, 15)),
    K2 = xa_asm(xa_aead_vx(K1, 1, 1, 2, 0, 23, 8, 8, -1), jcc("ne", ".Lpm_skip")),
    K3 = xa_pq_mul_kem(xa_pq_bcast(xa_pq_bcast(K2, 15, 3329), 14, 62209), ".Lpm_k"),
    Sk = xa_asm(
        xa_aead_vzeroall(xa_asm(K3, jmp(".Lpm_done"), label(".Lpm_skip"))),
        pop(3),
        xor_rr(0, 0),
        ret()
    ),
    xa_asm(xa_aead_vzeroall(xa_asm(Sk, label(".Lpm_done"))), pop(3), mov_ri(0, 1), ret()).

%% Emit an environment + CPUID capability probe at label lbl (local labels prefixed pfx): returns 1 (portable) when
%% the 16-byte variable name with the four little-endian words envw is set to "1", fail-val when AVX state
%% (CPUID.1:ECX OSXSAVE + AVX, XCR0 bits 1-2) or any CPUID.7.0:EBX bit of ebx-mask is missing, ok-val otherwise,
%% and upgrades to zval when zmask > 0, the env var is not "2", XCR0 has bits 1,2,5,6,7 (0xE6) and EBX has zmask.
% local
xa_rt_env_cpuid_probe_onto(Acc, Lbl, Pfx, Envw, EbxMask, FailVal, OkVal, Zmask, Zval) ->
    A0 = xa_asm(
        Acc,
        label(Lbl),
        xor_rr(11, 11),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", (Pfx ++ "cpuid")),
        sub_ri(4, 24),
        mov_ri(0, al_nth(0, Envw)),
        mov_mr32(4, 0, 0),
        mov_ri(0, al_nth(1, Envw)),
        mov_mr32(4, 4, 0),
        mov_ri(0, al_nth(2, Envw)),
        mov_mr32(4, 8, 0),
        mov_ri(0, al_nth(3, Envw)),
        mov_mr32(4, 12, 0),
        label((Pfx ++ "env_lp")),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", (Pfx ++ "env_none")),
        add_ri(8, 8),
        mov_rr(10, 4),
        mov_ri(11, 16),
        label((Pfx ++ "env_cmp")),
        cmp_ri(11, 0),
        jcc("e", (Pfx ++ "env_hit")),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", (Pfx ++ "env_lp")),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp((Pfx ++ "env_cmp")),
        label((Pfx ++ "env_hit")),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 49),
        jcc(
            "ne",
            case (Zmask > 0) of
                true -> (Pfx ++ "env_c2");
                false -> (Pfx ++ "env_lp")
            end
        ),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("ne", (Pfx ++ "env_lp")),
        add_ri(4, 24),
        mov_ri(0, 1),
        ret()
    ),
    A1 = case (Zmask > 0) of
        true ->
            xa_asm(
                A0,
                label((Pfx ++ "env_c2")),
                cmp_ri(0, 50),
                jcc("ne", (Pfx ++ "env_lp")),
                movzx_rm8(0, 9, 1),
                cmp_ri(0, 0),
                jcc("ne", (Pfx ++ "env_lp")),
                mov_ri(11, 1),
                jmp((Pfx ++ "env_done")),
                label((Pfx ++ "env_none")),
                xor_rr(11, 11),
                label((Pfx ++ "env_done")),
                add_ri(4, 24)
            );
        false -> xa_asm(A0, label((Pfx ++ "env_none")), add_ri(4, 24))
    end,
    A2 = xa_asm(
        A1,
        label((Pfx ++ "cpuid")),
        push(3),
        mov_ri(8, FailVal),
        mov_ri(0, 1),
        xor_rr(1, 1),
        cpuid(),
        and_ri(1, 402653184),
        cmp_ri(1, 402653184),
        jcc("ne", (Pfx ++ "done")),
        xor_rr(1, 1),
        xgetbv(),
        mov_rr(10, 0),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", (Pfx ++ "done")),
        xor_rr(0, 0),
        xor_rr(1, 1),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", (Pfx ++ "done")),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        mov_rr(9, 3),
        and_ri(3, EbxMask),
        cmp_ri(3, EbxMask),
        jcc("ne", (Pfx ++ "done")),
        mov_ri(8, OkVal)
    ),
    A3 = case (Zmask > 0) of
        true ->
            xa_asm(
                A2,
                test_rr(11, 11),
                jcc("ne", (Pfx ++ "done")),
                and_ri(10, 230),
                cmp_ri(10, 230),
                jcc("ne", (Pfx ++ "done")),
                mov_ri(0, Zmask),
                and_rr(9, 0),
                cmp_rr(9, 0),
                jcc("ne", (Pfx ++ "done")),
                mov_ri(8, Zval)
            );
        false -> A2
    end,
    xa_asm(A3, label((Pfx ++ "done")), pop(3), mov_rr(0, 8), ret()).

%% Emit `rt_pqc_hw_probe(rdi) -> rax`: 1 (portable Keccak and NTT) when `ALIEN_NO_HW_PQC=1`, else bit 2 (scalar
%% Keccak leaf) plus bit 1 when AVX2 (EBX bit 5) is usable, plus bit 3 (AVX-512VL Keccak) when AVX512F+AVX512VL
%% (EBX bits 16,31) and XCR0 0xE6 are usable and `ALIEN_NO_HW_PQC` is not "2": 15, 7 or 5.
% local
xa_rt_pqc_probe_onto(Acc) ->
    xa_rt_env_cpuid_probe_onto(
        Acc,
        "rt_pqc_hw_probe",
        ".Lpqp_",
        [1162431553, 1330536270, 1599555679, 1027821904],
        32,
        5,
        7,
        2147549184,
        15
    ).

%% True when any AEAD runtime entry is present in the shaken runtime routine set `rt-names`.
xa_rt_aead_needed_p(RtNames) ->
    case (not al_null(xa_sb_has_p("rt_b_bytes_aes128_ecb_block", RtNames))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(xa_sb_has_p("rt_b_bytes_aes128_gcm_seal", RtNames))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_null(xa_sb_has_p("rt_b_bytes_aes128_gcm_open", RtNames))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (not al_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_seal", RtNames))) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (not al_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_open", RtNames))) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (not al_null(xa_sb_has_p("rt_b_bytes_aes128_gcm_seal_iv", RtNames))) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (not al_null(xa_sb_has_p("rt_b_bytes_aes128_gcm_open_iv", RtNames))) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (not al_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_seal_iv", RtNames))) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (not al_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_open_iv", RtNames))) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (not al_null(xa_sb_has_p("rt_b_bytes_chacha20_poly1305_seal", RtNames))) of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (not al_null(xa_sb_has_p("rt_b_bytes_chacha20_poly1305_open", RtNames))) of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (not al_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_siv_seal", RtNames))) of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (not al_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_siv_open", RtNames))) of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (not al_null(xa_sb_has_p("rt_b_secret_slot_aead_seal", RtNames))) of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (not al_null(xa_sb_has_p("rt_b_secret_slot_aead_open", RtNames))) of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (not al_null(xa_sb_has_p("rt_b_secret_slot_aead_seal_into", RtNames))) of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (not al_null(xa_sb_has_p("rt_fbip_secret_slot_aead_seal_into", RtNames))) of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (not al_null(xa_sb_has_p("rt_b_secret_slot_aead_open_into", RtNames))) of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (not al_null(xa_sb_has_p("rt_fbip_secret_slot_aead_open_into", RtNames))) of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (not al_null(xa_sb_has_p("rt_b_secret_slot_tls13_seal", RtNames))) of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (not al_null(xa_sb_has_p("rt_b_secret_slot_tls13_open", RtNames))) of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (not al_null(xa_sb_has_p("rt_b_secret_slot_quic_1rtt_seal_into", RtNames))) of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (not al_null(xa_sb_has_p("rt_fbip_secret_slot_quic_1rtt_seal_into", RtNames))) of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (not al_null(xa_sb_has_p("rt_b_secret_slot_quic_1rtt_open_into", RtNames))) of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (not al_null(xa_sb_has_p("rt_fbip_secret_slot_quic_1rtt_open_into", RtNames))) of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (not al_null(xa_sb_has_p("rt_b_secret_slot_aes128_ecb", RtNames))) of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (not al_null(xa_sb_has_p("rt_b_secret_slot_hmac_into", RtNames))) of
                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (not al_null(xa_sb_has_p("rt_b_secret_slot_hkdf_expand", RtNames))) of
                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (not al_null(xa_sb_has_p("rt_b_bytes_sha512", RtNames))) of
                                                                                                                                                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (not al_null(xa_sb_has_p("rt_b_bytes_sha384", RtNames))) of
                                                                                                                                                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (not al_null(xa_sb_has_p("rt_b_i32_vec_argon2_fill_block", RtNames))) of
                                                                                                                                                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (not al_null(xa_sb_has_p("rt_fbip_i32_vec_argon2_fill_block", RtNames))) of
                                                                                                                                                                                                                                                                AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case (not al_null(xa_sb_has_p("rt_w1d_aead_hw_flags", RtNames))) of
                                                                                                                                                                                                                                                                        AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case (not al_null(xa_sb_has_p("rt_w1d_pqc_hw_flags", RtNames))) of
                                                                                                                                                                                                                                                                                AlOr_34 when AlOr_34 =/= nil, AlOr_34 =/= false -> AlOr_34;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    xa_rt_aead_simd_needed_p(RtNames)
                                                                                                                                                                                                                                                                            end
                                                                                                                                                                                                                                                                    end
                                                                                                                                                                                                                                                            end
                                                                                                                                                                                                                                                    end
                                                                                                                                                                                                                                            end
                                                                                                                                                                                                                                    end
                                                                                                                                                                                                                            end
                                                                                                                                                                                                                    end
                                                                                                                                                                                                            end
                                                                                                                                                                                                    end
                                                                                                                                                                                            end
                                                                                                                                                                                    end
                                                                                                                                                                            end
                                                                                                                                                                    end
                                                                                                                                                            end
                                                                                                                                                    end
                                                                                                                                            end
                                                                                                                                    end
                                                                                                                            end
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end
                                                                            end
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Emit all x86-64 hardware AEAD leaves as an xa-asm IR list (constants materialized via instructions).
xa_rt_aead_x64_ir() ->
    xa_append_fast(
        lists:reverse(begin
            _Th1 = nil,
            _Th2 = xa_rt_aead_probe_onto(_Th1),
            _Th3 = xa_rt_aead_ecb_onto(_Th2),
            _Th4 = xa_rt_aead_gcm128_onto(_Th3),
            _Th5 = xa_rt_aead_gcm256_onto(_Th4),
            _Th6 = xa_rt_aead_chacha20_onto(_Th5),
            _Th7 = xa_rt_sha512_probe_onto(_Th6),
            _Th8 = xa_rt_sha512_blocks_onto(_Th7),
            _Th9 = xa_rt_pqc_probe_onto(_Th8),
            _Th10 = xa_rt_keccak1x_onto(_Th9),
            _Th11 = xa_rt_keccak4x_onto(_Th10),
            _Th12 = xa_rt_ntt_avx2_onto(_Th11),
            xa_rt_pqmul_avx2_onto(_Th12)
        end),
        xa_rt_aead_simd_x64_ir()
    ).

%% Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, r64 src`.
% local
xa_ecc_adx(Acc, Pfx, Dst, Src) ->
    xa_aead_emit_bytes(
        Acc,
        [
            Pfx,
            ((72 + case (Dst >= 8) of
                true -> 4;
                false -> 0
            end) + case (Src >= 8) of
                true -> 1;
                false -> 0
            end),
            15,
            56,
            246,
            xa_md_modrm(Dst, Src)
        ]
    ).

%% Emit a REX.W group-1 `op r64, imm8` (ext 5 = sub, 3 = sbb; imm sign-extended).
% local
xa_ecc_grp1_i8(Acc, Ext, R, Imm) ->
    xa_aead_emit_bytes(
        Acc,
        [
            (72 + case (R >= 8) of
                true -> 1;
                false -> 0
            end),
            131,
            ((192 + (Ext * 8)) + al_mod(R, 8)),
            (Imm band 255)
        ]
    ).

%% Emit `cmovc r64 dst, r64 src`.
% local
xa_ecc_cmovc(Acc, Dst, Src) ->
    xa_aead_emit_bytes(
        Acc,
        [
            ((72 + case (Dst >= 8) of
                true -> 4;
                false -> 0
            end) + case (Src >= 8) of
                true -> 1;
                false -> 0
            end),
            15,
            66,
            xa_md_modrm(Dst, Src)
        ]
    ).

%% One product row i >= 1: t[i..i+4) += a * b_i with t[i+4] fresh (rcx, rbp scratch, rax zeroed with the flags).
% local
xa_ecc_row(Acc, I, Bb) ->
    T = (8 + I),
    A0 = xa_asm(xa_aead_ldq(Acc, 2, Bb, (8 * I)), xor_rr(0, 0)),
    A1 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(A0, 5, 1, 6, 0), 102, T, 1), 243, (T + 1), 5),
    A2 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(A1, 5, 1, 6, 8), 102, (T + 1), 1), 243, (T + 2), 5),
    A3 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(A2, 5, 1, 6, 16), 102, (T + 2), 1), 243, (T + 3), 5),
    xa_ecc_adx(
        xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(A3, (T + 4), 1, 6, 24), 102, (T + 3), 1), 243, (T + 4), 0),
        102,
        (T + 4),
        0
    ).

%% t[0..8) in r8..r15 = [rsi] * [bb] (bb = rbx for a product, rsi for a square).
% local
xa_ecc_prod(Acc, Bb) ->
    A0 = xa_aead_mulx_m(xa_aead_ldq(Acc, 2, Bb, 0), 9, 8, 6, 0),
    A1 = xa_asm(xa_aead_mulx_m(A0, 10, 1, 6, 8), add_rr(9, 1)),
    A2 = xa_asm(xa_aead_mulx_m(A1, 11, 1, 6, 16), adc_rr(10, 1)),
    A3 = xa_aead_adc_ri8(xa_asm(xa_aead_mulx_m(A2, 12, 1, 6, 24), adc_rr(11, 1)), 12, 0),
    xa_ecc_row(xa_ecc_row(xa_ecc_row(A3, 1, Bb), 2, Bb), 3, Bb).

%% t[0..8) in r8..r15 = [rsi]^2: the six cross products on the adcx / adox chains, doubled, plus the four squares
%% (rcx, rbp, rbx scratch).
% local
xa_ecc_sqr(Acc) ->
    A0 = xa_aead_mulx_m(xa_aead_mulx_m(xa_aead_ldq(Acc, 2, 6, 0), 10, 9, 6, 8), 11, 1, 6, 16),
    A1 = xa_asm(
        xa_aead_mulx_m(xa_asm(A0, xor_rr(0, 0), adc_rr(10, 1)), 12, 5, 6, 24),
        mov_rm(2, 6, 8),
        adc_rr(11, 5)
    ),
    A2 = xa_ecc_adx(
        xa_ecc_adx(
            xa_aead_mulx_m(xa_asm(xa_aead_adc_ri8(A1, 12, 0), xor_rr(13, 13)), 5, 1, 6, 16),
            102,
            11,
            1
        ),
        243,
        12,
        5
    ),
    A3 = xa_ecc_adx(
        xa_ecc_adx(xa_asm(xa_aead_mulx_m(A2, 5, 1, 6, 24), mov_rm(2, 6, 16)), 102, 12, 1),
        243,
        13,
        5
    ),
    A4 = xa_asm(xa_aead_mulx_m(xa_aead_adc_ri8(A3, 13, 0), 14, 1, 6, 24), mov_rm(2, 6, 0), xor_rr(15, 15)),
    A5 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(A4, 102, 9, 9), 243, 13, 1), 102, 10, 10), 243, 14, 15),
    A6 = xa_ecc_adx(
        xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(A5, 5, 8, 2), mov_rm(2, 6, 8)), 102, 11, 11), 243, 9, 5),
        102,
        12,
        12
    ),
    A7 = xa_ecc_adx(
        xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(A6, 3, 1, 2), mov_rm(2, 6, 16)), 102, 13, 13), 243, 10, 1),
        102,
        14,
        14
    ),
    A8 = xa_ecc_adx(
        xa_ecc_adx(
            xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(A7, 5, 1, 2), mov_rm(2, 6, 24)), 243, 11, 3), 102, 15, 15),
            243,
            12,
            1
        ),
        243,
        13,
        5
    ),
    xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(A8, 3, 1, 2), 243, 14, 1), 243, 15, 3).

%% Store r(base)..r(base + 3) to [rdi].
% local
xa_ecc_store4(Acc, Base) ->
    xa_aead_stq(
        xa_aead_stq(xa_aead_stq(xa_aead_stq(Acc, 7, 0, Base), 7, 8, (Base + 1)), 7, 16, (Base + 2)),
        7,
        24,
        (Base + 3)
    ).

%% [rdi] = r8..r11 + 38 r12..r15, folded below 2^256.
% local
xa_ecc_red25519(Acc) ->
    A0 = xa_asm(Acc, mov_ri(2, 38), xor_rr(0, 0)),
    A1 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(A0, 5, 1, 12), 102, 8, 1), 243, 9, 5),
    A2 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(A1, 5, 1, 13), 102, 9, 1), 243, 10, 5),
    A3 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(A2, 5, 1, 14), 102, 10, 1), 243, 11, 5),
    A4 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(A3, 12, 1, 15), 102, 11, 1), 243, 12, 0), 102, 12, 0),
    A5 = xa_asm(
        xa_aead_mulx(A4, 5, 1, 12),
        add_rr(8, 1),
        adc_rr(9, 0),
        adc_rr(10, 0),
        adc_rr(11, 0),
        sbb_rr(1, 1),
        and_ri(1, 38),
        add_rr(8, 1)
    ),
    xa_ecc_store4(A5, 8).

%% One Montgomery step on t[i] = m: t += m p 2^(64 i) (p = 2^256 - 2^224 + 2^192 + 2^96 - 1, rsi = p[3]),
%% deferring the carry out of t[i+4] into dead register r(8+i) (for i < 3) or rbx (i = 3) — zero adc0 tail.
% local
xa_ecc_pstep(Acc, I) ->
    T = (8 + I),
    C = case (I == 3) of
        true -> 3;
        false -> T
    end,
    A0 = xa_asm(xa_aead_mulx(xa_asm(Acc, mov_rr(2, T)), 5, 1, 6), mov_rr(0, T), shl_ri(0, 32), shr_ri(2, 32)),
    A1 = case (I == 3) of
        true -> A0;
        false -> xa_asm(A0, xor_rr(T, T))
    end,
    xa_aead_adc_ri8(
        xa_asm(A1, add_rr((T + 1), 0), adc_rr((T + 2), 2), adc_rr((T + 3), 1), adc_rr((T + 4), 5)),
        C,
        0
    ).

%% Reduce `r8..r15 * 2^-256 mod p` into canonical `r12..r15` (four deferred-carry steps, 4-op fold, cmovc sub p).
% local
xa_ecc_redp256_reg(Acc) ->
    A0 = xa_asm(Acc, mov_ri(6, -4294967295), xor_rr(3, 3)),
    A1 = xa_ecc_pstep(xa_ecc_pstep(xa_ecc_pstep(xa_ecc_pstep(A0, 0), 1), 2), 3),
    A2 = xa_asm(
        xa_aead_adc_ri8(xa_asm(A1, add_rr(13, 8), adc_rr(14, 9), adc_rr(15, 10)), 3, 0),
        mov_rr(8, 12),
        mov_rr(9, 13),
        mov_rr(10, 14),
        mov_rr(11, 15),
        mov_ri(0, 4294967295)
    ),
    A3 = xa_ecc_grp1_i8(xa_asm(xa_ecc_grp1_i8(A2, 5, 12, -1), sbb_rr(13, 0)), 3, 14, 0),
    A4 = xa_ecc_grp1_i8(xa_asm(A3, sbb_rr(15, 6)), 3, 3, 0),
    xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(A4, 12, 8), 13, 9), 14, 10), 15, 11).

%% [rdi] = r8..r15 * 2^-256 mod p, canonical.
% local
xa_ecc_redp256(Acc) ->
    xa_ecc_store4(xa_ecc_redp256_reg(Acc), 12).

%% Reduction for field f (0 = 2^255 - 19, 1 = P-256).
% local
xa_ecc_red(Acc, F) ->
    case (F == 0) of
        true -> xa_ecc_red25519(Acc);
        false -> xa_ecc_redp256(Acc)
    end.

%% Zero the scratch GPRs, restore rbx, rbp, r12..r15 and return 1.
% local
xa_ecc_exit(Acc) ->
    xa_asm(
        Acc,
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        mov_ri(0, 1),
        ret()
    ).

%% Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a * b in field f.
% local
xa_rt_ecc_mul_onto(Acc, Lbl, F) ->
    A0 = xa_asm(Acc, label(Lbl), push(3), push(5), push(12), push(13), push(14), push(15), mov_rr(3, 2)),
    xa_ecc_exit(xa_ecc_red(xa_ecc_prod(A0, 3), F)).

%% Emit `lbl(rdi = d, rsi = a, rdx = n)`: d = a^(2^n) in field f (n >= 1 squarings; the public count lives at [rsp]).
% local
xa_rt_ecc_sq_onto(Acc, Lbl, F) ->
    Lp = (".L" ++ Lbl ++ "_lp"),
    A0 = xa_asm(
        Acc,
        label(Lbl),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        push(2),
        label(Lp)
    ),
    A1 = xa_ecc_red(xa_ecc_sqr(A0), F),
    xa_ecc_exit(
        xa_asm(
            A1,
            mov_rr(6, 7),
            mov_rm(0, 4, 0),
            sub_ri(0, 1),
            mov_mr(4, 0, 0),
            jcc("ne", Lp),
            pop(0),
            xor_rr(0, 0)
        )
    ).

%% Load [rsi] into r8..r11 and add (sub-p nil) or subtract [rdx] with the carry chain.
% local
xa_ecc_load_op(Acc, SubP) ->
    A0 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(Acc, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24),
    xa_aead_gm(
        xa_aead_gm(
            xa_aead_gm(
                xa_aead_gm(
                    A0,
                    case al_truthy(SubP) of
                        true -> [43];
                        false -> [3]
                    end,
                    8,
                    2,
                    0,
                    nil
                ),
                case al_truthy(SubP) of
                    true -> [27];
                    false -> [19]
                end,
                9,
                2,
                8,
                nil
            ),
            case al_truthy(SubP) of
                true -> [27];
                false -> [19]
            end,
            10,
            2,
            16,
            nil
        ),
        case al_truthy(SubP) of
            true -> [27];
            false -> [19]
        end,
        11,
        2,
        24,
        nil
    ).

%% Fold the carry (add) or borrow (sub) of r8..r11 twice as +-38 (GF(2^255 - 19), result below 2^256).
% local
xa_ecc_fold38(Acc, SubP) ->
    E = case al_truthy(SubP) of
        true -> 3;
        false -> 2
    end,
    A0 = xa_asm(Acc, sbb_rr(0, 0), and_ri(0, 38)),
    A1 = case al_truthy(SubP) of
        true -> xa_asm(A0, sub_rr(8, 0));
        false -> xa_asm(A0, add_rr(8, 0))
    end,
    A2 = xa_ecc_grp1_i8(xa_ecc_grp1_i8(xa_ecc_grp1_i8(A1, E, 9, 0), E, 10, 0), E, 11, 0),
    A3 = xa_asm(A2, sbb_rr(0, 0), and_ri(0, 38)),
    case al_truthy(SubP) of
        true -> xa_asm(A3, sub_rr(8, 0));
        false -> xa_asm(A3, add_rr(8, 0))
    end.

%% With rax = 0 (keep) or -1 (add p): r8..r11 += p & rax (rcx, rdx clobbered).
% local
xa_ecc_addp_mask(Acc) ->
    xa_asm(
        Acc,
        mov_ri(1, 4294967295),
        mov_ri(2, -4294967295),
        and_rr(1, 0),
        and_rr(2, 0),
        add_rr(8, 0),
        adc_rr(9, 1),
        adc_rr(10, 6),
        adc_rr(11, 2)
    ).

%% Core add / sub body on `[rsi]` and `[rdx]` into `[rdi]` in field f (clobbers rax, rcx, rdx, rsi, r8..r11).
% local
xa_ecc_addsub_body(Acc, F, SubP) ->
    A0 = xa_asm(Acc, xor_rr(0, 0)),
    A1 = xa_ecc_load_op(A0, SubP),
    A2 = case (F == 0) of
        true -> xa_ecc_fold38(A1, SubP);
        false -> case al_truthy(SubP) of
            true -> xa_ecc_addp_mask(xa_asm(A1, sbb_rr(0, 0), xor_rr(6, 6)));
            false -> xa_ecc_addp_mask(
                xa_ecc_grp1_i8(
                    xa_asm(
                        xa_ecc_grp1_i8(
                            xa_asm(A1, adc_rr(0, 0), mov_ri(1, 4294967295), mov_ri(2, -4294967295), xor_rr(6, 6)),
                            5,
                            8,
                            -1
                        ),
                        sbb_rr(9, 1),
                        sbb_rr(10, 6),
                        sbb_rr(11, 2)
                    ),
                    3,
                    0,
                    0
                )
            )
        end
    end,
    xa_ecc_store4(A2, 8).

%% Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a + b (sub-p nil) or a - b in field f; caller-saved registers only.
% local
xa_rt_ecc_addsub_onto(Acc, Lbl, F, SubP) ->
    xa_asm(
        xa_ecc_addsub_body(xa_asm(Acc, label(Lbl)), F, SubP),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    ).

%% Emit `vmovq xmm_dst, r64_src` (VEX.66.0F.W1 6E /r).
% local
xa_ecc_vmovq(Acc, Xmm, Gpr) ->
    xa_aead_emit_bytes(
        Acc,
        [
            196,
            (((case (Xmm >= 8) of
                true -> 0;
                false -> 128
            end + 64) + case (Gpr >= 8) of
                true -> 0;
                false -> 32
            end) + 1),
            249,
            110,
            xa_md_modrm(Xmm, Gpr)
        ]
    ).

%% Load the address of operand `op` (int = rsp+op, (p . off) = [rsp+po]+off, (q . off) = [rsp+qo]+off) into `reg`.
% local
xa_ecc_addr(Acc, Reg, Op, Po, Qo) ->
    case (not (is_list(Op) andalso Op =/= [])) of
        true -> xa_asm(Acc, lea_rm(Reg, 4, Op));
        false ->
            So = case (al_car(Op) =:= p) of
                true -> Po;
                false -> Qo
            end,
            D = al_cdr(Op),
            A0 = xa_asm(Acc, mov_rm(Reg, 4, So)),
            case (D == 0) of
                true -> A0;
                false -> xa_asm(A0, add_ri(Reg, D))
            end
    end.

%% Conditional subtract P-256 from `(rax : r8..r11)` after an addition (clobbers rax, rcx, rdx, rsi).
% local
xa_ecc_p256_csub(Acc) ->
    xa_ecc_addp_mask(
        xa_ecc_grp1_i8(
            xa_asm(
                xa_ecc_grp1_i8(
                    xa_asm(Acc, adc_rr(0, 0), mov_ri(1, 4294967295), mov_ri(2, -4294967295), xor_rr(6, 6)),
                    5,
                    8,
                    -1
                ),
                sbb_rr(9, 1),
                sbb_rr(10, 6),
                sbb_rr(11, 2)
            ),
            3,
            0,
            0
        )
    ).

%% Double `r8..r11` modulo P-256 in registers (zero memory traffic; preserves r12..r15).
% local
xa_ecc_p256_dbl_reg(Acc) ->
    xa_ecc_p256_csub(xa_asm(Acc, xor_rr(0, 0), add_rr(8, 8), adc_rr(9, 9), adc_rr(10, 10), adc_rr(11, 11))).

%% Copy `r12..r15` into `r8..r11` (zero-latency mov-elimination on Zen 4).
% local
xa_ecc_mv12_8(Acc) ->
    xa_asm(Acc, mov_rr(8, 12), mov_rr(9, 13), mov_rr(10, 14), mov_rr(11, 15)).

%% Emit one fused field operation (mul / sqr / add / sub / copy / dbl / mul-dbl / sqr-dbl3 / mul-dbl48 / mul-mul3).
% local
xa_ecc_emit_op(Acc, F, Po, Qo, Ins) ->
    K = al_car(Ins),
    D = al_nth(1, Ins),
    A = al_nth(2, Ins),
    case (K =:= mul) of
        true -> A0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo), 3, al_nth(3, Ins), Po, Qo),
        xa_ecc_red(xa_ecc_prod(A0, 3), F);
        false -> case (K =:= sqr) of
            true -> A0_1 = xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo),
            xa_ecc_red(xa_ecc_sqr(A0_1), F);
            false -> case (K =:= copy) of
                true -> A0_2 = xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo),
                xa_ecc_store4(
                    xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(A0_2, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24),
                    8
                );
                false -> case (K =:= dbl) of
                    true -> A0_3 = xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo),
                    A1 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(A0_3, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24),
                    xa_ecc_store4(xa_ecc_p256_dbl_reg(A1), 8);
                    false -> case (K =:= 'mul-dbl') of
                        true -> A0_4 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo), 3, al_nth(3, Ins), Po, Qo),
                        A1_1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(A0_4, 3))),
                        xa_ecc_store4(xa_ecc_p256_dbl_reg(A1_1), 8);
                        false -> case (K =:= 'sqr-dbl3') of
                            true -> A0_5 = xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo),
                            A1_2 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_sqr(A0_5))),
                            xa_ecc_store4(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(A1_2))), 8);
                            false -> case (K =:= 'mul-dbl48') of
                                true -> A0_6 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo), 3, al_nth(3, Ins), Po, Qo),
                                A1_3 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(A0_6, 3))),
                                A2 = xa_ecc_store4(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(A1_3)), 8),
                                xa_ecc_store4(xa_ecc_addr(xa_ecc_p256_dbl_reg(A2), 7, al_nth(4, Ins), Po, Qo), 8);
                                false -> case (K =:= 'mul-mul3') of
                                    true -> A0_7 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo), 3, al_nth(3, Ins), Po, Qo),
                                    A1_4 = xa_ecc_p256_dbl_reg(xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(A0_7, 3)))),
                                    A2_1 = xa_ecc_p256_csub(xa_asm(A1_4, xor_rr(0, 0), add_rr(8, 12), adc_rr(9, 13), adc_rr(10, 14), adc_rr(11, 15))),
                                    xa_ecc_store4(A2_1, 8);
                                    false -> A0_8 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(Acc, 7, D, Po, Qo), 6, A, Po, Qo), 2, al_nth(3, Ins), Po, Qo),
                                    xa_ecc_addsub_body(A0_8, F, (K =:= sub))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit a sequence of fused field operations in field `f`.
% local
xa_ecc_run_seq(Acc, F, Po, Qo, Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false -> xa_ecc_run_seq(xa_ecc_emit_op(Acc, F, Po, Qo, al_car(Ops)), F, Po, Qo, al_cdr(Ops))
    end.

%% Constant-time scalar swap of four 64-bit lanes between `[rsp + oa]` and `[rsp + ob]` masked by `rax`.
% local
xa_ecc_cswap4(Acc, Oa, Ob, K) ->
    case (K == 32) of
        true -> Acc;
        false ->
            xa_ecc_cswap4(
                xa_aead_stq(
                    xa_aead_stq(
                        xa_asm(
                            xa_aead_ldq(xa_aead_ldq(Acc, 8, 4, (Oa + K)), 9, 4, (Ob + K)),
                            mov_rr(10, 8),
                            xor_rr(10, 9),
                            and_rr(10, 0),
                            xor_rr(8, 10),
                            xor_rr(9, 10)
                        ),
                        4,
                        (Oa + K),
                        8
                    ),
                    4,
                    (Ob + K),
                    9
                ),
                Oa,
                Ob,
                (K + 8)
            )
    end.

%% Constant-time scalar swap of 32-byte stack slots `[rsp + oa]` and `[rsp + ob]` when `bit-off` low bit is 1.
% local
xa_ecc_cswap_stk(Acc, Oa, Ob, BitOff) ->
    xa_ecc_cswap4(xa_asm(Acc, mov_rm(0, 4, BitOff), and_ri(0, 1), neg_r(0)), Oa, Ob, 0).

%% Fused leaf epilogue: wipe `ny` 32-byte stack slots via legacy SSE2 (zero AVX transition penalty), release `fsz`
%% bytes, zero scratch GPRs and return 1.
% local
xa_ecc_fused_exit(Acc, Fsz, Ny) ->
    xa_ecc_exit(xa_asm(xa_aead_wipe16(xa_asm(Acc, pxor_xx(1, 1)), 0, (Ny * 2)), add_ri(4, Fsz))).

%% Emit `rt_p256_dbl_hw(rdi = P, rsi = count)`: `count >= 1` Jacobian a = -3 doublings of P = (x, y, z).
% local
xa_rt_p256_dbl_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_p256_dbl_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 256),
        mov_mr(4, 224, 7),
        mov_mr(4, 232, 6),
        label(".Lpdbl_lp")
    ),
    Ops = [
        [sqr, 0, [p | 64]],
        [sqr, 32, [p | 32]],
        ['mul-dbl48', 128, [p | 0], 32, 160],
        [sub, 96, [p | 0], 0],
        [add, 64, [p | 0], 0],
        ['mul-mul3', 96, 96, 64],
        [sqr, 192, 96],
        [sub, [p | 0], 192, 160],
        ['mul-dbl', [p | 64], [p | 32], [p | 64]],
        [sub, 160, 128, [p | 0]],
        [mul, 160, 96, 160],
        ['sqr-dbl3', 192, 32],
        [sub, [p | 32], 160, 192]
    ],
    A1 = xa_ecc_run_seq(A0, 1, 224, 224, Ops),
    xa_ecc_fused_exit(
        xa_asm(A1, mov_rm(0, 4, 232), sub_ri(0, 1), mov_mr(4, 232, 0), jcc("ne", ".Lpdbl_lp")),
        256,
        8
    ).

%% Emit `rt_p256_madd_hw(rdi = P, rsi = Q, rdx = neg, rcx = out_st)`: incomplete Jacobian mixed add P += +-Q,
%% storing fixnum status `(z==0) | ((R==0) << 1)` at `[out_st]` (constant-time conditional negate, zero secret branches).
% local
xa_rt_p256_madd_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_p256_madd_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 320),
        mov_mr(4, 256, 7),
        mov_mr(4, 264, 6),
        mov_mr(4, 272, 1),
        mov_rr(5, 2)
    ),
    A1 = xa_ecc_addp_mask(
        xa_asm(
            xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(A0, 12, 6, 32), 13, 6, 40), 14, 6, 48), 15, 6, 56),
            xor_rr(8, 8),
            xor_rr(9, 9),
            xor_rr(10, 10),
            xor_rr(11, 11),
            sub_rr(8, 12),
            sbb_rr(9, 13),
            sbb_rr(10, 14),
            sbb_rr(11, 15),
            sbb_rr(0, 0),
            xor_rr(6, 6)
        )
    ),
    A2 = xa_ecc_store4(
        xa_asm(
            xa_ecc_cmovc(
                xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(xa_asm(A1, shr_ri(5, 1)), 12, 8), 13, 9), 14, 10),
                15,
                11
            ),
            lea_rm(7, 4, 224)
        ),
        12
    ),
    A3 = xa_asm(
        xa_ecc_run_seq(
            A2,
            1,
            256,
            264,
            [
                [sqr, 0, [p | 64]],
                [mul, 32, [q | 0], 0],
                [mul, 64, [p | 64], 0],
                [sub, 0, 32, [p | 0]],
                [mul, 64, 224, 64],
                [sqr, 128, 0],
                [sub, 32, 64, [p | 32]]
            ]
        ),
        or_rr(8, 9),
        or_rr(10, 11),
        or_rr(8, 10),
        mov_mr(4, 288, 8)
    ),
    A4 = xa_asm(
        xa_ecc_run_seq(
            A3,
            1,
            256,
            264,
            [
                [mul, 96, 0, 128],
                [sqr, 160, 32],
                [mul, 64, [p | 0], 128],
                [sub, 160, 160, 96],
                [dbl, 192, 64],
                [mul, 128, [p | 32], 96],
                [sub, [p | 0], 160, 192],
                [sub, 160, 64, [p | 0]],
                [mul, [p | 64], [p | 64], 0]
            ]
        ),
        or_rr(12, 13),
        or_rr(14, 15),
        or_rr(12, 14),
        mov_mr(4, 280, 12)
    ),
    A5 = xa_asm(
        xa_ecc_run_seq(A4, 1, 256, 264, [[mul, 160, 32, 160], [sub, [p | 32], 160, 128]]),
        mov_rm(8, 4, 280),
        mov_rr(9, 8),
        neg_r(9),
        or_rr(8, 9),
        shr_ri(8, 63),
        xor_ri(8, 1),
        mov_rm(10, 4, 288),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        shr_ri(10, 63),
        xor_ri(10, 1),
        shl_ri(10, 1),
        or_rr(8, 10),
        mov_rm(7, 4, 272),
        mov_mr(7, 0, 8)
    ),
    xa_ecc_fused_exit(A5, 320, 10).

%% Emit `rt_fe25519_ed_dbl_hw(rdi = P, rsi = count, rdx = want_t)`: `count >= 1` extended Edwards doublings of P,
%% computing T = E * H after the final iteration when public `want_t != 0`.
% local
xa_rt_ed_dbl_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_fe25519_ed_dbl_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 256),
        mov_mr(4, 224, 7),
        mov_mr(4, 232, 6),
        mov_mr(4, 240, 2),
        label(".Ledbl_lp")
    ),
    Ops = [
        [sqr, 0, [p | 0]],
        [sqr, 32, [p | 32]],
        [sqr, 64, [p | 64]],
        [add, 64, 64, 64],
        [add, 192, 0, 32],
        [add, 96, [p | 0], [p | 32]],
        [sqr, 96, 96],
        [sub, 96, 192, 96],
        [sub, 160, 0, 32],
        [add, 128, 64, 160],
        [mul, [p | 0], 96, 128],
        [mul, [p | 32], 160, 192],
        [mul, [p | 64], 128, 160]
    ],
    A1 = xa_asm(
        xa_ecc_run_seq(A0, 0, 224, 224, Ops),
        mov_rm(0, 4, 232),
        sub_ri(0, 1),
        mov_mr(4, 232, 0),
        jcc("ne", ".Ledbl_lp"),
        mov_rm(0, 4, 240),
        cmp_ri(0, 0),
        jcc("e", ".Ledbl_dn")
    ),
    A2 = xa_ecc_run_seq(A1, 0, 224, 224, [[mul, [p | 96], 96, 192]]),
    xa_ecc_fused_exit(xa_asm(A2, label(".Ledbl_dn")), 256, 8).

%% Emit `rt_fe25519_ed_add_hw(rdi = P, rsi = Q, rdx = neg, rcx = flags)`: extended Edwards addition P += +-Q
%% (`flags` bit 0 = want_t, bit 1 = cached 4-slot Q vs Niels 3-slot Q; constant-time masked swap for `neg`).
% local
xa_rt_ed_add_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_fe25519_ed_add_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 352),
        mov_mr(4, 320, 7),
        mov_mr(4, 328, 6),
        mov_mr(4, 336, 2),
        mov_mr(4, 344, 1)
    ),
    A1 = xa_ecc_cswap_stk(
        xa_ecc_run_seq(A0, 0, 320, 328, [[copy, 256, [q | 0]], [copy, 288, [q | 32]]]),
        256,
        288,
        336
    ),
    A2 = xa_asm(
        xa_ecc_run_seq(
            A1,
            0,
            320,
            328,
            [[sub, 0, [p | 32], [p | 0]], [add, 32, [p | 32], [p | 0]], [mul, 0, 0, 288], [mul, 32, 32, 256]]
        ),
        mov_rm(0, 4, 344),
        and_ri(0, 2),
        cmp_ri(0, 0),
        jcc("ne", ".Leda_c")
    ),
    A3 = xa_asm(
        xa_ecc_run_seq(A2, 0, 320, 328, [[mul, 64, [p | 96], [q | 64]], [add, 96, [p | 64], [p | 64]]]),
        jmp(".Leda_t"),
        label(".Leda_c")
    ),
    A4 = xa_ecc_run_seq(A3, 0, 320, 328, [[mul, 64, [p | 96], [q | 96]], [mul, 96, [p | 64], [q | 64]]]),
    A5 = xa_ecc_cswap_stk(
        xa_ecc_run_seq(
            xa_asm(A4, label(".Leda_t")),
            0,
            320,
            328,
            [[sub, 128, 32, 0], [add, 224, 32, 0], [sub, 160, 96, 64], [add, 192, 96, 64]]
        ),
        160,
        192,
        336
    ),
    A6 = xa_asm(
        xa_ecc_run_seq(
            A5,
            0,
            320,
            328,
            [[mul, [p | 0], 128, 160], [mul, [p | 32], 192, 224], [mul, [p | 64], 160, 192]]
        ),
        mov_rm(0, 4, 344),
        and_ri(0, 1),
        cmp_ri(0, 0),
        jcc("e", ".Leda_d")
    ),
    A7 = xa_ecc_run_seq(A6, 0, 320, 328, [[mul, [p | 96], 128, 224]]),
    xa_ecc_fused_exit(xa_asm(A7, label(".Leda_d")), 352, 11).

%% One AVX2 masked-scan loop body for `c` 32-byte slots (2 or 3): masks `[rsi + 32*s]` by `ymm3` into `ymm(s)`.
% local
xa_ecc_lkp_body(Acc, C, Lp) ->
    A0 = xa_asm(
        Acc,
        label(Lp),
        mov_rr(10, 9),
        xor_rr(10, 8),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        sar_ri(10, 63),
        not_r(10)
    ),
    A1 = xa_aead_vx(xa_ecc_vmovq(A0, 3, 10), 1, 1, 2, 0, 89, 3, 3, -1),
    A2 = xa_aead_vpor(xa_aead_vxm(A1, 1, 1, 1, 3, 219, 4, 6, 0, -1), 0, 0, 4),
    A3 = xa_aead_vpor(xa_aead_vxm(A2, 1, 1, 1, 3, 219, 4, 6, 32, -1), 1, 1, 4),
    A4 = case (C == 3) of
        true -> xa_aead_vpor(xa_aead_vxm(A3, 1, 1, 1, 3, 219, 4, 6, 64, -1), 2, 2, 4);
        false -> A3
    end,
    xa_asm(A4, add_ri(6, (C * 32)), add_ri(9, 1), cmp_rr(9, 1), jcc("b", Lp)).

%% Shared secret-wiping epilogue for `rt_ecc_lookup_hw`: clears all YMMs and scratch GPRs/flags and returns 1.
% local
xa_ecc_lkp_exit(Acc) ->
    xa_asm(
        xa_aead_vzeroall(Acc),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    ).

%% Emit `rt_ecc_lookup_hw(rdi = dp, rsi = tp, rdx = c, rcx = e, r8 = k)`: constant-time AVX2 masked table lookup
%% for `c = 2` (P-256) or `c = 3` (Ed25519) 32-byte slots across `e` entries; caller-saved registers only.
% local
xa_rt_ecc_lookup_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_ecc_lookup_hw"),
        cmp_ri(2, 3),
        jcc("e", ".Llkp_c3"),
        cmp_ri(1, 8),
        jcc("ne", ".Llkp_c2"),
        mov_ri(10, 8),
        cmp_ri(8, 8),
        cmovcc("b", 10, 8)
    ),
    A1 = xa_aead_vx(
        xa_aead_vpsrld(
            xa_aead_vx(
                xa_aead_vx(xa_aead_vx(xa_ecc_vmovq(A0, 7, 10), 1, 1, 2, 0, 88, 7, 7, -1), 1, 1, 1, 8, 239, 8, 8, -1),
                1,
                1,
                1,
                8,
                118,
                9,
                8,
                -1
            ),
            9,
            9,
            31
        ),
        1,
        1,
        1,
        9,
        254,
        6,
        9,
        -1
    ),
    A2 = xa_asm(
        xa_aead_vzeroall(xa_asm(xa_ecc_lkp_exit(xa_ecc_lkp_c2e8(A1, 0)), label(".Llkp_c2"))),
        xor_rr(9, 9),
        cmp_ri(1, 0),
        jcc("e", ".Llkp_st")
    ),
    A3 = xa_asm(
        xa_aead_vzeroall(xa_asm(xa_ecc_lkp_body(A2, 2, ".Llkp_2"), jmp(".Llkp_st"), label(".Llkp_c3"))),
        xor_rr(9, 9),
        cmp_ri(1, 0),
        jcc("e", ".Llkp_st")
    ),
    A4 = xa_asm(xa_ecc_lkp_body(A3, 3, ".Llkp_3"), label(".Llkp_st")),
    A5 = xa_asm(xa_aead_yst(xa_aead_yst(A4, 7, 0, 0), 7, 32, 1), cmp_ri(2, 3), jcc("ne", ".Llkp_dn")),
    xa_ecc_lkp_exit(xa_asm(xa_aead_yst(A5, 7, 64, 2), label(".Llkp_dn"))).

%% Emit `rt_ecc_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_ECC=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
%% and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
% local
xa_rt_ecc_probe_onto(Acc) ->
    xa_rt_env_cpuid_probe_onto(
        Acc,
        "rt_ecc_hw_probe",
        ".Lecp_",
        [1162431553, 1330536270, 1599555679, 1027818309],
        524576,
        1,
        3,
        0,
        0
    ).

%% True when the field VM is present in the shaken runtime routine set `rt-names`.
xa_rt_ecc_needed_p(RtNames) ->
    (not al_null(xa_sb_has_p("rt_w1d_ecc_hw_flags", RtNames))).

%% Emit the ECC probe, eight field arithmetic leaves, four fused point-op leaves, the AVX2 lookup leaf, and the P-384 leaves.
xa_rt_ecc_x64_ir() ->
    xa_append_fast(
        lists:reverse(xa_rt_ecc_lookup_onto(
            xa_rt_ed_add_onto(
                xa_rt_ed_dbl_onto(
                    xa_rt_p256_madd_onto(
                        xa_rt_p256_dbl_onto(
                            xa_rt_ecc_addsub_onto(
                                xa_rt_ecc_addsub_onto(
                                    xa_rt_ecc_addsub_onto(
                                        xa_rt_ecc_addsub_onto(
                                            xa_rt_ecc_sq_onto(
                                                xa_rt_ecc_mul_onto(
                                                    xa_rt_ecc_sq_onto(
                                                        xa_rt_ecc_mul_onto(xa_rt_ecc_probe_onto(nil), "rt_fe25519_mul_hw", 0),
                                                        "rt_fe25519_sq_hw",
                                                        0
                                                    ),
                                                    "rt_p256_mont_mul_hw",
                                                    1
                                                ),
                                                "rt_p256_mont_sq_hw",
                                                1
                                            ),
                                            "rt_fe25519_add_hw",
                                            0,
                                            nil
                                        ),
                                        "rt_fe25519_sub_hw",
                                        0,
                                        true
                                    ),
                                    "rt_p256_add_hw",
                                    1,
                                    nil
                                ),
                                "rt_p256_sub_hw",
                                1,
                                true
                            )
                        )
                    )
                )
            )
        )),
        xa_rt_p384_x64_ir()
    ).

%% Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, [base + disp]`.
% local
xa_modexp_adx_m(Acc, Pfx, Dst, Base, Disp) ->
    xa_aead_emit_bytes(
        Acc,
        [Pfx | [((72 + case (Dst >= 8) of
            true -> 4;
            false -> 0
        end) + case (Base >= 8) of
            true -> 1;
            false -> 0
        end) | [15 | [56 | al_cons(246, xa_aead_memop(Dst, Base, Disp))]]]]
    ).

%% Emit `sbb r64, [base + disp]`.
% local
xa_modexp_sbbq_m(Acc, Dst, Base, Disp) ->
    xa_aead_gm(Acc, [27], Dst, Base, Disp, nil).

%% Emit one limb of a 4x-unrolled multiply-add loop (`[rdi + o] += [rsi + o] * rdx`) using `lo` and alternating `hi`.
% local
xa_modexp_limb(Acc, K, Lo, HiDst, HiPrev) ->
    O = (K * 8),
    A0 = xa_aead_mulx_m(Acc, HiDst, Lo, 6, O),
    A1 = xa_modexp_adx_m(A0, 102, Lo, 7, O),
    A2 = xa_ecc_adx(A1, 243, Lo, HiPrev),
    xa_aead_stq(A2, 7, O, Lo).

%% Emit 4 limbs `k0..k0+3` of a multiply-add loop (`[rdi + o] += [rsi + o] * rdx`).
% local
xa_modexp_limb4(Acc, K0) ->
    xa_modexp_limb(
        xa_modexp_limb(
            xa_modexp_limb(xa_modexp_limb(Acc, K0, 0, 11, 10), (K0 + 1), 9, 10, 11),
            (K0 + 2),
            0,
            11,
            10
        ),
        (K0 + 3),
        9,
        10,
        11
    ).

%% Emit a 16x+8x+4x-unrolled multiply-add loop (`[rdi] += [rsi] * rdx`) over `rcx` limbs (`r8 == 0`, carry in `r10`).
% local
xa_modexp_madd_loop(Acc, Lp8, Lp4, Lp1c, Lp1, Lpd) ->
    Lp16 = (Lp8 ++ "x"),
    A0 = xa_asm(Acc, cmp_ri(1, 16), jcc("b", (Lp8 ++ "c")), label(Lp16), xor_rr(0, 0)),
    A1 = xa_modexp_limb4(xa_modexp_limb4(xa_modexp_limb4(xa_modexp_limb4(A0, 0), 4), 8), 12),
    A2 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(A1, 102, 10, 8), 243, 10, 8),
        add_ri(6, 128),
        add_ri(7, 128),
        sub_ri(1, 16),
        cmp_ri(1, 16),
        jcc("ae", Lp16),
        label((Lp8 ++ "c")),
        cmp_ri(1, 8),
        jcc("b", (Lp4 ++ "c")),
        label(Lp8),
        xor_rr(0, 0)
    ),
    A3 = xa_modexp_limb4(xa_modexp_limb4(A2, 0), 4),
    A4 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(A3, 102, 10, 8), 243, 10, 8),
        add_ri(6, 64),
        add_ri(7, 64),
        sub_ri(1, 8),
        label((Lp4 ++ "c")),
        cmp_ri(1, 4),
        jcc("b", Lp1c),
        label(Lp4),
        xor_rr(0, 0)
    ),
    A5 = xa_modexp_limb4(A4, 0),
    A6 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(A5, 102, 10, 8), 243, 10, 8),
        add_ri(6, 32),
        add_ri(7, 32),
        sub_ri(1, 4),
        label(Lp1c),
        cmp_ri(1, 0),
        jcc("e", Lpd),
        label(Lp1),
        xor_rr(0, 0)
    ),
    A7 = xa_modexp_limb(A6, 0, 0, 11, 10),
    xa_asm(
        xa_ecc_adx(xa_ecc_adx(xa_asm(A7, mov_rr(10, 11)), 102, 10, 8), 243, 10, 8),
        add_ri(6, 8),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", Lp1),
        label(Lpd)
    ).

%% Emit SOS Montgomery reduction (`t[0..2n-1]` -> canonical `dst[0..n-1]`) with `n0_inv` at `[r14 + 1040]`,
%% `[rsp+0] = dst`, `r13 = mod`, `r14 = tbuf`, `r15 = nlimbs`, `rbx = 8 * nlimbs`, local labels prefixed `pfx`.
% local
xa_modexp_sos_reduce(Acc, Pfx) ->
    A0 = xa_asm(
        Acc,
        xor_rr(8, 8),
        xor_rr(12, 12),
        mov_rr(5, 15),
        mov_mr(4, 8, 14),
        label((Pfx ++ "ro")),
        mov_rm(7, 4, 8)
    ),
    A1 = xa_aead_imulq_m(xa_aead_ldq(A0, 2, 7, 0), 2, 14, 1040),
    A2 = xa_asm(A1, mov_rr(6, 13), mov_rr(1, 15), xor_rr(10, 10)),
    A3 = xa_modexp_madd_loop(A2, (Pfx ++ "r8"), (Pfx ++ "r4"), (Pfx ++ "r1c"), (Pfx ++ "r1"), (Pfx ++ "rd")),
    A4 = xa_aead_stq(
        xa_asm(
            xa_aead_ldq(A3, 0, 7, 0),
            add_rr(0, 10),
            mov_rr(9, 8),
            adc_rr(9, 8),
            add_rr(0, 12),
            adc_rr(9, 8)
        ),
        7,
        0,
        0
    ),
    A5 = xa_asm(
        A4,
        mov_rr(12, 9),
        mov_rm(0, 4, 8),
        add_ri(0, 8),
        mov_mr(4, 8, 0),
        sub_ri(5, 1),
        jcc("ne", (Pfx ++ "ro")),
        mov_rm(7, 4, 0),
        mov_rr(6, 14),
        add_rr(6, 3),
        mov_rr(8, 13),
        mov_rr(1, 15),
        xor_rr(9, 9),
        label((Pfx ++ "sb"))
    ),
    A6 = xa_aead_stq(
        xa_asm(xa_modexp_sbbq_m(xa_asm(xa_aead_ldq(A5, 0, 6, 0), add_rr(9, 9)), 0, 8, 0), sbb_rr(9, 9)),
        7,
        0,
        0
    ),
    A7 = xa_asm(
        A6,
        add_ri(6, 8),
        add_ri(8, 8),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", (Pfx ++ "sb")),
        mov_rr(0, 12),
        add_rr(9, 9)
    ),
    A8 = xa_asm(
        xa_ecc_grp1_i8(A7, 3, 0, 0),
        sbb_rr(9, 9),
        mov_rm(7, 4, 0),
        mov_rr(6, 14),
        add_rr(6, 3),
        mov_rr(1, 15),
        label((Pfx ++ "sl"))
    ),
    A9 = xa_asm(xa_aead_ldq(xa_aead_ldq(A8, 0, 7, 0), 2, 6, 0), xor_rr(2, 0), and_rr(2, 9), xor_rr(0, 2)),
    xa_asm(xa_aead_stq(A9, 7, 0, 0), add_ri(7, 8), add_ri(6, 8), sub_ri(1, 1), jcc("ne", (Pfx ++ "sl"))).

%% Shared epilogue for `rt_mont_mul_hw` and `rt_mont_sqr_hw`: free `fsz` public stack bytes, restore callee-saved, scrub.
% local
xa_modexp_leaf_exit(Acc, Fsz) ->
    xa_asm(
        Acc,
        add_ri(4, Fsz),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(7, 7),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    ).

%% Emit `rt_mont_mul_hw(rdi = dst, rsi = a, rdx = b, rcx = mod, r8 = tbuf, r9 = nlimbs) -> 1`:
%% 4x-unrolled BMI2+ADX SOS Montgomery multiply; reads `n0_inv` at `[tbuf+1040]`, zero stack secrets, full GPR scrub.
% local
xa_rt_mont_mul_hw_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_mont_mul_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 24),
        mov_mr(4, 0, 7),
        mov_mr(4, 8, 2),
        mov_rr(12, 6),
        mov_rr(13, 1),
        mov_rr(14, 8),
        mov_rr(15, 9),
        mov_rr(3, 9),
        shl_ri(3, 3),
        xor_rr(0, 0),
        mov_rr(7, 14),
        mov_rr(1, 15),
        shl_ri(1, 1),
        label(".Lmm_z")
    ),
    A1 = xa_asm(
        xa_aead_stq(A0, 7, 0, 0),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmm_z"),
        mov_rr(5, 15),
        xor_rr(8, 8),
        mov_mr(4, 16, 14),
        label(".Lmm_out"),
        mov_rm(0, 4, 8)
    ),
    A2 = xa_asm(
        xa_aead_ldq(A1, 2, 0, 0),
        add_ri(0, 8),
        mov_mr(4, 8, 0),
        mov_rr(6, 12),
        mov_rm(7, 4, 16),
        mov_rr(1, 15),
        xor_rr(10, 10)
    ),
    A3 = xa_modexp_madd_loop(A2, ".Lmm_m8", ".Lmm_m4", ".Lmm_m1c", ".Lmm_m1", ".Lmm_md"),
    A4 = xa_asm(
        xa_aead_stq(A3, 7, 0, 10),
        mov_rm(0, 4, 16),
        add_ri(0, 8),
        mov_mr(4, 16, 0),
        sub_ri(5, 1),
        jcc("ne", ".Lmm_out")
    ),
    xa_modexp_leaf_exit(xa_modexp_sos_reduce(A4, ".Lmm_"), 24).

%% Emit `rt_mont_sqr_hw(rdi = dst, rsi = a, rdx = mod, rcx = tbuf, r8 = nlimbs, r9 = count) -> 1`:
%% Runs `count >= 1` consecutive BMI2+ADX SOS Montgomery squarings (triangular product + fused double/diag + SOS reduce).
% local
xa_rt_mont_sqr_hw_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_mont_sqr_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 40),
        mov_mr(4, 0, 7),
        mov_mr(4, 16, 9),
        mov_rr(12, 6),
        mov_rr(13, 2),
        mov_rr(14, 1),
        mov_rr(15, 8),
        mov_rr(3, 8),
        shl_ri(3, 3),
        label(".Lms_cnt"),
        xor_rr(0, 0),
        mov_rr(7, 14),
        mov_rr(1, 15),
        shl_ri(1, 1),
        label(".Lms_z")
    ),
    A1 = xa_asm(
        xa_aead_stq(A0, 7, 0, 0),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lms_z"),
        cmp_ri(15, 1),
        jcc("be", ".Lms_dg0"),
        xor_rr(8, 8),
        mov_rr(5, 15),
        sub_ri(5, 1),
        mov_mr(4, 24, 12),
        mov_rr(0, 14),
        add_ri(0, 8),
        mov_mr(4, 32, 0),
        label(".Lms_tri"),
        mov_rm(6, 4, 24)
    ),
    A2 = xa_asm(
        xa_aead_ldq(A1, 2, 6, 0),
        add_ri(6, 8),
        mov_mr(4, 24, 6),
        mov_rm(7, 4, 32),
        mov_rr(1, 5),
        xor_rr(10, 10)
    ),
    A3 = xa_modexp_madd_loop(A2, ".Lms_t8", ".Lms_t4", ".Lms_t1c", ".Lms_t1", ".Lms_td"),
    A4 = xa_asm(
        xa_aead_stq(A3, 7, 0, 10),
        mov_rm(0, 4, 32),
        add_ri(0, 16),
        mov_mr(4, 32, 0),
        sub_ri(5, 1),
        jcc("ne", ".Lms_tri"),
        label(".Lms_dg0"),
        mov_rr(6, 12),
        mov_rr(7, 14),
        mov_rr(1, 15),
        xor_rr(10, 10),
        xor_rr(11, 11),
        label(".Lms_dg")
    ),
    A5 = xa_aead_ldq(xa_aead_ldq(xa_aead_mulx(xa_aead_ldq(A4, 2, 6, 0), 9, 0, 2), 8, 7, 0), 5, 7, 8),
    A6 = xa_asm(
        A5,
        add_rr(8, 8),
        adc_rr(5, 5),
        sbb_rr(2, 2),
        neg_r(2),
        or_rr(8, 10),
        mov_rr(10, 2),
        add_rr(11, 11),
        adc_rr(8, 0),
        adc_rr(5, 9),
        sbb_rr(11, 11)
    ),
    A7 = xa_asm(
        xa_aead_stq(xa_aead_stq(A6, 7, 0, 8), 7, 8, 5),
        add_ri(6, 8),
        add_ri(7, 16),
        sub_ri(1, 1),
        jcc("ne", ".Lms_dg")
    ),
    A8 = xa_asm(
        xa_modexp_sos_reduce(A7, ".Lms_"),
        mov_rm(12, 4, 0),
        mov_rm(0, 4, 16),
        sub_ri(0, 1),
        mov_mr(4, 16, 0),
        jcc("ne", ".Lms_cnt")
    ),
    xa_modexp_leaf_exit(A8, 40).

%% Emit `rt_mont_gather_hw(rdi = dst, rsi = tbl, rdx = idx, rcx = nlimbs) -> 1`:
%% Constant-time AVX2 linear masked gather over all 16 table entries (`idx` secret, `vzeroall` + GPR scrub).
% local
xa_rt_mont_gather_hw_onto(Acc) ->
    A0 = xa_asm(
        xa_aead_vzeroall(xa_asm(Acc, label("rt_mont_gather_hw"), push(3))),
        shl_ri(1, 3),
        mov_rr(8, 7),
        mov_rr(9, 1),
        xor_rr(0, 0),
        label(".Lmg_z")
    ),
    A1 = xa_asm(
        xa_aead_stq(A0, 8, 0, 0),
        add_ri(8, 8),
        sub_ri(9, 8),
        jcc("ne", ".Lmg_z"),
        xor_rr(8, 8),
        label(".Lmg_out"),
        mov_rr(10, 8),
        xor_rr(10, 2),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        sar_ri(10, 63),
        not_r(10)
    ),
    A2 = xa_asm(
        xa_aead_vx(xa_ecc_vmovq(A1, 3, 10), 1, 1, 2, 0, 89, 3, 3, -1),
        mov_rr(0, 7),
        mov_rr(9, 1),
        cmp_ri(9, 32),
        jcc("b", ".Lmg_1c"),
        label(".Lmg_4")
    ),
    A3 = xa_aead_yst(
        xa_aead_vpor(xa_aead_vxm(xa_aead_yld(A2, 0, 0, 0), 1, 1, 1, 3, 219, 1, 6, 0, -1), 0, 0, 1),
        0,
        0,
        0
    ),
    A4 = xa_asm(
        A3,
        add_ri(0, 32),
        add_ri(6, 32),
        sub_ri(9, 32),
        cmp_ri(9, 32),
        jcc("ae", ".Lmg_4"),
        label(".Lmg_1c"),
        cmp_ri(9, 0),
        jcc("e", ".Lmg_nx"),
        label(".Lmg_1")
    ),
    A5 = xa_aead_stq(
        xa_asm(xa_aead_ldq(xa_aead_ldq(A4, 11, 6, 0), 3, 0, 0), and_rr(11, 10), or_rr(3, 11)),
        0,
        0,
        3
    ),
    A6 = xa_asm(
        A5,
        add_ri(0, 8),
        add_ri(6, 8),
        sub_ri(9, 8),
        jcc("ne", ".Lmg_1"),
        label(".Lmg_nx"),
        add_ri(8, 1),
        cmp_ri(8, 16),
        jcc("b", ".Lmg_out")
    ),
    xa_asm(
        xa_aead_vzeroall(A6),
        pop(3),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(7, 7),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    ).

%% Emit `rt_mont_rmodn_hw(rdi = dst, rsi = mod, rdx = tmp, rcx = nlimbs) -> 1`:
%% Constant-time computation of `R mod N = 2^(64*nlimbs) mod N` via `64*nlimbs` fused x86-64 modular doublings.
% local
xa_rt_mont_rmodn_hw_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_mont_rmodn_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        mov_rr(12, 7),
        mov_rr(13, 6),
        mov_rr(14, 2),
        mov_rr(15, 1),
        xor_rr(0, 0),
        mov_rr(7, 12),
        mov_rr(1, 15),
        label(".Lmr_z")
    ),
    A1 = xa_asm(xa_aead_stq(A0, 7, 0, 0), add_ri(7, 8), sub_ri(1, 1), jcc("ne", ".Lmr_z"), mov_ri(0, 1)),
    A2 = xa_asm(
        xa_aead_stq(A1, 12, 0, 0),
        mov_rr(5, 15),
        shl_ri(5, 6),
        label(".Lmr_bit"),
        mov_rr(7, 12),
        mov_rr(6, 13),
        mov_rr(3, 14),
        mov_rr(1, 15),
        xor_rr(8, 8),
        xor_rr(9, 9),
        label(".Lmr_p1")
    ),
    A3 = xa_asm(
        xa_aead_ldq(A2, 0, 7, 0),
        mov_rr(10, 0),
        shl_ri(10, 1),
        or_rr(10, 8),
        shr_ri(0, 63),
        mov_rr(8, 0)
    ),
    A4 = xa_aead_stq(
        xa_asm(xa_modexp_sbbq_m(xa_asm(xa_aead_stq(A3, 7, 0, 10), add_rr(9, 9)), 10, 6, 0), sbb_rr(9, 9)),
        3,
        0,
        10
    ),
    A5 = xa_asm(
        A4,
        add_ri(7, 8),
        add_ri(6, 8),
        add_ri(3, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmr_p1"),
        mov_rr(0, 8),
        add_rr(9, 9)
    ),
    A6 = xa_asm(
        xa_ecc_grp1_i8(A5, 3, 0, 0),
        sbb_rr(9, 9),
        mov_rr(7, 12),
        mov_rr(3, 14),
        mov_rr(1, 15),
        label(".Lmr_p2")
    ),
    A7 = xa_asm(xa_aead_ldq(xa_aead_ldq(A6, 0, 3, 0), 2, 7, 0), xor_rr(2, 0), and_rr(2, 9), xor_rr(0, 2)),
    A8 = xa_asm(
        xa_aead_stq(A7, 7, 0, 0),
        add_ri(7, 8),
        add_ri(3, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmr_p2"),
        sub_ri(5, 1),
        jcc("ne", ".Lmr_bit")
    ),
    xa_asm(
        A8,
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(7, 7),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    ).

%% Emit `rt_modexp_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_MOD=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
%% and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
% local
xa_rt_modexp_probe_onto(Acc) ->
    xa_rt_env_cpuid_probe_onto(
        Acc,
        "rt_modexp_hw_probe",
        ".Lmep_",
        [1162431553, 1330536270, 1599555679, 1027886925],
        524576,
        1,
        3,
        0,
        0
    ).

%% True when `bytes-modexp-ct` is present in the shaken runtime routine set `rt-names`.
xa_rt_modexp_needed_p(RtNames) ->
    (not al_null(xa_sb_has_p("rt_w1d_modexp_hw_flags", RtNames))).

%% Emit the modexp CPUID probe, BMI2+ADX SOS multiply/squaring leaves, R mod N leaf, and AVX2 constant-time gather leaf.
xa_rt_modexp_x64_ir() ->
    lists:reverse(xa_rt_mont_rmodn_hw_onto(xa_rt_mont_gather_hw_onto(xa_rt_mont_sqr_hw_onto(xa_rt_mont_mul_hw_onto(xa_rt_modexp_probe_onto(nil)))))).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

