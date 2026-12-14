% [Alien pure view (erlang) | 143 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_dwc_op1_tbl/0, xa_dwc_op2_tbl/0, xa_dwc_pk/3, xa_dwc_pk_len/1, xa_dwc_pk_kind/1, xa_dwc_pk_arg/1, xa_dwc_no_target/0, xa_dwc_simm/3, xa_dwc_modrm_size/3, xa_dwc_imm_size/5, xa_dwc_mreg/2, xa_dwc_mrm/2, xa_dwc_dest_mask/3, xa_dwc_rm_dest_mask/3, xa_dwc_clobber/2, xa_dwc_cls_grp1/7, xa_dwc_cls_mov/5, xa_dwc_cls_store/5, xa_dwc_mem_disp/2, xa_dwc_mem_rsp_p/3, xa_dwc_mem_rbp_p/3, xa_dwc_cls_lea/5, xa_dwc_cls_alu/4, xa_dwc_cls_ff/3, xa_dwc_cls_1b_mid/8, xa_dwc_cls_1b_hi/7, xa_dwc_cls_1b/7, xa_dwc_cls_0f/8, xa_dwc_cls_vex/7, xa_dwc_dec_1b/6, xa_dwc_dec_0f3/6, xa_dwc_dec_0f/6, xa_dwc_vex_imm_p/2, xa_dwc_dec_vex_body/8, xa_dwc_dec_vex/5, xa_dwc_legacy_pfx_p/1, xa_dwc_dec_pfx/6, xa_dwc_decode/3, xa_dwc_st_fld/1, xa_dwc_st_sv_fld/1, xa_dwc_st/3, xa_dwc_st_sp/1, xa_dwc_st_fp/1, xa_dwc_st_sv/1, xa_dwc_st_weak_p/1, xa_dwc_st_strip/1, xa_dwc_st_csm/1, xa_dwc_st_cs_p/1, xa_dwc_st_with_csm/2, xa_dwc_st_with_cs/2, xa_dwc_st_weak/1, xa_dwc_cs_bit/1, xa_dwc_st_entry/0, xa_dwc_st_frame/0, xa_dwc_st_push/4, xa_dwc_st_pop/4, xa_dwc_step/3, xa_dwc_st_pair_push/4, xa_dwc_st_pair_pop/4, xa_dwc_st_pair_pop_nested/4, xa_dwc_step_strong/3, xa_dwc_step_frame/3, xa_dwc_path_end_p/1, xa_dwc_meet/2, xa_dwc_merge/2, xa_dwc_fn_decode/6, xa_dwc_fn_check_targets/6, xa_dwc_ev_target/3, xa_dwc_fn_targets/4, xa_dwc_ev_points/3, xa_dwc_merge_asc/3, xa_dwc_rev_onto/2, xa_dwc_merge_pass/2, xa_dwc_merge_runs/1, xa_dwc_runs/3, xa_dwc_isort/1, xa_dwc_dedup/3, xa_dwc_join_in/2, xa_dwc_record_edge/6, xa_dwc_sp_lookahead/5, xa_dwc_sp_walk/5, xa_dwc_sp_merge/2, xa_dwc_evs_from/2, xa_dwc_step_ev/7, xa_dwc_body_next/2, xa_dwc_prune_csm_loop/3, xa_dwc_prune_csm/2, xa_dwc_sweep/13, xa_dwc_sweep_fix/8, xa_dwc_fn_rows/5, xa_dwc_cs_reg_p/1, xa_dwc_evs_has_rbp_p/1, xa_dwc_cs_phase_tag/1, xa_dwc_cs_scan_acc/6, xa_dwc_cs_scan/6, xa_dwc_cs_scan_checked/5, xa_dwc_cs_match_save_p/3, xa_dwc_cs_slot_hit_p/3, xa_dwc_cs_slot_clob_p/2, xa_dwc_cs_keep_clean/3, xa_dwc_mem_rbp_sib_p/4, xa_dwc_rbp_wr_modrm/5, xa_dwc_wr_w_1b/2, xa_dwc_wr_w_0f/3, xa_dwc_wr_w_vex/3, xa_dwc_rbp_wr_pfx/6, xa_dwc_rbp_wr_0f/5, xa_dwc_rbp_wr_vex/4, xa_dwc_cs_raw_clobbers/6, xa_dwc_cs_consumes_p/5, xa_dwc_cs_has_reg_p/2, xa_dwc_cs_has_slot_p/2, xa_dwc_cs_target_in_p/2, xa_dwc_cs_result/1, xa_dwc_cs_result_rsp/1, xa_dwc_cs_offs/2, xa_dwc_cs_saves/2, xa_dwc_cs_mark_rsp/3, xa_dwc_cs_mark/3, xa_dwc_uleb/2, xa_dwc_uint/3, xa_dwc_rule/1, xa_dwc_rule_csm/1, xa_dwc_rule_cs_p/1, xa_dwc_rule_sv/1, xa_dwc_emit_cs/3, xa_dwc_emit_cs_diff_x64/4, xa_dwc_emit_cs_diff/5, xa_dwc_rule_entry/1, xa_dwc_st_entry_a64/0, xa_dwc_emit_a64_reg/3, xa_dwc_emit_a64_pair/2, xa_dwc_emit_rbp/2, xa_dwc_emit_rule/5, xa_dwc_emit_advance/2, xa_dwc_fn_ops/5, xa_dwc_bytes/1, xa_dwc_bytes_loop/2, xa_dwc_pad8/2, xa_dwc_cie/1, xa_dwc_fde/3, xa_dwc_frames_loop/9, xa_dwc_debug_frame/4]).

%% One-byte opcode map. Immediate kinds: 0 none, 1 imm8, 2 imm16/32 (`66` selects 16), 3 imm16, 4 imm16/32/64
%% (`B8`-`BF`), 5 moffs (8 bytes, 4 with `67`), 6 imm16+imm8 (`enter`), 7 group (`F6`/`F7` /0 and /1 only).
xa_dwc_op1_tbl() ->
    "1111240011112400111124001111240011112400111124001111240011112400000000000000000000000000000000000001000045230000222222222222222235331111111111110000000000000000::::000024000000222222228888888833600035<060020011112200111111112222222244020000000000??00000011".

%% Two-byte (`0F xx`) opcode map with the same encoding; `0F 38` and `0F 3A` are escapes handled by the decoder.
xa_dwc_op2_tbl() ->
    "1111100000101103111111111111111111111111111111110000000011111111111111111111111111111111111111111111111111111111333311101111111144444444444444441111111111111111000131110001311111111111113111111131333100000000111111111111111111111111111111111111111111111111".

%% Pack a decoded instruction; 0 is reserved for an undecodable byte sequence.
xa_dwc_pk(Len, Kind, Arg) ->
    al_wrap((al_wrap((Len + al_wrap((Kind bsl 5)))) + al_wrap((al_wrap((Arg + 1099511627776)) bsl 10)))).

%% Byte length of a packed instruction record.
xa_dwc_pk_len(Pk) ->
    (Pk band 31).

%% Kind code of a packed instruction record.
xa_dwc_pk_kind(Pk) ->
    ((Pk bsr 5) band 31).

%% Signed argument of a packed instruction record.
xa_dwc_pk_arg(Pk) ->
    al_wrap(((Pk bsr 10) - 1099511627776)).

%% Call argument of an indirect call: a displacement no function can have, so it never names an internal target.
xa_dwc_no_target() ->
    549755813888.

%% Read the little-endian signed immediate of `n` bytes (1, 2 or 4) at `i`.
xa_dwc_simm(S, I, N) ->
    case (N =:= 1) of
        true -> B = al_at(S, I),
        case (B >= 128) of
            true -> al_wrap((B - 256));
            false -> B
        end;
        false -> case (N =:= 2) of
            true -> V = (al_at(S, I) bor al_wrap((al_at(S, al_wrap((I + 1))) bsl 8))),
            case (V >= 32768) of
                true -> al_wrap((V - 65536));
                false -> V
            end;
            false -> case (N =:= 4) of
                true -> V_1 = ((al_at(S, I) bor al_wrap((al_at(S, al_wrap((I + 1))) bsl 8))) bor (al_wrap((al_at(S, al_wrap((I + 2))) bsl 16)) bor al_wrap((al_at(S, al_wrap((I + 3))) bsl 24)))),
                case (V_1 >= 2147483648) of
                    true -> al_wrap((V_1 - 4294967296));
                    false -> V_1
                end;
                false -> 0
            end
        end
    end.

%% Byte count of a ModRM byte at `j` plus its SIB byte and displacement, or -1 when they run past `end`.
xa_dwc_modrm_size(S, J, End) ->
    case (J >= End) of
        true -> -1;
        false ->
            M = al_at(S, J),
            Md = (M bsr 6),
            Rm = (M band 7),
            case (Md =:= 3) of
                true -> 1;
                false ->
                    SibP = (Rm =:= 4),
                    Base = case (al_truthy(SibP) andalso (al_wrap((J + 1)) < End)) of
                        true -> (al_at(S, al_wrap((J + 1))) band 7);
                        false -> -1
                    end,
                    Disp = case (Md =:= 1) of
                        true -> 1;
                        false -> case (Md =:= 2) of
                            true -> 4;
                            false -> case (Rm =:= 5) of
                                true -> 4;
                                false -> case (al_truthy(SibP) andalso (Base =:= 5)) of
                                    true -> 4;
                                    false -> 0
                                end
                            end
                        end
                    end,
                    N = al_wrap((1 + al_wrap((case al_truthy(SibP) of
    true -> 1;
    false -> 0
end + Disp)))),
                    case (al_wrap((J + N)) > End) of
                        true -> -1;
                        false -> N
                    end
            end
    end.

%% Immediate byte count for immediate kind `ik` under prefix flags `fl` (1 = `66`, 2 = `67`), REX byte `rex` and
%% ModRM reg field `reg` (only the `F6`/`F7` group depends on it).
xa_dwc_imm_size(Ik, Op, Fl, Rex, Reg) ->
    case (Ik =:= 0) of
        true -> 0;
        false -> case (Ik =:= 1) of
            true -> 1;
            false -> case (Ik =:= 2) of
                true -> case ((Fl band 1) =:= 0) of
                    true -> 4;
                    false -> 2
                end;
                false -> case (Ik =:= 3) of
                    true -> 2;
                    false -> case (Ik =:= 4) of
                        true -> case (not ((Rex band 8) =:= 0)) of
                            true -> 8;
                            false -> case (not ((Fl band 1) =:= 0)) of
                                true -> 2;
                                false -> 4
                            end
                        end;
                        false -> case (Ik =:= 5) of
                            true -> case ((Fl band 2) =:= 0) of
                                true -> 8;
                                false -> 4
                            end;
                            false -> case (Ik =:= 6) of
                                true -> 3;
                                false -> case (Reg >= 2) of
                                    true -> 0;
                                    false -> case (Op =:= 246) of
                                        true -> 1;
                                        false -> case ((Fl band 1) =:= 0) of
                                            true -> 4;
                                            false -> 2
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

%% ModRM reg field extended by REX.R.
xa_dwc_mreg(M, Rex) ->
    (((M bsr 3) band 7) bor case ((Rex band 4) =:= 0) of
    true -> 0;
    false -> 8
end).

%% ModRM rm field extended by REX.B.
xa_dwc_mrm(M, Rex) ->
    ((M band 7) bor case ((Rex band 1) =:= 0) of
    true -> 0;
    false -> 8
end).

%% Clobber mask (1 = rsp, 2 = rbp) of a write to register `r`; an 8-bit write without any REX prefix names
%% AH/CH rather than SPL/BPL and clobbers neither.
xa_dwc_dest_mask(R, Is8, Rex) ->
    case (al_truthy(Is8) andalso (Rex =:= 0)) of
        true -> 0;
        false -> case (R =:= 4) of
            true -> 1;
            false -> case (R =:= 5) of
                true -> 2;
                false -> 0
            end
        end
    end.

%% Clobber mask of a write to the ModRM rm operand: only a register operand (mod 3) is a register write.
xa_dwc_rm_dest_mask(M, Rex, Is8) ->
    case ((M bsr 6) =:= 3) of
        true -> xa_dwc_dest_mask(xa_dwc_mrm(M, Rex), Is8, Rex);
        false -> 0
    end.

%% Packed record for an instruction whose only frame effect is the clobber `mask`.
xa_dwc_clobber(Len, Mask) ->
    case (Mask =:= 0) of
        true -> xa_dwc_pk(Len, 0, 0);
        false -> xa_dwc_pk(Len, al_wrap((12 + Mask)), 0)
    end.

%% Classify the `81`/`83` group (and `80`/`82` on byte registers): 64-bit `sub`/`add rsp, imm` are tracked (the
%% immediate at `k` has `isz` bytes), a compare writes nothing and every other register write to rsp or rbp is a
%% clobber.
xa_dwc_cls_grp1(S, K, Isz, Len, Op, M, Rex) ->
    Reg = ((M bsr 3) band 7),
    Is8 = ((Op =:= 128) orelse (Op =:= 130)),
    Rsp64 = (((M bsr 6) =:= 3) andalso (xa_dwc_mrm(M, Rex) =:= 4) andalso (not ((Rex band 8) =:= 0))),
    case (Reg =:= 7) of
        true -> xa_dwc_pk(Len, 0, 0);
        false -> case (al_truthy(Rsp64) andalso (not al_truthy(Is8)) andalso (Reg =:= 5)) of
            true -> xa_dwc_pk(Len, 3, xa_dwc_simm(S, K, Isz));
            false -> case (al_truthy(Rsp64) andalso (not al_truthy(Is8)) andalso (Reg =:= 0)) of
                true -> xa_dwc_pk(Len, 4, xa_dwc_simm(S, K, Isz));
                false -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, Is8))
            end
        end
    end.

%% Classify `89`/`8B` register moves: `mov rbp, rsp` and `mov rsp, rbp` (64-bit) are tracked; any other write to
%% rsp or rbp is a clobber. `dst` and `src` are the REX-extended destination and source registers.
xa_dwc_cls_mov(Len, M, Rex, Dst, Src) ->
    case (((M bsr 6) =:= 3) andalso (not ((Rex band 8) =:= 0)) andalso (Dst =:= 5) andalso (Src =:= 4)) of
        true -> xa_dwc_pk(Len, 5, 0);
        false -> case (((M bsr 6) =:= 3) andalso (not ((Rex band 8) =:= 0)) andalso (Dst =:= 4) andalso (Src =:= 5)) of
            true -> xa_dwc_pk(Len, 6, 0);
            false -> xa_dwc_clobber(Len, xa_dwc_dest_mask(Dst, nil, Rex))
        end
    end.

%% Classify an `89` store to memory: a 64-bit `mov [rbp-d], reg` of a callee-saved register to an 8-byte slot (a raw
%% frame's save, kind 23 with arg `reg + 32 * d`) is tracked; any other store writes no register.
xa_dwc_cls_store(S, J, Len, M, Rex) ->
    Src = xa_dwc_mreg(M, Rex),
    D = al_wrap((0 - xa_dwc_mem_disp(S, J))),
    case ((not ((Rex band 8) =:= 0)) andalso
        al_truthy(xa_dwc_mem_rbp_p(S, J, Rex)) andalso
        al_truthy(xa_dwc_cs_reg_p(Src)) andalso
        (D > 0) andalso
        ((D band 7) =:= 0)) of
        true -> xa_dwc_pk(Len, 23, al_wrap((Src + al_wrap((32 * D)))));
        false -> xa_dwc_pk(Len, 0, 0)
    end.

%% Displacement of the memory operand whose ModRM byte is at `j` (0 when it has none).
xa_dwc_mem_disp(S, J) ->
    M = al_at(S, J),
    Md = (M bsr 6),
    At = case ((M band 7) =:= 4) of
        true -> al_wrap((J + 2));
        false -> al_wrap((J + 1))
    end,
    case (Md =:= 1) of
        true -> xa_dwc_simm(S, At, 1);
        false -> case (Md =:= 2) of
            true -> xa_dwc_simm(S, At, 4);
            false -> 0
        end
    end.

%% True when the ModRM memory operand at `j` is exactly `[rsp + disp]` (SIB base rsp, no index, no REX.B/X).
xa_dwc_mem_rsp_p(S, J, Rex) ->
    M = al_at(S, J),
    case (not ((M bsr 6) =:= 3)) of
        true ->
            case ((M band 7) =:= 4) of
                true ->
                    case ((Rex band 3) =:= 0) of
                        true ->
                            begin
                                Sib = al_at(S, al_wrap((J + 1))),
                                (((Sib band 7) =:= 4) andalso (((Sib bsr 3) band 7) =:= 4))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when the ModRM memory operand at `j` is exactly `[rbp + disp8/32]` (no SIB, no REX.B).
xa_dwc_mem_rbp_p(S, J, Rex) ->
    M = al_at(S, J),
    Md = (M bsr 6),
    (((Md =:= 1) orelse (Md =:= 2)) andalso ((M band 7) =:= 5) andalso ((Rex band 1) =:= 0)).

%% Classify `lea`: `lea rsp, [rbp+d]`, `lea rsp, [rsp+d]` and `lea rbp, [rsp+d]` (64-bit) are tracked; any other
%% `lea` into rsp or rbp is a clobber.
xa_dwc_cls_lea(S, J, Len, M, Rex) ->
    Dst = xa_dwc_mreg(M, Rex),
    W = (not ((Rex band 8) =:= 0)),
    case (al_truthy(W) andalso (Dst =:= 4) andalso al_truthy(xa_dwc_mem_rbp_p(S, J, Rex))) of
        true -> xa_dwc_pk(Len, 16, xa_dwc_mem_disp(S, J));
        false -> case (al_truthy(W) andalso (Dst =:= 4) andalso al_truthy(xa_dwc_mem_rsp_p(S, J, Rex))) of
            true -> D = xa_dwc_mem_disp(S, J),
            case (D < 0) of
                true -> xa_dwc_pk(Len, 3, al_wrap((0 - D)));
                false -> xa_dwc_pk(Len, 4, D)
            end;
            false -> case (al_truthy(W) andalso (Dst =:= 5) andalso al_truthy(xa_dwc_mem_rsp_p(S, J, Rex))) of
                true -> xa_dwc_pk(Len, 17, xa_dwc_mem_disp(S, J));
                false -> xa_dwc_clobber(Len, xa_dwc_dest_mask(Dst, nil, Rex))
            end
        end
    end.

%% Classify the one-byte ALU block `00`-`3F` (low three bits: 0/1 store to r/m, 2/3 load into reg, 4/5 AL/eAX
%% immediate); `cmp` (row 7) writes nothing.
xa_dwc_cls_alu(Len, Op, M, Rex) ->
    Lo = (Op band 7),
    case ((Op bsr 3) =:= 7) of
        true -> xa_dwc_pk(Len, 0, 0);
        false -> case (Lo =:= 0) of
            true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, true));
            false -> case (Lo =:= 1) of
                true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, nil));
                false -> case (Lo =:= 2) of
                    true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), true, Rex));
                    false -> case (Lo =:= 3) of
                        true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), nil, Rex));
                        false -> xa_dwc_pk(Len, 0, 0)
                    end
                end
            end
        end
    end.

%% Classify the `FF` group: inc/dec, near/far call, near/far indirect jump and push.
xa_dwc_cls_ff(Len, M, Rex) ->
    Reg = ((M bsr 3) band 7),
    case (Reg =< 1) of
        true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, nil));
        false -> case (Reg =< 3) of
            true -> xa_dwc_pk(Len, 18, xa_dwc_no_target());
            false -> case (Reg =< 5) of
                true -> xa_dwc_pk(Len, 11, 0);
                false -> case (Reg =:= 6) of
                    true -> xa_dwc_pk(Len, 1, 16);
                    false -> xa_dwc_pk(Len, 0, 0)
                end
            end
        end
    end.

%% Classify one-byte opcodes `40`-`9F` that need special handling (push/pop, jcc, group 1, moves, lea, xchg).
xa_dwc_cls_1b_mid(S, J, K, Isz, Len, Op, M, Rex) ->
    case ((Op >= 80) andalso (Op =< 87)) of
        true -> xa_dwc_pk(
            Len,
            1,
            ((Op band 7) bor case ((Rex band 1) =:= 0) of
                true -> 0;
                false -> 8
            end)
        );
        false -> case ((Op >= 88) andalso (Op =< 95)) of
            true -> xa_dwc_pk(
                Len,
                2,
                ((Op band 7) bor case ((Rex band 1) =:= 0) of
                    true -> 0;
                    false -> 8
                end)
            );
            false -> case ((Op =:= 99) orelse (Op =:= 105) orelse (Op =:= 107)) of
                true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), nil, Rex));
                false -> case ((Op =:= 104) orelse (Op =:= 106)) of
                    true -> xa_dwc_pk(Len, 1, 16);
                    false -> case ((Op >= 112) andalso (Op =< 127)) of
                        true -> xa_dwc_pk(Len, 10, xa_dwc_simm(S, K, Isz));
                        false -> case ((Op >= 128) andalso (Op =< 131)) of
                            true -> xa_dwc_cls_grp1(S, K, Isz, Len, Op, M, Rex);
                            false -> case ((Op =:= 134) orelse (Op =:= 135)) of
                                true -> xa_dwc_clobber(
                                    Len,
                                    (xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), (Op =:= 134), Rex) bor xa_dwc_rm_dest_mask(M, Rex, (Op =:= 134)))
                                );
                                false -> case (Op =:= 136) of
                                    true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, true));
                                    false -> case (Op =:= 137) of
                                        true -> case ((M bsr 6) =:= 3) of
                                            true -> xa_dwc_cls_mov(Len, M, Rex, xa_dwc_mrm(M, Rex), xa_dwc_mreg(M, Rex));
                                            false -> xa_dwc_cls_store(S, J, Len, M, Rex)
                                        end;
                                        false -> case (Op =:= 138) of
                                            true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), true, Rex));
                                            false -> case (Op =:= 139) of
                                                true -> xa_dwc_cls_mov(
                                                    Len,
                                                    M,
                                                    Rex,
                                                    xa_dwc_mreg(M, Rex),
                                                    case ((M bsr 6) =:= 3) of
                                                        true -> xa_dwc_mrm(M, Rex);
                                                        false -> -1
                                                    end
                                                );
                                                false -> case (Op =:= 140) of
                                                    true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, nil));
                                                    false -> case (Op =:= 141) of
                                                        true -> xa_dwc_cls_lea(S, J, Len, M, Rex);
                                                        false -> case (Op =:= 143) of
                                                            true -> case ((M bsr 6) =:= 3) of
                                                                true -> xa_dwc_pk(Len, 2, xa_dwc_mrm(M, Rex));
                                                                false -> xa_dwc_pk(Len, 2, 16)
                                                            end;
                                                            false -> case ((Op >= 145) andalso (Op =< 151)) of
                                                                true -> xa_dwc_clobber(
                                                                    Len,
                                                                    xa_dwc_dest_mask(
                                                                        ((Op band 7) bor case ((Rex band 1) =:= 0) of
                                                                            true -> 0;
                                                                            false -> 8
                                                                        end),
                                                                        nil,
                                                                        Rex
                                                                    )
                                                                );
                                                                false -> case (Op =:= 144) of
                                                                    true -> xa_dwc_clobber(
                                                                        Len,
                                                                        case ((Rex band 1) =:= 0) of
                                                                            true -> 0;
                                                                            false -> xa_dwc_dest_mask(8, nil, Rex)
                                                                        end
                                                                    );
                                                                    false -> case (Op =:= 156) of
                                                                        true -> xa_dwc_pk(Len, 1, 16);
                                                                        false -> case (Op =:= 157) of
                                                                            true -> xa_dwc_pk(Len, 2, 16);
                                                                            false -> xa_dwc_pk(Len, 0, 0)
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

%% Classify one-byte opcodes `A0`-`FF`: moves of immediates, shifts, returns, `leave`, traps, relative
%% calls/jumps and the `F6`/`F7`/`FE`/`FF` groups.
xa_dwc_cls_1b_hi(S, K, Isz, Len, Op, M, Rex) ->
    case ((Op >= 176) andalso (Op =< 183)) of
        true -> xa_dwc_clobber(
            Len,
            xa_dwc_dest_mask(
                ((Op band 7) bor case ((Rex band 1) =:= 0) of
                    true -> 0;
                    false -> 8
                end),
                true,
                Rex
            )
        );
        false -> case ((Op >= 184) andalso (Op =< 191)) of
            true -> xa_dwc_clobber(
                Len,
                xa_dwc_dest_mask(
                    ((Op band 7) bor case ((Rex band 1) =:= 0) of
                        true -> 0;
                        false -> 8
                    end),
                    nil,
                    Rex
                )
            );
            false -> case ((Op =:= 192) orelse (Op =:= 208) orelse (Op =:= 210) orelse (Op =:= 198)) of
                true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, true));
                false -> case ((Op =:= 193) orelse (Op =:= 209) orelse (Op =:= 211) orelse (Op =:= 199)) of
                    true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, nil));
                    false -> case ((Op =:= 194) orelse (Op =:= 195) orelse (Op =:= 202) orelse (Op =:= 203)) of
                        true -> xa_dwc_pk(Len, 8, 0);
                        false -> case (Op =:= 200) of
                            true -> xa_dwc_pk(Len, 15, 0);
                            false -> case (Op =:= 201) of
                                true -> xa_dwc_pk(Len, 7, 0);
                                false -> case ((Op =:= 204) orelse (Op =:= 244)) of
                                    true -> xa_dwc_pk(Len, 12, 0);
                                    false -> case ((Op >= 224) andalso (Op =< 227)) of
                                        true -> xa_dwc_pk(Len, 10, xa_dwc_simm(S, K, Isz));
                                        false -> case (Op =:= 232) of
                                            true -> xa_dwc_pk(Len, 18, xa_dwc_simm(S, K, Isz));
                                            false -> case ((Op =:= 233) orelse (Op =:= 235)) of
                                                true -> xa_dwc_pk(Len, 9, xa_dwc_simm(S, K, Isz));
                                                false -> case ((Op =:= 246) orelse (Op =:= 247)) of
                                                    true -> Reg = ((M bsr 3) band 7),
                                                    case ((Reg =:= 2) orelse (Reg =:= 3)) of
                                                        true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, (Op =:= 246)));
                                                        false -> xa_dwc_pk(Len, 0, 0)
                                                    end;
                                                    false -> case (Op =:= 254) of
                                                        true -> case (((M bsr 3) band 7) =< 1) of
                                                            true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, true));
                                                            false -> xa_dwc_pk(Len, 0, 0)
                                                        end;
                                                        false -> case (Op =:= 255) of
                                                            true -> xa_dwc_cls_ff(Len, M, Rex);
                                                            false -> xa_dwc_pk(Len, 0, 0)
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

%% Classify a decoded one-byte-map instruction: `j` is the ModRM offset (or -1), `k` the offset of its `isz`-byte
%% immediate.
xa_dwc_cls_1b(S, J, K, Isz, Len, Op, Rex) ->
    M = case (J < 0) of
        true -> 0;
        false -> al_at(S, J)
    end,
    case (Op < 64) of
        true -> case (J < 0) of
            true -> xa_dwc_pk(Len, 0, 0);
            false -> xa_dwc_cls_alu(Len, Op, M, Rex)
        end;
        false -> case (Op < 160) of
            true -> xa_dwc_cls_1b_mid(S, J, K, Isz, Len, Op, M, Rex);
            false -> xa_dwc_cls_1b_hi(S, K, Isz, Len, Op, M, Rex)
        end
    end.

%% Classify a two-byte (`0F xx`) instruction whose immediate (if any) has `isz` bytes at `k`; vector operations never
%% write a general-purpose register except the listed move-mask, extract and convert-to-integer forms.
xa_dwc_cls_0f(S, K, Isz, Len, Op, M, Rex, Fl) ->
    case (Op =:= 11) of
        true -> xa_dwc_pk(Len, 12, 0);
        false -> case ((Op >= 128) andalso (Op =< 143)) of
            true -> xa_dwc_pk(Len, 10, xa_dwc_simm(S, K, Isz));
            false -> case ((Op =:= 160) orelse (Op =:= 168)) of
                true -> xa_dwc_pk(Len, 1, 16);
                false -> case ((Op =:= 161) orelse (Op =:= 169)) of
                    true -> xa_dwc_pk(Len, 2, 16);
                    false -> case ((Op >= 200) andalso (Op =< 207)) of
                        true -> xa_dwc_clobber(
                            Len,
                            xa_dwc_dest_mask(
                                ((Op band 7) bor case ((Rex band 1) =:= 0) of
                                    true -> 0;
                                    false -> 8
                                end),
                                nil,
                                Rex
                            )
                        );
                        false -> case ((Op >= 144) andalso (Op =< 159)) of
                            true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, true));
                            false -> case (((Op >= 64) andalso (Op =< 79)) orelse
                                (Op =:= 175) orelse
                                (Op =:= 182) orelse
                                (Op =:= 183) orelse
                                (Op =:= 190) orelse
                                (Op =:= 191) orelse
                                (Op =:= 184) orelse
                                (Op =:= 188) orelse
                                (Op =:= 189) orelse
                                (Op =:= 80) orelse
                                (Op =:= 197) orelse
                                (Op =:= 215) orelse
                                (Op =:= 44) orelse
                                (Op =:= 45)) of
                                true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), nil, Rex));
                                false -> case ((Op =:= 171) orelse
                                    (Op =:= 179) orelse
                                    (Op =:= 187) orelse
                                    (Op =:= 164) orelse
                                    (Op =:= 165) orelse
                                    (Op =:= 172) orelse
                                    (Op =:= 173) orelse
                                    (Op =:= 176) orelse
                                    (Op =:= 177)) of
                                    true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, (Op =:= 176)));
                                    false -> case (Op =:= 186) of
                                        true -> case (((M bsr 3) band 7) >= 5) of
                                            true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, nil));
                                            false -> xa_dwc_pk(Len, 0, 0)
                                        end;
                                        false -> case ((Op =:= 192) orelse (Op =:= 193)) of
                                            true -> xa_dwc_clobber(
                                                Len,
                                                (xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), (Op =:= 192), Rex) bor xa_dwc_rm_dest_mask(M, Rex, (Op =:= 192)))
                                            );
                                            false -> case (Op =:= 126) of
                                                true -> case ((Fl band 4) =:= 0) of
                                                    true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, nil));
                                                    false -> xa_dwc_pk(Len, 0, 0)
                                                end;
                                                false -> xa_dwc_pk(Len, 0, 0)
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

%% Classify a VEX/EVEX-encoded instruction of opcode map `mp` (1 = 0F, 2 = 0F38, 3 = 0F3A): the move-mask,
%% extract and BMI forms write general-purpose registers (`vv` is the decoded VEX.vvvv register).
xa_dwc_cls_vex(Len, Mp, Op, M, Rex, Pp, Vv) ->
    case ((Mp =:= 1) andalso (Op =:= 126) andalso (not (Pp =:= 2))) of
        true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, nil));
        false -> case ((Mp =:= 1) andalso ((Op =:= 80) orelse (Op =:= 197) orelse (Op =:= 215) orelse (Op =:= 147))) of
            true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), nil, Rex));
            false -> case ((Mp =:= 2) andalso (Op =:= 243)) of
                true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(Vv, nil, Rex));
                false -> case ((Mp =:= 2) andalso (Op =:= 246)) of
                    true -> xa_dwc_clobber(
                        Len,
                        (xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), nil, Rex) bor xa_dwc_dest_mask(Vv, nil, Rex))
                    );
                    false -> case ((Mp =:= 2) andalso ((Op =:= 242) orelse (Op =:= 245) orelse (Op =:= 247))) of
                        true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), nil, Rex));
                        false -> case ((Mp =:= 3) andalso (Op >= 20) andalso (Op =< 23)) of
                            true -> xa_dwc_clobber(Len, xa_dwc_rm_dest_mask(M, Rex, nil));
                            false -> case ((Mp =:= 3) andalso (Op =:= 240)) of
                                true -> xa_dwc_clobber(Len, xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), nil, Rex));
                                false -> xa_dwc_pk(Len, 0, 0)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Decode a one-byte-map instruction whose opcode is at `i` (instruction start `st`).
xa_dwc_dec_1b(S, St, I, End, Fl, Rex) ->
    Op = al_at(S, I),
    Code = al_wrap((al_at(xa_dwc_op1_tbl(), Op) - 48)),
    J = al_wrap((I + 1)),
    case ((Code band 1) =:= 0) of
        true ->
            Isz = xa_dwc_imm_size((Code bsr 1), Op, Fl, Rex, 0),
            E = al_wrap((J + Isz)),
            case (E > End) of
                true -> 0;
                false -> xa_dwc_cls_1b(S, -1, J, Isz, al_wrap((E - St)), Op, Rex)
            end;
        false ->
            Msz = xa_dwc_modrm_size(S, J, End),
            case (Msz < 0) of
                true -> 0;
                false ->
                    K = al_wrap((J + Msz)),
                    Isz_1 = xa_dwc_imm_size((Code bsr 1), Op, Fl, Rex, ((al_at(S, J) bsr 3) band 7)),
                    E_1 = al_wrap((K + Isz_1)),
                    case (E_1 > End) of
                        true -> 0;
                        false -> xa_dwc_cls_1b(S, J, K, Isz_1, al_wrap((E_1 - St)), Op, Rex)
                    end
            end
    end.

%% Decode a `0F 38` (no immediate) or `0F 3A` (imm8) instruction whose third opcode byte is at `i`.
xa_dwc_dec_0f3(S, St, I, End, Rex, Imm) ->
    Msz = xa_dwc_modrm_size(S, al_wrap((I + 1)), End),
    case ((I >= End) orelse (Msz < 0)) of
        true -> 0;
        false ->
            Op = al_at(S, I),
            J = al_wrap((I + 1)),
            M = al_at(S, J),
            E = al_wrap((al_wrap((J + Msz)) + Imm)),
            case (E > End) of
                true -> 0;
                false -> case ((Imm =:= 0) andalso ((Op =:= 240) orelse (Op =:= 241))) of
                    true -> xa_dwc_clobber(al_wrap((E - St)), xa_dwc_dest_mask(xa_dwc_mreg(M, Rex), nil, Rex));
                    false -> case ((Imm =:= 1) andalso (Op >= 20) andalso (Op =< 23)) of
                        true -> xa_dwc_clobber(al_wrap((E - St)), xa_dwc_rm_dest_mask(M, Rex, nil));
                        false -> xa_dwc_pk(al_wrap((E - St)), 0, 0)
                    end
                end
            end
    end.

%% Decode a two-byte (`0F xx`) instruction whose second opcode byte is at `i`.
xa_dwc_dec_0f(S, St, I, End, Fl, Rex) ->
    case (I >= End) of
        true -> 0;
        false ->
            Op = al_at(S, I),
            case (Op =:= 56) of
                true -> xa_dwc_dec_0f3(S, St, al_wrap((I + 1)), End, Rex, 0);
                false -> case (Op =:= 58) of
                    true -> xa_dwc_dec_0f3(S, St, al_wrap((I + 1)), End, Rex, 1);
                    false -> Code = al_wrap((al_at(xa_dwc_op2_tbl(), Op) - 48)),
                    J = al_wrap((I + 1)),
                    case ((Code band 1) =:= 0) of
                        true ->
                            Isz = xa_dwc_imm_size((Code bsr 1), Op, Fl, Rex, 0),
                            E = al_wrap((J + Isz)),
                            case (E > End) of
                                true -> 0;
                                false -> xa_dwc_cls_0f(S, J, Isz, al_wrap((E - St)), Op, 0, Rex, Fl)
                            end;
                        false ->
                            Msz = xa_dwc_modrm_size(S, J, End),
                            case (Msz < 0) of
                                true -> 0;
                                false ->
                                    K = al_wrap((J + Msz)),
                                    Isz_1 = case ((Code bsr 1) =:= 1) of
                                        true -> 1;
                                        false -> 0
                                    end,
                                    E_1 = al_wrap((K + Isz_1)),
                                    case (E_1 > End) of
                                        true -> 0;
                                        false -> xa_dwc_cls_0f(S, K, Isz_1, al_wrap((E_1 - St)), Op, al_at(S, J), Rex, Fl)
                                    end
                            end
                    end
                end
            end
    end.

%% True for a VEX/EVEX map-1 opcode that carries an imm8 (`pshuf*`/shift groups, `cmpps`, `pinsrw`, `pextrw`,
%% `shufps`).
xa_dwc_vex_imm_p(Mp, Op) ->
    ((Mp =:= 3) orelse
        ((Mp =:= 1) andalso
            (((Op >= 112) andalso (Op =< 115)) orelse
                (Op =:= 194) orelse
                (Op =:= 196) orelse
                (Op =:= 197) orelse
                (Op =:= 198)))).

%% Decode the opcode, ModRM and immediate of a VEX/EVEX instruction once its prefix bytes end at `i`.
xa_dwc_dec_vex_body(S, St, I, End, Rex, Mp, Pp, Vv) ->
    case (I >= End) of
        true -> 0;
        false ->
            Op = al_at(S, I),
            J = al_wrap((I + 1)),
            case ((Mp =:= 1) andalso (Op =:= 119)) of
                true -> xa_dwc_pk(al_wrap((J - St)), 0, 0);
                false ->
                    Msz = xa_dwc_modrm_size(S, J, End),
                    case (Msz < 0) of
                        true -> 0;
                        false ->
                            E = al_wrap((al_wrap((J + Msz)) + case al_truthy(xa_dwc_vex_imm_p(Mp, Op)) of
    true -> 1;
    false -> 0
end)),
                            case (E > End) of
                                true -> 0;
                                false -> xa_dwc_cls_vex(al_wrap((E - St)), Mp, Op, al_at(S, J), Rex, Pp, Vv)
                            end
                    end
            end
    end.

%% Decode a `C5` (2-byte VEX), `C4` (3-byte VEX) or `62` (EVEX) prefixed instruction whose escape byte is at `i`.
xa_dwc_dec_vex(S, St, I, End, B) ->
    case ((B =:= 197) andalso (al_wrap((I + 1)) < End)) of
        true -> P = al_at(S, al_wrap((I + 1))),
        xa_dwc_dec_vex_body(
            S,
            St,
            al_wrap((I + 2)),
            End,
            case (P >= 128) of
                true -> 64;
                false -> 68
            end,
            1,
            (P band 3),
            (((P bsr 3) band 15) bxor 15)
        );
        false -> case ((B =:= 196) andalso (al_wrap((I + 2)) < End)) of
            true -> P0 = al_at(S, al_wrap((I + 1))),
            P1 = al_at(S, al_wrap((I + 2))),
            Rex = (64 bor ((((P0 bsr 5) band 7) bxor 7) bor case (P1 >= 128) of
    true -> 8;
    false -> 0
end)),
            xa_dwc_dec_vex_body(
                S,
                St,
                al_wrap((I + 3)),
                End,
                Rex,
                (P0 band 31),
                (P1 band 3),
                (((P1 bsr 3) band 15) bxor 15)
            );
            false -> case ((B =:= 98) andalso (al_wrap((I + 3)) < End)) of
                true -> P0_1 = al_at(S, al_wrap((I + 1))),
                P1_1 = al_at(S, al_wrap((I + 2))),
                Rex_1 = (64 bor ((((P0_1 bsr 5) band 7) bxor 7) bor case (P1_1 >= 128) of
    true -> 8;
    false -> 0
end)),
                xa_dwc_dec_vex_body(
                    S,
                    St,
                    al_wrap((I + 4)),
                    End,
                    Rex_1,
                    (P0_1 band 7),
                    (P1_1 band 3),
                    (((P1_1 bsr 3) band 15) bxor 15)
                );
                false -> 0
            end
        end
    end.

%% True for a legacy prefix byte (lock, rep/repne, segment overrides, operand/address size).
xa_dwc_legacy_pfx_p(B) ->
    ((B =:= 102) orelse
        (B =:= 103) orelse
        (B =:= 240) orelse
        (B =:= 242) orelse
        (B =:= 243) orelse
        (B =:= 38) orelse
        (B =:= 46) orelse
        (B =:= 54) orelse
        (B =:= 62) orelse
        (B =:= 100) orelse
        (B =:= 101)).

%% Consume legacy prefixes and an optional REX byte at `i`, then dispatch on the opcode map. Prefix flags `fl`:
%% 1 = `66`, 2 = `67`, 4 = `F3`, 8 = `F2`; a legacy prefix after REX voids the REX, as the processor does.
xa_dwc_dec_pfx(S, St, I, End, Fl, Rex) ->
    case ((I >= End) orelse (al_wrap((I - St)) > 14)) of
        true -> 0;
        false ->
            B = al_at(S, I),
            case al_truthy(xa_dwc_legacy_pfx_p(B)) of
                true -> xa_dwc_dec_pfx(
                    S,
                    St,
                    al_wrap((I + 1)),
                    End,
                    (Fl bor case (B =:= 102) of
                        true -> 1;
                        false -> case (B =:= 103) of
                            true -> 2;
                            false -> case (B =:= 243) of
                                true -> 4;
                                false -> case (B =:= 242) of
                                    true -> 8;
                                    false -> 0
                                end
                            end
                        end
                    end),
                    0
                );
                false -> case ((B >= 64) andalso (B =< 79)) of
                    true -> xa_dwc_dec_pfx(S, St, al_wrap((I + 1)), End, Fl, B);
                    false -> case (B =:= 15) of
                        true -> xa_dwc_dec_0f(S, St, al_wrap((I + 1)), End, Fl, Rex);
                        false -> case ((B =:= 196) orelse (B =:= 197) orelse (B =:= 98)) of
                            true -> case (Rex =:= 0) of
                                true -> xa_dwc_dec_vex(S, St, I, End, B);
                                false -> 0
                            end;
                            false -> xa_dwc_dec_1b(S, St, I, End, Fl, Rex)
                        end
                    end
                end
            end
    end.

%% Decode the instruction at offset `i` of `s` (never reading at or past `end`) into a packed record, or 0 when the
%% bytes are not a complete instruction.
xa_dwc_decode(S, I, End) ->
    xa_dwc_dec_pfx(S, I, I, End, 0, 0).

%% Clamp a stack/frame offset field to its 18-bit range (up to 256 KiB), mapping out-of-range to -1 (unknown).
xa_dwc_st_fld(X) ->
    case ((X < -1) orelse (X > 262142)) of
        true -> -1;
        false -> X
    end.

%% Clamp a caller-rbp save-slot field to its 16-bit range (up to 64 KiB), mapping out-of-range to -1 (unknown).
xa_dwc_st_sv_fld(X) ->
    case ((X < -1) orelse (X > 65534)) of
        true -> -1;
        false -> X
    end.

%% Pack a strong frame state (`sp`: bits 0..17, `fp`: 18..35, `sv`: 36..51, `csm`: 52..57, `weak`: 58).
xa_dwc_st(Sp, Fp, Sv) ->
    al_wrap((al_wrap((al_wrap((xa_dwc_st_fld(Sp) + 1)) + al_wrap((al_wrap((xa_dwc_st_fld(Fp) + 1)) bsl 18)))) + al_wrap((al_wrap((xa_dwc_st_sv_fld(Sv) + 1)) bsl 36)))).

%% CFA - rsp of a state, or -1.
xa_dwc_st_sp(St) ->
    al_wrap(((St band 262143) - 1)).

%% CFA - rbp of a state, or -1 when rbp is not the frame pointer.
xa_dwc_st_fp(St) ->
    al_wrap((((St bsr 18) band 262143) - 1)).

%% Caller-rbp save slot of a state (0 = in rbp, -1 = lost).
xa_dwc_st_sv(St) ->
    al_wrap((((St bsr 36) band 65535) - 1)).

%% True when a state reached its block only through a call's fall-through.
xa_dwc_st_weak_p(St) ->
    (not ((St band 288230376151711744) =:= 0)).

%% State without its weak bit (the saved callee-saved bitmask stays).
xa_dwc_st_strip(St) ->
    (St band 288230376151711743).

%% 6-bit saved callee-saved register bitmask of state `st` (bits 0..4: rbx, r12..r15; bit 5: aggregate/AArch64).
xa_dwc_st_csm(St) ->
    ((St bsr 52) band 63).

%% True when any callee-saved register of the function is in its save slot.
xa_dwc_st_cs_p(St) ->
    (not (xa_dwc_st_csm(St) =:= 0)).

%% State `st` with callee-saved bitmask `m` (0..63).
xa_dwc_st_with_csm(St, M) ->
    ((St band 292733975779082239) bor al_wrap(((M band 63) bsl 52))).

%% State `st` with all callee-saved registers marked saved (`on`) or cleared.
xa_dwc_st_with_cs(St, On) ->
    xa_dwc_st_with_csm(
        St,
        case al_truthy(On) of
            true -> 63;
            false -> 0
        end
    ).

%% Weak copy of a state.
xa_dwc_st_weak(St) ->
    (St bor 288230376151711744).

%% Bit (1, 2, 4, 8, 16) for x86-64 callee-saved register `r` (rbx=3, r12..r15), or 0.
xa_dwc_cs_bit(R) ->
    case (R =:= 3) of
        true -> 1;
        false -> case ((R >= 12) andalso (R =< 15)) of
            true -> al_wrap((1 bsl (al_wrap((R - 11)) band 63)));
            false -> 0
        end
    end.

%% Function-entry state: CFA = rsp + 8 (return address on top), caller's rbp still in rbp.
xa_dwc_st_entry() ->
    xa_dwc_st(8, -1, 0).

%% State inside an established `push rbp; mov rbp, rsp` frame (continuation labels entered with that frame live).
xa_dwc_st_frame() ->
    xa_dwc_st(-1, 16, 16).

%% State after a push: the return address moves 8 bytes further from rsp; a push of rbp while it still holds the
%% caller's value saves it in the new slot.
xa_dwc_st_push(Sp, Fp, Sv, R) ->
    Sp2 = case (Sp < 0) of
        true -> -1;
        false -> al_wrap((Sp + 8))
    end,
    xa_dwc_st(
        Sp2,
        Fp,
        case ((R =:= 5) andalso (Sv =:= 0) andalso (Sp2 > 0)) of
            true -> Sp2;
            false -> Sv
        end
    ).

%% State after a pop into register `r` (16 = memory/flags): popping the caller-rbp slot into rbp restores it;
%% any other pop into rbp ends the frame pointer, and a pop into rsp loses rsp.
xa_dwc_st_pop(Sp, Fp, Sv, R) ->
    Sp2 = case ((Sp < 8) orelse (R =:= 4)) of
        true -> -1;
        false -> al_wrap((Sp - 8))
    end,
    case (not (R =:= 5)) of
        true -> xa_dwc_st(Sp2, Fp, Sv);
        false -> case ((Sp >= 8) andalso (Sv =:= Sp)) of
            true -> xa_dwc_st(Sp2, -1, 0);
            false -> xa_dwc_st(
                Sp2,
                -1,
                case (Sv =:= 0) of
                    true -> -1;
                    false -> Sv
                end
            )
        end
    end.

%% Transfer one decoded instruction `pk` over a state; a weak state stays weak, so a path that only exists if a call
%% returns (such as the jump after a call to an error trap) never overrides a real edge. `a64` selects AArch64.
xa_dwc_step(St0, Pk, A64) ->
    R = xa_dwc_step_strong(xa_dwc_st_strip(St0), Pk, A64),
    case al_truthy(xa_dwc_st_weak_p(St0)) of
        true -> xa_dwc_st_weak(R);
        false -> R
    end.

%% AArch64 frame-record push `stp x29, x30, [sp, #-n]!`: sp moves `n` bytes further from the CFA and, while x29 still
%% holds the caller's value, the pair is saved at the new top (x29 there, x30 above it).
xa_dwc_st_pair_push(Sp, Fp, Sv, N) ->
    Sp2 = case (Sp < 0) of
        true -> -1;
        false -> al_wrap((Sp + N))
    end,
    xa_dwc_st(
        Sp2,
        Fp,
        case ((Sv =:= 0) andalso (Sp2 > 0)) of
            true -> Sp2;
            false -> Sv
        end
    ).

%% AArch64 frame-record pop `ldp x29, x30, [sp], #n`: reloading the pair from its save slot restores it; any other
%% reload of x29 ends the frame pointer.
xa_dwc_st_pair_pop(Sp, Fp, Sv, N) ->
    Sp2 = case (Sp < N) of
        true -> -1;
        false -> al_wrap((Sp - N))
    end,
    case ((Sp >= N) andalso (Sv =:= Sp)) of
        true -> xa_dwc_st(Sp2, -1, 0);
        false ->
            xa_dwc_st(
                Sp2,
                -1,
                case (Sv =:= 0) of
                    true -> -1;
                    false -> Sv
                end
            )
    end.

%% AArch64 nested call-bracket pop `ldp x29, x30, [sp], #n` closing a verified `stp x29, x30, [sp, #-n]!; bl; ldp`:
%% when it closes the outermost frame push (`sv == sp`), restore as a normal epilogue pop; inside an existing frame
%% (`sv != sp`), pop `sp` back by `n` while preserving `fp` and `sv` (the pushed `x29` was restored unchanged).
xa_dwc_st_pair_pop_nested(Sp, Fp, Sv, N) ->
    Sp2 = case (Sp < N) of
        true -> -1;
        false -> al_wrap((Sp - N))
    end,
    case ((Sp >= N) andalso (Sv =:= Sp)) of
        true -> xa_dwc_st(Sp2, -1, 0);
        false -> xa_dwc_st(Sp2, Fp, Sv)
    end.

%% Transfer one decoded instruction `pk` over a strong state: the frame fields, then the saved callee-saved bitmask
%% (`k=21/25` sets all, `k=26` sets the pushed register's bit, rsp-frame `pop cs-reg` clears only that register's bit,
%% and frame teardowns clear all).
xa_dwc_step_strong(St, Pk, A64) ->
    K = xa_dwc_pk_kind(Pk),
    A = xa_dwc_pk_arg(Pk),
    R = xa_dwc_step_frame(St, Pk, A64),
    Cm = xa_dwc_st_csm(St),
    case (K =:= 26) of
        true -> xa_dwc_st_with_csm(R, (Cm bor xa_dwc_cs_bit(A)));
        false -> case ((K =:= 21) orelse (K =:= 25)) of
            true -> xa_dwc_st_with_csm(R, 63);
            false -> case ((K =:= 6) orelse
                (K =:= 7) orelse
                (K =:= 14) orelse
                (K =:= 15) orelse
                (K =:= 20) orelse
                ((K =:= 22) andalso (xa_dwc_st_sv(R) =:= 0)) orelse
                ((K =:= 2) andalso (A =:= 5))) of
                true -> xa_dwc_st_with_csm(R, 0);
                false -> case ((not al_truthy(A64)) andalso
                    (xa_dwc_st_fp(St) < 0) andalso
                    (K =:= 2) andalso
                    (not (xa_dwc_cs_bit(A) =:= 0))) of
                    true -> xa_dwc_st_with_csm(R, (Cm band al_wrap((63 - xa_dwc_cs_bit(A)))));
                    false -> xa_dwc_st_with_csm(R, Cm)
                end
            end
        end
    end.

%% Frame fields after one decoded instruction `pk`. On AArch64 a call while x30 still holds the return address
%% overwrites it, so the pair's rule is lost; kind 21 on AArch64 is a frame-slot store (sp unchanged).
xa_dwc_step_frame(St, Pk, A64) ->
    A = xa_dwc_pk_arg(Pk),
    Sp = xa_dwc_st_sp(St),
    Fp = xa_dwc_st_fp(St),
    Sv = xa_dwc_st_sv(St),
    Lost = case (Sv =:= 0) of
        true -> -1;
        false -> Sv
    end,
    case xa_dwc_pk_kind(Pk) of
        1 -> xa_dwc_st_push(Sp, Fp, Sv, A);
        21 -> case al_truthy(A64) of
            true -> St;
            false -> xa_dwc_st_push(Sp, Fp, Sv, A)
        end;
        26 -> xa_dwc_st_push(Sp, Fp, Sv, A);
        2 -> xa_dwc_st_pop(Sp, Fp, Sv, A);
        3 -> xa_dwc_st(
            case (Sp < 0) of
                true -> -1;
                false -> al_wrap((Sp + A))
            end,
            Fp,
            Sv
        );
        4 -> xa_dwc_st(
            case ((Sp < 0) orelse (Sp < A)) of
                true -> -1;
                false -> al_wrap((Sp - A))
            end,
            Fp,
            Sv
        );
        5 -> xa_dwc_st(Sp, Sp, Lost);
        6 -> xa_dwc_st(Fp, Fp, Sv);
        7 -> xa_dwc_st_pop(Fp, Fp, Sv, 5);
        13 -> xa_dwc_st(-1, Fp, Sv);
        14 -> xa_dwc_st(Sp, -1, Lost);
        15 -> xa_dwc_st(-1, -1, Lost);
        16 -> xa_dwc_st(
            case (Fp < 0) of
                true -> -1;
                false -> al_wrap((Fp - A))
            end,
            Fp,
            Sv
        );
        17 -> xa_dwc_st(
            Sp,
            case (Sp < 0) of
                true -> -1;
                false -> al_wrap((Sp - A))
            end,
            Lost
        );
        18 -> case (al_truthy(A64) andalso (Sv =:= 0)) of
            true -> xa_dwc_st(Sp, Fp, -1);
            false -> St
        end;
        19 -> xa_dwc_st_pair_push(Sp, Fp, Sv, A);
        20 -> xa_dwc_st_pair_pop(Sp, Fp, Sv, A);
        22 -> xa_dwc_st_pair_pop_nested(Sp, Fp, Sv, A);
        _ -> St
    end.

%% True for an instruction kind after which execution never falls through (return, jump, trap).
xa_dwc_path_end_p(Kind) ->
    ((Kind =:= 8) orelse (Kind =:= 9) orelse (Kind =:= 11) orelse (Kind =:= 12)).

%% Field-wise meet of two strong states: each of sp, fp and the rbp save slot survives only where both agree, so
%% two paths that differ only in a hidden rsp offset still share an rbp-based CFA.
xa_dwc_meet(A, B) ->
    Sp = xa_dwc_st_sp(A),
    Fp = xa_dwc_st_fp(A),
    Sv = xa_dwc_st_sv(A),
    xa_dwc_st_with_csm(
        xa_dwc_st(
            case (Sp =:= xa_dwc_st_sp(B)) of
                true -> Sp;
                false -> -1
            end,
            case (Fp =:= xa_dwc_st_fp(B)) of
                true -> Fp;
                false -> -1
            end,
            case (Sv =:= xa_dwc_st_sv(B)) of
                true -> Sv;
                false -> -1
            end
        ),
        (xa_dwc_st_csm(A) band xa_dwc_st_csm(B))
    ).

%% Join an incoming state into a block's state (-1 = none yet): a weak state never overrides a strong one, a strong
%% one replaces a weak one, and two states of equal strength meet field-wise.
xa_dwc_merge(Old, New) ->
    Ow = xa_dwc_st_weak_p(Old),
    Nw = xa_dwc_st_weak_p(New),
    case (Old < 0) of
        true -> New;
        false -> case (al_truthy(Nw) andalso (not al_truthy(Ow))) of
            true -> Old;
            false -> case (al_truthy(Ow) andalso (not al_truthy(Nw))) of
                true -> New;
                false -> case al_truthy(Ow) of
                    true -> xa_dwc_st_weak(xa_dwc_meet(xa_dwc_st_strip(Old), xa_dwc_st_strip(New)));
                    false -> xa_dwc_meet(Old, New)
                end
            end
        end
    end.

%% Decode `[i, end)` of `s`, collecting the non-plain instructions as reversed `(rel . pk)` events (offsets
%% relative to `base`). Returns `(ok . events)`: ok is false when a byte sequence does not decode or the last
%% instruction overruns `end`.
xa_dwc_fn_decode(S, I, End, Base, Evs, A64) ->
    case (I >= End) of
        true -> al_cons((I =:= End), Evs);
        false ->
            Pk = case al_truthy(A64) of
                true -> xa_dwa_decode(S, I, End);
                false -> xa_dwc_decode(S, I, End)
            end,
            case (Pk =:= 0) of
                true -> al_cons(nil, Evs);
                false ->
                    xa_dwc_fn_decode(
                        S,
                        al_wrap((I + xa_dwc_pk_len(Pk))),
                        End,
                        Base,
                        case (xa_dwc_pk_kind(Pk) =:= 0) of
                            true -> Evs;
                            false -> al_cons(al_cons(al_wrap((I - Base)), Pk), Evs)
                        end,
                        A64
                    )
            end
    end.

%% True when every offset of the ascending list `tgts` (relative to `base`) is the start of an instruction of
%% `[i, end)`: re-decodes the function, so a branch into the middle of an instruction (a desynchronised decode)
%% is caught.
xa_dwc_fn_check_targets(S, I, End, Base, Tgts, A64) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> true;
        false -> case (al_car(Tgts) < al_wrap((I - Base))) of
            true -> nil;
            false -> case (al_car(Tgts) =:= al_wrap((I - Base))) of
                true -> xa_dwc_fn_check_targets(S, I, End, Base, al_cdr(Tgts), A64);
                false -> case (I >= End) of
                    true -> nil;
                    false -> Pk = case al_truthy(A64) of
                        true -> xa_dwa_decode(S, I, End);
                        false -> xa_dwc_decode(S, I, End)
                    end,
                    case (Pk =:= 0) of
                        true -> nil;
                        false -> xa_dwc_fn_check_targets(S, al_wrap((I + xa_dwc_pk_len(Pk))), End, Base, Tgts, A64)
                    end
                end
            end
        end
    end.

%% Internal target of a jump, conditional jump or direct call event, or -1 for any other event or a target outside
%% `[0, fnlen)`. A call with displacement 0 (or -4 on AArch64, where unrelocated `bl`/`b` has imm26 = 0) is an
%% unrelocated reference to another section or symbol in an object file, never a local subroutine.
xa_dwc_ev_target(Ev, Fnlen, A64) ->
    K = xa_dwc_pk_kind(al_cdr(Ev)),
    A = xa_dwc_pk_arg(al_cdr(Ev)),
    case (((K =:= 9) andalso (not (al_truthy(A64) andalso (A =:= -4)))) orelse
        (K =:= 10) orelse
        ((K =:= 18) andalso (not (A =:= 0)) andalso (not (al_truthy(A64) andalso (A =:= -4))))) of
        true ->
            T2 = al_wrap((al_wrap((al_car(Ev) + xa_dwc_pk_len(al_cdr(Ev)))) + A)),
            case ((T2 >= 0) andalso (T2 < Fnlen)) of
                true -> T2;
                false -> -1
            end;
        false -> -1
    end.

%% Internal targets of the (forward) events, unsorted.
xa_dwc_fn_targets(Evs, Fnlen, Acc, A64) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Acc;
        false ->
            Tg = xa_dwc_ev_target(al_car(Evs), Fnlen, A64),
            xa_dwc_fn_targets(
                al_cdr(Evs),
                Fnlen,
                case (Tg < 0) of
                    true -> Acc;
                    false -> al_cons(Tg, Acc)
                end,
                A64
            )
    end.

%% Ascending block-start offsets contributed by the (forward) events: each event and the instruction after it.
xa_dwc_ev_points(Evs, Fnlen, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ev = al_car(Evs),
            Nxt = al_wrap((al_car(Ev) + xa_dwc_pk_len(al_cdr(Ev)))),
            xa_dwc_ev_points(
                al_cdr(Evs),
                Fnlen,
                case (Nxt < Fnlen) of
                    true -> [Nxt | al_cons(al_car(Ev), Acc)];
                    false -> al_cons(al_car(Ev), Acc)
                end
            )
    end.

%% Merge two ascending integer lists onto a reversed accumulator, returning the merged ascending list.
xa_dwc_merge_asc(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_dwc_rev_onto(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_dwc_rev_onto(Acc, A);
            false -> case (al_car(B) < al_car(A)) of
                true -> xa_dwc_merge_asc(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xa_dwc_merge_asc(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Prepend the reverse of `rev` onto `tail`.
xa_dwc_rev_onto(Rev, Tail) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Tail;
        false -> xa_dwc_rev_onto(al_cdr(Rev), al_cons(al_car(Rev), Tail))
    end.

%% One pairwise merge pass over a list of ascending runs.
xa_dwc_merge_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_dwc_merge_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_dwc_merge_asc(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Merge passes until one run remains.
xa_dwc_merge_runs(Runs) ->
    case al_null(al_cdr(Runs)) of
        true -> al_car(Runs);
        false -> xa_dwc_merge_runs(xa_dwc_merge_pass(Runs, nil))
    end.

%% Split an integer list into ascending runs (one element each when out of order), in order.
xa_dwc_runs(Xs, Cur, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(case (Cur =:= nil orelse Cur =:= []) of
    true -> Acc;
    false -> al_cons(lists:reverse(Cur), Acc)
end);
        false -> case ((Cur =:= nil orelse Cur =:= []) orelse (al_car(Xs) >= al_car(Cur))) of
            true -> xa_dwc_runs(al_cdr(Xs), al_cons(al_car(Xs), Cur), Acc);
            false -> xa_dwc_runs(al_cdr(Xs), [al_car(Xs)], al_cons(lists:reverse(Cur), Acc))
        end
    end.

%% Ascending merge sort of an integer list (bottom-up over natural runs, tail-recursive throughout).
xa_dwc_isort(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xa_dwc_merge_runs(xa_dwc_runs(Xs, nil, nil))
    end.

%% Drop adjacent duplicates of an ascending integer list.
xa_dwc_dedup(Xs, Prev, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= Prev) of
            true -> xa_dwc_dedup(al_cdr(Xs), Prev, Acc);
            false -> xa_dwc_dedup(al_cdr(Xs), al_car(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Join a block's fall-through state `cur` (-1 after a path end) with the state branches recorded for it (`pd`,
%% or nil); -1 when neither exists.
xa_dwc_join_in(Cur, Pd) ->
    case ((Cur < 0) andalso (Pd =:= nil orelse Pd =:= [])) of
        true -> -1;
        false -> case (Cur < 0) of
            true -> Pd;
            false -> case (Pd =:= nil orelse Pd =:= []) of
                true -> Cur;
                false -> xa_dwc_merge(Cur, Pd)
            end
        end
    end.

%% Record the state flowing along an event's internal edge into `pending` (target -> joined state); returns
%% `(pending . changed-behind)`, where changed-behind is true when a target at or before `p` (already visited in
%% this sweep) received new information. An internal call's edge carries the callee's entry state, x86-64's
%% (return address pushed) or AArch64's (`a64`: return address in x30, nothing pushed).
xa_dwc_record_edge(Pending, Ev, Fnlen, P, Out, A64) ->
    Tg = xa_dwc_ev_target(Ev, Fnlen, A64),
    case (Tg < 0) of
        true -> [Pending];
        false ->
            St = case (xa_dwc_pk_kind(al_cdr(Ev)) =:= 18) of
                true ->
                    case al_truthy(A64) of
                        true -> xa_dwc_st_entry_a64();
                        false -> xa_dwc_st_entry()
                    end;
                false -> Out
            end,
            Old = maps:get(Tg, Pending, nil),
            Nw = case (Old =:= nil orelse Old =:= []) of
                true -> St;
                false -> xa_dwc_merge(Old, St)
            end,
            case ((not (Old =:= nil orelse Old =:= [])) andalso (Old =:= Nw)) of
                true -> [Pending];
                false -> al_cons(al_put(Pending, Tg, Nw), (Tg =< P))
            end
    end.

%% Stack depth (bytes below the CFA) right after an instruction that overwrites rsp from another register (such as
%% `mov %r10,%rsp` restoring a saved stack pointer), recovered from the stack arithmetic that follows on the way to
%% a return or an external tail jump, where the depth must be 8. `evs` are the events after the overwrite, `all`
%% every event of the function, `d` the depth change so far and `fuel` an event budget shared by all paths. Internal
%% jumps are followed, both arms of a conditional jump are explored (any path that reaches a return fixes the depth
%% at the shared start; paths that disagree give -1), and calls keep the depth. -1 when nothing decides it.
xa_dwc_sp_lookahead(Evs, All, Fnlen, D, Fuel) ->
    xa_dwc_sp_walk([al_cons(Evs, D)], All, Fnlen, Fuel, -1).

%% Worklist walk of `xa-dwc-sp-lookahead`: `work` holds `(events . depth-change)` paths, `res` the depth found so far
%% (-1 none yet, -2 two paths disagree).
xa_dwc_sp_walk(Work, All, Fnlen, Fuel, Res) ->
    case (Res =:= -2) of
        true -> -1;
        false -> case ((Work =:= nil orelse Work =:= []) orelse (Fuel =< 0)) of
            true -> case (Res < 0) of
                true -> -1;
                false -> Res
            end;
            false -> case al_null(al_car(al_car(Work))) of
                true -> xa_dwc_sp_walk(al_cdr(Work), All, Fnlen, al_wrap((Fuel - 1)), Res);
                false -> Es = al_car(al_car(Work)),
                D = al_cdr(al_car(Work)),
                Rest = al_cdr(Work),
                Pk = al_cdr(al_car(Es)),
                K = xa_dwc_pk_kind(Pk),
                A = xa_dwc_pk_arg(Pk),
                Tg = xa_dwc_ev_target(al_car(Es), Fnlen, nil),
                F = al_wrap((Fuel - 1)),
                case ((K =:= 1) orelse (K =:= 21) orelse (K =:= 26)) of
                    true -> xa_dwc_sp_walk(al_cons(al_cons(al_cdr(Es), al_wrap((D + 8))), Rest), All, Fnlen, F, Res);
                    false -> case (K =:= 2) of
                        true -> xa_dwc_sp_walk(al_cons(al_cons(al_cdr(Es), al_wrap((D - 8))), Rest), All, Fnlen, F, Res);
                        false -> case (K =:= 3) of
                            true -> xa_dwc_sp_walk(al_cons(al_cons(al_cdr(Es), al_wrap((D + A))), Rest), All, Fnlen, F, Res);
                            false -> case (K =:= 4) of
                                true -> xa_dwc_sp_walk(al_cons(al_cons(al_cdr(Es), al_wrap((D - A))), Rest), All, Fnlen, F, Res);
                                false -> case ((K =:= 18) orelse (K =:= 23) orelse (K =:= 25)) of
                                    true -> xa_dwc_sp_walk(al_cons(al_cons(al_cdr(Es), D), Rest), All, Fnlen, F, Res);
                                    false -> case ((K =:= 8) orelse ((K =:= 9) andalso (Tg < 0))) of
                                        true -> xa_dwc_sp_walk(
                                            Rest,
                                            All,
                                            Fnlen,
                                            F,
                                            xa_dwc_sp_merge(
                                                Res,
                                                case (al_wrap((8 - D)) >= 8) of
                                                    true -> al_wrap((8 - D));
                                                    false -> -1
                                                end
                                            )
                                        );
                                        false -> case (K =:= 9) of
                                            true -> xa_dwc_sp_walk(al_cons(al_cons(xa_dwc_evs_from(All, Tg), D), Rest), All, Fnlen, F, Res);
                                            false -> case (K =:= 10) of
                                                true -> xa_dwc_sp_walk(
                                                    al_cons(al_cons(al_cdr(Es), D), case (Tg < 0) of
                                                        true -> Rest;
                                                        false -> al_cons(al_cons(xa_dwc_evs_from(All, Tg), D), Rest)
                                                    end),
                                                    All,
                                                    Fnlen,
                                                    F,
                                                    Res
                                                );
                                                false -> xa_dwc_sp_walk(Rest, All, Fnlen, F, Res)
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

%% Fold one path's depth `v` (-1 when the path decided nothing) into the walk result `res`.
xa_dwc_sp_merge(Res, V) ->
    case (V < 0) of
        true -> Res;
        false -> case (Res =:= -1) of
            true -> V;
            false -> case (Res =:= V) of
                true -> Res;
                false -> -2
            end
        end
    end.

%% The events of `all` from code offset `t2` on (the first event at or after it, and the rest).
xa_dwc_evs_from(All, T2) ->
    case (All =:= nil orelse All =:= []) of
        true -> nil;
        false -> case (al_car(al_car(All)) >= T2) of
            true -> All;
            false -> xa_dwc_evs_from(al_cdr(All), T2)
        end
    end.

%% State after event `pk` of kind `kind` from state `in`: `xa-dwc-step`, except that an x86-64 rsp overwrite whose
%% depth `xa-dwc-sp-lookahead` recovers from the following events `rest` (of the function's events `all`) keeps a
%% known stack depth (weakness preserved).
xa_dwc_step_ev(In, Pk, Kind, Rest, All, Fnlen, A64) ->
    Out = xa_dwc_step(In, Pk, A64),
    case (al_truthy(A64) orelse (not (Kind =:= 13))) of
        true -> Out;
        false ->
            V = xa_dwc_sp_lookahead(Rest, All, Fnlen, 0, 64),
            case (V < 0) of
                true -> Out;
                false -> case al_truthy(xa_dwc_st_weak_p(Out)) of
                    true -> xa_dwc_st_weak(xa_dwc_st(V, xa_dwc_st_fp(Out), xa_dwc_st_sv(Out)));
                    false -> xa_dwc_st(V, xa_dwc_st_fp(Out), xa_dwc_st_sv(Out))
                end
            end
    end.

%% The fallback state for blocks no edge reaches, updated from the state `in` entering a block: the latest strong
%% frame-pointer state, or the first weak one while no frame-pointer state is known (code after a call that runs
%% before the frame is built, such as `rt_lib_enter` in the `export-c` wrappers, is all weak). A state whose
%% callee-saved registers are back in place (an epilogue between `mov %rbp,%rsp` and `pop %rbp`) never replaces one
%% that has them saved: blocks entered only by an indirect jump (`case` jump-table arms) run inside the frame body.
xa_dwc_body_next(In, Body) ->
    case (xa_dwc_st_fp(In) < 0) of
        true -> Body;
        false -> case (al_truthy(xa_dwc_st_cs_p(Body)) andalso (not al_truthy(xa_dwc_st_cs_p(In)))) of
            true -> Body;
            false -> case (not al_truthy(xa_dwc_st_weak_p(In))) of
                true -> xa_dwc_st_strip(In);
                false -> case (xa_dwc_st_fp(Body) < 0) of
                    true -> xa_dwc_st_strip(In);
                    false -> Body
                end
            end
        end
    end.

%% Prune any x86-64 rsp-frame callee-saved bit whose save slot lies below the current stack pointer (`slot > sp`).
xa_dwc_prune_csm_loop(Cs, Sp, Cm) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Cm =:= 0)) of
        true -> Cm;
        false ->
            E = al_car(Cs),
            B = xa_dwc_cs_bit(al_car(E)),
            xa_dwc_prune_csm_loop(
                al_cdr(Cs),
                Sp,
                case ((not (B =:= 0)) andalso (al_cdr(E) > Sp)) of
                    true -> (Cm band al_wrap((63 - B)));
                    false -> Cm
                end
            )
    end.

xa_dwc_prune_csm(St, Cs) ->
    Cm = xa_dwc_st_csm(St),
    case ((Cm =:= 0) orelse (Cs =:= nil orelse Cs =:= [])) of
        true -> St;
        false -> xa_dwc_st_with_csm(St, xa_dwc_prune_csm_loop(Cs, xa_dwc_st_sp(St), Cm))
    end.

%% One forward sweep over the ascending block starts `pts`, consuming the (forward) events in step. Each block's
%% state joins its fall-through and the edges recorded so far; a block with neither (entered only through an
%% indirect jump, such as a catch handler, or dead) gets the fallback frame-pointer state of `xa-dwc-body-next`,
%% weakly. Rows for every change of the visible rule are pushed onto `ops`. Returns `#(ops pending changed)`;
%% changed means a backward edge brought new information.
xa_dwc_sweep(Pts, Evs, All, Pending, Fnlen, Cur, Prev, Loc, Body, Changed, Ops, A64, Cs) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> al_vec([Ops, Pending, Changed]);
        false ->
            P = al_car(Pts),
            In0 = xa_dwc_join_in(Cur, maps:get(P, Pending, nil)),
            In = case (In0 < 0) of
                true -> xa_dwc_st_weak(Body);
                false -> In0
            end,
            Rule = xa_dwc_rule(In),
            Moved = (not (Rule =:= Prev)),
            Ops2 = case al_truthy(Moved) of
                true ->
                    xa_dwc_emit_rule(
                        Prev,
                        Rule,
                        xa_dwc_emit_advance(
                            case al_truthy(A64) of
                                true -> (al_wrap((P - Loc)) bsr 2);
                                false -> al_wrap((P - Loc))
                            end,
                            Ops
                        ),
                        A64,
                        Cs
                    );
                false -> Ops
            end,
            Body2 = xa_dwc_body_next(In, Body),
            case (not ((is_list(Evs) andalso Evs =/= []) andalso (al_car(al_car(Evs)) =:= P))) of
                true ->
                    xa_dwc_sweep(
                        al_cdr(Pts),
                        Evs,
                        All,
                        Pending,
                        Fnlen,
                        In,
                        Rule,
                        case al_truthy(Moved) of
                            true -> P;
                            false -> Loc
                        end,
                        Body2,
                        Changed,
                        Ops2,
                        A64,
                        Cs
                    );
                false ->
                    Pk = al_cdr(al_car(Evs)),
                    Kind = xa_dwc_pk_kind(Pk),
                    Out0 = xa_dwc_step_ev(In, Pk, Kind, al_cdr(Evs), All, Fnlen, A64),
                    Out = case ((not al_truthy(A64)) andalso (xa_dwc_st_fp(Out0) < 0)) of
                        true -> xa_dwc_prune_csm(Out0, Cs);
                        false -> Out0
                    end,
                    Rec = xa_dwc_record_edge(Pending, al_car(Evs), Fnlen, P, Out, A64),
                    Cur2 = case al_truthy(xa_dwc_path_end_p(Kind)) of
                        true -> -1;
                        false -> case (Kind =:= 18) of
                            true -> xa_dwc_st_weak(Out);
                            false -> Out
                        end
                    end,
                    xa_dwc_sweep(
                        al_cdr(Pts),
                        al_cdr(Evs),
                        All,
                        al_car(Rec),
                        Fnlen,
                        Cur2,
                        Rule,
                        case al_truthy(Moved) of
                            true -> P;
                            false -> Loc
                        end,
                        Body2,
                        case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Rec) end,
                        Ops2,
                        A64,
                        Cs
                    )
            end
    end.

%% Sweep until no backward edge changes a state (at most `left` more times); returns the reversed call-frame
%% instructions (a single nop when the rule never changes), or nil when the states do not settle.
xa_dwc_sweep_fix(Pts, Evs, Pending, Fnlen, Seed, Left, A64, Cs) ->
    R = xa_dwc_sweep(
        Pts,
        Evs,
        Evs,
        Pending,
        Fnlen,
        Seed,
        xa_dwc_rule_entry(A64),
        0,
        xa_dwc_st_strip(Seed),
        nil,
        nil,
        A64,
        Cs
    ),
    case (not al_truthy(al_at(R, 2))) of
        true -> case al_null(al_at(R, 0)) of
            true -> [0];
            false -> al_at(R, 0)
        end;
        false -> case (Left =< 0) of
            true -> nil;
            false -> xa_dwc_sweep_fix(Pts, Evs, al_at(R, 1), Fnlen, Seed, al_wrap((Left - 1)), A64, Cs)
        end
    end.

%% Reversed call-frame instructions of the function `[off, off+fnlen)` of `s` from entry state `seed`, or nil when
%% its decode is not trustworthy (undecodable bytes, an overrun of its end, or a branch into an instruction).
xa_dwc_fn_rows(S, Off, Fnlen, Seed, A64) ->
    Dec = xa_dwc_fn_decode(S, Off, al_wrap((Off + Fnlen)), Off, nil, A64),
    Evs0 = lists:reverse(al_cdr(Dec)),
    Tgts = case al_truthy(al_car(Dec)) of
        true -> xa_dwc_dedup(xa_dwc_isort(xa_dwc_fn_targets(Evs0, Fnlen, nil, A64)), -1, nil);
        false -> nil
    end,
    Evs1 = case (al_truthy(A64) andalso al_truthy(al_car(Dec))) of
        true -> xa_dwa_mark_call_brackets(Evs0, Fnlen, Tgts, nil);
        false -> Evs0
    end,
    Csr = case (not al_truthy(al_car(Dec))) of
        true -> nil;
        false -> case al_truthy(A64) of
            true -> case (Seed =:= xa_dwc_st_entry_a64()) of
                true -> xa_dwa_cs_scan(S, Off, Fnlen, Evs1, Tgts);
                false -> nil
            end;
            false -> case (Seed =:= xa_dwc_st_entry()) of
                true -> xa_dwc_cs_scan_checked(S, Off, Fnlen, Evs1, Tgts);
                false -> nil
            end
        end
    end,
    Evs = case (Csr =:= nil orelse Csr =:= []) of
        true -> Evs1;
        false -> case al_truthy(A64) of
            true -> xa_dwa_cs_mark(Evs1, al_cdr(Csr), nil);
            false -> xa_dwc_cs_mark(Evs1, al_cdr(Csr), nil)
        end
    end,
    case ((not al_truthy(al_car(Dec))) orelse
        (not al_truthy(xa_dwc_fn_check_targets(S, Off, al_wrap((Off + Fnlen)), Off, Tgts, A64)))) of
        true -> nil;
        false ->
            Pts = xa_dwc_dedup(xa_dwc_merge_asc(al_cons(0, xa_dwc_ev_points(Evs, Fnlen, nil)), Tgts, nil), -1, nil),
            xa_dwc_sweep_fix(
                Pts,
                Evs,
                #{},
                Fnlen,
                Seed,
                8,
                A64,
                case (Csr =:= nil orelse Csr =:= []) of
                    true -> nil;
                    false -> al_car(Csr)
                end
            )
    end.

%% True for a register a prologue push may save: rbx (3) or r12-r15.
xa_dwc_cs_reg_p(R) ->
    ((R =:= 3) orelse ((R >= 12) andalso (R =< 15))).

%% True when `evs` contains any rbp-frame instruction (`push rbp`, `mov rbp, rsp`, `lea rbp, [rsp+d]`).
xa_dwc_evs_has_rbp_p(Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> nil;
        false ->
            Pk = al_cdr(al_car(Evs)),
            K = xa_dwc_pk_kind(Pk),
            case (((K =:= 1) andalso (xa_dwc_pk_arg(Pk) =:= 5)) orelse (K =:= 5) orelse (K =:= 17)) of
                true -> true;
                false -> xa_dwc_evs_has_rbp_p(al_cdr(Evs))
            end
    end.

%% Tag returned by `xa-dwc-cs-scan-acc` for completed `phase`: `'rsp` for frameless rsp push/pop (`phase == 6`),
%% `t` for raw-frame `mov [rbp-d], reg` saves (`phase` 4..5), `nil` for rbp push saves (`phase` 3).
xa_dwc_cs_phase_tag(Phase) ->
    case (Phase =:= 6) of
        true -> rsp;
        false -> case (Phase >= 4) of
            true -> true;
            false -> nil
        end
    end.

%% Scan the leading events of a function for the frame prologue: `phase` 0 before `push rbp`, 1 after it, 2 after
%% `mov rbp, rsp` (no header push yet), 3 after the optional slot-count/header push or among register pushes, 4 among
%% raw-frame `mov [rbp-d], reg` saves without a header push (`slot >= 24`), 5 after a header push (`slot >= 32`,
%% never `[rbp-8]`), 6 among a frameless rsp-based compacted prologue's distinct `push cs-reg` saves; `sp` = CFA - rsp
%% after the previous event, `end` = offset just past it (-1 before the prologue), `acc` the reversed
%% `#(dwarf-reg slot offset)` saves, `tgts` the internal branch targets. Returns `(tag . acc)` or nil.
xa_dwc_cs_scan_acc(Evs, Phase, Sp, End, Acc, Tgts) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> al_cons(xa_dwc_cs_phase_tag(Phase), Acc)
            end;
        false ->
            Ev = al_car(Evs),
            K = xa_dwc_pk_kind(al_cdr(Ev)),
            A = xa_dwc_pk_arg(al_cdr(Ev)),
            Adj = (al_car(Ev) =:= End),
            Nend = al_wrap((al_car(Ev) + xa_dwc_pk_len(al_cdr(Ev)))),
            case ((Phase =:= 0) andalso ((K =:= 10) orelse (K =:= 23))) of
                true -> xa_dwc_cs_scan_acc(al_cdr(Evs), 0, 8, -1, nil, Tgts);
                false -> case ((Phase =:= 0) andalso (K =:= 1) andalso (A =:= 5)) of
                    true -> xa_dwc_cs_scan_acc(al_cdr(Evs), 1, 16, Nend, nil, Tgts);
                    false -> case ((Phase =:= 0) andalso
                        (K =:= 1) andalso
                        al_truthy(xa_dwc_cs_reg_p(A)) andalso
                        ((al_car(Ev) =:= 0) orelse (not al_truthy(xa_dwc_cs_target_in_p(Tgts, al_car(Ev))))) andalso
                        (not al_truthy(xa_dwc_evs_has_rbp_p(al_cdr(Evs))))) of
                        true -> xa_dwc_cs_scan_acc(al_cdr(Evs), 6, 16, Nend, [al_vec([A, 16, al_car(Ev)])], Tgts);
                        false -> case (Phase =:= 0) of
                            true -> nil;
                            false -> case (not al_truthy(Adj)) of
                                true -> case (Acc =:= nil orelse Acc =:= []) of
                                    true -> nil;
                                    false -> al_cons(xa_dwc_cs_phase_tag(Phase), Acc)
                                end;
                                false -> case al_truthy(xa_dwc_cs_target_in_p(Tgts, al_car(Ev))) of
                                    true -> case ((Phase >= 4) andalso (Phase =< 5)) of
                                        true -> case (Acc =:= nil orelse Acc =:= []) of
                                            true -> nil;
                                            false -> al_cons(true, Acc)
                                        end;
                                        false -> case al_truthy(xa_dwc_cs_consumes_p(Phase, K, A, Sp, Acc)) of
                                            true -> nil;
                                            false -> case (Acc =:= nil orelse Acc =:= []) of
                                                true -> nil;
                                                false -> al_cons(xa_dwc_cs_phase_tag(Phase), Acc)
                                            end
                                        end
                                    end;
                                    false -> case ((Phase =:= 1) andalso (K =:= 5)) of
                                        true -> xa_dwc_cs_scan_acc(al_cdr(Evs), 2, Sp, Nend, nil, Tgts);
                                        false -> case ((Phase =:= 2) andalso (K =:= 1) andalso (A =:= 16)) of
                                            true -> xa_dwc_cs_scan_acc(al_cdr(Evs), 3, al_wrap((Sp + 8)), Nend, nil, Tgts);
                                            false -> case ((Phase >= 2) andalso (Phase =< 3) andalso (K =:= 1) andalso al_truthy(xa_dwc_cs_reg_p(A))) of
                                                true -> xa_dwc_cs_scan_acc(
                                                    al_cdr(Evs),
                                                    3,
                                                    al_wrap((Sp + 8)),
                                                    Nend,
                                                    al_cons(al_vec([A, al_wrap((Sp + 8)), al_car(Ev)]), Acc),
                                                    Tgts
                                                );
                                                false -> case ((Phase >= 2) andalso (Phase =< 3) andalso (K =:= 3) andalso (Acc =:= nil orelse Acc =:= [])) of
                                                    true -> xa_dwc_cs_scan_acc(
                                                        al_cdr(Evs),
                                                        case (Phase =:= 3) of
                                                            true -> 5;
                                                            false -> 4
                                                        end,
                                                        al_wrap((Sp + A)),
                                                        Nend,
                                                        nil,
                                                        Tgts
                                                    );
                                                    false -> case ((Phase >= 4) andalso
                                                        (Phase =< 5) andalso
                                                        (K =:= 23) andalso
                                                        al_truthy(begin
                                                            Slot = al_wrap((16 + (A bsr 5))),
                                                            R = (A band 31),
                                                            ((Slot >= case (Phase =:= 5) of
                                                                    true -> 32;
                                                                    false -> 24
                                                                end) andalso
                                                                (Slot =< Sp) andalso
                                                                (not al_truthy(xa_dwc_cs_has_reg_p(Acc, R))) andalso
                                                                (not al_truthy(xa_dwc_cs_has_slot_p(Acc, Slot))))
                                                        end)) of
                                                        true -> xa_dwc_cs_scan_acc(
                                                            al_cdr(Evs),
                                                            Phase,
                                                            Sp,
                                                            Nend,
                                                            al_cons(al_vec([(A band 31), al_wrap((16 + (A bsr 5))), al_car(Ev)]), Acc),
                                                            Tgts
                                                        );
                                                        false -> case ((Phase =:= 6) andalso
                                                            (K =:= 1) andalso
                                                            al_truthy(xa_dwc_cs_reg_p(A)) andalso
                                                            (not al_truthy(xa_dwc_cs_has_reg_p(Acc, A)))) of
                                                            true -> xa_dwc_cs_scan_acc(
                                                                al_cdr(Evs),
                                                                6,
                                                                al_wrap((Sp + 8)),
                                                                Nend,
                                                                al_cons(al_vec([A, al_wrap((Sp + 8)), al_car(Ev)]), Acc),
                                                                Tgts
                                                            );
                                                            false -> case (Acc =:= nil orelse Acc =:= []) of
                                                                true -> nil;
                                                                false -> al_cons(xa_dwc_cs_phase_tag(Phase), Acc)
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

%% Scan the leading events of a function for its callee-saved prologue; returns `(saves . mark-spec)` or nil.
xa_dwc_cs_scan(Evs, Phase, Sp, End, Acc, Tgts) ->
    R = xa_dwc_cs_scan_acc(Evs, Phase, Sp, End, Acc, Tgts),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> case (al_car(R) =:= rsp) of
            true -> xa_dwc_cs_result_rsp(al_cdr(R));
            false -> xa_dwc_cs_result(al_cdr(R))
        end
    end.

%% Scan the prologue of `[off, off+fnlen)` and, for raw-frame `mov [rbp-d], reg` saves, drop any trailing candidate
%% whose `[rbp-d]` slot is written or address-taken later in the body (such as `l.cpu.has`'s `tmp0` scratch save).
xa_dwc_cs_scan_checked(S, Off, Fnlen, Evs, Tgts) ->
    R = xa_dwc_cs_scan_acc(Evs, 0, 0, -1, nil, Tgts),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> case (al_car(R) =:= rsp) of
            true -> xa_dwc_cs_result_rsp(al_cdr(R));
            false -> case (not al_truthy(al_car(R))) of
                true -> xa_dwc_cs_result(al_cdr(R));
                false -> Acc = al_cdr(R),
                LastOff = al_at(al_car(Acc), 2),
                Pk = xa_dwc_decode(S, al_wrap((Off + LastOff)), al_wrap((Off + Fnlen))),
                Start = al_wrap((al_wrap((Off + LastOff)) + xa_dwc_pk_len(Pk))),
                Saves = xa_dwc_cs_saves(Acc, nil),
                Bad = xa_dwc_cs_raw_clobbers(S, Start, al_wrap((Off + Fnlen)), Saves, 0, nil),
                case (Bad =:= all) of
                    true -> nil;
                    false -> xa_dwc_cs_result(xa_dwc_cs_keep_clean(lists:reverse(Acc), Bad, nil))
                end
            end
        end
    end.

%% True when `saves` (`(reg . slot)` list) contains the exact `(r . slot)` pair.
xa_dwc_cs_match_save_p(Saves, R, Slot) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Saves)) =:= R) andalso (al_cdr(al_car(Saves)) =:= Slot)) of
            true -> true;
            false -> xa_dwc_cs_match_save_p(al_cdr(Saves), R, Slot)
        end
    end.

%% True when a write/lea covering `[disp, disp+w)` relative to `rbp` overlaps CFA slot `slot` (`[rbp-(slot-16), +8)`).
xa_dwc_cs_slot_hit_p(Slot, Disp, W) ->
    Lo = al_wrap((16 - Slot)),
    ((Disp < al_wrap((Lo + 8))) andalso (al_wrap((Disp + W)) > Lo)).

%% True when any `(disp . w)` entry in `bad` overlaps CFA slot `slot`.
xa_dwc_cs_slot_clob_p(Slot, Bad) ->
    case (Bad =:= nil orelse Bad =:= []) of
        true -> nil;
        false -> case al_truthy(xa_dwc_cs_slot_hit_p(Slot, al_car(al_car(Bad)), al_cdr(al_car(Bad)))) of
            true -> true;
            false -> xa_dwc_cs_slot_clob_p(Slot, al_cdr(Bad))
        end
    end.

%% Keep the longest forward prefix of raw-frame save records `fwd` whose slots are never clobbered in `bad`, returned
%% reversed (matching `xa-dwc-cs-result`).
xa_dwc_cs_keep_clean(Fwd, Bad, Acc) ->
    case (Fwd =:= nil orelse Fwd =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_dwc_cs_slot_clob_p(al_at(al_car(Fwd), 1), Bad)) of
            true -> Acc;
            false -> xa_dwc_cs_keep_clean(al_cdr(Fwd), Bad, al_cons(al_car(Fwd), Acc))
        end
    end.

%% True when the ModRM memory operand at `j` is SIB-indexed with base `rbp` (`mod` 1 or 2, `rm=4`, `base=5`, no REX.B).
xa_dwc_mem_rbp_sib_p(S, J, Rex, End) ->
    M = al_at(S, J),
    Md = (M bsr 6),
    (((Md =:= 1) orelse (Md =:= 2)) andalso
        ((M band 7) =:= 4) andalso
        ((Rex band 1) =:= 0) andalso
        (al_wrap((J + 1)) < End) andalso
        ((al_at(S, al_wrap((J + 1))) band 7) =:= 5)).

%% Classify the `[rbp + disp]` write/lea range of a memory ModRM at `j` of width `w`: `(disp . w)`, `'all` for an
%% indexed `rbp` SIB write, or nil when the operand does not address `rbp`.
xa_dwc_rbp_wr_modrm(S, J, Rex, End, W) ->
    case ((W =< 0) orelse (J >= End) orelse ((al_at(S, J) bsr 6) =:= 3)) of
        true -> nil;
        false -> case al_truthy(xa_dwc_mem_rbp_p(S, J, Rex)) of
            true -> al_cons(xa_dwc_mem_disp(S, J), W);
            false -> case al_truthy(xa_dwc_mem_rbp_sib_p(S, J, Rex, End)) of
                true -> all;
                false -> nil
            end
        end
    end.

%% Write width (bytes) of a 1-byte opcode `op` whose ModRM reg field is `reg` when writing to memory (or `lea`), else 0.
xa_dwc_wr_w_1b(Op, Reg) ->
    case ((Op < 56) andalso ((Op band 7) =< 1)) of
        true -> 8;
        false -> case ((Op >= 128) andalso (Op =< 131) andalso (not (Reg =:= 7))) of
            true -> 8;
            false -> case ((Op =:= 134) orelse
                (Op =:= 135) orelse
                (Op =:= 136) orelse
                (Op =:= 137) orelse
                (Op =:= 140) orelse
                (Op =:= 141) orelse
                (Op =:= 143) orelse
                (Op =:= 192) orelse
                (Op =:= 193) orelse
                (Op =:= 198) orelse
                (Op =:= 199) orelse
                ((Op >= 208) andalso (Op =< 211))) of
                true -> 8;
                false -> case (((Op =:= 246) orelse (Op =:= 247)) andalso ((Reg =:= 2) orelse (Reg =:= 3))) of
                    true -> 8;
                    false -> case (((Op =:= 254) orelse (Op =:= 255)) andalso (Reg =< 1)) of
                        true -> 8;
                        false -> 0
                    end
                end
            end
        end
    end.

%% Write width (bytes) of a `0F xx` opcode `op` with prefix flags `fl` and ModRM reg field `reg`, else 0.
xa_dwc_wr_w_0f(Op, Reg, Fl) ->
    case ((Op =:= 17) orelse
        (Op =:= 19) orelse
        (Op =:= 23) orelse
        (Op =:= 41) orelse
        (Op =:= 43) orelse
        (Op =:= 127) orelse
        (Op =:= 214) orelse
        (Op =:= 231) orelse
        ((Op =:= 126) andalso ((Fl band 4) =:= 0))) of
        true -> 16;
        false -> case (((Op >= 144) andalso (Op =< 159)) orelse
            (Op =:= 164) orelse
            (Op =:= 165) orelse
            (Op =:= 171) orelse
            (Op =:= 172) orelse
            (Op =:= 173) orelse
            (Op =:= 176) orelse
            (Op =:= 177) orelse
            (Op =:= 179) orelse
            (Op =:= 187) orelse
            (Op =:= 192) orelse
            (Op =:= 193) orelse
            ((Op =:= 186) andalso (Reg >= 5))) of
            true -> 8;
            false -> 0
        end
    end.

%% Write width (bytes) of a VEX/EVEX opcode `op` in map `mp` with pp field `pp`, else 0.
xa_dwc_wr_w_vex(Mp, Op, Pp) ->
    case ((Mp =:= 1) andalso
        ((Op =:= 17) orelse
            (Op =:= 19) orelse
            (Op =:= 23) orelse
            (Op =:= 41) orelse
            (Op =:= 43) orelse
            (Op =:= 127) orelse
            (Op =:= 214) orelse
            (Op =:= 231) orelse
            ((Op =:= 126) andalso (not (Pp =:= 2))))) of
        true -> 32;
        false -> case ((Mp =:= 3) andalso
            (((Op >= 20) andalso (Op =< 23)) orelse (Op =:= 25) orelse (Op =:= 29) orelse (Op =:= 57))) of
            true -> 16;
            false -> 0
        end
    end.

%% `[rbp + disp]` write/lea range `(disp . w)` or `'all` of the instruction starting at `i` (after prefixes `fl`/`rex`),
%% or nil when it does not write or take the address of an `rbp`-relative stack slot.
xa_dwc_rbp_wr_pfx(S, St, I, End, Fl, Rex) ->
    case ((I >= End) orelse (al_wrap((I - St)) > 14)) of
        true -> nil;
        false ->
            B = al_at(S, I),
            case al_truthy(xa_dwc_legacy_pfx_p(B)) of
                true -> xa_dwc_rbp_wr_pfx(
                    S,
                    St,
                    al_wrap((I + 1)),
                    End,
                    (Fl bor case (B =:= 102) of
                        true -> 1;
                        false -> case (B =:= 103) of
                            true -> 2;
                            false -> case (B =:= 243) of
                                true -> 4;
                                false -> case (B =:= 242) of
                                    true -> 8;
                                    false -> 0
                                end
                            end
                        end
                    end),
                    0
                );
                false -> case ((B >= 64) andalso (B =< 79)) of
                    true -> xa_dwc_rbp_wr_pfx(S, St, al_wrap((I + 1)), End, Fl, B);
                    false -> case (B =:= 15) of
                        true -> xa_dwc_rbp_wr_0f(S, al_wrap((I + 1)), End, Fl, Rex);
                        false -> case ((Rex =:= 0) andalso ((B =:= 196) orelse (B =:= 197) orelse (B =:= 98))) of
                            true -> xa_dwc_rbp_wr_vex(S, I, End, B);
                            false -> Code = al_wrap((al_at(xa_dwc_op1_tbl(), B) - 48)),
                            J = al_wrap((I + 1)),
                            case (((Code band 1) =:= 0) orelse (J >= End)) of
                                true -> nil;
                                false -> xa_dwc_rbp_wr_modrm(S, J, Rex, End, xa_dwc_wr_w_1b(B, ((al_at(S, J) bsr 3) band 7)))
                            end
                        end
                    end
                end
            end
    end.

%% `[rbp + disp]` write/lea range of a `0F` instruction whose second opcode byte is at `i`.
xa_dwc_rbp_wr_0f(S, I, End, Fl, Rex) ->
    case (I >= End) of
        true -> nil;
        false ->
            Op = al_at(S, I),
            case ((Op =:= 56) orelse (Op =:= 58)) of
                true -> case (al_wrap((I + 2)) >= End) of
                    true -> nil;
                    false ->
                        Op3 = al_at(S, al_wrap((I + 1))),
                        J = al_wrap((I + 2)),
                        xa_dwc_rbp_wr_modrm(
                            S,
                            J,
                            Rex,
                            End,
                            case (((Op =:= 56) andalso (Op3 =:= 241)) orelse
                                ((Op =:= 58) andalso (Op3 >= 20) andalso (Op3 =< 23))) of
                                true -> 8;
                                false -> 0
                            end
                        )
                end;
                false -> Code = al_wrap((al_at(xa_dwc_op2_tbl(), Op) - 48)),
                J_1 = al_wrap((I + 1)),
                case (((Code band 1) =:= 0) orelse (J_1 >= End)) of
                    true -> nil;
                    false -> xa_dwc_rbp_wr_modrm(S, J_1, Rex, End, xa_dwc_wr_w_0f(Op, ((al_at(S, J_1) bsr 3) band 7), Fl))
                end
            end
    end.

%% `[rbp + disp]` write/lea range of a VEX/EVEX instruction whose escape byte `b` is at `i`.
xa_dwc_rbp_wr_vex(S, I, End, B) ->
    case ((B =:= 197) andalso (al_wrap((I + 3)) < End)) of
        true -> P = al_at(S, al_wrap((I + 1))),
        xa_dwc_rbp_wr_modrm(
            S,
            al_wrap((I + 3)),
            case (P >= 128) of
                true -> 64;
                false -> 68
            end,
            End,
            xa_dwc_wr_w_vex(1, al_at(S, al_wrap((I + 2))), (P band 3))
        );
        false -> case ((B =:= 196) andalso (al_wrap((I + 4)) < End)) of
            true -> P0 = al_at(S, al_wrap((I + 1))),
            P1 = al_at(S, al_wrap((I + 2))),
            Rex = (64 bor ((((P0 bsr 5) band 7) bxor 7) bor case (P1 >= 128) of
    true -> 8;
    false -> 0
end)),
            xa_dwc_rbp_wr_modrm(
                S,
                al_wrap((I + 4)),
                Rex,
                End,
                xa_dwc_wr_w_vex((P0 band 31), al_at(S, al_wrap((I + 3))), (P1 band 3))
            );
            false -> case ((B =:= 98) andalso (al_wrap((I + 5)) < End)) of
                true -> P0_1 = al_at(S, al_wrap((I + 1))),
                P1_1 = al_at(S, al_wrap((I + 2))),
                Rex_1 = (64 bor ((((P0_1 bsr 5) band 7) bxor 7) bor case (P1_1 >= 128) of
    true -> 8;
    false -> 0
end)),
                xa_dwc_rbp_wr_modrm(
                    S,
                    al_wrap((I + 5)),
                    Rex_1,
                    End,
                    xa_dwc_wr_w_vex((P0_1 band 7), al_at(S, al_wrap((I + 4))), (P1_1 band 3))
                );
                false -> nil
            end
        end
    end.

%% Scan `[i, end)` after the candidate raw-frame prologue saves and collect every `[rbp + disp]` write/lea `(disp . w)`
%% (or `'all` on an indexed `rbp` write), exempting identical saves inside a shrink-wrapped duplicate prologue (`dup`).
xa_dwc_cs_raw_clobbers(S, I, End, Saves, Dup, Acc) ->
    case (I >= End) of
        true -> Acc;
        false ->
            Pk = xa_dwc_decode(S, I, End),
            case (Pk =:= 0) of
                true -> all;
                false ->
                    Len = xa_dwc_pk_len(Pk),
                    K = xa_dwc_pk_kind(Pk),
                    A = xa_dwc_pk_arg(Pk),
                    Ni = al_wrap((I + Len)),
                    DupSave = case (Dup =:= 4) of
                        true ->
                            case (K =:= 23) of
                                true ->
                                    xa_dwc_cs_match_save_p(Saves, (A band 31), al_wrap((16 + (A bsr 5))));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Ndup = case al_truthy(DupSave) of
                        true -> 4;
                        false -> case ((K =:= 1) andalso (A =:= 5)) of
                            true -> 1;
                            false -> case ((Dup =:= 1) andalso (K =:= 5)) of
                                true -> 2;
                                false -> case ((Dup =:= 2) andalso (K =:= 1) andalso (A =:= 16)) of
                                    true -> 3;
                                    false -> case (((Dup =:= 2) orelse (Dup =:= 3)) andalso (K =:= 3)) of
                                        true -> 4;
                                        false -> 0
                                    end
                                end
                            end
                        end
                    end,
                    case al_truthy(DupSave) of
                        true -> xa_dwc_cs_raw_clobbers(S, Ni, End, Saves, 4, Acc);
                        false ->
                            Wr = xa_dwc_rbp_wr_pfx(S, I, I, End, 0, 0),
                            case (Wr =:= all) of
                                true -> all;
                                false -> case (Wr =:= nil orelse Wr =:= []) of
                                    true -> xa_dwc_cs_raw_clobbers(S, Ni, End, Saves, Ndup, Acc);
                                    false -> xa_dwc_cs_raw_clobbers(S, Ni, End, Saves, Ndup, al_cons(Wr, Acc))
                                end
                            end
                    end
            end
    end.

%% True when xa-dwc-cs-scan-acc would take event kind `k` (arg `a`) into the frame setup at `phase` (1..3): a branch
%% target there enters the prologue midway (no rules), while one on the first body instruction keeps completed saves.
xa_dwc_cs_consumes_p(Phase, K, A, Sp, Acc) ->
    case ((Phase =:= 1) andalso (K =:= 5)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case ((Phase =:= 2) andalso (K =:= 1) andalso (A =:= 16)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case case (Phase >= 2) of
                        true ->
                            case (Phase =< 3) of
                                true ->
                                    case case (K =:= 1) of true -> xa_dwc_cs_reg_p(A); false -> nil end of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            ((K =:= 3) andalso (Acc =:= nil orelse Acc =:= []))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case (Phase =:= 6) of
                                true ->
                                    case (K =:= 1) of
                                        true ->
                                            case al_truthy(xa_dwc_cs_reg_p(A)) of
                                                true ->
                                                    (not al_truthy(xa_dwc_cs_has_reg_p(Acc, A)));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% True when the reversed save records `acc` already hold register `r` (a second store is not a prologue save).
xa_dwc_cs_has_reg_p(Acc, R) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Acc), 0) =:= R) of
            true -> true;
            false -> xa_dwc_cs_has_reg_p(al_cdr(Acc), R)
        end
    end.

%% True when the reversed save records `acc` already use CFA slot `slot` (overlapping saves are not a prologue).
xa_dwc_cs_has_slot_p(Acc, Slot) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Acc), 1) =:= Slot) of
            true -> true;
            false -> xa_dwc_cs_has_slot_p(al_cdr(Acc), Slot)
        end
    end.

%% True when an internal branch target equals offset `p`.
xa_dwc_cs_target_in_p(Tgts, P) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> nil;
        false -> case (al_car(Tgts) =:= P) of
            true -> true;
            false -> xa_dwc_cs_target_in_p(al_cdr(Tgts), P)
        end
    end.

%% `(saves . completing-offset)` from the reversed `#(reg slot offset)` pushes, or nil when there are none.
xa_dwc_cs_result(Acc) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> nil;
        false -> al_cons(xa_dwc_cs_saves(Acc, nil), al_at(al_car(Acc), 2))
    end.

%% `(saves . push-offsets)` for frameless rsp-based push/pop frames (each push marked kind 26 for per-register rules).
xa_dwc_cs_result_rsp(Acc) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> nil;
        false -> al_cons(xa_dwc_cs_saves(Acc, nil), xa_dwc_cs_offs(Acc, nil))
    end.

%% Ascending offset list of the reversed `#(reg slot offset)` pushes.
xa_dwc_cs_offs(Acc, Out) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Out;
        false -> xa_dwc_cs_offs(al_cdr(Acc), al_cons(al_at(al_car(Acc), 2), Out))
    end.

%% `(dwarf-reg . slot)` of the pushes (DWARF numbers equal hardware numbers for rbx and r12-r15).
xa_dwc_cs_saves(Acc, Out) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Out;
        false -> xa_dwc_cs_saves(al_cdr(Acc), al_cons(al_cons(al_at(al_car(Acc), 0), al_at(al_car(Acc), 1)), Out))
    end.

%% Re-kind every push at an offset in ascending list `ps` as kind 26 (per-register rsp-frame callee-saved push).
xa_dwc_cs_mark_rsp(Evs, Ps, Acc) ->
    case ((Evs =:= nil orelse Evs =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> xa_dwc_rev_onto(Acc, Evs);
        false -> case (al_car(al_car(Evs)) =:= al_car(Ps)) of
            true -> Pk = al_cdr(al_car(Evs)),
            xa_dwc_cs_mark_rsp(
                al_cdr(Evs),
                al_cdr(Ps),
                al_cons(al_cons(al_car(Ps), xa_dwc_pk(xa_dwc_pk_len(Pk), 26, xa_dwc_pk_arg(Pk))), Acc)
            );
            false -> xa_dwc_cs_mark_rsp(al_cdr(Evs), Ps, al_cons(al_car(Evs), Acc))
        end
    end.

%% Events with the push (or raw-frame store) at offset `p` re-kinded 21 (or 25), or each offset in list `p` re-kinded 26.
xa_dwc_cs_mark(Evs, P, Acc) ->
    case (is_list(P) andalso P =/= []) of
        true -> xa_dwc_cs_mark_rsp(Evs, P, Acc);
        false -> case (Evs =:= nil orelse Evs =:= []) of
            true -> lists:reverse(Acc);
            false -> case (al_car(al_car(Evs)) =:= P) of
                true -> Pk = al_cdr(al_car(Evs)),
                K2 = case (xa_dwc_pk_kind(Pk) =:= 23) of
                    true -> 25;
                    false -> 21
                end,
                xa_dwc_rev_onto(
                    al_cons(al_cons(P, xa_dwc_pk(xa_dwc_pk_len(Pk), K2, xa_dwc_pk_arg(Pk))), Acc),
                    al_cdr(Evs)
                );
                false -> xa_dwc_cs_mark(al_cdr(Evs), P, al_cons(al_car(Evs), Acc))
            end
        end
    end.

%% Push the ULEB128 encoding of a non-negative integer onto a reversed byte list.
xa_dwc_uleb(V, Acc) ->
    Lo = (V band 127),
    Hi = (V bsr 7),
    case (Hi =:= 0) of
        true -> al_cons(Lo, Acc);
        false -> xa_dwc_uleb(Hi, al_cons((Lo bor 128), Acc))
    end.

%% Push a little-endian unsigned integer of `n` bytes onto a reversed byte list.
xa_dwc_uint(V, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_dwc_uint((V bsr 8), al_wrap((N - 1)), al_cons((V band 255), Acc))
    end.

%% Visible CFA rule of a state: 0 when the CFA is unknown, else `reg | off << 3 | (sv-rule + 1) << 24 | csm << 44`,
%% where reg is 6 (rbp) or 7 (rsp), the rbp rule is its save slot, 0 (same value) or -1 (undefined), and `csm` is
%% the 6-bit saved callee-saved register mask.
xa_dwc_rule(St0) ->
    St = xa_dwc_st_strip(St0),
    Sp = xa_dwc_st_sp(St),
    Fp = xa_dwc_st_fp(St),
    Sv = xa_dwc_st_sv(St),
    Svr = case ((Sv > 0) andalso (not ((Sv band 7) =:= 0))) of
        true -> -1;
        false -> Sv
    end,
    Csm = al_wrap((xa_dwc_st_csm(St) bsl 44)),
    case (Fp >= 0) of
        true -> al_wrap((al_wrap((al_wrap((6 + al_wrap((Fp bsl 3)))) + al_wrap((al_wrap((Svr + 1)) bsl 24)))) + Csm));
        false -> case (Sp >= 0) of
            true -> al_wrap((al_wrap((al_wrap((7 + al_wrap((Sp bsl 3)))) + al_wrap((al_wrap((Svr + 1)) bsl 24)))) + Csm));
            false -> 0
        end
    end.

%% 6-bit callee-saved register bitmask of rule `r`.
xa_dwc_rule_csm(R) ->
    ((R bsr 44) band 63).

%% True when rule `r` has any callee-saved register in its save slot.
xa_dwc_rule_cs_p(R) ->
    (not (xa_dwc_rule_csm(R) =:= 0)).

%% Frame-pointer rule field of rule `r` (save slot + 1).
xa_dwc_rule_sv(R) ->
    ((R bsr 24) band 524287).

%% Push the rules of the callee-saved registers `cs` (`(dwarf-reg . slot)`): in their slots, or restored.
xa_dwc_emit_cs(Cs, On, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            xa_dwc_emit_cs(
                al_cdr(Cs),
                On,
                case al_truthy(On) of
                    true -> xa_dwc_uleb(al_wrap(al_div(al_cdr(al_car(Cs)), 8)), al_cons((128 bor al_car(al_car(Cs))), Acc));
                    false -> al_cons((192 bor al_car(al_car(Cs))), Acc)
                end
            )
    end.

%% Emit per-register `DW_CFA_offset` / `DW_CFA_restore` transitions between masks `pm` and `cm`.
xa_dwc_emit_cs_diff_x64(Cs, Pm, Cm, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            E = al_car(Cs),
            R = al_car(E),
            B = xa_dwc_cs_bit(R),
            On0 = (not ((Pm band B) =:= 0)),
            On1 = (not ((Cm band B) =:= 0)),
            xa_dwc_emit_cs_diff_x64(
                al_cdr(Cs),
                Pm,
                Cm,
                case (On0 =:= On1) of
                    true -> Acc;
                    false -> case al_truthy(On1) of
                        true -> xa_dwc_uleb(al_wrap(al_div(al_cdr(E), 8)), al_cons((128 bor R), Acc));
                        false -> al_cons((192 bor R), Acc)
                    end
                end
            )
    end.

xa_dwc_emit_cs_diff(Cs, Pm, Cm, A64, Acc) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Pm =:= Cm)) of
        true -> Acc;
        false -> case al_truthy(A64) of
            true -> On0 = (not (Pm =:= 0)),
            On1 = (not (Cm =:= 0)),
            case (On0 =:= On1) of
                true -> Acc;
                false -> xa_dwc_emit_cs(Cs, On1, Acc)
            end;
            false -> xa_dwc_emit_cs_diff_x64(Cs, Pm, Cm, Acc)
        end
    end.

%% Rule of the CIE's initial instructions: CFA = rsp + 8 (x86-64) or sp + 0 (AArch64), frame pointer unchanged.
xa_dwc_rule_entry(A64) ->
    xa_dwc_rule(
        case al_truthy(A64) of
            true -> xa_dwc_st_entry_a64();
            false -> xa_dwc_st_entry()
        end
    ).

%% AArch64 function-entry state: CFA = sp (the return address is in x30), caller's x29 still in x29.
xa_dwc_st_entry_a64() ->
    xa_dwc_st(0, -1, 0).

%% Push the AArch64 rule of DWARF register `r` for save slot `slot` (0 = same value, -1 = undefined).
xa_dwc_emit_a64_reg(R, Slot, Acc) ->
    case (Slot > 0) of
        true -> xa_dwc_uleb(al_wrap(al_div(Slot, 8)), al_cons((128 bor R), Acc));
        false -> case (Slot =:= 0) of
            true -> al_cons((192 bor R), Acc);
            false -> [R | al_cons(7, Acc)]
        end
    end.

%% Push the AArch64 rules of the frame record for x29 save slot `svr`: x29 there and x30 eight bytes above it.
xa_dwc_emit_a64_pair(Svr, Acc) ->
    xa_dwc_emit_a64_reg(
        30,
        case (Svr > 0) of
            true -> al_wrap((Svr - 8));
            false -> Svr
        end,
        xa_dwc_emit_a64_reg(29, Svr, Acc)
    ).

%% Push the rbp rule `svr` (save slot, 0 = same value, -1 = undefined).
xa_dwc_emit_rbp(Svr, Acc) ->
    case (Svr > 0) of
        true -> xa_dwc_uleb(al_wrap(al_div(Svr, 8)), al_cons(134, Acc));
        false -> case (Svr =:= 0) of
            true -> al_cons(198, Acc);
            false -> [6 | al_cons(7, Acc)]
        end
    end.

%% Push the call-frame instructions that change rule `prev` into rule `cur` (AArch64 when `a64`: the CFA register is
%% x29 or sp, and the frame-record rules cover x29 and the return-address register x30), including the rules of the
%% function's callee-saved registers `cs` when their saved state changes. An unknown CFA also restores them, so a
%% `prev` of 0 always means that none are described.
xa_dwc_emit_rule(Prev, Cur, Acc, A64, Cs) ->
    case (Cur =:= 0) of
        true -> case (Prev =:= 0) of
            true -> Acc;
            false -> case al_truthy(xa_dwc_rule_cs_p(Prev)) of
                true -> xa_dwc_emit_cs_diff(
                    Cs,
                    xa_dwc_rule_csm(Prev),
                    0,
                    A64,
                    [case al_truthy(A64) of
                        true -> 30;
                        false -> 16
                    end | al_cons(7, Acc)]
                );
                false -> [case al_truthy(A64) of
    true -> 30;
    false -> 16
end | al_cons(7, Acc)]
            end
        end;
        false -> A1 = case ((Prev =:= 0) andalso (not al_truthy(A64))) of
            true -> [1 | al_cons(144, Acc)];
            false -> Acc
        end,
        CfaSame = ((not (Prev =:= 0)) andalso ((Prev band 16777215) =:= (Cur band 16777215))),
        Reg = case al_truthy(A64) of
            true ->
                case ((Cur band 7) =:= 6) of
                    true -> 29;
                    false -> 31
                end;
            false -> (Cur band 7)
        end,
        A2 = case al_truthy(CfaSame) of
            true -> A1;
            false -> xa_dwc_uleb(((Cur bsr 3) band 2097151), xa_dwc_uleb(Reg, al_cons(12, A1)))
        end,
        Svr = al_wrap((xa_dwc_rule_sv(Cur) - 1)),
        A3 = case ((not (Prev =:= 0)) andalso (xa_dwc_rule_sv(Prev) =:= xa_dwc_rule_sv(Cur))) of
            true -> A2;
            false -> case al_truthy(A64) of
                true -> xa_dwc_emit_a64_pair(Svr, A2);
                false -> xa_dwc_emit_rbp(Svr, A2)
            end
        end,
        Pm = case (Prev =:= 0) of
            true -> 0;
            false -> xa_dwc_rule_csm(Prev)
        end,
        xa_dwc_emit_cs_diff(Cs, Pm, xa_dwc_rule_csm(Cur), A64, A3)
    end.

%% Push a `DW_CFA_advance_loc*` moving the location forward by `d` code-alignment units (bytes on x86-64, 4-byte
%% instructions on AArch64).
xa_dwc_emit_advance(D, Acc) ->
    case (D =< 0) of
        true -> Acc;
        false -> case (D < 64) of
            true -> al_cons((64 bor D), Acc);
            false -> case (D < 256) of
                true -> [D | al_cons(2, Acc)];
                false -> case (D < 65536) of
                    true -> xa_dwc_uint(D, 2, al_cons(3, Acc));
                    false -> xa_dwc_uint(D, 4, al_cons(4, Acc))
                end
            end
        end
    end.

%% Reversed call-frame instructions of one function at offset `off` of `s`, or nil when it cannot be described.
%% Seed kinds: 0 ordinary entry, 1 continuation label inside an established frame, 2 outermost (the process entry:
%% there is no return address, so unwinding stops here).
xa_dwc_fn_ops(S, Off, Fnlen, SeedKind, A64) ->
    case (SeedKind =:= 2) of
        true -> [
            case al_truthy(A64) of
                true -> 30;
                false -> 16
            end,
            7
        ];
        false -> case (SeedKind =:= 1) of
            true -> xa_dwc_fn_rows(S, Off, Fnlen, xa_dwc_st_frame(), A64);
            false -> xa_dwc_fn_rows(
                S,
                Off,
                Fnlen,
                case al_truthy(A64) of
                    true -> xa_dwc_st_entry_a64();
                    false -> xa_dwc_st_entry()
                end,
                A64
            )
        end
    end.

%% Byte string of a reversed byte list (head = last byte).
xa_dwc_bytes(Rev) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> "";
        false -> bytes_concat(xa_dwc_bytes_loop(Rev, nil))
    end.

%% Turn a reversed list of byte values into the forward list of their one-byte strings.
xa_dwc_bytes_loop(Rev, Acc) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Acc;
        false -> xa_dwc_bytes_loop(al_cdr(Rev), al_cons(bytes_byte(al_car(Rev)), Acc))
    end.

%% Push `DW_CFA_nop` padding so a record of `n` bytes grows to a multiple of 8.
xa_dwc_pad8(N, Acc) ->
    case ((N band 7) =:= 0) of
        true -> Acc;
        false -> xa_dwc_pad8(al_wrap((N + 1)), al_cons(0, Acc))
    end.

%% The CIE: version 1, empty augmentation, data alignment -8; x86-64: code alignment 1, return address column 16,
%% initial rule CFA = rsp + 8 with the return address at CFA - 8; AArch64: code alignment 4, return address column
%% 30 (x30), initial rule CFA = sp with x30 unchanged (24 bytes with the padding).
xa_dwc_cie(A64) ->
    Body = lists:reverse(case al_truthy(A64) of
    true -> [255, 255, 255, 255, 1, 0, 4, 120, 30, 12, 31, 0, 8, 30];
    false -> [255, 255, 255, 255, 1, 0, 1, 120, 16, 12, 7, 8, 144, 1]
end),
    N = al_wrap((4 + al_len(Body))),
    Padded = xa_dwc_pad8(N, Body),
    Total = al_wrap((N + al_wrap((al_len(Padded) - al_len(Body))))),
    xa_dwc_bytes((Padded ++ xa_dwc_uint(al_wrap((Total - 4)), 4, nil))).

%% One FDE (CIE pointer 0) covering `flen` bytes at address `addr` with reversed instructions `ops`.
xa_dwc_fde(Addr, Flen, Ops) ->
    N = al_wrap((24 + al_len(Ops))),
    Pad = (al_wrap((8 - (N band 7))) band 7),
    Hdr = xa_dwc_uint(
        Flen,
        8,
        xa_dwc_uint(Addr, 8, xa_dwc_uint(0, 4, xa_dwc_uint(al_wrap((al_wrap((N + Pad)) - 4)), 4, nil)))
    ),
    xa_dwc_bytes(xa_dwc_pad8(N, (Ops ++ Hdr))).

%% Build the FDEs of `funcs` (each `(off len seed-kind)`, `off` into `s`, address `base + off`); returns
%% `#(fde-bytes count failed relocs)` where relocs lists `(field-offset . code-offset)` for every initial-location
%% field, measured from the start of the FDE list (the CIE precedes it).
xa_dwc_frames_loop(S, Base, Funcs, Pos, Acc, Rel, Nf, Nbad, A64) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true ->
            al_vec([
                case (Acc =:= nil orelse Acc =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(Acc))
                end,
                Nf,
                Nbad,
                lists:reverse(Rel)
            ]);
        false ->
            F = al_car(Funcs),
            Off = al_nth(0, F),
            Flen = al_nth(1, F),
            Ops = case (Flen =< 0) of
                true -> nil;
                false -> xa_dwc_fn_ops(S, Off, Flen, al_nth(2, F), A64)
            end,
            case (Ops =:= nil orelse Ops =:= []) of
                true ->
                    xa_dwc_frames_loop(
                        S,
                        Base,
                        al_cdr(Funcs),
                        Pos,
                        Acc,
                        Rel,
                        Nf,
                        case (Flen =< 0) of
                            true -> Nbad;
                            false -> al_wrap((Nbad + 1))
                        end,
                        A64
                    );
                false ->
                    Fde = xa_dwc_fde(al_wrap((Base + Off)), Flen, Ops),
                    xa_dwc_frames_loop(
                        S,
                        Base,
                        al_cdr(Funcs),
                        al_wrap((Pos + al_len(Fde))),
                        al_cons(Fde, Acc),
                        al_cons(al_cons(al_wrap((Pos + 8)), Off), Rel),
                        al_wrap((Nf + 1)),
                        Nbad,
                        A64
                    )
            end
    end.

%% Assemble `.debug_frame` for `funcs` over the code string `s` mapped at address `base` (AArch64 code when `a64`):
%% the CIE followed by one FDE per describable function. Returns `#(section fde-count failed-count loc-relocs)` with
%% relocation field offsets relative to the section start.
xa_dwc_debug_frame(S, Base, Funcs, A64) ->
    Cie = xa_dwc_cie(A64),
    R = xa_dwc_frames_loop(S, Base, Funcs, al_len(Cie), nil, nil, 0, 0, A64),
    al_vec([bytes_concat([Cie, al_at(R, 0)]), al_at(R, 1), al_at(R, 2), al_at(R, 3)]).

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

