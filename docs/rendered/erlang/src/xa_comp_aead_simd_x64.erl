% [Alien pure view (erlang) | 342 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_aead_gcm_copy16/6, xa_aead_gcm_zhpow_to/2, xa_aead_gcm_zghash_k_pair/7, xa_aead_gcm_ztail11_stitched/4, xa_aead_gcm_ztail/3, xa_rt_aead_simd_needed_p/1, xa_rt_aead_simd_x64_ir/0, xa_rt_p384_x64_ir/0]).

% local
xa_simd_bytes_loop(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xa_simd_bytes_loop(al_cdr(Bs), al_cons(bytes_byte(al_car(Bs)), Acc))
    end.

% local
xa_simd_emit(Acc, Bs) ->
    xa_asm(Acc, ascii(xa_simd_bytes_loop(Bs, nil))).

% local
xa_simd_le_loop(V, N, Acc) ->
    case (N == 0) of
        true -> lists:reverse(Acc);
        false -> xa_simd_le_loop((V bsr 8), (N - 1), al_cons((V band 255), Acc))
    end.

% local
xa_simd_le(V, N) ->
    xa_simd_le_loop(V, N, nil).

% local
xa_simd_modrm(Reg, Rm) ->
    ((192 + (al_mod(Reg, 8) * 8)) + al_mod(Rm, 8)).

% local
xa_simd_memopn(Reg, Base, Disp, Sc) ->
    R = al_mod(Reg, 8),
    B = al_mod(Base, 8),
    Sib = case (B == 4) of
        true -> [36];
        false -> nil
    end,
    Sd = al_div(Disp, Sc),
    case ((Disp == 0) andalso (not (B == 5))) of
        true -> al_cons(((R * 8) + B), Sib);
        false -> case (((Sd * Sc) == Disp) andalso (Sd >= -128) andalso (Sd =< 127)) of
            true -> al_cons(((64 + (R * 8)) + B), (Sib ++ [(Sd band 255)]));
            false -> al_cons(((128 + (R * 8)) + B), (Sib ++ xa_simd_le(Disp, 4)))
        end
    end.

% local
xa_simd_memop(Reg, Base, Disp) ->
    xa_simd_memopn(Reg, Base, Disp, 1).

% local
xa_simd_rex(Reg, Rm) ->
    ((64 + case (Reg >= 8) of
    true -> 4;
    false -> 0
end) + case (Rm >= 8) of
    true -> 1;
    false -> 0
end).

% local
xa_simd_gm(Acc, Opcs, Reg, Base, Disp, Tail) ->
    Rx = ((72 + case (Reg >= 8) of
    true -> 4;
    false -> 0
end) + case (Base >= 8) of
    true -> 1;
    false -> 0
end),
    xa_simd_emit(Acc, al_cons(Rx, (Opcs ++ (xa_simd_memop(Reg, Base, Disp) ++ Tail)))).

% local
xa_simd_ldq(Acc, R, Base, Disp) ->
    xa_simd_gm(Acc, [139], R, Base, Disp, nil).

% local
xa_simd_stq(Acc, Base, Disp, R) ->
    xa_simd_gm(Acc, [137], R, Base, Disp, nil).

% local
xa_simd_addq_m(Acc, R, Base, Disp) ->
    xa_simd_gm(Acc, [3], R, Base, Disp, nil).

% local
xa_simd_adcq_m(Acc, R, Base, Disp) ->
    xa_simd_gm(Acc, [19], R, Base, Disp, nil).

% local
xa_simd_xorq_m(Acc, R, Base, Disp) ->
    xa_simd_gm(Acc, [51], R, Base, Disp, nil).

% local
xa_simd_imulq_m(Acc, R, Base, Disp) ->
    xa_simd_gm(Acc, [15, 175], R, Base, Disp, nil).

% local
xa_simd_adc_ri8(Acc, R, Imm) ->
    xa_simd_emit(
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

% local
xa_simd_store_u32s(Acc, Tmp, Off, Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            xa_simd_store_u32s(
                xa_asm(Acc, mov_ri(Tmp, al_car(Ws)), mov_mr32(4, Off, Tmp)),
                Tmp,
                (Off + 4),
                al_cdr(Ws)
            )
    end.

%% EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm).
% local
xa_simd_evp(Ll, Pp, Mm, W, V, Reg, Rm, Mem) ->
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

% local
xa_simd_ev(Acc, Ll, Pp, Mm, W, V, Opc, Reg, Rm, Imm) ->
    xa_simd_emit(
        Acc,
        (xa_simd_evp(Ll, Pp, Mm, W, V, Reg, Rm, nil) ++ [Opc | al_cons(xa_simd_modrm(Reg, Rm), case (Imm < 0) of
            true -> nil;
            false -> [Imm]
        end)])
    ).

% local
xa_simd_evm(Acc, Ll, Pp, Mm, W, V, Opc, Reg, Base, Disp, N, Imm) ->
    xa_simd_emit(
        Acc,
        (xa_simd_evp(Ll, Pp, Mm, W, V, Reg, Base, true) ++ al_cons(Opc, (xa_simd_memopn(Reg, Base, Disp, N) ++ case (Imm < 0) of
            true -> nil;
            false -> [Imm]
        end)))
    ).

%% ZMM (512-bit) EVEX helpers.
% local
xa_simd_z3(Acc, Mm, W, Opc, Dst, A, B, Imm) ->
    xa_simd_ev(Acc, 2, 1, Mm, W, A, Opc, Dst, B, Imm).

% local
xa_simd_zld(Acc, Z, Base, Disp) ->
    xa_simd_evm(Acc, 2, 2, 1, 1, 0, 111, Z, Base, Disp, 64, -1).

% local
xa_simd_zst(Acc, Base, Disp, Z) ->
    xa_simd_evm(Acc, 2, 2, 1, 1, 0, 127, Z, Base, Disp, 64, -1).

% local
xa_simd_zxor(Acc, Dst, A, B) ->
    xa_simd_z3(Acc, 1, 0, 239, Dst, A, B, -1).

% local
xa_simd_zxorm(Acc, Dst, A, Base, Disp) ->
    xa_simd_evm(Acc, 2, 1, 1, 0, A, 239, Dst, Base, Disp, 64, -1).

% local
xa_simd_zaddd(Acc, Dst, A, B) ->
    xa_simd_z3(Acc, 1, 0, 254, Dst, A, B, -1).

% local
xa_simd_zadddm(Acc, Dst, A, Base, Disp) ->
    xa_simd_evm(Acc, 2, 1, 1, 0, A, 254, Dst, Base, Disp, 64, -1).

% local
xa_simd_zprold(Acc, Dst, Src, Imm) ->
    xa_simd_ev(Acc, 2, 1, 1, 0, Dst, 114, 1, Src, Imm).

% local
xa_simd_zpshufd(Acc, Dst, Src, Imm) ->
    xa_simd_ev(Acc, 2, 1, 1, 0, 0, 112, Dst, Src, Imm).

% local
xa_simd_zshuf64(Acc, Dst, A, B, Imm) ->
    xa_simd_z3(Acc, 3, 1, 67, Dst, A, B, Imm).

% local
xa_simd_zpunpckldq(Acc, Dst, A, B) ->
    xa_simd_z3(Acc, 1, 0, 98, Dst, A, B, -1).

% local
xa_simd_zpunpckhdq(Acc, Dst, A, B) ->
    xa_simd_z3(Acc, 1, 0, 106, Dst, A, B, -1).

% local
xa_simd_zbcast(Acc, Z, Base, Disp) ->
    xa_simd_evm(Acc, 2, 1, 2, 0, 0, 90, Z, Base, Disp, 16, -1).

% local
xa_simd_zbcastd(Acc, Z, Base, Disp) ->
    xa_simd_evm(Acc, 2, 1, 2, 0, 0, 88, Z, Base, Disp, 4, -1).

% local
xa_simd_zbcastq(Acc, Z, Base, Disp) ->
    xa_simd_evm(Acc, 2, 1, 2, 1, 0, 89, Z, Base, Disp, 8, -1).

% local
xa_simd_zbcastqr(Acc, Z, X) ->
    xa_simd_ev(Acc, 2, 1, 2, 1, 0, 89, Z, X, -1).

% local
xa_simd_vmovq_rx(Acc, Gpr, X) ->
    xa_simd_ev(Acc, 0, 1, 1, 1, 0, 126, X, Gpr, -1).

% local
xa_simd_vmovq_xr(Acc, X, Gpr) ->
    xa_simd_ev(Acc, 0, 1, 1, 1, 0, 110, X, Gpr, -1).

% local
xa_simd_vmovq64(Acc, Ll, Dst, Src) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, 0, 111, Dst, Src, -1).

% local
xa_simd_vpxorq(Acc, Ll, Dst, A, B) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, A, 239, Dst, B, -1).

% local
xa_simd_pmadd52l(Acc, Ll, Dst, A, B) ->
    xa_simd_ev(Acc, Ll, 1, 2, 1, A, 180, Dst, B, -1).

% local
xa_simd_pmadd52h(Acc, Ll, Dst, A, B) ->
    xa_simd_ev(Acc, Ll, 1, 2, 1, A, 181, Dst, B, -1).

% local
xa_simd_zpmadd52lm(Acc, Dst, A, Base, Disp) ->
    xa_simd_evm(Acc, 2, 1, 2, 1, A, 180, Dst, Base, Disp, 64, -1).

% local
xa_simd_zpmadd52hm(Acc, Dst, A, Base, Disp) ->
    xa_simd_evm(Acc, 2, 1, 2, 1, A, 181, Dst, Base, Disp, 64, -1).

% local
xa_simd_zclmul(Acc, Dst, A, B, Imm) ->
    xa_simd_z3(Acc, 3, 0, 68, Dst, A, B, Imm).

% local
xa_simd_ztern(Acc, Dst, A, B, Imm) ->
    xa_simd_z3(Acc, 3, 1, 37, Dst, A, B, Imm).

% local
xa_simd_zslldq(Acc, Dst, Src, Imm) ->
    xa_simd_ev(Acc, 2, 1, 1, 0, Dst, 115, 7, Src, Imm).

% local
xa_simd_zsrldq(Acc, Dst, Src, Imm) ->
    xa_simd_ev(Acc, 2, 1, 1, 0, Dst, 115, 3, Src, Imm).

% local
xa_simd_xxor(Acc, Dst, A, B) ->
    xa_simd_ev(Acc, 0, 1, 1, 0, A, 239, Dst, B, -1).

% local
xa_simd_zaesenc(Acc, Dst, A, B, Last) ->
    xa_simd_z3(
        Acc,
        2,
        0,
        case al_truthy(Last) of
            true -> 221;
            false -> 220
        end,
        Dst,
        A,
        B,
        -1
    ).

% local
xa_simd_p5_unpckl(Acc, Dst, A, B) ->
    xa_simd_ev(Acc, 2, 1, 1, 1, A, 108, Dst, B, -1).

% local
xa_simd_p5_unpckh(Acc, Dst, A, B) ->
    xa_simd_ev(Acc, 2, 1, 1, 1, A, 109, Dst, B, -1).

% local
xa_simd_p5_mulq(Acc, Ll, Dst, A, B) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, A, 244, Dst, B, -1).

% local
xa_simd_p5_addq(Acc, Ll, Dst, A, B) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, A, 212, Dst, B, -1).

% local
xa_simd_p5_andq(Acc, Ll, Dst, A, B) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, A, 219, Dst, B, -1).

% local
xa_simd_p5_orq(Acc, Ll, Dst, A, B) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, A, 235, Dst, B, -1).

% local
xa_simd_p5_srlq(Acc, Ll, Dst, Src, Imm) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, Dst, 115, 2, Src, Imm).

% local
xa_simd_p5_sllq(Acc, Ll, Dst, Src, Imm) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, Dst, 115, 6, Src, Imm).

% local
xa_simd_xld64(Acc, X, Base, Disp) ->
    xa_simd_evm(Acc, 0, 2, 1, 1, 0, 111, X, Base, Disp, 16, -1).

% local
xa_simd_xst64(Acc, Base, Disp, X) ->
    xa_simd_evm(Acc, 0, 2, 1, 1, 0, 127, X, Base, Disp, 16, -1).

%% YMM/XMM EVEX helpers (for 4-word AVX-512VL SHA-512 and 25-lane AVX-512VL Keccak-f[1600]).
% local
xa_simd_xldq(Acc, X, Base, Disp) ->
    xa_simd_evm(Acc, 0, 2, 1, 1, 0, 126, X, Base, Disp, 8, -1).

% local
xa_simd_xstq(Acc, Base, Disp, X) ->
    xa_simd_evm(Acc, 0, 1, 1, 1, 0, 214, X, Base, Disp, 8, -1).

% local
xa_simd_xmov64(Acc, Dst, Src) ->
    xa_simd_ev(Acc, 0, 1, 1, 1, 0, 111, Dst, Src, -1).

% local
xa_simd_xxorq(Acc, Dst, A, B) ->
    xa_simd_ev(Acc, 0, 1, 1, 1, A, 239, Dst, B, -1).

% local
xa_simd_xprolq(Acc, Dst, Src, Imm) ->
    xa_simd_ev(Acc, 0, 1, 1, 1, Dst, 114, 1, Src, Imm).

% local
xa_simd_yld64(Acc, Y, Base, Disp) ->
    xa_simd_evm(Acc, 1, 2, 1, 1, 0, 111, Y, Base, Disp, 32, -1).

% local
xa_simd_yst64(Acc, Base, Disp, Y) ->
    xa_simd_evm(Acc, 1, 2, 1, 1, 0, 127, Y, Base, Disp, 32, -1).

% local
xa_simd_ypshufb(Acc, Dst, A, B) ->
    xa_simd_ev(Acc, 1, 1, 2, 0, A, 0, Dst, B, -1).

% local
xa_simd_ypaddq(Acc, Dst, A, B) ->
    xa_simd_ev(Acc, 1, 1, 1, 1, A, 212, Dst, B, -1).

% local
xa_simd_ypaddqm(Acc, Dst, A, Base, Disp) ->
    xa_simd_evm(Acc, 1, 1, 1, 1, A, 212, Dst, Base, Disp, 32, -1).

% local
xa_simd_xpaddq(Acc, Dst, A, B) ->
    xa_simd_ev(Acc, 0, 1, 1, 1, A, 212, Dst, B, -1).

% local
xa_simd_yprorq(Acc, Ll, Dst, Src, Imm) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, Dst, 114, 0, Src, Imm).

% local
xa_simd_ysrlq(Acc, Ll, Dst, Src, Imm) ->
    xa_simd_ev(Acc, Ll, 1, 1, 1, Dst, 115, 2, Src, Imm).

% local
xa_simd_ytern(Acc, Ll, Dst, A, B, Imm) ->
    xa_simd_ev(Acc, Ll, 1, 3, 1, A, 37, Dst, B, Imm).

% local
xa_simd_yalignq(Acc, Dst, A, B, Imm) ->
    xa_simd_ev(Acc, 1, 1, 3, 1, A, 3, Dst, B, Imm).

% local
xa_simd_yext128(Acc, Dst, Src, Imm) ->
    xa_simd_ev(Acc, 1, 1, 3, 1, 0, 57, Src, Dst, Imm).

% local
xa_simd_yext32x4(Acc, Dst, Src, Imm) ->
    xa_simd_ev(Acc, 1, 1, 3, 0, 0, 57, Src, Dst, Imm).

% local
xa_simd_yins128(Acc, Dst, A, B, Imm) ->
    xa_simd_ev(Acc, 1, 1, 3, 1, A, 56, Dst, B, Imm).

%% Legacy SSE AES-NI / PCLMULQDQ / BMI1 / BMI2 helpers.
% local
xa_simd_sse2(Acc, Opc2, Dst, Src) ->
    Rx = xa_simd_rex(Dst, Src),
    xa_simd_emit(
        Acc,
        (case (Rx == 64) of
            true -> [102, 15];
            false -> [102, Rx, 15]
        end ++ [Opc2, xa_simd_modrm(Dst, Src)])
    ).

% local
xa_simd_sse38(Acc, Opc3, Dst, Src) ->
    Rx = xa_simd_rex(Dst, Src),
    xa_simd_emit(
        Acc,
        (case (Rx == 64) of
            true -> [102, 15, 56];
            false -> [102, Rx, 15, 56]
        end ++ [Opc3, xa_simd_modrm(Dst, Src)])
    ).

% local
xa_simd_sse3a(Acc, Opc3, Dst, Src, Imm) ->
    Rx = xa_simd_rex(Dst, Src),
    xa_simd_emit(
        Acc,
        (case (Rx == 64) of
            true -> [102, 15, 58];
            false -> [102, Rx, 15, 58]
        end ++ [Opc3, xa_simd_modrm(Dst, Src), Imm])
    ).

% local
xa_simd_aesenc(Acc, Dst, Src) ->
    xa_simd_sse38(Acc, 220, Dst, Src).

% local
xa_simd_aesenclast(Acc, Dst, Src) ->
    xa_simd_sse38(Acc, 221, Dst, Src).

% local
xa_simd_aesimc(Acc, Dst, Src) ->
    xa_simd_sse38(Acc, 219, Dst, Src).

% local
xa_simd_aesdec(Acc, Dst, Src) ->
    xa_simd_sse38(Acc, 222, Dst, Src).

% local
xa_simd_aesdeclast(Acc, Dst, Src) ->
    xa_simd_sse38(Acc, 223, Dst, Src).

% local
xa_simd_aeskeygen(Acc, Dst, Src, Imm) ->
    xa_simd_sse3a(Acc, 223, Dst, Src, Imm).

% local
xa_simd_pclmul(Acc, Dst, Src, Imm) ->
    xa_simd_sse3a(Acc, 68, Dst, Src, Imm).

% local
xa_simd_pslldq(Acc, Dst, Imm) ->
    Rx = xa_simd_rex(0, Dst),
    xa_simd_emit(
        Acc,
        (case (Rx == 64) of
            true -> [102, 15];
            false -> [102, Rx, 15]
        end ++ [115, xa_simd_modrm(7, Dst), Imm])
    ).

% local
xa_simd_pand(Acc, Dst, Src) ->
    xa_simd_sse2(Acc, 219, Dst, Src).

% local
xa_simd_por(Acc, Dst, Src) ->
    xa_simd_sse2(Acc, 235, Dst, Src).

% local
xa_simd_punpcklqdq(Acc, Dst, Src) ->
    xa_simd_sse2(Acc, 108, Dst, Src).

% local
xa_simd_paddd(Acc, Dst, Src) ->
    xa_simd_sse2(Acc, 254, Dst, Src).

% local
xa_simd_rorx(Acc, Dst, Src, Imm) ->
    xa_simd_emit(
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
            xa_simd_modrm(Dst, Src),
            Imm
        ]
    ).

% local
xa_simd_andn(Acc, Dst, A, B) ->
    xa_simd_emit(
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
            xa_simd_modrm(Dst, B)
        ]
    ).

% local
xa_simd_mulx(Acc, Hi, Lo, Src) ->
    xa_simd_emit(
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
            xa_simd_modrm(Hi, Src)
        ]
    ).

% local
xa_simd_mulx_m(Acc, Hi, Lo, Base, Disp) ->
    xa_simd_emit(
        Acc,
        [196 | [(((case (Hi >= 8) of
            true -> 0;
            false -> 128
        end + 64) + case (Base >= 8) of
            true -> 0;
            false -> 32
        end) + 2) | [((128 + ((15 - Lo) * 8)) + 3) | al_cons(246, xa_simd_memop(Hi, Base, Disp))]]]
    ).

% local
xa_simd_vzeroall(Acc) ->
    xa_simd_emit(Acc, [197, 252, 119]).

% local
xa_simd_vzeroupper(Acc) ->
    xa_simd_emit(Acc, [197, 248, 119]).

% local
xa_simd_zero_hi_zmms(Acc, I, End) ->
    case (I > End) of
        true -> Acc;
        false -> xa_simd_zero_hi_zmms(xa_simd_zxor(Acc, I, I, I), (I + 1), End)
    end.

% local
xa_simd_wipe64(Acc, Off, N) ->
    case (N == 0) of
        true -> Acc;
        false -> xa_simd_wipe64(xa_simd_zst(Acc, 4, Off, 0), (Off + 64), (N - 1))
    end.

% local
xa_simd_wipe16(Acc, Off, N) ->
    case (N == 0) of
        true -> Acc;
        false -> xa_simd_wipe16(xa_asm(Acc, movdqu_mx(4, Off, 1)), (Off + 16), (N - 1))
    end.

% local
xa_simd_zero_xmms(Acc, I) ->
    case (I > 15) of
        true -> Acc;
        false -> xa_simd_zero_xmms(xa_asm(Acc, pxor_xx(I, I)), (I + 1))
    end.

%% Accumulate 5-term Poly1305 dot product into `dst` (clobbers 29).
% local
xa_simd_p5_dot(Acc, Ll, Dst, B0, B1, B2, B3, B4) ->
    A0 = xa_simd_p5_mulq(Acc, Ll, Dst, 0, B0),
    A1 = xa_simd_p5_addq(xa_simd_p5_mulq(A0, Ll, 29, 1, B1), Ll, Dst, Dst, 29),
    A2 = xa_simd_p5_addq(xa_simd_p5_mulq(A1, Ll, 29, 2, B2), Ll, Dst, Dst, 29),
    A3 = xa_simd_p5_addq(xa_simd_p5_mulq(A2, Ll, 29, 3, B3), Ll, Dst, Dst, 29),
    xa_simd_p5_addq(xa_simd_p5_mulq(A3, Ll, 29, 4, B4), Ll, Dst, Dst, 29).

%% Multiply 5-limb radix-2^26 H (regs 0..4) by R (regs 5..9) and S=5*R[1..4] (regs 10..13), mask 0x3FFFFFF in 14.
%% Works identically at ll=0 (scalar XMM r^k setup) and ll=2 (8-way ZMM bulk). Clobbers 24..29.
% local
xa_simd_p5_mul(Acc, Ll) ->
    A0 = xa_simd_p5_dot(Acc, Ll, 24, 5, 13, 12, 11, 10),
    A1 = xa_simd_p5_dot(A0, Ll, 25, 6, 5, 13, 12, 11),
    A2 = xa_simd_p5_dot(A1, Ll, 26, 7, 6, 5, 13, 12),
    A3 = xa_simd_p5_dot(A2, Ll, 27, 8, 7, 6, 5, 13),
    A4 = xa_simd_p5_dot(A3, Ll, 28, 9, 8, 7, 6, 5),
    A5 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(A4, Ll, 29, 24, 26), Ll, 0, 24, 14), Ll, 25, 25, 29),
    A6 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(A5, Ll, 29, 25, 26), Ll, 1, 25, 14), Ll, 26, 26, 29),
    A7 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(A6, Ll, 29, 26, 26), Ll, 2, 26, 14), Ll, 27, 27, 29),
    A8 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(A7, Ll, 29, 27, 26), Ll, 3, 27, 14), Ll, 28, 28, 29),
    A9 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(A8, Ll, 29, 28, 26), Ll, 4, 28, 14), Ll, 0, 0, 29),
    A10 = xa_simd_p5_addq(xa_simd_p5_sllq(A9, Ll, 29, 29, 2), Ll, 0, 0, 29),
    xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(A10, Ll, 29, 0, 26), Ll, 0, 0, 14), Ll, 1, 1, 29).

%% Unpack 8 x 16-byte ciphertext blocks at [rcx + 0..127] (advancing rcx += 128) in lane order (0,4,1,5,2,6,3,7)
%% and add them (+2^128 pad bit in zmm15) into ZMM limbs 0..4 (clobbers 24, 25, 29, 30).
% local
xa_simd_p5_addchunk(Acc) ->
    A0 = xa_simd_p5_unpckh(
        xa_simd_p5_unpckl(xa_simd_zld(xa_simd_zld(Acc, 24, 1, 0), 25, 1, 64), 29, 24, 25),
        30,
        24,
        25
    ),
    A1 = xa_simd_p5_addq(xa_simd_p5_andq(A0, 2, 24, 29, 14), 2, 0, 0, 24),
    A2 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(A1, 2, 24, 29, 26), 2, 24, 24, 14), 2, 1, 1, 24),
    A3 = xa_simd_p5_addq(
        xa_simd_p5_andq(
            xa_simd_p5_orq(xa_simd_p5_sllq(xa_simd_p5_srlq(A2, 2, 24, 29, 52), 2, 25, 30, 12), 2, 24, 24, 25),
            2,
            24,
            24,
            14
        ),
        2,
        2,
        2,
        24
    ),
    A4 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(A3, 2, 24, 30, 14), 2, 24, 24, 14), 2, 3, 3, 24),
    A5 = xa_simd_p5_addq(xa_simd_p5_orq(xa_simd_p5_srlq(A4, 2, 24, 30, 40), 2, 24, 24, 15), 2, 4, 4, 24),
    xa_asm(A5, add_ri(1, 128)).

%% Store low 64 bits of xmm(li) (li=0..4) into lane `ln` of R_comb ([rsp+1536+64*li+8*ln]) and 5x into S_comb (li>=1).
% local
xa_simd_p5_stlane(Acc, Li, Ln) ->
    case (Li > 4) of
        true -> Acc;
        false ->
            A0 = xa_asm(
                xa_simd_xst64(Acc, 4, 2720, Li),
                mov_rm(0, 4, 2720),
                mov_mr(4, ((1536 + (64 * Li)) + (8 * Ln)), 0)
            ),
            A1 = case (Li > 0) of
                true ->
                    xa_asm(
                        A0,
                        mov_rr(8, 0),
                        shl_ri(8, 2),
                        add_rr(8, 0),
                        mov_mr(4, ((1856 + (64 * (Li - 1))) + (8 * Ln)), 8)
                    );
                false -> A0
            end,
            xa_simd_p5_stlane(A1, (Li + 1), Ln)
    end.

%% Precompute r^1..r^8 into R_comb/S_comb (lanes 7,5,3,1,6,4,2,0 for k=1..8) and broadcast r^8 into R8/S8.
% local
xa_simd_p5_pows(Acc, Lanes) ->
    Ln = al_car(Lanes),
    A0 = xa_simd_p5_stlane(Acc, 0, Ln),
    case al_null(al_cdr(Lanes)) of
        true ->
            B0 = xa_simd_p5_bcast_r8(A0, 0),
            B1 = xa_simd_p5_bcast_s8(B0, 1),
            B1;
        false -> xa_simd_p5_pows(xa_simd_p5_mul(A0, 0), al_cdr(Lanes))
    end.

% local
xa_simd_p5_bcast_r8(Acc, Li) ->
    case (Li > 4) of
        true -> Acc;
        false ->
            A0 = xa_asm(xa_simd_xst64(Acc, 4, 2720, Li), mov_rm(0, 4, 2720), mov_mr(4, 2728, 0)),
            A1 = xa_simd_zst(xa_simd_zbcast(A0, 24, 4, 2720), 4, (2112 + (64 * Li)), 24),
            xa_simd_p5_bcast_r8(A1, (Li + 1))
    end.

% local
xa_simd_p5_bcast_s8(Acc, Li) ->
    case (Li > 4) of
        true -> Acc;
        false ->
            A0 = xa_asm(
                xa_simd_xst64(Acc, 4, 2720, Li),
                mov_rm(0, 4, 2720),
                mov_rr(8, 0),
                shl_ri(8, 2),
                add_rr(8, 0),
                mov_mr(4, 2720, 8),
                mov_mr(4, 2728, 8)
            ),
            A1 = xa_simd_zst(xa_simd_zbcast(A0, 24, 4, 2720), 4, (2432 + (64 * (Li - 1))), 24),
            xa_simd_p5_bcast_s8(A1, (Li + 1))
    end.

%% Initialize 8-way Poly1305 tables (R_comb, S_comb, R8, S8) + constants M26/PAD24, unpack scalar h_aad into H lane 0.
% local
xa_simd_p5_init(Acc) ->
    A0 = xa_simd_xld64(
        xa_asm(
            Acc,
            mov_ri(10, 67108863),
            mov_rr(0, 11),
            and_rr(0, 10),
            mov_mr(4, 1168, 0),
            mov_rr(0, 11),
            shr_ri(0, 26),
            and_rr(0, 10),
            mov_mr(4, 1176, 0),
            mov_rm(8, 4, 1064),
            mov_rr(0, 11),
            shr_ri(0, 52),
            mov_rr(9, 8),
            shl_ri(9, 12),
            or_rr(0, 9),
            and_rr(0, 10),
            mov_mr(4, 1184, 0),
            mov_rr(0, 8),
            shr_ri(0, 14),
            and_rr(0, 10),
            mov_mr(4, 1192, 0),
            mov_rr(0, 8),
            shr_ri(0, 40),
            mov_mr(4, 1200, 0),
            mov_mr(4, 2688, 10),
            mov_mr(4, 2696, 10),
            mov_ri(0, 16777216),
            mov_mr(4, 2704, 0),
            mov_mr(4, 2712, 0)
        ),
        14,
        4,
        2688
    ),
    A1 = xa_simd_p5_ld_r1(A0, 0),
    A2 = xa_simd_p5_pows(A1, [7, 5, 3, 1, 6, 4, 2, 0]),
    A3 = xa_simd_wipe64(xa_simd_zxor(A2, 0, 0, 0), 1216, 5),
    A4 = xa_asm(
        A3,
        mov_ri(10, 67108863),
        mov_rr(0, 14),
        and_rr(0, 10),
        mov_mr(4, 1216, 0),
        mov_rr(0, 14),
        shr_ri(0, 26),
        and_rr(0, 10),
        mov_mr(4, 1280, 0),
        mov_rr(0, 14),
        shr_ri(0, 52),
        mov_rr(9, 3),
        shl_ri(9, 12),
        or_rr(0, 9),
        and_rr(0, 10),
        mov_mr(4, 1344, 0),
        mov_rr(0, 3),
        shr_ri(0, 14),
        and_rr(0, 10),
        mov_mr(4, 1408, 0),
        mov_rr(0, 3),
        shr_ri(0, 40),
        mov_rr(9, 5),
        shl_ri(9, 24),
        or_rr(0, 9),
        mov_mr(4, 1472, 0)
    ),
    A4.

% local
xa_simd_p5_ld_r1(Acc, Li) ->
    case (Li > 4) of
        true -> Acc;
        false ->
            A0 = xa_simd_xld64(
                xa_simd_xld64(
                    xa_asm(Acc, mov_rm(0, 4, (1168 + (8 * Li))), mov_mr(4, 2720, 0), xor_rr(8, 8), mov_mr(4, 2728, 8)),
                    Li,
                    4,
                    2720
                ),
                (Li + 5),
                4,
                2720
            ),
            A1 = case (Li > 0) of
                true -> xa_simd_p5_addq(xa_simd_p5_sllq(A0, 0, (Li + 9), Li, 2), 0, (Li + 9), (Li + 9), Li);
                false -> A0
            end,
            xa_simd_p5_ld_r1(A1, (Li + 1))
    end.

%% Load ZMM Poly1305 state (H in 0..4, R in 5..9, S in 10..13, M26 in 14, PAD24 in 15) from stack offsets `roff`/`soff`.
% local
xa_simd_p5_load_state(Acc, Roff, Soff) ->
    A0 = xa_simd_zld(
        xa_simd_zld(
            xa_simd_zld(xa_simd_zld(xa_simd_zld(Acc, 0, 4, 1216), 1, 4, 1280), 2, 4, 1344),
            3,
            4,
            1408
        ),
        4,
        4,
        1472
    ),
    A1 = xa_simd_zld(
        xa_simd_zld(
            xa_simd_zld(xa_simd_zld(xa_simd_zld(A0, 5, 4, Roff), 6, 4, (Roff + 64)), 7, 4, (Roff + 128)),
            8,
            4,
            (Roff + 192)
        ),
        9,
        4,
        (Roff + 256)
    ),
    A2 = xa_simd_zld(
        xa_simd_zld(xa_simd_zld(xa_simd_zld(A1, 10, 4, Soff), 11, 4, (Soff + 64)), 12, 4, (Soff + 128)),
        13,
        4,
        (Soff + 192)
    ),
    xa_simd_zbcast(xa_simd_zbcast(A2, 14, 4, 2688), 15, 4, 2704).

% local
xa_simd_p5_store_h(Acc) ->
    xa_simd_zst(
        xa_simd_zst(
            xa_simd_zst(xa_simd_zst(xa_simd_zst(Acc, 4, 1216, 0), 4, 1280, 1), 4, 1344, 2),
            4,
            1408,
            3
        ),
        4,
        1472,
        4
    ).

%% Run `cnt` iterations of `H = mul5(H, R8) + chunk` (each chunk = 128 B).
% local
xa_simd_p5_steps(Acc, Cnt) ->
    case (Cnt == 0) of
        true -> Acc;
        false -> xa_simd_p5_steps(xa_simd_p5_addchunk(xa_simd_p5_mul(Acc, 2)), (Cnt - 1))
    end.

%% Horizontally sum all 8 qwords of zmm(li) (li=0..4) and store low 64 bits to [rsp + 1168 + 8*li] (uses 24).
% local
xa_simd_p5_hsum(Acc, Li) ->
    case (Li > 4) of
        true -> Acc;
        false ->
            A0 = xa_simd_p5_addq(xa_simd_zshuf64(Acc, 24, Li, Li, 238), 2, Li, Li, 24),
            A1 = xa_simd_p5_addq(xa_simd_zshuf64(A0, 24, Li, Li, 85), 2, Li, Li, 24),
            A2 = xa_simd_p5_addq(xa_simd_zpshufd(A1, 24, Li, 78), 2, Li, Li, 24),
            A3 = xa_asm(xa_simd_xst64(A2, 4, 2720, Li), mov_rm(0, 4, 2720), mov_mr(4, (1168 + (8 * Li)), 0)),
            xa_simd_p5_hsum(A3, (Li + 1))
    end.

%% Finalize 8-way ZMM Poly1305: multiply H by R_comb, horizontal sum, carry-propagate 5 limbs -> scalar (r14, rbx=3, rbp=5).
% local
xa_simd_p5_finish(Acc) ->
    A0 = xa_simd_p5_hsum(xa_simd_p5_mul(xa_simd_p5_load_state(Acc, 1536, 1856), 2), 0),
    xa_asm(
        A0,
        mov_rm(8, 4, 1168),
        mov_rm(9, 4, 1176),
        mov_rm(10, 4, 1184),
        mov_rm(2, 4, 1192),
        mov_rm(0, 4, 1200),
        mov_ri(14, 67108863),
        mov_rr(3, 8),
        shr_ri(3, 26),
        and_rr(8, 14),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 26),
        and_rr(9, 14),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 26),
        and_rr(10, 14),
        add_rr(2, 3),
        mov_rr(3, 2),
        shr_ri(3, 26),
        and_rr(2, 14),
        add_rr(0, 3),
        mov_rr(3, 0),
        shr_ri(3, 26),
        and_rr(0, 14),
        add_rr(8, 3),
        shl_ri(3, 2),
        add_rr(8, 3),
        mov_rr(3, 8),
        shr_ri(3, 26),
        and_rr(8, 14),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 26),
        and_rr(9, 14),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 26),
        and_rr(10, 14),
        add_rr(2, 3),
        mov_rr(3, 2),
        shr_ri(3, 26),
        and_rr(2, 14),
        add_rr(0, 3),
        mov_rr(14, 9),
        shl_ri(14, 26),
        or_rr(14, 8),
        mov_rr(3, 10),
        shl_ri(3, 52),
        or_rr(14, 3),
        mov_rr(3, 10),
        shr_ri(3, 12),
        shl_ri(2, 14),
        or_rr(3, 2),
        mov_rr(5, 0),
        shl_ri(5, 40),
        or_rr(3, 5),
        mov_rr(5, 0),
        shr_ri(5, 24)
    ).

% local
xa_simd_poly_blk(Acc, Base, Disp) ->
    A0 = xa_simd_adc_ri8(xa_simd_adcq_m(xa_simd_addq_m(Acc, 14, Base, Disp), 3, Base, (Disp + 8)), 5, 1),
    A1 = xa_simd_mulx_m(xa_simd_mulx(xa_asm(A0, mov_rr(2, 14)), 8, 14, 11), 10, 9, 4, 1064),
    A2 = xa_simd_mulx_m(xa_asm(A1, mov_rr(2, 3)), 3, 0, 4, 1072),
    A3 = xa_asm(xa_simd_mulx(xa_asm(A2, add_rr(14, 0), adc_rr(8, 3)), 3, 0, 11), add_rr(9, 0), adc_rr(10, 3)),
    A4 = xa_simd_adc_ri8(
        xa_asm(xa_simd_imulq_m(xa_asm(A3, mov_rr(3, 5)), 3, 4, 1072), add_rr(9, 3), mov_rr(3, 8)),
        10,
        0
    ),
    xa_simd_adc_ri8(
        xa_simd_adc_ri8(
            xa_asm(
                A4,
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

% local
xa_simd_poly_buf(Acc, P) ->
    A0 = xa_asm(Acc, label((P ++ "_16")), cmp_ri(6, 16), jcc("b", (P ++ "_rem"))),
    A1 = xa_asm(
        xa_simd_poly_blk(A0, 1, 0),
        add_ri(1, 16),
        sub_ri(6, 16),
        jmp((P ++ "_16")),
        label((P ++ "_rem")),
        cmp_ri(6, 0),
        jcc("e", (P ++ "_done")),
        xor_rr(0, 0)
    ),
    A2 = xa_asm(
        xa_simd_stq(xa_simd_stq(A1, 4, 1024, 0), 4, 1032, 0),
        xor_rr(7, 7),
        label((P ++ "_cp")),
        movzx_rm8(0, 1, 0),
        mov_rr(8, 4),
        add_ri(8, 1024),
        add_rr(8, 7),
        mov_mr8(8, 0, 0),
        add_ri(1, 1),
        add_ri(7, 1),
        cmp_rr(7, 6),
        jcc("b", (P ++ "_cp"))
    ),
    xa_asm(xa_simd_poly_blk(A2, 4, 1024), label((P ++ "_done"))).

% local
xa_simd_cc16_ad(Acc, Rot) ->
    A0 = xa_simd_zaddd(
        xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(Acc, 0, 0, 1), 4, 4, 5), 8, 8, 9),
        12,
        12,
        13
    ),
    A1 = xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(A0, 3, 3, 0), 7, 7, 4), 11, 11, 8), 15, 15, 12),
    xa_simd_zprold(
        xa_simd_zprold(xa_simd_zprold(xa_simd_zprold(A1, 3, 3, Rot), 7, 7, Rot), 11, 11, Rot),
        15,
        15,
        Rot
    ).

% local
xa_simd_cc16_cb(Acc, Rot) ->
    A0 = xa_simd_zaddd(
        xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(Acc, 2, 2, 3), 6, 6, 7), 10, 10, 11),
        14,
        14,
        15
    ),
    A1 = xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(A0, 1, 1, 2), 5, 5, 6), 9, 9, 10), 13, 13, 14),
    xa_simd_zprold(
        xa_simd_zprold(xa_simd_zprold(xa_simd_zprold(A1, 1, 1, Rot), 5, 5, Rot), 9, 9, Rot),
        13,
        13,
        Rot
    ).

% local
xa_simd_cc16_shuf(Acc, Ib, Ic, Id) ->
    A0 = xa_simd_zpshufd(
        xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(Acc, 1, 1, Ib), 5, 5, Ib), 9, 9, Ib),
        13,
        13,
        Ib
    ),
    A1 = xa_simd_zpshufd(
        xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(A0, 2, 2, Ic), 6, 6, Ic), 10, 10, Ic),
        14,
        14,
        Ic
    ),
    xa_simd_zpshufd(
        xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(A1, 3, 3, Id), 7, 7, Id), 11, 11, Id),
        15,
        15,
        Id
    ).

%% Pure 16-block ZMM ChaCha20 double round (full 4-IPC vector speed, zero scalar stalls).
% local
xa_simd_cc16_dround(Acc) ->
    A0 = xa_simd_cc16_cb(xa_simd_cc16_ad(Acc, 16), 12),
    A1 = xa_simd_cc16_cb(xa_simd_cc16_ad(A0, 8), 7),
    A2 = xa_simd_cc16_cb(xa_simd_cc16_ad(xa_simd_cc16_shuf(A1, 57, 78, 147), 16), 12),
    A3 = xa_simd_cc16_cb(xa_simd_cc16_ad(A2, 8), 7),
    xa_simd_cc16_shuf(A3, 147, 78, 57).

%% Feed-forward + 4x4 128-bit transpose of group `g` (4 blocks = 256 B) using zmm24..27; XOR into [rdi] or store tail.
% local
xa_simd_cc16_out(Acc, G, Ks) ->
    A = (4 * G),
    B = (A + 1),
    C = (A + 2),
    D = (A + 3),
    Off = (256 * G),
    A0 = xa_simd_zaddd(
        xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(Acc, A, A, 16), B, B, 17), C, C, 18),
        D,
        D,
        (19 + G)
    ),
    A1 = xa_simd_zshuf64(
        xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(A0, 24, A, B, 68), 25, A, B, 238), 26, C, D, 68),
        27,
        C,
        D,
        238
    ),
    A2 = xa_simd_zshuf64(
        xa_simd_zshuf64(
            xa_simd_zshuf64(xa_simd_zshuf64(A1, A, 24, 26, 136), B, 24, 26, 221),
            C,
            25,
            27,
            136
        ),
        D,
        25,
        27,
        221
    ),
    case al_truthy(Ks) of
        true ->
            xa_simd_zst(
                xa_simd_zst(xa_simd_zst(xa_simd_zst(A2, 4, Off, A), 4, (Off + 64), B), 4, (Off + 128), C),
                4,
                (Off + 192),
                D
            );
        false ->
            X0 = xa_simd_zst(xa_simd_zxorm(A2, A, A, 6, Off), 7, Off, A),
            X1 = xa_simd_zst(xa_simd_zxorm(X0, B, B, 6, (Off + 64)), 7, (Off + 64), B),
            X2 = xa_simd_zst(xa_simd_zxorm(X1, C, C, 6, (Off + 128)), 7, (Off + 128), C),
            xa_simd_zst(xa_simd_zxorm(X2, D, D, 6, (Off + 192)), 7, (Off + 192), D)
    end.

%% Load 16 blocks from zmm16..22, run 10 double rounds, output, step zmm19..22 += zmm23.
% local
xa_simd_cc16_batch(Acc, P, Ks) ->
    A4 = xa_simd_cc16_dround(xa_asm(xa_simd_stq(xa_asm(xa_simd_cc16_ld(Acc), mov_ri(0, 10)), 4, 1088, 0), label((P ++ "_r")))),
    A5 = xa_simd_stq(xa_asm(xa_simd_ldq(A4, 0, 4, 1088), sub_ri(0, 1)), 4, 1088, 0),
    xa_simd_cc16_fin(xa_asm(A5, jcc("ne", (P ++ "_r"))), Ks).

%% Load the 16 horizontal blocks zmm0..15 from rows zmm16..22 (zmm27 = 0).
% local
xa_simd_cc16_ld(Acc) ->
    A0 = xa_simd_zxor(
        xa_simd_zxor(
            xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(Acc, 27, 27, 27), 0, 16, 27), 1, 17, 27),
            2,
            18,
            27
        ),
        3,
        19,
        27
    ),
    A1 = xa_simd_zxor(
        xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(A0, 4, 16, 27), 5, 17, 27), 6, 18, 27),
        7,
        20,
        27
    ),
    A2 = xa_simd_zxor(
        xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(A1, 8, 16, 27), 9, 17, 27), 10, 18, 27),
        11,
        21,
        27
    ),
    xa_simd_zxor(
        xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(A2, 12, 16, 27), 13, 17, 27), 14, 18, 27),
        15,
        22,
        27
    ).

%% Output the 16 blocks (per `ks`) and step the row-3 counters zmm19..22 by 16.
% local
xa_simd_cc16_fin(Acc, Ks) ->
    A8 = xa_simd_cc16_out(
        xa_simd_cc16_out(xa_simd_cc16_out(xa_simd_cc16_out(Acc, 0, Ks), 1, Ks), 2, Ks),
        3,
        Ks
    ),
    xa_simd_zaddd(
        xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(A8, 19, 19, 23), 20, 20, 23), 21, 21, 23),
        22,
        22,
        23
    ).

%% Horizontal 16-block batch (label prefix `p`) stitched 1:1 with the GPR block-0 double rounds (block 0 at
%% [rsp + 1104..1135]), then the output per `ks` (XOR [rsi] -> [rdi] from the reloaded ctx pointers when nil).
% local
xa_simd_cc16_batch_g1(Acc, P, Ks) ->
    A0 = xa_asm(xa_simd_g1_init(xa_simd_cc16_ld(Acc), 1056, 1104), label((P ++ "_r"))),
    A1 = xa_simd_merge2(
        A0,
        lists:reverse(xa_simd_g1_dround(nil, 1104)),
        lists:reverse(xa_simd_cc16_dround(nil))
    ),
    A2 = xa_simd_g1_fin(xa_asm(xa_simd_gm(A1, [131], 5, 4, 1152, [1]), jcc("ne", (P ++ "_r"))), 1056, 1104),
    xa_simd_cc16_fin(
        case al_truthy(Ks) of
            true -> A2;
            false -> xa_asm(A2, mov_rm(6, 7, 32), mov_rm(7, 7, 48))
        end,
        Ks
    ).

%% Poly1305 key from block 0 at [rsp + 1104], then the AAD pass (label prefix `p`) with rsi/rdi saved around it and
%% rcx back at the ciphertext base (H_aad left in r14/rbx/rbp).
% local
xa_simd_cc16_otk_aad(Acc, P) ->
    A1 = xa_asm(
        xa_simd_stq(xa_simd_stq(xa_simd_cc16_otk(Acc, 4, 1104), 4, 1104, 6), 4, 1112, 7),
        mov_rm(0, 4, 1056),
        mov_rm(1, 0, 16),
        mov_rm(6, 0, 24)
    ),
    xa_asm(xa_simd_poly_buf(A1, P), mov_rm(6, 4, 1104), mov_rm(7, 4, 1112), mov_rm(1, 4, 1096)).

%% One ChaCha20 step `x += y; z ^= x; z <<<= n` for each quarter round (a b c d GPRs) in `qs`, with x, y, z the words at
%% positions i, j, k (64-bit add/xor; the 32-bit rotate zero-extends, so only the low 32 bits of a word matter).
% local
xa_simd_g1_step(Acc, Qs, I, J, K, N) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Acc;
        false ->
            X = al_nth(I, al_car(Qs)),
            Y = al_nth(J, al_car(Qs)),
            Z = al_nth(K, al_car(Qs)),
            xa_simd_g1_step(
                xa_asm(Acc, add_rr(X, Y), xor_rr(Z, X), ror_ri32(Z, (32 - N))),
                al_cdr(Qs),
                I,
                J,
                K,
                N
            )
    end.

%% The 4 steps of the quarter rounds `qs`, interleaved step by step.
% local
xa_simd_g1_qr(Acc, Qs) ->
    xa_simd_g1_step(
        xa_simd_g1_step(
            xa_simd_g1_step(xa_simd_g1_step(Acc, Qs, 0, 1, 3, 16), Qs, 2, 3, 1, 12),
            Qs,
            0,
            1,
            3,
            8
        ),
        Qs,
        2,
        3,
        1,
        7
    ).

%% GPR ChaCha20 block 0 of (key = [[ctx]] 32 B, nonce = [[ctx + 8]] 12 B), ctx at [rsp + cslot]: x0..x9 and x12..x15
%% are pinned to the 14 GPRs below and x10/x11 share r11, swapping through [rsp + off + 32/40], so 4 independent
%% quarter-round chains run with 1-cycle rotates (a 1-block SIMD layout is latency-bound behind its row shuffles).
%% Prologue: saves r12, r13, r15 at [rsp + off + 56..79], round counter 10 at [rsp + off + 48], loads the state.
% local
xa_simd_g1_init(Acc, Cslot, Off) ->
    xa_asm(
        Acc,
        mov_mr(4, (Off + 56), 12),
        mov_mr(4, (Off + 64), 13),
        mov_mr(4, (Off + 72), 15),
        mov_ri(0, 10),
        mov_mr(4, (Off + 48), 0),
        mov_rm(12, 4, Cslot),
        mov_rm(13, 12, 8),
        mov_rm(12, 12, 0),
        mov_rm32(5, 12, 0),
        mov_rm32(6, 12, 4),
        mov_rm32(7, 12, 8),
        mov_rm32(8, 12, 12),
        mov_rm32(9, 12, 16),
        mov_rm32(10, 12, 20),
        mov_rm32(11, 12, 24),
        mov_rm32(0, 12, 28),
        mov_mr(4, (Off + 40), 0),
        mov_rm32(15, 13, 8),
        mov_rm32(14, 13, 4),
        mov_rm32(13, 13, 0),
        xor_rr32(12, 12),
        mov_ri(0, 1634760805),
        mov_ri(1, 857760878),
        mov_ri(2, 2036477234),
        mov_ri(3, 1797285236)
    ).

%% One GPR double round (column quarter rounds, x10 -> x11 swap, diagonal quarter rounds, x11 -> x10 swap).
% local
xa_simd_g1_dround(Acc, Off) ->
    A1 = xa_asm(
        xa_simd_g1_qr(Acc, [[0, 5, 9, 12], [1, 6, 10, 13], [2, 7, 11, 14]]),
        mov_mr(4, (Off + 32), 11),
        mov_rm(11, 4, (Off + 40))
    ),
    A2 = xa_simd_g1_qr(xa_simd_g1_qr(A1, [[3, 8, 11, 15]]), [[1, 7, 11, 12], [2, 8, 9, 13], [3, 5, 10, 14]]),
    xa_simd_g1_qr(xa_asm(A2, mov_mr(4, (Off + 40), 11), mov_rm(11, 4, (Off + 32))), [[0, 6, 11, 15]]).

%% Epilogue: feed-forward words 0..7 and store them (the Poly1305 one-time key r || s) at [rsp + off .. off + 31],
%% scrub the other GPRs, restore r12, r13, r15 and reload rdi = ctx.
% local
xa_simd_g1_fin(Acc, Cslot, Off) ->
    xa_asm(
        Acc,
        add_ri(0, 1634760805),
        add_ri(1, 857760878),
        add_ri(2, 2036477234),
        add_ri(3, 1797285236),
        mov_rm(9, 4, Cslot),
        mov_rm(9, 9, 0),
        mov_rm32(10, 9, 0),
        add_rr(5, 10),
        mov_rm32(10, 9, 4),
        add_rr(6, 10),
        mov_rm32(10, 9, 8),
        add_rr(7, 10),
        mov_rm32(10, 9, 12),
        add_rr(8, 10),
        mov_mr32(4, Off, 0),
        mov_mr32(4, (Off + 4), 1),
        mov_mr32(4, (Off + 8), 2),
        mov_mr32(4, (Off + 12), 3),
        mov_mr32(4, (Off + 16), 5),
        mov_mr32(4, (Off + 20), 6),
        mov_mr32(4, (Off + 24), 7),
        mov_mr32(4, (Off + 28), 8),
        xor_rr(0, 0),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(3, 3),
        xor_rr(5, 5),
        xor_rr(6, 6),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        xor_rr(14, 14),
        mov_rm(12, 4, (Off + 56)),
        mov_rm(13, 4, (Off + 64)),
        mov_rm(15, 4, (Off + 72)),
        mov_rm(7, 4, Cslot)
    ).

%% Alternate the instruction lists `r` and `v` one by one onto `acc` (stitching independent GPR and ZMM chains).
% local
xa_simd_merge2(Acc, R, V) ->
    case ((R =:= nil orelse R =:= []) andalso (V =:= nil orelse V =:= [])) of
        true -> Acc;
        false -> case (R =:= nil orelse R =:= []) of
            true -> xa_simd_merge2(al_cons(al_car(V), Acc), R, al_cdr(V));
            false -> case (V =:= nil orelse V =:= []) of
                true -> xa_simd_merge2(al_cons(al_car(R), Acc), al_cdr(R), V);
                false -> xa_simd_merge2([al_car(V) | al_cons(al_car(R), Acc)], al_cdr(R), al_cdr(V))
            end
        end
    end.

%% AVX2 leaf, 449..511 bytes or any open above 448 bytes (.Lcc_mb): the keystream batch (blocks 1..8 at
%% [rsp + 384..895]) stitched with the GPR block 0, whose key is taken before the keystream store overwrites
%% [rsp + 384], then the AAD and the payload (.Lcc_tgo).
% local
xa_simd_cc8_mid(Acc) ->
    A0 = xa_asm(xa_simd_g1_init(xa_aead_cc8_ld(xa_asm(Acc, label(".Lcc_mb"))), 912, 384), label(".Lcc_mb_r")),
    A1 = xa_simd_merge2(
        A0,
        lists:reverse(xa_simd_g1_dround(nil, 384)),
        lists:reverse(xa_aead_cc8_dround(nil, nil, nil))
    ),
    A2 = xa_simd_g1_fin(xa_asm(xa_simd_gm(A1, [131], 5, 4, 432, [1]), jcc("ne", ".Lcc_mb_r")), 912, 384),
    xa_asm(
        xa_aead_cc8_aad(xa_aead_cc8_fin(xa_aead_cc8_poly_key(A2, 384), true), ".Lcc_maad"),
        jmp(".Lcc_tgo")
    ).

%% XOR 16 x 32 bytes at [rsi] with the keystream at [rsp + 384..895] into [rdi] through ymm0 (in == out safe).
% local
xa_simd_ks_yxor(Acc, I) ->
    case (I > 15) of
        true -> Acc;
        false ->
            O = (32 * I),
            xa_simd_ks_yxor(
                xa_aead_yst(xa_aead_ypxor_m(xa_aead_yld(Acc, 0, 6, O), 0, 0, 4, (384 + O)), 7, O, 0),
                (I + 1)
            )
    end.

%% VEX ymm ops for the 4-way Poly1305 below (VEX only: the AVX2 leaf also runs on hosts without AVX-512).
% local
xa_simd_vy_mulqm(Acc, Dst, A, Base, Disp) ->
    xa_simd_vxm(Acc, 1, 1, 1, 0, A, 244, Dst, Base, Disp, -1).

% local
xa_simd_vy_and(Acc, Dst, A, B) ->
    xa_simd_vx(Acc, 1, 1, 1, 0, A, 219, Dst, B, -1).

% local
xa_simd_vy_or(Acc, Dst, A, B) ->
    xa_simd_vx(Acc, 1, 1, 1, 0, A, 235, Dst, B, -1).

% local
xa_simd_vy_orm(Acc, Dst, A, Base, Disp) ->
    xa_simd_vxm(Acc, 1, 1, 1, 0, A, 235, Dst, Base, Disp, -1).

% local
xa_simd_vy_sllq(Acc, Dst, Src, Imm) ->
    xa_simd_vx(Acc, 1, 1, 1, 0, Dst, 115, 6, Src, Imm).

% local
xa_simd_vy_unpck(Acc, Dst, A, B, Hi) ->
    xa_simd_vx(
        Acc,
        1,
        1,
        1,
        0,
        A,
        case al_truthy(Hi) of
            true -> 109;
            false -> 108
        end,
        Dst,
        B,
        -1
    ).

% local
xa_simd_vy_blendm(Acc, Dst, A, Base, Disp, Imm) ->
    xa_simd_vxm(Acc, 1, 1, 3, 0, A, 2, Dst, Base, Disp, Imm).

% local
xa_simd_vy_bcastq(Acc, Y, Base, Disp) ->
    xa_simd_vxm(Acc, 1, 1, 2, 0, 0, 89, Y, Base, Disp, -1).

% local
xa_simd_vx_addq(Acc, Dst, A, B) ->
    xa_simd_vx(Acc, 0, 1, 1, 0, A, 212, Dst, B, -1).

% local
xa_simd_vx_movq_xr(Acc, X, Gpr) ->
    xa_simd_vx(Acc, 0, 1, 1, 1, 0, 110, X, Gpr, -1).

% local
xa_simd_vx_movq_rx(Acc, Gpr, X) ->
    xa_simd_vx(Acc, 0, 1, 1, 1, 0, 126, X, Gpr, -1).

%% d[k] = sum over i of H[i] * (R[k - i] or 5 R[k - i + 5]) from [rsp + roff] / [rsp + soff].
% local
xa_simd_p4_dot(Acc, K, Roff, Soff, I) ->
    case (I > 4) of
        true -> Acc;
        false ->
            J = (K - I),
            M = case (J < 0) of
                true -> (Soff + (32 * (J + 4)));
                false -> (Roff + (32 * J))
            end,
            xa_simd_p4_dot(
                case (I == 0) of
                    true -> xa_simd_vy_mulqm(Acc, (5 + K), 0, 4, M);
                    false -> xa_simd_vy_addq(xa_simd_vy_mulqm(Acc, 10, I, 4, M), (5 + K), (5 + K), 10)
                end,
                K,
                Roff,
                Soff,
                (I + 1)
            )
    end.

%% Two independent carries: limb[o1] = d[s1] & mask, d[n1] += d[s1] >> 26, and the same for (s2, o2, n2); one when
%% s1 = s2.
% local
xa_simd_p4_carry2(Acc, S1, O1, N1, S2, O2, N2) ->
    case (S1 == S2) of
        true -> xa_simd_vy_addq(xa_simd_vy_and(xa_simd_vy_srlq(Acc, 10, S1, 26), O1, S1, 15), N1, N1, 10);
        false ->
            A0 = xa_simd_vy_and(
                xa_simd_vy_and(xa_simd_vy_srlq(xa_simd_vy_srlq(Acc, 10, S1, 26), 11, S2, 26), O1, S1, 15),
                O2,
                S2,
                15
            ),
            xa_simd_vy_addq(xa_simd_vy_addq(A0, N1, N1, 10), N2, N2, 11)
    end.

%% H = H * (R at [rsp + roff], 5 R[1..4] at [rsp + soff]) mod 2^130 - 5, lazily carried into 26-bit limbs through two
%% interleaved chains (d0 -> d1 -> d2 -> h3 and d3 -> d4 -> 5 h0 -> h1), then h3 -> h4.
% local
xa_simd_p4_mul(Acc, Roff, Soff) ->
    A0 = xa_simd_p4_dot(
        xa_simd_p4_dot(
            xa_simd_p4_dot(
                xa_simd_p4_dot(xa_simd_p4_dot(Acc, 0, Roff, Soff, 0), 1, Roff, Soff, 0),
                2,
                Roff,
                Soff,
                0
            ),
            3,
            Roff,
            Soff,
            0
        ),
        4,
        Roff,
        Soff,
        0
    ),
    A1 = xa_simd_p4_carry2(A0, 5, 0, 6, 8, 3, 9),
    A2 = xa_simd_vy_and(
        xa_simd_vy_and(xa_simd_vy_srlq(xa_simd_vy_srlq(A1, 10, 6, 26), 11, 9, 26), 1, 6, 15),
        4,
        9,
        15
    ),
    A3 = xa_simd_vy_addq(
        xa_simd_vy_addq(xa_simd_vy_sllq(xa_simd_vy_addq(A2, 7, 7, 10), 12, 11, 2), 0, 0, 11),
        0,
        0,
        12
    ),
    xa_simd_p4_carry2(xa_simd_p4_carry2(A3, 7, 2, 3, 0, 0, 1), 3, 3, 4, 3, 3, 4).

%% H += the 4 blocks at [rcx] (each with its 2^128 pad bit), rcx += 64.
% local
xa_simd_p4_add(Acc) ->
    A0 = xa_simd_vy_unpck(xa_simd_vy_ld(xa_simd_vy_ld(Acc, 10, 1, 0), 11, 1, 32), 12, 10, 11, nil),
    A1 = xa_simd_vy_addq(xa_simd_vy_and(xa_simd_vy_unpck(A0, 13, 10, 11, true), 10, 12, 15), 0, 0, 10),
    A2 = xa_simd_vy_addq(xa_simd_vy_and(xa_simd_vy_srlq(A1, 10, 12, 26), 10, 10, 15), 1, 1, 10),
    A3 = xa_simd_vy_or(xa_simd_vy_sllq(xa_simd_vy_srlq(A2, 10, 12, 52), 11, 13, 12), 10, 10, 11),
    A4 = xa_simd_vy_srlq(xa_simd_vy_addq(xa_simd_vy_and(A3, 10, 10, 15), 2, 2, 10), 10, 13, 14),
    A5 = xa_simd_vy_srlq(xa_simd_vy_addq(xa_simd_vy_and(A4, 10, 10, 15), 3, 3, 10), 10, 13, 40),
    xa_asm(xa_simd_vy_addq(xa_simd_vy_orm(A5, 10, 10, 4, 1600), 4, 4, 10), add_ri(1, 64)).

%% Store ymm0..4 to [rsp + roff] and, when `s`, 5 * ymm1..4 to [rsp + soff].
% local
xa_simd_p4_st(Acc, Roff, Soff, S, I) ->
    case (I > 4) of
        true -> Acc;
        false ->
            A0 = xa_simd_vy_st(Acc, 4, (Roff + (32 * I)), I),
            xa_simd_p4_st(
                case ((I == 0) orelse (not al_truthy(S))) of
                    true -> A0;
                    false ->
                        xa_simd_vy_st(
                            xa_simd_vy_addq(xa_simd_vy_sllq(A0, 10, I, 2), 10, 10, I),
                            4,
                            ((Soff + (32 * I)) + -32),
                            10
                        )
                end,
                Roff,
                Soff,
                S,
                (I + 1)
            )
    end.

%% Split the 130-bit value r14 (low), rbx (mid), rbp (top) into 26-bit limbs rax, r8, r9, r10, rdx (clobbers rbp).
% local
xa_simd_p4_split(Acc) ->
    xa_asm(
        Acc,
        mov_ri(2, 67108863),
        mov_rr(0, 14),
        and_rr(0, 2),
        mov_rr(8, 14),
        shr_ri(8, 26),
        and_rr(8, 2),
        mov_rr(9, 14),
        shr_ri(9, 52),
        mov_rr(10, 3),
        shl_ri(10, 12),
        or_rr(9, 10),
        and_rr(9, 2),
        mov_rr(10, 3),
        shr_ri(10, 14),
        and_rr(10, 2),
        mov_rr(2, 3),
        shr_ri(2, 40),
        shl_ri(5, 24),
        or_rr(2, 5)
    ).

%% Horizontal sum of the 4 lanes of ymm i into GPR g (vextracti128, vpaddq, vpshufd, vpaddq, vmovq through xmm10).
% local
xa_simd_p4_hsum(Acc, I, G) ->
    A0 = xa_simd_vx(
        xa_simd_vx_addq(xa_simd_vx(Acc, 1, 1, 3, 0, 0, 57, I, 10, 1), I, I, 10),
        0,
        1,
        1,
        0,
        0,
        112,
        10,
        I,
        78
    ),
    xa_simd_vx_movq_rx(xa_simd_vx_addq(A0, I, I, 10), G, I).

%% RC limb i: r^4 (in ymm i) with lanes 1, 2, 3 blended from r^2, r^3 and r.
% local
xa_simd_p4_rc(Acc, I) ->
    case (I > 4) of
        true -> Acc;
        false ->
            O = (32 * I),
            A0 = xa_simd_vy_blendm(xa_simd_vy_blendm(Acc, I, I, 4, (1920 + O), 12), I, I, 4, (2080 + O), 48),
            xa_simd_p4_rc(xa_simd_vy_blendm(A0, I, I, 4, (1632 + O), 192), (I + 1))
    end.

%% Carry the summed limbs r8, r9, r10, rax (limb 3), rdx (limb 4) and pack them into r14 (low), rbx (mid), rbp (top).
% local
xa_simd_p4_pack(Acc) ->
    xa_asm(
        Acc,
        mov_rr(3, 2),
        mov_rr(2, 0),
        mov_rr(0, 3),
        mov_ri(14, 67108863),
        mov_rr(3, 8),
        shr_ri(3, 26),
        and_rr(8, 14),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 26),
        and_rr(9, 14),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 26),
        and_rr(10, 14),
        add_rr(2, 3),
        mov_rr(3, 2),
        shr_ri(3, 26),
        and_rr(2, 14),
        add_rr(0, 3),
        mov_rr(3, 0),
        shr_ri(3, 26),
        and_rr(0, 14),
        add_rr(8, 3),
        shl_ri(3, 2),
        add_rr(8, 3),
        mov_rr(3, 8),
        shr_ri(3, 26),
        and_rr(8, 14),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 26),
        and_rr(9, 14),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 26),
        and_rr(10, 14),
        add_rr(2, 3),
        mov_rr(3, 2),
        shr_ri(3, 26),
        and_rr(2, 14),
        add_rr(0, 3),
        mov_rr(14, 9),
        shl_ri(14, 26),
        or_rr(14, 8),
        mov_rr(3, 10),
        shl_ri(3, 52),
        or_rr(14, 3),
        mov_rr(3, 10),
        shr_ri(3, 12),
        shl_ri(2, 14),
        or_rr(3, 2),
        mov_rr(5, 0),
        shl_ri(5, 40),
        or_rr(3, 5),
        mov_rr(5, 0),
        shr_ri(5, 24)
    ).

%% Open hash pass of the AVX2 leaf for in_len >= 1024 (.Lcc_vp; shorter inputs go straight to .Lcc_hrest): H_aad from
%% r14/rbx/rbp enters lane 0, every whole 64-byte chunk at rcx goes through the 4 lanes (H = H * r^4 + chunk), RC folds
%% the lanes, the sum is packed back into r14/rbx/rbp, the tables are wiped, and .Lcc_hrest hashes the tail.
% local
xa_simd_cc8_vpoly(Acc) ->
    A0 = xa_asm(
        Acc,
        label(".Lcc_vp"),
        mov_rm(0, 4, 952),
        cmp_ri(0, 1024),
        jcc("b", ".Lcc_hrest"),
        mov_ri(0, 67108863),
        mov_mr(4, 1568, 0),
        mov_ri(0, 16777216),
        mov_mr(4, 1600, 0),
        mov_mr(4, 2240, 14),
        mov_mr(4, 2248, 3),
        mov_mr(4, 2256, 5),
        mov_rr(14, 11),
        mov_rm(3, 4, 920),
        xor_rr(5, 5)
    ),
    A1 = xa_simd_vy_bcastq(xa_simd_vy_bcastq(xa_simd_p4_split(A0), 15, 4, 1568), 14, 4, 1600),
    A2 = xa_asm(
        xa_simd_vy_st(xa_simd_vy_st(A1, 4, 1568, 15), 4, 1600, 14),
        mov_mr(4, 1632, 0),
        mov_mr(4, 1664, 8),
        mov_mr(4, 1696, 9),
        mov_mr(4, 1728, 10),
        mov_mr(4, 1760, 2)
    ),
    A3 = xa_simd_vy_bcastq(
        xa_simd_vy_bcastq(
            xa_simd_vy_bcastq(xa_simd_vy_bcastq(xa_simd_vy_bcastq(A2, 0, 4, 1632), 1, 4, 1664), 2, 4, 1696),
            3,
            4,
            1728
        ),
        4,
        4,
        1760
    ),
    A4 = xa_simd_p4_mul(xa_simd_p4_st(A3, 1632, 1792, true, 0), 1632, 1792),
    A5 = xa_simd_p4_mul(xa_simd_p4_st(A4, 1920, 0, nil, 0), 1632, 1792),
    A6 = xa_simd_p4_mul(xa_simd_p4_st(A5, 2080, 0, nil, 0), 1632, 1792),
    A9 = xa_asm(
        xa_simd_p4_st(xa_simd_p4_rc(xa_simd_p4_st(A6, 992, 1152, true, 0), 0), 1280, 1440, true, 0),
        mov_rm(14, 4, 2240),
        mov_rm(3, 4, 2248),
        mov_rm(5, 4, 2256)
    ),
    A10 = xa_simd_vx_movq_xr(
        xa_simd_vx_movq_xr(
            xa_simd_vx_movq_xr(xa_simd_vx_movq_xr(xa_simd_vx_movq_xr(xa_simd_p4_split(A9), 0, 0), 1, 8), 2, 9),
            3,
            10
        ),
        4,
        2
    ),
    A11 = xa_asm(xa_simd_p4_add(A10), jmp(".Lcc_vpc"), label(".Lcc_vpl")),
    A12 = xa_asm(
        xa_simd_addq_m(
            xa_asm(
                xa_simd_p4_add(xa_simd_p4_mul(A11, 992, 1152)),
                label(".Lcc_vpc"),
                mov_rm(0, 4, 952),
                and_ri(0, -64)
            ),
            0,
            4,
            968
        ),
        cmp_rr(1, 0),
        jcc("b", ".Lcc_vpl")
    ),
    A13 = xa_simd_p4_hsum(
        xa_simd_p4_hsum(xa_simd_p4_hsum(xa_simd_p4_mul(A12, 1280, 1440), 0, 8), 1, 9),
        2,
        10
    ),
    A14 = xa_simd_p4_pack(xa_simd_p4_hsum(xa_simd_p4_hsum(A13, 3, 0), 4, 2)),
    xa_asm(xa_simd_vy_wipe(xa_simd_vy_xor(A14, 0, 0, 0), 992, 40), jmp(".Lcc_hrest")).

%% AVX2 payload after the key and AAD (.Lcc_tgo): seal XORs the keystream at [rsp + 384] (.Lcc_txor); open only
%% hashes the input ciphertext (.Lcc_vp, then .Lcc_hrest) and, after its tag verified (.Lcc_dec), XORs the first 512
%% bytes (or a whole input below 512 bytes) with that kept keystream and the rest with batches from counter 9. Returns
%% 1 through .Lcc_exit.
% local
xa_simd_cc8_dec(Acc) ->
    A0 = xa_asm(
        xa_simd_cc8_vpoly(
            xa_asm(
                Acc,
                label(".Lcc_tgo"),
                mov_rm(0, 4, 912),
                mov_rm(0, 0, 64),
                test_rr(0, 0),
                jcc("ne", ".Lcc_vp"),
                jmp(".Lcc_txor")
            )
        ),
        label(".Lcc_dec")
    ),
    A1 = xa_asm(xa_aead_ldq(xa_aead_cc8_io(A0), 0, 4, 952), cmp_ri(0, 512), jcc("b", ".Lcc_dt")),
    A2 = xa_asm(
        xa_aead_ldq(xa_asm(xa_aead_cc8_advance(xa_simd_ks_yxor(A1, 0)), label(".Lcc_dl")), 0, 4, 952),
        cmp_ri(0, 512),
        jcc("b", ".Lcc_dlt")
    ),
    A3 = xa_asm(
        xa_aead_cc8_advance(xa_aead_cc8_batch(A2, ".Lcc_db", nil, nil, nil)),
        jmp(".Lcc_dl"),
        label(".Lcc_dlt"),
        cmp_ri(0, 0),
        jcc("e", ".Lcc_dok")
    ),
    xa_asm(
        xa_simd_ks_tail(xa_aead_cc8_batch(A3, ".Lcc_dk", nil, true, nil), ".Lcc_dt", 952, 384, ".Lcc_dok"),
        mov_ri(8, 1),
        jmp(".Lcc_exit")
    ).

%% AVX2 leaf, seal of in_len >= 512 (an open goes to .Lcc_mb): batch 0 (8 blocks) stitched 1:1 with the GPR block-0
%% double rounds, XOR and advance, then the Poly1305 key from [rsp + 384], the AAD (rsi/rdi saved at [rsp + 384/392]),
%% and the hashing batch loop.
% local
xa_simd_cc8_vg(Acc) ->
    A0 = xa_asm(
        xa_simd_g1_init(
            xa_aead_cc8_ld(xa_aead_cc8_io(xa_asm(Acc, label(".Lcc_vg"), mov_rm(0, 7, 64), test_rr(0, 0), jcc("ne", ".Lcc_mb")))),
            912,
            384
        ),
        label(".Lcc_vg_r")
    ),
    A1 = xa_simd_merge2(
        A0,
        lists:reverse(xa_simd_g1_dround(nil, 384)),
        lists:reverse(xa_aead_cc8_dround(nil, nil, nil))
    ),
    A2 = xa_simd_g1_fin(xa_asm(xa_simd_gm(A1, [131], 5, 4, 432, [1]), jcc("ne", ".Lcc_vg_r")), 912, 384),
    A3 = xa_aead_cc8_advance(xa_aead_cc8_fin(xa_asm(A2, mov_rm(6, 7, 32), mov_rm(7, 7, 48)), nil)),
    A4 = xa_asm(
        xa_aead_stq(xa_aead_stq(xa_aead_cc8_poly_key(A3, 384), 4, 384, 6), 4, 392, 7),
        mov_rm(0, 4, 912),
        mov_rm(1, 0, 16),
        mov_rm(6, 0, 24)
    ),
    xa_asm(
        xa_aead_poly_buf(A4, ".Lcc_vaad"),
        mov_rm(6, 4, 384),
        mov_rm(7, 4, 392),
        mov_rm(1, 4, 968),
        mov_rm(0, 4, 912),
        mov_rm(0, 0, 80),
        test_ri(0, 16),
        jcc("e", ".Lcc_loop"),
        jmp(".Lcz_loop")
    ).

%% Carry-reduce radix-2^44 6-reg accumulator (19..24) into canonical (16..18) using 25..26 and M44=27, M42=28.
% local
xa_simd_ifma_carry(Acc, Ll) ->
    A0 = xa_simd_p5_andq(
        xa_simd_p5_sllq(xa_simd_p5_srlq(Acc, Ll, 25, 19, 44), Ll, 20, 20, 8),
        Ll,
        16,
        19,
        27
    ),
    A1 = xa_simd_p5_addq(xa_simd_p5_addq(A0, Ll, 21, 21, 25), Ll, 21, 21, 20),
    A2 = xa_simd_p5_andq(xa_simd_p5_sllq(xa_simd_p5_srlq(A1, Ll, 25, 21, 44), Ll, 22, 22, 8), Ll, 17, 21, 27),
    A3 = xa_simd_p5_addq(xa_simd_p5_addq(A2, Ll, 23, 23, 25), Ll, 23, 23, 22),
    A4 = xa_simd_p5_andq(
        xa_simd_p5_sllq(xa_simd_p5_srlq(A3, Ll, 25, 23, 42), Ll, 24, 24, 10),
        Ll,
        18,
        23,
        28
    ),
    A5 = xa_simd_p5_sllq(xa_simd_p5_addq(A4, Ll, 25, 25, 24), Ll, 26, 25, 2),
    A6 = xa_simd_p5_addq(xa_simd_p5_addq(A5, Ll, 16, 16, 25), Ll, 16, 16, 26),
    xa_simd_p5_addq(
        xa_simd_p5_andq(xa_simd_p5_srlq(A6, Ll, 25, 16, 44), Ll, 16, 16, 27),
        Ll,
        17,
        17,
        25
    ).

%% Multiply scalar XMM radix-2^44 H (xmm16..18) by P (xmm3..5) and 20*P[1..2] (xmm6..7) into xmm16..18.
% local
xa_simd_ifma_xmul(Acc) ->
    A0 = xa_simd_vpxorq(
        xa_simd_vpxorq(
            xa_simd_vpxorq(
                xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(Acc, 0, 19, 19, 19), 0, 20, 20, 20), 0, 21, 21, 21),
                0,
                22,
                22,
                22
            ),
            0,
            23,
            23,
            23
        ),
        0,
        24,
        24,
        24
    ),
    A1 = xa_simd_pmadd52h(
        xa_simd_pmadd52l(
            xa_simd_pmadd52h(
                xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(A0, 0, 19, 16, 3), 0, 20, 16, 3), 0, 21, 16, 4),
                0,
                22,
                16,
                4
            ),
            0,
            23,
            16,
            5
        ),
        0,
        24,
        16,
        5
    ),
    A2 = xa_simd_pmadd52h(
        xa_simd_pmadd52l(
            xa_simd_pmadd52h(
                xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(A1, 0, 19, 17, 7), 0, 20, 17, 7), 0, 21, 17, 3),
                0,
                22,
                17,
                3
            ),
            0,
            23,
            17,
            4
        ),
        0,
        24,
        17,
        4
    ),
    A3 = xa_simd_pmadd52h(
        xa_simd_pmadd52l(
            xa_simd_pmadd52h(
                xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(A2, 0, 19, 18, 6), 0, 20, 18, 6), 0, 21, 18, 7),
                0,
                22,
                18,
                7
            ),
            0,
            23,
            18,
            3
        ),
        0,
        24,
        18,
        3
    ),
    xa_simd_ifma_carry(A3, 0).

%% Accumulate 8-way ZMM H (zmm16..18) * [rsp + roff + {0,64,128,192,256}] into d0..d2 lo/hi (zmm19..24).
%% Preloads p0 (used 6x) into zmm25 and s2 (used 4x) into zmm26, keeping zmm30/31 free for counter/step16.
% local
xa_simd_ifma_macc(Acc, Roff) ->
    A0 = xa_simd_zld(xa_simd_zld(Acc, 25, 4, Roff), 26, 4, (Roff + 256)),
    A1 = xa_simd_zpmadd52hm(
        xa_simd_zpmadd52lm(
            xa_simd_zpmadd52hm(
                xa_simd_zpmadd52lm(
                    xa_simd_pmadd52h(xa_simd_pmadd52l(A0, 2, 19, 16, 25), 2, 20, 16, 25),
                    21,
                    16,
                    4,
                    (Roff + 64)
                ),
                22,
                16,
                4,
                (Roff + 64)
            ),
            23,
            16,
            4,
            (Roff + 128)
        ),
        24,
        16,
        4,
        (Roff + 128)
    ),
    A2 = xa_simd_zpmadd52hm(
        xa_simd_zpmadd52lm(
            xa_simd_pmadd52h(
                xa_simd_pmadd52l(
                    xa_simd_pmadd52h(xa_simd_pmadd52l(A1, 2, 19, 17, 26), 2, 20, 17, 26),
                    2,
                    21,
                    17,
                    25
                ),
                2,
                22,
                17,
                25
            ),
            23,
            17,
            4,
            (Roff + 64)
        ),
        24,
        17,
        4,
        (Roff + 64)
    ),
    xa_simd_pmadd52h(
        xa_simd_pmadd52l(
            xa_simd_pmadd52h(
                xa_simd_pmadd52l(
                    xa_simd_zpmadd52hm(xa_simd_zpmadd52lm(A2, 19, 18, 4, (Roff + 192)), 20, 18, 4, (Roff + 192)),
                    2,
                    21,
                    18,
                    26
                ),
                2,
                22,
                18,
                26
            ),
            2,
            23,
            18,
            25
        ),
        2,
        24,
        18,
        25
    ).

%% Unpack 8 x 16-byte ciphertext blocks at [rcx + off] into radix-2^44 (o0, o1, o2) with +2^128 pad bit.
% local
xa_simd_ifma_unpack(Acc, O0, O1, O2, Off) ->
    A0 = xa_simd_p5_unpckh(
        xa_simd_p5_unpckl(xa_simd_zld(xa_simd_zld(Acc, 25, 1, Off), 26, 1, (Off + 64)), O0, 25, 26),
        O2,
        25,
        26
    ),
    A1 = xa_simd_ztern(xa_simd_p5_sllq(xa_simd_p5_srlq(A0, 2, O1, O0, 44), 2, 25, O2, 20), O1, 25, 27, 168),
    A2 = xa_simd_p5_andq(A1, 2, O0, O0, 27),
    xa_simd_p5_orq(xa_simd_p5_srlq(A2, 2, O2, O2, 24), 2, O2, O2, 29).

%% Compute XMM `dst = 20 * src` via `((src << 2) + src) << 2` using xmm25 as scratch.
% local
xa_simd_ifma_mul20(Acc, Dst, Src) ->
    xa_simd_p5_sllq(xa_simd_p5_addq(xa_simd_p5_sllq(Acc, 0, 25, Src, 2), 0, 25, 25, Src), 0, Dst, 25, 2).

%% Store xmm(16+li) lane 0 into R_comb lane `ln` and 20x into S_comb (li=1,2) via register vmovq (zero STLF).
% local
xa_simd_ifma_stlane(Acc, Li, Ln) ->
    case (Li > 2) of
        true -> Acc;
        false ->
            A0 = xa_asm(xa_simd_vmovq_rx(Acc, 0, (16 + Li)), mov_mr(4, ((2176 + (64 * Li)) + (8 * Ln)), 0)),
            A1 = case (Li > 0) of
                true ->
                    xa_asm(
                        A0,
                        mov_rr(8, 0),
                        shl_ri(8, 2),
                        add_rr(8, 0),
                        shl_ri(8, 2),
                        mov_mr(4, ((2368 + (64 * (Li - 1))) + (8 * Ln)), 8)
                    );
                false -> A0
            end,
            xa_simd_ifma_stlane(A1, (Li + 1), Ln)
    end.

%% Broadcast xmm16..18 into [rsp + base + {0,64,128}] and 20*xmm17..18 into [rsp + base + {192,256}].
% local
xa_simd_ifma_bcast_pow(Acc, Base) ->
    xa_simd_ifma_bcast_lp(Acc, Base, 0).

%% Recursive limb helper for `xa-simd-ifma-bcast-pow` (reg-to-reg vpbroadcastq, zero STLF).
% local
xa_simd_ifma_bcast_lp(Acc, Base, Li) ->
    case (Li > 2) of
        true -> Acc;
        false ->
            A0 = xa_simd_zst(xa_simd_zbcastqr(Acc, 25, (16 + Li)), 4, (Base + (64 * Li)), 25),
            A1 = case (Li > 0) of
                true ->
                    xa_simd_zst(
                        xa_simd_zbcastqr(xa_simd_ifma_mul20(A0, 26, (16 + Li)), 25, 26),
                        4,
                        ((Base + 192) + (64 * (Li - 1))),
                        25
                    );
                false -> A0
            end,
            xa_simd_ifma_bcast_lp(A1, Base, (Li + 1))
    end.

%% Populate R_comb/S_comb with r^1..r^8 in lane order (7,5,3,1,6,4,2,0), leaving r^8 in xmm16..18.
% local
xa_simd_ifma_pows(Acc, Lanes) ->
    A0 = xa_simd_ifma_stlane(Acc, 0, al_car(Lanes)),
    case al_null(al_cdr(Lanes)) of
        true -> A0;
        false -> xa_simd_ifma_pows(xa_simd_ifma_xmul(A0), al_cdr(Lanes))
    end.

%% Copy xmm16..18 into multiplier xmm3..5 and set xmm6..7 = 20 * xmm4..5.
% local
xa_simd_ifma_set_mul(Acc) ->
    xa_simd_ifma_mul20(
        xa_simd_ifma_mul20(
            xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(Acc, 0, 3, 16), 0, 4, 17), 0, 5, 18),
            6,
            4
        ),
        7,
        5
    ).

%% Initialize IFMA constants (zmm27..29), R_comb/S_comb, R8/S8, R16/S16, R24/S24, R32/S32, and zero H (zmm16..18).
% local
xa_simd_ifma_poly_init(Acc) ->
    A0 = xa_asm(Acc, mov_ri(10, 17592186044415), mov_ri(8, 4398046511103), mov_ri(9, 1099511627776)),
    A1 = xa_simd_zbcastqr(
        xa_simd_zbcastqr(
            xa_simd_zbcastqr(
                xa_simd_vmovq_xr(xa_simd_vmovq_xr(xa_simd_vmovq_xr(A0, 27, 10), 28, 8), 29, 9),
                27,
                27
            ),
            28,
            28
        ),
        29,
        29
    ),
    A2 = xa_simd_vmovq_xr(xa_asm(A1, mov_rr(0, 11), and_rr(0, 10)), 16, 0),
    A3 = xa_simd_vmovq_xr(
        xa_asm(
            A2,
            mov_rm(8, 4, 1064),
            mov_rr(0, 11),
            shr_ri(0, 44),
            mov_rr(9, 8),
            shl_ri(9, 20),
            or_rr(0, 9),
            and_rr(0, 10)
        ),
        17,
        0
    ),
    A4 = xa_simd_vmovq_xr(xa_asm(A3, mov_rr(0, 8), shr_ri(0, 24)), 18, 0),
    A5 = xa_simd_ifma_set_mul(xa_simd_ifma_bcast_pow(xa_simd_ifma_pows(xa_simd_ifma_set_mul(A4), [7, 5, 3, 1, 6, 4, 2, 0]), 2496)),
    A6 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(A5), 2816),
    A7 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(A6), 3136),
    A8 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(A7), 3456),
    xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(A8, 2, 16, 16, 16), 2, 17, 17, 17), 2, 18, 18, 18).

%% Broadcast `n` sequential dwords from `[base + srcoff]` into `[rsp + dstoff + 64*i]` using zmm0.
% local
xa_simd_vcc_bcast_dws(Acc, Base, Srcoff, Dstoff, N) ->
    case (N == 0) of
        true -> Acc;
        false ->
            xa_simd_vcc_bcast_dws(
                xa_simd_zst(xa_simd_zbcastd(Acc, 0, Base, Srcoff), 4, Dstoff, 0),
                Base,
                (Srcoff + 4),
                (Dstoff + 64),
                (N - 1)
            )
    end.

%% Initialize vertical ChaCha20 S_INIT[0..11, 13..15] at [rsp+1216..2175], counter zmm30, and step-16 zmm31.
% local
xa_simd_vcc_init(Acc) ->
    A0 = xa_simd_vcc_bcast_dws(
        xa_simd_store_u32s(Acc, 0, 3800, [1634760805, 857760878, 2036477234, 1797285236]),
        4,
        3800,
        1216,
        4
    ),
    A1 = xa_simd_vcc_bcast_dws(xa_simd_ldq(xa_simd_ldq(A0, 9, 4, 1056), 0, 9, 0), 0, 0, 1472, 8),
    A2 = xa_simd_vcc_bcast_dws(xa_simd_ldq(A1, 0, 9, 8), 0, 0, 1984, 3),
    A3 = xa_simd_zld(
        xa_simd_store_u32s(A2, 0, 3840, [1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16]),
        30,
        4,
        3840
    ),
    xa_simd_zbcastd(xa_simd_store_u32s(A3, 0, 3800, [16]), 31, 4, 3800).

%% Emit 2-lane staggered quarter-round half: x += y, z ^= x, z = rol(z, rot) with optional Poly ops after ALU.
% local
xa_simd_vcc_qr2(Acc, X0, X1, Y0, Y1, Z0, Z1, Rot) ->
    xa_simd_zprold(
        xa_simd_zprold(
            xa_simd_zxor(
                xa_simd_zxor(xa_simd_zaddd(xa_simd_zaddd(Acc, X0, X0, Y0), X1, X1, Y1), Z0, Z0, X0),
                Z1,
                Z1,
                X1
            ),
            Z0,
            Z0,
            Rot
        ),
        Z1,
        Z1,
        Rot
    ).

% local
xa_simd_vcc_qr2_st(Acc, X0, X1, Y0, Y1, Z0, Z1, Rot, Pv) ->
    P1 = xa_simd_push_n(xa_simd_zaddd(xa_simd_zaddd(Acc, X0, X0, Y0), X1, X1, Y1), Pv, 1),
    P2 = xa_simd_push_n(xa_simd_zxor(xa_simd_zxor(al_car(P1), Z0, Z0, X0), Z1, Z1, X1), al_cdr(P1), 1),
    al_cons(xa_simd_zprold(xa_simd_zprold(al_car(P2), Z0, Z0, Rot), Z1, Z1, Rot), al_cdr(P2)).

%% Emit one full staggered 16-block vertical ChaCha20 double round (96 ZMM ops, hides vprold latency).
% local
xa_simd_vcc_dround(Acc) ->
    A0 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(Acc, 0, 1, 4, 5, 12, 13, 16), 8, 9, 12, 13, 4, 5, 12),
    A1 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(A0, 2, 3, 6, 7, 14, 15, 16), 0, 1, 4, 5, 12, 13, 8),
    A2 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(A1, 10, 11, 14, 15, 6, 7, 12), 8, 9, 12, 13, 4, 5, 7),
    A3 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(A2, 2, 3, 6, 7, 14, 15, 8), 10, 11, 14, 15, 6, 7, 7),
    A4 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(A3, 0, 1, 5, 6, 15, 12, 16), 10, 11, 15, 12, 5, 6, 12),
    A5 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(A4, 2, 3, 7, 4, 13, 14, 16), 0, 1, 5, 6, 15, 12, 8),
    A6 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(A5, 8, 9, 13, 14, 7, 4, 12), 10, 11, 15, 12, 5, 6, 7),
    xa_simd_vcc_qr2(xa_simd_vcc_qr2(A6, 2, 3, 7, 4, 13, 14, 8), 8, 9, 13, 14, 7, 4, 7).

%% Emit one staggered vertical ChaCha20 double round smart-stitched with Poly1305 list `pv`.
% local
xa_simd_vcc_dround_st(Acc, Pv) ->
    P0 = xa_simd_vcc_qr2_st(Acc, 0, 1, 4, 5, 12, 13, 16, Pv),
    P1 = xa_simd_vcc_qr2_st(al_car(P0), 8, 9, 12, 13, 4, 5, 12, al_cdr(P0)),
    P2 = xa_simd_vcc_qr2_st(al_car(P1), 2, 3, 6, 7, 14, 15, 16, al_cdr(P1)),
    P3 = xa_simd_vcc_qr2_st(al_car(P2), 0, 1, 4, 5, 12, 13, 8, al_cdr(P2)),
    P4 = xa_simd_vcc_qr2_st(al_car(P3), 10, 11, 14, 15, 6, 7, 12, al_cdr(P3)),
    P5 = xa_simd_vcc_qr2_st(al_car(P4), 8, 9, 12, 13, 4, 5, 7, al_cdr(P4)),
    P6 = xa_simd_vcc_qr2_st(al_car(P5), 2, 3, 6, 7, 14, 15, 8, al_cdr(P5)),
    P7 = xa_simd_vcc_qr2_st(al_car(P6), 10, 11, 14, 15, 6, 7, 7, al_cdr(P6)),
    P8 = xa_simd_vcc_qr2_st(al_car(P7), 0, 1, 5, 6, 15, 12, 16, al_cdr(P7)),
    P9 = xa_simd_vcc_qr2_st(al_car(P8), 10, 11, 15, 12, 5, 6, 12, al_cdr(P8)),
    P10 = xa_simd_vcc_qr2_st(al_car(P9), 2, 3, 7, 4, 13, 14, 16, al_cdr(P9)),
    P11 = xa_simd_vcc_qr2_st(al_car(P10), 0, 1, 5, 6, 15, 12, 8, al_cdr(P10)),
    P12 = xa_simd_vcc_qr2_st(al_car(P11), 8, 9, 13, 14, 7, 4, 12, al_cdr(P11)),
    P13 = xa_simd_vcc_qr2_st(al_car(P12), 10, 11, 15, 12, 5, 6, 7, al_cdr(P12)),
    P14 = xa_simd_vcc_qr2_st(al_car(P13), 2, 3, 7, 4, 13, 14, 8, al_cdr(P13)),
    P15 = xa_simd_vcc_qr2_st(al_car(P14), 8, 9, 13, 14, 7, 4, 7, al_cdr(P14)),
    al_car(xa_simd_push_n(al_car(P15), al_cdr(P15), 64)).

%% Load initial vertical ChaCha20 state zmm0..15 from S_INIT + counter zmm30.
% local
xa_simd_vcc_load_lp(Acc, W) ->
    case (W > 15) of
        true -> Acc;
        false -> case (W == 12) of
            true -> xa_simd_vcc_load_lp(xa_simd_vmovq64(Acc, 2, 12, 30), 13);
            false -> xa_simd_vcc_load_lp(
                xa_simd_zld(
                    Acc,
                    W,
                    4,
                    (1216 + (64 * case (W > 12) of
                        true -> (W - 1);
                        false -> W
                    end))
                ),
                (W + 1)
            )
        end
    end.

%% Feed-forward zmm0..15 += S_INIT + zmm30 and advance zmm30 += zmm31.
% local
xa_simd_vcc_ff_lp(Acc, W) ->
    case (W > 15) of
        true -> xa_simd_zaddd(Acc, 30, 30, 31);
        false -> case (W == 12) of
            true -> xa_simd_vcc_ff_lp(xa_simd_zaddd(Acc, 12, 12, 30), 13);
            false -> xa_simd_vcc_ff_lp(
                xa_simd_zadddm(
                    Acc,
                    W,
                    W,
                    4,
                    (1216 + (64 * case (W > 12) of
                        true -> (W - 1);
                        false -> W
                    end))
                ),
                (W + 1)
            )
        end
    end.

%% Stage 1+2 of 16x16 vertical ChaCha20 dword transpose for word group g=0..3 (uses zmm19..22).
% local
xa_simd_vcc_tr12(Acc, G) ->
    case (G > 3) of
        true -> Acc;
        false ->
            A = (4 * G),
            B = (A + 1),
            C = (A + 2),
            D = (A + 3),
            A0 = xa_simd_zpunpckhdq(
                xa_simd_zpunpckldq(xa_simd_zpunpckhdq(xa_simd_zpunpckldq(Acc, 19, A, B), 20, A, B), 21, C, D),
                22,
                C,
                D
            ),
            A1 = xa_simd_p5_unpckh(
                xa_simd_p5_unpckl(xa_simd_p5_unpckh(xa_simd_p5_unpckl(A0, A, 19, 21), B, 19, 21), C, 20, 22),
                D,
                20,
                22
            ),
            xa_simd_vcc_tr12(A1, (G + 1))
    end.

%% Stage 3+4 of 16x16 transpose + XOR/store for residue r=0..3 (uses zmm19..22).
% local
xa_simd_vcc_tr34(Acc, R, Ks) ->
    case (R > 3) of
        true -> Acc;
        false ->
            A = R,
            B = (R + 4),
            C = (R + 8),
            D = (R + 12),
            Off = (256 * R),
            A0 = xa_simd_zshuf64(
                xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(Acc, 19, A, B, 68), 20, A, B, 238), 21, C, D, 68),
                22,
                C,
                D,
                238
            ),
            A1 = xa_simd_zshuf64(
                xa_simd_zshuf64(
                    xa_simd_zshuf64(xa_simd_zshuf64(A0, A, 19, 21, 136), B, 19, 21, 221),
                    C,
                    20,
                    22,
                    136
                ),
                D,
                20,
                22,
                221
            ),
            A2 = case al_truthy(Ks) of
                true ->
                    xa_simd_zst(
                        xa_simd_zst(xa_simd_zst(xa_simd_zst(A1, 4, Off, A), 4, (Off + 64), B), 4, (Off + 128), C),
                        4,
                        (Off + 192),
                        D
                    );
                false ->
                    X0 = xa_simd_zst(xa_simd_zxorm(A1, A, A, 6, Off), 7, Off, A),
                    X1 = xa_simd_zst(xa_simd_zxorm(X0, B, B, 6, (Off + 64)), 7, (Off + 64), B),
                    X2 = xa_simd_zst(xa_simd_zxorm(X1, C, C, 6, (Off + 128)), 7, (Off + 128), C),
                    xa_simd_zst(xa_simd_zxorm(X2, D, D, 6, (Off + 192)), 7, (Off + 192), D)
            end,
            xa_simd_vcc_tr34(A2, (R + 1), Ks)
    end.

%% Feed-forward, transpose 16 blocks, and XOR to [rdi] (or store keystream to [rsp+0..1023] when ks=t).
% local
xa_simd_vcc_out(Acc, Ks) ->
    xa_simd_vcc_tr34(xa_simd_vcc_tr12(xa_simd_vcc_ff_lp(Acc, 0), 0), 0, Ks).

%% Unstitched 16-block vertical ChaCha20 batch using r8 as the 10-round counter.
% local
xa_simd_vcc_batch(Acc, P, Ks) ->
    A0 = xa_asm(xa_simd_vcc_load_lp(Acc, 0), mov_ri(8, 10), label((P ++ "_r"))),
    A1 = xa_asm(xa_simd_vcc_dround(A0), sub_ri(8, 1), jcc("ne", (P ++ "_r"))),
    xa_simd_vcc_out(A1, Ks).

%% Emit IFMA Poly1305 slice `s` (0..9) of one 1,024 B (2 x 512 B) 4-chunk delayed-carry step.
% local
xa_simd_ifma_slice(Acc, S) ->
    K = al_mod(S, 5),
    case (K == 0) of
        true -> xa_simd_ifma_macc(
            xa_simd_vpxorq(
                xa_simd_vpxorq(
                    xa_simd_vpxorq(xa_simd_ifma_unpack(Acc, 19, 21, 23, 384), 2, 20, 20, 20),
                    2,
                    22,
                    22,
                    22
                ),
                2,
                24,
                24,
                24
            ),
            3456
        );
        false -> case (K == 1) of
            true -> xa_simd_ifma_macc(xa_simd_ifma_unpack(Acc, 16, 17, 18, 0), 3136);
            false -> case (K == 2) of
                true -> xa_simd_ifma_macc(xa_simd_ifma_unpack(Acc, 16, 17, 18, 128), 2816);
                false -> case (K == 3) of
                    true -> xa_simd_ifma_macc(xa_simd_ifma_unpack(Acc, 16, 17, 18, 256), 2496);
                    false -> xa_asm(xa_simd_ifma_carry(Acc, 2), add_ri(1, 512))
                end
            end
        end
    end.

%% Emit 10 vertical ChaCha20 double rounds smart-stitched with the 10 slices of 1,024 B IFMA Poly1305.
% local
xa_simd_ifma_stitched_rnds(Acc, R) ->
    case (R == 10) of
        true -> Acc;
        false ->
            xa_simd_ifma_stitched_rnds(
                xa_simd_vcc_dround_st(Acc, lists:reverse(xa_simd_ifma_slice(nil, R))),
                (R + 1)
            )
    end.

%% Emit unstitched 1,024 B IFMA Poly1305 (slices 0..9, used for the final pending SEAL batch).
% local
xa_simd_ifma_poly1024_lp(Acc, S) ->
    case (S == 10) of
        true -> Acc;
        false -> xa_simd_ifma_poly1024_lp(xa_simd_ifma_slice(Acc, S), (S + 1))
    end.

%% Horizontally sum all 8 qwords of zmm(16+li) (li=0..2) into [rsp + 1168 + 8*li] via vmovq (zero STLF).
% local
xa_simd_ifma_hsum(Acc, Li) ->
    case (Li > 2) of
        true -> Acc;
        false ->
            Z = (16 + Li),
            A0 = xa_simd_p5_addq(xa_simd_zshuf64(Acc, 25, Z, Z, 238), 2, Z, Z, 25),
            A1 = xa_simd_p5_addq(xa_simd_zshuf64(A0, 25, Z, Z, 85), 2, Z, Z, 25),
            A2 = xa_simd_p5_addq(xa_simd_zpshufd(A1, 25, Z, 78), 2, Z, Z, 25),
            A3 = xa_asm(xa_simd_vmovq_rx(A2, 0, Z), mov_mr(4, (1168 + (8 * Li)), 0)),
            xa_simd_ifma_hsum(A3, (Li + 1))
    end.

%% Scale scalar H_aad (r14, rbx=3, rbp=5) by (r^64)^M (M = [ctx+40]>>10, public) and add into [rsp+1168..1184].
%% Uses xmm0..2 to save/restore acc_aad across base squarings (zero stack spills, zero STLF).
% local
xa_simd_ifma_fold_aad(Acc) ->
    A0 = xa_asm(Acc, mov_rm(0, 4, 1056), mov_rm(8, 0, 24), cmp_ri(8, 0), jcc("e", ".Lifma_fin_pack")),
    A1 = xa_simd_ifma_set_mul(
        xa_simd_ifma_xmul(
            xa_simd_xld64(
                xa_simd_xld64(
                    xa_simd_xld64(
                        xa_simd_xld64(
                            xa_simd_xld64(
                                xa_simd_xld64(xa_simd_xld64(xa_simd_xld64(A0, 16, 4, 3456), 17, 4, 3520), 18, 4, 3584),
                                3,
                                4,
                                3456
                            ),
                            4,
                            4,
                            3520
                        ),
                        5,
                        4,
                        3584
                    ),
                    6,
                    4,
                    3648
                ),
                7,
                4,
                3712
            )
        )
    ),
    A2 = xa_simd_vmovq_xr(xa_asm(A1, mov_ri(10, 17592186044415), mov_rr(0, 14), and_rr(0, 10)), 16, 0),
    A3 = xa_simd_vmovq_xr(
        xa_asm(A2, mov_rr(0, 14), shr_ri(0, 44), mov_rr(9, 3), shl_ri(9, 20), or_rr(0, 9), and_rr(0, 10)),
        17,
        0
    ),
    A4 = xa_simd_vmovq_xr(
        xa_asm(A3, mov_rr(0, 3), shr_ri(0, 24), mov_rr(9, 5), shl_ri(9, 40), or_rr(0, 9)),
        18,
        0
    ),
    A5 = xa_asm(
        A4,
        xor_rr(0, 0),
        mov_rm(8, 4, 1056),
        mov_rm(9, 8, 40),
        shr_ri(9, 10),
        label(".Lifma_aad_lp"),
        test_ri(9, 1),
        jcc("e", ".Lifma_aad_sq")
    ),
    A6 = xa_asm(
        xa_simd_ifma_xmul(A5),
        label(".Lifma_aad_sq"),
        xor_rr(0, 0),
        shr_ri(9, 1),
        jcc("e", ".Lifma_aad_dn")
    ),
    A7 = xa_simd_ifma_set_mul(
        xa_simd_ifma_xmul(
            xa_simd_vmovq64(
                xa_simd_vmovq64(
                    xa_simd_vmovq64(
                        xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(A6, 0, 0, 16), 0, 1, 17), 0, 2, 18),
                        0,
                        16,
                        3
                    ),
                    0,
                    17,
                    4
                ),
                0,
                18,
                5
            )
        )
    ),
    A8 = xa_asm(
        xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(A7, 0, 16, 0), 0, 17, 1), 0, 18, 2),
        jmp(".Lifma_aad_lp"),
        label(".Lifma_aad_dn")
    ),
    A9 = xa_asm(xa_simd_vmovq_rx(A8, 0, 16), mov_rm(8, 4, 1168), add_rr(8, 0), mov_mr(4, 1168, 8)),
    A10 = xa_asm(xa_simd_vmovq_rx(A9, 0, 17), mov_rm(8, 4, 1176), add_rr(8, 0), mov_mr(4, 1176, 8)),
    xa_asm(xa_simd_vmovq_rx(A10, 0, 18), mov_rm(8, 4, 1184), add_rr(8, 0), mov_mr(4, 1184, 8)).

%% Finalize 8-way ZMM IFMA Poly1305: multiply by R_comb, hsum, fold H_aad, carry-propagate -> scalar (r14, rbx=3, rbp=5).
% local
xa_simd_ifma_finish(Acc) ->
    A0 = xa_simd_vpxorq(
        xa_simd_vpxorq(
            xa_simd_vpxorq(
                xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(Acc, 2, 19, 19, 19), 2, 20, 20, 20), 2, 21, 21, 21),
                2,
                22,
                22,
                22
            ),
            2,
            23,
            23,
            23
        ),
        2,
        24,
        24,
        24
    ),
    A1 = xa_simd_ifma_fold_aad(xa_simd_ifma_hsum(xa_simd_ifma_carry(xa_simd_ifma_macc(A0, 2176), 2), 0)),
    xa_asm(
        A1,
        label(".Lifma_fin_pack"),
        mov_rm(8, 4, 1168),
        mov_rm(9, 4, 1176),
        mov_rm(10, 4, 1184),
        mov_ri(2, 17592186044415),
        mov_ri(0, 4398046511103),
        mov_rr(3, 8),
        shr_ri(3, 44),
        and_rr(8, 2),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 44),
        and_rr(9, 2),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 42),
        and_rr(10, 0),
        add_rr(8, 3),
        shl_ri(3, 2),
        add_rr(8, 3),
        mov_rr(3, 8),
        shr_ri(3, 44),
        and_rr(8, 2),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 44),
        and_rr(9, 2),
        add_rr(10, 3),
        mov_rr(14, 9),
        shl_ri(14, 44),
        or_rr(14, 8),
        mov_rr(3, 9),
        shr_ri(3, 20),
        mov_rr(5, 10),
        shl_ri(5, 24),
        or_rr(3, 5),
        mov_rr(5, 10),
        shr_ri(5, 40)
    ).

%% Initialize horizontal 16-block ChaCha20 ZMM state (zmm16..23, zmm27=0) for the non-IFMA path (preserves r1,r6,r7,r11).
% local
xa_simd_cc16_hsetup(Acc) ->
    A0 = xa_simd_ldq(Acc, 9, 4, 1056),
    A1 = xa_simd_zbcast(
        xa_simd_store_u32s(A0, 0, 1104, [1634760805, 857760878, 2036477234, 1797285236]),
        16,
        4,
        1104
    ),
    A2 = xa_simd_zbcast(xa_simd_zbcast(xa_simd_ldq(A1, 0, 9, 0), 17, 0, 0), 18, 0, 16),
    A3 = xa_asm(
        xa_simd_ldq(A2, 8, 9, 8),
        mov_ri(0, 1),
        mov_mr32(4, 1024, 0),
        mov_rm32(0, 8, 0),
        mov_mr32(4, 1028, 0),
        mov_rm32(0, 8, 4),
        mov_mr32(4, 1032, 0),
        mov_rm32(0, 8, 8),
        mov_mr32(4, 1036, 0)
    ),
    A4 = xa_simd_zld(
        xa_simd_store_u32s(
            xa_simd_zbcast(A3, 19, 4, 1024),
            0,
            1104,
            [0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0]
        ),
        24,
        4,
        1104
    ),
    A5 = xa_simd_zbcast(
        xa_simd_store_u32s(xa_simd_zaddd(A4, 19, 19, 24), 0, 1104, [4, 0, 0, 0]),
        24,
        4,
        1104
    ),
    A6 = xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(A5, 20, 19, 24), 21, 20, 24), 22, 21, 24),
    xa_simd_zxor(
        xa_simd_zbcast(xa_simd_store_u32s(A6, 0, 1104, [16, 0, 0, 0]), 23, 4, 1104),
        27,
        27,
        27
    ).

%% Prologue + in-leaf block-0 Poly1305 OTK for rt_aead_chacha20_avx512 (3904 B = 61 x 64 B frame, preserves r7 = ctx).
% local
xa_simd_cc16_setup(Acc) ->
    A0 = xa_simd_stq(
        xa_asm(Acc, label("rt_aead_chacha20_avx512"), push(3), push(5), push(14), sub_ri(4, 3904)),
        4,
        1056,
        7
    ),
    xa_simd_cc16_mid(
        xa_asm(
            xa_simd_ldq(A0, 8, 7, 40),
            cmp_ri(8, 960),
            jcc("be", ".Lcz16_small"),
            mov_rm(2, 7, 64),
            test_rr(2, 2),
            jcc("e", ".Lcz16_se"),
            cmp_ri(8, 1024),
            jcc("ae", ".Lcz16_open"),
            label(".Lcz16_se"),
            mov_rm(2, 7, 80),
            test_ri(2, 128),
            jcc("e", ".Lcz16_g1"),
            cmp_ri(8, 1024),
            jcc("ae", ".Lifma_go"),
            label(".Lcz16_g1"),
            cmp_ri(8, 1024),
            jcc("ae", ".Lcz16_vg")
        )
    ).

%% 961..1023 bytes: the keystream batch (blocks 1..16 at [rsp + 0..1023]) stitched with the GPR block 0, the key and AAD,
%% then the shared tail.
% local
xa_simd_cc16_mid(Acc) ->
    A0 = xa_simd_cc16_otk(xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(Acc), ".Lcz16_mb", true), 4, 1104),
    xa_asm(xa_simd_cc16_aadio(A0, ".Lcz16_maad"), jmp(".Lcz16_t8_go")).

%% Load the Poly1305 one-time key r || s from [base + disp]: clamped r0 in r11, r1 and s1 at [rsp + 1064/1072], pad s
%% at [rsp + 1040..1055], and h = 0.
% local
xa_simd_cc16_otk(Acc, Base, Disp) ->
    A1 = xa_simd_ldq(Acc, 11, Base, Disp),
    A2 = xa_simd_ldq(xa_asm(A1, mov_ri(8, 1152921487695413247), and_rr(11, 8)), 9, Base, (Disp + 8)),
    A3 = xa_simd_stq(xa_asm(A2, mov_ri(8, 1152921487695413244), and_rr(9, 8)), 4, 1064, 9),
    A4 = xa_simd_stq(xa_asm(A3, mov_rr(10, 9), shr_ri(10, 2), add_rr(10, 9)), 4, 1072, 10),
    A5 = xa_simd_stq(
        xa_simd_ldq(xa_simd_stq(xa_simd_ldq(A4, 8, Base, (Disp + 16)), 4, 1040, 8), 8, Base, (Disp + 24)),
        4,
        1048,
        8
    ),
    xa_asm(A5, xor_rr(14, 14), xor_rr(3, 3), xor_rr(5, 5)).

%% AAD pass (label prefix `p`) and payload state: rsi = in, rdi = out, rcx = ciphertext base (in for open, out for
%% seal), remaining length at [rsp + 1080], ciphertext base at [rsp + 1096]; leaves rax = ctx.
% local
xa_simd_cc16_aadio(Acc, P) ->
    xa_simd_cc16_io(xa_simd_poly_buf(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(Acc, 0, 4, 1056), 1, 0, 16), 6, 0, 24), P)).

%% Payload state only (rsi, rdi, rcx, [rsp + 1080], [rsp + 1096] as above); leaves rax = ctx.
% local
xa_simd_cc16_io(Acc) ->
    A2 = xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(Acc, 0, 4, 1056), 6, 0, 32), 7, 0, 48), 8, 0, 40),
    xa_simd_stq(
        xa_asm(
            xa_simd_ldq(xa_asm(xa_simd_stq(A2, 4, 1080, 8), mov_rr(1, 7)), 8, 0, 64),
            test_rr(8, 8),
            cmovcc("ne", 1, 6)
        ),
        4,
        1096,
        1
    ).

%% in_len <= 960: one keystream batch with lane 15 counter 16 -> 0, so blocks 1..15 land at [rsp + 0..959] and
%% block 0 (the OTK) at [rsp + 960..1023]; then the AAD pass and the shared tail (zero scalar block-0 call).
% local
xa_simd_cc16_small(Acc) ->
    A0 = xa_simd_zst(xa_simd_cc16_hsetup(xa_asm(Acc, label(".Lcz16_small"))), 4, 1104, 27),
    A1 = xa_simd_zxor(xa_simd_zld(xa_asm(A0, mov_ri(0, 16), mov_mr32(4, 1152, 0)), 24, 4, 1104), 22, 22, 24),
    A2 = xa_simd_cc16_aadio(
        xa_simd_cc16_otk(xa_simd_cc16_batch(A1, ".Lcz16_bs", true), 4, 960),
        ".Lcz16_saad"
    ),
    xa_asm(xa_simd_ldq(A2, 0, 4, 1080), cmp_ri(0, 0), jcc("e", ".Lcz16_hr"), jmp(".Lcz16_t8_go")).

% local
xa_simd_cc16_adv(Acc) ->
    xa_simd_stq(
        xa_asm(xa_simd_ldq(xa_asm(Acc, add_ri(6, 1024), add_ri(7, 1024)), 0, 4, 1080), sub_ri(0, 1024)),
        4,
        1080,
        0
    ).

%% Stitched IFMA bulk seal path (invoked when flags&128 and in_len >= 1024; the open hashing loop is shared).
% local
xa_simd_cc16_ifma_path(Acc) ->
    A0 = xa_simd_cc16_ifma_b0(
        xa_simd_vcc_init(xa_simd_cc16_io(xa_asm(Acc, label(".Lifma_go")))),
        ".Lifma_k",
        nil
    ),
    A2 = xa_simd_ifma_poly_init(xa_simd_cc16_otk_aad(A0, ".Lifma_aad")),
    A3 = xa_asm(
        xa_simd_ldq(
            xa_asm(xa_simd_zaddd(xa_simd_zld(A2, 30, 4, 3840), 30, 30, 31), label(".Lifma_lp")),
            0,
            4,
            1080
        ),
        cmp_ri(0, 1024),
        jcc("b", ".Lifma_lpend")
    ),
    A4 = xa_asm(
        xa_simd_cc16_adv(xa_simd_vcc_out(xa_simd_ifma_stitched_rnds(xa_simd_vcc_load_lp(A3, 0), 0), nil)),
        jmp(".Lifma_lp"),
        label(".Lifma_lpend")
    ),
    A5 = xa_simd_ifma_poly1024_lp(xa_asm(A4, label(".Lifma_ohash")), 0),
    A6 = xa_simd_ifma_finish(xa_simd_cc16_more(A5, ".Lifma_ohash")),
    A7 = xa_asm(xa_simd_ldq(A6, 0, 4, 1080), cmp_ri(0, 0), jcc("e", ".Lcz16_hr")),
    xa_asm(xa_simd_vcc_batch(A7, ".Lifma_bt", true), jmp(".Lcz16_t8_go")).

%% IFMA batch 0 (in_len >= 1024, label prefix `p`): vertical 16-block ChaCha20 rounds stitched 1:1 with the GPR block-0
%% double rounds (independent integer and vector pipes), so the Poly1305 key costs no extra latency. Seal (`ks` nil)
%% XORs [rsi] -> [rdi] and advances (its ciphertext hashing lags one batch); open (`ks` t) keeps the keystream at
%% [rsp + 0..1023]. Block 0 lands at [rsp + 1104..1135].
% local
xa_simd_cc16_ifma_b0(Acc, P, Ks) ->
    A0 = xa_asm(xa_simd_g1_init(xa_simd_vcc_load_lp(Acc, 0), 1056, 1104), label((P ++ "_r"))),
    A1 = xa_simd_merge2(
        A0,
        lists:reverse(xa_simd_g1_dround(nil, 1104)),
        lists:reverse(xa_simd_vcc_dround(nil))
    ),
    A2 = xa_simd_g1_fin(xa_asm(xa_simd_gm(A1, [131], 5, 4, 1152, [1]), jcc("ne", (P ++ "_r"))), 1056, 1104),
    case al_truthy(Ks) of
        true -> xa_simd_vcc_out(A2, true);
        false -> xa_simd_cc16_adv(xa_simd_vcc_out(xa_asm(A2, mov_rm(6, 7, 32), mov_rm(7, 7, 48)), nil))
    end.

%% rsi = in, rdi = out (rax = ctx).
% local
xa_simd_cc16_inout(Acc) ->
    xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(Acc, 0, 4, 1056), 6, 0, 32), 7, 0, 48).

%% Jump to `lbl` while rcx is below the ciphertext base + (in_len & -1024), the end of the whole 1024-byte batches.
% local
xa_simd_cc16_more(Acc, Lbl) ->
    xa_asm(
        xa_simd_addq_m(
            xa_asm(xa_simd_ldq(xa_simd_ldq(Acc, 0, 4, 1056), 0, 0, 40), and_ri(0, -1024)),
            0,
            4,
            1096
        ),
        cmp_rr(1, 0),
        jcc("b", Lbl)
    ).

%% Open, in_len >= 1024: block 0 stitched into a keystream batch kept at [rsp + 0..1023] (blocks 1..16), the key and the
%% AAD, then every whole ciphertext batch is hashed from the input (IFMA at .Lifma_ohash, else 8-way vpmuludq) and the
%% tail at .Lcz16_hr. [rsp + 1080] = 0 routes both finishes to .Lcz16_hr; nothing is written before .Lcz16_dec (rsi and
%% rdi are still reloaded with in and out, so even the statically reachable seal-tail XOR only names the output).
% local
xa_simd_cc16_open(Acc) ->
    A0 = xa_asm(
        xa_simd_cc16_io(xa_asm(Acc, label(".Lcz16_open"))),
        mov_rm(2, 0, 80),
        test_ri(2, 128),
        jcc("e", ".Lcz16_ovp")
    ),
    A1 = xa_simd_cc16_otk_aad(xa_simd_cc16_ifma_b0(xa_simd_vcc_init(A0), ".Lifma_ok", true), ".Lifma_oaad"),
    A2 = xa_asm(
        xa_simd_stq(xa_asm(xa_simd_cc16_inout(xa_simd_ifma_poly_init(A1)), xor_rr(0, 0)), 4, 1080, 0),
        jmp(".Lifma_ohash"),
        label(".Lcz16_ovp")
    ),
    A3 = xa_simd_cc16_otk_aad(
        xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(A2), ".Lcz16_og", true),
        ".Lcz16_oaad"
    ),
    A4 = xa_simd_p5_steps(
        xa_simd_p5_addchunk(xa_simd_p5_load_state(xa_simd_p5_init(xa_simd_cc16_inout(A3)), 2112, 2432)),
        7
    ),
    A5 = xa_asm(
        xa_simd_stq(xa_asm(xa_simd_p5_store_h(A4), xor_rr(0, 0)), 4, 1080, 0),
        jmp(".Lcz16_ohc"),
        label(".Lcz16_ohb")
    ),
    A6 = xa_asm(
        xa_simd_p5_store_h(xa_simd_p5_steps(xa_simd_p5_load_state(A5, 2112, 2432), 8)),
        label(".Lcz16_ohc")
    ),
    xa_asm(xa_simd_cc16_more(A6, ".Lcz16_ohb"), jmp(".Lcz16_pfin")).

%% XOR n x 64 bytes at [rsi] with the keystream at [rsp + 0..] into [rdi] through zmm24 (each load precedes its store,
%% so in == out is safe).
% local
xa_simd_ks_xor(Acc, I, N) ->
    case (I >= N) of
        true -> Acc;
        false ->
            O = (64 * I),
            xa_simd_ks_xor(
                xa_simd_zst(xa_simd_zxorm(xa_simd_zld(Acc, 24, 6, O), 24, 24, 4, O), 7, O, 24),
                (I + 1),
                N
            )
    end.

%% Entry label `p`: XOR the [rsp + rem] remaining bytes at [rsi] with the keystream at [rsp + ks] into [rdi], 8 then 1
%% bytes at a time, then fall through to label `done` (clobbers rax, rdx, r9, r10; in == out safe).
% local
xa_simd_ks_tail(Acc, P, Rem, Ks, Done) ->
    A0 = xa_asm(
        xa_simd_ldq(xa_asm(Acc, label(P)), 0, 4, Rem),
        mov_rr(9, 4),
        add_ri(9, Ks),
        label((P ++ "8")),
        cmp_ri(0, 8),
        jcc("b", (P ++ "1")),
        mov_rm(10, 6, 0)
    ),
    xa_asm(
        xa_simd_xorq_m(A0, 10, 9, 0),
        mov_mr(7, 0, 10),
        add_ri(6, 8),
        add_ri(7, 8),
        add_ri(9, 8),
        sub_ri(0, 8),
        jmp((P ++ "8")),
        label((P ++ "1")),
        cmp_ri(0, 0),
        jcc("e", Done),
        label((P ++ "1l")),
        movzx_rm8(10, 6, 0),
        movzx_rm8(2, 9, 0),
        xor_rr(10, 2),
        mov_mr8(7, 0, 10),
        add_ri(6, 1),
        add_ri(7, 1),
        add_ri(9, 1),
        sub_ri(0, 1),
        jcc("ne", (P ++ "1l")),
        label(Done)
    ).

%% Open after its tag verified: XOR the input into the output. The first 1024 bytes (or a whole input below 1024 bytes)
%% use the keystream kept at [rsp + 0..1023]; later batches continue at counter 17 (vertical when IFMA set up the open,
%% else horizontal) and the tail goes through [rsp + 0..1023] again. Returns 1 through .Lcz16_ex.
% local
xa_simd_cc16_dec(Acc) ->
    A0 = xa_asm(
        xa_simd_ldq(xa_simd_cc16_io(xa_asm(Acc, label(".Lcz16_dec"))), 8, 4, 1080),
        cmp_ri(8, 1024),
        jcc("b", ".Lcz16_dt")
    ),
    A1 = xa_asm(
        xa_simd_cc16_adv(xa_simd_ks_xor(A0, 0, 16)),
        mov_rm(0, 4, 1056),
        mov_rm(0, 0, 80),
        test_ri(0, 128),
        jcc("ne", ".Lcz16_dv")
    ),
    A2 = xa_simd_zaddd(
        xa_simd_zaddd(
            xa_simd_zaddd(xa_simd_zaddd(xa_simd_cc16_hsetup(A1), 19, 19, 23), 20, 20, 23),
            21,
            21,
            23
        ),
        22,
        22,
        23
    ),
    A3 = xa_asm(
        xa_simd_ldq(xa_asm(A2, label(".Lcz16_dhl")), 0, 4, 1080),
        cmp_ri(0, 1024),
        jcc("b", ".Lcz16_dht")
    ),
    A4 = xa_asm(
        xa_simd_cc16_adv(xa_simd_cc16_batch(A3, ".Lcz16_dhb", nil)),
        jmp(".Lcz16_dhl"),
        label(".Lcz16_dht"),
        cmp_ri(0, 0),
        jcc("e", ".Lcz16_dok")
    ),
    A5 = xa_asm(xa_simd_cc16_batch(A4, ".Lcz16_dhk", true), jmp(".Lcz16_dt"), label(".Lcz16_dv")),
    A6 = xa_simd_zaddd(
        xa_simd_zld(xa_simd_zbcastd(xa_simd_store_u32s(A5, 0, 3800, [16]), 31, 4, 3800), 30, 4, 3840),
        30,
        30,
        31
    ),
    A7 = xa_asm(
        xa_simd_ldq(xa_asm(A6, label(".Lcz16_dvl")), 0, 4, 1080),
        cmp_ri(0, 1024),
        jcc("b", ".Lcz16_dvt")
    ),
    A8 = xa_asm(
        xa_simd_cc16_adv(xa_simd_vcc_batch(A7, ".Lcz16_dvb", nil)),
        jmp(".Lcz16_dvl"),
        label(".Lcz16_dvt"),
        cmp_ri(0, 0),
        jcc("e", ".Lcz16_dok")
    ),
    A9 = xa_simd_ks_tail(xa_simd_vcc_batch(A8, ".Lcz16_dvk", true), ".Lcz16_dt", 1080, 0, ".Lcz16_dok"),
    xa_asm(A9, mov_ri(8, 1), jmp(".Lcz16_ex")).

% local
xa_simd_cc16_body(Acc) ->
    A4 = xa_asm(Acc, label(".Lcz16_vg")),
    A5 = xa_simd_p5_store_h(
        xa_simd_p5_steps(
            xa_simd_p5_addchunk(
                xa_simd_p5_load_state(
                    xa_simd_p5_init(
                        xa_simd_cc16_otk_aad(
                            xa_simd_cc16_adv(xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(xa_simd_cc16_io(A4)), ".Lcz16_g1b", nil)),
                            ".Lcz16_vaad"
                        )
                    ),
                    2112,
                    2432
                )
            ),
            7
        )
    ),
    A6 = xa_asm(
        xa_simd_ldq(xa_asm(A5, label(".Lcz16_lp")), 0, 4, 1080),
        cmp_ri(0, 1024),
        jcc("b", ".Lcz16_pfin")
    ),
    A7 = xa_asm(
        xa_simd_p5_store_h(
            xa_simd_p5_steps(
                xa_simd_p5_load_state(xa_simd_cc16_adv(xa_simd_cc16_batch(A6, ".Lcz16_b1", nil)), 2112, 2432),
                8
            )
        ),
        jmp(".Lcz16_lp")
    ),
    A7b = xa_asm(xa_simd_p5_finish(xa_asm(A7, label(".Lcz16_pfin"))), jmp(".Lcz16_tail")),
    A7c = xa_simd_cc16_small(xa_simd_cc16_ifma_path(A7b)),
    A8 = xa_asm(
        xa_simd_ldq(xa_asm(xa_simd_cc16_open(A7c), label(".Lcz16_tail")), 0, 4, 1080),
        cmp_ri(0, 0),
        jcc("e", ".Lcz16_hr")
    ),
    A8b = xa_asm(
        xa_simd_cc16_batch(A8, ".Lcz16_bt", true),
        label(".Lcz16_t8_go"),
        mov_rm(0, 4, 1056),
        mov_rm(8, 0, 64),
        test_rr(8, 8),
        jcc("ne", ".Lcz16_hr")
    ),
    A10 = xa_simd_ks_tail(A8b, ".Lcz16_txor", 1080, 0, ".Lcz16_hr"),
    A11 = xa_simd_ldq(
        xa_simd_addq_m(xa_simd_ldq(xa_simd_ldq(A10, 0, 4, 1056), 6, 0, 40), 6, 4, 1096),
        0,
        4,
        1056
    ),
    A12 = xa_simd_poly_buf(xa_asm(A11, sub_rr(6, 1)), ".Lcz16_ct"),
    A13 = xa_simd_ldq(xa_simd_stq(xa_simd_ldq(xa_simd_ldq(A12, 0, 4, 1056), 8, 0, 24), 4, 1024, 8), 8, 0, 40),
    xa_simd_poly_blk(xa_simd_stq(A13, 4, 1032, 8), 4, 1024).

% local
xa_rt_aead_chacha20_avx512_onto(Acc) ->
    A0 = xa_simd_cc16_body(xa_simd_cc16_setup(Acc)),
    A1 = xa_simd_adc_ri8(xa_asm(A0, mov_rr(8, 14), add_ri(8, 5), mov_rr(9, 3)), 9, 0),
    A2 = xa_asm(xa_simd_adc_ri8(A1, 5, 0), shr_ri(5, 2), cmovcc("ne", 14, 8), cmovcc("ne", 3, 9)),
    A3 = xa_simd_adcq_m(xa_simd_addq_m(A2, 14, 4, 1040), 3, 4, 1048),
    A4 = xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A3, 0, 4, 1056), 2, 0, 56), 8, 0, 64),
    A5 = xa_asm(
        xa_simd_stq(xa_simd_stq(xa_asm(A4, test_rr(8, 8), jcc("ne", ".Lcz16_chk")), 2, 0, 14), 2, 8, 3),
        mov_ri(8, 1),
        jmp(".Lcz16_ex"),
        label(".Lcz16_chk")
    ),
    A6 = xa_asm(
        xa_simd_xorq_m(xa_simd_xorq_m(A5, 14, 2, 0), 3, 2, 8),
        xor_rr(8, 8),
        or_rr(14, 3),
        jcc("e", ".Lcz16_dec")
    ),
    A8 = xa_simd_wipe64(xa_simd_zxor(xa_asm(A6, label(".Lcz16_ex")), 0, 0, 0), 0, 61),
    A9 = xa_simd_zero_hi_zmms(xa_simd_vzeroall(A8), 16, 31),
    xa_simd_cc16_dec(
        xa_asm(
            A9,
            mov_rr(0, 8),
            xor_rr(11, 11),
            xor_rr(10, 10),
            xor_rr(9, 9),
            xor_rr(8, 8),
            xor_rr(2, 2),
            xor_rr(1, 1),
            xor_rr(6, 6),
            xor_rr(7, 7),
            add_ri(4, 3904),
            pop(14),
            pop(5),
            pop(3),
            ret()
        )
    ).

%% Load and bswap 4x4 message qwords from [r14] into ymm0..3 and store W[0..15]+K[0..15] to [rsp+0..127].
% local
xa_simd_sha512_load(Acc, I) ->
    case (I > 3) of
        true -> Acc;
        false ->
            Off = (32 * I),
            A0 = xa_simd_ypshufb(xa_simd_yld64(Acc, I, 14, Off), I, I, 15),
            A1 = xa_simd_yst64(xa_simd_ypaddqm(A0, 4, I, 15, Off), 4, Off, 4),
            xa_simd_sha512_load(A1, (I + 1))
    end.

%% Compute 4-word schedule step `s` (0..3) into ring ymm(s) and W+K into ymm4 (caller stores ymm4 after round 4s+3).
% local
xa_simd_sha512_sched4(Acc, S) ->
    Y0 = al_mod(S, 4),
    Y1 = al_mod((S + 1), 4),
    Y2 = al_mod((S + 2), 4),
    Y3 = al_mod((S + 3), 4),
    Off = (32 * S),
    A0 = xa_simd_yalignq(xa_simd_yalignq(Acc, 4, Y1, Y0, 1), 5, Y3, Y2, 1),
    A1 = xa_simd_ytern(
        xa_simd_ysrlq(xa_simd_yprorq(xa_simd_yprorq(A0, 1, 6, 4, 1), 1, 7, 4, 8), 1, 8, 4, 7),
        1,
        6,
        7,
        8,
        150
    ),
    A2 = xa_simd_ypaddq(xa_simd_ypaddq(A1, Y0, Y0, 5), Y0, Y0, 6),
    A3 = xa_simd_yext128(A2, 4, Y3, 1),
    A4 = xa_simd_xpaddq(
        xa_simd_ytern(
            xa_simd_ysrlq(xa_simd_yprorq(xa_simd_yprorq(A3, 0, 6, 4, 19), 0, 7, 4, 61), 0, 8, 4, 6),
            0,
            6,
            7,
            8,
            150
        ),
        6,
        6,
        Y0
    ),
    A5 = xa_simd_yext128(
        xa_simd_ytern(
            xa_simd_ysrlq(xa_simd_yprorq(xa_simd_yprorq(A4, 0, 7, 6, 19), 0, 8, 6, 61), 0, 9, 6, 6),
            0,
            7,
            8,
            9,
            150
        ),
        5,
        Y0,
        1
    ),
    A6 = xa_simd_yins128(xa_simd_xpaddq(A5, 7, 7, 5), Y0, 6, 7, 1),
    xa_simd_ypaddqm(A6, 4, Y0, 15, Off).

%% 22-ALU zero-interference SHA-512 round: Ch(e,f,g) in r12, Sigma1(e) in r10, Sigma0(a) in r13, and carried
%% Maj(a,b,c) = ((a^b)&(b^c))^b in (ab, bc) run in parallel with zero register reuse between the e and a paths.
% local
xa_simd_sha512_rnd(Acc, T, Sv, Bc, Ab) ->
    A = al_nth(0, Sv),
    B = al_nth(1, Sv),
    C = al_nth(2, Sv),
    D = al_nth(3, Sv),
    E = al_nth(4, Sv),
    F = al_nth(5, Sv),
    G = al_nth(6, Sv),
    H = al_nth(7, Sv),
    A0 = xa_asm(xa_simd_addq_m(Acc, H, 4, (8 * T)), mov_rr(12, F), xor_rr(12, G)),
    A1 = xa_simd_rorx(xa_simd_rorx(A0, 10, E, 14), 11, E, 18),
    A2 = xa_asm(A1, and_rr(12, E), xor_rr(10, 11)),
    A3 = xa_asm(
        xa_simd_rorx(A2, 11, E, 41),
        xor_rr(12, G),
        xor_rr(10, 11),
        add_rr(H, 12),
        add_rr(H, 10),
        add_rr(D, H)
    ),
    A4 = xa_simd_rorx(xa_simd_rorx(A3, 13, A, 28), 11, A, 34),
    A5 = xa_asm(A4, mov_rr(Ab, A), xor_rr(Ab, B), xor_rr(13, 11)),
    A6 = xa_asm(
        xa_simd_rorx(A5, 11, A, 39),
        and_rr(Bc, Ab),
        xor_rr(13, 11),
        xor_rr(Bc, B),
        add_rr(13, Bc),
        add_rr(H, 13)
    ),
    A6.

% local
xa_simd_sha512_rot(Sv) ->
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

% local
xa_simd_push_n(Acc, Xs, N) ->
    case ((N == 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> al_cons(Acc, Xs);
        false -> xa_simd_push_n(al_cons(al_car(Xs), Acc), al_cdr(Xs), (N - 1))
    end.

% local
xa_simd_interleave(Acc, R, V) ->
    case ((R =:= nil orelse R =:= []) andalso (V =:= nil orelse V =:= [])) of
        true -> Acc;
        false ->
            Pr = xa_simd_push_n(Acc, R, 4),
            Pv = xa_simd_push_n(al_car(Pr), V, 1),
            xa_simd_interleave(al_car(Pv), al_cdr(Pr), al_cdr(Pv))
    end.

%% Emit 16 SHA-512 rounds (4 groups of 4); when `sched` is true, interleave `sched4(s)` and store W+K to [rsp+32s].
% local
xa_simd_sha512_16(Acc, S, Sv, Bc, Ab, Sched) ->
    case (S > 3) of
        true -> Acc;
        false ->
            T0 = (4 * S),
            Sv1 = xa_simd_sha512_rot(Sv),
            Sv2 = xa_simd_sha512_rot(Sv1),
            Sv3 = xa_simd_sha512_rot(Sv2),
            Sv4 = xa_simd_sha512_rot(Sv3),
            R = lists:reverse(xa_simd_sha512_rnd(
    xa_simd_sha512_rnd(
        xa_simd_sha512_rnd(xa_simd_sha512_rnd(nil, T0, Sv, Bc, Ab), (T0 + 1), Sv1, Ab, Bc),
        (T0 + 2),
        Sv2,
        Bc,
        Ab
    ),
    (T0 + 3),
    Sv3,
    Ab,
    Bc
)),
            V = case al_truthy(Sched) of
                true -> lists:reverse(xa_simd_sha512_sched4(nil, S));
                false -> nil
            end,
            A1 = xa_simd_interleave(Acc, R, V),
            A2 = case al_truthy(Sched) of
                true -> xa_simd_yst64(A1, 4, (32 * S), 4);
                false -> A1
            end,
            xa_simd_sha512_16(A2, (S + 1), Sv4, Bc, Ab, Sched)
    end.

% local
xa_simd_sha512_loadst(Acc, Regs, I) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xa_simd_sha512_loadst(xa_simd_ldq(Acc, al_car(Regs), 14, (8 * I)), al_cdr(Regs), (I + 1))
    end.

%% Davies-Meyer feed-forward keeping updated H[0..7] live in sv registers (zero reload / store-forwarding stall).
% local
xa_simd_sha512_addkeep(Acc, Regs, I) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Regs),
            Off = (8 * I),
            xa_simd_sha512_addkeep(
                xa_simd_stq(xa_simd_addq_m(Acc, R, 14, Off), 14, Off, R),
                al_cdr(Regs),
                (I + 1)
            )
    end.

% local
xa_simd_wipe32(Acc, Off, N) ->
    case (N == 0) of
        true -> Acc;
        false -> xa_simd_wipe32(xa_simd_yst64(Acc, 4, Off, 0), (Off + 32), (N - 1))
    end.

%% Emit `rt_sha512_blocks_avx512(rdi = st, rsi = blk, rdx = nblocks, rcx = kp) -> rax = 1`.
% local
xa_rt_sha512_avx512_onto(Acc) ->
    Sv = [0, 3, 1, 2, 6, 7, 8, 9],
    A0 = xa_asm(
        Acc,
        label("rt_sha512_blocks_avx512"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 232),
        mov_rr(15, 1)
    ),
    A1 = xa_asm(
        xa_simd_stq(xa_simd_stq(xa_simd_stq(A0, 4, 160, 7), 4, 168, 6), 4, 176, 2),
        mov_rr(10, 15),
        add_ri(10, 640),
        mov_mr(4, 184, 10)
    ),
    A2 = xa_simd_yld64(
        xa_simd_store_u32s(
            A1,
            0,
            128,
            [67438087, 66051, 202182159, 134810123, 67438087, 66051, 202182159, 134810123]
        ),
        15,
        4,
        128
    ),
    A3 = xa_simd_sha512_loadst(xa_asm(A2, mov_rm(14, 4, 160)), Sv, 0),
    A4 = xa_asm(A3, label(".Lsha512z_blk"), mov_rm(14, 4, 168)),
    A5 = xa_asm(
        xa_simd_sha512_load(A4, 0),
        add_ri(14, 128),
        mov_mr(4, 168, 14),
        mov_rr(5, 3),
        xor_rr(5, 1),
        add_ri(15, 128),
        label(".Lsha512z_r16")
    ),
    A6 = xa_asm(
        xa_simd_sha512_16(A5, 0, Sv, 5, 14, true),
        add_ri(15, 128),
        mov_rm(10, 4, 184),
        cmp_rr(15, 10),
        jcc("b", ".Lsha512z_r16")
    ),
    A7 = xa_simd_sha512_addkeep(
        xa_asm(xa_simd_sha512_16(A6, 0, Sv, 5, 14, nil), sub_ri(15, 640), mov_rm(14, 4, 160)),
        Sv,
        0
    ),
    A8 = xa_asm(
        A7,
        mov_rm(10, 4, 176),
        sub_ri(10, 1),
        mov_mr(4, 176, 10),
        jcc("ne", ".Lsha512z_blk"),
        vpxor_yyy(0, 0, 0)
    ),
    xa_asm(
        xa_simd_vzeroall(xa_simd_wipe32(A8, 0, 7)),
        xor_rr(10, 10),
        xor_rr(11, 11),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(7, 7),
        xor_rr(6, 6),
        xor_rr(2, 2),
        xor_rr(1, 1),
        mov_ri(0, 1),
        add_ri(4, 232),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        ret()
    ).

% local
xa_simd_rk_step(Acc, Dst, Src, Rcon, Shuf, Off) ->
    A1 = xa_simd_aeskeygen(Acc, 1, Src, Rcon),
    A2 = xa_asm(A1, pshufd_xxi(1, 1, Shuf), movdqa_xx(2, Dst)),
    A3 = xa_asm(xa_simd_pslldq(A2, 2, 4), pxor_xx(Dst, 2)),
    A4 = xa_asm(xa_simd_pslldq(A3, 2, 4), pxor_xx(Dst, 2)),
    xa_asm(xa_simd_pslldq(A4, 2, 4), pxor_xx(Dst, 2), pxor_xx(Dst, 1), movdqu_mx(4, Off, Dst)).

% local
xa_simd_aes256_exp_lp(Acc, Rcons, Off) ->
    A1 = xa_simd_rk_step(Acc, 0, 3, al_car(Rcons), 255, Off),
    case al_null(al_cdr(Rcons)) of
        true -> A1;
        false -> xa_simd_aes256_exp_lp(xa_simd_rk_step(A1, 3, 0, 0, 170, (Off + 16)), al_cdr(Rcons), (Off + 32))
    end.

%% Expand AES-256 key at `[base + disp]` into `[rsp + 0..239]`.
% local
xa_simd_aes256_expand(Acc, Base, Disp) ->
    xa_simd_aes256_exp_lp(
        xa_asm(
            Acc,
            movdqu_xm(0, Base, Disp),
            movdqu_xm(3, Base, (Disp + 16)),
            movdqu_mx(4, 0, 0),
            movdqu_mx(4, 16, 3)
        ),
        [1, 2, 4, 8, 16, 32, 64],
        32
    ).

% local
xa_simd_enc1_lp(Acc, Blk, Off) ->
    case (Off == 224) of
        true -> xa_simd_aesenclast(xa_asm(Acc, movdqu_xm(15, 4, 224)), Blk, 15);
        false -> xa_simd_enc1_lp(xa_simd_aesenc(xa_asm(Acc, movdqu_xm(15, 4, Off)), Blk, 15), Blk, (Off + 16))
    end.

% local
xa_simd_enc1(Acc, Blk) ->
    xa_simd_enc1_lp(xa_asm(Acc, movdqu_xm(15, 4, 0), pxor_xx(Blk, 15)), Blk, 16).

% local
xa_simd_enc4_lp(Acc, Off) ->
    case (Off == 224) of
        true ->
            A0 = xa_asm(Acc, movdqu_xm(15, 4, 224)),
            A1 = xa_simd_aesenclast(xa_simd_aesenclast(A0, 0, 15), 1, 15),
            xa_simd_aesenclast(xa_simd_aesenclast(A1, 2, 15), 3, 15);
        false ->
            A0_1 = xa_asm(Acc, movdqu_xm(15, 4, Off)),
            A1_1 = xa_simd_aesenc(xa_simd_aesenc(A0_1, 0, 15), 1, 15),
            xa_simd_enc4_lp(xa_simd_aesenc(xa_simd_aesenc(A1_1, 2, 15), 3, 15), (Off + 16))
    end.

% local
xa_simd_enc4(Acc) ->
    xa_simd_enc4_lp(
        xa_asm(Acc, movdqu_xm(15, 4, 0), pxor_xx(0, 15), pxor_xx(1, 15), pxor_xx(2, 15), pxor_xx(3, 15)),
        16
    ).

%% Two-step Montgomery POLYVAL reduction: dst = mont_red(lo, hi) with POLY at xmm7 (`low64 = 0xC200000000000000`).
%% Clobbers lo, hi, t.
% local
xa_simd_pv_red(Acc, Dst, Lo, Hi, T) ->
    A0 = xa_simd_pclmul(xa_asm(Acc, movdqa_xx(T, Lo)), T, 7, 0),
    A1 = xa_asm(A0, pshufd_xxi(Lo, Lo, 78), pxor_xx(Lo, T)),
    A2 = xa_simd_pclmul(xa_asm(A1, movdqa_xx(T, Lo)), T, 7, 0),
    xa_asm(A2, pshufd_xxi(Lo, Lo, 78), pxor_xx(Hi, Lo), pxor_xx(Hi, T), movdqa_xx(Dst, Hi)).

%% Single-block POLYVAL multiply: dst = polyval_mul(a, b) (xmm7 = POLY, clobbers xmm0..xmm4).
% local
xa_simd_pv_mul(Acc, Dst, A, B) ->
    A0 = xa_simd_pclmul(xa_asm(Acc, movdqa_xx(0, A)), 0, B, 0),
    A1 = xa_simd_pclmul(xa_asm(A0, movdqa_xx(1, A)), 1, B, 17),
    A2 = xa_simd_pclmul(
        xa_asm(A1, pshufd_xxi(2, A, 78), pxor_xx(2, A), pshufd_xxi(3, B, 78), pxor_xx(3, B)),
        2,
        3,
        0
    ),
    A3 = xa_asm(A2, pxor_xx(2, 0), pxor_xx(2, 1), movdqa_xx(3, 2)),
    A4 = xa_asm(xa_simd_pslldq(A3, 3, 8), pxor_xx(0, 3)),
    A5 = xa_asm(xa_simd_emit(A4, [102, 15, 115, 218, 8]), pxor_xx(1, 2)),
    xa_simd_pv_red(A5, Dst, 0, 1, 4).

%% Accumulate one Karatsuba term `(blk * [rsp+hoff])` into lo=xmm12, hi=xmm13, mid=xmm14 (`first` initializes).
% local
xa_simd_pv_acc(Acc, Blk, Hoff, Moff, First) ->
    A0 = xa_simd_pclmul(xa_asm(Acc, movdqu_xm(4, 4, Hoff), movdqa_xx(5, Blk)), 5, 4, 0),
    A1 = xa_simd_pclmul(xa_asm(A0, movdqa_xx(6, Blk)), 6, 4, 17),
    A2 = xa_simd_pclmul(
        xa_asm(A1, movdqu_xm(4, 4, Moff), pshufd_xxi(15, Blk, 78), pxor_xx(15, Blk)),
        15,
        4,
        0
    ),
    case al_truthy(First) of
        true -> xa_asm(A2, movdqa_xx(12, 5), movdqa_xx(13, 6), movdqa_xx(14, 15));
        false -> xa_asm(A2, pxor_xx(12, 5), pxor_xx(13, 6), pxor_xx(14, 15))
    end.

%% Finish Karatsuba fold of xmm12/13/14 and 2-step Montgomery reduction into xmm10.
% local
xa_simd_pv_fold4(Acc) ->
    A0 = xa_asm(Acc, pxor_xx(14, 12), pxor_xx(14, 13), movdqa_xx(4, 14)),
    A1 = xa_asm(xa_simd_pslldq(A0, 4, 8), pxor_xx(12, 4)),
    A2 = xa_asm(xa_simd_emit(A1, [102, 65, 15, 115, 222, 8]), pxor_xx(13, 14)),
    xa_simd_pv_red(A2, 10, 12, 13, 4).

%% 4-lane ZMM POLYVAL multiply-accumulate of `src` by H-quad `qreg` into lo=zmm8, hi=zmm9, mid=zmm14 (`first` initializes).
% local
xa_simd_zpv_acc(Acc, Src, Qreg, First) ->
    case al_truthy(First) of
        true ->
            A0 = xa_simd_zclmul(xa_simd_zclmul(Acc, 8, Src, Qreg, 0), 9, Src, Qreg, 17),
            A1 = xa_simd_zclmul(xa_simd_zclmul(A0, 14, Src, Qreg, 1), 12, Src, Qreg, 16),
            xa_simd_zxor(A1, 14, 14, 12);
        false ->
            A0_1 = xa_simd_zclmul(xa_simd_zclmul(Acc, 11, Src, Qreg, 0), 12, Src, Qreg, 17),
            A1_1 = xa_simd_zxor(xa_simd_zxor(A0_1, 8, 8, 11), 9, 9, 12),
            A2 = xa_simd_zclmul(xa_simd_zclmul(A1_1, 11, Src, Qreg, 1), 12, Src, Qreg, 16),
            xa_simd_ztern(A2, 14, 11, 12, 150)
    end.

%% Fold zmm14 into zmm8/zmm9, 2-step ZMM Montgomery reduce by zmm26 (POLY), horizontal XOR 4 lanes into xmm10.
% local
xa_simd_zpv_fold(Acc) ->
    A0 = xa_simd_zsrldq(xa_simd_zslldq(Acc, 12, 14, 8), 14, 14, 8),
    A1 = xa_simd_zxor(xa_simd_zxor(A0, 8, 8, 12), 9, 9, 14),
    A2 = xa_simd_zxor(xa_simd_zpshufd(xa_simd_zclmul(A1, 12, 8, 26, 0), 8, 8, 78), 8, 8, 12),
    A3 = xa_simd_ztern(xa_simd_zpshufd(xa_simd_zclmul(A2, 12, 8, 26, 0), 8, 8, 78), 9, 8, 12, 150),
    A4 = xa_simd_zxor(xa_simd_zshuf64(A3, 12, 9, 9, 238), 9, 9, 12),
    A5 = xa_simd_zxor(xa_simd_zshuf64(A4, 12, 9, 9, 85), 9, 9, 12),
    A6 = xa_simd_zxor(A5, 14, 14, 14),
    xa_simd_xxor(A6, 10, 9, 14).

%% ZMM lane-wise `dst = a * h` (dst != a, h; h in all lanes, POLY in zmm26; clobbers zmm11, zmm12, zmm14).
% local
xa_simd_zpv_mul(Acc, Dst, A, H) ->
    A0 = xa_simd_zclmul(xa_simd_zclmul(Acc, 11, A, H, 0), Dst, A, H, 17),
    A1 = xa_simd_zxor(xa_simd_zclmul(xa_simd_zclmul(A0, 14, A, H, 1), 12, A, H, 16), 14, 14, 12),
    A2 = xa_simd_zxor(
        xa_simd_zxor(xa_simd_zsrldq(xa_simd_zslldq(A1, 12, 14, 8), 14, 14, 8), 11, 11, 12),
        Dst,
        Dst,
        14
    ),
    A3 = xa_simd_zxor(xa_simd_zpshufd(xa_simd_zclmul(A2, 12, 11, 26, 0), 11, 11, 78), 11, 11, 12),
    xa_simd_ztern(xa_simd_zpshufd(xa_simd_zclmul(A3, 12, 11, 26, 0), 11, 11, 78), Dst, 11, 12, 150).

%% Emit POLYVAL pass over `rcx` bytes at `rsi` into `xmm10`: 16-block ZMM VPCLMULQDQ when flags&64 and len>=256,
%% then 4-block XMM PCLMULQDQ, 1-block XMM, and 1..15 zero-padded tail.
% local
xa_simd_pv_buf(Acc, P) ->
    Z0 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(Acc, 0, 4, 464), 0, 0, 72),
        test_ri(0, 64),
        jcc("e", (P ++ "_64")),
        cmp_ri(1, 256),
        jcc("b", (P ++ "_64")),
        movdqu_xm(0, 4, 368),
        movdqu_mx(4, 736, 0),
        movdqu_xm(0, 4, 352),
        movdqu_mx(4, 752, 0),
        movdqu_xm(0, 4, 336),
        movdqu_mx(4, 768, 0),
        movdqu_xm(0, 4, 320),
        movdqu_mx(4, 784, 0)
    ),
    Z1 = xa_simd_zld(xa_simd_zbcast(xa_simd_zbcast(Z0, 26, 4, 304), 25, 4, 368), 30, 4, 736),
    Z2 = xa_simd_zpv_mul(xa_simd_zpv_mul(xa_simd_zpv_mul(Z1, 29, 30, 25), 28, 29, 25), 27, 28, 25),
    Z3 = xa_simd_xxor(xa_simd_zxor(Z2, 14, 14, 14), 10, 10, 14),
    Z4 = xa_asm(Z3, label((P ++ "_z256")), cmp_ri(1, 256), jcc("b", (P ++ "_zdn"))),
    Z5 = xa_simd_zld(
        xa_simd_zld(xa_simd_zld(xa_simd_zxor(xa_simd_zld(Z4, 0, 6, 0), 0, 0, 10), 1, 6, 64), 2, 6, 128),
        3,
        6,
        192
    ),
    Z6 = xa_simd_zpv_fold(
        xa_simd_zpv_acc(
            xa_simd_zpv_acc(xa_simd_zpv_acc(xa_simd_zpv_acc(Z5, 0, 27, true), 1, 28, nil), 2, 29, nil),
            3,
            30,
            nil
        )
    ),
    Z7 = xa_asm(
        xa_simd_vzeroupper(
            xa_simd_zero_hi_zmms(
                xa_asm(Z6, add_ri(6, 256), sub_ri(1, 256), jmp((P ++ "_z256")), label((P ++ "_zdn"))),
                25,
                30
            )
        ),
        movdqu_xm(7, 4, 304),
        movdqu_xm(8, 4, 240)
    ),
    A0 = xa_asm(
        Z7,
        label((P ++ "_64")),
        cmp_ri(1, 64),
        jcc("b", (P ++ "_16")),
        movdqu_xm(0, 6, 0),
        pxor_xx(0, 10),
        movdqu_xm(1, 6, 16),
        movdqu_xm(2, 6, 32),
        movdqu_xm(3, 6, 48)
    ),
    A1 = xa_simd_pv_acc(
        xa_simd_pv_acc(
            xa_simd_pv_acc(xa_simd_pv_acc(A0, 0, 368, 432, true), 1, 352, 416, nil),
            2,
            336,
            400,
            nil
        ),
        3,
        320,
        384,
        nil
    ),
    A2 = xa_asm(
        xa_simd_pv_fold4(A1),
        add_ri(6, 64),
        sub_ri(1, 64),
        jmp((P ++ "_64")),
        label((P ++ "_16")),
        cmp_ri(1, 16),
        jcc("b", (P ++ "_rem")),
        movdqu_xm(0, 6, 0),
        pxor_xx(10, 0)
    ),
    A3 = xa_asm(
        xa_simd_pv_mul(A2, 10, 10, 8),
        add_ri(6, 16),
        sub_ri(1, 16),
        jmp((P ++ "_16")),
        label((P ++ "_rem")),
        cmp_ri(1, 0),
        jcc("e", (P ++ "_done")),
        xor_rr(0, 0)
    ),
    A4 = xa_asm(
        xa_simd_stq(xa_simd_stq(A3, 4, 288, 0), 4, 296, 0),
        xor_rr(9, 9),
        label((P ++ "_cp")),
        movzx_rm8(0, 6, 0),
        mov_rr(10, 4),
        add_ri(10, 288),
        add_rr(10, 9),
        mov_mr8(10, 0, 0),
        add_ri(6, 1),
        add_ri(9, 1),
        cmp_rr(9, 1),
        jcc("b", (P ++ "_cp")),
        movdqu_xm(0, 4, 288),
        pxor_xx(10, 0)
    ),
    xa_asm(xa_simd_pv_mul(A4, 10, 10, 8), label((P ++ "_done"))).

%% Broadcast AES-256 round keys [rsp + 0..239] into zmm16..zmm30 (15 round keys).
% local
xa_simd_z_load_rks(Acc, R) ->
    case (R > 14) of
        true -> Acc;
        false -> xa_simd_z_load_rks(xa_simd_zbcast(Acc, (16 + R), 4, (16 * R)), (R + 1))
    end.

%% Emit 14 AES-256 rounds on zmm0..zmm3 using zmm16..zmm30.
% local
xa_simd_z_enc16_lp(Acc, R) ->
    case (R == 14) of
        true ->
            xa_simd_zaesenc(
                xa_simd_zaesenc(
                    xa_simd_zaesenc(xa_simd_zaesenc(Acc, 0, 0, 30, true), 1, 1, 30, true),
                    2,
                    2,
                    30,
                    true
                ),
                3,
                3,
                30,
                true
            );
        false ->
            xa_simd_z_enc16_lp(
                xa_simd_zaesenc(
                    xa_simd_zaesenc(
                        xa_simd_zaesenc(xa_simd_zaesenc(Acc, 0, 0, (16 + R), nil), 1, 1, (16 + R), nil),
                        2,
                        2,
                        (16 + R),
                        nil
                    ),
                    3,
                    3,
                    (16 + R),
                    nil
                ),
                (R + 1)
            )
    end.

% local
xa_simd_z_enc16(Acc) ->
    xa_simd_z_enc16_lp(
        xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(Acc, 0, 0, 16), 1, 1, 16), 2, 2, 16), 3, 3, 16),
        1
    ).

%% Emit CTR-LE pass over `rcx` bytes from `rsi` -> `rdi` using counter in `xmm11` (ZMM 16-block when flags&64, else 4-block AES-NI).
% local
xa_simd_siv_ctr(Acc, P) ->
    A0 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(Acc, 0, 4, 464), 0, 0, 72),
        test_ri(0, 64),
        jcc("e", (P ++ "_a4")),
        cmp_ri(1, 256),
        jcc("b", (P ++ "_a4")),
        movdqu_mx(4, 288, 11)
    ),
    A1 = xa_simd_z_load_rks(A0, 0),
    A2 = xa_simd_zld(
        xa_simd_store_u32s(
            xa_simd_zbcast(A1, 13, 4, 288),
            0,
            480,
            [0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0]
        ),
        14,
        4,
        480
    ),
    A3 = xa_simd_zbcast(xa_simd_store_u32s(xa_simd_zaddd(A2, 13, 13, 14), 0, 480, [4, 0, 0, 0]), 15, 4, 480),
    A4 = xa_asm(A3, label((P ++ "_z16")), cmp_ri(1, 256), jcc("b", (P ++ "_zdn"))),
    A5 = xa_simd_zaddd(
        xa_simd_zaddd(
            xa_simd_zaddd(
                xa_simd_zaddd(xa_simd_zxor(xa_simd_zxor(A4, 14, 14, 14), 0, 13, 14), 1, 0, 15),
                2,
                1,
                15
            ),
            3,
            2,
            15
        ),
        13,
        3,
        15
    ),
    A6 = xa_simd_z_enc16(A5),
    A7 = xa_simd_zst(
        xa_simd_zxorm(
            xa_simd_zst(
                xa_simd_zxorm(
                    xa_simd_zst(
                        xa_simd_zxorm(xa_simd_zst(xa_simd_zxorm(A6, 0, 0, 6, 0), 7, 0, 0), 1, 1, 6, 64),
                        7,
                        64,
                        1
                    ),
                    2,
                    2,
                    6,
                    128
                ),
                7,
                128,
                2
            ),
            3,
            3,
            6,
            192
        ),
        7,
        192,
        3
    ),
    A8 = xa_asm(
        xa_simd_vzeroupper(
            xa_simd_zero_hi_zmms(
                xa_asm(A7, add_ri(6, 256), add_ri(7, 256), sub_ri(1, 256), jmp((P ++ "_z16")), label((P ++ "_zdn"))),
                16,
                30
            )
        ),
        movdqa_xx(11, 13)
    ),
    A9 = xa_asm(
        A8,
        label((P ++ "_a4")),
        movdqu_xm(5, 4, 448),
        label((P ++ "_64")),
        cmp_ri(1, 64),
        jcc("b", (P ++ "_16")),
        movdqa_xx(0, 11)
    ),
    A10 = xa_simd_paddd(
        xa_asm(
            xa_simd_paddd(
                xa_asm(xa_simd_paddd(xa_asm(xa_simd_paddd(A9, 11, 5), movdqa_xx(1, 11)), 11, 5), movdqa_xx(2, 11)),
                11,
                5
            ),
            movdqa_xx(3, 11)
        ),
        11,
        5
    ),
    A11 = xa_asm(
        xa_simd_enc4(A10),
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(7, 0, 0),
        movdqu_xm(4, 6, 16),
        pxor_xx(1, 4),
        movdqu_mx(7, 16, 1),
        movdqu_xm(4, 6, 32),
        pxor_xx(2, 4),
        movdqu_mx(7, 32, 2),
        movdqu_xm(4, 6, 48),
        pxor_xx(3, 4),
        movdqu_mx(7, 48, 3),
        add_ri(6, 64),
        add_ri(7, 64),
        sub_ri(1, 64),
        jmp((P ++ "_64")),
        label((P ++ "_16")),
        cmp_ri(1, 16),
        jcc("b", (P ++ "_rem")),
        movdqa_xx(0, 11)
    ),
    A12 = xa_asm(
        xa_simd_enc1(xa_simd_paddd(A11, 11, 5), 0),
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(7, 0, 0),
        add_ri(6, 16),
        add_ri(7, 16),
        sub_ri(1, 16),
        jmp((P ++ "_16")),
        label((P ++ "_rem")),
        cmp_ri(1, 0),
        jcc("e", (P ++ "_done")),
        movdqa_xx(0, 11)
    ),
    A13 = xa_asm(
        xa_simd_enc1(A12, 0),
        movdqu_mx(4, 288, 0),
        xor_rr(9, 9),
        label((P ++ "_cp")),
        movzx_rm8(0, 6, 0),
        mov_rr(10, 4),
        add_ri(10, 288),
        add_rr(10, 9),
        movzx_rm8(2, 10, 0),
        xor_rr(0, 2),
        mov_mr8(7, 0, 0),
        add_ri(6, 1),
        add_ri(7, 1),
        add_ri(9, 1),
        cmp_rr(9, 1),
        jcc("b", (P ++ "_cp")),
        label((P ++ "_done"))
    ),
    A13.

%% Derive auth_key ([rsp+240], xmm8) and enc_key ([rsp+256..287]) from key_gen_key + nonce, then expand enc_key and H^1..H^4.
% local
xa_simd_siv_setup(Acc) ->
    A0 = xa_simd_stq(
        xa_asm(Acc, label("rt_aead_aes256_gcm_siv_hw"), push(3), push(5), push(14), sub_ri(4, 1120)),
        4,
        464,
        7
    ),
    A1 = xa_simd_aes256_expand(xa_simd_ldq(A0, 7, 7, 0), 7, 0),
    A2 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(A1, 0, 4, 464), 6, 0, 8),
        xor_rr(0, 0),
        mov_mr32(4, 288, 0),
        mov_rm32(0, 6, 0),
        mov_mr32(4, 292, 0),
        mov_rm32(0, 6, 4),
        mov_mr32(4, 296, 0),
        mov_rm32(0, 6, 8),
        mov_mr32(4, 300, 0)
    ),
    A3 = xa_asm(
        xa_simd_store_u32s(A2, 0, 448, [1, 0, 0, 0]),
        movdqu_xm(5, 4, 448),
        movdqu_xm(0, 4, 288),
        movdqa_xx(1, 0)
    ),
    A4 = xa_simd_paddd(
        xa_asm(xa_simd_paddd(xa_asm(xa_simd_paddd(A3, 1, 5), movdqa_xx(2, 1)), 2, 5), movdqa_xx(3, 2)),
        3,
        5
    ),
    A5 = xa_simd_paddd(xa_asm(xa_simd_paddd(xa_asm(A4, movdqa_xx(8, 3)), 8, 5), movdqa_xx(9, 8)), 9, 5),
    A6 = xa_simd_enc1(xa_simd_enc1(xa_simd_enc4(A5), 8), 9),
    A7 = xa_asm(
        xa_simd_punpcklqdq(xa_simd_punpcklqdq(xa_simd_punpcklqdq(A6, 0, 1), 2, 3), 8, 9),
        movdqu_mx(4, 240, 0),
        movdqu_mx(4, 256, 2),
        movdqu_mx(4, 272, 8)
    ),
    A8 = xa_simd_aes256_expand(A7, 4, 256),
    A9 = xa_asm(
        xa_simd_store_u32s(A8, 0, 304, [0, -1040187392, 0, 0]),
        movdqu_xm(7, 4, 304),
        movdqu_xm(8, 4, 240),
        movdqu_mx(4, 320, 8),
        pshufd_xxi(0, 8, 78),
        pxor_xx(0, 8),
        movdqu_mx(4, 384, 0)
    ),
    A10 = xa_asm(
        xa_simd_pv_mul(A9, 9, 8, 8),
        movdqu_mx(4, 336, 9),
        pshufd_xxi(0, 9, 78),
        pxor_xx(0, 9),
        movdqu_mx(4, 400, 0)
    ),
    A11 = xa_asm(
        xa_simd_pv_mul(A10, 9, 9, 8),
        movdqu_mx(4, 352, 9),
        pshufd_xxi(0, 9, 78),
        pxor_xx(0, 9),
        movdqu_mx(4, 416, 0)
    ),
    A12 = xa_asm(
        xa_simd_pv_mul(A11, 9, 9, 8),
        movdqu_mx(4, 368, 9),
        pshufd_xxi(0, 9, 78),
        pxor_xx(0, 9),
        movdqu_mx(4, 432, 0)
    ),
    xa_asm(A12, pxor_xx(10, 10)).

%% Finalize POLYVAL length block, XOR nonce, mask bit 127, and encrypt under rk_enc into xmm10.
% local
xa_simd_siv_tag(Acc) ->
    A0 = xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(Acc, 0, 4, 464), 8, 0, 24), 9, 0, 40),
    A1 = xa_asm(A0, shl_ri(8, 3), shl_ri(9, 3)),
    A2 = xa_asm(xa_simd_stq(xa_simd_stq(A1, 4, 288, 8), 4, 296, 9), movdqu_xm(0, 4, 288), pxor_xx(10, 0)),
    A3 = xa_simd_pv_mul(A2, 10, 10, 8),
    A4 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(A3, 0, 4, 464), 6, 0, 8),
        mov_rm(8, 6, 0),
        mov_mr(4, 288, 8),
        mov_rm32(8, 6, 8),
        mov_mr(4, 296, 8),
        movdqu_xm(0, 4, 288),
        pxor_xx(10, 0)
    ),
    A5 = xa_simd_pand(
        xa_asm(xa_simd_store_u32s(A4, 0, 288, [-1, -1, -1, 2147483647]), movdqu_xm(0, 4, 288)),
        10,
        0
    ),
    xa_simd_enc1(A5, 10).

%% Emit `rt_aead_aes256_gcm_siv_hw(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
% local
xa_rt_aead_siv_onto(Acc) ->
    A0 = xa_simd_siv_setup(Acc),
    A1 = xa_asm(xa_simd_ldq(xa_simd_ldq(A0, 0, 4, 464), 8, 0, 64), test_rr(8, 8), jcc("ne", ".Lsiv_open")),
    A2 = xa_simd_pv_buf(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A1, 0, 4, 464), 6, 0, 16), 1, 0, 24), ".Lsiv_sa"),
    A3 = xa_simd_pv_buf(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A2, 0, 4, 464), 6, 0, 32), 1, 0, 40), ".Lsiv_sp"),
    A4 = xa_asm(xa_simd_siv_tag(A3), mov_rm(0, 4, 464), mov_rm(2, 0, 56), movdqu_mx(2, 0, 10)),
    A5 = xa_simd_por(
        xa_asm(
            xa_simd_store_u32s(A4, 0, 288, [0, 0, 0, -2147483648]),
            movdqa_xx(11, 10),
            movdqu_xm(0, 4, 288)
        ),
        11,
        0
    ),
    A6 = xa_simd_siv_ctr(
        xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A5, 0, 4, 464), 6, 0, 32), 1, 0, 40), 7, 0, 48),
        ".Lsiv_sc"
    ),
    A7 = xa_asm(A6, mov_ri(8, 1), jmp(".Lsiv_exit")),
    A8 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(xa_asm(A7, label(".Lsiv_open")), 0, 4, 464), 2, 0, 56),
        movdqu_xm(11, 2, 0)
    ),
    A9 = xa_simd_por(
        xa_asm(xa_simd_store_u32s(A8, 0, 288, [0, 0, 0, -2147483648]), movdqu_xm(0, 4, 288)),
        11,
        0
    ),
    A10 = xa_simd_siv_ctr(
        xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A9, 0, 4, 464), 6, 0, 32), 1, 0, 40), 7, 0, 48),
        ".Lsiv_oc"
    ),
    A11 = xa_simd_pv_buf(
        xa_asm(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A10, 0, 4, 464), 6, 0, 16), 1, 0, 24), pxor_xx(10, 10)),
        ".Lsiv_oa"
    ),
    A12 = xa_simd_pv_buf(
        xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A11, 0, 4, 464), 6, 0, 48), 1, 0, 40),
        ".Lsiv_op"
    ),
    A13 = xa_asm(
        xa_simd_siv_tag(A12),
        movdqu_mx(4, 288, 10),
        mov_rm(0, 4, 464),
        mov_rm(2, 0, 56),
        mov_rm(14, 4, 288),
        mov_rm(3, 4, 296)
    ),
    A14 = xa_asm(
        xa_simd_xorq_m(xa_simd_xorq_m(A13, 14, 2, 0), 3, 2, 8),
        mov_ri(8, 1),
        or_rr(14, 3),
        jcc("e", ".Lsiv_exit")
    ),
    A15 = xa_asm(xa_simd_ldq(xa_simd_ldq(A14, 1, 0, 40), 7, 0, 48), xor_rr(0, 0)),
    A16 = xa_asm(xa_simd_emit(A15, [243, 170]), xor_rr(8, 8), label(".Lsiv_exit")),
    A17 = xa_simd_zero_xmms(xa_simd_wipe16(xa_asm(A16, pxor_xx(1, 1)), 0, 70), 0),
    xa_asm(
        A17,
        mov_rr(0, 8),
        xor_rr(11, 11),
        xor_rr(10, 10),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(2, 2),
        xor_rr(1, 1),
        xor_rr(6, 6),
        xor_rr(7, 7),
        add_ri(4, 1120),
        pop(14),
        pop(5),
        pop(3),
        ret()
    ).

%% Copy `n` 16-byte blocks from `[src-base + src-off]` to `[dst-base + dst-off]` via xmm15 (legacy SSE only).
xa_aead_gcm_copy16(Acc, DstBase, DstOff, SrcBase, SrcOff, N) ->
    case (N == 0) of
        true -> Acc;
        false ->
            xa_aead_gcm_copy16(
                xa_asm(Acc, movdqu_xm(15, SrcBase, SrcOff), movdqu_mx(DstBase, DstOff, 15)),
                DstBase,
                (DstOff + 16),
                SrcBase,
                (SrcOff + 16),
                (N - 1)
            )
    end.

%% Emit `vpclmulqdq zmm_dst, zmm_a, [base + disp], imm8` (512-bit EVEX, disp8*64 compressed).
% local
xa_simd_zclmul_m(Acc, Dst, A, Base, Disp, Imm) ->
    xa_simd_evm(Acc, 2, 1, 3, 0, A, 68, Dst, Base, Disp, 64, Imm).

%% Emit `vinserti32x4 zmm_dst, zmm_src, [rsp + off], imm8`.
% local
xa_simd_zins_m(Acc, Dst, Src, Off, Imm) ->
    xa_simd_evm(Acc, 2, 1, 3, 0, Src, 56, Dst, 4, Off, 16, Imm).

%% Store Q quad `reg` to `[base + qoff]` and its Karatsuba middle `vpshufd(reg, 0x4E) ^ reg` to `[base + qkoff]`
%% (temporary zmm12).
% local
xa_simd_zst_q_qk(Acc, Base, Qoff, Qkoff, Reg) ->
    xa_simd_zst(
        xa_simd_zxor(xa_simd_zpshufd(xa_simd_zst(Acc, Base, Qoff, Reg), 12, Reg, 78), 12, 12, Reg),
        Base,
        Qkoff,
        12
    ).

%% Reduce `[lo, hi, mid]` lane-wise with the reduction constant at `[rsp + 1472]` into `hi` (temporary `t`).
% local
xa_simd_gcm_zreduce(Acc, Lo, Hi, Mid, T) ->
    A0 = xa_simd_zsrldq(xa_simd_zslldq(Acc, T, Mid, 8), Mid, Mid, 8),
    A1 = xa_simd_zclmul_m(xa_simd_zxor(xa_simd_zxor(A0, Lo, Lo, T), Hi, Hi, Mid), T, Lo, 4, 1472, 0),
    A2 = xa_simd_zclmul_m(xa_simd_zxor(xa_simd_zpshufd(A1, Lo, Lo, 78), Lo, Lo, T), T, Lo, 4, 1472, 0),
    xa_simd_ztern(xa_simd_zpshufd(A2, Lo, Lo, 78), Hi, Lo, T, 150).

%% Lane-wise GF(2^128) product `dst = a * h` reduced mod GCM polynomial at `[rsp + 1472]` (`a`, `h` preserved).
% local
xa_simd_gcm_zmulr(Acc, Dst, A, H, Lo, Mid, T) ->
    A0 = xa_simd_zclmul(
        xa_simd_zclmul(xa_simd_zclmul(xa_simd_zclmul(Acc, Lo, A, H, 0), Dst, A, H, 17), Mid, A, H, 1),
        T,
        A,
        H,
        16
    ),
    xa_simd_gcm_zreduce(xa_simd_zxor(A0, Mid, Mid, T), Lo, Dst, Mid, T).

%% Compute H power quads Q0..Q7 (H^16'..H^1', H^32'..H^17') and their Karatsuba middles Qk0..Qk7 into `[base + 448..1471]`,
%% reading H^1'..H^4' from `[rsp + 320..383]` and the broadcast reduction poly from `[rsp + 1472]`. Leaves Q0..Q3 in
%% zmm8, zmm4, zmm2, zmm0.
xa_aead_gcm_zhpow_to(Acc, Base) ->
    A0 = xa_simd_zins_m(
        xa_simd_zins_m(xa_simd_zins_m(xa_simd_zbcast(Acc, 0, 4, 368), 0, 0, 352, 1), 0, 0, 336, 2),
        0,
        0,
        320,
        3
    ),
    A1 = xa_simd_gcm_zmulr(xa_simd_zbcast(A0, 1, 4, 368), 2, 0, 1, 3, 5, 6),
    A2 = xa_simd_gcm_zmulr(
        xa_simd_gcm_zmulr(xa_simd_zshuf64(A1, 3, 2, 2, 0), 4, 0, 3, 5, 6, 7),
        8,
        2,
        3,
        9,
        12,
        14
    ),
    A3 = xa_simd_gcm_zmulr(
        xa_simd_gcm_zmulr(xa_simd_zshuf64(A2, 15, 8, 8, 0), 1, 8, 15, 3, 5, 6),
        7,
        4,
        15,
        9,
        12,
        14
    ),
    A4 = xa_simd_gcm_zmulr(xa_simd_gcm_zmulr(A3, 3, 2, 15, 5, 6, 9), 5, 0, 15, 6, 12, 14),
    A5 = xa_simd_zst_q_qk(
        xa_simd_zst_q_qk(
            xa_simd_zst_q_qk(xa_simd_zst_q_qk(A4, Base, 960, 448, 8), Base, 1024, 512, 4),
            Base,
            1088,
            576,
            2
        ),
        Base,
        1152,
        640,
        0
    ),
    xa_simd_zst_q_qk(
        xa_simd_zst_q_qk(
            xa_simd_zst_q_qk(xa_simd_zst_q_qk(A5, Base, 1216, 704, 1), Base, 1280, 768, 7),
            Base,
            1344,
            832,
            3
        ),
        Base,
        1408,
        896,
        5
    ).

%% Emit `vpclmulqdq zmm_dst, zmm_src, h, imm` where `h` is either a zmm register (`reg >= 0`) or `[r10 + off]` (`reg < 0`).
% local
xa_simd_zclmul_q(Acc, Dst, Src, Hreg, Qoff, Imm) ->
    case (Hreg >= 0) of
        true -> xa_simd_zclmul(Acc, Dst, Src, Hreg, Imm);
        false -> xa_simd_zclmul_m(Acc, Dst, Src, 10, Qoff, Imm)
    end.

%% Paired 2-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for quads `(j, j + 1)`: folds both products into
%% lo zmm8, hi zmm9, and Karatsuba middle zmm14 using 3-input `vpternlogq` (0x96) and direct memory operands for
%% Q / Qk (AES-128 Q0..Q3 stay in zmm27..zmm30; `first` initializes zmm8/zmm9/zmm14; `cA`/`cB` consumed).
xa_aead_gcm_zghash_k_pair(Acc, J, First, Nr, Q, Qk, Xin) ->
    Ca = (4 + J),
    Cb = (5 + J),
    RegP = ((Nr == 10) andalso (Q == 960)),
    Ha = case al_truthy(RegP) of
        true -> (27 + J);
        false -> -1
    end,
    Hb = case al_truthy(RegP) of
        true -> (28 + J);
        false -> -1
    end,
    Qa = (Q + (64 * J)),
    Qb = (Qa + 64),
    Qka = (Qk + (64 * J)),
    Qkb = (Qka + 64),
    A0 = xa_simd_z3(xa_simd_z3(Acc, 2, 0, 0, Ca, Ca, 31, -1), 2, 0, 0, Cb, Cb, 31, -1),
    A1 = case (al_truthy(Xin) andalso (J == 0)) of
        true -> xa_simd_zxor(A0, Ca, Ca, 10);
        false -> A0
    end,
    A2 = case al_truthy(First) of
        true -> xa_simd_zxor(xa_simd_zclmul_q(xa_simd_zclmul_q(A1, 8, Ca, Ha, Qa, 0), 12, Cb, Hb, Qb, 0), 8, 8, 12);
        false ->
            xa_simd_ztern(
                xa_simd_zclmul_q(xa_simd_zclmul_q(A1, 11, Ca, Ha, Qa, 0), 12, Cb, Hb, Qb, 0),
                8,
                11,
                12,
                150
            )
    end,
    A3 = case al_truthy(First) of
        true ->
            xa_simd_zxor(
                xa_simd_zclmul_q(xa_simd_zclmul_q(A2, 9, Ca, Ha, Qa, 17), 12, Cb, Hb, Qb, 17),
                9,
                9,
                12
            );
        false ->
            xa_simd_ztern(
                xa_simd_zclmul_q(xa_simd_zclmul_q(A2, 11, Ca, Ha, Qa, 17), 12, Cb, Hb, Qb, 17),
                9,
                11,
                12,
                150
            )
    end,
    A4 = xa_simd_zxor(
        xa_simd_zxor(xa_simd_zpshufd(xa_simd_zpshufd(A3, 11, Ca, 78), 12, Cb, 78), Ca, Ca, 11),
        Cb,
        Cb,
        12
    ),
    case al_truthy(First) of
        true ->
            xa_simd_zxor(
                xa_simd_zclmul_m(xa_simd_zclmul_m(A4, 14, Ca, 10, Qka, 0), 12, Cb, 10, Qkb, 0),
                14,
                14,
                12
            );
        false ->
            xa_simd_ztern(
                xa_simd_zclmul_m(xa_simd_zclmul_m(A4, 11, Ca, 10, Qka, 0), 12, Cb, 10, Qkb, 0),
                14,
                11,
                12,
                150
            )
    end.

%% Emit AES rounds `r..nr` in parallel across `n` quads (`zmm0 .. zmm(n-1)`) using `zmm(16 + r)`.
% local
xa_simd_zrnd_n(Acc, N, R, Nr) ->
    K = (16 + R),
    M = case (R == 0) of
        true -> 1;
        false -> 2
    end,
    O = case (R == 0) of
        true -> 239;
        false -> case (R == Nr) of
            true -> 221;
            false -> 220
        end
    end,
    A0 = xa_simd_z3(Acc, M, 0, O, 0, 0, K, -1),
    A1 = case (N >= 2) of
        true -> xa_simd_z3(A0, M, 0, O, 1, 1, K, -1);
        false -> A0
    end,
    A2 = case (N >= 3) of
        true -> xa_simd_z3(A1, M, 0, O, 2, 2, K, -1);
        false -> A1
    end,
    case (R == Nr) of
        true -> A2;
        false -> xa_simd_zrnd_n(A2, N, (R + 1), Nr)
    end.

%% Single-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for `reg` against Q(qidx) (qidx=1..3 -> Q1..Q3);
%% `xin`: 0=none, 1=fold xmm10 into lane 0, 2=fold xmm10 into lane 1. `first`: init or XOR-add into zmm8/9/14.
% local
xa_simd_zghash_q(Acc, Reg, Qidx, First, Nr, Xin) ->
    H = case (Nr == 10) of
        true -> (27 + Qidx);
        false -> -1
    end,
    Qo = (960 + (64 * Qidx)),
    Qko = (448 + (64 * Qidx)),
    A0 = xa_simd_z3(Acc, 2, 0, 0, Reg, Reg, 31, -1),
    A1 = case (Xin == 1) of
        true -> xa_simd_zxor(A0, Reg, Reg, 10);
        false -> case (Xin == 2) of
            true -> xa_simd_zxor(xa_simd_ev(xa_simd_zxor(A0, 11, 11, 11), 2, 1, 3, 0, 11, 56, 11, 10, 1), Reg, Reg, 11);
            false -> A0
        end
    end,
    A2 = case al_truthy(First) of
        true -> xa_simd_zclmul_q(A1, 8, Reg, H, Qo, 0);
        false -> xa_simd_zxor(xa_simd_zclmul_q(A1, 11, Reg, H, Qo, 0), 8, 8, 11)
    end,
    A3 = case al_truthy(First) of
        true -> xa_simd_zclmul_q(A2, 9, Reg, H, Qo, 17);
        false -> xa_simd_zxor(xa_simd_zclmul_q(A2, 11, Reg, H, Qo, 17), 9, 9, 11)
    end,
    A4 = xa_simd_zxor(xa_simd_zpshufd(A3, 11, Reg, 78), Reg, Reg, 11),
    case al_truthy(First) of
        true -> xa_simd_zclmul_m(A4, 14, Reg, 10, Qko, 0);
        false -> xa_simd_zxor(xa_simd_zclmul_m(A4, 11, Reg, 10, Qko, 0), 14, 14, 11)
    end.

%% Finish Karatsuba `zmm14 ^= zmm8 ^ zmm9`, reduce 4 lanes with `[rsp + 1472]`, and fold into xmm10 (zeroing upper 384 bits).
% local
xa_simd_zghash_fin(Acc) ->
    A0 = xa_simd_ztern(Acc, 14, 8, 9, 150),
    A1 = xa_simd_zxor(
        xa_simd_zxor(xa_simd_zsrldq(xa_simd_zslldq(A0, 12, 14, 8), 14, 14, 8), 8, 8, 12),
        9,
        9,
        14
    ),
    A2 = xa_simd_zxor(
        xa_simd_zpshufd(xa_simd_evm(A1, 2, 1, 3, 0, 8, 68, 12, 4, 1472, 64, 0), 8, 8, 78),
        8,
        8,
        12
    ),
    A3 = xa_simd_ztern(
        xa_simd_zpshufd(xa_simd_evm(A2, 2, 1, 3, 0, 8, 68, 12, 4, 1472, 64, 0), 8, 8, 78),
        9,
        8,
        12,
        150
    ),
    A4 = xa_simd_vpxorq(xa_simd_ev(A3, 2, 1, 3, 1, 0, 59, 9, 12, 1), 1, 9, 9, 12),
    xa_simd_vpxorq(xa_simd_yext32x4(A4, 12, 9, 1), 0, 10, 9, 12).

%% Emit AES rounds `r..nr` on `zmm0..zmm2` stitched with forward GHASH instruction list `g` (`k` insns/round).
% local
xa_simd_zrnd3_stitch(Acc, R, Nr, G, K) ->
    M = case (R == 0) of
        true -> 1;
        false -> 2
    end,
    O = case (R == 0) of
        true -> 239;
        false -> case (R == Nr) of
            true -> 221;
            false -> 220
        end
    end,
    Rk = (16 + R),
    A0 = xa_simd_z3(
        xa_simd_z3(xa_simd_z3(Acc, M, 0, O, 0, 0, Rk, -1), M, 0, O, 1, 1, Rk, -1),
        M,
        0,
        O,
        2,
        2,
        Rk,
        -1
    ),
    Pr = xa_simd_push_n(A0, G, K),
    case (R == Nr) of
        true -> al_car(xa_simd_push_n(al_car(Pr), al_cdr(Pr), 1000000));
        false -> xa_simd_zrnd3_stitch(al_car(Pr), (R + 1), Nr, al_cdr(Pr), K)
    end.

%% Drain 176 B (11 blocks = 48+64+64 B, e.g. 1,200 B QUIC/TLS MTU) in one 3-quad VAES pass + single GHASH reduction.
%% When `pre-g` is non-nil (stitched from `_zf2` seal flush), overlaps `pre-g` with the 3-quad VAES rounds!
% local
xa_simd_ztail11_core(Acc, Nr, Lp, Jp, PreG) ->
    A1 = xa_simd_z3(Acc, 2, 0, 0, 0, 13, 31, -1),
    A2 = xa_simd_zaddd(xa_simd_zbcast(xa_simd_store_u32s(A1, 0, 256, [3, 0, 0, 0]), 11, 4, 256), 13, 13, 11),
    A3 = xa_simd_zaddd(
        xa_simd_z3(
            xa_simd_zaddd(xa_simd_z3(A2, 2, 0, 0, 1, 13, 31, -1), 13, 13, 15),
            2,
            0,
            0,
            2,
            13,
            31,
            -1
        ),
        13,
        13,
        15
    ),
    A4 = case (PreG =:= nil orelse PreG =:= []) of
        true -> xa_simd_zrnd_n(A3, 3, 0, Nr);
        false ->
            Gl = lists:reverse(PreG),
            xa_simd_zrnd3_stitch(A3, 0, Nr, Gl, al_div((al_len(Gl) + Nr), (Nr + 1)))
    end,
    A5 = xa_simd_yst64(xa_simd_vpxorq(xa_simd_yld64(A4, 4, 6, 0), 1, 12, 0, 4), 2, 0, 12),
    A6 = xa_simd_xst64(
        xa_simd_vpxorq(xa_simd_xld64(xa_simd_ev(A5, 2, 1, 3, 0, 0, 57, 0, 11, 2), 5, 6, 32), 0, 14, 11, 5),
        2,
        32,
        14
    ),
    A7 = xa_simd_zst(xa_simd_zxor(xa_simd_zld(A6, 6, 6, 48), 1, 1, 6), 2, 48, 1),
    A8 = xa_asm(
        xa_simd_zst(xa_simd_zxor(xa_simd_zld(A7, 7, 6, 112), 2, 2, 7), 2, 112, 2),
        cmp_ri(9, 0),
        jcc("ne", (Lp ++ "_zt11h"))
    ),
    A9 = xa_asm(
        xa_simd_vmovq64(
            xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(A8, 1, 4, 12), 0, 5, 14), 2, 6, 1),
            2,
            7,
            2
        ),
        label((Lp ++ "_zt11h"))
    ),
    A10 = xa_simd_ev(
        xa_simd_ev(
            xa_simd_yext32x4(xa_simd_ev(xa_simd_zxor(A9, 12, 12, 12), 2, 1, 3, 0, 12, 56, 12, 4, 1), 11, 4, 1),
            2,
            1,
            3,
            0,
            12,
            56,
            12,
            11,
            2
        ),
        2,
        1,
        3,
        0,
        12,
        56,
        5,
        5,
        3
    ),
    A11 = xa_simd_zghash_fin(
        xa_simd_zghash_q(
            xa_simd_zghash_q(xa_simd_zghash_q(A10, 5, 1, true, Nr, 2), 6, 2, nil, Nr, 0),
            7,
            3,
            nil,
            Nr,
            0
        )
    ),
    xa_asm(A11, add_ri(6, 176), add_ri(2, 176), sub_ri(1, 176), jmp((Jp ++ "_zt4"))).

%% Exported stitched 11-block tail for `_zf2` seal flush (overlaps pending Q0..Q3 GHASH with the 176 B VAES rounds).
xa_aead_gcm_ztail11_stitched(Acc, Nr, P, PreG) ->
    xa_simd_ztail11_core(Acc, Nr, (P ++ "_sf"), P, PreG).

%% Drain 176 B (11 blocks) when `rcx >= 176`, else branch to `_zt8`.
% local
xa_simd_ztail11(Acc, Nr, P) ->
    xa_simd_ztail11_core(xa_asm(Acc, cmp_ri(1, 176), jcc("b", (P ++ "_zt8"))), Nr, P, P, nil).

%% Drain 64..255 B remainders inside AVX-512 GCM (`176 B` 11-block, `128 B` 8-block, `64 B` 4-block) before `zexit`.
xa_aead_gcm_ztail(Acc, Nr, P) ->
    A0 = xa_asm(xa_simd_ztail11(Acc, Nr, P), label((P ++ "_zt8")), cmp_ri(1, 128), jcc("b", (P ++ "_zt4"))),
    A1 = xa_simd_zaddd(
        xa_simd_z3(
            xa_simd_zaddd(xa_simd_z3(A0, 2, 0, 0, 0, 13, 31, -1), 13, 13, 15),
            2,
            0,
            0,
            1,
            13,
            31,
            -1
        ),
        13,
        13,
        15
    ),
    A2 = xa_simd_zrnd_n(A1, 2, 0, Nr),
    A3 = xa_simd_zst(xa_simd_zxor(xa_simd_zld(A2, 6, 6, 0), 0, 0, 6), 2, 0, 0),
    A4 = xa_asm(
        xa_simd_zst(xa_simd_zxor(xa_simd_zld(A3, 7, 6, 64), 1, 1, 7), 2, 64, 1),
        cmp_ri(9, 0),
        jcc("ne", (P ++ "_zt8h"))
    ),
    A5 = xa_asm(xa_simd_vmovq64(xa_simd_vmovq64(A4, 2, 6, 0), 2, 7, 1), label((P ++ "_zt8h"))),
    A6 = xa_asm(
        xa_simd_zghash_fin(xa_simd_zghash_q(xa_simd_zghash_q(A5, 6, 2, true, Nr, 1), 7, 3, nil, Nr, 0)),
        add_ri(6, 128),
        add_ri(2, 128),
        sub_ri(1, 128),
        label((P ++ "_zt4")),
        cmp_ri(1, 64),
        jcc("b", (P ++ "_zt_done"))
    ),
    A7 = xa_simd_zrnd_n(xa_simd_zaddd(xa_simd_z3(A6, 2, 0, 0, 0, 13, 31, -1), 13, 13, 15), 1, 0, Nr),
    A8 = xa_asm(
        xa_simd_zst(xa_simd_zxor(xa_simd_zld(A7, 4, 6, 0), 0, 0, 4), 2, 0, 0),
        cmp_ri(9, 0),
        jcc("ne", (P ++ "_zt4h"))
    ),
    A9 = xa_asm(xa_simd_vmovq64(A8, 2, 4, 0), label((P ++ "_zt4h"))),
    xa_asm(
        xa_simd_zghash_fin(xa_simd_zghash_q(A9, 4, 3, true, Nr, 1)),
        add_ri(6, 64),
        add_ri(2, 64),
        sub_ri(1, 64),
        label((P ++ "_zt_done"))
    ).

%% Keccak rho rotation count of lane i = x + 5y.
% local
xa_simd_kk_rho(I) ->
    al_nth(I, [0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14]).

%% Load lanes i..24 into xmm(i..24) from [base + 8*i] via EVEX vmovq.
% local
xa_simd_kk_load(Acc, Base, I) ->
    case (I > 24) of
        true -> Acc;
        false -> xa_simd_kk_load(xa_simd_xldq(Acc, I, Base, (8 * I)), Base, (I + 1))
    end.

%% Store lanes i..24 from xmm(i..24) to [base + 8*i] via EVEX vmovq.
% local
xa_simd_kk_store(Acc, Base, I) ->
    case (I > 24) of
        true -> Acc;
        false -> xa_simd_kk_store(xa_simd_xstq(Acc, Base, (8 * I), I), Base, (I + 1))
    end.

%% Zero xmm(i..31) via 128-bit EVEX vpxorq (zeroes full 512-bit zmm registers without 512-bit transitions).
% local
xa_simd_kk_wipe(Acc, I) ->
    case (I > 31) of
        true -> Acc;
        false -> xa_simd_kk_wipe(xa_simd_xxorq(Acc, I, I, I), (I + 1))
    end.

%% Theta step 1: compute column parities C[x] in xmm(25+x) via 0-cycle vmovdqa64 + two vpternlogq(0x96).
% local
xa_simd_kk_theta_c(Acc, X) ->
    case (X > 4) of
        true -> Acc;
        false ->
            C = (25 + X),
            A0 = xa_simd_xmov64(Acc, C, X),
            A1 = xa_simd_ytern(A0, 0, C, (X + 5), (X + 10), 150),
            A2 = xa_simd_ytern(A1, 0, C, (X + 15), (X + 20), 150),
            xa_simd_kk_theta_c(A2, (X + 1))
    end.

%% Theta step 2: compute D[0..4] in place into xmm29(D0), xmm25(D1), xmm26(D2), xmm27(D3), xmm28(D4) from C[0..4]
%% in xmm25..xmm29 using xmm30/xmm31 (5 independent vprolq+vpxorq pairs, 1 0c move).
% local
xa_simd_kk_theta_d(Acc) ->
    A0 = xa_simd_xxorq(xa_simd_xprolq(Acc, 30, 26, 1), 30, 30, 29),
    A1 = xa_simd_xxorq(xa_simd_xprolq(A0, 31, 28, 1), 26, 26, 31),
    A2 = xa_simd_xxorq(xa_simd_xprolq(A1, 31, 25, 1), 28, 28, 31),
    A3 = xa_simd_xxorq(xa_simd_xprolq(A2, 31, 27, 1), 25, 25, 31),
    A4 = xa_simd_xxorq(xa_simd_xprolq(A3, 31, 29, 1), 27, 27, 31),
    xa_simd_xmov64(A4, 29, 30).

%% Register holding D[col] after xa-simd-kk-theta-d: D[0]=29, D[1]=25, D[2]=26, D[3]=27, D[4]=28.
% local
xa_simd_kk_dreg(Lane) ->
    al_nth(al_mod(Lane, 5), [29, 25, 26, 27, 28]).

%% Fused Theta-XOR + Rho + Pi: walk the 24-cycle in reverse, interleaving vpxorq(FP0/3) and vprolq(FP1/2).
% local
xa_simd_kk_rhopi_lp(Acc, Cyc) ->
    case al_null(al_cdr(Cyc)) of
        true -> xa_simd_xprolq(Acc, al_car(Cyc), 30, 1);
        false ->
            Dst = al_car(Cyc),
            Src = al_car(al_cdr(Cyc)),
            A0 = xa_simd_xxorq(Acc, 31, Src, xa_simd_kk_dreg(Src)),
            xa_simd_kk_rhopi_lp(xa_simd_xprolq(A0, Dst, 31, xa_simd_kk_rho(Src)), al_cdr(Cyc))
    end.

%% Apply D[0] to lane 0, save A[1]^D[1] in xmm30, then run fused Theta-XOR + Rho + Pi across lanes 1..24.
% local
xa_simd_kk_rhopi(Acc) ->
    xa_simd_kk_rhopi_lp(
        xa_simd_xxorq(xa_simd_xxorq(Acc, 0, 0, 29), 30, 1, 25),
        [1, 6, 9, 22, 14, 20, 2, 12, 13, 19, 23, 15, 4, 24, 21, 8, 16, 5, 3, 18, 17, 11, 7, 10]
    ).

%% Chi across rows y..4 using xmm30/31 scratch while overlapping next-round Theta C[0..4] (xmm25..29) on the fly:
%% row 0 + Iota seeds C[0..4], row 2 folds rows 1+2 via vpternlogq(0x96), row 4 folds rows 3+4.
% local
xa_simd_kk_chi_fold(Acc, X, R1, R2) ->
    case (X > 4) of
        true -> Acc;
        false -> xa_simd_kk_chi_fold(xa_simd_ytern(Acc, 0, (25 + X), (R1 + X), (R2 + X), 150), (X + 1), R1, R2)
    end.

% local
xa_simd_kk_chi_seed(Acc, X) ->
    case (X > 4) of
        true -> Acc;
        false -> xa_simd_kk_chi_seed(xa_simd_xmov64(Acc, (25 + X), X), (X + 1))
    end.

% local
xa_simd_kk_chi(Acc, Y, RcReg) ->
    case (Y > 4) of
        true -> Acc;
        false ->
            R0 = (5 * Y),
            R1 = (R0 + 1),
            R2 = (R0 + 2),
            R3 = (R0 + 3),
            R4 = (R0 + 4),
            A0 = xa_simd_xmov64(xa_simd_xmov64(Acc, 30, R0), 31, R1),
            A1 = xa_simd_ytern(
                xa_simd_ytern(xa_simd_ytern(A0, 0, R0, R1, R2, 210), 0, R1, R2, R3, 210),
                0,
                R2,
                R3,
                R4,
                210
            ),
            A2 = xa_simd_ytern(xa_simd_ytern(A1, 0, R3, R4, 30, 210), 0, R4, 30, 31, 210),
            A3 = case (Y == 0) of
                true -> xa_simd_kk_chi_seed(
                    xa_asm(xa_simd_xxorq(xa_simd_xldq(A2, 30, RcReg, 0), 0, 0, 30), add_ri(RcReg, 8)),
                    0
                );
                false -> case (Y == 2) of
                    true -> xa_simd_kk_chi_fold(A2, 0, 5, 10);
                    false -> case (Y == 4) of
                        true -> xa_simd_kk_chi_fold(A2, 0, 15, 20);
                        false -> A2
                    end
                end
            end,
            xa_simd_kk_chi(A3, (Y + 1), RcReg)
    end.

%% Emit one AVX-512VL Keccak-f[1600] round assuming C[0..4] are already in xmm25..29; leaves next C[0..4] in xmm25..29.
% local
xa_simd_kk_round(Acc, RcReg) ->
    xa_simd_kk_chi(xa_simd_kk_rhopi(xa_simd_kk_theta_d(Acc)), 0, RcReg).

%% Emit `rt_keccak1x_avx512(rdi = stp, rsi = rcp) -> rax = 1`: 24-round in-register AVX-512VL Keccak-f[1600].
% local
xa_rt_keccak1x_avx512_onto(Acc) ->
    A0 = xa_asm(
        xa_simd_kk_theta_c(xa_simd_kk_load(xa_asm(Acc, label("rt_keccak1x_avx512")), 7, 0), 0),
        mov_ri(1, 24),
        label(".Lkk1z_rnd")
    ),
    A1 = xa_asm(xa_simd_kk_round(A0, 6), sub_ri(1, 1), jcc("ne", ".Lkk1z_rnd")),
    A2 = xa_simd_kk_wipe(xa_simd_kk_store(A1, 7, 0), 0),
    xa_asm(A2, mov_ri(0, 1), ret()).

%% XOR message lanes hi down to lo from [rsi + 8*k] into xmm(k) using scratch xmm30/xmm31 (strictly 8-byte loads).
% local
xa_simd_kk_xor_lanes(Acc, Hi, Lo) ->
    case (Hi < Lo) of
        true -> Acc;
        false ->
            Tmp = case ((Hi band 1) == 0) of
                true -> 30;
                false -> 31
            end,
            xa_simd_kk_xor_lanes(xa_simd_xxorq(xa_simd_xldq(Acc, Tmp, 6, (8 * Hi)), Hi, Hi, Tmp), (Hi - 1), Lo)
    end.

%% Emit `rt_keccak1x_absorb_avx512(rdi = stp, rsi = mp, rdx = nblocks, rcx = rate, r8 = rcp) -> rax = 1/0`:
%% absorbs all nblocks full blocks of rate bytes (72/104/136/144/168) keeping xmm0..xmm24 live across blocks.
% local
xa_rt_keccak1x_absorb_avx512_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_keccak1x_absorb_avx512"),
        cmp_ri(2, 0),
        jcc("e", ".Lkkab_z"),
        cmp_ri(1, 136),
        jcc("e", ".Lkkab_ok"),
        cmp_ri(1, 168),
        jcc("e", ".Lkkab_ok"),
        cmp_ri(1, 144),
        jcc("e", ".Lkkab_ok"),
        cmp_ri(1, 104),
        jcc("e", ".Lkkab_ok"),
        cmp_ri(1, 72),
        jcc("e", ".Lkkab_ok"),
        xor_rr(0, 0),
        ret(),
        label(".Lkkab_ok")
    ),
    A1 = xa_asm(
        xa_simd_kk_load(A0, 7, 0),
        label(".Lkkab_blk"),
        cmp_ri(1, 136),
        jcc("e", ".Lkkab_x17"),
        cmp_ri(1, 168),
        jcc("e", ".Lkkab_x21"),
        cmp_ri(1, 144),
        jcc("e", ".Lkkab_x18"),
        cmp_ri(1, 104),
        jcc("e", ".Lkkab_x13"),
        jmp(".Lkkab_x9"),
        label(".Lkkab_x21")
    ),
    A2 = xa_asm(xa_simd_kk_xor_lanes(A1, 20, 18), label(".Lkkab_x18")),
    A3 = xa_asm(xa_simd_kk_xor_lanes(A2, 17, 17), label(".Lkkab_x17")),
    A4 = xa_asm(xa_simd_kk_xor_lanes(A3, 16, 13), label(".Lkkab_x13")),
    A5 = xa_asm(xa_simd_kk_xor_lanes(A4, 12, 9), label(".Lkkab_x9")),
    A6 = xa_asm(
        xa_simd_kk_theta_c(xa_simd_kk_xor_lanes(A5, 8, 0), 0),
        add_rr(6, 1),
        mov_rr(9, 8),
        mov_ri(10, 12),
        label(".Lkkab_rnd")
    ),
    A7 = xa_asm(
        xa_simd_kk_round(xa_simd_kk_round(A6, 9), 9),
        sub_ri(10, 1),
        jcc("ne", ".Lkkab_rnd"),
        sub_ri(2, 1),
        jcc("ne", ".Lkkab_blk")
    ),
    A8 = xa_simd_kk_wipe(xa_simd_kk_store(A7, 7, 0), 0),
    xa_asm(A8, xor_rr(9, 9), xor_rr(10, 10), label(".Lkkab_z"), mov_ri(0, 1), ret()).

%% EVEX.512 `vpermq zmm_dst, zmm_src, imm8` (per-256-bit-lane u64 permutation) and memory-folded `vpxorq`.
% local
xa_simd_zpermq(Acc, Dst, Src, Imm) ->
    xa_simd_ev(Acc, 2, 1, 3, 1, 0, 0, Dst, Src, Imm).

% local
xa_simd_zxormq(Acc, Dst, A, Base, Disp) ->
    xa_simd_evm(Acc, 2, 1, 1, 1, A, 239, Dst, Base, Disp, 64, -1).

%% Half-step of interleaved 2-pair ZMM Argon2 GB: a += b + 2*lo32(a)*lo32(b); d = rotr(d ^ a, rot).
% local
xa_simd_a2z_half(Acc, A0, B0, D0, A1, B1, D1, Rot) ->
    A = xa_simd_p5_mulq(xa_simd_p5_mulq(Acc, 2, 16, A0, B0), 2, 17, A1, B1),
    A_1 = xa_simd_p5_addq(xa_simd_p5_addq(A, 2, A0, A0, B0), 2, A1, A1, B1),
    A_2 = xa_simd_p5_addq(xa_simd_p5_addq(A_1, 2, 16, 16, 16), 2, 17, 17, 17),
    A_3 = xa_simd_p5_addq(xa_simd_p5_addq(A_2, 2, A0, A0, 16), 2, A1, A1, 17),
    A_4 = xa_simd_vpxorq(xa_simd_vpxorq(A_3, 2, D0, D0, A0), 2, D1, D1, A1),
    xa_simd_yprorq(xa_simd_yprorq(A_4, 2, D0, D0, Rot), 2, D1, D1, Rot).

%% One full interleaved 4-way ZMM GB over two 2-row/2-col pairs (a0..d0) and (a1..d1).
% local
xa_simd_a2z_gb2(Acc, A0, B0, C0, D0, A1, B1, C1, D1) ->
    A = xa_simd_a2z_half(Acc, A0, B0, D0, A1, B1, D1, 32),
    A_1 = xa_simd_a2z_half(A, C0, D0, B0, C1, D1, B1, 24),
    A_2 = xa_simd_a2z_half(A_1, A0, B0, D0, A1, B1, D1, 16),
    xa_simd_a2z_half(A_2, C0, D0, B0, C1, D1, B1, 63).

%% One full interleaved RFC 9106 P permutation over two 2-row/2-col ZMM quads (4 full rows or 4 full columns).
% local
xa_simd_a2z_p2(Acc, A0, B0, C0, D0, A1, B1, C1, D1) ->
    A = xa_simd_a2z_gb2(Acc, A0, B0, C0, D0, A1, B1, C1, D1),
    A_1 = xa_simd_zpermq(xa_simd_zpermq(A, B0, B0, 57), B1, B1, 57),
    A_2 = xa_simd_zpermq(xa_simd_zpermq(A_1, C0, C0, 78), C1, C1, 78),
    A_3 = xa_simd_zpermq(xa_simd_zpermq(A_2, D0, D0, 147), D1, D1, 147),
    A_4 = xa_simd_a2z_gb2(A_3, A0, B0, C0, D0, A1, B1, C1, D1),
    A_5 = xa_simd_zpermq(xa_simd_zpermq(A_4, B0, B0, 147), B1, B1, 147),
    A_6 = xa_simd_zpermq(xa_simd_zpermq(A_5, C0, C0, 78), C1, C1, 78),
    xa_simd_zpermq(xa_simd_zpermq(A_6, D0, D0, 57), D1, D1, 57).

%% Load R = prev ^ ref for row-pairs k..3 into [rsp + 256k] and pack into zmm(4k..4k+3).
% local
xa_simd_a2z_load(Acc, K) ->
    case (K == 4) of
        true -> Acc;
        false ->
            Off = (K * 256),
            Z = (K * 4),
            A = xa_simd_zst(xa_simd_zxormq(xa_simd_zld(Acc, 16, 6, Off), 16, 16, 2, Off), 4, Off, 16),
            A_1 = xa_simd_zst(
                xa_simd_zxormq(xa_simd_zld(A, 17, 6, (Off + 64)), 17, 17, 2, (Off + 64)),
                4,
                (Off + 64),
                17
            ),
            A_2 = xa_simd_zst(
                xa_simd_zxormq(xa_simd_zld(A_1, 18, 6, (Off + 128)), 18, 18, 2, (Off + 128)),
                4,
                (Off + 128),
                18
            ),
            A_3 = xa_simd_zst(
                xa_simd_zxormq(xa_simd_zld(A_2, 19, 6, (Off + 192)), 19, 19, 2, (Off + 192)),
                4,
                (Off + 192),
                19
            ),
            A_4 = xa_simd_zshuf64(xa_simd_zshuf64(A_3, Z, 16, 18, 68), (Z + 1), 16, 18, 238),
            A_5 = xa_simd_zshuf64(xa_simd_zshuf64(A_4, (Z + 2), 17, 19, 68), (Z + 3), 17, 19, 238),
            xa_simd_a2z_load(A_5, (K + 1))
    end.

%% In-register 128-bit lane transpose (0xD8 = 216, self-inverse) over zmm(i..15).
% local
xa_simd_a2z_xpose(Acc, I) ->
    case (I == 16) of
        true -> Acc;
        false -> xa_simd_a2z_xpose(xa_simd_zshuf64(Acc, I, I, I, 216), (I + 1))
    end.

%% Unpack zmm(4k..4k+3), XOR with saved R in [rsp + 256k] (and [rdi + 256k] when xorp), and store to [rdi + 256k].
% local
xa_simd_a2z_store(Acc, K, Xorp) ->
    case (K == 4) of
        true -> Acc;
        false ->
            Off = (K * 256),
            Z = (K * 4),
            A = xa_simd_zxormq(xa_simd_zshuf64(Acc, 16, Z, (Z + 1), 68), 16, 16, 4, Off),
            A_1 = xa_simd_zxormq(xa_simd_zshuf64(A, 17, (Z + 2), (Z + 3), 68), 17, 17, 4, (Off + 64)),
            A_2 = xa_simd_zxormq(xa_simd_zshuf64(A_1, 18, Z, (Z + 1), 238), 18, 18, 4, (Off + 128)),
            A_3 = xa_simd_zxormq(xa_simd_zshuf64(A_2, 19, (Z + 2), (Z + 3), 238), 19, 19, 4, (Off + 192)),
            A_4 = case al_truthy(Xorp) of
                true ->
                    xa_simd_zxormq(
                        xa_simd_zxormq(
                            xa_simd_zxormq(xa_simd_zxormq(A_3, 16, 16, 7, Off), 17, 17, 7, (Off + 64)),
                            18,
                            18,
                            7,
                            (Off + 128)
                        ),
                        19,
                        19,
                        7,
                        (Off + 192)
                    );
                false -> A_3
            end,
            A_5 = xa_simd_zst(
                xa_simd_zst(xa_simd_zst(xa_simd_zst(A_4, 7, Off, 16), 7, (Off + 64), 17), 7, (Off + 128), 18),
                7,
                (Off + 192),
                19
            ),
            xa_simd_a2z_store(A_5, (K + 1), Xorp)
    end.

%% Emit `rt_argon2_fill_block_avx512(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
%% Keeps the entire 1024-byte Argon2 state resident in zmm0..zmm15 across both passes with zero stack spills.
% local
xa_rt_argon2_avx512_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_argon2_fill_block_avx512"),
        cmp_ri(6, 0),
        jcc("e", ".La2z_zero"),
        cmp_ri(2, 0),
        jcc("e", ".La2z_zero"),
        sub_ri(4, 1032)
    ),
    A1 = xa_simd_a2z_load(A0, 0),
    A2 = xa_simd_a2z_p2(xa_simd_a2z_p2(A1, 0, 1, 2, 3, 4, 5, 6, 7), 8, 9, 10, 11, 12, 13, 14, 15),
    A3 = xa_simd_a2z_xpose(A2, 0),
    A4 = xa_simd_a2z_p2(xa_simd_a2z_p2(A3, 0, 4, 8, 12, 1, 5, 9, 13), 2, 6, 10, 14, 3, 7, 11, 15),
    A5 = xa_asm(xa_simd_a2z_xpose(A4, 0), cmp_ri(1, 0), jcc("ne", ".La2z_xor")),
    A6 = xa_asm(xa_simd_a2z_store(A5, 0, nil), jmp(".La2z_wipe"), label(".La2z_xor")),
    A7 = xa_asm(xa_simd_a2z_store(A6, 0, true), label(".La2z_wipe")),
    A8 = xa_simd_zero_hi_zmms(xa_simd_vzeroall(xa_simd_wipe64(xa_simd_xxorq(A7, 0, 0, 0), 0, 16)), 16, 19),
    xa_asm(A8, add_ri(4, 1032), mov_ri(0, 1), ret(), label(".La2z_zero"), xor_rr(0, 0), ret()).

%% Compact 3-byte VEX.128/256 helpers for the non-AVX-512 AVX2 Argon2 fallback leaf (zero EVEX bytes).
% local
xa_simd_vxp(L, Pp, Mm, W, V, Reg, Rm) ->
    [
        196,
        (((case (Reg < 8) of
            true -> 128;
            false -> 0
        end + 64) + case (Rm < 8) of
            true -> 32;
            false -> 0
        end) + Mm),
        ((((W * 128) + ((15 - V) * 8)) + (L * 4)) + Pp)
    ].

% local
xa_simd_vx(Acc, L, Pp, Mm, W, V, Opc, Reg, Rm, Imm) ->
    xa_simd_emit(
        Acc,
        (xa_simd_vxp(L, Pp, Mm, W, V, Reg, Rm) ++ [Opc | al_cons(xa_simd_modrm(Reg, Rm), case (Imm < 0) of
            true -> nil;
            false -> [Imm]
        end)])
    ).

% local
xa_simd_vxm(Acc, L, Pp, Mm, W, V, Opc, Reg, Base, Disp, Imm) ->
    xa_simd_emit(
        Acc,
        (xa_simd_vxp(L, Pp, Mm, W, V, Reg, Base) ++ al_cons(Opc, (xa_simd_memop(Reg, Base, Disp) ++ case (Imm < 0) of
            true -> nil;
            false -> [Imm]
        end)))
    ).

% local
xa_simd_vy_ld(Acc, Y, Base, Disp) ->
    xa_simd_vxm(Acc, 1, 2, 1, 0, 0, 111, Y, Base, Disp, -1).

% local
xa_simd_vy_st(Acc, Base, Disp, Y) ->
    xa_simd_vxm(Acc, 1, 2, 1, 0, 0, 127, Y, Base, Disp, -1).

% local
xa_simd_vy_xor(Acc, Dst, A, B) ->
    xa_simd_vx(Acc, 1, 1, 1, 0, A, 239, Dst, B, -1).

% local
xa_simd_vy_xorm(Acc, Dst, A, Base, Disp) ->
    xa_simd_vxm(Acc, 1, 1, 1, 0, A, 239, Dst, Base, Disp, -1).

% local
xa_simd_vy_mulq(Acc, Dst, A, B) ->
    xa_simd_vx(Acc, 1, 1, 1, 0, A, 244, Dst, B, -1).

% local
xa_simd_vy_addq(Acc, Dst, A, B) ->
    xa_simd_vx(Acc, 1, 1, 1, 0, A, 212, Dst, B, -1).

% local
xa_simd_vy_shufd(Acc, Dst, Src, Imm) ->
    xa_simd_vx(Acc, 1, 1, 1, 0, 0, 112, Dst, Src, Imm).

% local
xa_simd_vy_shufb(Acc, Dst, A, B) ->
    xa_simd_vx(Acc, 1, 1, 2, 0, A, 0, Dst, B, -1).

% local
xa_simd_vy_srlq(Acc, Dst, Src, Imm) ->
    xa_simd_vx(Acc, 1, 1, 1, 0, Dst, 115, 2, Src, Imm).

% local
xa_simd_vy_permq(Acc, Dst, Src, Imm) ->
    xa_simd_vx(Acc, 1, 1, 3, 1, 0, 0, Dst, Src, Imm).

% local
xa_simd_vy_xld(Acc, X, Base, Disp) ->
    xa_simd_vxm(Acc, 0, 2, 1, 0, 0, 111, X, Base, Disp, -1).

% local
xa_simd_vy_xst(Acc, Base, Disp, X) ->
    xa_simd_vxm(Acc, 0, 2, 1, 0, 0, 127, X, Base, Disp, -1).

% local
xa_simd_vy_ins128m(Acc, Dst, A, Base, Disp) ->
    xa_simd_vxm(Acc, 1, 1, 3, 0, A, 56, Dst, Base, Disp, 1).

% local
xa_simd_vy_ext128m(Acc, Base, Disp, Src) ->
    xa_simd_vxm(Acc, 1, 1, 3, 0, 0, 57, Src, Base, Disp, 1).

%% Interleaved 2-row/2-col AVX2 GB over (a0..d0) and (a1..d1), temps ymm8/ymm9, masks ymm14 (ROR24) & ymm15 (ROR16).
% local
xa_simd_a2y_add2(Acc, A0, B0, A1, B1) ->
    A = xa_simd_vy_mulq(xa_simd_vy_mulq(Acc, 8, A0, B0), 9, A1, B1),
    A_1 = xa_simd_vy_addq(xa_simd_vy_addq(A, A0, A0, B0), A1, A1, B1),
    A_2 = xa_simd_vy_addq(xa_simd_vy_addq(A_1, 8, 8, 8), 9, 9, 9),
    xa_simd_vy_addq(xa_simd_vy_addq(A_2, A0, A0, 8), A1, A1, 9).

% local
xa_simd_a2y_gb2(Acc, A0, B0, C0, D0, A1, B1, C1, D1) ->
    A = xa_simd_vy_xor(xa_simd_vy_xor(xa_simd_a2y_add2(Acc, A0, B0, A1, B1), D0, D0, A0), D1, D1, A1),
    A_1 = xa_simd_vy_shufd(xa_simd_vy_shufd(A, D0, D0, 177), D1, D1, 177),
    A_2 = xa_simd_vy_xor(xa_simd_vy_xor(xa_simd_a2y_add2(A_1, C0, D0, C1, D1), B0, B0, C0), B1, B1, C1),
    A_3 = xa_simd_vy_shufb(xa_simd_vy_shufb(A_2, B0, B0, 14), B1, B1, 14),
    A_4 = xa_simd_vy_xor(xa_simd_vy_xor(xa_simd_a2y_add2(A_3, A0, B0, A1, B1), D0, D0, A0), D1, D1, A1),
    A_5 = xa_simd_vy_shufb(xa_simd_vy_shufb(A_4, D0, D0, 15), D1, D1, 15),
    A_6 = xa_simd_vy_xor(xa_simd_vy_xor(xa_simd_a2y_add2(A_5, C0, D0, C1, D1), B0, B0, C0), B1, B1, C1),
    A_7 = xa_simd_vy_srlq(xa_simd_vy_srlq(A_6, 8, B0, 63), 9, B1, 63),
    A_8 = xa_simd_vy_addq(xa_simd_vy_addq(A_7, B0, B0, B0), B1, B1, B1),
    xa_simd_vy_xor(xa_simd_vy_xor(A_8, B0, B0, 8), B1, B1, 9).

% local
xa_simd_a2y_p2(Acc) ->
    A = xa_simd_a2y_gb2(Acc, 0, 1, 2, 3, 4, 5, 6, 7),
    A_1 = xa_simd_vy_permq(xa_simd_vy_permq(A, 1, 1, 57), 5, 5, 57),
    A_2 = xa_simd_vy_permq(xa_simd_vy_permq(A_1, 2, 2, 78), 6, 6, 78),
    A_3 = xa_simd_vy_permq(xa_simd_vy_permq(A_2, 3, 3, 147), 7, 7, 147),
    A_4 = xa_simd_a2y_gb2(A_3, 0, 1, 2, 3, 4, 5, 6, 7),
    A_5 = xa_simd_vy_permq(xa_simd_vy_permq(A_4, 1, 1, 147), 5, 5, 147),
    A_6 = xa_simd_vy_permq(xa_simd_vy_permq(A_5, 2, 2, 78), 6, 6, 78),
    xa_simd_vy_permq(xa_simd_vy_permq(A_6, 3, 3, 57), 7, 7, 57).

%% Constant-rsp unrolled helpers for rt_argon2_fill_block_avx2 (statically verified by alien-ir-verify --ct-leaf).
% local
xa_simd_a2y_load_lp(Acc, K) ->
    case (K == 8) of
        true -> Acc;
        false ->
            Off = (K * 128),
            A = xa_simd_vy_xorm(xa_simd_vy_ld(Acc, 0, 6, Off), 0, 0, 2, Off),
            A_1 = xa_simd_vy_xorm(xa_simd_vy_ld(A, 1, 6, (Off + 32)), 1, 1, 2, (Off + 32)),
            A_2 = xa_simd_vy_xorm(xa_simd_vy_ld(A_1, 2, 6, (Off + 64)), 2, 2, 2, (Off + 64)),
            A_3 = xa_simd_vy_xorm(xa_simd_vy_ld(A_2, 3, 6, (Off + 96)), 3, 3, 2, (Off + 96)),
            A_4 = xa_simd_vy_st(
                xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(A_3, 4, Off, 0), 4, (Off + 32), 1), 4, (Off + 64), 2),
                4,
                (Off + 96),
                3
            ),
            A_5 = xa_simd_vy_st(
                xa_simd_vy_st(
                    xa_simd_vy_st(xa_simd_vy_st(A_4, 4, (Off + 1024), 0), 4, (Off + 1056), 1),
                    4,
                    (Off + 1088),
                    2
                ),
                4,
                (Off + 1120),
                3
            ),
            xa_simd_a2y_load_lp(A_5, (K + 1))
    end.

% local
xa_simd_a2y_rows_lp(Acc, K) ->
    case (K == 4) of
        true -> Acc;
        false ->
            B = (1024 + (K * 256)),
            A = xa_simd_a2y_p2(
                xa_simd_vy_ld(
                    xa_simd_vy_ld(
                        xa_simd_vy_ld(
                            xa_simd_vy_ld(
                                xa_simd_vy_ld(
                                    xa_simd_vy_ld(xa_simd_vy_ld(xa_simd_vy_ld(Acc, 0, 4, B), 1, 4, (B + 32)), 2, 4, (B + 64)),
                                    3,
                                    4,
                                    (B + 96)
                                ),
                                4,
                                4,
                                (B + 128)
                            ),
                            5,
                            4,
                            (B + 160)
                        ),
                        6,
                        4,
                        (B + 192)
                    ),
                    7,
                    4,
                    (B + 224)
                )
            ),
            A_1 = xa_simd_vy_st(
                xa_simd_vy_st(
                    xa_simd_vy_st(
                        xa_simd_vy_st(
                            xa_simd_vy_st(
                                xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(A, 4, B, 0), 4, (B + 32), 1), 4, (B + 64), 2),
                                4,
                                (B + 96),
                                3
                            ),
                            4,
                            (B + 128),
                            4
                        ),
                        4,
                        (B + 160),
                        5
                    ),
                    4,
                    (B + 192),
                    6
                ),
                4,
                (B + 224),
                7
            ),
            xa_simd_a2y_rows_lp(A_1, (K + 1))
    end.

% local
xa_simd_a2y_cols_lp(Acc, K) ->
    case (K == 4) of
        true -> Acc;
        false ->
            B = (1024 + (K * 32)),
            A = xa_simd_a2y_p2(
                xa_simd_vy_ins128m(
                    xa_simd_vy_xld(
                        xa_simd_vy_ins128m(
                            xa_simd_vy_xld(
                                xa_simd_vy_ins128m(
                                    xa_simd_vy_xld(
                                        xa_simd_vy_ins128m(
                                            xa_simd_vy_xld(
                                                xa_simd_vy_ins128m(
                                                    xa_simd_vy_xld(
                                                        xa_simd_vy_ins128m(
                                                            xa_simd_vy_xld(
                                                                xa_simd_vy_ins128m(
                                                                    xa_simd_vy_xld(
                                                                        xa_simd_vy_ins128m(xa_simd_vy_xld(Acc, 0, 4, B), 0, 0, 4, (B + 128)),
                                                                        1,
                                                                        4,
                                                                        (B + 256)
                                                                    ),
                                                                    1,
                                                                    1,
                                                                    4,
                                                                    (B + 384)
                                                                ),
                                                                2,
                                                                4,
                                                                (B + 512)
                                                            ),
                                                            2,
                                                            2,
                                                            4,
                                                            (B + 640)
                                                        ),
                                                        3,
                                                        4,
                                                        (B + 768)
                                                    ),
                                                    3,
                                                    3,
                                                    4,
                                                    (B + 896)
                                                ),
                                                4,
                                                4,
                                                (B + 16)
                                            ),
                                            4,
                                            4,
                                            4,
                                            (B + 144)
                                        ),
                                        5,
                                        4,
                                        (B + 272)
                                    ),
                                    5,
                                    5,
                                    4,
                                    (B + 400)
                                ),
                                6,
                                4,
                                (B + 528)
                            ),
                            6,
                            6,
                            4,
                            (B + 656)
                        ),
                        7,
                        4,
                        (B + 784)
                    ),
                    7,
                    7,
                    4,
                    (B + 912)
                )
            ),
            A_1 = xa_simd_vy_ext128m(
                xa_simd_vy_xst(
                    xa_simd_vy_ext128m(
                        xa_simd_vy_xst(
                            xa_simd_vy_ext128m(
                                xa_simd_vy_xst(
                                    xa_simd_vy_ext128m(
                                        xa_simd_vy_xst(
                                            xa_simd_vy_ext128m(
                                                xa_simd_vy_xst(
                                                    xa_simd_vy_ext128m(
                                                        xa_simd_vy_xst(
                                                            xa_simd_vy_ext128m(
                                                                xa_simd_vy_xst(xa_simd_vy_ext128m(xa_simd_vy_xst(A, 4, B, 0), 4, (B + 128), 0), 4, (B + 256), 1),
                                                                4,
                                                                (B + 384),
                                                                1
                                                            ),
                                                            4,
                                                            (B + 512),
                                                            2
                                                        ),
                                                        4,
                                                        (B + 640),
                                                        2
                                                    ),
                                                    4,
                                                    (B + 768),
                                                    3
                                                ),
                                                4,
                                                (B + 896),
                                                3
                                            ),
                                            4,
                                            (B + 16),
                                            4
                                        ),
                                        4,
                                        (B + 144),
                                        4
                                    ),
                                    4,
                                    (B + 272),
                                    5
                                ),
                                4,
                                (B + 400),
                                5
                            ),
                            4,
                            (B + 528),
                            6
                        ),
                        4,
                        (B + 656),
                        6
                    ),
                    4,
                    (B + 784),
                    7
                ),
                4,
                (B + 912),
                7
            ),
            xa_simd_a2y_cols_lp(A_1, (K + 1))
    end.

% local
xa_simd_a2y_store_lp(Acc, K, Xorp) ->
    case (K == 8) of
        true -> Acc;
        false ->
            Off = (K * 128),
            A = xa_simd_vy_xorm(xa_simd_vy_ld(Acc, 0, 4, Off), 0, 0, 4, (Off + 1024)),
            A_1 = xa_simd_vy_xorm(xa_simd_vy_ld(A, 1, 4, (Off + 32)), 1, 1, 4, (Off + 1056)),
            A_2 = xa_simd_vy_xorm(xa_simd_vy_ld(A_1, 2, 4, (Off + 64)), 2, 2, 4, (Off + 1088)),
            A_3 = xa_simd_vy_xorm(xa_simd_vy_ld(A_2, 3, 4, (Off + 96)), 3, 3, 4, (Off + 1120)),
            A_4 = case al_truthy(Xorp) of
                true ->
                    xa_simd_vy_xorm(
                        xa_simd_vy_xorm(
                            xa_simd_vy_xorm(xa_simd_vy_xorm(A_3, 0, 0, 7, Off), 1, 1, 7, (Off + 32)),
                            2,
                            2,
                            7,
                            (Off + 64)
                        ),
                        3,
                        3,
                        7,
                        (Off + 96)
                    );
                false -> A_3
            end,
            A_5 = xa_simd_vy_st(
                xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(A_4, 7, Off, 0), 7, (Off + 32), 1), 7, (Off + 64), 2),
                7,
                (Off + 96),
                3
            ),
            xa_simd_a2y_store_lp(A_5, (K + 1), Xorp)
    end.

% local
xa_simd_vy_wipe(Acc, Off, N) ->
    case (N == 0) of
        true -> Acc;
        false -> xa_simd_vy_wipe(xa_simd_vy_st(Acc, 4, Off, 0), (Off + 32), (N - 1))
    end.

%% Emit `rt_argon2_fill_block_avx2(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
%% Frame 2120 B: [0..1023] R, [1024..2047] Z, [2048..2079] ROR24 mask, [2080..2111] ROR16 mask (wiped on exit).
% local
xa_rt_argon2_avx2_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_argon2_fill_block_avx2"),
        cmp_ri(6, 0),
        jcc("e", ".La2y_zero"),
        cmp_ri(2, 0),
        jcc("e", ".La2y_zero"),
        sub_ri(4, 2120)
    ),
    A1 = xa_simd_vy_ld(
        xa_simd_vy_ld(
            xa_simd_store_u32s(
                xa_simd_store_u32s(
                    A0,
                    0,
                    2048,
                    [100992003, 33619975, 235736075, 168364047, 100992003, 33619975, 235736075, 168364047]
                ),
                0,
                2080,
                [84148994, 16779014, 218893066, 151523086, 84148994, 16779014, 218893066, 151523086]
            ),
            14,
            4,
            2048
        ),
        15,
        4,
        2080
    ),
    A2 = xa_simd_a2y_cols_lp(xa_simd_a2y_rows_lp(xa_simd_a2y_load_lp(A1, 0), 0), 0),
    A3 = xa_asm(A2, cmp_ri(1, 0), jcc("ne", ".La2y_stx")),
    A4 = xa_asm(xa_simd_a2y_store_lp(A3, 0, nil), jmp(".La2y_wipe"), label(".La2y_stx")),
    A5 = xa_asm(xa_simd_a2y_store_lp(A4, 0, true), label(".La2y_wipe"), vpxor_yyy(0, 0, 0)),
    xa_asm(
        xa_simd_vzeroall(xa_simd_vy_wipe(A5, 0, 66)),
        add_ri(4, 2120),
        mov_ri(0, 1),
        ret(),
        label(".La2y_zero"),
        xor_rr(0, 0),
        ret()
    ).

%% Emit one two-slot entry's compare, masked loads and optional merge into the accumulators.
% local
xa_ecc_lkp_e2(Acc, Idx, M, Tmp, A0, A1, Off, Init) ->
    L0 = xa_aead_vxm(
        xa_aead_vx(Acc, 1, 1, 1, Idx, 118, M, 7, -1),
        1,
        1,
        1,
        M,
        219,
        case al_truthy(Init) of
            true -> A0;
            false -> Tmp
        end,
        6,
        Off,
        -1
    ),
    L1 = xa_aead_vxm(
        case al_truthy(Init) of
            true -> L0;
            false -> xa_aead_vpor(L0, A0, A0, Tmp)
        end,
        1,
        1,
        1,
        M,
        219,
        case al_truthy(Init) of
            true -> A1;
            false -> Tmp
        end,
        6,
        (Off + 32),
        -1
    ),
    case al_truthy(Init) of
        true -> L1;
        false -> xa_aead_vpor(L1, A1, A1, Tmp)
    end.

%% Unroll the full eight-entry scan with independent even and odd accumulators, then merge and store.
% local
xa_ecc_lkp_c2e8(Acc, J) ->
    case (J == 4) of
        true -> xa_aead_yst(xa_aead_yst(xa_aead_vpor(xa_aead_vpor(Acc, 0, 0, 10), 1, 1, 11), 7, 0, 0), 7, 32, 1);
        false ->
            A0 = case (J == 0) of
                true -> Acc;
                false -> xa_aead_vx(xa_aead_vx(Acc, 1, 1, 1, 8, 254, 8, 6, -1), 1, 1, 1, 9, 254, 9, 6, -1)
            end,
            xa_ecc_lkp_c2e8(
                xa_ecc_lkp_e2(
                    xa_ecc_lkp_e2(A0, 8, 3, 5, 0, 1, (J * 128), (J == 0)),
                    9,
                    4,
                    2,
                    10,
                    11,
                    ((J * 128) + 64),
                    (J == 0)
                ),
                (J + 1)
            )
    end.

%% Expand AES-128 round keys 1..10 from xmm0 into `[rsp + 16..175]`.
% local
xa_simd_aes128_exp_lp(Acc, Rcons, Off) ->
    case (Rcons =:= nil orelse Rcons =:= []) of
        true -> Acc;
        false ->
            xa_simd_aes128_exp_lp(
                xa_simd_rk_step(Acc, 0, 0, al_car(Rcons), 255, Off),
                al_cdr(Rcons),
                (Off + 16)
            )
    end.

%% Expand 16-byte AES-128 key at `[base + disp]` into `[rsp + 0..175]`.
% local
xa_simd_aes128_expand(Acc, Base, Disp) ->
    xa_simd_aes128_exp_lp(
        xa_asm(Acc, movdqu_xm(0, Base, Disp), movdqu_mx(4, 0, 0)),
        [1, 2, 4, 8, 16, 32, 64, 128, 27, 54],
        16
    ).

%% Apply `nr` AES encryption rounds to `blk` with round keys at `[rsp + 0..16*nr]`.
% local
xa_simd_enc1_nr_lp(Acc, Blk, Off, Last) ->
    case (Off == Last) of
        true -> xa_simd_aesenclast(xa_asm(Acc, movdqu_xm(15, 4, Last)), Blk, 15);
        false ->
            xa_simd_enc1_nr_lp(
                xa_simd_aesenc(xa_asm(Acc, movdqu_xm(15, 4, Off)), Blk, 15),
                Blk,
                (Off + 16),
                Last
            )
    end.

%% Encrypt 1 block in `blk` with `nr` rounds (10 or 14) using round keys at `[rsp + 0..]`.
% local
xa_simd_enc1_nr(Acc, Blk, Nr) ->
    xa_simd_enc1_nr_lp(xa_asm(Acc, movdqu_xm(15, 4, 0), pxor_xx(Blk, 15)), Blk, 16, (Nr * 16)).

%% Apply `nr` AES decryption rounds to `blk` using forward round keys at `[rsp + 0..16*nr]` via on-the-fly `aesimc`.
% local
xa_simd_dec1_nr_lp(Acc, Blk, Off) ->
    case (Off == 0) of
        true -> xa_simd_aesdeclast(xa_asm(Acc, movdqu_xm(15, 4, 0)), Blk, 15);
        false ->
            xa_simd_dec1_nr_lp(
                xa_simd_aesdec(xa_simd_aesimc(xa_asm(Acc, movdqu_xm(15, 4, Off)), 15, 15), Blk, 15),
                Blk,
                (Off - 16)
            )
    end.

%% Decrypt 1 block in `blk` with `nr` rounds (10 or 14) using forward round keys at `[rsp + 0..]`.
% local
xa_simd_dec1_nr(Acc, Blk, Nr) ->
    Top = (Nr * 16),
    xa_simd_dec1_nr_lp(xa_asm(Acc, movdqu_xm(15, 4, Top), pxor_xx(Blk, 15)), Blk, (Top - 16)).

%% Apply `nr` AES encryption rounds to 4 blocks in `xmm0..xmm3` with round keys at `[rsp + 0..16*nr]`.
% local
xa_simd_enc4_nr_lp(Acc, Off, Last) ->
    case (Off == Last) of
        true ->
            A0 = xa_asm(Acc, movdqu_xm(15, 4, Last)),
            A1 = xa_simd_aesenclast(xa_simd_aesenclast(A0, 0, 15), 1, 15),
            xa_simd_aesenclast(xa_simd_aesenclast(A1, 2, 15), 3, 15);
        false ->
            A0_1 = xa_asm(Acc, movdqu_xm(15, 4, Off)),
            A1_1 = xa_simd_aesenc(xa_simd_aesenc(A0_1, 0, 15), 1, 15),
            xa_simd_enc4_nr_lp(xa_simd_aesenc(xa_simd_aesenc(A1_1, 2, 15), 3, 15), (Off + 16), Last)
    end.

%% Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
% local
xa_simd_enc4_nr(Acc, Nr) ->
    xa_simd_enc4_nr_lp(
        xa_asm(Acc, movdqu_xm(15, 4, 0), pxor_xx(0, 15), pxor_xx(1, 15), pxor_xx(2, 15), pxor_xx(3, 15)),
        16,
        (Nr * 16)
    ).

%% Emit `rt_aead_aes_ecb_hw(rdi = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe).
% local
xa_rt_aead_aes_ecb_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_aead_aes_ecb_hw"),
        sub_ri(4, 248),
        mov_rr(8, 7),
        mov_rm(6, 8, 0),
        mov_rm(0, 8, 24),
        mov_rm(1, 8, 32),
        cmp_ri(0, 14),
        jcc("e", ".Laecb_256")
    ),
    A1 = xa_asm(
        xa_simd_aes128_expand(A0, 6, 0),
        mov_rm(2, 8, 8),
        movdqu_xm(3, 2, 0),
        cmp_ri(1, 0),
        jcc("ne", ".Laecb_128d")
    ),
    A2 = xa_asm(xa_simd_enc1_nr(A1, 3, 10), jmp(".Laecb_st"), label(".Laecb_128d")),
    A3 = xa_asm(xa_simd_dec1_nr(A2, 3, 10), jmp(".Laecb_st"), label(".Laecb_256")),
    A4 = xa_asm(
        xa_simd_aes256_expand(A3, 6, 0),
        mov_rm(2, 8, 8),
        movdqu_xm(3, 2, 0),
        cmp_ri(1, 0),
        jcc("ne", ".Laecb_256d")
    ),
    A5 = xa_asm(xa_simd_enc1_nr(A4, 3, 14), jmp(".Laecb_st"), label(".Laecb_256d")),
    A6 = xa_asm(
        xa_simd_dec1_nr(A5, 3, 14),
        label(".Laecb_st"),
        mov_rm(2, 8, 16),
        movdqu_mx(2, 0, 3),
        pxor_xx(1, 1)
    ),
    xa_asm(xa_simd_zero_xmms(xa_simd_wipe16(A6, 0, 15), 0), add_ri(4, 248), xor_rr(0, 0), ret()).

%% Emit `rt_aead_aes128_cbcmac_hw(rdi = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe).
% local
xa_rt_aead_aes128_cbcmac_onto(Acc) ->
    A0 = xa_asm(Acc, label("rt_aead_aes128_cbcmac_hw"), sub_ri(4, 184), mov_rr(8, 7), mov_rm(6, 8, 0)),
    A1 = xa_asm(
        xa_simd_aes128_expand(A0, 6, 0),
        mov_rm(2, 8, 8),
        movdqu_xm(3, 2, 0),
        mov_rm(6, 8, 16),
        mov_rm(1, 8, 24),
        label(".Lacm_lp"),
        cmp_ri(1, 0),
        jcc("e", ".Lacm_dn"),
        movdqu_xm(4, 6, 0),
        pxor_xx(3, 4)
    ),
    A2 = xa_asm(
        xa_simd_enc1_nr(A1, 3, 10),
        add_ri(6, 16),
        sub_ri(1, 1),
        jmp(".Lacm_lp"),
        label(".Lacm_dn"),
        mov_rm(2, 8, 32),
        movdqu_mx(2, 0, 3),
        pxor_xx(1, 1)
    ),
    xa_asm(xa_simd_zero_xmms(xa_simd_wipe16(A2, 0, 11), 0), add_ri(4, 184), xor_rr(0, 0), ret()).

%% Emit `rt_aead_aes128_ctr_hw(rdi = ctx {key, iv, in, in_len, out}) -> 0` (4-block pipelined CTR32BE, full wipe).
% local
xa_rt_aead_aes128_ctr_onto(Acc) ->
    A0 = xa_asm(Acc, label("rt_aead_aes128_ctr_hw"), sub_ri(4, 248), mov_rr(8, 7), mov_rm(6, 8, 0)),
    A1 = xa_simd_store_u32s(
        xa_simd_store_u32s(xa_simd_aes128_expand(A0, 6, 0), 0, 192, [202182159, 134810123, 67438087, 66051]),
        0,
        208,
        [1, 0, 0, 0]
    ),
    A2 = xa_asm(
        A1,
        movdqu_xm(6, 4, 192),
        movdqu_xm(7, 4, 208),
        mov_rm(2, 8, 8),
        movdqu_xm(11, 2, 0),
        pshufb_xx(11, 6),
        mov_rm(6, 8, 16),
        mov_rm(1, 8, 24),
        mov_rm(2, 8, 32),
        label(".Lactr_b4"),
        cmp_ri(1, 64),
        jcc("b", ".Lactr_b1"),
        movdqa_xx(0, 11),
        movdqa_xx(1, 11)
    ),
    A3 = xa_simd_paddd(A2, 1, 7),
    A4 = xa_simd_paddd(xa_asm(A3, movdqa_xx(2, 1)), 2, 7),
    A5 = xa_simd_paddd(xa_asm(A4, movdqa_xx(3, 2)), 3, 7),
    A6 = xa_simd_paddd(xa_asm(A5, movdqa_xx(11, 3)), 11, 7),
    A7 = xa_asm(
        xa_simd_enc4_nr(xa_asm(A6, pshufb_xx(0, 6), pshufb_xx(1, 6), pshufb_xx(2, 6), pshufb_xx(3, 6)), 10),
        movdqu_xm(4, 6, 0),
        movdqu_xm(5, 6, 16),
        movdqu_xm(12, 6, 32),
        movdqu_xm(13, 6, 48),
        pxor_xx(0, 4),
        pxor_xx(1, 5),
        pxor_xx(2, 12),
        pxor_xx(3, 13),
        movdqu_mx(2, 0, 0),
        movdqu_mx(2, 16, 1),
        movdqu_mx(2, 32, 2),
        movdqu_mx(2, 48, 3),
        add_ri(6, 64),
        add_ri(2, 64),
        sub_ri(1, 64),
        jmp(".Lactr_b4"),
        label(".Lactr_b1"),
        cmp_ri(1, 16),
        jcc("b", ".Lactr_rem"),
        movdqa_xx(0, 11)
    ),
    A8 = xa_asm(
        xa_simd_enc1_nr(xa_asm(xa_simd_paddd(A7, 11, 7), pshufb_xx(0, 6)), 0, 10),
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(2, 0, 0),
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(1, 16),
        jmp(".Lactr_b1"),
        label(".Lactr_rem"),
        cmp_ri(1, 0),
        jcc("e", ".Lactr_dn"),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6)
    ),
    A9 = xa_asm(
        xa_simd_enc1_nr(A8, 0, 10),
        movdqu_mx(4, 176, 0),
        xor_rr(10, 10),
        label(".Lactr_rlp"),
        movzx_rm8(0, 6, 0),
        mov_rr(11, 4),
        add_ri(11, 176),
        add_rr(11, 10),
        movzx_rm8(9, 11, 0),
        xor_rr(9, 0),
        mov_mr8(2, 0, 9),
        add_ri(6, 1),
        add_ri(2, 1),
        add_ri(10, 1),
        cmp_rr(10, 1),
        jcc("b", ".Lactr_rlp"),
        label(".Lactr_dn"),
        xor_rr(9, 9),
        pxor_xx(1, 1)
    ),
    xa_asm(xa_simd_zero_xmms(xa_simd_wipe16(A9, 0, 15), 0), add_ri(4, 248), xor_rr(0, 0), ret()).

%% True when any AES block-mode builtin in `xa_air_rt_w1_data_sha1.aln` is present in `rt-names`.
xa_rt_aead_simd_needed_p(RtNames) ->
    ((not al_null(xa_sb_has_p("rt_b_bytes_aes256_ecb_block", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_b_bytes_aes128_ecb_decrypt_block", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_b_bytes_aes256_ecb_decrypt_block", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_b_bytes_aes128_cbc_mac", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_b_bytes_aes128_ctr32be", RtNames)))).

%% Collect the SIMD entrypoints so the linker can retain each leaf only when reachable.
xa_rt_aead_simd_x64_ir() ->
    lists:reverse(begin
    _Th1 = nil,
    _Th2 = xa_rt_aead_chacha20_avx512_onto(_Th1),
    _Th3 = xa_rt_sha512_avx512_onto(_Th2),
    _Th4 = xa_rt_aead_siv_onto(_Th3),
    _Th5 = xa_rt_keccak1x_avx512_onto(_Th4),
    _Th6 = xa_rt_keccak1x_absorb_avx512_onto(_Th5),
    _Th7 = xa_rt_argon2_avx512_onto(_Th6),
    _Th8 = xa_rt_argon2_avx2_onto(_Th7),
    _Th9 = xa_rt_aead_aes_ecb_onto(_Th8),
    _Th10 = xa_rt_aead_aes128_cbcmac_onto(_Th9),
    xa_rt_aead_aes128_ctr_onto(_Th10)
end).

%% Emit `adcx` (`pfx` = 102) or `adox` (`pfx` = 243) `r64 dst, r64 src`.
% local
xa_p384_adx(Acc, Pfx, Dst, Src) ->
    xa_simd_emit(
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
            xa_simd_modrm(Dst, Src)
        ]
    ).

%% Emit REX.W group-1 `op r64, imm8` (`ext`: 0 add, 2 adc, 3 sbb, 5 sub; sign-extended imm8).
% local
xa_p384_grp1_i8(Acc, Ext, R, Imm) ->
    xa_simd_emit(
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

%% Emit BMI2 `mulx hi, lo, src` (`hi:lo = rdx * src`, flags untouched).
% local
xa_p384_mulx(Acc, Hi, Lo, Src) ->
    xa_simd_vx(Acc, 0, 3, 2, 1, Lo, 246, Hi, Src, -1).

%% Emit BMI2 `mulx hi, lo, [base + disp]` (`hi:lo = rdx * m64`, flags untouched).
% local
xa_p384_mulx_m(Acc, Hi, Lo, Base, Disp) ->
    xa_simd_vxm(Acc, 0, 3, 2, 1, Lo, 246, Hi, Base, Disp, -1).

%% Emit `sub r64, [base + disp]` or `sbb r64, [base + disp]`.
% local
xa_p384_subq_m(Acc, R, Base, Disp) ->
    xa_simd_gm(Acc, [43], R, Base, Disp, nil).

% local
xa_p384_sbbq_m(Acc, R, Base, Disp) ->
    xa_simd_gm(Acc, [27], R, Base, Disp, nil).

%% Store six 64-bit registers `r0..r5` into `[base + 0..40]`.
% local
xa_p384_store6(Acc, Base, R0, R1, R2, R3, R4, R5) ->
    xa_simd_stq(
        xa_simd_stq(
            xa_simd_stq(
                xa_simd_stq(xa_simd_stq(xa_simd_stq(Acc, Base, 0, R0), Base, 8, R1), Base, 16, R2),
                Base,
                24,
                R3
            ),
            Base,
            32,
            R4
        ),
        Base,
        40,
        R5
    ).

%% Zero all caller-saved GPRs and flags, restore `r15..r12, rbp, rbx`, and return `rax = 1`.
% local
xa_p384_leaf_exit(Acc) ->
    xa_asm(
        Acc,
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(7, 7),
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

%% Emit one multiply-free sparse P-384 Montgomery reduction step on `(t7:t6:t5:t4:t3:t2:t1:t0)`.
%% Eliminates `t0` using `-p384^-1 = 2^32 + 1 mod 2^64` and `p384 = 2^384 - 2^128 - 2^96 + 2^32 - 1`.
%% When `next-off >= 0`, folds `[rsp + next-off]` into `t7` with carry into freshly zeroed `t0`.
% local
xa_p384_red_step(Acc, T0, T1, T2, T3, T4, T5, T6, T7, NextOff) ->
    A0 = xa_asm(Acc, mov_rr(0, T0), shl_ri(0, 32), mov_rr(3, T0), xor_rr(5, 5), add_rr(3, 0)),
    A1 = xa_asm(xa_p384_grp1_i8(A0, 2, 5, 0), mov_rr(1, 3), shr_ri(1, 32), add_rr(5, 1), add_rr(T1, 5)),
    A2 = xa_p384_grp1_i8(
        xa_p384_grp1_i8(xa_p384_grp1_i8(xa_p384_grp1_i8(A1, 2, T2, 0), 2, T3, 0), 2, T4, 0),
        2,
        T5,
        0
    ),
    A3 = xa_asm(xa_p384_grp1_i8(xa_asm(A2, adc_rr(T6, 3)), 2, T7, 0), xor_rr(5, 5), add_rr(1, 3)),
    A4 = xa_asm(xa_p384_grp1_i8(A3, 2, 5, 0), sub_rr(T1, 0), sbb_rr(T2, 1), sbb_rr(T3, 5)),
    A5 = xa_p384_grp1_i8(
        xa_p384_grp1_i8(xa_p384_grp1_i8(xa_p384_grp1_i8(A4, 3, T4, 0), 3, T5, 0), 3, T6, 0),
        3,
        T7,
        0
    ),
    case (NextOff < 0) of
        true -> A5;
        false -> xa_p384_grp1_i8(xa_simd_addq_m(xa_asm(A5, xor_rr(T0, T0)), T7, 4, NextOff), 2, T0, 0)
    end.

%% Branch-free canonical conditional subtraction of `P384` from `(rtop : r5 : r4 : r3 : r2 : r1 : r0) < 2*P384`.
%% Clobbers `rax, rcx, rdx, rbx, rbp, rsi` and `rtop`; preserves `rdi` and `rsp`.
% local
xa_p384_csub(Acc, R0, R1, R2, R3, R4, R5, Rtop) ->
    A0 = xa_asm(
        Acc,
        mov_ri(0, 4294967295),
        mov_ri(1, -4294967296),
        mov_rr(3, R0),
        sub_rr(3, 0),
        mov_rr(5, R1),
        sbb_rr(5, 1),
        mov_rr(2, R2)
    ),
    A1 = xa_p384_grp1_i8(xa_asm(xa_p384_grp1_i8(A0, 3, 2, -2), mov_rr(6, R3)), 3, 6, -1),
    A2 = xa_p384_grp1_i8(xa_asm(A1, mov_rr(0, R4)), 3, 0, -1),
    A3 = xa_p384_grp1_i8(xa_asm(A2, mov_rr(1, R5)), 3, 1, -1),
    A4 = xa_p384_grp1_i8(A3, 3, Rtop, 0),
    xa_asm(
        A4,
        cmovcc("ae", R0, 3),
        cmovcc("ae", R1, 5),
        cmovcc("ae", R2, 2),
        cmovcc("ae", R3, 6),
        cmovcc("ae", R4, 0),
        cmovcc("ae", R5, 1)
    ).

%% Emit one CIOS multiply-accumulate row `t0..t7 += [rsi+0..40] * [[rsp+0]+off]` (`t7` zeroed on entry).
% local
xa_p384_mul_row(Acc, Off, T0, T1, T2, T3, T4, T5, T6, T7) ->
    A0 = xa_asm(xa_simd_ldq(xa_simd_ldq(Acc, 2, 4, 0), 2, 2, Off), xor_rr(T7, T7)),
    A1 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A0, 1, 0, 6, 0), 102, T0, 0), 243, T1, 1),
    A2 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A1, 1, 0, 6, 8), 102, T1, 0), 243, T2, 1),
    A3 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A2, 1, 0, 6, 16), 102, T2, 0), 243, T3, 1),
    A4 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A3, 1, 0, 6, 24), 102, T3, 0), 243, T4, 1),
    A5 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A4, 1, 0, 6, 32), 102, T4, 0), 243, T5, 1),
    A6 = xa_asm(
        xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A5, 1, 0, 6, 40), 102, T5, 0), 243, T6, 1),
        mov_ri(0, 0)
    ),
    xa_p384_adx(xa_p384_adx(xa_p384_adx(A6, 102, T6, 0), 243, T7, 0), 102, T7, 0).

%% Emit `rt_p384_mont_mul_hw(rdi = d, rsi = a, rdx = b) -> 1`: register-only CIOS 6x64 P-384 Montgomery product.
%% Zero stack secrets (only public pointers `d` and `b` are saved); full caller-saved GPR and flag scrub on exit.
% local
xa_rt_p384_mul_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_p384_mont_mul_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        push(7),
        push(2)
    ),
    A1 = xa_p384_mulx_m(xa_simd_ldq(A0, 2, 2, 0), 9, 8, 6, 0),
    A2 = xa_asm(xa_p384_mulx_m(A1, 10, 0, 6, 8), add_rr(9, 0)),
    A3 = xa_asm(xa_p384_mulx_m(A2, 11, 0, 6, 16), adc_rr(10, 0)),
    A4 = xa_asm(xa_p384_mulx_m(A3, 12, 0, 6, 24), adc_rr(11, 0)),
    A5 = xa_asm(xa_p384_mulx_m(A4, 13, 0, 6, 32), adc_rr(12, 0)),
    A6 = xa_asm(
        xa_p384_grp1_i8(xa_asm(xa_p384_mulx_m(A5, 14, 0, 6, 40), adc_rr(13, 0)), 2, 14, 0),
        xor_rr(15, 15)
    ),
    A7 = xa_p384_red_step(
        xa_p384_mul_row(
            xa_p384_red_step(A6, 8, 9, 10, 11, 12, 13, 14, 15, -1),
            8,
            9,
            10,
            11,
            12,
            13,
            14,
            15,
            8
        ),
        9,
        10,
        11,
        12,
        13,
        14,
        15,
        8,
        -1
    ),
    A8 = xa_p384_red_step(
        xa_p384_mul_row(A7, 16, 10, 11, 12, 13, 14, 15, 8, 9),
        10,
        11,
        12,
        13,
        14,
        15,
        8,
        9,
        -1
    ),
    A9 = xa_p384_red_step(
        xa_p384_mul_row(A8, 24, 11, 12, 13, 14, 15, 8, 9, 10),
        11,
        12,
        13,
        14,
        15,
        8,
        9,
        10,
        -1
    ),
    A10 = xa_p384_red_step(
        xa_p384_mul_row(A9, 32, 12, 13, 14, 15, 8, 9, 10, 11),
        12,
        13,
        14,
        15,
        8,
        9,
        10,
        11,
        -1
    ),
    A11 = xa_p384_red_step(
        xa_p384_mul_row(A10, 40, 13, 14, 15, 8, 9, 10, 11, 12),
        13,
        14,
        15,
        8,
        9,
        10,
        11,
        12,
        -1
    ),
    A12 = xa_asm(xa_p384_csub(A11, 14, 15, 8, 9, 10, 11, 12), pop(2), pop(7)),
    xa_p384_leaf_exit(xa_p384_store6(A12, 7, 14, 15, 8, 9, 10, 11)).

%% Emit the 15 triangular cross products of `[rsi]^2` into `[rsp+8..80]` (words `t[1..10]`).
% local
xa_p384_sq_cross(Acc) ->
    A0 = xa_simd_stq(xa_p384_mulx_m(xa_simd_ldq(Acc, 2, 6, 0), 9, 8, 6, 8), 4, 8, 8),
    A1 = xa_asm(xa_p384_mulx_m(A0, 10, 0, 6, 16), add_rr(9, 0)),
    A2 = xa_asm(xa_p384_mulx_m(A1, 11, 0, 6, 24), adc_rr(10, 0)),
    A3 = xa_asm(xa_p384_mulx_m(A2, 12, 0, 6, 32), adc_rr(11, 0)),
    A4 = xa_p384_grp1_i8(xa_asm(xa_p384_mulx_m(A3, 13, 0, 6, 40), adc_rr(12, 0)), 2, 13, 0),
    A5 = xa_asm(xa_simd_ldq(A4, 2, 6, 8), xor_rr(14, 14)),
    A6 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A5, 1, 0, 6, 16), 102, 10, 0), 243, 11, 1),
    A7 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A6, 1, 0, 6, 24), 102, 11, 0), 243, 12, 1),
    A8 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A7, 1, 0, 6, 32), 102, 12, 0), 243, 13, 1),
    A9 = xa_p384_adx(
        xa_asm(
            xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A8, 1, 0, 6, 40), 102, 13, 0), 243, 14, 1),
            mov_ri(0, 0)
        ),
        102,
        14,
        0
    ),
    A10 = xa_asm(xa_simd_ldq(xa_simd_stq(xa_simd_stq(A9, 4, 16, 9), 4, 24, 10), 2, 6, 16), xor_rr(15, 15)),
    A11 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A10, 1, 0, 6, 24), 102, 12, 0), 243, 13, 1),
    A12 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A11, 1, 0, 6, 32), 102, 13, 0), 243, 14, 1),
    A13 = xa_p384_adx(
        xa_asm(
            xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A12, 1, 0, 6, 40), 102, 14, 0), 243, 15, 1),
            mov_ri(0, 0)
        ),
        102,
        15,
        0
    ),
    A14 = xa_asm(xa_simd_ldq(xa_simd_stq(xa_simd_stq(A13, 4, 32, 11), 4, 40, 12), 2, 6, 24), xor_rr(8, 8)),
    A15 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A14, 1, 0, 6, 32), 102, 14, 0), 243, 15, 1),
    A16 = xa_p384_adx(
        xa_asm(
            xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(A15, 1, 0, 6, 40), 102, 15, 0), 243, 8, 1),
            mov_ri(0, 0)
        ),
        102,
        8,
        0
    ),
    A17 = xa_p384_grp1_i8(
        xa_asm(xa_p384_mulx_m(xa_simd_ldq(A16, 2, 6, 32), 9, 0, 6, 40), add_rr(8, 0)),
        2,
        9,
        0
    ),
    xa_simd_stq(
        xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(A17, 4, 48, 13), 4, 56, 14), 4, 64, 15), 4, 72, 8),
        4,
        80,
        9
    ).

%% Double the 10 cross-product words `[rsp+8..80]` and add the 6 diagonal squares `a[0..5]^2` into `[rsp+0..88]`.
% local
xa_p384_sq_diag(Acc) ->
    A0 = xa_asm(
        xa_simd_ldq(
            xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(Acc, 9, 4, 8), 10, 4, 16), 11, 4, 24), 12, 4, 32),
            13,
            4,
            40
        ),
        xor_rr(5, 5)
    ),
    A1 = xa_p384_adx(xa_p384_adx(xa_p384_mulx(xa_simd_ldq(A0, 2, 6, 0), 1, 8, 2), 102, 9, 9), 243, 9, 1),
    A2 = xa_p384_adx(
        xa_p384_adx(
            xa_p384_adx(xa_p384_adx(xa_p384_mulx(xa_simd_ldq(A1, 2, 6, 8), 1, 0, 2), 102, 10, 10), 243, 10, 0),
            102,
            11,
            11
        ),
        243,
        11,
        1
    ),
    A3 = xa_p384_adx(
        xa_p384_adx(
            xa_p384_adx(xa_p384_adx(xa_p384_mulx(xa_simd_ldq(A2, 2, 6, 16), 1, 0, 2), 102, 12, 12), 243, 12, 0),
            102,
            13,
            13
        ),
        243,
        13,
        1
    ),
    A4 = xa_p384_adx(xa_p384_adx(xa_asm(A3, mov_ri(3, 0)), 102, 3, 3), 243, 5, 5),
    A5 = xa_p384_store6(A4, 4, 8, 9, 10, 11, 12, 13),
    A6 = xa_asm(
        xa_simd_ldq(
            xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A5, 8, 4, 48), 9, 4, 56), 10, 4, 64), 11, 4, 72),
            12,
            4,
            80
        ),
        xor_rr(13, 13)
    ),
    A7 = xa_asm(
        xa_p384_mulx(xa_simd_ldq(A6, 2, 6, 24), 1, 0, 2),
        add_rr(8, 8),
        adc_rr(9, 9),
        adc_rr(10, 10),
        adc_rr(11, 11),
        adc_rr(12, 12)
    ),
    A8 = xa_asm(xa_p384_grp1_i8(A7, 2, 13, 0), or_rr(8, 3)),
    A9 = xa_asm(xa_p384_grp1_i8(A8, 0, 5, -1), adc_rr(8, 0), adc_rr(9, 1)),
    A10 = xa_asm(xa_p384_mulx(xa_simd_ldq(A9, 2, 6, 32), 1, 0, 2), adc_rr(10, 0), adc_rr(11, 1)),
    A11 = xa_asm(xa_p384_mulx(xa_simd_ldq(A10, 2, 6, 40), 1, 0, 2), adc_rr(12, 0), adc_rr(13, 1)),
    xa_simd_stq(
        xa_simd_stq(
            xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(A11, 4, 48, 8), 4, 56, 9), 4, 64, 10), 4, 72, 11),
            4,
            80,
            12
        ),
        4,
        88,
        13
    ).

%% Emit `rt_p384_mont_sq_hw(rdi = d, rsi = a, rdx = n) -> 1`: `n >= 1` chained 21-mulx P-384 Montgomery squarings.
%% Wipes all 128 stack bytes via SSE2 `movdqu`, scrubs all caller-saved GPRs and flags, and returns `rax = 1`.
% local
xa_rt_p384_sq_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        label("rt_p384_mont_sq_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 128),
        mov_mr(4, 96, 7),
        mov_mr(4, 104, 2),
        label(".Lp384sq_lp")
    ),
    A1 = xa_p384_sq_diag(xa_p384_sq_cross(A0)),
    A2 = xa_asm(
        xa_simd_ldq(
            xa_simd_ldq(
                xa_simd_ldq(
                    xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A1, 8, 4, 0), 9, 4, 8), 10, 4, 16), 11, 4, 24),
                    12,
                    4,
                    32
                ),
                13,
                4,
                40
            ),
            14,
            4,
            48
        ),
        xor_rr(15, 15)
    ),
    A3 = xa_p384_red_step(
        xa_p384_red_step(
            xa_p384_red_step(
                xa_p384_red_step(
                    xa_p384_red_step(
                        xa_p384_red_step(A2, 8, 9, 10, 11, 12, 13, 14, 15, 56),
                        9,
                        10,
                        11,
                        12,
                        13,
                        14,
                        15,
                        8,
                        64
                    ),
                    10,
                    11,
                    12,
                    13,
                    14,
                    15,
                    8,
                    9,
                    72
                ),
                11,
                12,
                13,
                14,
                15,
                8,
                9,
                10,
                80
            ),
            12,
            13,
            14,
            15,
            8,
            9,
            10,
            11,
            88
        ),
        13,
        14,
        15,
        8,
        9,
        10,
        11,
        12,
        -1
    ),
    A4 = xa_asm(xa_p384_csub(A3, 14, 15, 8, 9, 10, 11, 12), mov_rm(7, 4, 96)),
    A5 = xa_asm(
        xa_p384_store6(A4, 7, 14, 15, 8, 9, 10, 11),
        mov_rr(6, 7),
        mov_rm(0, 4, 104),
        sub_ri(0, 1),
        mov_mr(4, 104, 0),
        jcc("ne", ".Lp384sq_lp"),
        pxor_xx(1, 1),
        movdqu_mx(4, 0, 1),
        movdqu_mx(4, 16, 1),
        movdqu_mx(4, 32, 1),
        movdqu_mx(4, 48, 1),
        movdqu_mx(4, 64, 1),
        movdqu_mx(4, 80, 1),
        movdqu_mx(4, 96, 1),
        movdqu_mx(4, 112, 1),
        add_ri(4, 128)
    ),
    xa_p384_leaf_exit(A5).

%% Emit `rt_p384_add_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular addition.
% local
xa_rt_p384_add_onto(Acc) ->
    A0 = xa_asm(Acc, label("rt_p384_add_hw"), push(3), push(5), push(12), push(13), push(14), push(15)),
    A1 = xa_simd_ldq(
        xa_simd_ldq(
            xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24),
            12,
            6,
            32
        ),
        13,
        6,
        40
    ),
    A2 = xa_p384_grp1_i8(
        xa_simd_adcq_m(
            xa_simd_adcq_m(
                xa_simd_adcq_m(
                    xa_simd_adcq_m(
                        xa_simd_adcq_m(xa_simd_addq_m(xa_asm(A1, xor_rr(14, 14)), 8, 2, 0), 9, 2, 8),
                        10,
                        2,
                        16
                    ),
                    11,
                    2,
                    24
                ),
                12,
                2,
                32
            ),
            13,
            2,
            40
        ),
        2,
        14,
        0
    ),
    A3 = xa_p384_csub(A2, 8, 9, 10, 11, 12, 13, 14),
    xa_p384_leaf_exit(xa_p384_store6(A3, 7, 8, 9, 10, 11, 12, 13)).

%% Emit `rt_p384_sub_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular subtraction.
% local
xa_rt_p384_sub_onto(Acc) ->
    A0 = xa_asm(Acc, label("rt_p384_sub_hw"), push(3), push(5), push(12), push(13), push(14), push(15)),
    A1 = xa_simd_ldq(
        xa_simd_ldq(
            xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(A0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24),
            12,
            6,
            32
        ),
        13,
        6,
        40
    ),
    A2 = xa_asm(
        xa_p384_sbbq_m(
            xa_p384_sbbq_m(
                xa_p384_sbbq_m(
                    xa_p384_sbbq_m(xa_p384_sbbq_m(xa_p384_subq_m(A1, 8, 2, 0), 9, 2, 8), 10, 2, 16),
                    11,
                    2,
                    24
                ),
                12,
                2,
                32
            ),
            13,
            2,
            40
        ),
        sbb_rr(0, 0),
        mov_ri(3, 4294967295),
        and_rr(3, 0),
        mov_ri(5, -4294967296),
        and_rr(5, 0),
        mov_ri(1, -2),
        and_rr(1, 0),
        add_rr(8, 3),
        adc_rr(9, 5),
        adc_rr(10, 1),
        adc_rr(11, 0),
        adc_rr(12, 0),
        adc_rr(13, 0)
    ),
    xa_p384_leaf_exit(xa_p384_store6(A2, 7, 8, 9, 10, 11, 12, 13)).

%% Emit `rt_p384_lookup_hw(rdi = dp, rsi = tp, rdx = k, rcx = e) -> 1`: constant-time AVX2 masked table scan
%% selecting a 144-byte Jacobian P-384 point (`k` secret, `-1` selects all zeros); caller-saved regs only.
% local
xa_rt_p384_lookup_onto(Acc) ->
    A0 = xa_asm(
        xa_simd_vzeroall(xa_asm(Acc, label("rt_p384_lookup_hw"))),
        xor_rr(9, 9),
        cmp_ri(1, 0),
        jcc("e", ".Lp384lkp_st"),
        label(".Lp384lkp_lp"),
        mov_rr(10, 9),
        xor_rr(10, 2),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        sar_ri(10, 63),
        not_r(10)
    ),
    A1 = xa_simd_vx(xa_simd_vx(A0, 0, 1, 1, 1, 0, 110, 5, 10, -1), 1, 1, 2, 0, 0, 89, 5, 5, -1),
    A2 = xa_simd_vx(xa_simd_vxm(A1, 1, 1, 1, 0, 5, 219, 6, 6, 0, -1), 1, 1, 1, 0, 0, 235, 0, 6, -1),
    A3 = xa_simd_vx(xa_simd_vxm(A2, 1, 1, 1, 0, 5, 219, 6, 6, 32, -1), 1, 1, 1, 0, 1, 235, 1, 6, -1),
    A4 = xa_simd_vx(xa_simd_vxm(A3, 1, 1, 1, 0, 5, 219, 6, 6, 64, -1), 1, 1, 1, 0, 2, 235, 2, 6, -1),
    A5 = xa_simd_vx(xa_simd_vxm(A4, 1, 1, 1, 0, 5, 219, 6, 6, 96, -1), 1, 1, 1, 0, 3, 235, 3, 6, -1),
    A6 = xa_asm(
        xa_simd_vx(xa_simd_vxm(A5, 0, 1, 1, 0, 5, 219, 6, 6, 128, -1), 0, 1, 1, 0, 4, 235, 4, 6, -1),
        add_ri(6, 144),
        add_ri(9, 1),
        cmp_rr(9, 1),
        jcc("b", ".Lp384lkp_lp"),
        label(".Lp384lkp_st")
    ),
    A7 = xa_simd_vxm(
        xa_simd_vy_st(
            xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(A6, 7, 0, 0), 7, 32, 1), 7, 64, 2),
            7,
            96,
            3
        ),
        0,
        2,
        1,
        0,
        0,
        127,
        4,
        7,
        128,
        -1
    ),
    xa_asm(
        xa_simd_vzeroall(A7),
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

%% Emit the five P-384 BMI2+ADX+AVX2 leaves appended to `xa-rt-ecc-x64-ir`.
xa_rt_p384_x64_ir() ->
    lists:reverse(xa_rt_p384_lookup_onto(xa_rt_p384_sub_onto(xa_rt_p384_add_onto(xa_rt_p384_sq_onto(xa_rt_p384_mul_onto(nil)))))).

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

