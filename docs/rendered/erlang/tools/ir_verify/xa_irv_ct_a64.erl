% [Alien pure view (erlang) | 84 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xca_reg_ok_p/1, xca_imm_ok_p/3, xca_rz/2, xca_wz/4, xca_sp/1, xca_v/1, xca_tc_av/0, xca_tc_off/2, xca_cc/1, xca_decide/2, xca_logic_src/1, xca_bm_esize/2, xca_bm_bit/4, xca_bm_lo/5, xca_bm_any/5, xca_bm_av/3, xca_pow16/1, xca_movk_top/2, xca_wide_av/2, xca_wrap64/1, xca_keep_rs/2, xca_step_movw/4, xca_shift_av/3, xca_sh_kind/1, xca_alu2/3, xca_alu_fam/1, xca_step_alu/4, xca_step_addi/4, xca_step_bm/4, xca_step_bfm/4, xca_ubfx/2, xca_sext/3, xca_step_bits/4, xca_mul_fix_tag/5, xca_step_mul/4, xca_vshift_k/3, xca_step_mov/4, xca_cmp_op_err/2, xca_step_cmp/4, xca_step_ccmp/7, xca_nzcv_decide/2, xca_step_csel/4, xca_mem_shape/1, xca_rt_key/2, xca_st_val/3, xca_ld/11, xca_tc_region_join/2, xca_tc_p/1, xca_st/9, xca_reg_mem_p/1, xca_mem_op_err/3, xca_step_mem/4, xca_step_pair/4, xca_ld_pair/8, xca_step_adr/4, xca_float_op_p/1, xca_v_arr_p/2, xca_v_ebits/1, xca_v_lane_p/2, xca_simd_op_err/2, xca_simd_srcs/1, xca_simd_dst/1, xca_step_simd/4, xca_arg_avs/1, xca_clobber/2, xca_rt_call/4, xca_step_call/4, xca_tail/4, xca_pure_tail_p/3, xca_cond_out/5, xca_test_decide/3, xca_step_cond/4, xca_step_jmp/4, xca_step/4, xca_step_op/4, xca_nop_p/1, xca_alu_op_p/1, xca_addi_op_p/1, xca_mul_op_p/1, xca_cmp_op_p/1, xca_mem_op_p/1, xca_simd_op_p/1, xca_entry_state/2, xca_entry_pub_loop/2]).

%% True when r is an encodable AArch64 register index in 0..31.
% -spec xca_reg_ok_p(any()) -> boolean().
xca_reg_ok_p(R) ->
    case al_truthy(fixnump(R)) of true -> ((R >= 0) andalso (R =< 31)); false -> nil end.

%% True when k is a fixnum in [lo, hi].
% -spec xca_imm_ok_p(any(), integer(), integer()) -> boolean().
xca_imm_ok_p(K, Lo, Hi) ->
    case al_truthy(fixnump(K)) of true -> ((K >= Lo) andalso (K =< Hi)); false -> nil end.

%% Value of operand register r where 31 encodes xzr.
% -spec xca_rz(any(), integer()) -> any().
xca_rz(St, R) ->
    case (R =:= 31) of
        true -> xct_const(0);
        false -> xcb_reg(St, R)
    end.

%% Write register r (31 = xzr, discarded) with a value number.
% -spec xca_wz(any(), integer(), any(), any()) -> any().
xca_wz(St, R, Av, Vn) ->
    case (R =:= 31) of
        true -> St;
        false -> xcb_set_vn(St, R, Av, Vn)
    end.

%% Current sp offset relative to the entry sp, or nil when untracked.
xca_sp(St) ->
    xct_so(xcb_reg(St, 31)).

%% Key of vector register n.
% -spec xca_v(integer()) -> integer().
xca_v(N) ->
    al_wrap((32 + N)).

%% Abstract value of the thread control block pointer held in x28 (position 0 tracks offsets added to it).
xca_tc_av() ->
    xct_with_po(xct_mk(nil, 0, 0, nil, nil, al_put(#{}, "tcb", true), nil), 0).

%% Exact thread-control-block byte offset of base value b plus disp, or nil when b is not the TCB pointer.
% -spec xca_tc_off(any(), integer()) -> any().
xca_tc_off(B, Disp) ->
    Rs = xct_rs(B),
    case ((not (Rs =:= nil orelse Rs =:= [])) andalso
        maps:is_key("tcb", Rs) andalso
        (xav_list_len(maps:keys(Rs)) =:= 1) andalso
        is_number(xct_po(B)) andalso
        al_null(xct_so(B))) of
        true -> xcb_fx_add(xct_po(B), Disp);
        false -> nil
    end.

%% Canonical x86-64 condition name for an AArch64 condition after a compare (al is kept as "al").
% -spec xca_cc(string()) -> string().
xca_cc(Cc) ->
    case (Cc =:= "eq") of
        true -> "e";
        false -> case ((Cc =:= "cs") orelse (Cc =:= "hs")) of
            true -> "ae";
            false -> case ((Cc =:= "cc") orelse (Cc =:= "lo")) of
                true -> "b";
                false -> case (Cc =:= "mi") of
                    true -> "s";
                    false -> case (Cc =:= "pl") of
                        true -> "ns";
                        false -> case (Cc =:= "vs") of
                            true -> "o";
                            false -> case (Cc =:= "vc") of
                                true -> "no";
                                false -> case (Cc =:= "hi") of
                                    true -> "a";
                                    false -> case (Cc =:= "ls") of
                                        true -> "be";
                                        false -> case (Cc =:= "lt") of
                                            true -> "l";
                                            false -> case (Cc =:= "gt") of
                                                true -> "g";
                                                false -> Cc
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

%% Decide AArch64 condition cc from the current flags source: 1 always, 0 never, -1 data dependent.
% -spec xca_decide(string(), any()) -> integer().
xca_decide(Cc, Src) ->
    K = xca_cc(Cc),
    case ((K =:= "al") orelse (K =:= "nv")) of
        true -> 1;
        false -> case ((is_list(Src) andalso Src =/= []) andalso (al_car(Src) =:= "nzcv")) of
            true -> xca_nzcv_decide(Cc, al_nth(1, Src));
            false -> xcb_decide(K, Src)
        end
    end.

%% Flags source of a logical result r (ands/tst set C = V = 0, so only Z is decided).
xca_logic_src(R) ->
    case (al_truthy(xct_known_p(R)) andalso (xct_ko(R) =:= 0)) of
        true -> ["zf", 1];
        false -> case (not (xct_ko(R) =:= 0)) of
            true -> ["zf", 0];
            false -> nil
        end
    end.

%% Element size of a logical immediate (N, imms): 64 when N = 1, else 32/16/8/4/2 from the leading ones of imms.
% -spec xca_bm_esize(integer(), integer()) -> integer().
xca_bm_esize(N, Imms) ->
    case (N =:= 1) of
        true -> 64;
        false -> case ((Imms band 32) =:= 0) of
            true -> 32;
            false -> case ((Imms band 16) =:= 0) of
                true -> 16;
                false -> case ((Imms band 8) =:= 0) of
                    true -> 8;
                    false -> case ((Imms band 4) =:= 0) of
                        true -> 4;
                        false -> 2
                    end
                end
            end
        end
    end.

%% Bit i (0..63) of the decoded logical immediate (N, immr, imms): an element of S+1 ones rotated right by R.
% -spec xca_bm_bit(integer(), integer(), integer(), integer()) -> boolean().
xca_bm_bit(N, Immr, Imms, I) ->
    E = xca_bm_esize(N, Imms),
    M = al_wrap((E - 1)),
    J = (I band M),
    ((al_wrap((J + (Immr band M))) band M) =< (Imms band M)).

%% Low-16-bit pattern of the logical immediate from bit i (accumulated into acc).
% -spec xca_bm_lo(integer(), integer(), integer(), integer(), integer()) -> integer().
xca_bm_lo(N, Immr, Imms, I, Acc) ->
    case (I >= 16) of
        true -> Acc;
        false ->
            xca_bm_lo(
                N,
                Immr,
                Imms,
                al_wrap((I + 1)),
                case al_truthy(xca_bm_bit(N, Immr, Imms, I)) of
                    true -> (Acc bor al_wrap((1 bsl (I band 63))));
                    false -> Acc
                end
            )
    end.

%% True when any bit i..hi of the logical immediate is set.
% -spec xca_bm_any(integer(), integer(), integer(), integer(), integer()) -> boolean().
xca_bm_any(N, Immr, Imms, I, Hi) ->
    case (I > Hi) of
        true -> nil;
        false -> case al_truthy(xca_bm_bit(N, Immr, Imms, I)) of
            true -> true;
            false -> xca_bm_any(N, Immr, Imms, al_wrap((I + 1)), Hi)
        end
    end.

%% Public abstract value of a logical immediate: exact low 16 bits, hz when bits 16..63 are clear, a fixnum when bits
%% 60..63 agree, nn when bit 63 is clear.
% -spec xca_bm_av(integer(), integer(), integer()) -> any().
xca_bm_av(N, Immr, Imms) ->
    Lo = xca_bm_lo(N, Immr, Imms, 0, 0),
    Hz = (not al_truthy(xca_bm_any(N, Immr, Imms, 16, 63))),
    Top = xca_bm_bit(N, Immr, Imms, 63),
    Fx = case Hz of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Top =:= xca_bm_bit(N, Immr, Imms, 62)) andalso
                (Top =:= xca_bm_bit(N, Immr, Imms, 61)) andalso
                (Top =:= xca_bm_bit(N, Immr, Imms, 60)))
    end,
    V = xct_mk(nil, (Lo bxor 65535), Lo, Hz, Fx, nil, nil),
    case (al_truthy(Hz) orelse (not al_truthy(xca_bm_bit(N, Immr, Imms, 63)))) of
        true -> xct_with_nn(V);
        false -> V
    end.

%% 2^(16*hw) for a wide-move halfword index.
% -spec xca_pow16(integer()) -> integer().
xca_pow16(Hw) ->
    case (Hw =:= 0) of
        true -> 1;
        false -> case (Hw =:= 1) of
            true -> 65536;
            false -> case (Hw =:= 2) of
                true -> 4294967296;
                false -> 281474976710656
            end
        end
    end.

%% movk into bits 48..63 with imm: the low 16 bits of old are kept, and imm alone fixes the sign and magnitude class, so
%% the result is a fixnum when bits 60..63 all agree (imm <= 0x0fff or imm >= 0xf000) and non-negative when bit 63
%% is clear.
% -spec xca_movk_top(any(), integer()) -> any().
xca_movk_top(Old, Imm) ->
    R = xct_mk(xct_s(Old), xct_kz(Old), xct_ko(Old), nil, ((Imm =< 4095) orelse (Imm >= 61440)), nil, nil),
    case (Imm =< 32767) of
        true -> xct_with_nn(R);
        false -> R
    end.

%% Public value of a wide constant u (any integer, read as the signed 64-bit register value it denotes): exact when
%% that value is a fixnum, else only its low 16 bits lo.
% -spec xca_wide_av(any(), integer()) -> any().
xca_wide_av(U, Lo) ->
    W = xca_wrap64(U),
    case al_truthy(xct_fix_p(W)) of
        true -> xct_const(W);
        false -> xct_mk(nil, (Lo bxor 65535), Lo, nil, nil, nil, nil)
    end.

%% The signed 64-bit two's-complement value of the integer u (e.g. a movn result -1 - imm * 2^(16 hw)).
xca_wrap64(U) ->
    M = al_mod(U, 18446744073709551616),
    case (M >= 9223372036854775808) of
        true -> (M - 18446744073709551616);
        false -> M
    end.

%% Carry the pointer provenance of source a onto a partial rewrite r (movk, sbfm): a stack pointer whose offset is
%% lost becomes unattributed, and the exact offset positions are dropped (a TCB pointer then fails closed).
xca_keep_rs(R, A) ->
    Rs = xct_mem_rs(A),
    case (Rs =:= nil orelse Rs =:= []) of
        true -> R;
        false -> xct_with_po(xct_with_rs(R, Rs, nil), nil)
    end.

%% movz / movn / movk rd, imm, lsl #16*hw.
% -spec xca_step_movw(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_movw(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    D = al_nth(1, Ins),
    Imm = al_nth(2, Ins),
    Hw = al_nth(3, Ins),
    case (not ((xav_list_len(Ins) =:= 4) andalso
        al_truthy(xca_reg_ok_p(D)) andalso
        al_truthy(xca_imm_ok_p(Imm, 0, 65535)) andalso
        al_truthy(xca_imm_ok_p(Hw, 0, 3)))) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 register or wide-move operand in " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
        false ->
            U = (Imm * xca_pow16(Hw)),
            Old = xca_rz(St, D),
            R = case (Op =:= movz) of
                true -> xca_wide_av(
                    U,
                    case (Hw =:= 0) of
                        true -> Imm;
                        false -> 0
                    end
                );
                false -> case (Op =:= movn) of
                    true -> xca_wide_av(
                        (-1 - U),
                        case (Hw =:= 0) of
                            true -> (Imm bxor 65535);
                            false -> 65535
                        end
                    );
                    false -> case ((Hw =:= 0) andalso al_truthy(xct_hz(Old))) of
                        true -> xca_keep_rs(xct_const(Imm), Old);
                        false -> case (Hw =:= 0) of
                            true -> xca_keep_rs(xct_mk(xct_s(Old), (Imm bxor 65535), Imm, nil, nil, nil, nil), Old);
                            false -> case al_truthy(xct_known_p(Old)) of
                                true -> xca_keep_rs(xca_wide_av((xct_ko(Old) + U), xct_ko(Old)), Old);
                                false -> case (Hw =:= 3) of
                                    true -> xca_keep_rs(xca_movk_top(Old, Imm), Old);
                                    false -> xca_keep_rs(xct_mk(xct_s(Old), xct_kz(Old), xct_ko(Old), nil, nil, nil, nil), Old)
                                end
                            end
                        end
                    end
                end
            end,
            {values, C, xca_wz(St, D, R, xcb_fresh(Idx)), 0, nil}
    end.

%% Apply a constant shift kind ("lsl" / "lsr" / "asr") by k to av; a known small constant stays an exact constant. A
%% shifted stack address loses its offset, so its region set becomes unattributed (xct-mem-rs).
% -spec xca_shift_av(any(), string(), integer()) -> any().
xca_shift_av(Av, Kind, K) ->
    case (K =:= 0) of
        true -> Av;
        false -> case (al_truthy(xct_known_p(Av)) andalso (Kind =:= "lsl") andalso (al_wrap((K + 16)) < 60)) of
            true -> xct_with_rs(xct_const(al_wrap((xct_ko(Av) bsl (K band 63)))), xct_mem_rs(Av), nil);
            false -> case (al_truthy(xct_known_p(Av)) andalso (not (Kind =:= "lsl"))) of
                true -> xct_with_rs(xct_const((xct_ko(Av) bsr (K band 63))), xct_mem_rs(Av), nil);
                false -> case (Kind =:= "lsl") of
                    true -> xct_shl_k(Av, K);
                    false -> case (Kind =:= "lsr") of
                        true -> xct_with_nn(xct_shr_k(Av, K, nil));
                        false -> xct_shr_k(Av, K, true)
                    end
                end
            end
        end
    end.

%% Shift kind of a shifted-register mnemonic suffix, or nil for the plain register form.
% -spec xca_sh_kind(any()) -> any().
xca_sh_kind(Op) ->
    S = al_str(Op),
    case al_truthy(xav_str_ends_with_p(S, "-lsl")) of
        true -> "lsl";
        false -> case al_truthy(xav_str_ends_with_p(S, "-lsr")) of
            true -> "lsr";
            false -> case al_truthy(xav_str_ends_with_p(S, "-asr")) of
                true -> "asr";
                false -> nil
            end
        end
    end.

%% Result of a two-operand integer op family (add/sub/and/bic/orr/orn/eor) on abstract values a and b.
% -spec xca_alu2(string(), any(), any()) -> any().
xca_alu2(Fam, A, B) ->
    case (Fam =:= "add") of
        true -> xct_addsub(A, B, nil);
        false -> case (Fam =:= "sub") of
            true -> xct_addsub(A, B, true);
            false -> case (Fam =:= "and") of
                true -> xct_and(A, B);
                false -> case (Fam =:= "bic") of
                    true -> xct_and(A, xct_not(B));
                    false -> case (Fam =:= "orr") of
                        true -> xct_or(A, B);
                        false -> case (Fam =:= "orn") of
                            true -> xct_or(A, xct_not(B));
                            false -> xct_xor(A, B)
                        end
                    end
                end
            end
        end
    end.

%% Operation family of a register ALU mnemonic.
% -spec xca_alu_fam(any()) -> string().
xca_alu_fam(Op) ->
    S = al_str(Op),
    case al_truthy(xav_str_starts_with_p(S, "adds")) of
        true -> "add";
        false -> case al_truthy(xav_str_starts_with_p(S, "add")) of
            true -> "add";
            false -> case al_truthy(xav_str_starts_with_p(S, "subs")) of
                true -> "sub";
                false -> case al_truthy(xav_str_starts_with_p(S, "sub")) of
                    true -> "sub";
                    false -> case al_truthy(xav_str_starts_with_p(S, "and")) of
                        true -> "and";
                        false -> case al_truthy(xav_str_starts_with_p(S, "bic")) of
                            true -> "bic";
                            false -> case al_truthy(xav_str_starts_with_p(S, "orr")) of
                                true -> "orr";
                                false -> case al_truthy(xav_str_starts_with_p(S, "orn")) of
                                    true -> "orn";
                                    false -> "eor"
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Register ALU forms (add/sub/adds/subs/and/bic/orr/orn/eor, shifted forms, add-ext/sub-ext, mvn, neg). x - x and
%% x ^ x are public zeros; adds/subs set the flags (subs with compare semantics).
% -spec xca_step_alu(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_alu(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    D = al_nth(1, Ins),
    Unary = ((Op =:= 'mvn-r') orelse (Op =:= 'neg-r')),
    Ext = ((Op =:= 'add-ext') orelse (Op =:= 'sub-ext')),
    N = case al_truthy(Unary) of
        true -> 31;
        false -> al_nth(2, Ins)
    end,
    M = case al_truthy(Unary) of
        true -> al_nth(2, Ins);
        false -> al_nth(3, Ins)
    end,
    Kind = xca_sh_kind(Op),
    Ok = case (xav_list_len(Ins) =:= case al_truthy(Unary) of
        true -> 3;
        false -> case (not (Kind =:= nil orelse Kind =:= [])) of
            true -> 5;
            false -> 4
        end
    end) of
        true ->
            case al_truthy(xca_reg_ok_p(D)) of
                true ->
                    case al_truthy(xca_reg_ok_p(N)) of
                        true ->
                            case al_truthy(xca_reg_ok_p(M)) of
                                true ->
                                    case (Kind =:= nil orelse Kind =:= []) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xca_imm_ok_p(al_nth(4, Ins), 0, 63)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case (not al_truthy(Ok)) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 register or shift operand in " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
        false ->
            Fam = case (Op =:= 'mvn-r') of
                true -> "orn";
                false -> case (Op =:= 'neg-r') of
                    true -> "sub";
                    false -> xca_alu_fam(Op)
                end
            end,
            A = case al_truthy(Ext) of
                true -> xcb_reg(St, N);
                false -> xca_rz(St, N)
            end,
            B = case (Kind =:= nil orelse Kind =:= []) of
                true -> xca_rz(St, M);
                false -> xca_shift_av(xca_rz(St, M), Kind, al_nth(4, Ins))
            end,
            Same = ((Kind =:= nil orelse Kind =:= []) andalso
                (not al_truthy(Ext)) andalso
                (not al_truthy(Unary)) andalso
                (N =:= M) andalso
                (not (N =:= 31)) andalso
                ((Fam =:= "sub") orelse (Fam =:= "eor"))),
            R = case al_truthy(Same) of
                true -> xct_const(0);
                false -> xca_alu2(Fam, A, B)
            end,
            St1 = case (al_truthy(Ext) andalso (D =:= 31)) of
                true -> xcb_set(St, 31, R);
                false -> xca_wz(St, D, R, xcb_fresh(Idx))
            end,
            case (Op =:= 'subs-r') of
                true -> Va0 = case ((N =:= 31) orelse (D =:= N)) of
                    true -> nil;
                    false -> xcb_vn(St, N)
                end,
                NeedVn = ((not (N =:= 31)) andalso (not (D =:= N)) andalso (Va0 =:= nil orelse Va0 =:= [])),
                Va = case al_truthy(NeedVn) of
                    true -> ("n" ++ al_str(Idx));
                    false -> Va0
                end,
                St2 = case al_truthy(NeedVn) of
                    true -> xcb_set_vn(St1, N, A, Va);
                    false -> St1
                end,
                {values, C, xcb_set_flags_xk(
    St2,
    case xct_s(A) of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> xct_s(B) end,
    xcb_cmp_src(A, B, Same),
    case (Va =:= nil orelse Va =:= []) of
        true -> nil;
        false -> al_cons(Va, xcb_bnd(B))
    end,
    xcb_small_k(B)
), 0, nil};
                false -> case (Op =:= 'adds-r') of
                    true -> {values, C, xcb_set_flags(
    St1,
    case xct_s(A) of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> xct_s(B) end,
    xcb_arith_src(R)
), 0, nil};
                    false -> {values, C, St1, 0, nil}
                end
            end
    end.

%% Immediate add/sub (rn and rd 31 = sp; the flag-setting forms write xzr), with exact stack-offset tracking
%% and strict AArch64 0..4095 imm12 and 0..31 register validation before scaling or negation.
% -spec xca_step_addi(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_addi(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    S = al_str(Op),
    D = al_nth(1, Ins),
    Rn = al_nth(2, Ins),
    Imm = al_nth(3, Ins),
    case (not ((xav_list_len(Ins) =:= 4) andalso
        al_truthy(xca_reg_ok_p(D)) andalso
        al_truthy(xca_reg_ok_p(Rn)) andalso
        al_truthy(xca_imm_ok_p(Imm, 0, 4095)))) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid register or imm12 out of AArch64 0..4095 range in " ++ S ++ " (fail closed)")
), St, 3, nil};
        false ->
            Fl = ((Op =:= 'adds-i') orelse
                (Op =:= 'adds-i12') orelse
                (Op =:= 'subs-i') orelse
                (Op =:= 'subs-i12')),
            SubP = xav_str_starts_with_p(S, "sub"),
            K0 = case al_truthy(xav_str_ends_with_p(S, "12")) of
                true -> al_wrap((Imm * 4096));
                false -> Imm
            end,
            K = case al_truthy(SubP) of
                true -> al_wrap((0 - K0));
                false -> K0
            end,
            A = xcb_reg(St, Rn),
            B = xct_const(K0),
            Iv = maps:get("iv", C, nil),
            Nx = case (al_wrap((Idx + 1)) < al_len(Iv)) of
                true -> al_at(Iv, al_wrap((Idx + 1)));
                false -> nil
            end,
            DeferAl = case al_truthy(xav_str_ends_with_p(S, "12")) of
                true ->
                    case (is_list(Nx) andalso Nx =/= []) of
                        true ->
                            case (xav_list_len(Nx) =:= 4) of
                                true ->
                                    case ((al_truthy(SubP) andalso (al_car(Nx) =:= 'sub-i')) orelse
                                        ((not al_truthy(SubP)) andalso (al_car(Nx) =:= 'add-i'))) of
                                        true ->
                                            ((al_nth(1, Nx) =:= D) andalso (al_nth(2, Nx) =:= D));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            {values, C2, Alv} = case (al_truthy(Fl) orelse (D =:= 31) orelse al_truthy(DeferAl)) of
                true -> {values, C, nil};
                false -> xcb_try_alloca_mat(C, A, K)
            end,
            case (not (Alv =:= nil orelse Alv =:= [])) of
                true -> {values, C2, xcb_set_vn(St, D, Alv, xcb_fresh(Idx)), 0, nil};
                false ->
                    R = xcb_so_imm(xct_addsub(A, B, SubP), A, K),
                    case ((not al_truthy(Fl)) andalso
                        (D =:= 31) andalso
                        (not al_null(xct_so(A))) andalso
                        al_null(xct_so(R))) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": sp arithmetic offset overflow (fail closed)")), St, 3, nil};
                        false ->
                            St1 = case al_truthy(Fl) of
                                true -> xca_wz(St, D, R, xcb_fresh(Idx));
                                false -> case (D =:= 31) of
                                    true -> xcb_set(St, 31, R);
                                    false -> xcb_off_vn(
                                        xcb_set_vn(St, D, R, xcb_fresh(Idx)),
                                        case (Rn =:= 31) of
                                            true -> nil;
                                            false -> xcb_vn(St, Rn)
                                        end,
                                        K,
                                        Idx
                                    )
                                end
                            end,
                            case al_truthy(Fl) of
                                true ->
                                    Va0 = case ((Rn =:= 31) orelse (D =:= Rn)) of
                                        true -> nil;
                                        false -> xcb_vn(St, Rn)
                                    end,
                                    NeedVn = case al_truthy(SubP) of
                                        true ->
                                            ((not (Rn =:= 31)) andalso (not (D =:= Rn)) andalso (Va0 =:= nil orelse Va0 =:= []));
                                        false -> nil
                                    end,
                                    Va = case al_truthy(NeedVn) of
                                        true -> ("n" ++ al_str(Idx));
                                        false -> Va0
                                    end,
                                    St2 = case al_truthy(NeedVn) of
                                        true -> xcb_set_vn(St1, Rn, A, Va);
                                        false -> St1
                                    end,
                                    {values, C, xcb_set_flags_xk(
    St2,
    xct_s(A),
    case al_truthy(SubP) of
        true -> xcb_cmp_src(A, B, nil);
        false -> xcb_arith_src(R)
    end,
    case (al_truthy(SubP) andalso (not (Va =:= nil orelse Va =:= []))) of
        true -> al_cons(Va, xcb_bnd(B));
        false -> nil
    end,
    case al_truthy(SubP) of
        true -> xcb_small_k(B);
        false -> nil
    end
), 0, nil};
                                false -> {values, C, St1, 0, nil}
                            end
                    end
            end
    end.

%% Logical immediates (and/orr/eor with N = 1 or the replicated N = 0 forms). Rd = 31 encodes sp here, so such a
%% write replaces the stack pointer with an untracked value (fail closed on later stack accesses).
% -spec xca_step_bm(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_bm(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    S = al_str(Op),
    D = al_nth(1, Ins),
    Rn = al_nth(2, Ins),
    Immr = al_nth(3, Ins),
    Imms = al_nth(4, Ins),
    case (not ((xav_list_len(Ins) =:= 5) andalso
        al_truthy(xca_reg_ok_p(D)) andalso
        al_truthy(xca_reg_ok_p(Rn)) andalso
        al_truthy(xca_imm_ok_p(Immr, 0, 63)) andalso
        al_truthy(xca_imm_ok_p(Imms, 0, 63)))) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 logical bitmask operand in " ++ S ++ " (fail closed)")
), St, 3, nil};
        false ->
            N = case al_truthy(xav_str_ends_with_p(S, "0")) of
                true -> 0;
                false -> 1
            end,
            Mask = xca_bm_av(N, Immr, Imms),
            A = xca_rz(St, Rn),
            R = case al_truthy(xav_str_starts_with_p(S, "and")) of
                true -> xct_and(A, Mask);
                false -> case al_truthy(xav_str_starts_with_p(S, "orr")) of
                    true -> xct_or(A, Mask);
                    false -> xct_xor(A, Mask)
                end
            end,
            {values, C, case (D =:= 31) of
    true -> xcb_set(St, 31, xct_with_rs(R, xct_rs(R), nil));
    false -> xcb_set_vn(St, D, R, xcb_fresh(Idx))
end, 0, nil}
    end.

%% ubfm/sbfm: lsr/asr/lsl aliases are exact shifts (with the block-local (asr (lsl x 3) 3) == x identity and
%% non-wrapping public pure-scalar source VN minting for lsl #3 UB back-propagation), ubfx and ubfiz are masks plus
%% shifts, sign extensions keep their low known bits, and other bitfields are plain data flow.
% -spec xca_step_bfm(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_bfm(C, St, Ins, Idx) ->
    Sg = (al_car(Ins) =:= sbfm),
    D = al_nth(1, Ins),
    S = al_nth(2, Ins),
    Immr = al_nth(3, Ins),
    Imms = al_nth(4, Ins),
    case (not ((xav_list_len(Ins) =:= 5) andalso
        al_truthy(xca_reg_ok_p(D)) andalso
        al_truthy(xca_reg_ok_p(S)) andalso
        al_truthy(xca_imm_ok_p(Immr, 0, 63)) andalso
        al_truthy(xca_imm_ok_p(Imms, 0, 63)))) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 bitfield operand in " ++ al_str(al_car(Ins)) ++ " (fail closed)")
), St, 3, nil};
        false ->
            A = xca_rz(St, S),
            Vn0 = case (S =:= 31) of
                true -> nil;
                false -> xcb_vn(St, S)
            end,
            LslK = case ((not al_truthy(Sg)) andalso (Imms < 63) andalso (al_wrap((Imms + 1)) =:= Immr)) of
                true -> al_wrap((64 - Immr));
                false -> -1
            end,
            Mint = case (LslK =:= 3) of
                true ->
                    case (Vn0 =:= nil orelse Vn0 =:= []) of
                        true ->
                            case (not (S =:= 31)) of
                                true ->
                                    case (not (D =:= 31)) of
                                        true ->
                                            case (not (D =:= S)) of
                                                true ->
                                                    case al_truthy(xct_nn(A)) of
                                                        true ->
                                                            case al_truthy(xct_fx(A)) of
                                                                true ->
                                                                    case (not al_truthy(xct_s(A))) of true -> xct_scalar_p(A); false -> nil end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Vn = case al_truthy(Mint) of
                true -> ("s" ++ al_str(Idx));
                false -> Vn0
            end,
            St0 = case al_truthy(Mint) of
                true -> xcb_set_vn(St, S, A, Vn);
                false -> St
            end,
            Orig = case (al_truthy(Sg) andalso
                (Imms =:= 63) andalso
                (Immr =:= 3) andalso
                (not (Vn =:= nil orelse Vn =:= []))) of
                true -> maps:get(("h" ++ al_str(Vn)), al_at(St0, 3), nil);
                false -> nil
            end,
            Nvn = case (Orig =:= nil orelse Orig =:= []) of
                true -> xcb_fresh(Idx);
                false -> Orig
            end,
            R = case ((Imms =:= 63) andalso al_truthy(Sg)) of
                true -> xct_shr_k(A, Immr, true);
                false -> case (Imms =:= 63) of
                    true -> xca_shift_av(A, "lsr", Immr);
                    false -> case (LslK >= 0) of
                        true -> xct_shl_k(A, LslK);
                        false -> case al_truthy(Sg) of
                            true -> xca_sext(A, Immr, Imms);
                            false -> case (Imms >= Immr) of
                                true -> xca_ubfx(xca_shift_av(A, "lsr", Immr), al_wrap((al_wrap((Imms - Immr)) + 1)));
                                false -> xct_shl_k(xca_ubfx(A, al_wrap((Imms + 1))), al_wrap((64 - Immr)))
                            end
                        end
                    end
                end
            end,
            St1 = xca_wz(St0, D, R, Nvn),
            {values, C, case ((LslK =:= 3) andalso
    al_truthy(xct_fx(A)) andalso
    (not (Vn =:= nil orelse Vn =:= [])) andalso
    (not (D =:= 31))) of
    true -> xcb_set_sh3(St1, Nvn, Vn);
    false -> St1
end, 0, nil}
    end.

%% Keep the low w bits of a (ubfx / uxtb / uxth / uxtw): non-negative, and a fixnum when w <= 60; a stack address
%% loses its offset (xct-mem-rs).
% -spec xca_ubfx(any(), integer()) -> any().
xca_ubfx(A, W) ->
    R = case (W =< 16) of
        true -> xct_and(A, xct_const(al_wrap((al_wrap((1 bsl (W band 63))) - 1))));
        false -> xct_mk(xct_s(A), xct_kz(A), xct_ko(A), nil, (W =< 60), xct_mem_rs(A), nil)
    end,
    xct_with_nn(R).

%% Signed bitfield extract: sxtb/sxth/sxtw (immr = 0) keep the low imms+1 known bits; the result of a field no wider
%% than 61 bits is a fixnum (a signed 61-bit field spans exactly the fixnum range).
% -spec xca_sext(any(), integer(), integer()) -> any().
xca_sext(A, Immr, Imms) ->
    W = al_wrap((al_wrap((Imms - Immr)) + 1)),
    Fx = ((Imms >= Immr) andalso (W =< 61)),
    case (Immr =:= 0) of
        true ->
            M = case (W >= 16) of
                true -> 65535;
                false -> al_wrap((al_wrap((1 bsl (W band 63))) - 1))
            end,
            xca_keep_rs(xct_mk(xct_s(A), (xct_kz(A) band M), (xct_ko(A) band M), nil, Fx, nil, nil), A);
        false -> xca_keep_rs(xct_mk(xct_s(A), 0, 0, nil, Fx, nil, nil), A)
    end.

%% Constant rotates (ror-i32 zero-extends), bit reversal, byte reversal and count-leading-zeros: data flow.
% -spec xca_step_bits(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_bits(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    D = al_nth(1, Ins),
    S = al_nth(2, Ins),
    Rot = ((Op =:= 'ror-i32') orelse (Op =:= 'ror-i64')),
    Lim = case (Op =:= 'ror-i32') of
        true -> 31;
        false -> 63
    end,
    case (not (al_truthy(xca_reg_ok_p(D)) andalso
        al_truthy(xca_reg_ok_p(S)) andalso
        al_truthy(case al_truthy(Rot) of
            true -> case (xav_list_len(Ins) =:= 4) of true -> xca_imm_ok_p(al_nth(3, Ins), 0, Lim); false -> nil end;
            false -> (xav_list_len(Ins) =:= 3)
        end))) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 register or rotate operand in " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
        false ->
            A = xca_rz(St, S),
            R = case (Op =:= clz) of
                true -> xct_mk(xct_s(A), 65408, 0, true, true, nil, nil);
                false -> case ((Op =:= 'ror-i32') orelse (Op =:= rev32)) of
                    true -> xct_zext(xct_data([A]), 32);
                    false -> xct_data([A])
                end
            end,
            {values, C, xca_wz(St, D, R, xcb_fresh(Idx)), 0, nil}
    end.

%% Record block-local fixnum*k (0..8) multiply tag so smulh+mul+cmp-r-asr63 proves no signed 64-bit overflow.
% -spec xca_mul_fix_tag(any(), integer(), any(), integer(), any()) -> any().
xca_mul_fix_tag(St, Rn, A, Rm, B) ->
    Vn = case (Rn =:= 31) of
        true -> nil;
        false -> xcb_vn(St, Rn)
    end,
    Vm = case (Rm =:= 31) of
        true -> nil;
        false -> xcb_vn(St, Rm)
    end,
    case ((not (Vn =:= nil orelse Vn =:= [])) andalso al_truthy(xct_fix_mul_no_ovf_p(A, B))) of
        true -> [Vn, xct_ko(B)];
        false -> case ((not (Vm =:= nil orelse Vm =:= [])) andalso al_truthy(xct_fix_mul_no_ovf_p(B, A))) of
            true -> [Vm, xct_ko(A)];
            false -> nil
        end
    end.

%% Multiply, multiply-add/sub, high multiplies (constant time on AArch64), divisions (a sink on secrets), variable
%% shifts and rotates (a secret count is a sink, matching the x86-64 cl rule) and CRC32C (data flow).
% -spec xca_step_mul(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_mul(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    D = al_nth(1, Ins),
    Rn = al_nth(2, Ins),
    Rm = al_nth(3, Ins),
    M4 = ((Op =:= madd) orelse (Op =:= msub)),
    case (not (al_truthy(xca_reg_ok_p(D)) andalso
        al_truthy(xca_reg_ok_p(Rn)) andalso
        al_truthy(xca_reg_ok_p(Rm)) andalso
        al_truthy(case al_truthy(M4) of
            true -> case (xav_list_len(Ins) =:= 5) of true -> xca_reg_ok_p(al_nth(4, Ins)); false -> nil end;
            false -> (xav_list_len(Ins) =:= 4)
        end))) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 register operand in " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
        false ->
            A = xca_rz(St, Rn),
            B = xca_rz(St, Rm),
            Acc = case al_truthy(M4) of
                true -> xca_rz(St, al_nth(4, Ins));
                false -> nil
            end,
            Div = ((Op =:= sdiv) orelse (Op =:= udiv) orelse (Op =:= udiv32)),
            Vsh = ((Op =:= lslv) orelse
                (Op =:= lsrv) orelse
                (Op =:= asrv) orelse
                (Op =:= rorv) orelse
                (Op =:= rorv32)),
            C1 = case (al_truthy(Div) andalso (al_truthy(xct_s(A)) orelse al_truthy(xct_s(B)))) of
                true -> xct_viol(C, (xcb_where(C, Idx) ++ ": secret operand to variable-latency " ++ al_str(Op)));
                false -> case (al_truthy(Vsh) andalso al_truthy(xct_s(B))) of
                    true -> xct_viol(C, (xcb_where(C, Idx) ++ ": secret variable shift count in " ++ al_str(Op)));
                    false -> C
                end
            end,
            Ftag = case ((Op =:= mul) orelse (Op =:= smulh)) of
                true -> xca_mul_fix_tag(St, Rn, A, Rm, B);
                false -> nil
            end,
            R = case (Op =:= mul) of
                true -> case (al_truthy(xct_known_p(B)) andalso (xct_ko(B) =:= 8)) of
                    true -> xct_shl_k(A, 3);
                    false -> case (al_truthy(xct_known_p(A)) andalso (xct_ko(A) =:= 8)) of
                        true -> xct_shl_k(B, 3);
                        false -> xct_mul(A, B)
                    end
                end;
                false -> case (Op =:= madd) of
                    true -> xct_addsub(Acc, xct_mul(A, B), nil);
                    false -> case (Op =:= msub) of
                        true -> xct_addsub(Acc, xct_mul(A, B), true);
                        false -> case (al_truthy(Vsh) andalso al_truthy(xct_known_p(B))) of
                            true -> xca_vshift_k(
                                Op,
                                A,
                                (xct_ko(B) band case (Op =:= rorv32) of
                                    true -> 31;
                                    false -> 63
                                end)
                            );
                            false -> case ((Op =:= asrv) andalso al_truthy(xct_fx(A))) of
                                true -> al_put(xct_data([A, B]), 4, true);
                                false -> case ((Op =:= udiv32) orelse
                                    (Op =:= rorv32) orelse
                                    al_truthy(xav_str_starts_with_p(al_str(Op), "crc32c"))) of
                                    true -> xct_zext(xct_data([A, B]), 32);
                                    false -> xct_data([A, B])
                                end
                            end
                        end
                    end
                end
            end,
            Nvn = xcb_fresh(Idx),
            St1 = xca_wz(St, D, R, Nvn),
            St2 = case ((not (Ftag =:= nil orelse Ftag =:= [])) andalso (not (D =:= 31))) of
                true ->
                    al_vec([
                        al_at(St1, 0),
                        al_at(St1, 1),
                        al_at(St1, 2),
                        al_put(al_at(St1, 3), (case (Op =:= smulh) of
                            true -> "mh";
                            false -> "ml"
                        end ++ al_str(Nvn)), Ftag)
                    ]);
                false -> St1
            end,
            {values, C1, St2, 0, nil}
    end.

%% A variable shift whose count is a known constant k.
% -spec xca_vshift_k(any(), any(), integer()) -> any().
xca_vshift_k(Op, A, K) ->
    case (Op =:= lslv) of
        true -> xca_shift_av(A, "lsl", K);
        false -> case (Op =:= lsrv) of
            true -> xca_shift_av(A, "lsr", K);
            false -> case (Op =:= asrv) of
                true -> xca_shift_av(A, "asr", K);
                false -> case (Op =:= rorv32) of
                    true -> xct_zext(xct_data([A]), 32);
                    false -> xct_data([A])
                end
            end
        end
    end.

%% Register moves: mov-rr with operand 31 moves to or from sp; pure public scalar copies mint a block-local VN if absent.
% -spec xca_step_mov(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_mov(C, St, Ins, Idx) ->
    D = al_nth(1, Ins),
    S = al_nth(2, Ins),
    case (not ((xav_list_len(Ins) =:= 3) andalso
        al_truthy(xca_reg_ok_p(D)) andalso
        al_truthy(xca_reg_ok_p(S)))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid AArch64 register operand in mov-rr (fail closed)")), St, 3, nil};
        false -> case (D =:= 31) of
            true -> {values, C, xcb_set(St, 31, xcb_reg(St, S)), 0, nil};
            false -> case ((S =:= 27) andalso al_truthy(xct_hp_reg_p(xcb_reg(St, 27)))) of
                true -> {values, C2, St2} = xcb_hp_copy(C, St, D, 27, Idx),
                {values, C2, St2, 0, nil};
                false -> V = xcb_reg(St, S),
                Vn0 = xcb_vn(St, S),
                Mint = case (Vn0 =:= nil orelse Vn0 =:= []) of
                    true ->
                        case (not (D =:= S)) of
                            true ->
                                case (not (S =:= 31)) of
                                    true ->
                                        case (not al_truthy(xct_hp_reg_p(V))) of
                                            true ->
                                                case (not al_truthy(xct_s(V))) of true -> xct_scalar_p(V); false -> nil end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                Vn = case al_truthy(Mint) of
                    true -> xcb_fresh(Idx);
                    false -> Vn0
                end,
                St0 = case al_truthy(Mint) of
                    true -> xcb_set_vn(St, S, V, Vn);
                    false -> St
                end,
                {values, C, xcb_set_vn(St0, D, V, Vn), 0, nil}
            end
        end
    end.

%% Validate AArch64 cmp/cmn/tst/ccmp operand registers and encodable immediate ranges; returns nil or diagnostic suffix.
% -spec xca_cmp_op_err(any(), list()) -> string() | nil.
xca_cmp_op_err(Op, Ins) ->
    Al = xav_list_len(Ins),
    N = al_nth(1, Ins),
    Kind = xca_sh_kind(Op),
    case (not al_truthy(xca_reg_ok_p(N))) of
        true -> "invalid AArch64 register in compare (fail closed)";
        false -> case ((Op =:= 'cmp-i') orelse (Op =:= 'cmp-i12') orelse (Op =:= 'cmn-i') orelse (Op =:= 'cmn-i12')) of
            true -> case ((Al =:= 3) andalso al_truthy(xca_imm_ok_p(al_nth(2, Ins), 0, 4095))) of
                true -> nil;
                false -> "compare immediate out of AArch64 0..4095 range (fail closed)"
            end;
            false -> case (Op =:= 'ccmp-i') of
                true -> case ((Al =:= 5) andalso
                    al_truthy(xca_imm_ok_p(al_nth(2, Ins), 0, 31)) andalso
                    al_truthy(xca_imm_ok_p(al_nth(3, Ins), 0, 15)) andalso
                    is_list(al_nth(4, Ins))) of
                    true -> nil;
                    false -> "invalid AArch64 ccmp-i operand (fail closed)"
                end;
                false -> case ((Op =:= 'tst-bm') orelse (Op =:= 'tst-bm0')) of
                    true -> case ((Al =:= 4) andalso
                        al_truthy(xca_imm_ok_p(al_nth(2, Ins), 0, 63)) andalso
                        al_truthy(xca_imm_ok_p(al_nth(3, Ins), 0, 63))) of
                        true -> nil;
                        false -> "invalid AArch64 tst-bm operand (fail closed)"
                    end;
                    false -> case (not (Kind =:= nil orelse Kind =:= [])) of
                        true -> case ((Al =:= 4) andalso
                            al_truthy(xca_reg_ok_p(al_nth(2, Ins))) andalso
                            al_truthy(xca_imm_ok_p(al_nth(3, Ins), 0, 63))) of
                            true -> nil;
                            false -> "invalid AArch64 shifted compare operand (fail closed)"
                        end;
                        false -> case (not ((Al =:= 3) andalso al_truthy(xca_reg_ok_p(al_nth(2, Ins))))) of
                            true -> "invalid AArch64 register in compare (fail closed)";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% cmp/cmn/tst (register, shifted, immediate, sp, bitmask) and ccmp: flags only. The compare (asr (lsl x 3) 3)
%% == x of a fixnum range check is decided through the block-local identity map.
% -spec xca_step_cmp(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_cmp(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    Cerr = xca_cmp_op_err(Op, Ins),
    case (not (Cerr =:= nil orelse Cerr =:= [])) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": " ++ Cerr)), St, 3, nil};
        false ->
            S = al_str(Op),
            ImmP = ((Op =:= 'cmp-i') orelse
                (Op =:= 'cmp-i12') orelse
                (Op =:= 'cmn-i') orelse
                (Op =:= 'cmn-i12') orelse
                (Op =:= 'ccmp-i')),
            BmP = ((Op =:= 'tst-bm') orelse (Op =:= 'tst-bm0')),
            N = al_nth(1, Ins),
            SpN = case (al_truthy(ImmP) orelse (Op =:= 'cmp-sp')) of
                true ->
                    (not (Op =:= 'ccmp-i'));
                false -> nil
            end,
            A = case al_truthy(SpN) of
                true -> xcb_reg(St, N);
                false -> xca_rz(St, N)
            end,
            Kind = case (Op =:= 'cmp-r-asr63') of
                true -> "asr";
                false -> xca_sh_kind(Op)
            end,
            K = case (Op =:= 'cmp-r-asr63') of
                true -> 63;
                false -> case (Kind =:= nil orelse Kind =:= []) of
                    true -> 0;
                    false -> al_nth(3, Ins)
                end
            end,
            B = case al_truthy(xav_str_ends_with_p(S, "12")) of
                true -> xct_const(al_wrap((al_nth(2, Ins) * 4096)));
                false -> case al_truthy(ImmP) of
                    true -> xct_const(al_nth(2, Ins));
                    false -> case al_truthy(BmP) of
                        true -> xca_bm_av(
                            case (Op =:= 'tst-bm0') of
                                true -> 0;
                                false -> 1
                            end,
                            al_nth(2, Ins),
                            al_nth(3, Ins)
                        );
                        false -> xca_shift_av(
                            xca_rz(St, al_nth(2, Ins)),
                            case (Kind =:= nil orelse Kind =:= []) of
                                true -> "lsl";
                                false -> Kind
                            end,
                            K
                        )
                    end
                end
            end,
            Va = case ((N =:= 31) andalso (not al_truthy(SpN))) of
                true -> nil;
                false -> xcb_vn(St, N)
            end,
            Vm = case (al_truthy(ImmP) orelse al_truthy(BmP) orelse (al_nth(2, Ins) =:= 31)) of
                true -> nil;
                false -> xcb_vn(St, al_nth(2, Ins))
            end,
            Sh3 = ((Kind =:= "asr") andalso
                (K =:= 3) andalso
                (not (Vm =:= nil orelse Vm =:= [])) andalso
                (not (Va =:= nil orelse Va =:= [])) andalso
                (maps:get(("h" ++ al_str(Vm)), al_at(St, 3), nil) =:= Va)),
            Mh = case ((Op =:= 'cmp-r-asr63') andalso (not (Va =:= nil orelse Va =:= []))) of
                true -> maps:get(("mh" ++ al_str(Va)), al_at(St, 3), nil);
                false -> nil
            end,
            Ml = case ((Op =:= 'cmp-r-asr63') andalso (not (Vm =:= nil orelse Vm =:= []))) of
                true -> maps:get(("ml" ++ al_str(Vm)), al_at(St, 3), nil);
                false -> nil
            end,
            Movf = ((not (Mh =:= nil orelse Mh =:= [])) andalso (Mh =:= Ml)),
            Same = case Sh3 of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case Movf of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (((not al_truthy(ImmP)) andalso
                                    (not al_truthy(BmP)) andalso
                                    (Kind =:= nil orelse Kind =:= []) andalso
                                    (N =:= al_nth(2, Ins)) andalso
                                    (not (N =:= 31))) orelse
                                ((Kind =:= nil orelse Kind =:= []) andalso
                                    (not (Va =:= nil orelse Va =:= [])) andalso
                                    (Va =:= Vm)))
                    end
            end,
            Fs = case xct_s(A) of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> xct_s(B) end,
            case (Op =:= 'ccmp-i') of
                true -> xca_step_ccmp(C, St, Ins, A, B, Same, Fs);
                false -> case ((Op =:= 'cmn-i') orelse (Op =:= 'cmn-i12')) of
                    true -> {values, C, xcb_set_flags(St, Fs, xcb_arith_src(xct_addsub(A, B, nil))), 0, nil};
                    false -> case al_truthy(xav_str_starts_with_p(S, "tst")) of
                        true -> {values, C, xcb_set_flags(
    St,
    Fs,
    xca_logic_src(
        case al_truthy(Same) of
            true -> A;
            false -> xct_and(A, B)
        end
    )
), 0, nil};
                        false -> NeedVn = ((Va =:= nil orelse Va =:= []) andalso (not (N =:= 31))),
                        Va1 = case al_truthy(NeedVn) of
                            true -> xcb_fresh(Idx);
                            false -> Va
                        end,
                        St1 = case al_truthy(NeedVn) of
                            true -> xcb_set_vn(St, N, A, Va1);
                            false -> St
                        end,
                        {values, C, xcb_set_flags_xk(
    St1,
    Fs,
    xcb_cmp_src(A, B, Same),
    case (Va1 =:= nil orelse Va1 =:= []) of
        true -> nil;
        false -> al_cons(Va1, xcb_bnd(B))
    end,
    xcb_small_k(B)
), 0, nil}
                    end
                end
            end
    end.

%% ccmp-i rn #imm #nzcv cond: when cond is decided on the current flags the result is either the compare of rn with
%% imm or the constant NZCV nibble (both carry only their own taint); an undecided cond joins both and the flags taint.
% -spec xca_step_ccmp(xai_cfg_map(), any(), any(), any(), any(), boolean(), boolean()) -> any().
xca_step_ccmp(C, St, Ins, A, B, Same, Fs) ->
    Fl = xcb_flags(St),
    Dec = xca_decide(al_nth(4, Ins), al_at(Fl, 1)),
    case (Dec =:= 1) of
        true -> {values, C, xcb_set_flags(St, Fs, xcb_cmp_src(A, B, Same)), 0, nil};
        false -> case (Dec =:= 0) of
            true -> {values, C, xcb_set_flags(St, nil, ["nzcv", al_nth(3, Ins)]), 0, nil};
            false -> {values, C, xcb_set_flags(
    St,
    case Fs of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_at(Fl, 0) end,
    nil
), 0, nil}
        end
    end.

%% Decision of AArch64 condition cc on the constant flags nibble nz (N = 8, Z = 4, C = 2, V = 1): 1, 0, or -1 when
%% cc is not a condition name.
% -spec xca_nzcv_decide(string(), integer()) -> integer().
xca_nzcv_decide(Cc, Nz) ->
    N = ((Nz band 8) =:= 8),
    Z = ((Nz band 4) =:= 4),
    Cf = ((Nz band 2) =:= 2),
    V = ((Nz band 1) =:= 1),
    R = case (Cc =:= "eq") of
        true -> Z;
        false -> case (Cc =:= "ne") of
            true -> (not al_truthy(Z));
            false -> case ((Cc =:= "cs") orelse (Cc =:= "hs")) of
                true -> Cf;
                false -> case ((Cc =:= "cc") orelse (Cc =:= "lo")) of
                    true -> (not al_truthy(Cf));
                    false -> case (Cc =:= "mi") of
                        true -> N;
                        false -> case (Cc =:= "pl") of
                            true -> (not al_truthy(N));
                            false -> case (Cc =:= "vs") of
                                true -> V;
                                false -> case (Cc =:= "vc") of
                                    true -> (not al_truthy(V));
                                    false -> case (Cc =:= "hi") of
                                        true -> case al_truthy(Cf) of true -> (not al_truthy(Z)); false -> nil end;
                                        false -> case (Cc =:= "ls") of
                                            true -> case (not al_truthy(Cf)) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Z end;
                                            false -> case (Cc =:= "ge") of
                                                true -> (N =:= V);
                                                false -> case (Cc =:= "lt") of
                                                    true -> (not (N =:= V));
                                                    false -> case (Cc =:= "gt") of
                                                        true -> ((not al_truthy(Z)) andalso (N =:= V));
                                                        false -> case (Cc =:= "le") of
                                                            true -> case Z of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> (not (N =:= V)) end;
                                                            false -> case ((Cc =:= "al") orelse (Cc =:= "nv")) of
                                                                true -> true;
                                                                false -> unk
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
    end,
    case (R =:= unk) of
        true -> -1;
        false -> case al_truthy(R) of
            true -> 1;
            false -> 0
        end
    end.

%% csel/csinc/csinv/csneg and cset: constant-time selects whose result joins both arms and the flags taint.
% -spec xca_step_csel(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_csel(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    D = al_nth(1, Ins),
    CsetP = (Op =:= cset),
    Cc = case al_truthy(CsetP) of
        true -> al_nth(2, Ins);
        false -> al_nth(4, Ins)
    end,
    Ok = case al_truthy(xca_reg_ok_p(D)) of
        true ->
            case is_list(Cc) of
                true ->
                    case al_truthy(CsetP) of
                        true -> (xav_list_len(Ins) =:= 3);
                        false ->
                            case (xav_list_len(Ins) =:= 5) of
                                true ->
                                    case al_truthy(xca_reg_ok_p(al_nth(2, Ins))) of
                                        true ->
                                            xca_reg_ok_p(al_nth(3, Ins));
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case (not al_truthy(Ok)) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 select operand in " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
        false ->
            Fl = xcb_flags(St),
            Fs = al_at(Fl, 0),
            Dec = xca_decide(Cc, al_at(Fl, 1)),
            A = case al_truthy(CsetP) of
                true -> xct_const(1);
                false -> xca_rz(St, al_nth(2, Ins))
            end,
            M = case al_truthy(CsetP) of
                true -> xct_const(0);
                false -> xca_rz(St, al_nth(3, Ins))
            end,
            B = case (Op =:= csinc) of
                true -> xct_addsub(M, xct_const(1), nil);
                false -> case (Op =:= csinv) of
                    true -> xct_not(M);
                    false -> case (Op =:= csneg) of
                        true -> xct_addsub(xct_const(0), M, true);
                        false -> M
                    end
                end
            end,
            R = case (Dec =:= 1) of
                true -> A;
                false -> case (Dec =:= 0) of
                    true -> B;
                    false -> case al_truthy(CsetP) of
                        true -> xct_mk(Fs, 65534, 0, true, true, nil, nil);
                        false -> J = xct_join(A, B),
                        xct_with_s(J, case xct_s(J) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Fs end)
                    end
                end
            end,
            {values, C, xca_wz(St, D, R, xcb_fresh(Idx)), 0, nil}
    end.

%% Access shape of a single-register load/store mnemonic: (list width signed-p vector-p) or nil.
% -spec xca_mem_shape(any()) -> any().
xca_mem_shape(Op) ->
    S = al_str(Op),
    case (al_truthy(xav_str_ends_with_p(S, "sw-x")) orelse al_truthy(xav_str_ends_with_p(S, "sw-rx"))) of
        true -> [4, true, nil];
        false -> case (al_truthy(xav_str_ends_with_p(S, "sh-x")) orelse al_truthy(xav_str_ends_with_p(S, "sh-rx"))) of
            true -> [2, true, nil];
            false -> case (al_truthy(xav_str_ends_with_p(S, "sb-x")) orelse al_truthy(xav_str_ends_with_p(S, "sb-rx"))) of
                true -> [1, true, nil];
                false -> case (al_truthy(xav_str_ends_with_p(S, "-x")) orelse al_truthy(xav_str_ends_with_p(S, "-rx"))) of
                    true -> [8, nil, nil];
                    false -> case (al_truthy(xav_str_ends_with_p(S, "-w")) orelse al_truthy(xav_str_ends_with_p(S, "-rw"))) of
                        true -> [4, nil, nil];
                        false -> case (al_truthy(xav_str_ends_with_p(S, "-h")) orelse al_truthy(xav_str_ends_with_p(S, "-rh"))) of
                            true -> [2, nil, nil];
                            false -> case (al_truthy(xav_str_ends_with_p(S, "-b")) orelse al_truthy(xav_str_ends_with_p(S, "-rb"))) of
                                true -> [1, nil, nil];
                                false -> case (al_truthy(xav_str_ends_with_p(S, "-d")) orelse al_truthy(xav_str_ends_with_p(S, "-rd"))) of
                                    true -> [8, nil, true];
                                    false -> case (al_truthy(xav_str_ends_with_p(S, "-s")) orelse al_truthy(xav_str_ends_with_p(S, "-rs"))) of
                                        true -> [4, nil, true];
                                        false -> case (al_truthy(xav_str_ends_with_p(S, "-q")) orelse al_truthy(xav_str_ends_with_p(S, "-rq"))) of
                                            true -> [16, nil, true];
                                            false -> nil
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

%% Register key of transfer register rt for a GPR (31 = xzr) or vector access.
% -spec xca_rt_key(integer(), boolean()) -> integer().
xca_rt_key(Rt, VecP) ->
    case al_truthy(VecP) of
        true -> xca_v(Rt);
        false -> Rt
    end.

%% Value stored from transfer register rt.
% -spec xca_st_val(any(), integer(), boolean()) -> any().
xca_st_val(St, Rt, VecP) ->
    case al_truthy(VecP) of
        true -> xcb_reg(St, xca_v(Rt));
        false -> xca_rz(St, Rt)
    end.

%% Load w bytes into key dst from [b + ix*sc + disp] (ix -1 = none) as dynamic value number vn, routing x28-relative
%% accesses to the TCB map.
% -spec xca_ld(xai_cfg_map(), any(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), boolean(), string()) -> any().
xca_ld(C, St, Idx, Dst, B, Ix, Sc, Disp, W, SignedP, Vn) ->
    Tco = case (Ix < 0) of
        true -> xca_tc_off(xcb_reg(St, B), Disp);
        false -> nil
    end,
    case (not (Tco =:= nil orelse Tco =:= [])) of
        true -> {values, C1, V} = xcb_tc_load_w(C, St, Tco, W, SignedP, xcb_where(C, Idx)),
        {values, xcb_addr_check(C1, St, B, Ix, Idx), case (Dst =:= 31) of
    true -> St;
    false -> xcb_set_vn(St, Dst, V, Vn)
end, 0, nil};
        false -> {values, C2, Av} = xcb_load_sc(C, St, B, Ix, Sc, Disp, W, SignedP, Idx),
        {values, C2, case (Dst =:= 31) of
    true -> St;
    false -> case (Dst < 31) of
        true -> xcb_bind_stack_ld_vn(C2, St, Dst, B, Ix, Disp, W, Av, Vn);
        false -> xcb_set_vn(St, Dst, Av, Vn)
    end
end, 0, nil}
    end.

%% An exact TCB slot value joined with the taint the "tcb" region record collected from stores through TCB pointers
%% (read raw here: xct-rg-get reads the region as fully secret) and with sticky "unkst" for unattributed secret
%% stores, so the "gs" map and region store never disagree or launder an unattributed secret store through TCB.
% -spec xca_tc_region_join(xai_cfg_map(), any()) -> any().
xca_tc_region_join(C, V) ->
    R = maps:get("tcb", maps:get("store", C, nil), nil),
    case (al_truthy(maps:get("unkst", C, nil)) orelse
        ((not (R =:= nil orelse R =:= [])) andalso
            (not al_null(case al_at(R, 0) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_at(R, 1) end)))) of
        true -> xct_join(V, xct_mk(true, 0, 0, nil, nil, nil, nil));
        false -> V
    end.

%% True when base value b may point into the thread control block.
% -spec xca_tc_p(any()) -> boolean().
xca_tc_p(B) ->
    Rs = xct_rs(B),
    ((not (Rs =:= nil orelse Rs =:= [])) andalso maps:is_key("tcb", Rs)).

%% Store w bytes of v to [b + ix*sc + disp]. Any store through a pointer that may reach the thread control block
%% (exact, indexed via either base or index reg, computed or joined) passes the TCB sink check (xcb-tc-store-check: a
%% secret value is a sink unless it is an exact 8-byte write of a tagged fixnum or of a public pointer into a GC-scanned
%% value slot, whose region taint the slot carries back to its reader as a GC frame slot would; a stack address only
%% as the multi-value marker; never over the self-pointer word); exact offsets update "gs" and the path-tracked slots,
%% and any other offset may land anywhere, so xcb-store treats it as an unattributed store.
% -spec xca_st(xai_cfg_map(), any(), integer(), integer(), integer(), integer(), integer(), integer(), any()) -> any().
xca_st(C, St, Idx, B, Ix, Sc, Disp, W, V) ->
    Base = xcb_reg(St, B),
    Tco = case (Ix < 0) of
        true -> xca_tc_off(Base, Disp);
        false -> nil
    end,
    TcP = case xca_tc_p(Base) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Ix >= 0) of true -> xca_tc_p(xcb_reg(St, Ix)); false -> nil end
    end,
    C1 = case al_truthy(TcP) of
        true -> xcb_tc_store_check(C, Tco, W, V, xcb_where(C, Idx));
        false -> C
    end,
    case (not (Tco =:= nil orelse Tco =:= [])) of
        true -> C2 = xcb_addr_check(C1, St, B, Ix, Idx),
        {values, xcb_tc_gs_store(C2, Tco, W, V), xcb_tc_store_path(St, Tco, W, V), 0, nil};
        false -> {values, C2_1, St2} = xcb_store_sc(C1, St, B, Ix, Sc, Disp, W, V, Idx),
        {values, C2_1, case al_truthy(TcP) of
    true -> xcb_drop_tc(St2);
    false -> St2
end, 0, nil}
    end.

%% True when single-register AArch64 memory mnemonic string s is a register-offset form (ldr-r* / str-r*).
% -spec xca_reg_mem_p(string()) -> boolean().
xca_reg_mem_p(S) ->
    case xav_str_ends_with_p(S, "-rx") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xav_str_ends_with_p(S, "-rw") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xav_str_ends_with_p(S, "-rh") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xav_str_ends_with_p(S, "-rb") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xav_str_ends_with_p(S, "-rd") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xav_str_ends_with_p(S, "-rs") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xav_str_ends_with_p(S, "-rq")
                                            end
                                    end
                            end
                    end
            end
    end.

%% Validate AArch64 single-register memory operands (registers 0..31 and encodable offset/shift); nil or diagnostic suffix.
% -spec xca_mem_op_err(string(), integer(), list()) -> string() | nil.
xca_mem_op_err(S, W, Ins) ->
    Al = xav_list_len(Ins),
    Rt = al_nth(1, Ins),
    B = al_nth(2, Ins),
    RegP = xca_reg_mem_p(S),
    Acq = case xav_str_starts_with_p(S, "ldar") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_str_starts_with_p(S, "stlr")
    end,
    Unsc = case xav_str_starts_with_p(S, "ldur") of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            xav_str_starts_with_p(S, "stur")
    end,
    case ((not al_truthy(xca_reg_ok_p(Rt))) orelse (not al_truthy(xca_reg_ok_p(B)))) of
        true -> "invalid AArch64 register in memory operand (fail closed)";
        false -> case al_truthy(Acq) of
            true -> case (Al =:= 3) of
                true -> nil;
                false -> "malformed AArch64 acquire/release memory operand (fail closed)"
            end;
            false -> case al_truthy(RegP) of
                true -> case ((Al =:= 5) andalso
                    al_truthy(xca_reg_ok_p(al_nth(3, Ins))) andalso
                    al_truthy(xca_imm_ok_p(al_nth(4, Ins), 0, 1))) of
                    true -> nil;
                    false -> "invalid AArch64 register-offset memory operand (fail closed)"
                end;
                false -> case al_truthy(Unsc) of
                    true -> case ((Al =:= 4) andalso al_truthy(xca_imm_ok_p(al_nth(3, Ins), -256, 255))) of
                        true -> nil;
                        false -> "unscaled memory offset out of AArch64 -256..255 simm9 range (fail closed)"
                    end;
                    false -> case (not ((Al =:= 4) andalso
                        al_truthy(xca_imm_ok_p(al_nth(3, Ins), 0, al_wrap((4095 * W)))) andalso
                        (al_mod(al_nth(3, Ins), W) =:= 0))) of
                        true -> "scaled memory offset out of AArch64 range or unaligned (fail closed)";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Single-register loads and stores: unscaled (ldur/stur), scaled (ldr/str byte offset), register offset
%% (ldr-r*/str-r*, index 31 = xzr, shift 1 scales index by access width w) and acquire/release (ldar/stlr at [rn]).
% -spec xca_step_mem(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_mem(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    S = al_str(Op),
    Sh = xca_mem_shape(Op),
    W = al_nth(0, Sh),
    Merr = xca_mem_op_err(S, W, Ins),
    case (not (Merr =:= nil orelse Merr =:= [])) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": " ++ Merr)), xcb_drop_sv(St), 3, nil};
        false ->
            VecP = al_nth(2, Sh),
            Rt = al_nth(1, Ins),
            B = al_nth(2, Ins),
            RegP = xca_reg_mem_p(S),
            Acq = case xav_str_starts_with_p(S, "ldar") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_str_starts_with_p(S, "stlr")
            end,
            Ix = case (al_truthy(RegP) andalso (not (al_nth(3, Ins) =:= 31))) of
                true -> al_nth(3, Ins);
                false -> -1
            end,
            Sc = case (al_truthy(RegP) andalso (Ix >= 0) andalso (al_nth(4, Ins) =:= 1)) of
                true -> W;
                false -> 1
            end,
            Disp = case al_truthy(RegP) of
                true -> 0;
                false -> case al_truthy(Acq) of
                    true -> 0;
                    false -> al_nth(3, Ins)
                end
            end,
            LoadP = xav_str_starts_with_p(S, "ld"),
            case al_truthy(LoadP) of
                true ->
                    Jtlbl = case ((Op =:= 'ldr-rx') andalso (Sc =:= 8) andalso (Ix >= 0) andalso (not (Rt =:= 31))) of
                        true -> xcb_jtbl_load_lbl(C, St, B, Ix);
                        false -> nil
                    end,
                    {values, C2, St2, Ctl, Tgt} = xca_ld(C, St, Idx, xca_rt_key(Rt, VecP), B, Ix, Sc, Disp, W, al_nth(1, Sh), xcb_fresh(Idx)),
                    {values, C2, case (Jtlbl =:= nil orelse Jtlbl =:= []) of
    true -> St2;
    false -> xcb_mark_jtt(St2, Rt, Jtlbl)
end, Ctl, Tgt};
                false -> xca_st(C, St, Idx, B, Ix, Sc, Disp, W, xca_st_val(St, Rt, VecP))
            end
    end.

%% Register pairs: ldp/stp with signed imm7 (-64..63) scaled by register size, stp-pre / ldp-post with writeback.
% -spec xca_step_pair(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_pair(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    S = al_str(Op),
    W = case al_truthy(xav_str_starts_with_p(S, "ldp-q")) of
        true -> 16;
        false -> case al_truthy(xav_str_starts_with_p(S, "stp-q")) of
            true -> 16;
            false -> 8
        end
    end,
    VecP = case xav_str_ends_with_p(S, "-d-off") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_str_ends_with_p(S, "-q-off")
    end,
    R1 = al_nth(1, Ins),
    R2 = al_nth(2, Ins),
    B = al_nth(3, Ins),
    Imm7 = al_nth(4, Ins),
    LdpP = xav_str_starts_with_p(S, "ldp"),
    case (not ((xav_list_len(Ins) =:= 5) andalso
        al_truthy(xca_reg_ok_p(R1)) andalso
        al_truthy(xca_reg_ok_p(R2)) andalso
        al_truthy(xca_reg_ok_p(B)) andalso
        al_truthy(xca_imm_ok_p(Imm7, -64, 63)))) of
        true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid register or imm7 out of AArch64 -64..63 range in " ++ S ++ " (fail closed)")
), xcb_drop_sv(St), 3, nil};
        false -> case (al_truthy(LdpP) andalso (R1 =:= R2)) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": AArch64 ldp destination registers must differ (fail closed)")), St, 3, nil};
            false -> case ((Op =:= 'ldp-post') andalso (not (B =:= 31)) andalso ((R1 =:= B) orelse (R2 =:= B))) of
                true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": AArch64 ldp-post writeback base cannot alias destination (fail closed)")
), St, 3, nil};
                false -> Off = al_wrap((Imm7 * W)),
                case (Op =:= 'stp-pre') of
                    true -> Bv = xcb_reg(St, B),
                    Nbv = xcb_so_imm(xct_addsub(Bv, xct_const(Off), nil), Bv, Off),
                    case ((not al_null(xct_so(Bv))) andalso al_null(xct_so(Nbv))) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": stp-pre stack offset overflow (fail closed)")), xcb_drop_sv(St), 3, nil};
                        false ->
                            St1 = xcb_set(St, B, Nbv),
                            {values, C1, St2, K1, T1} = xca_st(C, St1, Idx, B, -1, 1, 0, 8, xca_rz(St, R1)),
                            xca_st(C1, St2, Idx, B, -1, 1, 8, 8, xca_rz(St, R2))
                    end;
                    false -> case (Op =:= 'ldp-post') of
                        true -> {values, C1_1, St1_1} = xca_ld_pair(C, St, Idx, R1, R2, B, 0, 8),
                        Bv_1 = xcb_reg(St1_1, B),
                        Nbv_1 = xcb_so_imm(xct_addsub(Bv_1, xct_const(Off), nil), Bv_1, Off),
                        case ((not al_null(xct_so(Bv_1))) andalso al_null(xct_so(Nbv_1))) of
                            true -> {values, xct_viol(C1_1, (xcb_where(C, Idx) ++ ": ldp-post stack offset overflow (fail closed)")), xcb_drop_sv(St1_1), 3, nil};
                            false -> {values, C1_1, xcb_set(St1_1, B, Nbv_1), 0, nil}
                        end;
                        false -> case al_truthy(xav_str_starts_with_p(S, "stp")) of
                            true -> {values, C1_2, St1_2, K1_1, T1_1} = xca_st(C, St, Idx, B, -1, 1, Off, W, xca_st_val(St, R1, VecP)),
                            xca_st(C1_2, St1_2, Idx, B, -1, 1, al_wrap((Off + W)), W, xca_st_val(St, R2, VecP));
                            false -> {values, C1_3, St1_3} = xca_ld_pair(C, St, Idx, xca_rt_key(R1, VecP), xca_rt_key(R2, VecP), B, Off, W),
                            {values, C1_3, St1_3, 0, nil}
                        end
                    end
                end
            end
        end
    end.

%% Load a register pair from [b + off] and [b + off + w], both addressed through the base value before the pair
%% writes it, with distinct value numbers for the two loaded words: (values c st).
% -spec xca_ld_pair(xai_cfg_map(), any(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xca_ld_pair(C, St, Idx, K1, K2, B, Off, W) ->
    {values, C1, St1, X1, Y1} = xca_ld(C, St, Idx, K1, B, -1, 1, Off, W, nil, xcb_fresh(Idx)),
    {values, C2, St2, X2, Y2} = xca_ld(C1, St, Idx, K2, B, -1, 1, al_wrap((Off + W)), W, nil, (xcb_fresh(Idx) ++ "p")),
    {values, C2, case (K1 =:= 31) of
    true -> St2;
    false -> xcb_set_vn(St2, K1, xcb_reg(St1, K1), xcb_vn(St1, K1))
end}.

%% PC-relative address materialization and literal-pool style global loads/stores.
% -spec xca_step_adr(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_adr(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    Al = xav_list_len(Ins),
    R1 = al_nth(1, Ins),
    Lbl = al_nth(2, Ins),
    Ok = case ((Op =:= 'adr-lbl') orelse (Op =:= 'adr-ldr-x')) of
        true -> case (Al =:= 3) of
            true ->
                case al_truthy(xca_reg_ok_p(R1)) of
                    true ->
                        (not (Lbl =:= nil orelse Lbl =:= []));
                    false -> nil
                end;
            false -> nil
        end;
        false -> case (Op =:= 'adr-lbl-add') of
            true -> case (Al =:= 4) of
                true ->
                    case al_truthy(xca_reg_ok_p(R1)) of
                        true ->
                            case (not (Lbl =:= nil orelse Lbl =:= [])) of
                                true ->
                                    xca_imm_ok_p(al_nth(3, Ins), 0, 7);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (Al =:= 4) of
                true ->
                    case al_truthy(xca_reg_ok_p(R1)) of
                        true ->
                            case al_truthy(xca_reg_ok_p(al_nth(2, Ins))) of
                                true ->
                                    (not al_null(al_nth(3, Ins)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end,
    case (not al_truthy(Ok)) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 operand in " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
        false ->
            CodeP = case xav_a64_local_lbl_p(Lbl) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not is_list(Lbl))
            end,
            P = case al_truthy(CodeP) of
                true -> xct_pub();
                false -> xct_ptr_av(("g:" ++ al_str(Lbl)), "obj")
            end,
            case (Op =:= 'adr-lbl') of
                true -> St1 = xca_wz(St, R1, P, xcb_fresh(Idx)),
                {values, C, case ((not (R1 =:= 31)) andalso al_truthy(xcb_fn_has_jtbl_p(C, Lbl))) of
    true -> xcb_mark_jtb(St1, R1, Lbl);
    false -> St1
end, 0, nil};
                false -> case (Op =:= 'adr-lbl-add') of
                    true -> {values, C, xca_wz(St, R1, xct_addsub(P, xct_const(al_nth(3, Ins)), nil), xcb_fresh(Idx)), 0, nil};
                    false -> case (Op =:= 'adr-ldr-x') of
                        true -> {values, C, xca_wz(St, R1, xct_cell_load_av(C, Lbl), xcb_fresh(Idx)), 0, nil};
                        false -> Lbl3 = al_nth(3, Ins),
                        {values, xct_rg_write_loop(C, [("g:" ++ al_str(Lbl3))], nil, xct_store_taint(C, xca_rz(St, R1)), nil), xca_wz(St, al_nth(2, Ins), xct_ptr_av(("g:" ++ al_str(Lbl3)), "obj"), nil), 0, nil}
                    end
                end
            end
    end.

%% Floating-point scalar/vector mnemonics (variable latency on subnormals and division: a sink on secrets).
% -spec xca_float_op_p(any()) -> boolean().
xca_float_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmadd-d'; AlCase_1 =:= 'fmsub-d'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'scvtf-dx'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'fadd-s'; AlCase_1 =:= 'fsub-s'; AlCase_1 =:= 'fmul-s'; AlCase_1 =:= 'fdiv-s'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmadd-s'; AlCase_1 =:= 'fmsub-s'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fmls'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-fcvtl-h'; AlCase_1 =:= 'v-fcvtl2-h'; AlCase_1 =:= 'v-fcvtn-h'; AlCase_1 =:= 'v-fcvtn2-h'; AlCase_1 =:= 'v-faddp-d' -> true;
        _ -> nil
    end.

%% True when arr is an encodable AArch64 NEON arrangement for opcode op.
% -spec xca_v_arr_p(any(), any()) -> boolean().
xca_v_arr_p(Op, Arr) ->
    case Op of
        'v-fmls' -> ((Arr =:= s4) orelse (Arr =:= d2));
        AlCase_1 when AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt' -> ((Arr =:= s2) orelse (Arr =:= s4) orelse (Arr =:= d2));
        AlCase_2 when AlCase_2 =:= 'v-mul'; AlCase_2 =:= 'v-mla'; AlCase_2 =:= 'v-smin'; AlCase_2 =:= 'v-smax' -> ((Arr =:= b8) orelse
            (Arr =:= b16) orelse
            (Arr =:= h4) orelse
            (Arr =:= h8) orelse
            (Arr =:= s2) orelse
            (Arr =:= s4));
        AlCase_3 when AlCase_3 =:= 'v-addv'; AlCase_3 =:= 'v-sminv'; AlCase_3 =:= 'v-smaxv' -> ((Arr =:= b8) orelse (Arr =:= b16) orelse (Arr =:= h4) orelse (Arr =:= h8) orelse (Arr =:= s4));
        AlCase_4 when AlCase_4 =:= 'v-orr'; AlCase_4 =:= 'v-and'; AlCase_4 =:= 'v-eor'; AlCase_4 =:= 'v-bsl' -> ((Arr =:= b8) orelse (Arr =:= b16));
        _ -> ((Arr =:= b8) orelse
            (Arr =:= b16) orelse
            (Arr =:= h4) orelse
            (Arr =:= h8) orelse
            (Arr =:= s2) orelse
            (Arr =:= s4) orelse
            (Arr =:= d2))
    end.

%% Element bit-width of a NEON arrangement symbol, or 0 if invalid.
% -spec xca_v_ebits(any()) -> integer().
xca_v_ebits(Arr) ->
    case Arr of
        AlCase_1 when AlCase_1 =:= b8; AlCase_1 =:= b16 -> 8;
        AlCase_2 when AlCase_2 =:= h4; AlCase_2 =:= h8 -> 16;
        AlCase_3 when AlCase_3 =:= s2; AlCase_3 =:= s4 -> 32;
        d2 -> 64;
        _ -> 0
    end.

%% True when idx is a valid lane index for an ebits-bit element in a 128-bit NEON register.
% -spec xca_v_lane_p(integer(), any()) -> boolean().
xca_v_lane_p(Ebits, Idx) ->
    xca_imm_ok_p(
        Idx,
        0,
        case Ebits of
            8 -> 15;
            16 -> 7;
            32 -> 3;
            64 -> 1;
            _ -> -1
        end
    ).

%% Validate exact arity, 0..31 vector/GPR register indices, arrangements, and shift/lane bounds for every FP/SIMD op.
% -spec xca_simd_op_err(any(), list()) -> string() | nil.
xca_simd_op_err(Op, Ins) ->
    Al = xav_list_len(Ins),
    A1 = al_nth(1, Ins),
    A2 = al_nth(2, Ins),
    A3 = al_nth(3, Ins),
    A4 = al_nth(4, Ins),
    Ok = case Op of
        'v-movi0' -> case (Al =:= 2) of true -> xca_reg_ok_p(A1); false -> nil end;
        AlCase_1 when AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fmov-dx'; AlCase_1 =:= 'fmov-sx'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'scvtf-dx'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-fcvtl-h'; AlCase_1 =:= 'v-fcvtl2-h'; AlCase_1 =:= 'v-fcvtn-h'; AlCase_1 =:= 'v-fcvtn2-h'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-faddp-d'; AlCase_1 =:= 'v-rev32'; AlCase_1 =:= 'v-sha1h'; AlCase_1 =:= 'v-sha1su1'; AlCase_1 =:= 'v-sha256su0'; AlCase_1 =:= 'v-saddlp-s4' -> case (Al =:= 3) of
            true ->
                case al_truthy(xca_reg_ok_p(A1)) of true -> xca_reg_ok_p(A2); false -> nil end;
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= 'fadd-d'; AlCase_2 =:= 'fsub-d'; AlCase_2 =:= 'fmul-d'; AlCase_2 =:= 'fdiv-d'; AlCase_2 =:= 'fadd-s'; AlCase_2 =:= 'fsub-s'; AlCase_2 =:= 'fmul-s'; AlCase_2 =:= 'fdiv-s'; AlCase_2 =:= 'v-sha1c'; AlCase_2 =:= 'v-sha1p'; AlCase_2 =:= 'v-sha1m'; AlCase_2 =:= 'v-sha1su0'; AlCase_2 =:= 'v-sha256h'; AlCase_2 =:= 'v-sha256h2'; AlCase_2 =:= 'v-sha256su1'; AlCase_2 =:= 'v-sdot-s4'; AlCase_2 =:= 'v-smull-h8'; AlCase_2 =:= 'v-smull2-h8'; AlCase_2 =:= 'v-smull-s4'; AlCase_2 =:= 'v-smull2-s4'; AlCase_2 =:= 'v-addp-s4'; AlCase_2 =:= 'v-zip1-d' -> case (Al =:= 4) of
            true ->
                case al_truthy(xca_reg_ok_p(A1)) of
                    true ->
                        case al_truthy(xca_reg_ok_p(A2)) of true -> xca_reg_ok_p(A3); false -> nil end;
                    false -> nil
                end;
            false -> nil
        end;
        AlCase_3 when AlCase_3 =:= 'fmadd-d'; AlCase_3 =:= 'fmsub-d'; AlCase_3 =:= 'fmadd-s'; AlCase_3 =:= 'fmsub-s' -> case (Al =:= 5) of
            true ->
                case al_truthy(xca_reg_ok_p(A1)) of
                    true ->
                        case al_truthy(xca_reg_ok_p(A2)) of
                            true ->
                                case al_truthy(xca_reg_ok_p(A3)) of true -> xca_reg_ok_p(A4); false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        'v-eor' -> case case (Al =:= 4) of
            true ->
                case al_truthy(xca_reg_ok_p(A1)) of
                    true ->
                        case al_truthy(xca_reg_ok_p(A2)) of true -> xca_reg_ok_p(A3); false -> nil end;
                    false -> nil
                end;
            false -> nil
        end of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (Al =:= 5) of
                    true ->
                        case al_truthy(xca_v_arr_p(Op, A1)) of
                            true ->
                                case al_truthy(xca_reg_ok_p(A2)) of
                                    true ->
                                        case al_truthy(xca_reg_ok_p(A3)) of true -> xca_reg_ok_p(A4); false -> nil end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
        end;
        AlCase_4 when AlCase_4 =:= 'v-add'; AlCase_4 =:= 'v-sub'; AlCase_4 =:= 'v-mul'; AlCase_4 =:= 'v-mla'; AlCase_4 =:= 'v-smin'; AlCase_4 =:= 'v-smax'; AlCase_4 =:= 'v-cmeq'; AlCase_4 =:= 'v-cmgt'; AlCase_4 =:= 'v-orr'; AlCase_4 =:= 'v-and'; AlCase_4 =:= 'v-bsl'; AlCase_4 =:= 'v-fadd'; AlCase_4 =:= 'v-fsub'; AlCase_4 =:= 'v-fmul'; AlCase_4 =:= 'v-fdiv'; AlCase_4 =:= 'v-fmla'; AlCase_4 =:= 'v-fmls'; AlCase_4 =:= 'v-fcmeq'; AlCase_4 =:= 'v-fcmgt' -> case (Al =:= 5) of
            true ->
                case al_truthy(xca_v_arr_p(Op, A1)) of
                    true ->
                        case al_truthy(xca_reg_ok_p(A2)) of
                            true ->
                                case al_truthy(xca_reg_ok_p(A3)) of true -> xca_reg_ok_p(A4); false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        AlCase_5 when AlCase_5 =:= 'v-addv'; AlCase_5 =:= 'v-sminv'; AlCase_5 =:= 'v-smaxv'; AlCase_5 =:= 'v-dup-gpr'; AlCase_5 =:= 'v-fsqrt' -> case (Al =:= 4) of
            true ->
                case al_truthy(xca_v_arr_p(Op, A1)) of
                    true ->
                        case al_truthy(xca_reg_ok_p(A2)) of true -> xca_reg_ok_p(A3); false -> nil end;
                    false -> nil
                end;
            false -> nil
        end;
        AlCase_6 when AlCase_6 =:= 'v-ushr'; AlCase_6 =:= 'v-usra' -> case (Al =:= 5) of
            true ->
                case al_truthy(xca_v_arr_p(Op, A1)) of
                    true ->
                        case al_truthy(xca_reg_ok_p(A2)) of
                            true ->
                                case al_truthy(xca_reg_ok_p(A3)) of
                                    true ->
                                        xca_imm_ok_p(A4, 1, xca_v_ebits(A1));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        'v-dup-elt' -> case (Al =:= 5) of
            true ->
                case al_truthy(xca_v_arr_p(Op, A1)) of
                    true ->
                        case al_truthy(xca_reg_ok_p(A2)) of
                            true ->
                                case al_truthy(xca_reg_ok_p(A3)) of true -> xca_v_lane_p(xca_v_ebits(A1), A4); false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        AlCase_7 when AlCase_7 =:= 'v-dup-s'; AlCase_7 =:= 'v-dup-d'; AlCase_7 =:= 'v-umov-b'; AlCase_7 =:= 'v-umov-h'; AlCase_7 =:= 'v-umov-s'; AlCase_7 =:= 'v-umov-d'; AlCase_7 =:= 'v-smov-b'; AlCase_7 =:= 'v-smov-h'; AlCase_7 =:= 'v-smov-s' -> Eb = case Op of
            AlCase_8 when AlCase_8 =:= 'v-umov-b'; AlCase_8 =:= 'v-smov-b' -> 8;
            AlCase_9 when AlCase_9 =:= 'v-umov-h'; AlCase_9 =:= 'v-smov-h' -> 16;
            AlCase_10 when AlCase_10 =:= 'v-dup-s'; AlCase_10 =:= 'v-umov-s'; AlCase_10 =:= 'v-smov-s' -> 32;
            _ -> 64
        end,
        case (Al =:= 4) of
            true ->
                case al_truthy(xca_reg_ok_p(A1)) of
                    true ->
                        case al_truthy(xca_reg_ok_p(A2)) of true -> xca_v_lane_p(Eb, A3); false -> nil end;
                    false -> nil
                end;
            false -> nil
        end;
        _ -> nil
    end,
    case al_truthy(Ok) of
        true -> nil;
        false -> ("invalid AArch64 FP/SIMD operand in " ++ al_str(Op) ++ " (fail closed)")
    end.

%% Source register keys read by an FP/SIMD instruction (destination included when it accumulates or `v-fcvtn2-h`
%% inserts into it). v-eor has 5-operand (arr vd vn vm) and 4-operand 16B forms; either reads exactly vn and vm.
% -spec xca_simd_srcs(list()) -> list().
xca_simd_srcs(Ins) ->
    Op = al_car(Ins),
    case Op of
        'v-eor' -> case (xav_list_len(Ins) =:= 4) of
            true -> [xca_v(al_nth(2, Ins)), xca_v(al_nth(3, Ins))];
            false -> [xca_v(al_nth(3, Ins)), xca_v(al_nth(4, Ins))]
        end;
        AlCase_1 when AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt' -> [xca_v(al_nth(3, Ins)), xca_v(al_nth(4, Ins))];
        AlCase_2 when AlCase_2 =:= 'v-mla'; AlCase_2 =:= 'v-fmla'; AlCase_2 =:= 'v-fmls'; AlCase_2 =:= 'v-bsl' -> [xca_v(al_nth(2, Ins)), xca_v(al_nth(3, Ins)), xca_v(al_nth(4, Ins))];
        AlCase_3 when AlCase_3 =:= 'v-ushr'; AlCase_3 =:= 'v-addv'; AlCase_3 =:= 'v-sminv'; AlCase_3 =:= 'v-smaxv'; AlCase_3 =:= 'v-dup-elt'; AlCase_3 =:= 'v-fsqrt' -> [xca_v(al_nth(3, Ins))];
        'v-usra' -> [xca_v(al_nth(2, Ins)), xca_v(al_nth(3, Ins))];
        'v-dup-gpr' -> [al_nth(3, Ins)];
        AlCase_4 when AlCase_4 =:= 'v-sha1c'; AlCase_4 =:= 'v-sha1p'; AlCase_4 =:= 'v-sha1m'; AlCase_4 =:= 'v-sha1su0'; AlCase_4 =:= 'v-sha256h'; AlCase_4 =:= 'v-sha256h2'; AlCase_4 =:= 'v-sha256su1'; AlCase_4 =:= 'v-sdot-s4' -> [xca_v(al_nth(1, Ins)), xca_v(al_nth(2, Ins)), xca_v(al_nth(3, Ins))];
        AlCase_5 when AlCase_5 =:= 'v-sha1su1'; AlCase_5 =:= 'v-sha256su0'; AlCase_5 =:= 'v-fcvtn2-h' -> [xca_v(al_nth(1, Ins)), xca_v(al_nth(2, Ins))];
        AlCase_6 when AlCase_6 =:= 'fadd-d'; AlCase_6 =:= 'fsub-d'; AlCase_6 =:= 'fmul-d'; AlCase_6 =:= 'fdiv-d'; AlCase_6 =:= 'fadd-s'; AlCase_6 =:= 'fsub-s'; AlCase_6 =:= 'fmul-s'; AlCase_6 =:= 'fdiv-s'; AlCase_6 =:= 'v-smull-h8'; AlCase_6 =:= 'v-smull2-h8'; AlCase_6 =:= 'v-smull-s4'; AlCase_6 =:= 'v-smull2-s4'; AlCase_6 =:= 'v-addp-s4'; AlCase_6 =:= 'v-zip1-d' -> [xca_v(al_nth(2, Ins)), xca_v(al_nth(3, Ins))];
        AlCase_7 when AlCase_7 =:= 'fmadd-d'; AlCase_7 =:= 'fmsub-d'; AlCase_7 =:= 'fmadd-s'; AlCase_7 =:= 'fmsub-s' -> [xca_v(al_nth(2, Ins)), xca_v(al_nth(3, Ins)), xca_v(al_nth(4, Ins))];
        AlCase_8 when AlCase_8 =:= 'fcmp-d'; AlCase_8 =:= 'fcmp-s' -> [xca_v(al_nth(1, Ins)), xca_v(al_nth(2, Ins))];
        AlCase_9 when AlCase_9 =:= 'fmov-dx'; AlCase_9 =:= 'fmov-sx'; AlCase_9 =:= 'scvtf-dx' -> [al_nth(2, Ins)];
        'v-movi0' -> nil;
        _ -> [xca_v(al_nth(2, Ins))]
    end.

%% Destination key of an FP/SIMD instruction (GPR for fmov-xd/fmov-xs/fcvtzs-xd/umov/smov), or -1 for fcmp.
% -spec xca_simd_dst(list()) -> integer().
xca_simd_dst(Ins) ->
    Op = al_car(Ins),
    case Op of
        'v-eor' -> xca_v(
            al_nth(case (xav_list_len(Ins) =:= 4) of
                true -> 1;
                false -> 2
            end, Ins)
        );
        AlCase_1 when AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s' -> -1;
        AlCase_2 when AlCase_2 =:= 'fmov-xd'; AlCase_2 =:= 'fmov-xs'; AlCase_2 =:= 'fcvtzs-xd'; AlCase_2 =:= 'v-umov-b'; AlCase_2 =:= 'v-umov-h'; AlCase_2 =:= 'v-umov-s'; AlCase_2 =:= 'v-umov-d'; AlCase_2 =:= 'v-smov-b'; AlCase_2 =:= 'v-smov-h'; AlCase_2 =:= 'v-smov-s' -> al_nth(1, Ins);
        AlCase_3 when AlCase_3 =:= 'v-add'; AlCase_3 =:= 'v-sub'; AlCase_3 =:= 'v-mul'; AlCase_3 =:= 'v-mla'; AlCase_3 =:= 'v-smin'; AlCase_3 =:= 'v-smax'; AlCase_3 =:= 'v-cmeq'; AlCase_3 =:= 'v-cmgt'; AlCase_3 =:= 'v-orr'; AlCase_3 =:= 'v-and'; AlCase_3 =:= 'v-bsl'; AlCase_3 =:= 'v-fadd'; AlCase_3 =:= 'v-fsub'; AlCase_3 =:= 'v-fmul'; AlCase_3 =:= 'v-fmla'; AlCase_3 =:= 'v-fmls'; AlCase_3 =:= 'v-fcmeq'; AlCase_3 =:= 'v-fcmgt'; AlCase_3 =:= 'v-ushr'; AlCase_3 =:= 'v-usra'; AlCase_3 =:= 'v-addv'; AlCase_3 =:= 'v-sminv'; AlCase_3 =:= 'v-smaxv'; AlCase_3 =:= 'v-dup-gpr'; AlCase_3 =:= 'v-dup-elt'; AlCase_3 =:= 'v-fdiv'; AlCase_3 =:= 'v-fsqrt' -> xca_v(al_nth(2, Ins));
        _ -> xca_v(al_nth(1, Ins))
    end.

%% FP/SIMD transfer: integer SIMD and register moves are data flow (xzr reads as zero for fmov from a GPR);
%% floating-point arithmetic, compares and conversions on secrets are sinks; fcmp writes the flags.
% -spec xca_step_simd(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_simd(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    Serr = xca_simd_op_err(Op, Ins),
    case (not (Serr =:= nil orelse Serr =:= [])) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": " ++ Serr)), St, 3, nil};
        false ->
            Avs = xav_list_fold(
                fun(Acc, K) -> al_cons(case (K < 32) of
                    true -> xca_rz(St, K);
                    false -> xcb_reg(St, K)
                end, Acc) end,
                nil,
                xca_simd_srcs(Ins)
            ),
            R0 = case (Avs =:= nil orelse Avs =:= []) of
                true -> xct_const(0);
                false -> xct_data(Avs)
            end,
            R = case ((Op =:= 'v-mov') orelse (Op =:= 'fmov-dd') orelse (Op =:= 'fmov-dx') orelse (Op =:= 'fmov-xd')) of
                true -> case (Avs =:= nil orelse Avs =:= []) of
                    true -> R0;
                    false -> al_car(Avs)
                end;
                false -> case ((Op =:= 'fmov-xs') orelse
                    (Op =:= 'v-umov-b') orelse
                    (Op =:= 'v-umov-h') orelse
                    (Op =:= 'v-umov-s')) of
                    true -> xct_zext(R0, 32);
                    false -> R0
                end
            end,
            C1 = case (al_truthy(xca_float_op_p(Op)) andalso al_truthy(xct_s(R0))) of
                true -> xct_viol(C, (xcb_where(C, Idx) ++ ": secret operand to floating-point MIR opcode " ++ al_str(Op)));
                false -> C
            end,
            D = xca_simd_dst(Ins),
            case (D < 0) of
                true -> {values, C1, xcb_set_flags(St, xct_s(R0), nil), 0, nil};
                false -> {values, C1, xca_wz(St, D, R, xcb_fresh(Idx)), 0, nil}
            end
    end.

%% Argument registers of the AArch64 runtime helper ABI (x0..x7).
% -spec xca_arg_avs(any()) -> list().
xca_arg_avs(St) ->
    [
        xcb_reg(St, 0),
        xcb_reg(St, 1),
        xcb_reg(St, 2),
        xcb_reg(St, 3),
        xcb_reg(St, 4),
        xcb_reg(St, 5),
        xcb_reg(St, 6),
        xcb_reg(St, 7)
    ].

%% State after a runtime helper call: x0..x17, x30 and every vector register become fail-closed top.
% -spec xca_clobber(any(), integer()) -> any().
xca_clobber(St, K) ->
    case (K >= 64) of
        true -> St;
        false -> case ((K =< 17) orelse (K =:= 30) orelse (K >= 32)) of
            true -> xca_clobber(xcb_set(St, K, xct_top()), al_wrap((K + 1)));
            false -> xca_clobber(St, al_wrap((K + 1)))
        end
    end.

%% Audited runtime helper call: (values c st-after-or-nil). Unaudited helpers fail closed (no blind whitelist).
% -spec xca_rt_call(xai_cfg_map(), any(), string(), integer()) -> any().
xca_rt_call(C, St, Name, Idx) ->
    Where = xcb_where(C, Idx),
    BaseArgs = xca_arg_avs(St),
    Site = (maps:get("fn", C, nil) ++ "@" ++ al_str(Idx)),
    {values, C1, Args} = begin
        Nex = xcb_rt_extra_arg_n(Name, "a64"),
        case (Nex > 0) of
            true -> xcb_rt_load_extra(C, St, 0, Nex, Where, BaseArgs);
            false -> {values, C, BaseArgs}
        end
    end,
    {values, C2, R, Handled} = xct_rt_apply(C1, Name, Args, Site, Where),
    case (not al_truthy(Handled)) of
        true -> {values, xct_viol(C2, (Where ++ ": call to unaudited runtime helper " ++ Name ++ " (fail closed)")), nil};
        false -> case (R =:= nil orelse R =:= []) of
            true -> {values, C2, nil};
            false -> {values, C3, St3} = xcb_rt_unk_write(C2, xca_clobber(St, 0), Name, Args, Where),
            {values, C4, St4, R4} = xcb_rt_consume(C3, St3, Name, Args, R, Site, Where),
            {values, C4, xcb_drop_sv(
    xcb_kill_below_sp(
        xcb_drop_tc_words(xcb_set_flags(xcb_set(xcb_set(St4, 0, R4), 30, xct_pub()), true, nil)),
        xca_sp(St4)
    )
)}
        end
    end.

%% bl: module function (callee entry sp = caller sp, x30 = public return address), audited helper, or fail closed.
% -spec xca_step_call(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_call(C, St, Ins, Idx) ->
    Tgt = al_nth(1, Ins),
    Sp = xca_sp(St),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": call with untracked stack pointer")), St, 3, nil};
        false -> case (Sp > 0) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": call with stack pointer above entry frame (fail closed)")), St, 3, nil};
            false -> case (is_list(Tgt) andalso maps:is_key(Tgt, maps:get("mfns", C, nil))) of
                true -> {values, C2, St2} = xcb_user_call(C, xcb_set(St, 30, xct_pub()), Tgt, Sp, nil, Idx),
                case (St2 =:= nil orelse St2 =:= []) of
                    true -> {values, C2, St, 3, nil};
                    false -> {values, C2, xcb_set(St2, 30, xct_pub()), 0, nil}
                end;
                false -> case (is_list(Tgt) andalso al_truthy(xcb_rt_target_p(C, Tgt))) of
                    true -> {values, C2_1, St2_1} = xca_rt_call(C, St, Tgt, Idx),
                    case (St2_1 =:= nil orelse St2_1 =:= []) of
                        true -> {values, C2_1, St, 3, nil};
                        false -> {values, C2_1, St2_1, 0, nil}
                    end;
                    false -> case (is_list(Tgt) andalso
                        al_truthy(maps:get("rt-mode", C, nil)) andalso
                        ((Tgt =:= "getenv") orelse (Tgt =:= "getauxval"))) of
                        true -> {values, C2_2, St2_2} = xcb_rt_ext_call(C, St, Tgt, Idx, true),
                        case (St2_2 =:= nil orelse St2_2 =:= []) of
                            true -> {values, C2_2, St, 3, nil};
                            false -> {values, C2_2, St2_2, 0, nil}
                        end;
                        false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": call to unknown target " ++ al_str(Tgt) ++ " (fail closed)")), St, 3, nil}
                    end
                end
            end
        end
    end.

%% Tail transfer to an external label (b / conditional branch to xfn_N or rt_x): the callee's exit is this function's
%% exit. Returning transfers require a public balanced stack pointer (sp == 0) and a public link register x30
%% (matching ret); noreturn abort traps permit an active private frame (sp <= 0) while still rejecting an untracked,
%% secret, or above-entry stack pointer.
% -spec xca_tail(xai_cfg_map(), any(), string(), integer()) -> any().
xca_tail(C, St, Tgt, Idx) ->
    Spv = xcb_reg(St, 31),
    Sp = xct_so(Spv),
    MfnP = maps:is_key(Tgt, maps:get("mfns", C, nil)),
    AbortP = xcb_rt_abort_tgt_p(C, Tgt),
    case ((Sp =:= nil orelse Sp =:= []) orelse al_truthy(xct_s(Spv))) of
        true -> xct_viol(
            C,
            (xcb_where(C, Idx) ++ ": tail transfer with untracked or secret stack pointer (fail closed)")
        );
        false -> case (Sp > 0) of
            true -> xct_viol(
                C,
                (xcb_where(C, Idx) ++ ": tail transfer with stack pointer above entry frame (fail closed)")
            );
            false -> case ((not al_truthy(AbortP)) andalso (not (Sp =:= 0))) of
                true -> xct_viol(C, (xcb_where(C, Idx) ++ ": tail transfer with unbalanced stack pointer (fail closed)"));
                false -> case ((not al_truthy(AbortP)) andalso al_truthy(xct_s(xca_rz(St, 30)))) of
                    true -> xct_viol(C, (xcb_where(C, Idx) ++ ": tail transfer on secret link register x30"));
                    false -> case al_truthy(MfnP) of
                        true -> {values, C2, Ex} = xcb_user_call(C, St, Tgt, Sp, true, Idx),
                        xcb_add_exit(C2, Ex);
                        false -> case al_truthy(xcb_rt_target_p(C, Tgt)) of
                            true -> {values, C2_1, St2} = xca_rt_call(C, St, Tgt, Idx),
                            xcb_add_exit(C2_1, St2);
                            false -> xct_viol(C, (xcb_where(C, Idx) ++ ": jump to unknown target " ++ al_str(Tgt) ++ " (fail closed)"))
                        end
                    end
                end
            end
        end
    end.

%% True when the instructions from i form a declassified result-selection tail: constant/register/stack moves, constant
%% data loads, frame teardown, public TCB zero stores and a ret (following local jumps), with no data-dependent access (depth-bounded).
% -spec xca_pure_tail_p(xai_cfg_map(), integer(), integer()) -> boolean().
xca_pure_tail_p(C, I, N) ->
    Iv = maps:get("iv", C, nil),
    Ins = case (I < al_len(Iv)) of
        true -> al_at(Iv, I);
        false -> nil
    end,
    Al = case (Ins =:= nil orelse Ins =:= []) of
        true -> -1;
        false -> xav_list_len(Ins)
    end,
    Op = case (Al >= 1) of
        true -> al_car(Ins);
        false -> nil
    end,
    case ((Ins =:= nil orelse Ins =:= []) orelse (Al < 1) orelse (N > 32)) of
        true -> nil;
        false -> case (Op =:= ret) of
            true -> (Al =:= 1);
            false -> case al_truthy(case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= nop; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add' -> true;
                _ -> nil
            end) of
                true -> xca_pure_tail_p(C, al_wrap((I + 1)), al_wrap((N + 1)));
                false -> case (((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) andalso
                    (Al =:= 4) andalso
                    ((al_nth(2, Ins) =:= 29) orelse (al_nth(2, Ins) =:= 31))) of
                    true -> xca_pure_tail_p(C, al_wrap((I + 1)), al_wrap((N + 1)));
                    false -> case ((Op =:= 'ldp-off') andalso
                        (Al =:= 5) andalso
                        ((al_nth(3, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 31))) of
                        true -> xca_pure_tail_p(C, al_wrap((I + 1)), al_wrap((N + 1)));
                        false -> case ((Op =:= 'str-x') andalso
                            (Al =:= 4) andalso
                            (al_nth(1, Ins) =:= 31) andalso
                            (al_nth(2, Ins) =:= 28)) of
                            true -> xca_pure_tail_p(C, al_wrap((I + 1)), al_wrap((N + 1)));
                            false -> case ((Op =:= b) andalso (Al =:= 2) andalso al_truthy(xcb_local_tgt_p(C, al_nth(1, Ins)))) of
                                true -> xca_pure_tail_p(C, maps:get(al_nth(1, Ins), maps:get("lmap", C, nil), nil), al_wrap((N + 1)));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Control result of a conditional branch given its decision (local edge or external tail/trap via xca-tail).
% -spec xca_cond_out(xai_cfg_map(), any(), integer(), integer(), any()) -> any().
xca_cond_out(C, Sts, Idx, Dec, Tgt) ->
    Local = xcb_local_tgt_p(C, Tgt),
    St = al_car(Sts),
    case (Dec =:= 0) of
        true -> {values, C, St, 0, nil};
        false -> case (al_truthy(Local) andalso (Dec =:= 1)) of
            true -> {values, C, al_cdr(Sts), 2, maps:get(Tgt, maps:get("lmap", C, nil), nil)};
            false -> case al_truthy(Local) of
                true -> {values, xcb_propagate(C, maps:get(Tgt, maps:get("lmap", C, nil), nil), al_cdr(Sts)), St, 0, nil};
                false -> case is_list(Tgt) of
                    true -> {values, xca_tail(C, al_cdr(Sts), Tgt, Idx), St, case (Dec =:= 1) of
    true -> 3;
    false -> 0
end, nil};
                    false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": branch to unknown label " ++ al_str(Tgt))), St, 3, nil}
                end
            end
        end
    end.

%% Decision of cbz/cbnz (zero test) or tbz/tbnz (bit test) on abstract value v: 1 taken, 0 not taken, -1 unknown.
% -spec xca_test_decide(any(), any(), integer()) -> integer().
xca_test_decide(Op, V, Bit) ->
    Z = case ((Op =:= cbz) orelse (Op =:= cbnz)) of
        true -> case (al_truthy(xct_known_p(V)) andalso (xct_ko(V) =:= 0)) of
            true -> 1;
            false -> case (not (xct_ko(V) =:= 0)) of
                true -> 0;
                false -> -1
            end
        end;
        false -> case (Bit < 16) of
            true -> case (((xct_kz(V) bsr (Bit band 63)) band 1) =:= 1) of
                true -> 1;
                false -> case (((xct_ko(V) bsr (Bit band 63)) band 1) =:= 1) of
                    true -> 0;
                    false -> -1
                end
            end;
            false -> case al_truthy(xct_hz(V)) of
                true -> 1;
                false -> -1
            end
        end
    end,
    case (Z < 0) of
        true -> -1;
        false -> case ((Op =:= cbz) orelse (Op =:= tbz)) of
            true -> Z;
            false -> al_wrap((1 - Z))
        end
    end.

%% Conditional branches (b.cond, cbz/cbnz, tbz/tbnz): decided conditions prune an edge; an undecided secret condition
%% is a sink unless the function result is declassified and both successors are pure result-selection tails.
% -spec xca_step_cond(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_cond(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    Al = xav_list_len(Ins),
    Bc = (Op =:= bcond),
    Tb = ((Op =:= tbz) orelse (Op =:= tbnz)),
    Ok = case al_truthy(Bc) of
        true -> ((Al =:= 3) andalso is_list(al_nth(1, Ins)) andalso (not al_null(al_nth(2, Ins))));
        false -> case al_truthy(Tb) of
            true -> case (Al =:= 4) of
                true ->
                    case al_truthy(xca_reg_ok_p(al_nth(1, Ins))) of
                        true ->
                            case al_truthy(xca_imm_ok_p(al_nth(2, Ins), 0, 63)) of
                                true ->
                                    (not al_null(al_nth(3, Ins)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (Al =:= 3) of
                true ->
                    case al_truthy(xca_reg_ok_p(al_nth(1, Ins))) of
                        true ->
                            (not al_null(al_nth(2, Ins)));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end,
    case (not al_truthy(Ok)) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 branch operand in " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
        false ->
            Fl = xcb_flags(St),
            V = case al_truthy(Bc) of
                true -> nil;
                false -> xca_rz(St, al_nth(1, Ins))
            end,
            Dec = case al_truthy(Bc) of
                true -> xca_decide(al_nth(1, Ins), al_at(Fl, 1));
                false ->
                    xca_test_decide(
                        Op,
                        V,
                        case al_truthy(Tb) of
                            true -> al_nth(2, Ins);
                            false -> 0
                        end
                    )
            end,
            Tgt = al_nth(case al_truthy(Tb) of
    true -> 3;
    false -> 2
end, Ins),
            Secret = case al_truthy(Bc) of
                true -> al_at(Fl, 0);
                false -> xct_s(V)
            end,
            Local = xcb_local_tgt_p(C, Tgt),
            Sel = case al_truthy(Local) of
                true ->
                    case al_truthy(xct_declass_p(C, maps:get("fnname", C, nil))) of
                        true ->
                            case al_truthy(xca_pure_tail_p(C, maps:get(Tgt, maps:get("lmap", C, nil), nil), 0)) of
                                true ->
                                    xca_pure_tail_p(C, al_wrap((Idx + 1)), 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            C1 = case ((Dec >= 0) orelse (not al_truthy(Secret)) orelse al_truthy(Sel)) of
                true -> C;
                false -> case al_truthy(Bc) of
                    true -> xct_viol(
                        C,
                        (xcb_where(C, Idx) ++ ": b." ++ al_str(al_nth(1, Ins)) ++ " on secret NZCV flags (secret branch)")
                    );
                    false -> xct_viol(
                        C,
                        (xcb_where(C, Idx) ++ ": " ++ al_str(Op) ++ " on secret register x" ++ al_str(al_nth(1, Ins)) ++ " (secret branch)")
                    )
                end
            end,
            Sg = case (not al_truthy(Secret)) of
                true ->
                    case al_truthy(Tb) of
                        true ->
                            ((al_nth(2, Ins) =:= 63) andalso (not al_null(xcb_vn(St, al_nth(1, Ins)))));
                        false -> nil
                    end;
                false -> nil
            end,
            Sp = xca_sp(St),
            Sts = case al_truthy(Bc) of
                true -> xcb_edge_states(St, Sp, xca_cc(al_nth(1, Ins)), Fl);
                false -> case (al_truthy(Sg) andalso (Op =:= tbnz)) of
                    true -> al_cons(xcb_sgn_refine(St, Sp, xcb_vn(St, al_nth(1, Ins))), St);
                    false -> case al_truthy(Sg) of
                        true -> al_cons(St, xcb_sgn_refine(St, Sp, xcb_vn(St, al_nth(1, Ins))));
                        false -> al_cons(St, St)
                    end
                end
            end,
            xca_cond_out(C1, Sts, Idx, Dec, Tgt)
    end.

%% Unconditional and indirect transfers: b (local or tail), ret (balanced sp), br through a public register to every
%% target of the function's jump-table manifest, blr and secret targets (fail closed), brk (trap stop).
% -spec xca_step_jmp(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_jmp(C, St, Ins, Idx) ->
    Op = al_car(Ins),
    Al = xav_list_len(Ins),
    case (Op =:= ret) of
        true -> case (not (Al =:= 1)) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed AArch64 ret instruction (fail closed)")), St, 3, nil};
            false -> case al_truthy(xct_s(xca_rz(St, 30))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": ret on secret link register x30")), St, 3, nil};
                false -> case ((not al_null(xca_sp(St))) andalso (xca_sp(St) =:= 0)) of
                    true -> {values, xcb_add_exit(C, St), St, 3, nil};
                    false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": ret with unbalanced or untracked stack (fail closed)")), St, 3, nil}
                end
            end
        end;
        false -> case (Op =:= b) of
            true -> Tgt = al_nth(1, Ins),
            case (not ((Al =:= 2) andalso (not (Tgt =:= nil orelse Tgt =:= [])))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed AArch64 b instruction (fail closed)")), St, 3, nil};
                false -> case al_truthy(xcb_local_tgt_p(C, Tgt)) of
                    true -> {values, C, St, 2, maps:get(Tgt, maps:get("lmap", C, nil), nil)};
                    false -> case is_list(Tgt) of
                        true -> {values, xca_tail(C, St, Tgt, Idx), St, 3, nil};
                        false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": jump to unknown target " ++ al_str(Tgt) ++ " (fail closed)")), St, 3, nil}
                    end
                end
            end;
            false -> case (Op =:= brk) of
                true -> case ((Al =:= 2) andalso al_truthy(xca_imm_ok_p(al_nth(1, Ins), 0, 65535))) of
                    true -> {values, C, St, 3, nil};
                    false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed AArch64 brk instruction (fail closed)")), St, 3, nil}
                end;
                false -> case ((Op =:= br) orelse (Op =:= blr)) of
                    true -> case (not ((Al =:= 2) andalso al_truthy(xca_reg_ok_p(al_nth(1, Ins))))) of
                        true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid AArch64 target register in " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
                        false -> case al_truthy(xct_s(xca_rz(St, al_nth(1, Ins)))) of
                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": indirect " ++ al_str(Op) ++ " on secret target register")), St, 3, nil};
                            false -> case (Op =:= blr) of
                                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": indirect blr (unaudited control transfer, fail closed)")), St, 3, nil};
                                false -> Tlbl = xcb_jtt_of(St, al_nth(1, Ins)),
                                Js = case ((Tlbl =:= nil orelse Tlbl =:= []) orelse
                                    al_truthy(maps:get("unkwr", C, nil)) orelse
                                    maps:is_key(("g:" ++ Tlbl), maps:get("store", C, nil))) of
                                    true -> nil;
                                    false -> xcb_jtbl_idxs_for(C, Tlbl)
                                end,
                                case ((Js =:= bad) orelse (Js =:= nil orelse Js =:= [])) of
                                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": indirect br without audited jump table (fail closed)")), St, 3, nil};
                                    false -> {values, xav_list_fold(fun(Acc, J) -> xcb_propagate(Acc, J, St) end, C, Js), St, 3, nil}
                                end
                            end
                        end
                    end;
                    false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed branch")), St, 3, nil}
                end
            end
        end
    end.

%% Dispatch one AArch64 MIR instruction: (values c st ctl tgt) as in xcb-step. Unmodeled opcodes fail closed, and so
%% does any write that changes x28: the runtime reaches its thread control block through x28 (compiled code never
%% writes it), so a helper called after a rewrite would read and write thread state the model never sees.
% -spec xca_step(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step(C, St, Ins, Idx) ->
    {values, C2, St2, Ctl, Tgt} = xca_step_op(C, St, Ins, Idx),
    case ((St2 =:= nil orelse St2 =:= []) orelse
        al_truthy(xct_same_p(xcb_reg(St, 28), xcb_reg(St2, 28)))) of
        true -> {values, C2, St2, Ctl, Tgt};
        false -> {values, xct_viol(C2, (xcb_where(C, Idx) ++ ": write to the TCB register x28 (fail closed)")), St2, Ctl, Tgt}
    end.

%% Per-opcode dispatch of xca-step.
% -spec xca_step_op(xai_cfg_map(), any(), any(), integer()) -> any().
xca_step_op(C, St, Ins, Idx) ->
    Op = case (xav_list_len(Ins) >= 1) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_atom(Op)) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed AArch64 MIR instruction")), St, 3, nil};
        false -> case (Op =:= align32) of
            true -> case ((Idx =:= 0) andalso (xav_list_len(Ins) =:= 1)) of
                true -> {values, C, St, 0, nil};
                false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid AArch64 align32 placement or arity (fail closed)")), St, 3, nil}
            end;
            false -> case al_truthy(xca_nop_p(Op)) of
                true -> {values, C, St, 0, nil};
                false -> case al_truthy(xca_alu_op_p(Op)) of
                    true -> xca_step_alu(C, St, Ins, Idx);
                    false -> case al_truthy(xca_addi_op_p(Op)) of
                        true -> xca_step_addi(C, St, Ins, Idx);
                        false -> case al_truthy(case Op of
                            AlCase_1 when AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm0' -> true;
                            _ -> nil
                        end) of
                            true -> xca_step_bm(C, St, Ins, Idx);
                            false -> case al_truthy(case Op of
                                AlCase_2 when AlCase_2 =:= movz; AlCase_2 =:= movn; AlCase_2 =:= movk -> true;
                                _ -> nil
                            end) of
                                true -> xca_step_movw(C, St, Ins, Idx);
                                false -> case (Op =:= 'mov-rr') of
                                    true -> xca_step_mov(C, St, Ins, Idx);
                                    false -> case ((Op =:= ubfm) orelse (Op =:= sbfm)) of
                                        true -> xca_step_bfm(C, St, Ins, Idx);
                                        false -> case al_truthy(case Op of
                                            AlCase_3 when AlCase_3 =:= 'ror-i32'; AlCase_3 =:= 'ror-i64'; AlCase_3 =:= clz; AlCase_3 =:= rbit; AlCase_3 =:= rev; AlCase_3 =:= rev32 -> true;
                                            _ -> nil
                                        end) of
                                            true -> xca_step_bits(C, St, Ins, Idx);
                                            false -> case al_truthy(xca_mul_op_p(Op)) of
                                                true -> xca_step_mul(C, St, Ins, Idx);
                                                false -> case al_truthy(xca_cmp_op_p(Op)) of
                                                    true -> xca_step_cmp(C, St, Ins, Idx);
                                                    false -> case al_truthy(case Op of
                                                        AlCase_4 when AlCase_4 =:= csel; AlCase_4 =:= csinc; AlCase_4 =:= csinv; AlCase_4 =:= csneg; AlCase_4 =:= cset -> true;
                                                        _ -> nil
                                                    end) of
                                                        true -> xca_step_csel(C, St, Ins, Idx);
                                                        false -> case al_truthy(xca_mem_op_p(Op)) of
                                                            true -> xca_step_mem(C, St, Ins, Idx);
                                                            false -> case al_truthy(case Op of
                                                                AlCase_5 when AlCase_5 =:= 'stp-pre'; AlCase_5 =:= 'ldp-post'; AlCase_5 =:= 'stp-off'; AlCase_5 =:= 'ldp-off'; AlCase_5 =:= 'stp-d-off'; AlCase_5 =:= 'ldp-d-off'; AlCase_5 =:= 'stp-q-off'; AlCase_5 =:= 'ldp-q-off' -> true;
                                                                _ -> nil
                                                            end) of
                                                                true -> xca_step_pair(C, St, Ins, Idx);
                                                                false -> case al_truthy(case Op of
                                                                    AlCase_6 when AlCase_6 =:= 'adr-lbl'; AlCase_6 =:= 'adr-lbl-add'; AlCase_6 =:= 'adr-ldr-x'; AlCase_6 =:= 'adr-str-x' -> true;
                                                                    _ -> nil
                                                                end) of
                                                                    true -> xca_step_adr(C, St, Ins, Idx);
                                                                    false -> case (Op =:= bl) of
                                                                        true -> xca_step_call(C, St, Ins, Idx);
                                                                        false -> case al_truthy(case Op of
                                                                            AlCase_7 when AlCase_7 =:= bcond; AlCase_7 =:= cbz; AlCase_7 =:= cbnz; AlCase_7 =:= tbz; AlCase_7 =:= tbnz -> true;
                                                                            _ -> nil
                                                                        end) of
                                                                            true -> xca_step_cond(C, St, Ins, Idx);
                                                                            false -> case al_truthy(case Op of
                                                                                AlCase_8 when AlCase_8 =:= b; AlCase_8 =:= ret; AlCase_8 =:= br; AlCase_8 =:= blr; AlCase_8 =:= brk -> true;
                                                                                _ -> nil
                                                                            end) of
                                                                                true -> xca_step_jmp(C, St, Ins, Idx);
                                                                                false -> case al_truthy(xca_simd_op_p(Op)) of
                                                                                    true -> xca_step_simd(C, St, Ins, Idx);
                                                                                    false -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": unmodeled AArch64 MIR opcode " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil}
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

%% Barriers, hints, entry alignment and labels: no data or control effect on the taint state.
% -spec xca_nop_p(any()) -> boolean().
xca_nop_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= nop; AlCase_1 =:= align32; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb; AlCase_1 =:= yield; AlCase_1 =:= clrex -> true;
        _ -> nil
    end.

%% Register ALU mnemonics handled by xca-step-alu.
% -spec xca_alu_op_p(any()) -> boolean().
xca_alu_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'add-r'; AlCase_1 =:= 'adds-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'subs-r'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'add-ext'; AlCase_1 =:= 'sub-ext'; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'sub-r-lsl'; AlCase_1 =:= 'sub-r-lsr'; AlCase_1 =:= 'sub-r-asr'; AlCase_1 =:= 'and-r-lsl'; AlCase_1 =:= 'and-r-lsr'; AlCase_1 =:= 'and-r-asr'; AlCase_1 =:= 'orr-r-lsl'; AlCase_1 =:= 'orr-r-lsr'; AlCase_1 =:= 'orr-r-asr'; AlCase_1 =:= 'eor-r-lsl'; AlCase_1 =:= 'eor-r-lsr'; AlCase_1 =:= 'eor-r-asr' -> true;
        _ -> nil
    end.

%% Immediate add/sub mnemonics handled by xca-step-addi.
% -spec xca_addi_op_p(any()) -> boolean().
xca_addi_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'add-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'adds-i12'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'subs-i12' -> true;
        _ -> nil
    end.

%% Multiply/divide/variable-shift/CRC mnemonics handled by xca-step-mul.
% -spec xca_mul_op_p(any()) -> boolean().
xca_mul_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= mul; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= smulh; AlCase_1 =:= umulh; AlCase_1 =:= sdiv; AlCase_1 =:= udiv; AlCase_1 =:= udiv32; AlCase_1 =:= lslv; AlCase_1 =:= lsrv; AlCase_1 =:= asrv; AlCase_1 =:= rorv; AlCase_1 =:= rorv32; AlCase_1 =:= crc32cb; AlCase_1 =:= crc32ch; AlCase_1 =:= crc32cw; AlCase_1 =:= crc32cx -> true;
        _ -> nil
    end.

%% Compare/test mnemonics handled by xca-step-cmp.
% -spec xca_cmp_op_p(any()) -> boolean().
xca_cmp_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'ccmp-i' -> true;
        _ -> nil
    end.

%% Single-register load/store mnemonics handled by xca-step-mem (exclusive and LSE atomics are not modeled).
% -spec xca_mem_op_p(any()) -> boolean().
xca_mem_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'ldrsb-rx'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'ldar-w'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'ldar-h'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'ldar-b'; AlCase_1 =:= 'stlr-b' -> true;
        _ -> nil
    end.

%% FP/SIMD mnemonics handled by xca-step-simd.
% -spec xca_simd_op_p(any()) -> boolean().
xca_simd_op_p(Op) ->
    case xca_float_op_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case Op of
                AlCase_1 when AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fmov-dx'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fmov-sx'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-mla'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-eor'; AlCase_1 =:= 'v-bsl'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-ushr'; AlCase_1 =:= 'v-usra'; AlCase_1 =:= 'v-addv'; AlCase_1 =:= 'v-sminv'; AlCase_1 =:= 'v-smaxv'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-dup-gpr'; AlCase_1 =:= 'v-dup-elt'; AlCase_1 =:= 'v-dup-s'; AlCase_1 =:= 'v-dup-d'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s'; AlCase_1 =:= 'v-rev32'; AlCase_1 =:= 'v-sha1c'; AlCase_1 =:= 'v-sha1p'; AlCase_1 =:= 'v-sha1m'; AlCase_1 =:= 'v-sha1su0'; AlCase_1 =:= 'v-sha1h'; AlCase_1 =:= 'v-sha1su1'; AlCase_1 =:= 'v-sha256h'; AlCase_1 =:= 'v-sha256h2'; AlCase_1 =:= 'v-sha256su0'; AlCase_1 =:= 'v-sha256su1'; AlCase_1 =:= 'v-sdot-s4'; AlCase_1 =:= 'v-smull-h8'; AlCase_1 =:= 'v-smull2-h8'; AlCase_1 =:= 'v-smull-s4'; AlCase_1 =:= 'v-smull2-s4'; AlCase_1 =:= 'v-addp-s4'; AlCase_1 =:= 'v-saddlp-s4'; AlCase_1 =:= 'v-zip1-d' -> true;
                _ -> nil
            end
    end.

%% Entry register file: integer arguments in x0..x7 and FP arguments in v0..v7 (keys 32..39) according to AIR-L
%% parameter types (positional GPRs when ps is nil); x28 is TC, x27 is pinned heap, sp at offset 0, caller-owned
%% NZCV flags start secret/undefined, "tcself" ([x28, #0] holds the TCB address) and an empty "sbfree" set.
% -spec xca_entry_state(list(), any()) -> any().
xca_entry_state(Avs, Ps) ->
    Regs = xca_entry_pub_loop(0, #{}),
    Regs2 = xcb_bind_typed_args(Regs, [0, 1, 2, 3, 4, 5, 6, 7], [32, 33, 34, 35, 36, 37, 38, 39], Ps, Avs),
    al_vec([
        al_put(al_put(al_put(al_put(al_put(Regs2, 27, xct_hp_entry_av()), 28, xca_tc_av()), 31, xct_mk(nil, 0, 0, nil, nil, nil, 0)), "tcself", xca_tc_av()), "sbfree", xcb_sbfree0()),
        al_vec([true, nil, nil]),
        #{},
        #{}
    ]).

%% Public values for register keys k..63.
% -spec xca_entry_pub_loop(integer(), xct_amap()) -> xct_amap().
xca_entry_pub_loop(K, M) ->
    case (K >= 64) of
        true -> M;
        false -> xca_entry_pub_loop(al_wrap((K + 1)), al_put(M, K, xct_pub()))
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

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

