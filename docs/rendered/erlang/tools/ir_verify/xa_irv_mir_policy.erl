% [Alien pure view (erlang) | 140 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_rt_strict_unpriv_p/1, xav_make_rt_tables_opts/1, xav_make_rt_tables_image/0, xav_rt_image_fpx_p/1, xav_rt_allow_priv_isa_p/1, xav_rt_with_allow_priv_isa/1, xav_amir_build_jspan_map/2, xav_ubnd_del_reg/3, xav_ubnd_del_mask/3, xav_ubnd_tighten/4, xav_ubnd_eq_p/4, xav_ubnd_merge/4, xav_ubnd_step_inst/3, xav_ubnd_branch_edge/5, xav_ubnd_mark_edges/5, xav_amir_jtbl_load_site/5, xav_amir_jtbl_bounds_err/6, xav_amir_rt_callable_p/1, xav_amir_rt_strict_unpriv_p/1, xav_amir_clo_strict_unpriv_p/1, xav_amir_strict_cross_unit_lbl_p/2, xav_amir_check_mask_regs/10, xav_amir_vec_scratch_size/1, xav_amir_vec_scratch_err/5, xav_amir_call_prov_err/6, xav_amir_ret_prov_err/3, xav_amir_mv_need_mask/1, xav_amir_bsx_nz_p/2, xav_amir_nz_step/6, xav_amir_nz_step_call/3, xav_nz_guard_edge/6, xav_amir_mark_nz_edges/4, xav_amir_clob_spill_p/5, xav_amir_clob_dead_step/11, xav_amir_clob_slot_err/9, xav_amir_clob_dead_err/7, xav_amir_tg_clob_err/5, xav_amir_transfer_adr_err/8, xav_cfi_has_p/3, xav_cfa_put/5, xav_cfb_put/6, xav_cfm_get/2, xav_cfm_put/3, xav_cfm_merge/2, xav_cfm_eq_p/2, xav_amir_st_cfie/5, xav_amir_st_cfi/4, xav_cfe_en_p/1, xav_amir_st_cfi_of/2, xav_amir_cfi_join/2, xav_amir_cfi_elig_p/2, xav_amir_cfi_mem_key/3, xav_amir_cfi_load_bits/3, xav_amir_cfi_store_map/3, xav_amir_cfi_regs/9, xav_amir_cfi_call/2, xav_amir_cfi_words/8, xav_amir_cfi_env_step/4, xav_amir_cfi_rt_kind/1, xav_amir_cfi_sink_err/3, xav_amir_clo_guard_info/7, xav_amir_mark_clo_edges/3, xav_amir_cfi_env_err/6, xav_amir_arity_need/1, xav_amir_fuel_tick_err/3, xav_amir_entry_edges_err/1]).

%% Return true when `rt-tbls` carries the 7th-element `--strict-unpriv` policy flag (slot 5 is Wave-10 `mir-nhr`).
% -spec xav_rt_strict_unpriv_p(any()) -> boolean().
xav_rt_strict_unpriv_p(RtTbls) ->
    (not al_null(xav_rt_tbl(RtTbls, 6, nil))).

%% Construct `rt-tbls` with optional Tier B `--strict-unpriv` capability-free policy enabled (slot 5 = placeholder mir-nhr).
% -spec xav_make_rt_tables_opts(boolean()) -> list().
xav_make_rt_tables_opts(StrictUnpriv) ->
    (xav_make_rt_tables() ++ [#{}, StrictUnpriv]).

%% Construct `rt-tbls` for linked-image `--image` mode (slot 7 = t allows byte-grounded FMA/F16C MIR ops 215/216/225/226).
% -spec xav_make_rt_tables_image() -> list().
xav_make_rt_tables_image() ->
    (xav_make_rt_tables() ++ [#{}, nil, true]).

%% Return true when `rt-tbls` carries the linked-image byte-grounded CPU feature evidence flag (slot 7 strictly `t`).
% -spec xav_rt_image_fpx_p(any()) -> boolean().
xav_rt_image_fpx_p(RtTbls) ->
    (xav_rt_tbl(RtTbls, 7, nil) =:= true).

%% Return true when `rt-tbls` carries the `--allow-priv-isa` marker symbol for narrow Typed Alien-S `l.isa` MIR ops.
% -spec xav_rt_allow_priv_isa_p(any()) -> boolean().
xav_rt_allow_priv_isa_p(RtTbls) ->
    case (is_list(RtTbls) andalso RtTbls =/= []) of
        true ->
            xav_list_fold(
                fun(Acc, X) -> case Acc of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (X =:= 'allow-priv-isa')
                    end end,
                nil,
                RtTbls
            );
        false -> nil
    end.

%% Return `rt-tbls` marked to permit the narrow Typed Alien-S `l.isa` MIR matrix under `--strict-unpriv`.
% -spec xav_rt_with_allow_priv_isa(list()) -> list().
xav_rt_with_allow_priv_isa(RtTbls) ->
    (RtTbls ++ ['allow-priv-isa']).

%% Build the `xjtbl_* -> exact .data slot span` map from a function's 6th-element jump-table slot manifests.
% -spec xav_amir_build_jspan_map(any(), xai_str_int_map()) -> xai_str_int_map().
xav_amir_build_jspan_map(Jtbls, Acc) ->
    case (not (is_list(Jtbls) andalso Jtbls =/= [])) of
        true -> Acc;
        false ->
            Jt = al_car(Jtbls),
            case ((is_list(Jt) andalso Jt =/= []) andalso is_list(al_car(Jt))) of
                true -> xav_amir_build_jspan_map(al_cdr(Jtbls), al_put(Acc, al_car(Jt), xav_list_len(al_cdr(Jt))));
                false -> xav_amir_build_jspan_map(al_cdr(Jtbls), Acc)
            end
    end.

%% Delete a single register `r`'s exclusive unsigned upper bound from `(ubnds, um)` in O(1).
% -spec xav_ubnd_del_reg(xai_int_int_map(), integer(), integer()) -> {xai_int_int_map(), integer()}.
xav_ubnd_del_reg(Ubnds, Um, R) ->
    Bit = xav_bitm(R),
    case ((Um band Bit) =:= 0) of
        true -> {values, Ubnds, Um};
        false -> {values, maps:remove(R, Ubnds), (Um band (Bit bxor 65535))}
    end.

%% Delete every register whose bit is set in `kill` from `ubnds`, stopping as soon as `kill` reaches zero.
% local
% -spec xav_ubnd_del_kill_loop(xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_ubnd_del_kill_loop(Ubnds, Kill, R) ->
    case (Kill =:= 0) of
        true -> Ubnds;
        false -> case ((Kill band 1) =:= 0) of
            true -> xav_ubnd_del_kill_loop(Ubnds, (Kill bsr 1), al_wrap((R + 1)));
            false -> xav_ubnd_del_kill_loop(maps:remove(R, Ubnds), (Kill bsr 1), al_wrap((R + 1)))
        end
    end.

%% Clear all unsigned upper bounds in bitmask `mask` from `(ubnds, um)`, skipping in O(1) when disjoint.
% -spec xav_ubnd_del_mask(xai_int_int_map(), integer(), integer()) -> {xai_int_int_map(), integer()}.
xav_ubnd_del_mask(Ubnds, Um, Mask) ->
    Kill = (Um band Mask),
    case (Kill =:= 0) of
        true -> {values, Ubnds, Um};
        false -> {values, xav_ubnd_del_kill_loop(Ubnds, Kill, 0), (Um band (Kill bxor 65535))}
    end.

%% Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`) to `min(old, u)`.
% -spec xav_ubnd_tighten(xai_int_int_map(), integer(), integer(), integer()) -> {xai_int_int_map(), integer()}.
xav_ubnd_tighten(Ubnds, Um, R, U) ->
    case ((R < 0) orelse (R >= 16) orelse (U =< 0)) of
        true -> {values, Ubnds, Um};
        false ->
            Bit = xav_bitm(R),
            case (not ((Um band Bit) =:= 0)) of
                true ->
                    Old = maps:get(R, Ubnds, nil),
                    case (U < Old) of
                        true -> {values, al_put(Ubnds, R, U), Um};
                        false -> {values, Ubnds, Um}
                    end;
                false -> {values, al_put(Ubnds, R, U), (Um bor Bit)}
            end
    end.

%% Compare active unsigned upper bounds for bitmask `m` across two maps without generic HAMT NaN scans.
% local
% -spec xav_ubnd_eq_loop(xai_int_int_map(), xai_int_int_map(), integer(), integer()) -> boolean().
xav_ubnd_eq_loop(U1, U2, M, R) ->
    case (M =:= 0) of
        true -> true;
        false -> case ((M band 1) =:= 0) of
            true -> xav_ubnd_eq_loop(U1, U2, (M bsr 1), al_wrap((R + 1)));
            false -> case (maps:get(R, U1, nil) =:= maps:get(R, U2, nil)) of
                true -> xav_ubnd_eq_loop(U1, U2, (M bsr 1), al_wrap((R + 1)));
                false -> nil
            end
        end
    end.

%% Fast pointer- and bitmask-first equality for separate `(ubnds, um)` pairs.
% -spec xav_ubnd_eq_p(xai_int_int_map(), integer(), xai_int_int_map(), integer()) -> boolean().
xav_ubnd_eq_p(U1, M1, U2, M2) ->
    case (not (M1 =:= M2)) of
        true -> nil;
        false -> case ((M1 =:= 0) orelse (U1 =:= U2)) of
            true -> true;
            false -> xav_ubnd_eq_loop(U1, U2, M1, 0)
        end
    end.

%% Update common keys in `acc` (started from `u1` with dropped keys removed) to `max(u1[r], u2[r])`.
% local
% -spec xav_ubnd_merge_common(xai_int_int_map(), xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_ubnd_merge_common(Acc, U2, Common, R) ->
    case (Common =:= 0) of
        true -> Acc;
        false -> case ((Common band 1) =:= 0) of
            true -> xav_ubnd_merge_common(Acc, U2, (Common bsr 1), al_wrap((R + 1)));
            false -> Va = maps:get(R, Acc, nil),
            Vb = maps:get(R, U2, nil),
            xav_ubnd_merge_common(
                case (Vb > Va) of
                    true -> al_put(Acc, R, Vb);
                    false -> Acc
                end,
                U2,
                (Common bsr 1),
                al_wrap((R + 1))
            )
        end
    end.

%% Merge two `(ubnds, um)` pairs at a CFG join (`max` on common registers, drop others), keeping `u1` eq when unchanged.
% -spec xav_ubnd_merge(xai_int_int_map(), integer(), xai_int_int_map(), integer()) -> {xai_int_int_map(), integer()}.
xav_ubnd_merge(U1, M1, U2, M2) ->
    case ((M1 =:= M2) andalso (U1 =:= U2)) of
        true -> {values, U1, M1};
        false -> Common = (M1 band M2),
        case (Common =:= 0) of
            true ->
                {values, case (M1 =:= 0) of
    true -> U1;
    false -> case (M2 =:= 0) of
        true -> U2;
        false -> #{}
    end
end, 0};
            false ->
                Drop = (M1 band (Common bxor 65535)),
                U1d = case (Drop =:= 0) of
                    true -> U1;
                    false -> xav_ubnd_del_kill_loop(U1, Drop, 0)
                end,
                {values, xav_ubnd_merge_common(U1d, U2, Common, 0), Common}
        end
    end.

%% Compute `1 << sh` for `sh` in `1..31` (logical right shift upper-bound width for `shr-ri`).
% local
% -spec xav_ubnd_pow2(integer()) -> integer().
xav_ubnd_pow2(Sh) ->
    al_wrap((1 bsl (Sh band 63))).

%% Advance per-GPR exclusive unsigned upper bounds `(ubnds, um)` across one MIR instruction.
%% Opcodes verified against `src/xa_ir_asm.aln`: 1=mov-rr, 4=mov-ri, 10=cmp-ri, 13=test-ri (flag-only),
%% 24=sub-rr, 27=xor-rr, 31=and-ri, 35=shr-ri (logical), 36=sar-ri (signed, clears), 141=movzx-rb,
%% 163=xor-rr32. All other GPR writes clear via fail-closed `xav-gpr-write-superset`.
% -spec xav_ubnd_step_inst(list(), xai_int_int_map(), integer()) -> {xai_int_int_map(), integer()}.
xav_ubnd_step_inst(Ins, Ubnds, Um) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 60 -> {values, Ubnds, Um};
        4 -> D = xav_i1(Ins),
        Imm = xav_i2(Ins),
        case (al_truthy(fixnump(Imm)) andalso (Imm >= 0) andalso (Imm =< 2147483646)) of
            true -> {values, al_put(Ubnds, D, al_wrap((Imm + 1))), (Um bor xav_bitm(D))};
            false -> xav_ubnd_del_reg(Ubnds, Um, D)
        end;
        AlCase_2 when AlCase_2 =:= 24; AlCase_2 =:= 27; AlCase_2 =:= 163 -> D_1 = xav_i1(Ins),
        case (D_1 =:= xav_i2(Ins)) of
            true -> {values, al_put(Ubnds, D_1, 1), (Um bor xav_bitm(D_1))};
            false -> xav_ubnd_del_reg(Ubnds, Um, D_1)
        end;
        1 -> D_2 = xav_i1(Ins),
        S = xav_i2(Ins),
        case (not ((Um band xav_bitm(S)) =:= 0)) of
            true -> {values, al_put(Ubnds, D_2, maps:get(S, Ubnds, nil)), (Um bor xav_bitm(D_2))};
            false -> xav_ubnd_del_reg(Ubnds, Um, D_2)
        end;
        31 -> D_3 = xav_i1(Ins),
        M = xav_i2(Ins),
        case (al_truthy(fixnump(M)) andalso (M >= 0) andalso (M =< 2147483646)) of
            true -> {values, al_put(Ubnds, D_3, al_wrap((M + 1))), (Um bor xav_bitm(D_3))};
            false -> xav_ubnd_del_reg(Ubnds, Um, D_3)
        end;
        35 -> D_4 = xav_i1(Ins),
        Imm_1 = xav_i2(Ins),
        K = case al_truthy(fixnump(Imm_1)) of
            true -> (Imm_1 band 63);
            false -> 0
        end,
        case ((K >= 33) andalso (K =< 63)) of
            true -> {values, al_put(Ubnds, D_4, xav_ubnd_pow2(al_wrap((64 - K)))), (Um bor xav_bitm(D_4))};
            false -> xav_ubnd_del_reg(Ubnds, Um, D_4)
        end;
        140 -> D_5 = xav_i2(Ins),
        case ((not ((Um band xav_bitm(D_5)) =:= 0)) andalso (maps:get(D_5, Ubnds, nil) =< 1)) of
            true -> {values, al_put(Ubnds, D_5, 2), (Um bor xav_bitm(D_5))};
            false -> xav_ubnd_del_reg(Ubnds, Um, D_5)
        end;
        141 -> D_6 = xav_i1(Ins),
        {values, al_put(Ubnds, D_6, 256), (Um bor xav_bitm(D_6))};
        AlCase_3 when AlCase_3 =:= 9; AlCase_3 =:= 59; AlCase_3 =:= 53 -> xav_ubnd_del_mask(Ubnds, Um, 4039);
        _ -> case (Um =:= 0) of
            true -> {values, Ubnds, 0};
            false -> xav_ubnd_del_mask(Ubnds, Um, xav_gpr_write_superset(Ins))
        end
    end.

%% Register equal to `r` at the bound's compare through a same-block copy (`s` the block start): scanning back from
%% `i`, the nearest `mov x, r` or `mov r, x` when neither register is written between it and the compare (`wm`, the
%% registers written so far), else -1. The x86-64 peephole forwards a scrutinee spill into a `mov rax, r11` and then
%% reads the compare from r11 while the jump-table load still indexes with rax.
% local
% -spec xav_ubnd_copy_partner(xai_inst_vec(), integer(), integer(), integer(), integer()) -> integer().
xav_ubnd_copy_partner(Imap, S, I, R, Wm) ->
    case (I < S) of
        true -> -1;
        false ->
            Ins = al_at(Imap, I),
            W = xav_gpr_write_superset(Ins),
            D = xav_i1(Ins),
            Src = xav_i2(Ins),
            case ((al_car(Ins) =:= 1) andalso
                al_truthy(fixnump(D)) andalso
                al_truthy(fixnump(Src)) andalso
                (not (D =:= Src)) andalso
                ((D =:= R) orelse (Src =:= R))) of
                true -> X = case (D =:= R) of
                    true -> Src;
                    false -> D
                end,
                case ((Wm band (xav_bitm(R) bor xav_bitm(X))) =:= 0) of
                    true -> X;
                    false -> -1
                end;
                false -> case (not ((W band xav_bitm(R)) =:= 0)) of
                    true -> -1;
                    false -> xav_ubnd_copy_partner(Imap, S, al_wrap((I - 1)), R, (Wm bor W))
                end
            end
    end.

%% Detect an adjacent `cmp-ri r, K` (`op 10`, `0 <= K < 2^31`) immediately followed by an unsigned conditional
%% jump (`op 5|6`, cc in ae/a/b/be/e) ending block `[s, e)` with distinct taken and fallthrough blocks.
%% Returns `(values target-blk reg exclusive-ubnd partner)`, the same bound also holding for `partner` (a copy of `reg`
%% at the compare, xav-ubnd-copy-partner; -1 when none), or `(values -1 -1 0 -1)` when no unsigned bound is proved.
% -spec xav_ubnd_branch_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer()) -> any().
xav_ubnd_branch_edge(Imap, S, E, L2b, FallBlk) ->
    {values, Tb, R, K} = xav_ubnd_branch_edge0(Imap, S, E, L2b, FallBlk),
    {values, Tb, R, K, case (Tb < 0) of
    true -> -1;
    false -> xav_ubnd_copy_partner(Imap, S, al_wrap((E - 3)), R, 0)
end}.

%% xav-ubnd-branch-edge without the copy partner: `(values target-blk reg exclusive-ubnd)` or `(values -1 -1 0)`.
% local
% -spec xav_ubnd_branch_edge0(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer()) -> any().
xav_ubnd_branch_edge0(Imap, S, E, L2b, FallBlk) ->
    I0 = al_wrap((E - 1)),
    case (I0 < al_wrap((S + 1))) of
        true -> {values, -1, -1, 0};
        false ->
            Ins0 = al_at(Imap, I0),
            Ins1 = al_at(Imap, al_wrap((I0 - 1))),
            Op0 = al_car(Ins0),
            Op1 = al_car(Ins1),
            case (not ((Op1 =:= 10) andalso
                ((Op0 =:= 5) orelse (Op0 =:= 6)) andalso
                al_truthy(fixnump(xav_i1(Ins1))) andalso
                (xav_i1(Ins1) >= 0) andalso
                (xav_i1(Ins1) < 16) andalso
                al_truthy(fixnump(xav_i2(Ins1))) andalso
                (xav_i2(Ins1) >= 0) andalso
                (xav_i2(Ins1) =< 2147483646))) of
                true -> {values, -1, -1, 0};
                false ->
                    R = xav_i1(Ins1),
                    K = xav_i2(Ins1),
                    Cc = xav_i1(Ins0),
                    Tk = xav_lbl_key(xav_i2(Ins0)),
                    Tblk = case maps:is_key(Tk, L2b) of
                        true -> maps:get(Tk, L2b, nil);
                        false -> -1
                    end,
                    case ((Tblk < 0) orelse (Tblk =:= FallBlk)) of
                        true -> {values, -1, -1, 0};
                        false -> case ((Cc =:= "ae") andalso (K >= 1)) of
                            true -> {values, FallBlk, R, K};
                            false -> case (Cc =:= "a") of
                                true -> {values, FallBlk, R, al_wrap((K + 1))};
                                false -> case ((Cc =:= "b") andalso (K >= 1)) of
                                    true -> {values, Tblk, R, K};
                                    false -> case (Cc =:= "be") of
                                        true -> {values, Tblk, R, al_wrap((K + 1))};
                                        false -> case (Cc =:= "e") of
                                            true -> {values, Tblk, R, al_wrap((K + 1))};
                                            false -> case (Cc =:= "ne") of
                                                true -> {values, FallBlk, R, al_wrap((K + 1))};
                                                false -> {values, -1, -1, 0}
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Apply an unsigned upper-bound refinement `(r < u)` to outgoing edges targeting `tgt-blk`.
% -spec xav_ubnd_mark_edges(xai_edge_list(), integer(), integer(), integer(), xai_edge_list()) -> xai_edge_list().
xav_ubnd_mark_edges(Edges, TgtBlk, R, U, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ed = al_car(Edges),
            B = al_car(Ed),
            St = al_cdr(Ed),
            case (B =:= TgtBlk) of
                true ->
                    {values, Nub, Num} = xav_ubnd_tighten(al_at(St, 11), al_at(St, 12), R, U),
                    xav_ubnd_mark_edges(
                        al_cdr(Edges),
                        TgtBlk,
                        R,
                        U,
                        al_cons(al_cons(B, xav_amir_st_cfi_of(
                            xav_amir_mk_st(
                                al_at(St, 0),
                                al_at(St, 1),
                                al_at(St, 2),
                                al_at(St, 3),
                                al_at(St, 4),
                                al_at(St, 5),
                                al_at(St, 6),
                                al_at(St, 7),
                                al_at(St, 8),
                                al_at(St, 9),
                                al_at(St, 10),
                                Nub,
                                Num,
                                al_at(St, 13)
                            ),
                            St
                        )), Acc)
                    );
                false -> xav_ubnd_mark_edges(al_cdr(Edges), TgtBlk, R, U, al_cons(Ed, Acc))
            end
    end.

%% Locate the index of the `(44 dst base idx)` table-load instruction for a jump-table block ending at `e - 1`,
%% returning `(values load-idx tlbl)` or `(values -1 nil)`.
% -spec xav_amir_jtbl_load_site(xai_inst_vec(), integer(), integer(), integer(), integer()) -> any().
xav_amir_jtbl_load_site(Imap, S, Cur, DstReg, Rem) ->
    case ((Cur < S) orelse (Rem < 0)) of
        true -> {values, -1, nil};
        false -> Ins = al_at(Imap, Cur),
        Op = al_car(Ins),
        case ((Op =:= 44) andalso (xav_i1(Ins) =:= DstReg)) of
            true -> case ((Cur > S) andalso (xav_list_len(Ins) =:= 4)) of
                true ->
                    I2 = al_at(Imap, al_wrap((Cur - 1))),
                    case ((al_car(I2) =:= 15) andalso
                        (xav_i1(I2) =:= xav_i2(Ins)) andalso
                        is_list(xav_i2(I2)) andalso
                        al_truthy(xav_amir_user_ns_p(xav_i2(I2), "xjtbl_"))) of
                        true -> {values, Cur, xav_i2(I2)};
                        false -> {values, -1, nil}
                    end;
                false -> {values, -1, nil}
            end;
            false -> case ((Op =:= 9) orelse
                (Op =:= 59) orelse
                (Op =:= 53) orelse
                (Op =:= 54) orelse
                (Op =:= 55) orelse
                (Op =:= 243) orelse
                (Op =:= 244)) of
                true -> {values, -1, nil};
                false -> case (not ((xav_gpr_write_superset(Ins) band xav_bitm(DstReg)) =:= 0)) of
                    true -> {values, -1, nil};
                    false -> xav_amir_jtbl_load_site(Imap, S, al_wrap((Cur - 1)), DstReg, al_wrap((Rem - 1)))
                end
            end
        end
    end.

%% Verify pre-step at a jump-table `(44 dst base idx)` load that `0 <= unsigned(idx) < span` holds in `st`.
% -spec xav_amir_jtbl_bounds_err(list(), xai_amir_st(), string(), integer(), string(), integer()) -> string().
xav_amir_jtbl_bounds_err(Ins, St, Tlbl, Span, FnName, Idx) ->
    Ireg = xav_i3(Ins),
    Ubnds = al_at(St, 11),
    Um = al_at(St, 12),
    case (Span =< 0) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": jump-table dispatch " ++ Tlbl ++ " has non-positive span");
        false -> case ((Um band xav_bitm(Ireg)) =:= 0) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": jump-table dispatch " ++ Tlbl ++ " index " ++ xav_reg_name(Ireg) ++ " not proven in [0, " ++ al_str(Span) ++ ")");
            false -> case (maps:get(Ireg, Ubnds, nil) > Span) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": jump-table dispatch " ++ Tlbl ++ " index " ++ xav_reg_name(Ireg) ++ " bound " ++ al_str(maps:get(Ireg, Ubnds, nil)) ++ " exceeds table span " ++ al_str(Span));
                false -> ""
            end
        end
    end.

%% Exact SysV GPR arity (`1..4`, or `-1` if non-user-callable) for public `rt_ext_bytes_*` builtins emitted by user MIR.
%% Excludes internal helpers (`rt_ext_bytes_resolve`, `rt_ext_bytes_prescan_no_host*`) and data labels.
% local
% -spec xav_amir_rt_arity_ext_bytes(string()) -> integer().
xav_amir_rt_arity_ext_bytes(Nm) ->
    case (not ((al_len(Nm) >= 14) andalso al_truthy(string_eq_at(Nm, 0, "rt_ext_bytes_")))) of
        true -> -1;
        false -> case ((Nm =:= "rt_ext_bytes_p") orelse
            (Nm =:= "rt_ext_bytes_from_str") orelse
            (Nm =:= "rt_ext_bytes_len")) of
            true -> 1;
            false -> case ((Nm =:= "rt_ext_bytes_u8_at") orelse
                (Nm =:= "rt_ext_bytes_u16_at") orelse
                (Nm =:= "rt_ext_bytes_u32_at") orelse
                (Nm =:= "rt_ext_bytes_i64_at") orelse
                (Nm =:= "rt_ext_bytes_u64_at") orelse
                (Nm =:= "rt_ext_bytes_eq")) of
                true -> 2;
                false -> case ((Nm =:= "rt_ext_bytes_slice") orelse
                    (Nm =:= "rt_ext_bytes_to_str") orelse
                    (Nm =:= "rt_ext_bytes_eq_str_at")) of
                    true -> 3;
                    false -> case ((Nm =:= "rt_ext_bytes_crc32c") orelse
                        (Nm =:= "rt_ext_bytes_cmp_str_range") orelse
                        (Nm =:= "rt_ext_bytes_f32_dot_at") orelse
                        (Nm =:= "rt_ext_bytes_f32_l2_at") orelse
                        (Nm =:= "rt_ext_bytes_f32_dot_at_u") orelse
                        (Nm =:= "rt_ext_bytes_f32_l2_at_u")) of
                        true -> 4;
                        false -> -1
                    end
                end
            end
        end
    end.

%% Exact SysV GPR arity (`1..6`, or `-1` if non-user-callable) for public `rt_mut_bytes_*` builtins emitted by user MIR.
%% Excludes internal helpers (`rt_mut_bytes_resolve`, `rt_mut_bytes_src_resolve`, `rt_mut_bytes_vp8_fancy_strip`,
%% `rt_mut_bytes_color_strip420`, `rt_mut_bytes_wrap`) and data labels (`rt_mut_bytes_gen`).
% local
% -spec xav_amir_rt_arity_mut_bytes(string()) -> integer().
xav_amir_rt_arity_mut_bytes(Nm) ->
    case (not ((al_len(Nm) >= 14) andalso al_truthy(string_eq_at(Nm, 0, "rt_mut_bytes_")))) of
        true -> -1;
        false -> case ((Nm =:= "rt_mut_bytes_p") orelse (Nm =:= "rt_mut_bytes_len")) of
            true -> 1;
            false -> case ((Nm =:= "rt_mut_bytes_u8_at") orelse
                (Nm =:= "rt_mut_bytes_u16_at") orelse
                (Nm =:= "rt_mut_bytes_u32_at") orelse
                (Nm =:= "rt_mut_bytes_i64_at")) of
                true -> 2;
                false -> case ((Nm =:= "rt_mut_bytes_set_u8") orelse
                    (Nm =:= "rt_mut_bytes_set_u16") orelse
                    (Nm =:= "rt_mut_bytes_set_u32") orelse
                    (Nm =:= "rt_mut_bytes_set_i64")) of
                    true -> 3;
                    false -> case (Nm =:= "rt_mut_bytes_fill") of
                        true -> 4;
                        false -> case (Nm =:= "rt_mut_bytes_copy_from") of
                            true -> 5;
                            false -> case ((Nm =:= "rt_mut_bytes_swizzle4") orelse
                                (Nm =:= "rt_mut_bytes_color_conv") orelse
                                (Nm =:= "rt_mut_bytes_png_unfilter") orelse
                                (Nm =:= "rt_mut_bytes_yuv420_to_rgba")) of
                                true -> 6;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end
    end.

%% Non-prefix runtime lowering/ABI helpers explicitly emitted by AIR/x86-64 lowering for unprivileged user MIR.
%% Dispatches on byte 3 after confirming the "rt_" prefix for O(1) lookup with zero list allocation. Excludes the
%% raw-pointer runtime-internal helpers (rt_call_clo_vec, rt_big_cmp_abs, rt_cstr_to_num, rt_crc32c_hw, rt_el_core,
%% rt_ryu_ent_mv, rt_sha256_blocks_shani, rt_sha1_blocks_shani, rt_vref_f64s, rt_vref_i64s) and rt_error, which user MIR never calls.
% local
% -spec xav_amir_rt_core_allow_p(string()) -> boolean().
xav_amir_rt_core_allow_p(Lbl) ->
    case (al_len(Lbl) < 6) of
        true -> nil;
        false ->
            case al_at(Lbl, 3) of
                97 -> ((Lbl =:= "rt_alloc") orelse
                    (Lbl =:= "rt_alloc_slow") orelse
                    (Lbl =:= "rt_alloc_clo") orelse
                    (Lbl =:= "rt_arena_enter") orelse
                    (Lbl =:= "rt_arena_exit") orelse
                    (Lbl =:= "rt_arena_exit_mv") orelse
                    (Lbl =:= "rt_arena_unwind_to") orelse
                    (Lbl =:= "rt_arena_unwind_to_depth") orelse
                    (Lbl =:= "rt_add2") orelse
                    (Lbl =:= "rt_add2_fold"));
                98 -> (Lbl =:= "rt_bad_ret");
                99 -> ((Lbl =:= "rt_call_clo") orelse (Lbl =:= "rt_cmp") orelse (Lbl =:= "rt_cmp_i"));
                100 -> ((Lbl =:= "rt_div_zero") orelse (Lbl =:= "rt_div2"));
                101 -> ((Lbl =:= "rt_equal_bool") orelse (xav_amir_rt_arity_ext_bytes(Lbl) >= 0));
                102 -> ((Lbl =:= "rt_fx_ovf") orelse
                    (Lbl =:= "rt_f64_both") orelse
                    (Lbl =:= "rt_f64_box") orelse
                    (Lbl =:= "rt_f64_box_slow") orelse
                    (Lbl =:= "rt_f64_to_str_raw") orelse
                    (Lbl =:= "rt_f64_unbox") orelse
                    (Lbl =:= "rt_f64_from_i64_u") orelse
                    (Lbl =:= "rt_fma_soft_f64") orelse
                    (Lbl =:= "rt_fma_soft_f32") orelse
                    (Lbl =:= "rt_fmsub_soft_f64") orelse
                    (Lbl =:= "rt_fmsub_soft_f32") orelse
                    (Lbl =:= "rt_fma_soft_v2f64") orelse
                    (Lbl =:= "rt_fma_soft_v4f32") orelse
                    (Lbl =:= "rt_f16_to_f32") orelse
                    (Lbl =:= "rt_f32_to_f16") orelse
                    (Lbl =:= "rt_f16_widen_v") orelse
                    (Lbl =:= "rt_f16_narrow_v"));
                103 -> (Lbl =:= "rt_gc_oom");
                105 -> (Lbl =:= "rt_i64_to_val");
                109 -> ((Lbl =:= "rt_mul2") orelse
                    (Lbl =:= "rt_mul2_fold") orelse
                    (Lbl =:= "rt_mod2") orelse
                    (Lbl =:= "rt_map_get_str_range") orelse
                    (xav_amir_rt_arity_mut_bytes(Lbl) >= 0));
                110 -> (Lbl =:= "rt_neg");
                114 -> (Lbl =:= "rt_rem_slot");
                115 -> ((Lbl =:= "rt_sandbox_fuel_err") orelse
                    (Lbl =:= "rt_sandbox_tick") orelse
                    (Lbl =:= "rt_sb_cap_err") orelse
                    (Lbl =:= "rt_sb_stack_err") orelse
                    (Lbl =:= "rt_soft_f64_floor") orelse
                    (Lbl =:= "rt_soft_f64_ceil") orelse
                    (Lbl =:= "rt_soft_f64_trunc") orelse
                    (Lbl =:= "rt_soft_f64_round") orelse
                    (Lbl =:= "rt_sub2") orelse
                    (Lbl =:= "rt_sub2_fold") orelse
                    (Lbl =:= "rt_slice_chk") orelse
                    (Lbl =:= "rt_str_append2") orelse
                    (Lbl =:= "rt_str_range_eq") orelse
                    (Lbl =:= "rt_str_range_to_str") orelse
                    (Lbl =:= "rt_str_range_to_sym"));
                116 -> ((Lbl =:= "rt_tail_guard") orelse (Lbl =:= "rt_tail_guard_chk") orelse (Lbl =:= "rt_type_err"));
                117 -> ((Lbl =:= "rt_unwind_return") orelse (Lbl =:= "rt_u64_to_val"));
                118 -> ((Lbl =:= "rt_val_to_i64") orelse (Lbl =:= "rt_val_to_raw_i64"));
                119 -> ((Lbl =:= "rt_w1d_in_nursery") orelse
                    (Lbl =:= "rt_w1d_vec_writable") orelse
                    (Lbl =:= "rt_w1d_strbuf_writable") orelse
                    (Lbl =:= "rt_w1d_hash_seed") orelse
                    (Lbl =:= "rt_w1d_u64_to_val") orelse
                    (Lbl =:= "rt_w1d_i64_to_val") orelse
                    (Lbl =:= "rt_w1d_val_to_low_u64"));
                120 -> (Lbl =:= "rt_x64_wr_slow");
                _ -> nil
            end
    end.

%% Only names in the public ACR arity table are callable. Family prefixes are dispatch keys, not grants.
% local
% -spec xav_amir_rt_acr_allow_p(string()) -> boolean().
xav_amir_rt_acr_allow_p(Lbl) ->
    (xav_amir_rt_arity_acr(Lbl) >= 0).

%% Tier A FFI allowlist: the exact `rt_ffi_*` entrypoints the compiler emits for user MIR (src/xa_comp_mac.aln,
%% src/xa_air_lower*.aln, src/xa_be_x64*.aln), dispatched in O(1) on byte 7, so a new internal FFI helper (`*_raw`,
%% `*_slow`, cleanup, trap or sandbox-cap routines) is never user-callable by accident.
% local
% -spec xav_amir_rt_ffi_allow_p(string()) -> boolean().
xav_amir_rt_ffi_allow_p(Lbl) ->
    case (al_len(Lbl) < 9) of
        true -> nil;
        false ->
            case al_at(Lbl, 7) of
                97 -> (Lbl =:= "rt_ffi_alloc_buf");
                98 -> ((Lbl =:= "rt_ffi_bool_to_val") orelse (Lbl =:= "rt_ffi_box_f64"));
                99 -> ((Lbl =:= "rt_ffi_cleanup_pop_one") orelse
                    (Lbl =:= "rt_ffi_cleanup_unwind") orelse
                    (Lbl =:= "rt_ffi_clear_last_err") orelse
                    (Lbl =:= "rt_ffi_copy_at") orelse
                    (Lbl =:= "rt_ffi_cstr_to_val"));
                101 -> (Lbl =:= "rt_ffi_ext_bytes_wrap");
                102 -> ((Lbl =:= "rt_ffi_f64_dot_norm_ptr") orelse
                    (Lbl =:= "rt_ffi_f64_dot_ptr") orelse
                    (Lbl =:= "rt_ffi_f64_dot_ptr_u") orelse
                    (Lbl =:= "rt_ffi_find_json_special") orelse
                    (Lbl =:= "rt_ffi_free_buf"));
                104 -> ((Lbl =:= "rt_ffi_handle_new") orelse
                    (Lbl =:= "rt_ffi_handle_get") orelse
                    (Lbl =:= "rt_ffi_handle_set") orelse
                    (Lbl =:= "rt_ffi_handle_take") orelse
                    (Lbl =:= "rt_ffi_handle_put") orelse
                    (Lbl =:= "rt_ffi_handle_poison") orelse
                    (Lbl =:= "rt_ffi_handle_free") orelse
                    (Lbl =:= "rt_ffi_handle_valid_p"));
                105 -> (Lbl =:= "rt_ffi_i64_to_val");
                109 -> ((Lbl =:= "rt_ffi_memcpy") orelse (Lbl =:= "rt_ffi_memeq") orelse (Lbl =:= "rt_ffi_memset"));
                110 -> (Lbl =:= "rt_ffi_null_ptr");
                112 -> ((Lbl =:= "rt_ffi_parse_f64_to") orelse
                    (Lbl =:= "rt_ffi_parse_i64_to") orelse
                    (Lbl =:= "rt_ffi_ptr_add") orelse
                    (Lbl =:= "rt_ffi_ptr_null_p"));
                114 -> ((Lbl =:= "rt_ffi_read_bytes") orelse
                    (Lbl =:= "rt_ffi_read_cstr") orelse
                    (Lbl =:= "rt_ffi_read_f32") orelse
                    (Lbl =:= "rt_ffi_read_f64") orelse
                    (Lbl =:= "rt_ffi_read_f64_vec") orelse
                    (Lbl =:= "rt_ffi_read_f64_vec_into") orelse
                    (Lbl =:= "rt_ffi_read_i32") orelse
                    (Lbl =:= "rt_ffi_read_i64") orelse
                    (Lbl =:= "rt_ffi_read_i64_fx") orelse
                    (Lbl =:= "rt_ffi_read_i64_vec") orelse
                    (Lbl =:= "rt_ffi_read_leb128_to") orelse
                    (Lbl =:= "rt_ffi_read_str") orelse
                    (Lbl =:= "rt_ffi_read_u32") orelse
                    (Lbl =:= "rt_ffi_read_u32_be") orelse
                    (Lbl =:= "rt_ffi_read_u64_be") orelse
                    (Lbl =:= "rt_ffi_read_u8") orelse
                    (Lbl =:= "rt_ffi_read_zigzag_array") orelse
                    (Lbl =:= "rt_ffi_read_zigzag_to"));
                115 -> ((Lbl =:= "rt_ffi_scan_copy_json_str") orelse
                    (Lbl =:= "rt_ffi_secret_alloc") orelse
                    (Lbl =:= "rt_ffi_set_last_err") orelse
                    (Lbl =:= "rt_ffi_set_last_err_val") orelse
                    (Lbl =:= "rt_ffi_skip_json_ws") orelse
                    (Lbl =:= "rt_ffi_span_eq") orelse
                    (Lbl =:= "rt_ffi_state_get") orelse
                    (Lbl =:= "rt_ffi_state_set"));
                117 -> (Lbl =:= "rt_ffi_u64_to_val");
                118 -> ((Lbl =:= "rt_ffi_val_to_bool") orelse
                    (Lbl =:= "rt_ffi_val_to_cstr_buf") orelse
                    (Lbl =:= "rt_ffi_val_to_f32") orelse
                    (Lbl =:= "rt_ffi_val_to_f64") orelse
                    (Lbl =:= "rt_ffi_val_to_i32") orelse
                    (Lbl =:= "rt_ffi_val_to_i64") orelse
                    (Lbl =:= "rt_ffi_val_to_u32") orelse
                    (Lbl =:= "rt_ffi_val_to_u64"));
                119 -> ((Lbl =:= "rt_ffi_write_bytes") orelse
                    (Lbl =:= "rt_ffi_write_f32") orelse
                    (Lbl =:= "rt_ffi_write_f64") orelse
                    (Lbl =:= "rt_ffi_write_f64_vec") orelse
                    (Lbl =:= "rt_ffi_write_i32") orelse
                    (Lbl =:= "rt_ffi_write_i64") orelse
                    (Lbl =:= "rt_ffi_write_i64_dec") orelse
                    (Lbl =:= "rt_ffi_write_i64_vec") orelse
                    (Lbl =:= "rt_ffi_write_leb128") orelse
                    (Lbl =:= "rt_ffi_write_u32_be") orelse
                    (Lbl =:= "rt_ffi_write_u64_be") orelse
                    (Lbl =:= "rt_ffi_write_u8") orelse
                    (Lbl =:= "rt_ffi_write_zigzag") orelse
                    (Lbl =:= "rt_ffi_write_zigzag_array") orelse
                    (Lbl =:= "rt_ffi_write_zigzag_from"));
                122 -> (Lbl =:= "rt_ffi_zeroize");
                _ -> nil
            end
    end.

%% True when `lbl` is a runtime-internal argument-taking `rt_err_*` helper that compiled user MIR never calls directly
%% (user MIR only emits `rt_err_i64_val` and 0-argument error traps).
% local
% -spec xav_amir_rt_internal_err_p(string()) -> boolean().
xav_amir_rt_internal_err_p(Lbl) ->
    case (al_len(Lbl) >= 10) of
        true ->
            case al_truthy(string_eq_at(Lbl, 0, "rt_err_")) of
                true ->
                    ((Lbl =:= "rt_err_i64_msg") orelse
                        (Lbl =:= "rt_err_arity_clo") orelse
                        (Lbl =:= "rt_err_vsz") orelse
                        (Lbl =:= "rt_err_expects") orelse
                        (Lbl =:= "rt_err_len_type") orelse
                        (Lbl =:= "rt_err_not_f64") orelse
                        (Lbl =:= "rt_err_not_i64v") orelse
                        (Lbl =:= "rt_err_not_f64v") orelse
                        (Lbl =:= "rt_err_not_f32v") orelse
                        (Lbl =:= "rt_err_not_i32v") orelse
                        (Lbl =:= "rt_err_not_u8v"));
                false -> nil
            end;
        false -> nil
    end.

%% Tier A fast path for an `rt_*` string already cleared by `internal-unwind-p` and `rt-data-lbl-p`.
%% Explicitly excludes runtime-internal argument-taking `rt_err_*` helpers and `pal_`/`lib_` sub-prefixes.
% local
% -spec xav_amir_rt_callable_fast_p(string()) -> boolean().
xav_amir_rt_callable_fast_p(Lbl) ->
    case al_truthy(xav_amir_rt_internal_err_p(Lbl)) of
        true -> nil;
        false -> case al_truthy(string_eq_at(Lbl, 0, "rt_b_")) of
            true -> ((not al_truthy(string_eq_at(Lbl, 5, "pal_"))) andalso
                (not al_truthy(string_eq_at(Lbl, 5, "lib_"))));
            false -> case al_truthy(xav_trap_label_p(Lbl)) of
                true -> true;
                false -> case al_truthy(string_eq_at(Lbl, 0, "rt_err_")) of
                    true -> true;
                    false -> case al_truthy(string_eq_at(Lbl, 0, "rt_prim_")) of
                        true -> true;
                        false -> case al_truthy(string_eq_at(Lbl, 0, "rt_fbip_")) of
                            true -> ((not al_truthy(string_eq_at(Lbl, 8, "pal_"))) andalso
                                (not al_truthy(string_eq_at(Lbl, 8, "lib_"))));
                            false -> case al_truthy(string_eq_at(Lbl, 0, "rt_ffi_")) of
                                true -> xav_amir_rt_ffi_allow_p(Lbl);
                                false -> case al_truthy(string_eq_at(Lbl, 0, "rt_acr_")) of
                                    true -> xav_amir_rt_acr_allow_p(Lbl);
                                    false -> xav_amir_rt_core_allow_p(Lbl)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tier A (default): true when `lbl` is an audited user-callable `rt_*` runtime entrypoint.
%% Rejects all `rt_pal_*`, `rt_gc_run`, `rt_old_alloc`, `rt_w1s_*`, `rt_w2s_*`, `rt_w2p_*`,
%% `rt_acr_reactor_*`, `rt_acr_slab_*`, `rt_acr_uring_*`, `rt_acr_ctx_*`, `rt_lib_*`, `rt_perm_*`,
%% `rt_clone_thread`, `rt_jit_invoke_tramp`, raw internal FFI/ACR/crypto helpers, and any uncatalogued symbol.
% -spec xav_amir_rt_callable_p(any()) -> boolean().
xav_amir_rt_callable_p(Lbl) ->
    case (not is_list(Lbl)) of
        true -> nil;
        false -> case (not al_truthy(string_eq_at(Lbl, 0, "rt_"))) of
            true -> true;
            false -> case al_truthy(xav_amir_internal_unwind_p(Lbl)) of
                true -> nil;
                false -> case al_truthy(xav_amir_rt_data_lbl_p(Lbl)) of
                    true -> nil;
                    false -> xav_amir_rt_callable_fast_p(Lbl)
                end
            end
        end
    end.

%% True when a `rt_b_*` or `rt_clo_*` suffix names an effectful builtin (IO/FS/Net/Exec/Actors/JIT/FFI).
%% Dispatches on the first byte of `suf` so pure builtins reject in 1-4 prefix checks.
% local
% -spec xav_amir_effectful_builtin_suffix_p(string()) -> boolean().
xav_amir_effectful_builtin_suffix_p(Suf) ->
    case (al_len(Suf) =:= 0) of
        true -> nil;
        false ->
            case al_at(Suf, 0) of
                97 -> string_eq_at(Suf, 0, "append_file");
                98 -> string_eq_at(Suf, 0, "bytes_write_file");
                99 -> string_eq_at(Suf, 0, "cli_args");
                100 -> string_eq_at(Suf, 0, "demonitor");
                101 -> case string_eq_at(Suf, 0, "exit_signal") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case string_eq_at(Suf, 0, "eval") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                string_eq_at(Suf, 0, "exit")
                        end
                end;
                102 -> case string_eq_at(Suf, 0, "fd_") of
                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                    _ ->
                        case string_eq_at(Suf, 0, "ffi_") of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                case string_eq_at(Suf, 0, "future") of
                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                    _ ->
                                        string_eq_at(Suf, 0, "force")
                                end
                        end
                end;
                103 -> string_eq_at(Suf, 0, "getenv");
                108 -> case string_eq_at(Suf, 0, "link") of
                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                    _ ->
                        case string_eq_at(Suf, 0, "load") of
                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                            _ ->
                                string_eq_at(Suf, 0, "lib_")
                        end
                end;
                109 -> case string_eq_at(Suf, 0, "mmap_") of
                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                    _ ->
                        case string_eq_at(Suf, 0, "monitor") of
                            AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                            _ ->
                                case string_eq_at(Suf, 0, "monotonic_") of
                                    AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                    _ ->
                                        string_eq_at(Suf, 0, "make_pid")
                                end
                        end
                end;
                110 -> string_eq_at(Suf, 0, "node_");
                112 -> case string_eq_at(Suf, 0, "proc_") of
                    AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                    _ ->
                        case string_eq_at(Suf, 0, "print") of
                            AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                            _ ->
                                case string_eq_at(Suf, 0, "pid_alive") of
                                    AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                    _ ->
                                        case string_eq_at(Suf, 0, "par_run") of
                                            AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                            _ ->
                                                case string_eq_at(Suf, 0, "pmap") of
                                                    AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                    _ ->
                                                        case string_eq_at(Suf, 0, "pfold") of
                                                            AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                            _ ->
                                                                string_eq_at(Suf, 0, "pal_")
                                                        end
                                                end
                                        end
                                end
                        end
                end;
                114 -> case string_eq_at(Suf, 0, "read_") of
                    AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                    _ ->
                        string_eq_at(Suf, 0, "recv")
                end;
                115 -> case string_eq_at(Suf, 0, "sys_") of
                    AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                    _ ->
                        case string_eq_at(Suf, 0, "shm_") of
                            AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                            _ ->
                                case string_eq_at(Suf, 0, "spawn") of
                                    AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                    _ ->
                                        case string_eq_at(Suf, 0, "send") of
                                            AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                            _ ->
                                                case string_eq_at(Suf, 0, "self") of
                                                    AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                    _ ->
                                                        case string_eq_at(Suf, 0, "sleep") of
                                                            AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                            _ ->
                                                                case string_eq_at(Suf, 0, "secret_slot_random") of
                                                                    AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                    _ ->
                                                                        string_eq_at(Suf, 0, "secret_slot_from_ffi")
                                                                end
                                                        end
                                                end
                                        end
                                end
                        end
                end;
                116 -> case string_eq_at(Suf, 0, "tcp_") of
                    AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                    _ ->
                        case string_eq_at(Suf, 0, "tcp6_") of
                            AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                            _ ->
                                string_eq_at(Suf, 0, "trap_exit")
                        end
                end;
                117 -> case string_eq_at(Suf, 0, "udp_") of
                    AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                    _ ->
                        case string_eq_at(Suf, 0, "unix_") of
                            AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                            _ ->
                                case string_eq_at(Suf, 0, "uring_") of
                                    AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                    _ ->
                                        string_eq_at(Suf, 0, "unlink")
                                end
                        end
                end;
                119 -> case string_eq_at(Suf, 0, "write_") of
                    AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                    _ ->
                        string_eq_at(Suf, 0, "wall_")
                end;
                120 -> case string_eq_at(Suf, 0, "xa_jit_") of
                    AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                    _ ->
                        string_eq_at(Suf, 0, "xa_try")
                end;
                _ -> nil
            end
    end.

%% Tier B fast path for an `rt_*` string already cleared by Tier A (`xav-amir-rt-callable-fast-p`).
% local
% -spec xav_amir_rt_strict_unpriv_fast_p(string()) -> boolean().
xav_amir_rt_strict_unpriv_fast_p(Lbl) ->
    case al_truthy(string_eq_at(Lbl, 0, "rt_b_")) of
        true -> (not al_truthy(xav_amir_effectful_builtin_suffix_p(al_sub(Lbl, 5, al_len(Lbl)))));
        false -> case al_truthy(string_eq_at(Lbl, 0, "rt_ffi_")) of
            true -> nil;
            false -> case al_truthy(string_eq_at(Lbl, 0, "rt_fbip_ffi_")) of
                true -> nil;
                false -> case al_truthy(string_eq_at(Lbl, 0, "rt_acr_")) of
                    true -> nil;
                    false -> true
                end
            end
        end
    end.

%% Tier B (`--strict-unpriv`): true when `lbl` is permitted in capability-free pure unprivileged MIR.
%% Rejects all `rt_ffi_*`, `rt_fbip_ffi_*`, `rt_acr_*`, and effectful `rt_b_*` entrypoints.
% -spec xav_amir_rt_strict_unpriv_p(any()) -> boolean().
xav_amir_rt_strict_unpriv_p(Lbl) ->
    case (not al_truthy(xav_amir_rt_callable_p(Lbl))) of
        true -> nil;
        false -> case (not is_list(Lbl)) of
            true -> nil;
            false -> case (not al_truthy(string_eq_at(Lbl, 0, "rt_"))) of
                true -> true;
                false -> xav_amir_rt_strict_unpriv_fast_p(Lbl)
            end
        end
    end.

%% Tier B (`--strict-unpriv`): true when static builtin closure `lbl` (`rt_clo_*`) is pure and may be materialized.
% -spec xav_amir_clo_strict_unpriv_p(any()) -> boolean().
xav_amir_clo_strict_unpriv_p(Lbl) ->
    case (not is_list(Lbl)) of
        true -> true;
        false -> case al_truthy(string_eq_at(Lbl, 0, "rt_acr_clo_")) of
            true -> nil;
            false -> case (not al_truthy(string_eq_at(Lbl, 0, "rt_clo_"))) of
                true -> true;
                false -> (not al_truthy(xav_amir_effectful_builtin_suffix_p(al_sub(Lbl, 7, al_len(Lbl)))))
            end
        end
    end.

%% Tier B (`--strict-unpriv`): true when `lbl` names an unverified cross-unit symbol: a label outside `rt_*` and
%% outside this dump's function entries that carries an XAO object prefix, a cross-unit `xfn_`/`xfn:` entry, or a
%% bare exported closure `xclo:<name>` whose `xfn:<name>` this dump does not define.
% -spec xav_amir_strict_cross_unit_lbl_p(any(), xai_str_set()) -> boolean().
xav_amir_strict_cross_unit_lbl_p(Lbl, FnEntries) ->
    case (not is_list(Lbl)) of
        true -> nil;
        false -> case al_truthy(string_eq_at(Lbl, 0, "rt_")) of
            true -> nil;
            false -> case maps:is_key(Lbl, FnEntries) of
                true -> nil;
                false -> case (xav_amir_objpfx_len(Lbl) > 0) of
                    true -> true;
                    false -> case (al_truthy(string_eq_at(Lbl, 0, "xfn_")) orelse al_truthy(string_eq_at(Lbl, 0, "xfn:"))) of
                        true -> true;
                        false -> case al_truthy(string_eq_at(Lbl, 0, "xclo:")) of
                            true -> (not maps:is_key(("xfn:" ++ al_sub(Lbl, 5, al_len(Lbl))), FnEntries));
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% True when any 8-byte aligned frame slot in `[lo, hi)` is tagged raw, uninitialized, or a dead call-clobbered spill.
% local
% -spec xav_amir_staged_slots_bad_p(xai_rslots_map(), integer(), integer()) -> boolean().
xav_amir_staged_slots_bad_p(Rslots, Lo, Hi) ->
    case (Lo >= Hi) of
        true -> nil;
        false -> case al_truthy(begin
            V = xav_rs_get(Rslots, Lo),
            ((not (V =:= nil orelse V =:= [])) andalso
                (not (V =:= nfx)) andalso
                (not (V =:= 'nfx-nil')) andalso
                (not (V =:= fx)))
        end) of
            true -> true;
            false -> xav_amir_staged_slots_bad_p(Rslots, al_wrap((Lo + 8)), Hi)
        end
    end.

%% Check staged-argument frame window for `(count-reg, base-reg)`: fails closed unless `count-reg` has a proven
%% unsigned upper bound `N = ub - 1`. When `N == 0`, `base-reg` is never dereferenced; when `N > 0`, `base-reg`
%% MUST be a tracked frame pointer at an aligned offset inside both the allocated stack `[rsp+8 .. -8)` and the
%% counted GC-slot window `[rbp - 8*(nslots+1) .. rbp - 8)` whose entire footprint `[off .. off + 8*N)` holds
%% initialized tagged values and stays strictly below `-8`.
% local
% -spec xav_amir_staged_window_err(xai_amir_st(), integer(), integer(), string(), string(), integer()) -> string().
xav_amir_staged_window_err(St, CntReg, BaseReg, Tgt, FnName, Idx) ->
    Fpm = al_at(St, 10),
    Ubnds = al_at(St, 11),
    Um = al_at(St, 12),
    Flags = al_at(St, 2),
    Framed = xav_flag_pm(Flags, 1),
    HasPushi = xav_flag_pm(Flags, 2),
    Nslots = al_at(St, 1),
    Be = case (al_len(Fpm) =:= 0) of
        true -> nil;
        false -> al_map_get_or(Fpm, BaseReg, nil)
    end,
    case ((Um band xav_bitm(CntReg)) =:= 0) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": staged-array count in " ++ xav_reg_name(CntReg) ++ " has no proven upper bound for " ++ Tgt);
        false -> MaxCnt = al_wrap((maps:get(CntReg, Ubnds, nil) - 1)),
        case (MaxCnt =< 0) of
            true -> "";
            false -> case ((Be =:= nil orelse Be =:= []) orelse
                (not al_truthy(Framed)) orelse
                (not al_truthy(HasPushi)) orelse
                (not is_number(Be))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": staged-array base in " ++ xav_reg_name(BaseReg) ++ " is not a counted frame pointer for " ++ Tgt);
                false -> RbpOff = al_wrap((Be + 8)),
                GcLo = al_wrap((-8 * al_wrap((Nslots + 1)))),
                EndOff = al_wrap((RbpOff + al_wrap((8 * MaxCnt)))),
                case (RbpOff < al_wrap((al_at(St, 0) + 8))) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": staged-array base [rbp" ++ al_str(RbpOff) ++ "] below allocated stack rsp for " ++ Tgt);
                    false -> case ((RbpOff < GcLo) orelse (RbpOff >= -8) orelse (not ((RbpOff band 7) =:= 0))) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": staged-array base [rbp" ++ al_str(RbpOff) ++ "] outside counted GC window for " ++ Tgt);
                        false -> case (EndOff > -8) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": staged-array footprint [rbp" ++ al_str(RbpOff) ++ " + " ++ al_str(al_wrap((8 * MaxCnt))) ++ ") overlaps protected frame header for " ++ Tgt);
                            false -> case al_truthy(xav_amir_staged_slots_bad_p(al_at(St, 6), RbpOff, EndOff)) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": staged-array footprint [rbp" ++ al_str(RbpOff) ++ ".." ++ al_str(EndOff) ++ ") contains raw/uninit slot for " ++ Tgt);
                                false -> ""
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check one SysV/closure argument register `r` at a call/jmp to `tgt` (or indirect when `tgt` is nil).
% local
% -spec xav_amir_check_arg_reg(integer(), xai_fp_map(), integer(), any(), integer(), integer(), integer(), string(), integer()) -> string().
xav_amir_check_arg_reg(R, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx) ->
    Bit = xav_bitm(R),
    case ((not (R =:= AllowTcR)) andalso maps:is_key(al_wrap((R + 16)), Fpm)) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": thread-context pointer passed in " ++ xav_reg_name(R) ++ " to " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> al_str(Tgt)
end);
        false -> case (not ((al_map_get_or(Fpm, 36, 0) band Bit) =:= 0)) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": local code label passed in " ++ xav_reg_name(R) ++ " to " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> al_str(Tgt)
end);
            false -> case ((not (R =:= AllowElblR)) andalso (not ((al_map_get_or(Fpm, 37, 0) band Bit) =:= 0))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": rip-relative label address passed in " ++ xav_reg_name(R) ++ " to " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> al_str(Tgt)
end);
                false -> case ((not (R =:= AllowFrameR)) andalso maps:is_key(R, Fpm)) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": frame pointer passed in " ++ xav_reg_name(R) ++ " to " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> al_str(Tgt)
end);
                    false -> case ((not ((Dm band Bit) =:= 0)) andalso al_truthy(xav_amir_clob_arg_checked_p(Tgt, R))) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": call-clobbered register passed in " ++ xav_reg_name(R) ++ " to " ++ al_str(Tgt));
                        false -> ""
                    end
                end
            end
        end
    end.

%% True when a call-clobbered dead register (state slot 13) in `r` must be rejected at a transfer to `tgt`: every
%% direct target but an indirect one (`nil`, whose arity is unknown), the published multi-value return registers
%% (checked through the slot-13 publication bad flag instead), r10 of rt_call_clo (an output there) and the
%% forwarded argument registers of rt_tail_guard (checked against the tail callee, xav-amir-tg-clob-err).
% local
% -spec xav_amir_clob_arg_checked_p(any(), integer()) -> boolean().
xav_amir_clob_arg_checked_p(Tgt, R) ->
    case (Tgt =:= nil orelse Tgt =:= []) of
        true -> nil;
        false -> case (Tgt =:= "<mv-return>") of
            true -> nil;
            false -> case (Tgt =:= "rt_call_clo") of
                true -> (not (R =:= 10));
                false -> case (Tgt =:= "rt_tail_guard") of
                    true -> (R =:= 11);
                    false -> true
                end
            end
        end
    end.

%% Check every GPR set in `mask` (ascending register order) at a transfer to `tgt` with xav-amir-check-arg-reg.
% -spec xav_amir_check_mask_regs(integer(), integer(), xai_fp_map(), integer(), any(), integer(), integer(), integer(), string(), integer()) -> string().
xav_amir_check_mask_regs(Mask, R, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx) ->
    case ((Mask =:= 0) orelse (R >= 16)) of
        true -> "";
        false -> case ((Mask band 1) =:= 0) of
            true -> xav_amir_check_mask_regs(
                (Mask bsr 1),
                al_wrap((R + 1)),
                Fpm,
                Dm,
                Tgt,
                AllowFrameR,
                AllowElblR,
                AllowTcR,
                FnName,
                Idx
            );
            false -> E = xav_amir_check_arg_reg(R, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx),
            case (not (E =:= "")) of
                true -> E;
                false ->
                    xav_amir_check_mask_regs(
                        (Mask bsr 1),
                        al_wrap((R + 1)),
                        Fpm,
                        Dm,
                        Tgt,
                        AllowFrameR,
                        AllowElblR,
                        AllowTcR,
                        FnName,
                        Idx
                    )
            end
        end
    end.

%% Check the first `n` SysV GPR argument registers (`rdi, rsi, rdx, rcx, r8, r9`) in exact order with zero list allocation.
% local
% -spec xav_amir_check_sysv_n(integer(), xai_fp_map(), integer(), any(), integer(), integer(), integer(), string(), integer()) -> string().
xav_amir_check_sysv_n(N, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx) ->
    case (N =< 0) of
        true -> "";
        false ->
            E1 = xav_amir_check_arg_reg(7, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx),
            case ((not (E1 =:= "")) orelse (N =< 1)) of
                true -> E1;
                false ->
                    E2 = xav_amir_check_arg_reg(6, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx),
                    case ((not (E2 =:= "")) orelse (N =< 2)) of
                        true -> E2;
                        false ->
                            E3 = xav_amir_check_arg_reg(2, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx),
                            case ((not (E3 =:= "")) orelse (N =< 3)) of
                                true -> E3;
                                false ->
                                    E4 = xav_amir_check_arg_reg(1, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx),
                                    case ((not (E4 =:= "")) orelse (N =< 4)) of
                                        true -> E4;
                                        false ->
                                            E5 = xav_amir_check_arg_reg(8, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx),
                                            case ((not (E5 =:= "")) orelse (N =< 5)) of
                                                true -> E5;
                                                false -> xav_amir_check_arg_reg(9, Fpm, Dm, Tgt, AllowFrameR, AllowElblR, AllowTcR, FnName, Idx)
                                            end
                                    end
                            end
                    end
            end
    end.

%% Check closure-call argument registers `(7, 6, 2, 10)` in exact order with zero list allocation.
% local
% -spec xav_amir_check_clo_regs(xai_fp_map(), integer(), any(), integer(), string(), integer()) -> string().
xav_amir_check_clo_regs(Fpm, Dm, Tgt, AllowFrameR, FnName, Idx) ->
    E = xav_amir_check_sysv_n(3, Fpm, Dm, Tgt, AllowFrameR, -1, -1, FnName, Idx),
    case (not (E =:= "")) of
        true -> E;
        false -> xav_amir_check_arg_reg(10, Fpm, Dm, Tgt, AllowFrameR, -1, -1, FnName, Idx)
    end.

%% Check `rt_tail_guard` argument registers `(7, 6, 2, 1, 8, 9, 10, 0, 11)` in exact order with zero list allocation.
% local
% -spec xav_amir_check_tg_regs(xai_fp_map(), integer(), any(), string(), integer()) -> string().
xav_amir_check_tg_regs(Fpm, Dm, Tgt, FnName, Idx) ->
    E = xav_amir_check_sysv_n(6, Fpm, Dm, Tgt, -1, 11, -1, FnName, Idx),
    case (not (E =:= "")) of
        true -> E;
        false ->
            E7 = xav_amir_check_arg_reg(10, Fpm, Dm, Tgt, -1, 11, -1, FnName, Idx),
            case (not (E7 =:= "")) of
                true -> E7;
                false ->
                    E8 = xav_amir_check_arg_reg(0, Fpm, Dm, Tgt, -1, 11, -1, FnName, Idx),
                    case (not (E8 =:= "")) of
                        true -> E8;
                        false -> xav_amir_check_arg_reg(11, Fpm, Dm, Tgt, -1, 11, -1, FnName, Idx)
                    end
            end
    end.

%% Exact fixed arity for `rt_b_*` helpers (low char buckets 'a'..'i', mirroring `xa-be-x64-rt-fixed-arity-b-lo`).
% local
% -spec xav_amir_rt_arity_b_lo(string(), integer()) -> integer().
xav_amir_rt_arity_b_lo(Nm, C5) ->
    case C5 of
        97 -> case (Nm =:= "rt_b_assoc") of
            true -> 2;
            false -> case (Nm =:= "rt_b_append_file") of
                true -> 2;
                false -> case (Nm =:= "rt_b_at") of
                    true -> 2;
                    false -> case (Nm =:= "rt_b_adler32_combine") of
                        true -> 3;
                        false -> case (Nm =:= "rt_b_adler32_update") of
                            true -> 4;
                            false -> -1
                        end
                    end
                end
            end
        end;
        98 -> case ((Nm =:= "rt_b_bytes_byte") orelse
            (Nm =:= "rt_b_bytes_u32") orelse
            (Nm =:= "rt_b_bytes_u64") orelse
            (Nm =:= "rt_b_bytes_concat") orelse
            (Nm =:= "rt_b_bits_to_f64") orelse
            (Nm =:= "rt_b_bytes_ascii_upcase") orelse
            (Nm =:= "rt_b_bytes_ascii_downcase") orelse
            (Nm =:= "rt_b_bytes_keccak_f1600") orelse
            (Nm =:= "rt_b_bytes_sha512") orelse
            (Nm =:= "rt_b_bytes_sha384") orelse
            (Nm =:= "rt_b_bytes_sha1") orelse
            (Nm =:= "rt_b_bytes_hmac_sha256_init") orelse
            (Nm =:= "rt_b_bytes_sha256_midstate") orelse
            (Nm =:= "rt_b_bytes_keccak_f1600_4x")) of
            true -> 1;
            false -> case ((Nm =:= "rt_b_bytes_u32_at") orelse
                (Nm =:= "rt_b_bytes_u64_at") orelse
                (Nm =:= "rt_b_bytes_i64_at") orelse
                (Nm =:= "rt_b_bytes_u16_at") orelse
                (Nm =:= "rt_b_bytes_u56_at") orelse
                (Nm =:= "rt_b_bytes_u16be_at") orelse
                (Nm =:= "rt_b_bytes_u32be_at") orelse
                (Nm =:= "rt_b_bytes_f64_at") orelse
                (Nm =:= "rt_b_bytes_f32_at") orelse
                (Nm =:= "rt_b_bytes_f64be_at") orelse
                (Nm =:= "rt_b_bytes_skip_ws") orelse
                (Nm =:= "rt_b_bytes_find_non_ascii") orelse
                (Nm =:= "rt_b_bytes_scan_atom") orelse
                (Nm =:= "rt_b_bytes_find_html_special") orelse
                (Nm =:= "rt_b_bytes_aes128_ecb_block") orelse
                (Nm =:= "rt_b_bytes_aes256_ecb_block") orelse
                (Nm =:= "rt_b_bytes_aes128_ecb_decrypt_block") orelse
                (Nm =:= "rt_b_bytes_aes256_ecb_decrypt_block") orelse
                (Nm =:= "rt_b_bytes_hmac_sha1") orelse
                (Nm =:= "rt_b_bytes_hmac_sha256_mac")) of
                true -> 2;
                false -> case ((Nm =:= "rt_b_bytes_patch_u32") orelse
                    (Nm =:= "rt_b_bytes_write_file") orelse
                    (Nm =:= "rt_b_bytes_find_byte") orelse
                    (Nm =:= "rt_b_bytes_find_json_special") orelse
                    (Nm =:= "rt_b_bytes_skip_json_ws") orelse
                    (Nm =:= "rt_b_bytes_from_tvec") orelse
                    (Nm =:= "rt_b_bytes_to_i64_vec") orelse
                    (Nm =:= "rt_b_bytes_to_f64_vec") orelse
                    (Nm =:= "rt_b_bytes_to_i32_vec") orelse
                    (Nm =:= "rt_b_bytes_to_f32_vec") orelse
                    (Nm =:= "rt_b_bytes_crc32c") orelse
                    (Nm =:= "rt_b_bytes_keccak_absorb") orelse
                    (Nm =:= "rt_b_bytes_blake2b") orelse
                    (Nm =:= "rt_b_bytes_aes128_cbc_mac") orelse
                    (Nm =:= "rt_b_bytes_aes128_ctr32be") orelse
                    (Nm =:= "rt_b_bytes_modexp_ct")) of
                    true -> 3;
                    false -> case ((Nm =:= "rt_b_bytes_find_byte_in") orelse
                        (Nm =:= "rt_b_bytes_xxh32") orelse
                        (Nm =:= "rt_b_bytes_xxh64") orelse
                        (Nm =:= "rt_b_bytes_xxh64_low") orelse
                        (Nm =:= "rt_b_bytes_aes128_gcm_seal") orelse
                        (Nm =:= "rt_b_bytes_aes128_gcm_open") orelse
                        (Nm =:= "rt_b_bytes_aes256_gcm_seal") orelse
                        (Nm =:= "rt_b_bytes_aes256_gcm_open") orelse
                        (Nm =:= "rt_b_bytes_aes128_gcm_seal_iv") orelse
                        (Nm =:= "rt_b_bytes_aes128_gcm_open_iv") orelse
                        (Nm =:= "rt_b_bytes_aes256_gcm_seal_iv") orelse
                        (Nm =:= "rt_b_bytes_aes256_gcm_open_iv") orelse
                        (Nm =:= "rt_b_bytes_chacha20_poly1305_seal") orelse
                        (Nm =:= "rt_b_bytes_chacha20_poly1305_open") orelse
                        (Nm =:= "rt_b_bytes_aes256_gcm_siv_seal") orelse
                        (Nm =:= "rt_b_bytes_aes256_gcm_siv_open") orelse
                        (Nm =:= "rt_b_bytes_keccak_sponge") orelse
                        (Nm =:= "rt_b_bytes_keccak_xof4x") orelse
                        (Nm =:= "rt_b_bytes_sha256_slice")) of
                        true -> 4;
                        false -> case ((Nm =:= "rt_b_bytes_blake2b_param") orelse (Nm =:= "rt_b_bytes_sha256_from_midstate")) of
                            true -> 5;
                            false -> -1
                        end
                    end
                end
            end
        end;
        99 -> case (Nm =:= "rt_b_cons") of
            true -> 2;
            false -> case (Nm =:= "rt_b_char_code_at") of
                true -> 2;
                false -> case (Nm =:= "rt_b_cli_args") of
                    true -> 0;
                    false -> case ((Nm =:= "rt_b_car") orelse
                        (Nm =:= "rt_b_cdr") orelse
                        (Nm =:= "rt_b_cadr") orelse
                        (Nm =:= "rt_b_cddr") orelse
                        (Nm =:= "rt_b_caar") orelse
                        (Nm =:= "rt_b_cdar") orelse
                        (Nm =:= "rt_b_char_code")) of
                        true -> 1;
                        false -> case ((Nm =:= "rt_b_crc32c_str") orelse
                            (Nm =:= "rt_b_crc32c_u8_vec") orelse
                            (Nm =:= "rt_b_crc32_ieee_str") orelse
                            (Nm =:= "rt_b_crc32_ieee_u8_vec")) of
                            true -> 4;
                            false -> -1
                        end
                    end
                end
            end
        end;
        101 -> case ((Nm =:= "rt_b_eq") orelse (Nm =:= "rt_b_equal") orelse (Nm =:= "rt_b_elt")) of
            true -> 2;
            false -> case (Nm =:= "rt_b_ext_bytes_f32_beam_search") of
                true -> 4;
                false -> case (Nm =:= "rt_b_ext_bytes_f32_certify_slab") of
                    true -> 5;
                    false -> case (Nm =:= "rt_b_ext_bytes_f32_dot_batch") of
                        true -> 6;
                        false -> -1
                    end
                end
            end
        end;
        102 -> case ((Nm =:= "rt_b_functionp") orelse
            (Nm =:= "rt_b_futurep") orelse
            (Nm =:= "rt_b_fixnump") orelse
            (Nm =:= "rt_b_f64p") orelse
            (Nm =:= "rt_b_f64_vecp") orelse
            (Nm =:= "rt_b_f32_vecp") orelse
            (Nm =:= "rt_b_f64") orelse
            (Nm =:= "rt_b_f64_i64") orelse
            (Nm =:= "rt_b_f64_to_int") orelse
            (Nm =:= "rt_b_f64_to_str") orelse
            (Nm =:= "rt_b_f64_sqrt") orelse
            (Nm =:= "rt_b_f64_floor") orelse
            (Nm =:= "rt_b_f64_ceil") orelse
            (Nm =:= "rt_b_f64_trunc") orelse
            (Nm =:= "rt_b_format_sexp") orelse
            (Nm =:= "rt_b_format_program") orelse
            (Nm =:= "rt_b_force") orelse
            (Nm =:= "rt_b_future") orelse
            (Nm =:= "rt_b_f64_vec_from_list") orelse
            (Nm =:= "rt_b_f64_vec_len") orelse
            (Nm =:= "rt_b_f64_vec_sum") orelse
            (Nm =:= "rt_b_f64_vec_sum_u") orelse
            (Nm =:= "rt_b_f32_vec_from_list") orelse
            (Nm =:= "rt_b_f32_vec_len") orelse
            (Nm =:= "rt_b_f32_vec_sum") orelse
            (Nm =:= "rt_b_f64_to_bits") orelse
            (Nm =:= "rt_b_f64_vec_scale_u") orelse
            (Nm =:= "rt_b_f16_bits_to_f32") orelse
            (Nm =:= "rt_b_f32_to_f16_bits")) of
            true -> 1;
            false -> case ((Nm =:= "rt_b_f64_vec_axpy") orelse
                (Nm =:= "rt_b_f64_vec_set") orelse
                (Nm =:= "rt_b_f32_vec_set") orelse
                (Nm =:= "rt_b_f64_beam_sort") orelse
                (Nm =:= "rt_b_f64_vec_dot_sel") orelse
                (Nm =:= "rt_b_f64_vec_mul_add1") orelse
                (Nm =:= "rt_b_f64_fma") orelse
                (Nm =:= "rt_b_f32_fma")) of
                true -> 3;
                false -> case al_truthy(xav_str_starts_with_p(Nm, "rt_b_fd_")) of
                    true -> xav_amir_rt_arity_fd(Nm);
                    false -> case ((Nm =:= "rt_b_f64_beam_reset") orelse (Nm =:= "rt_b_f64_vec_mask_dot")) of
                        true -> 4;
                        false -> case ((Nm =:= "rt_b_f64_vec_filter_sel") orelse
                            (Nm =:= "rt_b_f64_vec_scatter_add") orelse
                            (Nm =:= "rt_b_f32_vec_dot_at")) of
                            true -> 5;
                            false -> case ((Nm =:= "rt_b_f64_beam_merge") orelse
                                (Nm =:= "rt_b_f64_vec_mask_filter") orelse
                                (Nm =:= "rt_b_f64_vec_scatter_add2") orelse
                                (Nm =:= "rt_b_f32_beam_search") orelse
                                (Nm =:= "rt_b_f32_beam_step") orelse
                                (Nm =:= "rt_b_f32_vec_dot_batch") orelse
                                (Nm =:= "rt_b_f32_vec_dot_rows") orelse
                                (Nm =:= "rt_b_f32_vec_rng_select")) of
                                true -> 6;
                                false -> case (al_truthy(xav_str_starts_with_p(Nm, "rt_b_fx")) orelse
                                    al_truthy(xav_str_starts_with_p(Nm, "rt_b_f64_")) orelse
                                    al_truthy(xav_str_starts_with_p(Nm, "rt_b_f32_"))) of
                                    true -> 2;
                                    false -> -1
                                end
                            end
                        end
                    end
                end
            end
        end;
        103 -> case ((Nm =:= "rt_b_gt") orelse (Nm =:= "rt_b_ge") orelse (Nm =:= "rt_b_get")) of
            true -> 2;
            false -> -1
        end;
        104 -> case ((Nm =:= "rt_b_hmac_sha256") orelse (Nm =:= "rt_b_has")) of
            true -> 2;
            false -> -1
        end;
        105 -> case ((Nm =:= "rt_b_int") orelse
            (Nm =:= "rt_b_i64_vecp") orelse
            (Nm =:= "rt_b_i32_vecp") orelse
            (Nm =:= "rt_b_i64_bit_raw") orelse
            (Nm =:= "rt_b_i64_popcnt") orelse
            (Nm =:= "rt_b_i64_ctz") orelse
            (Nm =:= "rt_b_i64_clz") orelse
            (Nm =:= "rt_b_i64_vec_from_list") orelse
            (Nm =:= "rt_b_i64_vec_len") orelse
            (Nm =:= "rt_b_i64_vec_sum") orelse
            (Nm =:= "rt_b_i32_vec_from_list") orelse
            (Nm =:= "rt_b_i32_vec_len") orelse
            (Nm =:= "rt_b_i32_vec_sum")) of
            true -> 1;
            false -> case ((Nm =:= "rt_b_i64_vec_set") orelse (Nm =:= "rt_b_i32_vec_set")) of
                true -> 3;
                false -> case ((Nm =:= "rt_b_i32_vec_filter_sel") orelse
                    (Nm =:= "rt_b_i32_vec_hist") orelse
                    (Nm =:= "rt_b_i64_vec_radix_part8") orelse
                    (Nm =:= "rt_b_i64_vec_hash_sum") orelse
                    (Nm =:= "rt_b_i64_vec_ntt") orelse
                    (Nm =:= "rt_b_i64_vec_pqmul") orelse
                    (Nm =:= "rt_b_i64_vec_ecc")) of
                    true -> 4;
                    false -> case ((Nm =:= "rt_b_i32_vec_mask_range") orelse (Nm =:= "rt_b_i32_vec_filter_range")) of
                        true -> 5;
                        false -> case ((Nm =:= "rt_b_i32_vec_pack_cond") orelse (Nm =:= "rt_b_i32_vec_argon2_fill_block")) of
                            true -> 6;
                            false -> case (al_truthy(xav_str_starts_with_p(Nm, "rt_b_i64_vec_")) orelse
                                al_truthy(xav_str_starts_with_p(Nm, "rt_b_i32_vec_"))) of
                                true -> 2;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end;
        _ -> -1
    end.

%% Exact SysV GPR arity (or -1) of the `rt_b_fd_*` file-descriptor and mmap helpers (`src/xa_air_rt_w1_fd.aln`,
%% `src/xa_air_rt_w1_uring.aln`), so a call reads exactly its argument registers rather than all six.
% local
% -spec xav_amir_rt_arity_fd(string()) -> integer().
xav_amir_rt_arity_fd(Nm) ->
    case ((Nm =:= "rt_b_fd_close") orelse
        (Nm =:= "rt_b_fd_size") orelse
        (Nm =:= "rt_b_fd_fdatasync") orelse
        (Nm =:= "rt_b_fd_fsync_dir") orelse
        (Nm =:= "rt_b_fd_munmap") orelse
        (Nm =:= "rt_b_fd_mmap_len")) of
        true -> 1;
        false -> case ((Nm =:= "rt_b_fd_write_append") orelse
            (Nm =:= "rt_b_fd_ftruncate") orelse
            (Nm =:= "rt_b_fd_flock") orelse
            (Nm =:= "rt_b_fd_mmap_read_i64")) of
            true -> 2;
            false -> case ((Nm =:= "rt_b_fd_open") orelse
                (Nm =:= "rt_b_fd_pread") orelse
                (Nm =:= "rt_b_fd_pwrite") orelse
                (Nm =:= "rt_b_fd_pread_u8") orelse
                (Nm =:= "rt_b_fd_fallocate") orelse
                (Nm =:= "rt_b_fd_fallocate_keep_size") orelse
                (Nm =:= "rt_b_fd_mmap_ro") orelse
                (Nm =:= "rt_b_fd_mmap_read_u8") orelse
                (Nm =:= "rt_b_fd_mmap_read_i64_vec") orelse
                (Nm =:= "rt_b_fd_mmap_read_f64_vec") orelse
                (Nm =:= "rt_b_fd_mmap_read_i32_vec") orelse
                (Nm =:= "rt_b_fd_mmap_read_f32_vec")) of
                true -> 3;
                false -> case (Nm =:= "rt_b_fd_pwrite_u8") of
                    true -> 5;
                    false -> -1
                end
            end
        end
    end.

%% Exact fixed arity for `rt_b_*` helpers (high char buckets 'l'..'x', mirroring `xa-be-x64-rt-fixed-arity-b-hi`).
% local
% -spec xav_amir_rt_arity_b_hi(string(), integer()) -> integer().
xav_amir_rt_arity_b_hi(Nm, C5) ->
    case C5 of
        108 -> case ((Nm =:= "rt_b_len") orelse (Nm =:= "rt_b_length") orelse (Nm =:= "rt_b_list_to_vec")) of
            true -> 1;
            false -> case ((Nm =:= "rt_b_lt") orelse (Nm =:= "rt_b_le")) of
                true -> 2;
                false -> -1
            end
        end;
        109 -> case (Nm =:= "rt_b_make_map") of
            true -> 0;
            false -> case (Nm =:= "rt_b_monotonic_ns") of
                true -> 0;
                false -> case ((Nm =:= "rt_b_map_put") orelse
                    (Nm =:= "rt_b_map_fold") orelse
                    (Nm =:= "rt_b_map_get_id_sub") orelse
                    (Nm =:= "rt_b_map_get_str_sub")) of
                    true -> 3;
                    false -> case ((Nm =:= "rt_b_mapp") orelse
                        (Nm =:= "rt_b_map_len") orelse
                        (Nm =:= "rt_b_map_keys") orelse
                        (Nm =:= "rt_b_map_from_pairs") orelse
                        (Nm =:= "rt_b_mmap_file") orelse
                        (Nm =:= "rt_b_monitor")) of
                        true -> 1;
                        false -> case ((Nm =:= "rt_b_map_get") orelse
                            (Nm =:= "rt_b_map_has") orelse
                            (Nm =:= "rt_b_map_del") orelse
                            (Nm =:= "rt_b_map_get_raw") orelse
                            (Nm =:= "rt_b_map_has_raw") orelse
                            (Nm =:= "rt_b_map_get_sym_raw") orelse
                            (Nm =:= "rt_b_map_has_sym_raw") orelse
                            (Nm =:= "rt_b_map_merge") orelse
                            (Nm =:= "rt_b_member") orelse
                            (Nm =:= "rt_b_make_pid")) of
                            true -> 2;
                            false -> -1
                        end
                    end
                end
            end
        end;
        110 -> case (Nm =:= "rt_b_nth") of
            true -> 2;
            false -> case ((Nm =:= "rt_b_null") orelse
                (Nm =:= "rt_b_not") orelse
                (Nm =:= "rt_b_numberp") orelse
                (Nm =:= "rt_b_number_to_string")) of
                true -> 1;
                false -> case ((Nm =:= "rt_b_num_eq") orelse (Nm =:= "rt_b_node_listen")) of
                    true -> 2;
                    false -> case (Nm =:= "rt_b_node_connect") of
                        true -> 3;
                        false -> -1
                    end
                end
            end
        end;
        112 -> case (Nm =:= "rt_b_pvec_new") of
            true -> 0;
            false -> case (Nm =:= "rt_b_put") of
                true -> 3;
                false -> case (Nm =:= "rt_b_pfold") of
                    true -> 4;
                    false -> case ((Nm =:= "rt_b_pairp") orelse
                        (Nm =:= "rt_b_pidp") orelse
                        (Nm =:= "rt_b_parse_lisp") orelse
                        (Nm =:= "rt_b_par_run") orelse
                        (Nm =:= "rt_b_print_str") orelse
                        (Nm =:= "rt_b_print_err_str") orelse
                        (Nm =:= "rt_b_proc_spawn") orelse
                        (Nm =:= "rt_b_proc_read_line") orelse
                        (Nm =:= "rt_b_proc_wait") orelse
                        (Nm =:= "rt_b_pvecp") orelse
                        (Nm =:= "rt_b_pvec_len")) of
                        true -> 1;
                        false -> case ((Nm =:= "rt_b_pmap") orelse
                            (Nm =:= "rt_b_pmap_vec") orelse
                            (Nm =:= "rt_b_proc_write") orelse
                            (Nm =:= "rt_b_pvec_ref") orelse
                            (Nm =:= "rt_b_pvec_push")) of
                            true -> 2;
                            false -> -1
                        end
                    end
                end
            end
        end;
        114 -> case ((Nm =:= "rt_b_read_line") orelse (Nm =:= "rt_b_recv") orelse (Nm =:= "rt_b_recv_stash_take")) of
            true -> 0;
            false -> case ((Nm =:= "rt_b_reverse") orelse
                (Nm =:= "rt_b_read_file") orelse
                (Nm =:= "rt_b_recv_timeout") orelse
                (Nm =:= "rt_b_recv_deadline") orelse
                (Nm =:= "rt_b_recv_mbox_raw") orelse
                (Nm =:= "rt_b_recv_stash_put")) of
                true -> 1;
                false -> -1
            end
        end;
        115 -> case ((Nm =:= "rt_b_sys_argv") orelse
            (Nm =:= "rt_b_sys_time_ns") orelse
            (Nm =:= "rt_b_sys_wall_seconds") orelse
            (Nm =:= "rt_b_sys_getcwd") orelse
            (Nm =:= "rt_b_self")) of
            true -> 0;
            false -> case ((Nm =:= "rt_b_secret_slot_aead_seal_into") orelse
                (Nm =:= "rt_b_secret_slot_aead_open_into") orelse
                (Nm =:= "rt_b_secret_slot_quic_1rtt_seal_into") orelse
                (Nm =:= "rt_b_secret_slot_quic_1rtt_open_into")) of
                true -> 6;
                false -> case ((Nm =:= "rt_b_secret_slot_aead_seal") orelse
                    (Nm =:= "rt_b_secret_slot_aead_open") orelse
                    (Nm =:= "rt_b_secret_slot_tls13_seal")) of
                    true -> 5;
                    false -> case ((Nm =:= "rt_b_sys_fd_write_bytes") orelse
                        (Nm =:= "rt_b_secret_slot_hkdf_expand") orelse
                        (Nm =:= "rt_b_secret_slot_tls13_open")) of
                        true -> 4;
                        false -> case (Nm =:= "rt_b_strbuf_push_slice") of
                            true -> 4;
                            false -> case ((Nm =:= "rt_b_substring") orelse
                                (Nm =:= "rt_b_string_eq_at") orelse
                                (Nm =:= "rt_b_string_find") orelse
                                (Nm =:= "rt_b_slice") orelse
                                (Nm =:= "rt_b_shm_ring_call") orelse
                                (Nm =:= "rt_b_sys_fd_read_ptr") orelse
                                (Nm =:= "rt_b_sys_fd_read_exact_ptr") orelse
                                (Nm =:= "rt_b_sys_fd_write_ptr") orelse
                                (Nm =:= "rt_b_strbuf_push_backref") orelse
                                (Nm =:= "rt_b_secret_slot_hmac_into") orelse
                                (Nm =:= "rt_b_secret_slot_hkdf_iv12") orelse
                                (Nm =:= "rt_b_secret_slot_slice")) of
                                true -> 3;
                                false -> case ((Nm =:= "rt_b_string_ref") orelse
                                    (Nm =:= "rt_b_string_join") orelse
                                    (Nm =:= "rt_b_spawn") orelse
                                    (Nm =:= "rt_b_send") orelse
                                    (Nm =:= "rt_b_sys_rename") orelse
                                    (Nm =:= "rt_b_sys_exec") orelse
                                    (Nm =:= "rt_b_sys_fd_read_bytes") orelse
                                    (Nm =:= "rt_b_slice_ref") orelse
                                    (Nm =:= "rt_b_slice_eq") orelse
                                    (Nm =:= "rt_b_secret_slot_aes128_ecb") orelse
                                    (Nm =:= "rt_b_secret_slot_ct_eq") orelse
                                    (Nm =:= "rt_b_secret_slot_concat") orelse
                                    (Nm =:= "rt_b_secret_slot_from_ffi") orelse
                                    al_truthy(xav_str_starts_with_p(Nm, "rt_b_strbuf_push_"))) of
                                    true -> 2;
                                    false -> case ((Nm =:= "rt_b_symbolp") orelse
                                        (Nm =:= "rt_b_stringp") orelse
                                        (Nm =:= "rt_b_slicep") orelse
                                        (Nm =:= "rt_b_strbufp") orelse
                                        (Nm =:= "rt_b_string_length") orelse
                                        (Nm =:= "rt_b_slice_len") orelse
                                        (Nm =:= "rt_b_str") orelse
                                        (Nm =:= "rt_b_sym") orelse
                                        (Nm =:= "rt_b_string_downcase") orelse
                                        (Nm =:= "rt_b_string_to_symbol") orelse
                                        (Nm =:= "rt_b_symbol_to_string") orelse
                                        (Nm =:= "rt_b_string_to_number") orelse
                                        (Nm =:= "rt_b_sha256") orelse
                                        (Nm =:= "rt_b_sys_stat") orelse
                                        (Nm =:= "rt_b_sys_lstat") orelse
                                        (Nm =:= "rt_b_sys_readlink") orelse
                                        (Nm =:= "rt_b_sys_mkdir") orelse
                                        (Nm =:= "rt_b_sys_unlink") orelse
                                        (Nm =:= "rt_b_sys_readdir") orelse
                                        (Nm =:= "rt_b_slice_to_string") orelse
                                        (Nm =:= "rt_b_slice_to_symbol") orelse
                                        (Nm =:= "rt_b_shm_ring_attach") orelse
                                        (Nm =:= "rt_b_shm_ring_close") orelse
                                        (Nm =:= "rt_b_strbuf_new") orelse
                                        (Nm =:= "rt_b_sys_random_bytes") orelse
                                        (Nm =:= "rt_b_secret_slot_from_bytes") orelse
                                        (Nm =:= "rt_b_secret_slot_random") orelse
                                        (Nm =:= "rt_b_secret_slot_len") orelse
                                        (Nm =:= "rt_b_secret_slot_live_p") orelse
                                        (Nm =:= "rt_b_secret_slot_wipe") orelse
                                        (Nm =:= "rt_b_strbuf_len") orelse
                                        (Nm =:= "rt_b_strbuf_to_str") orelse
                                        (Nm =:= "rt_b_strbuf_clear")) of
                                        true -> 1;
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end;
        117 -> case (Nm =:= "rt_b_uring_probe") of
            true -> 0;
            false -> case ((Nm =:= "rt_b_u64") orelse
                (Nm =:= "rt_b_u64_to_i64") orelse
                (Nm =:= "rt_b_u64_not") orelse
                (Nm =:= "rt_b_u64_bswap")) of
                true -> 1;
                false -> case ((Nm =:= "rt_b_u64_add") orelse
                    (Nm =:= "rt_b_u64_sub") orelse
                    (Nm =:= "rt_b_u64_mul") orelse
                    (Nm =:= "rt_b_u64_mulhi") orelse
                    (Nm =:= "rt_b_u64_div") orelse
                    (Nm =:= "rt_b_u64_rem") orelse
                    (Nm =:= "rt_b_u64_add_carry") orelse
                    (Nm =:= "rt_b_u64_sub_borrow") orelse
                    (Nm =:= "rt_b_u64_and") orelse
                    (Nm =:= "rt_b_u64_or") orelse
                    (Nm =:= "rt_b_u64_xor") orelse
                    (Nm =:= "rt_b_u64_shl") orelse
                    (Nm =:= "rt_b_u64_shr") orelse
                    (Nm =:= "rt_b_u64_sar") orelse
                    (Nm =:= "rt_b_u64_rotl") orelse
                    (Nm =:= "rt_b_u64_rotr") orelse
                    (Nm =:= "rt_b_u64_eq") orelse
                    (Nm =:= "rt_b_u64_lt") orelse
                    (Nm =:= "rt_b_u64_le") orelse
                    (Nm =:= "rt_b_u64_gt") orelse
                    (Nm =:= "rt_b_u64_ge")) of
                    true -> 2;
                    false -> case ((Nm =:= "rt_b_uring_open") orelse (Nm =:= "rt_b_uring_close")) of
                        true -> 1;
                        false -> case ((Nm =:= "rt_b_uring_batch_pwrite_sync") orelse
                            (Nm =:= "rt_b_uring_ring_pread_u8") orelse
                            (Nm =:= "rt_b_u8_vec_fill")) of
                            true -> 4;
                            false -> case ((Nm =:= "rt_b_uring_ring_pwrite_sync") orelse
                                (Nm =:= "rt_b_u8_vec_copy_str_2d") orelse
                                (Nm =:= "rt_b_u8_vec_copy") orelse
                                (Nm =:= "rt_b_u8_vec_eq_range")) of
                                true -> 5;
                                false -> case ((Nm =:= "rt_b_unix_read_line_bounded") orelse
                                    (Nm =:= "rt_b_unix_write_bounded") orelse
                                    (Nm =:= "rt_b_u8_vec_set") orelse
                                    (Nm =:= "rt_b_u8_vec_set_u16") orelse
                                    (Nm =:= "rt_b_u8_vec_set_u32") orelse
                                    (Nm =:= "rt_b_u8_vec_set_u56") orelse
                                    (Nm =:= "rt_b_u8_vec_find") orelse
                                    (Nm =:= "rt_b_u8_vec_copy_str") orelse
                                    (Nm =:= "rt_b_uring_batch_pread_u8")) of
                                    true -> 3;
                                    false -> case ((Nm =:= "rt_b_unix_write") orelse
                                        (Nm =:= "rt_b_u8_vec_make") orelse
                                        (Nm =:= "rt_b_u8_vec_ref") orelse
                                        (Nm =:= "rt_b_u8_vec_u16_at") orelse
                                        (Nm =:= "rt_b_u8_vec_u32_at") orelse
                                        (Nm =:= "rt_b_u8_vec_u56_at")) of
                                        true -> 2;
                                        false -> case ((Nm =:= "rt_b_unix_listen") orelse
                                            (Nm =:= "rt_b_unix_accept") orelse
                                            (Nm =:= "rt_b_unix_connect") orelse
                                            (Nm =:= "rt_b_unix_read_line") orelse
                                            (Nm =:= "rt_b_unix_close") orelse
                                            (Nm =:= "rt_b_u8_vecp") orelse
                                            (Nm =:= "rt_b_u8_vec_from_list") orelse
                                            (Nm =:= "rt_b_u8_vec_len") orelse
                                            (Nm =:= "rt_b_u8_vec_sum")) of
                                            true -> 1;
                                            false -> case ((Nm =:= "rt_b_u8_vec_adc_rows") orelse
                                                (Nm =:= "rt_b_u8_vec_hamming_rows") orelse
                                                (Nm =:= "rt_b_u8_vec_blit_2d")) of
                                                true -> 6;
                                                false -> -1
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end;
        118 -> case ((Nm =:= "rt_b_vec_ref") orelse
            (Nm =:= "rt_b_vec_make") orelse
            (Nm =:= "rt_b_vecx_append") orelse
            (Nm =:= "rt_b_vecx_push") orelse
            (Nm =:= "rt_b_vecx_take") orelse
            (Nm =:= "rt_b_vecx_drop")) of
            true -> 2;
            false -> case ((Nm =:= "rt_b_vec_set") orelse (Nm =:= "rt_b_vecx_sub")) of
                true -> 3;
                false -> case ((Nm =:= "rt_b_vecp") orelse (Nm =:= "rt_b_vec_len") orelse (Nm =:= "rt_b_vecx_tail")) of
                    true -> 1;
                    false -> -1
                end
            end
        end;
        119 -> case (Nm =:= "rt_b_write_stdout") of
            true -> 1;
            false -> case ((Nm =:= "rt_b_write_file") orelse (Nm =:= "rt_b_write_elf_raw")) of
                true -> 2;
                false -> -1
            end
        end;
        120 -> case (Nm =:= "rt_b_xa_try") of
            true -> 1;
            false -> case (Nm =:= "rt_b_xa_jit_call") of
                true -> 3;
                false -> -1
            end
        end;
        _ -> -1
    end.

%% Exact SysV GPR arity (`0..6`, or `-1` if unknown) for Tier A `rt_ffi_*` helpers (matches `src/xa_air_rt_pal_ffi.aln`
%% and `src/xa_comp_mac.aln`; `rt_ffi_box_f64` takes its `f64` argument in `xmm0`, so its GPR arity is 0).
% local
% -spec xav_amir_rt_arity_ffi(string()) -> integer().
xav_amir_rt_arity_ffi(Nm) ->
    case (al_len(Nm) < 9) of
        true -> -1;
        false ->
            case al_at(Nm, 7) of
                97 -> case (Nm =:= "rt_ffi_alloc_buf") of
                    true -> 1;
                    false -> -1
                end;
                98 -> case (Nm =:= "rt_ffi_box_f64") of
                    true -> 0;
                    false -> case ((Nm =:= "rt_ffi_bool_to_val") orelse (Nm =:= "rt_ffi_bmi2_probe")) of
                        true -> 1;
                        false -> -1
                    end
                end;
                99 -> case ((Nm =:= "rt_ffi_cleanup_pop_one") orelse (Nm =:= "rt_ffi_clear_last_err")) of
                    true -> 0;
                    false -> case ((Nm =:= "rt_ffi_cleanup_unwind") orelse (Nm =:= "rt_ffi_cstr_to_val")) of
                        true -> 1;
                        false -> case (Nm =:= "rt_ffi_copy_at") of
                            true -> 5;
                            false -> -1
                        end
                    end
                end;
                101 -> case (Nm =:= "rt_ffi_ext_bytes_wrap") of
                    true -> 1;
                    false -> -1
                end;
                102 -> case (Nm =:= "rt_ffi_free_buf") of
                    true -> 2;
                    false -> case ((Nm =:= "rt_ffi_f64_dot_norm_ptr") orelse
                        (Nm =:= "rt_ffi_f64_dot_ptr") orelse
                        (Nm =:= "rt_ffi_f64_dot_ptr_u") orelse
                        (Nm =:= "rt_ffi_find_json_special")) of
                        true -> 3;
                        false -> -1
                    end
                end;
                104 -> case ((Nm =:= "rt_ffi_handle_new") orelse
                    (Nm =:= "rt_ffi_handle_get") orelse
                    (Nm =:= "rt_ffi_handle_take") orelse
                    (Nm =:= "rt_ffi_handle_poison") orelse
                    (Nm =:= "rt_ffi_handle_free") orelse
                    (Nm =:= "rt_ffi_handle_valid_p")) of
                    true -> 1;
                    false -> case ((Nm =:= "rt_ffi_handle_set") orelse (Nm =:= "rt_ffi_handle_put")) of
                        true -> 2;
                        false -> -1
                    end
                end;
                105 -> case (Nm =:= "rt_ffi_i64_to_val") of
                    true -> 1;
                    false -> -1
                end;
                108 -> case ((Nm =:= "rt_ffi_leb128_dec_bmi2") orelse (Nm =:= "rt_ffi_leb128_enc_bmi2")) of
                    true -> 5;
                    false -> -1
                end;
                109 -> case ((Nm =:= "rt_ffi_memcpy") orelse (Nm =:= "rt_ffi_memset")) of
                    true -> 3;
                    false -> case (Nm =:= "rt_ffi_memeq") of
                        true -> 5;
                        false -> -1
                    end
                end;
                110 -> case (Nm =:= "rt_ffi_null_ptr") of
                    true -> 0;
                    false -> -1
                end;
                112 -> case (Nm =:= "rt_ffi_ptr_null_p") of
                    true -> 1;
                    false -> case (Nm =:= "rt_ffi_ptr_add") of
                        true -> 2;
                        false -> case ((Nm =:= "rt_ffi_parse_f64_to") orelse (Nm =:= "rt_ffi_parse_i64_to")) of
                            true -> 5;
                            false -> -1
                        end
                    end
                end;
                114 -> case ((Nm =:= "rt_ffi_read_bytes") orelse
                    (Nm =:= "rt_ffi_read_cstr") orelse
                    (Nm =:= "rt_ffi_read_f32") orelse
                    (Nm =:= "rt_ffi_read_f64") orelse
                    (Nm =:= "rt_ffi_read_f64_vec") orelse
                    (Nm =:= "rt_ffi_read_i32") orelse
                    (Nm =:= "rt_ffi_read_i64") orelse
                    (Nm =:= "rt_ffi_read_i64_fx") orelse
                    (Nm =:= "rt_ffi_read_i64_vec") orelse
                    (Nm =:= "rt_ffi_read_str") orelse
                    (Nm =:= "rt_ffi_read_u32") orelse
                    (Nm =:= "rt_ffi_read_u32_be") orelse
                    (Nm =:= "rt_ffi_read_u64_be") orelse
                    (Nm =:= "rt_ffi_read_u8")) of
                    true -> 2;
                    false -> case (Nm =:= "rt_ffi_read_f64_vec_into") of
                        true -> 3;
                        false -> case ((Nm =:= "rt_ffi_read_leb128_to") orelse
                            (Nm =:= "rt_ffi_read_zigzag_array") orelse
                            (Nm =:= "rt_ffi_read_zigzag_to")) of
                            true -> 5;
                            false -> -1
                        end
                    end
                end;
                115 -> case (Nm =:= "rt_ffi_state_get") of
                    true -> 0;
                    false -> case ((Nm =:= "rt_ffi_secret_alloc") orelse
                        (Nm =:= "rt_ffi_set_last_err_val") orelse
                        (Nm =:= "rt_ffi_state_set")) of
                        true -> 1;
                        false -> case (Nm =:= "rt_ffi_set_last_err") of
                            true -> 2;
                            false -> case ((Nm =:= "rt_ffi_skip_json_ws") orelse (Nm =:= "rt_ffi_span_eq")) of
                                true -> 3;
                                false -> case (Nm =:= "rt_ffi_scan_copy_json_str") of
                                    true -> 6;
                                    false -> -1
                                end
                            end
                        end
                    end
                end;
                117 -> case (Nm =:= "rt_ffi_u64_to_val") of
                    true -> 1;
                    false -> -1
                end;
                118 -> case ((Nm =:= "rt_ffi_val_to_bool") orelse
                    (Nm =:= "rt_ffi_val_to_cstr_buf") orelse
                    (Nm =:= "rt_ffi_val_to_f32") orelse
                    (Nm =:= "rt_ffi_val_to_f64") orelse
                    (Nm =:= "rt_ffi_val_to_i32") orelse
                    (Nm =:= "rt_ffi_val_to_i64") orelse
                    (Nm =:= "rt_ffi_val_to_u32") orelse
                    (Nm =:= "rt_ffi_val_to_u64")) of
                    true -> 1;
                    false -> -1
                end;
                119 -> case ((Nm =:= "rt_ffi_write_bytes") orelse
                    (Nm =:= "rt_ffi_write_f32") orelse
                    (Nm =:= "rt_ffi_write_f64") orelse
                    (Nm =:= "rt_ffi_write_f64_vec") orelse
                    (Nm =:= "rt_ffi_write_i32") orelse
                    (Nm =:= "rt_ffi_write_i64") orelse
                    (Nm =:= "rt_ffi_write_i64_vec") orelse
                    (Nm =:= "rt_ffi_write_u32_be") orelse
                    (Nm =:= "rt_ffi_write_u64_be") orelse
                    (Nm =:= "rt_ffi_write_u8")) of
                    true -> 3;
                    false -> case ((Nm =:= "rt_ffi_write_i64_dec") orelse
                        (Nm =:= "rt_ffi_write_leb128") orelse
                        (Nm =:= "rt_ffi_write_zigzag")) of
                        true -> 4;
                        false -> case ((Nm =:= "rt_ffi_write_zigzag_array") orelse (Nm =:= "rt_ffi_write_zigzag_from")) of
                            true -> 5;
                            false -> -1
                        end
                    end
                end;
                122 -> case (Nm =:= "rt_ffi_zeroize") of
                    true -> 2;
                    false -> -1
                end;
                _ -> -1
            end
    end.

%% Public ACR entrypoints emitted by the ACR pass and their exact SysV GPR arities (`0..6`).
%% Return -1 for everything else, including raw reactor, dirty worker, and UDP buffer helpers.
% local
% -spec xav_amir_rt_arity_acr(string()) -> integer().
xav_amir_rt_arity_acr(Nm) ->
    case (al_len(Nm) < 9) of
        true -> -1;
        false -> case al_truthy(string_eq_at(Nm, 7, "io_")) of
            true -> case ((Nm =:= "rt_acr_io_read_line") orelse (Nm =:= "rt_acr_io_sys_getcwd")) of
                true -> 0;
                false -> case ((Nm =:= "rt_acr_io_proc_read_line") orelse
                    (Nm =:= "rt_acr_io_proc_spawn") orelse
                    (Nm =:= "rt_acr_io_proc_wait") orelse
                    (Nm =:= "rt_acr_io_read_file") orelse
                    (Nm =:= "rt_acr_io_sys_lstat") orelse
                    (Nm =:= "rt_acr_io_sys_mkdir") orelse
                    (Nm =:= "rt_acr_io_sys_readdir") orelse
                    (Nm =:= "rt_acr_io_sys_readlink") orelse
                    (Nm =:= "rt_acr_io_sys_stat") orelse
                    (Nm =:= "rt_acr_io_sys_unlink") orelse
                    (Nm =:= "rt_acr_io_fd_fdatasync") orelse
                    (Nm =:= "rt_acr_io_fd_fsync_dir")) of
                    true -> 1;
                    false -> case ((Nm =:= "rt_acr_io_append_file") orelse
                        (Nm =:= "rt_acr_io_proc_write") orelse
                        (Nm =:= "rt_acr_io_sys_exec") orelse
                        (Nm =:= "rt_acr_io_sys_rename") orelse
                        (Nm =:= "rt_acr_io_write_file") orelse
                        (Nm =:= "rt_acr_io_fd_flock")) of
                        true -> 2;
                        false -> case ((Nm =:= "rt_acr_io_bytes_write_file") orelse (Nm =:= "rt_acr_io_shm_ring_call")) of
                            true -> 3;
                            false -> -1
                        end
                    end
                end
            end;
            false -> case al_truthy(string_eq_at(Nm, 7, "tcp")) of
                true -> case ((Nm =:= "rt_acr_tcp_close") orelse
                    (Nm =:= "rt_acr_tcp_listen") orelse
                    (Nm =:= "rt_acr_tcp_listen_reuseport") orelse
                    (Nm =:= "rt_acr_tcp6_listen") orelse
                    (Nm =:= "rt_acr_tcp6_listen_reuseport")) of
                    true -> 1;
                    false -> case (Nm =:= "rt_acr_tcp_accept") of
                        true -> 2;
                        false -> case ((Nm =:= "rt_acr_tcp_connect") orelse
                            (Nm =:= "rt_acr_tcp6_connect") orelse
                            (Nm =:= "rt_acr_tcp_read") orelse
                            (Nm =:= "rt_acr_tcp_sendfile") orelse
                            (Nm =:= "rt_acr_tcp_write")) of
                            true -> 3;
                            false -> case (Nm =:= "rt_acr_tcp_owner_cas") of
                                true -> 4;
                                false -> -1
                            end
                        end
                    end
                end;
                false -> case al_truthy(string_eq_at(Nm, 7, "udp_")) of
                    true -> case (Nm =:= "rt_acr_udp_close") of
                        true -> 1;
                        false -> case ((Nm =:= "rt_acr_udp_bind") orelse (Nm =:= "rt_acr_udp_set_gro")) of
                            true -> 2;
                            false -> case ((Nm =:= "rt_acr_udp_recv_from") orelse (Nm =:= "rt_acr_udp_recv_gro")) of
                                true -> 3;
                                false -> case (Nm =:= "rt_acr_udp_recv_batch") of
                                    true -> 4;
                                    false -> case ((Nm =:= "rt_acr_udp_send_batch") orelse (Nm =:= "rt_acr_udp_send_to")) of
                                        true -> 5;
                                        false -> case (Nm =:= "rt_acr_udp_send_gso") of
                                            true -> 6;
                                            false -> -1
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> case al_truthy(string_eq_at(Nm, 7, "unix_")) of
                        true -> case ((Nm =:= "rt_acr_unix_accept") orelse
                            (Nm =:= "rt_acr_unix_close") orelse
                            (Nm =:= "rt_acr_unix_connect") orelse
                            (Nm =:= "rt_acr_unix_listen") orelse
                            (Nm =:= "rt_acr_unix_read_line")) of
                            true -> 1;
                            false -> case (Nm =:= "rt_acr_unix_write") of
                                true -> 2;
                                false -> case ((Nm =:= "rt_acr_unix_read_line_bounded") orelse (Nm =:= "rt_acr_unix_write_bounded")) of
                                    true -> 3;
                                    false -> -1
                                end
                            end
                        end;
                        false -> case ((Nm =:= "rt_acr_make_ref") orelse
                            (Nm =:= "rt_acr_poll") orelse
                            (Nm =:= "rt_acr_recv") orelse
                            (Nm =:= "rt_acr_self") orelse
                            (Nm =:= "rt_acr_sys_time_ns") orelse
                            (Nm =:= "rt_acr_sys_wall_seconds")) of
                            true -> 0;
                            false -> case ((Nm =:= "rt_acr_demonitor") orelse
                                (Nm =:= "rt_acr_force") orelse
                                (Nm =:= "rt_acr_future") orelse
                                (Nm =:= "rt_acr_recv_deadline") orelse
                                (Nm =:= "rt_acr_link") orelse
                                (Nm =:= "rt_acr_monitor") orelse
                                (Nm =:= "rt_acr_monotonic_ns") orelse
                                (Nm =:= "rt_acr_par_run") orelse
                                (Nm =:= "rt_acr_pid_alive") orelse
                                (Nm =:= "rt_acr_recv_f64_vec") orelse
                                (Nm =:= "rt_acr_recv_i64_vec") orelse
                                (Nm =:= "rt_acr_recv_mbox_raw") orelse
                                (Nm =:= "rt_acr_recv_timeout") orelse
                                (Nm =:= "rt_acr_trap_exit") orelse
                                (Nm =:= "rt_acr_unlink")) of
                                true -> 1;
                                false -> case ((Nm =:= "rt_acr_exit_signal") orelse
                                    (Nm =:= "rt_acr_node_listen") orelse
                                    (Nm =:= "rt_acr_pmap") orelse
                                    (Nm =:= "rt_acr_pmap_vec") orelse
                                    (Nm =:= "rt_acr_send") orelse
                                    (Nm =:= "rt_acr_send_move") orelse
                                    (Nm =:= "rt_acr_spawn")) of
                                    true -> 2;
                                    false -> case (Nm =:= "rt_acr_node_connect") of
                                        true -> 3;
                                        false -> case (Nm =:= "rt_acr_pfold") of
                                            true -> 4;
                                            false -> -1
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

%% Return the fixed SysV argument count (`0..6`) for an `rt_*` target (using exact arity tables to avoid
%% false positives on dead scratch registers left by `h.catch.enter` or prior operations).
% local
% -spec xav_amir_rt_arity(string()) -> integer().
xav_amir_rt_arity(Tgt) ->
    case al_truthy(xav_trap_label_p(Tgt)) of
        true -> 0;
        false -> case ((al_len(Tgt) >= 6) andalso al_truthy(string_eq_at(Tgt, 0, "rt_b_"))) of
            true -> C5 = al_at(Tgt, 5),
            Ar = case (C5 < 108) of
                true -> xav_amir_rt_arity_b_lo(Tgt, C5);
                false -> xav_amir_rt_arity_b_hi(Tgt, C5)
            end,
            case (Ar >= 0) of
                true -> Ar;
                false -> 6
            end;
            false -> case ((al_len(Tgt) >= 9) andalso al_truthy(string_eq_at(Tgt, 0, "rt_ffi_"))) of
                true -> Ar_1 = xav_amir_rt_arity_ffi(Tgt),
                case (Ar_1 >= 0) of
                    true -> Ar_1;
                    false -> 6
                end;
                false -> case ((al_len(Tgt) >= 9) andalso al_truthy(string_eq_at(Tgt, 0, "rt_acr_"))) of
                    true -> Ar_2 = xav_amir_rt_arity_acr(Tgt),
                    case (Ar_2 >= 0) of
                        true -> Ar_2;
                        false -> 6
                    end;
                    false -> case ((al_len(Tgt) >= 14) andalso al_truthy(string_eq_at(Tgt, 0, "rt_ext_bytes_"))) of
                        true -> Ar_3 = xav_amir_rt_arity_ext_bytes(Tgt),
                        case (Ar_3 >= 0) of
                            true -> Ar_3;
                            false -> 6
                        end;
                        false -> case ((al_len(Tgt) >= 14) andalso al_truthy(string_eq_at(Tgt, 0, "rt_mut_bytes_"))) of
                            true -> Ar_4 = xav_amir_rt_arity_mut_bytes(Tgt),
                            case (Ar_4 >= 0) of
                                true -> Ar_4;
                                false -> 6
                            end;
                            false -> case ((al_len(Tgt) >= 9) andalso al_truthy(string_eq_at(Tgt, 0, "rt_fbip_"))) of
                                true -> case ((al_len(Tgt) >= 13) andalso al_truthy(string_eq_at(Tgt, 8, "ffi_"))) of
                                    true ->
                                        Ar_5 = xav_amir_rt_arity_ffi(("rt_" ++ al_sub(Tgt, 8, al_len(Tgt)))),
                                        case (Ar_5 >= 0) of
                                            true -> Ar_5;
                                            false -> 6
                                        end;
                                    false ->
                                        Bn = ("rt_b_" ++ al_sub(Tgt, 8, al_len(Tgt))),
                                        C5_1 = al_at(Bn, 5),
                                        Ar_6 = case (C5_1 < 108) of
                                            true -> xav_amir_rt_arity_b_lo(Bn, C5_1);
                                            false -> xav_amir_rt_arity_b_hi(Bn, C5_1)
                                        end,
                                        case (Ar_6 >= 0) of
                                            true -> Ar_6;
                                            false -> 6
                                        end
                                end;
                                false -> case ((Tgt =:= "rt_arena_enter") orelse
                                    (Tgt =:= "rt_arena_exit_mv") orelse
                                    (Tgt =:= "rt_f64_box") orelse
                                    (Tgt =:= "rt_f64_box_slow") orelse
                                    (Tgt =:= "rt_f64_to_str_raw") orelse
                                    (Tgt =:= "rt_sandbox_tick") orelse
                                    (Tgt =:= "rt_freeze_const_globals") orelse
                                    (Tgt =:= "rt_gc_entry") orelse
                                    (Tgt =:= "rt_x64_wr_slow") orelse
                                    (Tgt =:= "rt_prim_oob") orelse
                                    (Tgt =:= "rt_prim_oob_val") orelse
                                    (Tgt =:= "rt_fma_soft_f64") orelse
                                    (Tgt =:= "rt_fma_soft_f32") orelse
                                    (Tgt =:= "rt_fmsub_soft_f64") orelse
                                    (Tgt =:= "rt_fmsub_soft_f32") orelse
                                    (Tgt =:= "rt_soft_f64_floor") orelse
                                    (Tgt =:= "rt_soft_f64_ceil") orelse
                                    (Tgt =:= "rt_soft_f64_trunc") orelse
                                    (Tgt =:= "rt_f32_to_f16")) of
                                    true -> 0;
                                    false -> case ((Tgt =:= "rt_alloc") orelse
                                        (Tgt =:= "rt_alloc_slow") orelse
                                        (Tgt =:= "rt_arena_exit") orelse
                                        (Tgt =:= "rt_unwind_return") orelse
                                        (Tgt =:= "rt_bad_ret") orelse
                                        (Tgt =:= "rt_fatal_str") orelse
                                        (Tgt =:= "rt_w1d_in_nursery") orelse
                                        (Tgt =:= "rt_w1d_vec_writable") orelse
                                        (Tgt =:= "rt_w1d_strbuf_writable") orelse
                                        (Tgt =:= "rt_w1d_hash_seed") orelse
                                        (Tgt =:= "rt_w1d_u64_to_val") orelse
                                        (Tgt =:= "rt_w1d_i64_to_val") orelse
                                        (Tgt =:= "rt_w1d_val_to_low_u64") orelse
                                        (Tgt =:= "rt_f64_unbox") orelse
                                        (Tgt =:= "rt_f64_from_i64_u") orelse
                                        (Tgt =:= "rt_i64_to_val") orelse
                                        (Tgt =:= "rt_u64_to_val") orelse
                                        (Tgt =:= "rt_val_to_i64") orelse
                                        (Tgt =:= "rt_val_to_raw_i64") orelse
                                        (Tgt =:= "rt_neg") orelse
                                        (Tgt =:= "rt_f16_to_f32") orelse
                                        (Tgt =:= "rt_fma_soft_v2f64") orelse
                                        (Tgt =:= "rt_fma_soft_v4f32") orelse
                                        (Tgt =:= "rt_f16_narrow_v") orelse
                                        (Tgt =:= "rt_fbip_reverse") orelse
                                        (Tgt =:= "rt_sb_longjmp") orelse
                                        (Tgt =:= "rt_aead_hw_probe") orelse
                                        (Tgt =:= "rt_aead_aes128_ecb_hw") orelse
                                        (Tgt =:= "rt_aead_aes_ecb_hw") orelse
                                        (Tgt =:= "rt_aead_aes128_cbcmac_hw") orelse
                                        (Tgt =:= "rt_aead_aes128_ctr_hw") orelse
                                        (Tgt =:= "rt_aead_aes128_gcm_hw") orelse
                                        (Tgt =:= "rt_aead_aes256_gcm_hw") orelse
                                        (Tgt =:= "rt_aead_chacha20_avx2")) of
                                        true -> 1;
                                        false -> case ((Tgt =:= "rt_add2") orelse
                                            (Tgt =:= "rt_add2_fold") orelse
                                            (Tgt =:= "rt_sub2") orelse
                                            (Tgt =:= "rt_sub2_fold") orelse
                                            (Tgt =:= "rt_mul2") orelse
                                            (Tgt =:= "rt_mul2_fold") orelse
                                            (Tgt =:= "rt_div2") orelse
                                            (Tgt =:= "rt_mod2") orelse
                                            (Tgt =:= "rt_cmp") orelse
                                            (Tgt =:= "rt_cmp_i") orelse
                                            (Tgt =:= "rt_equal_bool") orelse
                                            (Tgt =:= "rt_str_append2") orelse
                                            (Tgt =:= "rt_rem_slot") orelse
                                            (Tgt =:= "rt_f64_both") orelse
                                            (Tgt =:= "rt_arena_unwind_to_depth") orelse
                                            (Tgt =:= "rt_f16_widen_v") orelse
                                            (Tgt =:= "rt_cstr_to_num") orelse
                                            (Tgt =:= "rt_vref_f64s") orelse
                                            (Tgt =:= "rt_vref_i64s") orelse
                                            (Tgt =:= "rt_fbip_f64_beam_pop")) of
                                            true -> 2;
                                            false -> case ((Tgt =:= "rt_slice_chk") orelse
                                                (Tgt =:= "rt_str_range_to_str") orelse
                                                (Tgt =:= "rt_str_range_to_sym") orelse
                                                (Tgt =:= "rt_crc32c_hw") orelse
                                                (Tgt =:= "rt_sha256_blocks_shani") orelse
                                                (Tgt =:= "rt_sha1_blocks_shani")) of
                                                true -> 3;
                                                false -> case ((Tgt =:= "rt_map_get_str_range") orelse
                                                    (Tgt =:= "rt_str_range_eq") orelse
                                                    (Tgt =:= "rt_clone_thread")) of
                                                    true -> 4;
                                                    false -> 6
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

%% Check indirect `call-r` / `jmp-r` target register `treg` for frame-pointer, TC-pointer or call-clobbered dead targets
%% (local code labels in `treg` are already rejected by xav-amir-step-call / xav-amir-step-ctl).
% local
% -spec xav_amir_check_ind_tgt(integer(), xai_fp_map(), integer(), string(), integer()) -> string().
xav_amir_check_ind_tgt(Treg, Fpm, Dm, FnName, Idx) ->
    case (al_truthy(xav_fpm_bare_p(Fpm)) andalso (Dm =:= 0)) of
        true -> "";
        false -> case maps:is_key(al_wrap((Treg + 16)), Fpm) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden indirect transfer to thread-context pointer in " ++ xav_reg_name(Treg));
            false -> case maps:is_key(Treg, Fpm) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden indirect transfer to frame pointer in " ++ xav_reg_name(Treg));
                false -> case (not ((Dm band xav_bitm(Treg)) =:= 0)) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden indirect transfer to call-clobbered register " ++ xav_reg_name(Treg));
                    false -> ""
                end
            end
        end
    end.

%% Proven `count - 1` bound of the staged-array count register `r` is positive (the base register may be read),
%% from the separate unsigned upper bounds `(ubnds, um)` of `st`.
% local
% -spec xav_amir_staged_cnt_pos_p(xai_amir_st(), integer()) -> boolean().
xav_amir_staged_cnt_pos_p(St, R) ->
    ((not ((al_at(St, 12) band xav_bitm(R)) =:= 0)) andalso (maps:get(R, al_at(St, 11), nil) > 1)).

%% Live-on-entry GPR mask of a direct user callee `tgt` from the inter-procedural `fn-amasks` table (rt-tbls slot 7):
%% a function of the dump has its computed mask, any other callee (another unit, never verified here) every GPR but
%% rsp/rbp/r12/r13 (53199, fail closed).
% local
% -spec xav_amir_user_callee_mask(any(), any()) -> integer().
xav_amir_user_callee_mask(Tgt, RtTbls) ->
    Amap = xav_rt_tbl(RtTbls, 7, nil),
    case ((not (Amap =:= nil orelse Amap =:= [])) andalso maps:is_key(Tgt, Amap)) of
        true -> maps:get(Tgt, Amap, nil);
        false -> 53199
    end.

%% Required stack-scratch byte span in `rdi` for the raw-pointer vector software helpers (48 for FMA, 32 for f16
%% narrow, 16 for f16 widen), or 0 for every other routine.
% -spec xav_amir_vec_scratch_size(any()) -> integer().
xav_amir_vec_scratch_size(Tgt) ->
    case (not is_list(Tgt)) of
        true -> 0;
        false -> case ((Tgt =:= "rt_fma_soft_v2f64") orelse (Tgt =:= "rt_fma_soft_v4f32")) of
            true -> 48;
            false -> case (Tgt =:= "rt_f16_narrow_v") of
                true -> 32;
                false -> case (Tgt =:= "rt_f16_widen_v") of
                    true -> 16;
                    false -> 0
                end
            end
        end
    end.

%% True when every 8-byte aligned frame slot covering `[slot, hi)` is already tagged raw (`t` or `'adr`) in `rslots`,
%% preventing an in-place float/f16 read or write from touching uninitialized/tagged/`'fx`/`'nfx`/`'clob` slots.
% local
% -spec xav_amir_vec_out_raw_ok_p(xai_rslots_map(), integer(), integer()) -> boolean().
xav_amir_vec_out_raw_ok_p(Rslots, Slot, Hi) ->
    case (Slot >= Hi) of
        true -> true;
        false -> case al_truthy(begin
            V = xav_rs_get(Rslots, Slot),
            ((V =:= true) orelse (V =:= adr))
        end) of
            true -> xav_amir_vec_out_raw_ok_p(Rslots, al_wrap((Slot + 8)), Hi);
            false -> nil
        end
    end.

%% True when some 8-byte aligned frame slot covering `[slot, hi)` is an R2-03 `'adr` address spill in `rslots`
%% (`all` nil), or when every such slot is one (`all` t).
% local
% -spec xav_amir_vec_adr_p(xai_rslots_map(), integer(), integer(), boolean()) -> boolean().
xav_amir_vec_adr_p(Rslots, Slot, Hi, All) ->
    case (Slot >= Hi) of
        true -> All;
        false -> case ((xav_rs_get(Rslots, Slot) =:= adr) =:= (not al_truthy(All))) of
            true -> (not al_truthy(All));
            false -> xav_amir_vec_adr_p(Rslots, al_wrap((Slot + 8)), Hi, All)
        end
    end.

%% Verify the raw-pointer stack-scratch buffer in `rdi` (and `rsi` provenance for `rt_f16_widen_v`) before calling
%% `rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`, or `rt_f16_widen_v`: `rdi` must be a proven
%% known-offset frame pointer with `[buf, buf+sz)` inside the allocated stack, disjoint from the protected frame
%% header, saved callee-saved slots, GC-root slots, and `'clob` spills. The helper reads all `sz` bytes and writes the
%% first 16 in place, like an XMM load and store, so every footprint word must already be raw in `rslots` (`t` or
%% `'adr`: never uninitialized, tagged or fixnum), and an `'adr` word anywhere in it needs `'adr` output words (R2-03).
% -spec xav_amir_vec_scratch_err(xai_amir_st(), integer(), string(), string(), integer()) -> string().
xav_amir_vec_scratch_err(St, Sz, Tgt, FnName, Idx) ->
    Rsp = al_at(St, 0),
    Nslots = al_at(St, 1),
    Flags = al_at(St, 2),
    Rslots = al_at(St, 6),
    Soffs = al_at(St, 7),
    Fpm = al_at(St, 10),
    Cd = al_at(St, 13),
    Dm = xav_cd_dead(Cd),
    Framed = xav_flag_pm(Flags, 1),
    HasPushi = xav_flag_pm(Flags, 2),
    RbpSaved = xav_flag_pm(Flags, 4),
    Nhi = case (xav_hi(Flags) > Nslots) of
        true -> xav_hi(Flags);
        false -> Nslots
    end,
    GcHi = al_wrap((-8 * al_wrap((Nhi + 1)))),
    Be = xav_fp_base_ea(7, Rsp, Framed, Fpm),
    E7 = xav_amir_check_arg_reg(7, Fpm, Dm, Tgt, 7, -1, -1, FnName, Idx),
    E6 = case (Tgt =:= "rt_f16_widen_v") of
        true -> xav_amir_check_arg_reg(6, Fpm, Dm, Tgt, -1, -1, -1, FnName, Idx);
        false -> ""
    end,
    case (not (E7 =:= "")) of
        true -> E7;
        false -> case (not (E6 =:= "")) of
            true -> E6;
            false -> case (not is_number(Be)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch buffer in rdi is not a known-offset frame pointer for " ++ Tgt);
                false -> case (Be < Rsp) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch buffer in rdi below allocated stack rsp for " ++ Tgt);
                    false -> case (not al_truthy(Framed)) of
                        true -> EndEa = al_wrap((Be + Sz)),
                        case (EndEa > case al_truthy(RbpSaved) of
                            true -> -8;
                            false -> 0
                        end) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": unframed vector scratch buffer overlaps saved rbp/caller frame for " ++ Tgt);
                            false -> case ((not (Soffs =:= nil orelse Soffs =:= [])) andalso
                                al_truthy(xav_amir_soffs_overlap_p(Soffs, Be, EndEa))) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch buffer overlaps saved callee-saved register slot for " ++ Tgt);
                                false -> ""
                            end
                        end;
                        false -> RbpOff = al_wrap((Be + 8)),
                        RbpEnd = al_wrap((RbpOff + Sz)),
                        case (RbpEnd > -8) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch buffer [rbp" ++ al_str(RbpOff) ++ ".." ++ al_str(RbpEnd) ++ ") overlaps protected frame header for " ++ Tgt);
                            false -> case al_truthy(xav_amir_soffs_overlap_p(Soffs, RbpOff, RbpEnd)) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch buffer [rbp" ++ al_str(RbpOff) ++ ".." ++ al_str(RbpEnd) ++ ") overlaps saved callee-saved register slot for " ++ Tgt);
                                false -> case (al_truthy(HasPushi) andalso (Nhi > 0) andalso (RbpOff < -8) andalso (RbpEnd > GcHi)) of
                                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch buffer [rbp" ++ al_str(RbpOff) ++ ".." ++ al_str(RbpEnd) ++ ") overlaps GC-root slots for " ++ Tgt);
                                    false -> case ((not ((Cd band 1048576) =:= 0)) andalso al_truthy(xav_amir_clob_range_p(Rslots, RbpOff, Sz))) of
                                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch buffer [rbp" ++ al_str(RbpOff) ++ ".." ++ al_str(RbpEnd) ++ ") overlaps call-clobbered spill slot for " ++ Tgt);
                                        false -> case (not al_truthy(xav_amir_vec_out_raw_ok_p(Rslots, (RbpOff band -8), RbpEnd))) of
                                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch footprint [rbp" ++ al_str(RbpOff) ++ ".." ++ al_str(RbpEnd) ++ ") is not pre-initialized raw scratch for " ++ Tgt);
                                            false -> case (al_truthy(xav_amir_vec_adr_p(Rslots, (RbpOff band -8), RbpEnd, nil)) andalso
                                                (not al_truthy(xav_amir_vec_adr_p(Rslots, (RbpOff band -8), al_wrap((RbpOff + 16)), true)))) of
                                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": vector scratch reads an address spill into unmarked raw output for " ++ Tgt);
                                                false -> ""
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

%% Count of leading SysV argument registers (`rdi`, `rsi`, `rdx`) that MUST hold tagged Alien values (never `vk == 2`
%% `'raw`, such as a forged tag-2/tag-5 immediate) for runtime routine `tgt`, or 0 when arguments may be raw.
% local
% -spec xav_amir_rt_val_arg_n(string()) -> integer().
xav_amir_rt_val_arg_n(Tgt) ->
    case ((Tgt =:= "rt_err_i64_val") orelse
        (Tgt =:= "rt_w1d_val_to_low_u64") orelse
        (Tgt =:= "rt_neg") orelse
        (Tgt =:= "rt_f64_unbox") orelse
        (Tgt =:= "rt_f64_from_i64_u") orelse
        (Tgt =:= "rt_val_to_i64") orelse
        (Tgt =:= "rt_val_to_raw_i64") orelse
        (Tgt =:= "rt_fbip_reverse")) of
        true -> 1;
        false -> case ((Tgt =:= "rt_str_append2") orelse
            (Tgt =:= "rt_add2") orelse
            (Tgt =:= "rt_add2_fold") orelse
            (Tgt =:= "rt_sub2") orelse
            (Tgt =:= "rt_sub2_fold") orelse
            (Tgt =:= "rt_mul2") orelse
            (Tgt =:= "rt_mul2_fold") orelse
            (Tgt =:= "rt_div2") orelse
            (Tgt =:= "rt_mod2") orelse
            (Tgt =:= "rt_cmp") orelse
            (Tgt =:= "rt_cmp_i") orelse
            (Tgt =:= "rt_equal_bool")) of
            true -> 2;
            false -> case ((Tgt =:= "rt_fbip_vec_set") orelse (Tgt =:= "rt_fbip_map_put")) of
                true -> 3;
                false -> case (not ((al_len(Tgt) >= 6) andalso al_truthy(string_eq_at(Tgt, 0, "rt_b_")))) of
                    true -> 0;
                    false -> case al_at(Tgt, 5) of
                        97 -> case ((Tgt =:= "rt_b_at") orelse (Tgt =:= "rt_b_assoc")) of
                            true -> 2;
                            false -> 0
                        end;
                        99 -> case ((Tgt =:= "rt_b_car") orelse
                            (Tgt =:= "rt_b_cdr") orelse
                            (Tgt =:= "rt_b_cadr") orelse
                            (Tgt =:= "rt_b_cddr") orelse
                            (Tgt =:= "rt_b_caar") orelse
                            (Tgt =:= "rt_b_cdar") orelse
                            (Tgt =:= "rt_b_char_code")) of
                            true -> 1;
                            false -> case ((Tgt =:= "rt_b_cons") orelse (Tgt =:= "rt_b_char_code_at")) of
                                true -> 2;
                                false -> 0
                            end
                        end;
                        101 -> case ((Tgt =:= "rt_b_eq") orelse (Tgt =:= "rt_b_equal")) of
                            true -> 2;
                            false -> 0
                        end;
                        102 -> case ((Tgt =:= "rt_b_format_sexp") orelse
                            (Tgt =:= "rt_b_f64p") orelse
                            (Tgt =:= "rt_b_functionp") orelse
                            (Tgt =:= "rt_b_f64_to_int") orelse
                            (Tgt =:= "rt_b_f64_to_str") orelse
                            (Tgt =:= "rt_b_f64_vecp") orelse
                            (Tgt =:= "rt_b_f64_vec_len") orelse
                            (Tgt =:= "rt_b_f32_vecp") orelse
                            (Tgt =:= "rt_b_f32_vec_len")) of
                            true -> 1;
                            false -> 0
                        end;
                        103 -> case ((Tgt =:= "rt_b_gt") orelse (Tgt =:= "rt_b_ge")) of
                            true -> 2;
                            false -> 0
                        end;
                        105 -> case ((Tgt =:= "rt_b_int") orelse
                            (Tgt =:= "rt_b_i64_bit_raw") orelse
                            (Tgt =:= "rt_b_i64_vecp") orelse
                            (Tgt =:= "rt_b_i64_vec_len") orelse
                            (Tgt =:= "rt_b_i32_vecp") orelse
                            (Tgt =:= "rt_b_i32_vec_len")) of
                            true -> 1;
                            false -> 0
                        end;
                        108 -> case ((Tgt =:= "rt_b_len") orelse (Tgt =:= "rt_b_length") orelse (Tgt =:= "rt_b_list_to_vec")) of
                            true -> 1;
                            false -> case ((Tgt =:= "rt_b_lt") orelse (Tgt =:= "rt_b_le")) of
                                true -> 2;
                                false -> 0
                            end
                        end;
                        109 -> case ((Tgt =:= "rt_b_mapp") orelse
                            (Tgt =:= "rt_b_map_len") orelse
                            (Tgt =:= "rt_b_map_keys") orelse
                            (Tgt =:= "rt_b_map_from_pairs")) of
                            true -> 1;
                            false -> case ((Tgt =:= "rt_b_map_get") orelse
                                (Tgt =:= "rt_b_map_has") orelse
                                (Tgt =:= "rt_b_map_get_raw") orelse
                                (Tgt =:= "rt_b_map_has_raw") orelse
                                (Tgt =:= "rt_b_map_get_sym_raw") orelse
                                (Tgt =:= "rt_b_map_has_sym_raw") orelse
                                (Tgt =:= "rt_b_map_del") orelse
                                (Tgt =:= "rt_b_map_merge") orelse
                                (Tgt =:= "rt_b_member")) of
                                true -> 2;
                                false -> case (Tgt =:= "rt_b_map_put") of
                                    true -> 3;
                                    false -> 0
                                end
                            end
                        end;
                        110 -> case ((Tgt =:= "rt_b_null") orelse
                            (Tgt =:= "rt_b_not") orelse
                            (Tgt =:= "rt_b_numberp") orelse
                            (Tgt =:= "rt_b_number_to_string")) of
                            true -> 1;
                            false -> case ((Tgt =:= "rt_b_nth") orelse (Tgt =:= "rt_b_num_eq")) of
                                true -> 2;
                                false -> 0
                            end
                        end;
                        112 -> case ((Tgt =:= "rt_b_pairp") orelse
                            (Tgt =:= "rt_b_pidp") orelse
                            (Tgt =:= "rt_b_pvecp") orelse
                            (Tgt =:= "rt_b_pvec_len")) of
                            true -> 1;
                            false -> case ((Tgt =:= "rt_b_pvec_ref") orelse (Tgt =:= "rt_b_pvec_push")) of
                                true -> 2;
                                false -> case (Tgt =:= "rt_b_put") of
                                    true -> 3;
                                    false -> 0
                                end
                            end
                        end;
                        114 -> case (Tgt =:= "rt_b_reverse") of
                            true -> 1;
                            false -> 0
                        end;
                        115 -> case ((Tgt =:= "rt_b_str") orelse
                            (Tgt =:= "rt_b_sym") orelse
                            (Tgt =:= "rt_b_symbolp") orelse
                            (Tgt =:= "rt_b_stringp") orelse
                            (Tgt =:= "rt_b_slicep") orelse
                            (Tgt =:= "rt_b_string_length") orelse
                            (Tgt =:= "rt_b_slice_len") orelse
                            (Tgt =:= "rt_b_string_to_symbol") orelse
                            (Tgt =:= "rt_b_symbol_to_string") orelse
                            (Tgt =:= "rt_b_string_to_number") orelse
                            (Tgt =:= "rt_b_slice_to_string") orelse
                            (Tgt =:= "rt_b_slice_to_symbol")) of
                            true -> 1;
                            false -> case ((Tgt =:= "rt_b_string_ref") orelse
                                (Tgt =:= "rt_b_string_join") orelse
                                (Tgt =:= "rt_b_slice_ref") orelse
                                (Tgt =:= "rt_b_slice_eq")) of
                                true -> 2;
                                false -> case ((Tgt =:= "rt_b_substring") orelse
                                    (Tgt =:= "rt_b_string_eq_at") orelse
                                    (Tgt =:= "rt_b_string_find") orelse
                                    (Tgt =:= "rt_b_slice")) of
                                    true -> 3;
                                    false -> 0
                                end
                            end
                        end;
                        117 -> case ((Tgt =:= "rt_b_u8_vecp") orelse
                            (Tgt =:= "rt_b_u8_vec_len") orelse
                            (Tgt =:= "rt_b_u64") orelse
                            (Tgt =:= "rt_b_u64_to_i64") orelse
                            (Tgt =:= "rt_b_u64_not") orelse
                            (Tgt =:= "rt_b_u64_bswap")) of
                            true -> 1;
                            false -> case ((Tgt =:= "rt_b_u64_add") orelse
                                (Tgt =:= "rt_b_u64_sub") orelse
                                (Tgt =:= "rt_b_u64_mul") orelse
                                (Tgt =:= "rt_b_u64_mulhi") orelse
                                (Tgt =:= "rt_b_u64_div") orelse
                                (Tgt =:= "rt_b_u64_rem") orelse
                                (Tgt =:= "rt_b_u64_add_carry") orelse
                                (Tgt =:= "rt_b_u64_sub_borrow") orelse
                                (Tgt =:= "rt_b_u64_and") orelse
                                (Tgt =:= "rt_b_u64_or") orelse
                                (Tgt =:= "rt_b_u64_xor") orelse
                                (Tgt =:= "rt_b_u64_shl") orelse
                                (Tgt =:= "rt_b_u64_shr") orelse
                                (Tgt =:= "rt_b_u64_sar") orelse
                                (Tgt =:= "rt_b_u64_rotl") orelse
                                (Tgt =:= "rt_b_u64_rotr") orelse
                                (Tgt =:= "rt_b_u64_eq") orelse
                                (Tgt =:= "rt_b_u64_lt") orelse
                                (Tgt =:= "rt_b_u64_le") orelse
                                (Tgt =:= "rt_b_u64_gt") orelse
                                (Tgt =:= "rt_b_u64_ge")) of
                                true -> 2;
                                false -> 0
                            end
                        end;
                        118 -> case ((Tgt =:= "rt_b_vecp") orelse (Tgt =:= "rt_b_vec_len")) of
                            true -> 1;
                            false -> case ((Tgt =:= "rt_b_vec_ref") orelse (Tgt =:= "rt_b_vec_make")) of
                                true -> 2;
                                false -> case (Tgt =:= "rt_b_vec_set") of
                                    true -> 3;
                                    false -> 0
                                end
                            end
                        end;
                        _ -> 0
                    end
                end
            end
        end
    end.

%% Reject raw (`vk == 2`) values passed into guaranteed tagged-`val` SysV argument registers of runtime routine `tgt`.
% local
% -spec xav_amir_rt_val_arg_err(string(), integer(), string(), integer()) -> string().
xav_amir_rt_val_arg_err(Tgt, Vk, FnName, Idx) ->
    N = xav_amir_rt_val_arg_n(Tgt),
    case (N =< 0) of
        true -> "";
        false -> case (xav_vk_get(Vk, 7) =:= 2) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": raw/unboxed value passed in rdi to " ++ Tgt);
            false -> case ((N >= 2) andalso (xav_vk_get(Vk, 6) =:= 2)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": raw/unboxed value passed in rsi to " ++ Tgt);
                false -> case ((N >= 3) andalso (xav_vk_get(Vk, 2) =:= 2)) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": raw/unboxed value passed in rdx to " ++ Tgt);
                    false -> ""
                end
            end
        end
    end.

%% Compute non-fpm R2-03 address-provenance bitmask of `st`: fresh allocation pointers (`amask`), untagged heap
%% pointers (`aux >> 32`), and extra address-derived registers (`cd.adr`).
% local
% -spec xav_amir_transfer_adr_mask(xai_amir_st()) -> integer().
xav_amir_transfer_adr_mask(St) ->
    ((al_at(St, 3) band 65535) bor (((al_at(St, 8) bsr 32) band 65535) bor xav_cd_adr(al_at(St, 13)))).

%% Lowest GPR bit index set in nonzero 16-bit bitmask `m` starting from `r`.
% local
% -spec xav_amir_low_bit_reg(integer(), integer()) -> integer().
xav_amir_low_bit_reg(M, R) ->
    case (R >= 16) of
        true -> 0;
        false -> case (not ((M band 1) =:= 0)) of
            true -> R;
            false -> xav_amir_low_bit_reg((M bsr 1), al_wrap((R + 1)))
        end
    end.

%% Reject any GPR in `mask` carrying R2-03 address provenance (`amask`, `aux.untag`, `cd.adr`) at a transfer to `tgt`.
% local
% -spec xav_amir_adr_mask_err(integer(), integer(), any(), string(), integer()) -> string().
xav_amir_adr_mask_err(Mask, AdrM, Tgt, FnName, Idx) ->
    Hit = (Mask band AdrM),
    case (Hit =:= 0) of
        true -> "";
        false ->
            (FnName ++ "@" ++ al_str(Idx) ++ ": address-derived or raw allocation pointer in " ++ xav_reg_name(xav_amir_low_bit_reg(Hit, 0)) ++ " passed to " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> al_str(Tgt)
end)
    end.

%% Intra-procedural argument provenance check for direct `rt_*` calls/jumps, direct user calls/tail-jumps (against the
%% callee's live-on-entry mask) and indirect `call-r`/`jmp-r`. Enforces TC, local-code-label, exact-label,
%% frame-pointer, call-clobbered-dead and raw-in-val-arg rules (with audited exceptions for `rt_alloc_clo`,
%% `rt_tail_guard`, `rt_call_clo`, variadic staged arrays, and stack-scratch vector soft helpers).
% -spec xav_amir_call_prov_err(integer(), any(), xai_amir_st(), any(), string(), integer()) -> string().
xav_amir_call_prov_err(Op, Tgt, St, RtTbls, FnName, Idx) ->
    Fpm = al_at(St, 10),
    Dm = xav_cd_dead(al_at(St, 13)),
    Clean = case al_truthy(xav_fpm_bare_p(Fpm)) of true -> (Dm =:= 0); false -> nil end,
    case ((Op =:= 59) orelse (Op =:= 60)) of
        true -> case al_truthy(Clean) of
            true -> "";
            false -> case (not is_number(Tgt)) of
                true -> xav_amir_check_sysv_n(6, Fpm, Dm, nil, -1, -1, -1, FnName, Idx);
                false -> Te = xav_amir_check_ind_tgt(Tgt, Fpm, Dm, FnName, Idx),
                case (not (Te =:= "")) of
                    true -> Te;
                    false -> xav_amir_check_sysv_n(6, Fpm, Dm, nil, -1, Tgt, -1, FnName, Idx)
                end
            end
        end;
        false -> case (not is_list(Tgt)) of
            true -> "";
            false -> case (not al_truthy(string_eq_at(Tgt, 0, "rt_"))) of
                true -> case al_truthy(Clean) of
                    true -> "";
                    false ->
                        xav_amir_check_mask_regs(
                            xav_amir_user_callee_mask(Tgt, RtTbls),
                            0,
                            Fpm,
                            Dm,
                            Tgt,
                            -1,
                            -1,
                            -1,
                            FnName,
                            Idx
                        )
                end;
                false -> case (Tgt =:= "rt_arena_unwind_to") of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden standalone call to rt_arena_unwind_to outside verified catch-arena-unwind block");
                    false -> case (Tgt =:= "rt_call_clo") of
                        true -> We = xav_amir_staged_window_err(St, 6, 2, Tgt, FnName, Idx),
                        case (not (We =:= "")) of
                            true -> We;
                            false -> case al_truthy(Clean) of
                                true -> "";
                                false -> xav_amir_check_clo_regs(
                                    Fpm,
                                    Dm,
                                    Tgt,
                                    case al_truthy(xav_amir_staged_cnt_pos_p(St, 6)) of
                                        true -> 2;
                                        false -> -1
                                    end,
                                    FnName,
                                    Idx
                                )
                            end
                        end;
                        false -> case al_truthy(xav_rt_variadic_name_p(Tgt)) of
                            true -> We_1 = xav_amir_staged_window_err(St, 7, 6, Tgt, FnName, Idx),
                            case (not (We_1 =:= "")) of
                                true -> We_1;
                                false -> case al_truthy(Clean) of
                                    true -> "";
                                    false -> xav_amir_check_sysv_n(
                                        2,
                                        Fpm,
                                        Dm,
                                        Tgt,
                                        case al_truthy(xav_amir_staged_cnt_pos_p(St, 7)) of
                                            true -> 6;
                                            false -> -1
                                        end,
                                        -1,
                                        -1,
                                        FnName,
                                        Idx
                                    )
                                end
                            end;
                            false -> case (xav_amir_vec_scratch_size(Tgt) > 0) of
                                true -> xav_amir_vec_scratch_err(St, xav_amir_vec_scratch_size(Tgt), Tgt, FnName, Idx);
                                false -> case (Tgt =:= "rt_err_i64_val") of
                                    true -> Pe = case al_truthy(Clean) of
                                        true -> "";
                                        false -> xav_amir_check_sysv_n(1, Fpm, Dm, Tgt, -1, -1, -1, FnName, Idx)
                                    end,
                                    case (not (Pe =:= "")) of
                                        true -> Pe;
                                        false -> xav_amir_rt_val_arg_err(Tgt, al_at(St, 5), FnName, Idx)
                                    end;
                                    false -> case al_truthy(xav_trap_label_p(Tgt)) of
                                        true -> "";
                                        false -> case (Tgt =:= "rt_alloc_clo") of
                                            true -> case al_truthy(Clean) of
                                                true -> "";
                                                false -> xav_amir_check_sysv_n(4, Fpm, Dm, Tgt, -1, 7, -1, FnName, Idx)
                                            end;
                                            false -> case (Tgt =:= "rt_tail_guard") of
                                                true -> case al_truthy(Clean) of
                                                    true -> "";
                                                    false -> xav_amir_check_tg_regs(Fpm, Dm, Tgt, FnName, Idx)
                                                end;
                                                false -> case (Tgt =:= "rt_tail_guard_chk") of
                                                    true -> case al_truthy(Clean) of
                                                        true -> "";
                                                        false ->
                                                            E0 = xav_amir_check_arg_reg(0, Fpm, Dm, Tgt, -1, -1, -1, FnName, Idx),
                                                            case (not (E0 =:= "")) of
                                                                true -> E0;
                                                                false -> xav_amir_check_arg_reg(11, Fpm, Dm, Tgt, -1, -1, -1, FnName, Idx)
                                                            end
                                                    end;
                                                    false -> case (Tgt =:= "rt_x64_wr_slow") of
                                                        true -> Pe_1 = case al_truthy(Clean) of
                                                            true -> "";
                                                            false -> xav_amir_check_arg_reg(10, Fpm, Dm, Tgt, -1, -1, -1, FnName, Idx)
                                                        end,
                                                        case (not (Pe_1 =:= "")) of
                                                            true -> Pe_1;
                                                            false -> case (xav_vk_get(al_at(St, 5), 10) =:= 0) of
                                                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": uninitialized r10 passed to rt_x64_wr_slow");
                                                                false -> ""
                                                            end
                                                        end;
                                                        false -> case (Tgt =:= "rt_call_clo_vec") of
                                                            true -> case al_truthy(Clean) of
                                                                true -> "";
                                                                false -> xav_amir_check_clo_regs(Fpm, Dm, Tgt, -1, FnName, Idx)
                                                            end;
                                                            false -> Pe_2 = case al_truthy(Clean) of
                                                                true -> "";
                                                                false -> xav_amir_check_sysv_n(xav_amir_rt_arity(Tgt), Fpm, Dm, Tgt, -1, -1, -1, FnName, Idx)
                                                            end,
                                                            case (not (Pe_2 =:= "")) of
                                                                true -> Pe_2;
                                                                false -> xav_amir_rt_val_arg_err(Tgt, al_at(St, 5), FnName, Idx)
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

%% Check return registers at `ret` (`op 21`) so a callee cannot launder TC, frame, code-label or dead call-clobbered
%% provenance back to its caller in `rax` (non-`$f64`) or in the multi-value registers published in state slot 13.
% -spec xav_amir_ret_prov_err(xai_amir_st(), string(), integer()) -> string().
xav_amir_ret_prov_err(St, FnName, Idx) ->
    Fpm = al_at(St, 10),
    Cd = al_at(St, 13),
    Dm = xav_cd_dead(Cd),
    case (al_truthy(xav_fpm_bare_p(Fpm)) andalso (Cd =:= 0)) of
        true -> "";
        false ->
            Mvraw = xav_cd_mv(Cd),
            Mvk = (Mvraw band 7),
            E0 = case al_truthy(xav_str_ends_with_p(FnName, "$f64")) of
                true -> "";
                false -> xav_amir_check_arg_reg(0, Fpm, Dm, "<return>", -1, -1, -1, FnName, Idx)
            end,
            case (not (E0 =:= "")) of
                true -> E0;
                false -> case (not ((Mvraw band 8) =:= 0)) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": call-clobbered register returned via published MV return");
                    false -> case (Mvk < 2) of
                        true -> "";
                        false -> xav_amir_check_mask_regs(
                            xav_amir_mv_need_mask(Mvk),
                            0,
                            Fpm,
                            Dm,
                            "<mv-return>",
                            -1,
                            -1,
                            -1,
                            FnName,
                            Idx
                        )
                    end
                end
            end
    end.

%% GPR mask of the extra multi-value return registers a published count `k` makes the caller read: rdx for 2, rdx/rcx
%% for 3, rdx/rcx/r8 for 4 or more (the remaining values live in the GC-scanned mv-roots).
% -spec xav_amir_mv_need_mask(integer()) -> integer().
xav_amir_mv_need_mask(K) ->
    case (K >= 4) of
        true -> 262;
        false -> case (K =:= 3) of
            true -> 6;
            false -> case (K =:= 2) of
                true -> 4;
                false -> 0
            end
        end
    end.

%% True when `ins` is `bsf`/`bsr d, s` (78 / 139) whose source `s` is proven nonzero in `fpm[42]`, so the instruction
%% unconditionally writes all 64 bits of `d` and never observes the prior value of `d`.
% -spec xav_amir_bsx_nz_p(list(), xai_fp_map()) -> boolean().
xav_amir_bsx_nz_p(Ins, Fpm) ->
    Op = al_car(Ins),
    (((Op =:= 78) orelse (Op =:= 139)) andalso
        (not ((xav_fpm_nz(Fpm) band xav_bitm(xav_i2(Ins))) =:= 0))).

%% Advance must-nonzero GPR bitmask `fpm[42]` across one non-call instruction `ins`, reading old mask from `fpm` and
%% writing onto `fpm-out` with zero map mutations when the mask is absent and unchanged.
% -spec xav_amir_nz_step(list(), any(), integer(), integer(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_amir_nz_step(Ins, PrevIns, Op, Wmask, Fpm, FpmOut) ->
    Nz0 = xav_fpm_nz(Fpm),
    case (Nz0 =:= 0) of
        true -> case (FpmOut =:= Fpm) of
            true -> FpmOut;
            false -> xav_fpm_nz_put(FpmOut, 0)
        end;
        false -> case (Op =:= 1) of
            true -> D = xav_i1(Ins),
            S = xav_i2(Ins),
            Db = xav_bitm(D),
            Clr = (Nz0 band ((Db bxor 65535) band 65535)),
            Nz1 = case ((Nz0 band xav_bitm(S)) =:= 0) of
                true -> Clr;
                false -> (Clr bor Db)
            end,
            case ((FpmOut =:= Fpm) andalso (Nz1 =:= Nz0)) of
                true -> FpmOut;
                false -> xav_fpm_nz_put(FpmOut, Nz1)
            end;
            false -> case ((Op =:= 76) andalso (not al_truthy(xav_amir_bsx_cmove_p(Ins, PrevIns)))) of
                true -> D_1 = xav_i2(Ins),
                S_1 = xav_i3(Ins),
                Db_1 = xav_bitm(D_1),
                Both = ((not ((Nz0 band Db_1) =:= 0)) andalso (not ((Nz0 band xav_bitm(S_1)) =:= 0))),
                Nz1_1 = case al_truthy(Both) of
                    true -> Nz0;
                    false -> (Nz0 band ((Db_1 bxor 65535) band 65535))
                end,
                case ((FpmOut =:= Fpm) andalso (Nz1_1 =:= Nz0)) of
                    true -> FpmOut;
                    false -> xav_fpm_nz_put(FpmOut, Nz1_1)
                end;
                false -> case (Wmask =:= 0) of
                    true -> case (FpmOut =:= Fpm) of
                        true -> FpmOut;
                        false -> xav_fpm_nz_put(FpmOut, Nz0)
                    end;
                    false -> Nz1_2 = (Nz0 band ((Wmask bxor 65535) band 65535)),
                    case ((FpmOut =:= Fpm) andalso (Nz1_2 =:= Nz0)) of
                        true -> FpmOut;
                        false -> xav_fpm_nz_put(FpmOut, Nz1_2)
                    end
                end
            end
        end
    end.

%% Preserve only `keep-m` bits of must-nonzero GPR bitmask `fpm[42]` across a call.
% -spec xav_amir_nz_step_call(integer(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_amir_nz_step_call(KeepM, FpmIn, FpmOut) ->
    Nz1 = (xav_fpm_nz(FpmIn) band KeepM),
    case ((FpmOut =:= FpmIn) andalso (Nz1 =:= xav_fpm_nz(FpmIn))) of
        true -> FpmOut;
        false -> xav_fpm_nz_put(FpmOut, Nz1)
    end.

%% Identify a ZF-setting instruction before jcc `i0` in `[s, ...)` that proves register `r` nonzero on its `ZF=0` edge;
%% returns `(values r pol copies-p)` where `pol` is `"e"` or `"ne"` and `copies-p` is true when prior copies share `r != 0`.
% local
% -spec xav_nz_guard_shape(xai_inst_vec(), integer(), integer()) -> {integer(), string(), boolean()}.
xav_nz_guard_shape(Imap, S, I0) ->
    Cc0 = al_nth(1, al_at(Imap, I0)),
    case (not ((Cc0 =:= "e") orelse (Cc0 =:= "ne"))) of
        true -> {values, -1, "", nil};
        false ->
            K = xav_zero_guard_skip_xmm(Imap, S, al_wrap((I0 - 1))),
            case (K < S) of
                true -> {values, -1, "", nil};
                false ->
                    Ins1 = al_at(Imap, K),
                    Op1 = al_car(Ins1),
                    case ((Op1 =:= 28) andalso
                        al_truthy(xav_reg_ok_p(xav_i1(Ins1))) andalso
                        (xav_i1(Ins1) =:= xav_i2(Ins1))) of
                        true -> {values, xav_i1(Ins1), Cc0, true};
                        false -> case ((Op1 =:= 10) andalso al_truthy(xav_reg_ok_p(xav_i1(Ins1))) andalso (xav_i2(Ins1) =:= 0)) of
                            true -> {values, xav_i1(Ins1), Cc0, true};
                            false -> case (((Op1 =:= 23) orelse (Op1 =:= 24) orelse (Op1 =:= 25) orelse (Op1 =:= 26) orelse (Op1 =:= 27)) andalso
                                al_truthy(xav_reg_ok_p(xav_i1(Ins1))) andalso
                                al_truthy(xav_reg_ok_p(xav_i2(Ins1)))) of
                                true -> {values, xav_i1(Ins1), Cc0, nil};
                                false -> case (((Op1 =:= 11) orelse (Op1 =:= 12) orelse (Op1 =:= 31) orelse (Op1 =:= 32) orelse (Op1 =:= 33)) andalso
                                    al_truthy(xav_reg_ok_p(xav_i1(Ins1))) andalso
                                    is_number(xav_i2(Ins1)) andalso
                                    (not is_float(xav_i2(Ins1))) andalso
                                    al_truthy(xav_i32_ok_p(xav_i2(Ins1)))) of
                                    true -> {values, xav_i1(Ins1), Cc0, nil};
                                    false -> case (((Op1 =:= 34) orelse (Op1 =:= 35) orelse (Op1 =:= 36)) andalso
                                        al_truthy(xav_reg_ok_p(xav_i1(Ins1))) andalso
                                        al_truthy(fixnump(xav_i2(Ins1))) andalso
                                        (not ((xav_i2(Ins1) band 63) =:= 0))) of
                                        true -> {values, xav_i1(Ins1), Cc0, nil};
                                        false -> {values, -1, "", nil}
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Target block and GPR bitmask `(values blk mask)` proven nonzero on the `ZF=0` edge leaving block `[s, e)`, or
%% `(values -1 0)` when the block does not end in a recognized nonzero-proving `jcc`.
% -spec xav_nz_guard_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), any()) -> {integer(), integer()}.
xav_nz_guard_edge(Imap, S, E, L2b, FallBlk, Eq0) ->
    I0 = al_wrap((E - 1)),
    case ((al_wrap((I0 - 1)) < S) orelse
        al_truthy(begin
            Op0 = al_car(al_at(Imap, I0)),
            (not ((Op0 =:= 5) orelse (Op0 =:= 6)))
        end)) of
        true -> {values, -1, 0};
        false ->
            {values, R, Pol, CopiesP} = xav_nz_guard_shape(Imap, S, I0),
            case (R < 0) of
                true -> {values, -1, 0};
                false ->
                    Tgt = al_nth(2, al_at(Imap, I0)),
                    Tk = xav_lbl_key(Tgt),
                    Blk = case (Pol =:= "e") of
                        true -> case (al_truthy(xav_trap_label_p(Tgt)) orelse
                            (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk)))) of
                            true -> FallBlk;
                            false -> -1
                        end;
                        false -> case (Pol =:= "ne") of
                            true -> case (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk))) of
                                true -> maps:get(Tk, L2b, nil);
                                false -> -1
                            end;
                            false -> -1
                        end
                    end,
                    case (Blk < 0) of
                        true -> {values, -1, 0};
                        false ->
                            Mask = case al_truthy(CopiesP) of
                                true ->
                                    K = xav_zero_guard_skip_xmm(Imap, S, al_wrap((I0 - 1))),
                                    Vids = xav_vid_sim_loop(Imap, S, K, xav_eq_to_vids(Eq0, 0, #{}), 16),
                                    Vr = al_map_get_or(Vids, R, R),
                                    (xav_vid_match_mask_loop(Vids, Vr, Vr, 0, 0) bor xav_bitm(R));
                                false -> xav_bitm(R)
                            end,
                            {values, Blk, Mask}
                    end
            end
    end.

%% Set must-nonzero GPR bits `nz-m` inside `fpm[42]` on every edge entering `nz-blk`.
% -spec xav_amir_mark_nz_edges(xai_edge_list(), integer(), integer(), xai_edge_list()) -> xai_edge_list().
xav_amir_mark_nz_edges(Edges, NzBlk, NzM, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ed = al_car(Edges),
            St = al_cdr(Ed),
            case (not (al_car(Ed) =:= NzBlk)) of
                true -> xav_amir_mark_nz_edges(al_cdr(Edges), NzBlk, NzM, al_cons(Ed, Acc));
                false ->
                    Fpm = al_at(St, 10),
                    Nz1 = (xav_fpm_nz(Fpm) bor NzM),
                    Nfpm = xav_fpm_nz_put(Fpm, Nz1),
                    Nst = xav_amir_st_cfi_of(
                        xav_amir_mk_st(
                            al_at(St, 0),
                            al_at(St, 1),
                            al_at(St, 2),
                            al_at(St, 3),
                            al_at(St, 4),
                            al_at(St, 5),
                            al_at(St, 6),
                            al_at(St, 7),
                            al_at(St, 8),
                            al_at(St, 9),
                            Nfpm,
                            al_at(St, 11),
                            al_at(St, 12),
                            al_at(St, 13)
                        ),
                        St
                    ),
                    xav_amir_mark_nz_edges(al_cdr(Edges), NzBlk, NzM, al_cons(al_cons(al_car(Ed), Nst), Acc))
            end
    end.

%% Call-clobbered dead-register mask (state slot 13) after one non-call instruction: overwriting a register clears its
%% bit, a computation from a dead register propagates it, and a reload from a `'clob` frame spill sets it.
% local
% -spec xav_amir_clob_dead_mask(list(), any(), integer(), boolean(), integer(), boolean(), xai_rslots_map(), xai_fp_map(), integer(), integer()) -> integer().
xav_amir_clob_dead_mask(Ins, PrevIns, C0, Spill, Rsp, Framed, Rslots, Fpm, Rmask, Wmask) ->
    Op = al_car(Ins),
    Notw = ((Wmask bxor 65535) band 65535),
    case ((Op =:= 2) andalso (not al_truthy(Spill))) of
        true -> (C0 band Notw);
        false -> case (Op =:= 2) of
            true -> Be = case al_truthy(Framed) of
                true -> xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm);
                false -> nil
            end,
            Roff = case is_number(Be) of
                true -> al_wrap((al_wrap((Be + xav_i3(Ins))) + 8));
                false -> 1
            end,
            ClobLd = (((Roff band 7) =:= 0) andalso (xav_rs_get(Rslots, Roff) =:= clob)),
            case al_truthy(ClobLd) of
                true -> ((C0 band Notw) bor xav_bitm(xav_i1(Ins)));
                false -> (C0 band Notw)
            end;
            false -> case (C0 =:= 0) of
                true -> 0;
                false -> case ((Op =:= 9) orelse (Op =:= 59) orelse (Wmask =:= 0)) of
                    true -> C0;
                    false -> case ((Op =:= 4) orelse
                        (Op =:= 15) orelse
                        (Op =:= 16) orelse
                        (Op =:= 70) orelse
                        (Op =:= 80) orelse
                        (Op =:= 93) orelse
                        (Op =:= 260) orelse
                        (Op =:= 271) orelse
                        (Op =:= 272) orelse
                        al_truthy(xav_amir_setcc_zext_p(Ins, PrevIns)) orelse
                        (((Op =:= 24) orelse (Op =:= 27) orelse (Op =:= 163)) andalso (xav_i1(Ins) =:= xav_i2(Ins)))) of
                        true -> (C0 band Notw);
                        false -> case (Op =:= 1) of
                            true -> case ((C0 band xav_bitm(xav_i2(Ins))) =:= 0) of
                                true -> (C0 band Notw);
                                false -> ((C0 band Notw) bor xav_bitm(xav_i1(Ins)))
                            end;
                            false -> case al_truthy(xav_amir_bsx_nz_p(Ins, Fpm)) of
                                true -> case ((C0 band xav_bitm(xav_i2(Ins))) =:= 0) of
                                    true -> (C0 band Notw);
                                    false -> ((C0 band Notw) bor xav_bitm(xav_i1(Ins)))
                                end;
                                false -> case al_truthy(xav_amir_bsx_cmove_p(Ins, PrevIns)) of
                                    true -> case ((C0 band (xav_bitm(xav_i2(PrevIns)) bor xav_bitm(xav_i3(Ins)))) =:= 0) of
                                        true -> (C0 band Notw);
                                        false -> ((C0 band Notw) bor xav_bitm(xav_i2(Ins)))
                                    end;
                                    false -> case (Op =:= 76) of
                                        true -> case ((C0 band (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins)))) =:= 0) of
                                            true -> C0;
                                            false -> (C0 bor xav_bitm(xav_i2(Ins)))
                                        end;
                                        false -> case (not ((Rmask band C0) =:= 0)) of
                                            true -> ((C0 band Notw) bor Wmask);
                                            false -> (C0 band Notw)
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

%% Multi-value publication word (state slot 13, `count | 8*bad`) after one non-call instruction: `(71 216 r)` and
%% `(150 216 imm)` set the count (from r's proven bound, else 4), `(71 224 r)` with r the caller's post-return rsp
%% publishes it (bad when a needed register is dead, xav-amir-mv-need-mask), a later dead write into a needed register
%% marks it bad, and `syscall` or `(150 224 0)` withdraws it.
% local
% -spec xav_amir_mv_pub_word(list(), integer(), integer(), integer(), boolean(), xai_fp_map(), xai_int_int_map(), integer(), integer()) -> integer().
xav_amir_mv_pub_word(Ins, Mv0, C1, Rsp, Framed, Fpm, Ubnds, Um, Wmask) ->
    Op = al_car(Ins),
    Mv0k = (Mv0 band 7),
    Mv0bad = (Mv0 band 8),
    PubP = ((Op =:= 71) andalso
        (xav_i1(Ins) =:= 224) andalso
        (xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm) =:= 8)),
    ChkK = case al_truthy(PubP) of
        true ->
            case (Mv0k >= 2) of
                true -> Mv0k;
                false -> 4
            end;
        false -> Mv0k
    end,
    Need = xav_amir_mv_need_mask(ChkK),
    BadNow = case ((Need > 0) andalso
        ((al_truthy(PubP) andalso (not ((C1 band Need) =:= 0))) orelse
            ((Mv0k > 1) andalso (not ((C1 band (Wmask band Need)) =:= 0))))) of
        true -> 8;
        false -> 0
    end,
    case ((Op =:= 71) andalso (xav_i1(Ins) =:= 216)) of
        true -> R = xav_i2(Ins),
        Ub = case (al_truthy(fixnump(R)) andalso
            (R >= 0) andalso
            (R < 16) andalso
            (not ((Um band xav_bitm(R)) =:= 0))) of
            true -> maps:get(R, Ubnds, nil);
            false -> 0
        end,
        (case (Ub =< 0) of
    true -> 4;
    false -> case (al_wrap((Ub - 1)) > 4) of
        true -> 4;
        false -> al_wrap((Ub - 1))
    end
end bor Mv0bad);
        false -> case ((Op =:= 150) andalso (xav_i1(Ins) =:= 216)) of
            true -> Iv = xav_i2(Ins),
            (case (not al_truthy(fixnump(Iv))) of
    true -> 4;
    false -> case (Iv =< 1) of
        true -> 0;
        false -> case (Iv > 4) of
            true -> 4;
            false -> Iv
        end
    end
end bor Mv0bad);
            false -> case al_truthy(PubP) of
                true -> (ChkK bor (Mv0bad bor BadNow));
                false -> case ((Op =:= 53) orelse ((Op =:= 150) andalso (xav_i1(Ins) =:= 224) andalso (xav_i2(Ins) =:= 0))) of
                    true -> 0;
                    false -> (Mv0k bor (Mv0bad bor BadNow))
                end
            end
        end
    end.

%% True when `ins` spills a call-clobbered dead register (mask `c0`) into an aligned frame slot at or below rbp-16,
%% the store xav-amir-update-vkind tags `'clob` in rslots (and xav-amir-clob-dead-err allows).
% -spec xav_amir_clob_spill_p(list(), integer(), integer(), boolean(), xai_fp_map()) -> boolean().
xav_amir_clob_spill_p(Ins, C0, Rsp, Framed, Fpm) ->
    case (al_car(Ins) =:= 3) of
        true ->
            case al_truthy(Framed) of
                true ->
                    case (not (C0 =:= 0)) of
                        true ->
                            case (not ((C0 band xav_bitm(xav_i3(Ins))) =:= 0)) of
                                true ->
                                    begin
                                        Be = xav_fp_base_ea(xav_i1(Ins), Rsp, Framed, Fpm),
                                        case is_number(Be) of
                                            true ->
                                                begin
                                                    Roff = al_wrap((al_wrap((Be + xav_i2(Ins))) + 8)),
                                                    (((Roff band 7) =:= 0) andalso (Roff =< -16))
                                                end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Advance the call-clobber fields of packed slot-13 word `cd` (bits 0..15 dead GPR mask, 16..19 multi-value publication
%% word, bit 20 sticky `'clob`-spill marker) across one non-call instruction while preserving R2-03 bits 21..55 untouched.
% -spec xav_amir_clob_dead_step(list(), any(), integer(), boolean(), xai_rslots_map(), xai_fp_map(), integer(), xai_int_int_map(), integer(), integer(), integer()) -> integer().
xav_amir_clob_dead_step(Ins, PrevIns, Rsp, Framed, Rslots, Fpm, Cd, Ubnds, Um, Rmask, Wmask) ->
    Op = al_car(Ins),
    case (((Cd band 2097151) =:= 0) andalso (not ((Op =:= 71) orelse (Op =:= 150)))) of
        true -> Cd;
        false ->
            C0 = xav_cd_dead(Cd),
            Spill = (not ((Cd band 1048576) =:= 0)),
            C1 = case ((C0 =:= 0) andalso (not (al_truthy(Spill) andalso (Op =:= 2)))) of
                true -> 0;
                false -> xav_amir_clob_dead_mask(Ins, PrevIns, C0, Spill, Rsp, Framed, Rslots, Fpm, Rmask, Wmask)
            end,
            Mv0 = xav_cd_mv(Cd),
            Mv1 = case ((Mv0 =:= 0) andalso (not ((Op =:= 71) orelse (Op =:= 150)))) of
                true -> 0;
                false -> xav_amir_mv_pub_word(Ins, Mv0, C1, Rsp, Framed, Fpm, Ubnds, Um, Wmask)
            end,
            Sp1 = case (al_truthy(Spill) orelse
                ((not (C0 =:= 0)) andalso al_truthy(xav_amir_clob_spill_p(Ins, C0, Rsp, Framed, Fpm)))) of
                true -> 1048576;
                false -> 0
            end,
            case ((C1 =:= C0) andalso (Mv1 =:= Mv0) andalso (Sp1 =:= (Cd band 1048576))) of
                true -> Cd;
                false -> xav_cd_pack(C1, Mv1, (Sp1 bor (Cd band 288230376149614592)))
            end
    end.

%% True when some 8-byte frame slot from `slot` (8-aligned) below the rbp-relative end `hi` is a `'clob` spill.
% local
% -spec xav_amir_clob_slots_p(xai_rslots_map(), integer(), integer()) -> boolean().
xav_amir_clob_slots_p(Rslots, Slot, Hi) ->
    case (Slot >= Hi) of
        true -> nil;
        false -> case (xav_rs_get(Rslots, Slot) =:= clob) of
            true -> true;
            false -> xav_amir_clob_slots_p(Rslots, al_wrap((Slot + 8)), Hi)
        end
    end.

%% True when some 8-byte frame slot overlapping the rbp-relative byte range `[roff, roff + w)` is a `'clob` spill.
% local
% -spec xav_amir_clob_range_p(xai_rslots_map(), integer(), integer()) -> boolean().
xav_amir_clob_range_p(Rslots, Roff, W) ->
    xav_amir_clob_slots_p(Rslots, (Roff band -8), al_wrap((Roff + W))).

%% While some frame slot may hold a `'clob` spill (state slot 13 bit 20), only an aligned qword `mov` or `movsd` store
%% may touch it: a reload (`2`, which marks its destination dead) or a full 8-byte overwrite (`3`, `142`, `96`). A partial,
%% vector load, wider SIMD, atomic, SIB, `pop` or `rep movs` access, or a load through a frame address of unknown offset,
%% could rebuild the dead value unmarked.
% -spec xav_amir_clob_slot_err(list(), integer(), integer(), integer(), integer(), integer(), boolean(), xai_fp_map(), xai_rslots_map()) -> string().
xav_amir_clob_slot_err(Ins, Mkind, Base, Disp, Width, Rsp, Framed, Fpm, Rslots) ->
    Op = al_car(Ins),
    case (not al_truthy(Framed)) of
        true -> "";
        false -> case ((Mkind =:= 6) orelse (Mkind =:= 7)) of
            true -> case (al_null(xav_fp_base_ea(Base, Rsp, Framed, Fpm)) andalso
                al_null(xav_fp_base_ea(
                    case (Mkind =:= 6) of
                        true -> xav_i3(Ins);
                        false -> xav_i2(Ins)
                    end,
                    Rsp,
                    Framed,
                    Fpm
                ))) of
                true -> "";
                false -> "SIB access through a frame address while a call-clobbered spill is live"
            end;
            false -> case ((Op =:= 54) orelse (Op =:= 55)) of
                true -> case (al_null(xav_fp_base_ea(6, Rsp, Framed, Fpm)) andalso
                    al_null(xav_fp_base_ea(7, Rsp, Framed, Fpm))) of
                    true -> "";
                    false -> "rep movs over the frame while a call-clobbered spill is live"
                end;
                false -> case ((Op =:= 243) orelse (Op =:= 244)) of
                    true -> case al_null(xav_fp_base_ea(7, Rsp, Framed, Fpm)) of
                        true -> "";
                        false -> "rep stos over the frame while a call-clobbered spill is live"
                    end;
                    false -> case (Op =:= 19) of
                        true -> case al_truthy(xav_amir_clob_range_p(Rslots, al_wrap((Rsp + 8)), 8)) of
                            true -> "pop of a call-clobbered spill slot";
                            false -> ""
                        end;
                        false -> case ((Mkind >= 1) andalso (Mkind =< 5)) of
                            true -> Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
                            case (Be =:= raw) of
                                true -> "frame access of unknown offset while a call-clobbered spill is live";
                                false -> case (not is_number(Be)) of
                                    true -> "";
                                    false -> Roff = al_wrap((al_wrap((Be + Disp)) + 8)),
                                    case (not al_truthy(xav_amir_clob_range_p(Rslots, Roff, Width))) of
                                        true -> "";
                                        false -> case (((Op =:= 2) orelse (Op =:= 3) orelse (Op =:= 142) orelse (Op =:= 96)) andalso
                                            (Width =:= 8) andalso
                                            ((Roff band 7) =:= 0)) of
                                            true -> "";
                                            false -> "partial, vector or atomic access to a call-clobbered spill slot"
                                        end
                                    end
                                end
                            end;
                            false -> ""
                        end
                    end
                end
            end
        end
    end.

%% Reject a dangerous use of a call-clobbered dead register (mask `c0`, state slot 13): a memory access through it, an escape
%% store (an aligned qword frame spill is allowed and tracked as `'clob`), an indirect branch, `rep movs` or `syscall`.
% -spec xav_amir_clob_dead_err(list(), integer(), integer(), integer(), boolean(), xai_fp_map(), integer()) -> string().
xav_amir_clob_dead_err(Ins, Mkind, Base, Rsp, Framed, Fpm, C0) ->
    case (C0 =:= 0) of
        true -> "";
        false ->
            Op = al_car(Ins),
            Esc = xav_amir_escape_src(Ins),
            FrameSpillP = case (Op =:= 3) of
                true ->
                    case al_truthy(Framed) of
                        true ->
                            begin
                                Be = xav_fp_base_ea(xav_i1(Ins), Rsp, Framed, Fpm),
                                case is_number(Be) of
                                    true ->
                                        begin
                                            Roff = al_wrap((al_wrap((Be + xav_i2(Ins))) + 8)),
                                            (((Roff band 7) =:= 0) andalso (Roff =< -16))
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case ((Mkind >= 1) andalso (Mkind =< 5) andalso (not ((C0 band xav_bitm(Base)) =:= 0))) of
                true -> ("memory access through call-clobbered register " ++ xav_reg_name(Base));
                false -> case ((Mkind =:= 6) andalso
                    ((not ((C0 band xav_bitm(xav_i2(Ins))) =:= 0)) orelse
                        (not ((C0 band xav_bitm(xav_i3(Ins))) =:= 0)))) of
                    true -> "SIB load through call-clobbered register";
                    false -> case ((Mkind =:= 7) andalso
                        ((not ((C0 band xav_bitm(xav_i1(Ins))) =:= 0)) orelse
                            (not ((C0 band xav_bitm(xav_i2(Ins))) =:= 0)))) of
                        true -> "SIB store through call-clobbered register";
                        false -> case ((Esc >= 0) andalso (not al_truthy(FrameSpillP)) andalso (not ((C0 band xav_bitm(Esc)) =:= 0))) of
                            true -> ("call-clobbered register " ++ xav_reg_name(Esc) ++ " escapes register file");
                            false -> case (((Op =:= 54) orelse (Op =:= 55)) andalso (not ((C0 band 194) =:= 0))) of
                                true -> "rep movs through call-clobbered rcx/rsi/rdi";
                                false -> case (((Op =:= 243) orelse (Op =:= 244)) andalso (not ((C0 band 131) =:= 0))) of
                                    true -> "rep stos through call-clobbered rax/rcx/rdi";
                                    false -> case ((Op =:= 53) andalso (not ((C0 band 1989) =:= 0))) of
                                        true -> "call-clobbered register passed to syscall";
                                        false -> ""
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Check a rt_tail_guard transfer at `idx` of `imap`: every register its guarded tail callee may read on entry (the
%% callee's live-on-entry mask when the same-block `lea-rip r11` names a user function, rax/rdi/rsi for the rt_b_apply
%% and rt_b_funcall dispatchers, otherwise rax/r10 plus the closure arity proven by a `(2 r clo 12) (10 r K)` check, all
%% six SysV arguments when unproven) must not be a call-clobbered dead register (r11 itself is checked as an argument).
% -spec xav_amir_tg_clob_err(xai_amir_st(), xai_inst_vec(), any(), string(), integer()) -> string().
xav_amir_tg_clob_err(St, Imap, RtTbls, FnName, Idx) ->
    C0 = xav_cd_dead(al_at(St, 13)),
    case (C0 =:= 0) of
        true -> "";
        false ->
            TgLbl = xav_amir_tg_target(Imap, al_wrap((Idx - 1)), 12),
            M = case ((TgLbl =:= "rt_b_apply") orelse (TgLbl =:= "rt_b_funcall")) of
                true -> 193;
                false -> case (is_list(TgLbl) andalso (not al_truthy(string_eq_at(TgLbl, 0, "rt_")))) of
                    true -> (1 bor xav_amir_user_callee_mask(TgLbl, RtTbls));
                    false -> (1025 bor xav_amir_clo_arity_mask(Imap, al_wrap((Idx - 1)), 11))
                end
            end,
            Bad = (C0 band (M band 63487)),
            case (Bad =:= 0) of
                true -> "";
                false ->
                    (FnName ++ "@" ++ al_str(Idx) ++ ": call-clobbered register " ++ xav_reg_name(xav_first_bit_loop(Bad, 0)) ++ " forwarded through rt_tail_guard to " ++ case is_list(TgLbl) of
    true -> TgLbl;
    false -> "<dynamic>"
end)
            end
    end.

%% Reject R2-03 address-derived or raw allocation pointers (`amask`, `aux.untag`, `cd.adr`) across interprocedural
%% transfers (`ret`, direct user calls/tail-jumps, indirect `call-r`/`jmp-r`, and closure/tail-guard dispatchers).
% -spec xav_amir_transfer_adr_err(list(), integer(), xai_amir_st(), xai_inst_vec(), boolean(), any(), string(), integer()) -> string().
xav_amir_transfer_adr_err(Ins, Op, St, Imap, Jtl, RtTbls, FnName, Idx) ->
    case (not ((Op =:= 21) orelse
        (Op =:= 9) orelse
        (Op =:= 59) orelse
        ((Op =:= 60) andalso (not al_truthy(Jtl))) orelse
        ((Op >= 5) andalso (Op =< 8)))) of
        true -> "";
        false ->
            AdrM = xav_amir_transfer_adr_mask(St),
            case ((AdrM band 4095) =:= 0) of
                true -> "";
                false -> case (Op =:= 21) of
                    true -> Mvk = (xav_cd_mv(al_at(St, 13)) band 7),
                    E0 = case al_truthy(xav_str_ends_with_p(FnName, "$f64")) of
                        true -> "";
                        false -> xav_amir_adr_mask_err(1, AdrM, "<return>", FnName, Idx)
                    end,
                    case ((not (E0 =:= "")) orelse (Mvk < 2)) of
                        true -> E0;
                        false -> xav_amir_adr_mask_err(xav_amir_mv_need_mask(Mvk), AdrM, "<mv-return>", FnName, Idx)
                    end;
                    false -> case ((Op =:= 59) orelse (Op =:= 60)) of
                        true -> case al_truthy(fixnump(xav_i1(Ins))) of
                            true ->
                                Treg = xav_i1(Ins),
                                Tb = xav_bitm(Treg),
                                ElblP = (not ((al_map_get_or(al_at(St, 10), 37, 0) band Tb) =:= 0)),
                                Am = (xav_amir_clo_arity_mask(Imap, al_wrap((Idx - 1)), Treg) band (Tb bxor -1)),
                                M = case al_truthy(ElblP) of
                                    true -> Am;
                                    false -> (Am bor Tb)
                                end,
                                xav_amir_adr_mask_err(M, AdrM, nil, FnName, Idx);
                            false -> ""
                        end;
                        false -> Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> xav_i2(Ins);
                            false -> xav_i1(Ins)
                        end,
                        case (not is_list(Tgt)) of
                            true -> "";
                            false -> case (not al_truthy(string_eq_at(Tgt, 0, "rt_"))) of
                                true -> xav_amir_adr_mask_err(xav_amir_user_callee_mask(Tgt, RtTbls), AdrM, Tgt, FnName, Idx);
                                false -> case (Tgt =:= "rt_call_clo") of
                                    true -> xav_amir_adr_mask_err(
                                        case al_truthy(xav_amir_staged_cnt_pos_p(St, 6)) of
                                            true -> 192;
                                            false -> 196
                                        end,
                                        AdrM,
                                        Tgt,
                                        FnName,
                                        Idx
                                    );
                                    false -> case (Tgt =:= "rt_call_clo_vec") of
                                        true -> xav_amir_adr_mask_err(1220, AdrM, Tgt, FnName, Idx);
                                        false -> case (Tgt =:= "rt_alloc_clo") of
                                            true -> xav_amir_adr_mask_err(198, AdrM, Tgt, FnName, Idx);
                                            false -> case (Tgt =:= "rt_tail_guard_chk") of
                                                true -> xav_amir_adr_mask_err(2049, AdrM, Tgt, FnName, Idx);
                                                false -> case (Tgt =:= "rt_tail_guard") of
                                                    true -> TgLbl = xav_amir_tg_target(Imap, al_wrap((Idx - 1)), 12),
                                                    M_1 = case ((TgLbl =:= "rt_b_apply") orelse (TgLbl =:= "rt_b_funcall")) of
                                                        true -> 193;
                                                        false -> case (is_list(TgLbl) andalso (not al_truthy(string_eq_at(TgLbl, 0, "rt_")))) of
                                                            true -> (1 bor xav_amir_user_callee_mask(TgLbl, RtTbls));
                                                            false -> (1025 bor xav_amir_clo_arity_mask(Imap, al_wrap((Idx - 1)), 11))
                                                        end
                                                    end,
                                                    xav_amir_adr_mask_err(
                                                        (2049 bor (M_1 band 63487)),
                                                        AdrM,
                                                        case is_list(TgLbl) of
                                                            true -> TgLbl;
                                                            false -> Tgt
                                                        end,
                                                        FnName,
                                                        Idx
                                                    );
                                                    false -> ""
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

%% True when bit `r` of the 16-bit mask at bit offset `sh` of the packed CFI word `w` is set.
% -spec xav_cfi_has_p(integer(), integer(), integer()) -> boolean().
xav_cfi_has_p(W, Sh, R) ->
    ((R >= 0) andalso (R < 16) andalso (not (((W bsr (Sh band 63)) band xav_bit(R)) =:= 0))).

%% `cfa` word `a` with GPR `d` re-marked: forged `f`, static-derived `s`, exact user entry address `e`.
% -spec xav_cfa_put(integer(), integer(), boolean(), boolean(), boolean()) -> integer().
xav_cfa_put(A, D, F, S, E) ->
    Bt = xav_bit(D),
    Clr = (A band ((Bt bor (al_wrap((Bt bsl 16)) bor al_wrap((Bt bsl 32)))) bxor -1)),
    (Clr bor (case al_truthy(F) of
    true -> Bt;
    false -> 0
end bor (case al_truthy(S) of
    true -> al_wrap((Bt bsl 16));
    false -> 0
end bor case al_truthy(E) of
    true -> al_wrap((Bt bsl 32));
    false -> 0
end))).

%% `cfb` word `b` with GPR `d` re-marked: guarded closure `g`, closure code word `w`, current fuel `fl`, current fuel
%% minus a positive immediate `fd` (rax..r11 only).
% -spec xav_cfb_put(integer(), integer(), boolean(), boolean(), boolean(), boolean()) -> integer().
xav_cfb_put(B, D, G, W, Fl, Fd) ->
    Bt = xav_bit(D),
    Bd = case (D < 12) of
        true -> al_wrap((Bt bsl 48));
        false -> 0
    end,
    Clr = (B band ((Bt bor (al_wrap((Bt bsl 16)) bor (al_wrap((Bt bsl 32)) bor Bd))) bxor -1)),
    (Clr bor (case al_truthy(G) of
    true -> Bt;
    false -> 0
end bor (case al_truthy(W) of
    true -> al_wrap((Bt bsl 16));
    false -> 0
end bor (case al_truthy(Fl) of
    true -> al_wrap((Bt bsl 32));
    false -> 0
end bor case (al_truthy(Fd) andalso (D < 12)) of
    true -> Bd;
    false -> 0
end)))).

%% F/S bits (1 forged, 2 static-derived) of the memory word at key `k` of map `m`: 3 for the fail-closed 'all.
% -spec xav_cfm_get(any(), integer()) -> integer().
xav_cfm_get(M, K) ->
    case (M =:= nil orelse M =:= []) of
        true -> 0;
        false -> case (M =:= all) of
            true -> 3;
            false -> al_map_get_or(M, K, 0)
        end
    end.

%% Memory map `m` with the word at key `k` set to F/S bits `v`, removed when 0; 'all stays 'all.
% -spec xav_cfm_put(any(), integer(), integer()) -> any().
xav_cfm_put(M, K, V) ->
    case (M =:= all) of
        true -> M;
        false -> case (V =:= 0) of
            true -> case (M =:= nil orelse M =:= []) of
                true -> M;
                false -> case (not maps:is_key(K, M)) of
                    true -> M;
                    false -> case (al_len(M) =:= 1) of
                        true -> nil;
                        false -> maps:remove(K, M)
                    end
                end
            end;
            false -> case (M =:= nil orelse M =:= []) of
                true -> al_put(#{}, K, V);
                false -> case (al_map_get_or(M, K, 0) =:= V) of
                    true -> M;
                    false -> al_put(M, K, V)
                end
            end
        end
    end.

%% Memory map `m` with every aligned word from key `k` (8-aligned) below `end` marked forged.
% local
% -spec xav_cfm_taint_loop(any(), integer(), integer()) -> any().
xav_cfm_taint_loop(M, K, End) ->
    case (K >= End) of
        true -> M;
        false -> xav_cfm_taint_loop(xav_cfm_put(M, K, ((xav_cfm_get(M, K) band 3) bor 1)), al_wrap((K + 8)), End)
    end.

%% Join of two memory maps at a CFG merge: the union of their words, each with the union of its F/S bits; `a`
%% itself when it already covers `b`.
xav_cfm_merge(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case ((A =:= all) orelse (B =:= all)) of
            true -> all;
            false -> case (B =:= nil orelse B =:= []) of
                true -> xav_cfm_drop_g(A, maps:keys(A), A);
                false -> case (A =:= nil orelse A =:= []) of
                    true -> xav_cfm_drop_g(B, maps:keys(B), B);
                    false -> Res = xav_cfm_merge_loop(maps:keys(A), A, B, xav_cfm_merge_loop(maps:keys(B), B, A, A)),
                    case (al_len(Res) =:= 0) of
                        true -> nil;
                        false -> Res
                    end
                end
            end
        end
    end.

%% Fold the words of keys `ks` of map `b` into `acc` (xav-cfm-merge against the other side `o`): F/S bits unite and
%% the guarded-closure bit 4 survives only where both sides carry it.
% local
% -spec xav_cfm_merge_loop(list(), any(), any(), any()) -> any().
xav_cfm_merge_loop(Ks, B, O, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Old = al_map_get_or(Acc, K, 0),
            Vb = maps:get(K, B, nil),
            V = (((Old bor Vb) band 3) bor ((Vb band al_map_get_or(O, K, 0)) band 4)),
            xav_cfm_merge_loop(
                al_cdr(Ks),
                B,
                O,
                case (V =:= Old) of
                    true -> Acc;
                    false -> case (V =:= 0) of
                        true -> maps:remove(K, Acc);
                        false -> al_put(Acc, K, V)
                    end
                end
            )
    end.

%% Map `m` without the guarded-closure bit 4 on keys `ks` (a merge with a side that marks nothing), `m0` itself when
%% none carried it.
% local
% -spec xav_cfm_drop_g(any(), list(), any()) -> any().
xav_cfm_drop_g(M0, Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true ->
            case (al_len(M) =:= 0) of
                true -> nil;
                false -> M
            end;
        false ->
            V = maps:get(al_car(Ks), M, nil),
            xav_cfm_drop_g(
                M0,
                al_cdr(Ks),
                case ((V band 4) =:= 0) of
                    true -> M;
                    false -> case (V =:= 4) of
                        true -> maps:remove(al_car(Ks), M);
                        false -> al_put(M, al_car(Ks), (V band 3))
                    end
                end
            )
    end.

%% True when the memory maps `a` and `b` mark the same words with the same bits.
% -spec xav_cfm_eq_p(any(), any()) -> boolean().
xav_cfm_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((A =:= nil orelse A =:= []) orelse
            (B =:= nil orelse B =:= []) orelse
            (A =:= all) orelse
            (B =:= all)) of
            true -> nil;
            false -> case (not (al_len(A) =:= al_len(B))) of
                true -> nil;
                false -> xav_cfm_eq_loop(maps:keys(A), A, B)
            end
        end
    end.

%% True when every key of `ks` maps to the same bits in `a` and `b`.
% local
% -spec xav_cfm_eq_loop(list(), any(), any()) -> boolean().
xav_cfm_eq_loop(Ks, A, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (not (maps:get(al_car(Ks), A, nil) =:= al_map_get_or(B, al_car(Ks), -1))) of
            true -> nil;
            false -> xav_cfm_eq_loop(al_cdr(Ks), A, B)
        end
    end.

%% State `st` with CFI words `a`, `b`, memory map `m` and environment word `e` (slots 14..17), `st` itself when they
%% are unchanged.
% -spec xav_amir_st_cfie(xai_amir_st(), integer(), integer(), any(), integer()) -> xai_amir_st().
xav_amir_st_cfie(St, A, B, M, E) ->
    case ((al_at(St, 14) =:= A) andalso
        (al_at(St, 15) =:= B) andalso
        (al_at(St, 16) =:= M) andalso
        (al_at(St, 17) =:= E)) of
        true -> St;
        false ->
            al_vec([
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                al_at(St, 4),
                al_at(St, 5),
                al_at(St, 6),
                al_at(St, 7),
                al_at(St, 8),
                al_at(St, 9),
                al_at(St, 10),
                al_at(St, 11),
                al_at(St, 12),
                al_at(St, 13),
                A,
                B,
                M,
                E
            ])
    end.

%% State `st` with CFI words `a`, `b` and memory map `m` (slots 14..16) and its environment word kept, minus every WR
%% code word `b` no longer marks W (WR is a subset of W).
% -spec xav_amir_st_cfi(xai_amir_st(), integer(), integer(), any()) -> xai_amir_st().
xav_amir_st_cfi(St, A, B, M) ->
    xav_amir_st_cfie(St, A, B, M, (al_at(St, 17) band (4294967296 bor (65535 bor (B band 4294901760))))).

%% True when environment word `e` (slot 17) carries EN: r10 is still the very closure the function was entered with.
% -spec xav_cfe_en_p(integer()) -> boolean().
xav_cfe_en_p(E) ->
    (not ((E band 4294967296) =:= 0)).

%% State `dst` carrying the CFI slots of `src`.
% -spec xav_amir_st_cfi_of(xai_amir_st(), xai_amir_st()) -> xai_amir_st().
xav_amir_st_cfi_of(Dst, Src) ->
    xav_amir_st_cfie(Dst, al_at(Src, 14), al_at(Src, 15), al_at(Src, 16), al_at(Src, 17)).

%% CFI slots joined at a CFG merge of `old` and `new`: (values cfa cfb cfm cfe), F and S by union, the rest by
%% intersection.
% -spec xav_amir_cfi_join(xai_amir_st(), xai_amir_st()) -> any().
xav_amir_cfi_join(Old, New) ->
    A1 = al_at(Old, 14),
    A2 = al_at(New, 14),
    {values, (((A1 bor A2) band 4294967295) bor ((A1 band A2) band al_wrap((65535 bsl 32)))), (al_at(Old, 15) band al_at(New, 15)), xav_cfm_merge(al_at(Old, 16), al_at(New, 16)), (al_at(Old, 17) band al_at(New, 17))}.

%% True when GPR `r` of state `st` may hold a real closure if its low 3 bits are the tag 4: not forged, a value kind
%% (tagged or any), no fresh allocation and no frame, thread-context, local code label or label address provenance.
% -spec xav_amir_cfi_elig_p(xai_amir_st(), integer()) -> boolean().
xav_amir_cfi_elig_p(St, R) ->
    Fpm = al_at(St, 10),
    K = xav_vk_get(al_at(St, 5), R),
    ((R >= 0) andalso
        (R < 16) andalso
        (not (R =:= 4)) andalso
        (not (R =:= 5)) andalso
        (not (R =:= 12)) andalso
        (not (R =:= 13)) andalso
        (not al_truthy(xav_cfi_has_p(al_at(St, 14), 0, R))) andalso
        ((K =:= 1) orelse (K =:= 3)) andalso
        ((al_at(St, 3) band xav_bit(R)) =:= 0) andalso
        ((al_len(Fpm) =:= 0) orelse
            ((not maps:is_key(R, Fpm)) andalso
                (not maps:is_key(al_wrap((R + 16)), Fpm)) andalso
                (((al_map_get_or(Fpm, 36, 0) bor al_map_get_or(Fpm, 37, 0)) band xav_bit(R)) =:= 0)))).

%% Memory-map key of the word at `[base+disp]` in state `st`: its entry-rsp-relative frame address, 2^40 plus its
%% thread-context offset through the exact TC base, or nil (heap or other untracked memory, or an unknown offset).
% -spec xav_amir_cfi_mem_key(xai_amir_st(), integer(), any()) -> any().
xav_amir_cfi_mem_key(St, Base, Disp) ->
    Fpm = al_at(St, 10),
    Be = xav_fp_base_ea(Base, al_at(St, 0), xav_flag_pm(al_at(St, 2), 1), Fpm),
    P = xav_fpm_tc_prov(Fpm, Base),
    case (not (is_number(Disp) andalso (Disp >= -1000000000) andalso (Disp =< 1000000000))) of
        true -> nil;
        false -> case is_number(Be) of
            true -> al_wrap((Be + Disp));
            false -> case ((is_list(P) andalso P =/= []) andalso (al_car(P) =:= tcb) andalso is_number(al_cdr(P))) of
                true -> al_wrap((1099511627776 + al_wrap((al_cdr(P) + Disp))));
                false -> nil
            end
        end
    end.

%% F/S bits of the qword a load of `[base+disp]` reads in state `st`: an aligned frame word or a thread-context value
%% word its memory-map bits (every raw TC word, the fuel included, is forged), a frame or TC address of unknown offset
%% forged, a word read through a static-data-derived base forged (string bytes and constant pools are no values), and
%% any other heap word clean (the memory-trust boundary: words stored to the heap are not tracked).
% -spec xav_amir_cfi_load_bits(xai_amir_st(), integer(), any()) -> integer().
xav_amir_cfi_load_bits(St, Base, Disp) ->
    Fpm = al_at(St, 10),
    Be = xav_fp_base_ea(Base, al_at(St, 0), xav_flag_pm(al_at(St, 2), 1), Fpm),
    P = xav_fpm_tc_prov(Fpm, Base),
    case (not (is_number(Disp) andalso (Disp >= -1000000000) andalso (Disp =< 1000000000))) of
        true -> 1;
        false -> case is_number(Be) of
            true -> Ea = al_wrap((Be + Disp)),
            case ((Ea band 7) =:= 0) of
                true -> xav_cfm_get(al_at(St, 16), Ea);
                false -> 1
            end;
            false -> case (not (Be =:= nil orelse Be =:= [])) of
                true -> 1;
                false -> case (not (P =:= nil orelse P =:= [])) of
                    true -> case ((is_list(P) andalso P =/= []) andalso
                        (al_car(P) =:= tcb) andalso
                        is_number(al_cdr(P)) andalso
                        al_truthy(xav_tc_value_off_p(al_wrap((al_cdr(P) + Disp))))) of
                        true -> xav_cfm_get(al_at(St, 16), al_wrap((1099511627776 + al_wrap((al_cdr(P) + Disp)))));
                        false -> 1
                    end;
                    false -> case al_truthy(xav_cfi_has_p(al_at(St, 14), 16, Base)) of
                        true -> 1;
                        false -> 0
                    end
                end
            end
        end
    end.

%% True when a qword SIB load `[base + idx*k]` in state `st` may read a forged word: a frame or thread-context base or
%% index (those words are tracked only at exact offsets), or a static-data or constant-derived base (string bytes,
%% constant pools, absolute addresses); the index is an offset, so a constant index into a value stays clean.
% local
% -spec xav_amir_cfi_sib_forged_p(xai_amir_st(), integer(), integer()) -> boolean().
xav_amir_cfi_sib_forged_p(St, Base, Idx) ->
    Fpm = al_at(St, 10),
    Rsp = al_at(St, 0),
    Framed = xav_flag_pm(al_at(St, 2), 1),
    case (not al_null(xav_fp_base_ea(Base, Rsp, Framed, Fpm))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(xav_fp_base_ea(Idx, Rsp, Framed, Fpm))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_null(xav_fpm_tc_prov(Fpm, Base))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (not al_null(xav_fpm_tc_prov(Fpm, Idx))) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xav_cfi_has_p(al_at(St, 14), 16, Base)
                            end
                    end
            end
    end.

%% F/S bits a qword store records for source GPR `r` in `cfa` word `a`.
% local
% -spec xav_cfi_src_bits(integer(), integer()) -> integer().
xav_cfi_src_bits(A, R) ->
    (case al_truthy(xav_cfi_has_p(A, 0, R)) of
    true -> 1;
    false -> 0
end bor case al_truthy(xav_cfi_has_p(A, 16, R)) of
    true -> 2;
    false -> 0
end).

%% F/S bits a qword store records for an immediate: forged (1) when its low 3 bits are the closure tag 4, and
%% static-derived (2) when it may be an absolute mapped address (>= 64 KiB, xav-cfi-abs-imm-p).
% local
% -spec xav_cfi_imm_bits(any()) -> integer().
xav_cfi_imm_bits(Imm) ->
    (case (is_number(Imm) andalso (not is_float(Imm)) andalso (al_mod(Imm, 8) =:= 4)) of
    true -> 1;
    false -> 0
end bor case al_truthy(xav_cfi_abs_imm_p(Imm)) of
    true -> 2;
    false -> 0
end).

%% True when immediate `imm` may be an absolute address of mapped memory: at least 64 KiB (Linux never maps the pages
%% below mmap_min_addr, so nil, small fixnums and other small constants that merge with pointers stay clean).
% local
% -spec xav_cfi_abs_imm_p(any()) -> boolean().
xav_cfi_abs_imm_p(Imm) ->
    (is_number(Imm) andalso (not is_float(Imm)) andalso (Imm >= 65536)).

%% Memory map `m` after a store of `w` bytes at key `k` (nil: untracked memory) whose qword F/S bits are `v` (-1 for
%% a partial, XMM or atomic store): an aligned qword records `v`, anything else marks every touched word forged.
% local
% -spec xav_cfm_store(any(), any(), integer(), integer()) -> any().
xav_cfm_store(M, K, W, V) ->
    case (K =:= nil orelse K =:= []) of
        true -> M;
        false -> case ((W =:= 8) andalso (V >= 0) andalso ((K band 7) =:= 0)) of
            true -> xav_cfm_put(M, K, V);
            false -> xav_cfm_taint_loop(M, (K band -8), al_wrap((K + W)))
        end
    end.

%% Memory map after `ins` in state `st` (`a` its pre-state `cfa` word): every store into a tracked frame or
%% thread-context word (push, mov, immediate, partial, XMM, atomic, direct gs:) updates it (xav-cfm-store).
% -spec xav_amir_cfi_store_map(list(), xai_amir_st(), integer()) -> any().
xav_amir_cfi_store_map(Ins, St, A) ->
    Op = al_car(Ins),
    M = al_at(St, 16),
    case Op of
        18 -> xav_cfm_store(M, al_wrap((al_at(St, 0) - 8)), 8, xav_cfi_src_bits(A, xav_i1(Ins)));
        20 -> xav_cfm_store(M, al_wrap((al_at(St, 0) - 8)), 8, xav_cfi_imm_bits(xav_i1(Ins)));
        3 -> K = xav_amir_cfi_mem_key(St, xav_i1(Ins), xav_i2(Ins)),
        R = xav_i3(Ins),
        Sb = xav_cfi_src_bits(A, R),
        Gbit = case (is_number(K) andalso
            (K < 0) andalso
            (al_wrap((K + 8)) =< -16) andalso
            al_truthy(xav_flag_pm(al_at(St, 2), 1)) andalso
            ((Sb band 1) =:= 0) andalso
            al_truthy(xav_cfi_has_p(al_at(St, 15), 0, R))) of
            true -> 4;
            false -> 0
        end,
        xav_cfm_store(M, K, 8, (Sb bor Gbit));
        142 -> xav_cfm_store(
            M,
            xav_amir_cfi_mem_key(St, xav_i1(Ins), xav_i2(Ins)),
            8,
            xav_cfi_imm_bits(xav_i3(Ins))
        );
        73 -> xav_cfm_store(
            M,
            xav_amir_cfi_mem_key(St, xav_i1(Ins), xav_i2(Ins)),
            8,
            xav_cfi_src_bits(A, xav_i3(Ins))
        );
        AlCase_1 when AlCase_1 =:= 71; AlCase_1 =:= 150 -> Off = xav_i1(Ins),
        case (not (is_number(Off) andalso (Off >= -1000000000) andalso (Off =< 1000000000))) of
            true -> M;
            false ->
                xav_cfm_store(
                    M,
                    al_wrap((1099511627776 + Off)),
                    8,
                    case (Op =:= 71) of
                        true -> xav_cfi_src_bits(A, xav_i2(Ins));
                        false -> xav_cfi_imm_bits(xav_i2(Ins))
                    end
                )
        end;
        AlCase_2 when AlCase_2 =:= 39; AlCase_2 =:= 136; AlCase_2 =:= 144; AlCase_2 =:= 72; AlCase_2 =:= 74; AlCase_2 =:= 96; AlCase_2 =:= 98; AlCase_2 =:= 107; AlCase_2 =:= 115; AlCase_2 =:= 122; AlCase_2 =:= 128; AlCase_2 =:= 151 -> W = case Op of
            39 -> 1;
            144 -> 2;
            AlCase_3 when AlCase_3 =:= 136; AlCase_3 =:= 115 -> 4;
            AlCase_4 when AlCase_4 =:= 72; AlCase_4 =:= 74; AlCase_4 =:= 96 -> 8;
            AlCase_5 when AlCase_5 =:= 98; AlCase_5 =:= 151 -> 16;
            _ -> 32
        end,
        xav_cfm_store(M, xav_amir_cfi_mem_key(St, xav_i1(Ins), xav_i2(Ins)), W, -1);
        _ -> M
    end.

%% True when lea-rip label `lbl` is the exact entry of a user function (`xfn_*` / `xfn:*`, bare or behind an object
%% prefix), never a local block label of the current function (xav-amir-code-ref-p) or a runtime routine.
% local
% -spec xav_amir_cfi_entry_lbl_p(any(), xai_str_int_map()) -> boolean().
xav_amir_cfi_entry_lbl_p(Lbl, L2b) ->
    case is_list(Lbl) of
        true ->
            case (al_truthy(xav_amir_user_ns_p(Lbl, "xfn_")) orelse al_truthy(xav_amir_user_ns_p(Lbl, "xfn:"))) of
                true ->
                    (not al_truthy(xav_amir_code_ref_p(Lbl, L2b)));
                false -> nil
            end;
        false -> nil
    end.

%% `(values cfa cfb)` for GPR destination `d` of a load (or the old memory word of xadd / xchg / cmpxchg) of
%% `[base+disp]` in state `st` over defaults `a0`/`b0`: the code word `[c+4]` of a guarded closure `c` (W, forged: a
%% code address is no value), otherwise the word's F/S bits (xav-amir-cfi-load-bits) unless `fx` proves a fixnum, and a
%% guarded closure (G) from a frame word a closure guard marked (memory-map bit 4) that reloads as a value (`dvk`, the
%% destination's value kind after the step: a slot left unscanned across a GC call reloads raw).
% local
% -spec xav_amir_cfi_load_dst(xai_amir_st(), integer(), integer(), integer(), integer(), any(), boolean(), integer(), integer()) -> any().
xav_amir_cfi_load_dst(St, A0, B0, D, Base, Disp, Fx, Ext, Dvk) ->
    Cw = case (Disp =:= 4) of
        true ->
            case (Ext < 0) of true -> xav_cfi_has_p(al_at(St, 15), 0, Base); false -> nil end;
        false -> nil
    end,
    Bits = (case (Ext < 0) of
    true -> 0;
    false -> Ext
end bor xav_amir_cfi_load_bits(St, Base, Disp)),
    G = ((Ext < 0) andalso
        (not al_truthy(Cw)) andalso
        ((Bits band 5) =:= 4) andalso
        ((Dvk =:= 1) orelse (Dvk =:= 3))),
    {values, xav_cfa_put(
    A0,
    D,
    case Cw of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((not al_truthy(Fx)) andalso (not ((Bits band 1) =:= 0)))
    end,
    (not ((Bits band 2) =:= 0)),
    nil
), xav_cfb_put(B0, D, G, Cw, nil, nil)}.

%% `(values cfa cfb)` after non-call `ins` (state `st` before it; `fxp` and `nvk` the fixnum mask and value kinds after
%% the step, `rmask`/`wmask` its GPR read and write masks): every written GPR loses its G/W/E/FL/FD marks and becomes
%% forged unless `fxp` proves it a fixnum, and static-derived when it read a static-derived GPR; copies, cmov, loads,
%% constants (static-derived when they may be an absolute address, xav-cfi-abs-imm-p), lea-sib (static-derived through
%% its base only), rip-relative value loads, static-object and allocation tags and the fuel tick refine that.
% -spec xav_amir_cfi_regs(list(), any(), xai_amir_st(), integer(), integer(), integer(), integer(), xai_str_int_map(), xai_str_set()) -> any().
xav_amir_cfi_regs(Ins, PrevIns, St, Fxp, Nvk, Rmask, Wmask, L2b, CodeLbls) ->
    Op = al_car(Ins),
    A = al_at(St, 14),
    B = al_at(St, 15),
    Wm3 = (Wmask bor (al_wrap((Wmask bsl 16)) bor al_wrap((Wmask bsl 32)))),
    Sdef = case (((A bsr 16) band Rmask) =:= 0) of
        true -> 0;
        false -> Wmask
    end,
    A0 = ((A band (Wm3 bxor -1)) bor ((Wmask band (Fxp bxor -1)) bor al_wrap((Sdef bsl 16)))),
    B0 = (B band ((Wm3 bor al_wrap(((Wmask band 4095) bsl 48))) bxor -1)),
    D = case ((Op =:= 76) orelse (Op =:= 140)) of
        true -> xav_i2(Ins);
        false -> xav_i1(Ins)
    end,
    Dfx = case al_truthy(fixnump(D)) of
        true ->
            ((D >= 0) andalso (D < 16) andalso (not ((Fxp band al_wrap((1 bsl (D band 63)))) =:= 0)));
        false -> nil
    end,
    case Op of
        1 -> S = xav_i2(Ins),
        {values, xav_cfa_put(A0, D, xav_cfi_has_p(A, 0, S), xav_cfi_has_p(A, 16, S), xav_cfi_has_p(A, 32, S)), xav_cfb_put(
    B0,
    D,
    xav_cfi_has_p(B, 0, S),
    xav_cfi_has_p(B, 16, S),
    xav_cfi_has_p(B, 32, S),
    xav_cfi_has_p(B, 48, S)
)};
        76 -> S_1 = xav_i3(Ins),
        {values, xav_cfa_put(
    A0,
    D,
    case xav_cfi_has_p(A, 0, D) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_cfi_has_p(A, 0, S_1)
    end,
    case xav_cfi_has_p(A, 16, D) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            xav_cfi_has_p(A, 16, S_1)
    end,
    case al_truthy(xav_cfi_has_p(A, 32, D)) of true -> xav_cfi_has_p(A, 32, S_1); false -> nil end
), xav_cfb_put(
    B0,
    D,
    case al_truthy(xav_cfi_has_p(B, 0, D)) of true -> xav_cfi_has_p(B, 0, S_1); false -> nil end,
    case al_truthy(xav_cfi_has_p(B, 16, D)) of true -> xav_cfi_has_p(B, 16, S_1); false -> nil end,
    case al_truthy(xav_cfi_has_p(B, 32, D)) of true -> xav_cfi_has_p(B, 32, S_1); false -> nil end,
    case al_truthy(xav_cfi_has_p(B, 48, D)) of true -> xav_cfi_has_p(B, 48, S_1); false -> nil end
)};
        2 -> xav_amir_cfi_load_dst(St, A0, B0, D, xav_i2(Ins), xav_i3(Ins), Dfx, -1, xav_vk_get(Nvk, D));
        AlCase_1 when AlCase_1 =:= 44; AlCase_1 =:= 187 -> {values, xav_cfa_put(
    A0,
    D,
    case (not al_truthy(Dfx)) of
        true ->
            xav_amir_cfi_sib_forged_p(St, xav_i2(Ins), xav_i3(Ins));
        false -> nil
    end,
    nil,
    nil
), B0};
        AlCase_2 when AlCase_2 =:= 72; AlCase_2 =:= 73 -> xav_amir_cfi_load_dst(St, A0, B0, xav_i3(Ins), xav_i1(Ins), xav_i2(Ins), nil, 0, 0);
        74 -> xav_amir_cfi_load_dst(St, A0, B0, 0, xav_i1(Ins), xav_i2(Ins), nil, xav_cfi_src_bits(A, 0), 0);
        19 -> Bits = xav_cfm_get(al_at(St, 16), al_at(St, 0)),
        {values, xav_cfa_put(
    A0,
    D,
    ((not al_truthy(Dfx)) andalso (not ((Bits band 1) =:= 0))),
    (not ((Bits band 2) =:= 0)),
    nil
), B0};
        70 -> Off = xav_i2(Ins),
        Bits_1 = case (is_number(Off) andalso al_truthy(xav_tc_value_off_p(Off))) of
            true -> xav_cfm_get(al_at(St, 16), al_wrap((1099511627776 + Off)));
            false -> 1
        end,
        {values, xav_cfa_put(A0, D, (not ((Bits_1 band 1) =:= 0)), (not ((Bits_1 band 2) =:= 0)), nil), xav_cfb_put(B0, D, nil, nil, (Off =:= 328), nil)};
        4 -> {values, xav_cfa_put(
    A0,
    D,
    (not ((xav_cfi_imm_bits(xav_i2(Ins)) band 1) =:= 0)),
    xav_cfi_abs_imm_p(xav_i2(Ins)),
    nil
), B0};
        148 -> {values, xav_cfa_put(A0, D, (not al_truthy(Dfx)), xav_cfi_has_p(A, 16, xav_i2(Ins)), nil), B0};
        16 -> {values, xav_cfa_put(A0, D, (not al_truthy(xav_amir_rrip_val_lbl_p(xav_i2(Ins), CodeLbls))), nil, nil), B0};
        15 -> {values, xav_cfa_put(
    A0,
    D,
    true,
    xav_amir_static_obj_lbl_p(xav_i2(Ins), CodeLbls),
    xav_amir_cfi_entry_lbl_p(xav_i2(Ins), L2b)
), B0};
        AlCase_3 when AlCase_3 =:= 11; AlCase_3 =:= 14 -> {values, xav_amir_cfi_tag_a(Ins, PrevIns, St, A, A0, Dfx, CodeLbls), xav_amir_cfi_tick_b(Ins, B, B0)};
        12 -> {values, A0, xav_amir_cfi_tick_b(Ins, B, B0)};
        AlCase_4 when AlCase_4 =:= 24; AlCase_4 =:= 27; AlCase_4 =:= 163 -> {values, case (D =:= xav_i2(Ins)) of
    true -> xav_cfa_put(A0, D, nil, nil, nil);
    false -> A0
end, B0};
        71 -> case (xav_i1(Ins) =:= 328) of
            true -> {values, A0, ((B band 4294967295) bor al_wrap((xav_bit(xav_i2(Ins)) bsl 32)))};
            false -> {values, A0, B0}
        end;
        _ -> {values, A0, B0}
    end.

%% `cfa` word after `add d, imm` (11) or `lea d, [base+disp]` (14) over default `a0`: the static-object tag right
%% after its lea-rip (xav-amir-static-tag-p) is a static value (clean, static-derived), an allocation tag of a fresh
%% nursery object is a clean value unless it is the closure tag 4 (AIR never builds a closure inline), and
%% `lea d, [s+0]` copies s's F/S/E bits.
% local
% -spec xav_amir_cfi_tag_a(list(), any(), xai_amir_st(), integer(), integer(), boolean(), xai_str_set()) -> integer().
xav_amir_cfi_tag_a(Ins, PrevIns, St, A, A0, Dfx, CodeLbls) ->
    Op = al_car(Ins),
    D = xav_i1(Ins),
    Base = case (Op =:= 11) of
        true -> D;
        false -> xav_i2(Ins)
    end,
    K = case (Op =:= 11) of
        true -> xav_i2(Ins);
        false -> xav_i3(Ins)
    end,
    case (not is_number(K)) of
        true -> A0;
        false -> case al_truthy(xav_amir_static_tag_p(PrevIns, Base, K, CodeLbls)) of
            true -> xav_cfa_put(A0, D, nil, true, nil);
            false -> case ((not ((al_at(St, 3) band xav_bit(Base)) =:= 0)) andalso (K >= 1) andalso (K =< 6)) of
                true -> xav_cfa_put(A0, D, (K =:= 4), nil, nil);
                false -> case ((Op =:= 14) andalso (K =:= 0)) of
                    true -> xav_cfa_put(
                        A0,
                        D,
                        case (not al_truthy(Dfx)) of true -> xav_cfi_has_p(A, 0, Base); false -> nil end,
                        xav_cfi_has_p(A, 16, Base),
                        xav_cfi_has_p(A, 32, Base)
                    );
                    false -> A0
                end
            end
        end
    end.

%% `cfb` word after `sub d, imm` (12) over default `b0`: the sandbox fuel tick makes `d` a decremented fuel copy (FD)
%% when it held the current fuel (FL, never an earlier decrement: one tick, one subtraction) and `imm` is a positive
%% i32.
% local
% -spec xav_amir_cfi_tick_b(list(), integer(), integer()) -> integer().
xav_amir_cfi_tick_b(Ins, B, B0) ->
    D = xav_i1(Ins),
    K = xav_i2(Ins),
    case ((al_car(Ins) =:= 12) andalso
        is_number(K) andalso
        (not is_float(K)) andalso
        (K >= 1) andalso
        (K =< 2147483647) andalso
        al_truthy(xav_cfi_has_p(B, 32, D))) of
        true -> xav_cfb_put(B0, D, nil, nil, nil, true);
        false -> B0
    end.

%% `(values cfa cfb)` after call `ins` (9 / 59) from state `st`: the caller-saved GPRs (rax, rcx, rdx, rsi, rdi,
%% r8..r11) lose every mark and become forged except the return registers (rax, and rdx/rcx/r8 after a user call that
%% may return several values), rt_tail_guard_chk passes rax through, and no fuel copy survives (the callee ticks it).
% -spec xav_amir_cfi_call(list(), xai_amir_st()) -> any().
xav_amir_cfi_call(Ins, St) ->
    A = al_at(St, 14),
    Tgt = case (al_car(Ins) =:= 9) of
        true -> xav_i1(Ins);
        false -> nil
    end,
    Tgc = (Tgt =:= "rt_tail_guard_chk"),
    Wrs = (Tgt =:= "rt_x64_wr_slow"),
    Res = (case (al_truthy(Tgc) orelse al_truthy(Wrs) orelse (xav_amir_vec_scratch_size(Tgt) > 0)) of
    true -> 0;
    false -> 1
end bor case (al_truthy(xav_mv_user_call_p(Tgt)) andalso
    (not (Tgt =:= "rt_b_funcall")) andalso
    (not (is_list(Tgt) andalso al_truthy(xav_str_ends_with_p(Tgt, "$f64"))))) of
    true -> 262;
    false -> 0
end),
    C = case al_truthy(Wrs) of
        true -> 3072;
        false -> case al_truthy(Tgc) of
            true -> 4038;
            false -> 4039
        end
    end,
    C3 = (C bor (al_wrap((C bsl 16)) bor al_wrap((C bsl 32)))),
    {values, ((A band (C3 bxor -1)) bor (C band (Res bxor -1))), ((al_at(St, 15) band 4294967295) band ((C bor al_wrap((C bsl 16))) bxor -1))}.

%% Drop bit 4 (`G`) from every `cfm` word outside the live GC-scanned root window `[ea = -8*(nslots+2), -24]` across a
%% call: unscanned frame slots are not updated by a moving GC, so a closure pointer in them may be stale after a call.
% local
% -spec xav_cfm_call_drop_g(any(), boolean(), integer()) -> any().
xav_cfm_call_drop_g(M, Framed, Nslots) ->
    case ((M =:= nil orelse M =:= []) orelse (M =:= all)) of
        true -> M;
        false -> case ((not al_truthy(Framed)) orelse (Nslots =< 0)) of
            true -> xav_cfm_drop_g(M, maps:keys(M), M);
            false -> Lo = al_wrap((-8 * al_wrap((Nslots + 2)))),
            Res = al_map_fold(fun(Acc, K, V) -> case (((V band 4) =:= 0) orelse ((K >= Lo) andalso (K =< -24))) of
        true -> Acc;
        false -> case (V =:= 4) of
            true -> maps:remove(K, Acc);
            false -> al_put(Acc, K, (V band 3))
        end
    end end, M, M),
            case (al_len(Res) =:= 0) of
                true -> nil;
                false -> Res
            end
        end
    end.

%% `(values cfa cfb cfm cfe)` (slots 14..17) after `ins` stepped from `st`, folded into the step's single post-state
%% allocation (xav-amir-mk-stf): `sw` packs the GPR read (bits 0..15) and write (bits 16..31) masks of `ins`, and
%% `fxp` / `nvk` are the post-step fixnum mask and value kinds (xav-amir-cfi-regs, xav-amir-cfi-call,
%% xav-amir-cfi-store-map, xav-amir-cfi-env-step). A call clobbers r10, so no Q copy or WR code word survives it, and
%% any guarded-closure bit on an unscanned frame slot is cleared.
% -spec xav_amir_cfi_words(list(), any(), xai_amir_st(), integer(), integer(), integer(), xai_str_int_map(), xai_str_set()) -> any().
xav_amir_cfi_words(Ins, PrevIns, St, Sw, Fxp, Nvk, L2b, CodeLbls) ->
    Op = al_car(Ins),
    case ((Op =:= 9) orelse (Op =:= 59)) of
        true ->
            {values, A, B} = xav_amir_cfi_call(Ins, St),
            Wrs = ((Op =:= 9) andalso (xav_i1(Ins) =:= "rt_x64_wr_slow")),
            M0 = case al_truthy(Wrs) of
                true -> al_at(St, 16);
                false -> xav_cfm_call_drop_g(al_at(St, 16), xav_flag_pm(al_at(St, 2), 1), al_at(St, 1))
            end,
            M1 = case ((Op =:= 9) andalso is_list(xav_i1(Ins)) andalso (xav_amir_vec_scratch_size(xav_i1(Ins)) > 0)) of
                true ->
                    Be = xav_fp_base_ea(7, al_at(St, 0), xav_flag_pm(al_at(St, 2), 1), al_at(St, 10)),
                    case is_number(Be) of
                        true -> xav_cfm_store(M0, Be, 16, -1);
                        false -> all
                    end;
                false -> M0
            end,
            {values, A, B, M1, 0};
        false ->
            Wmask = ((Sw bsr 16) band 65535),
            {values, A_1, B_1} = case ((Wmask =:= 0) andalso (not al_truthy(xav_amir_cfi_regs_op_p(Op)))) of
                true -> {values, al_at(St, 14), al_at(St, 15)};
                false -> xav_amir_cfi_regs(Ins, PrevIns, St, Fxp, Nvk, (Sw band 65535), Wmask, L2b, CodeLbls)
            end,
            {values, A_1, B_1, xav_amir_cfi_store_map(Ins, St, al_at(St, 14)), xav_amir_cfi_env_step(Ins, St, Wmask, B_1)}
    end.

%% True when xav-amir-cfi-regs gives opcode `op` its own transfer arm; any other instruction that writes no GPR leaves
%% the `cfa` and `cfb` words unchanged, so xav-amir-cfi-words skips the call for it.
% local
% -spec xav_amir_cfi_regs_op_p(integer()) -> boolean().
xav_amir_cfi_regs_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 76; AlCase_1 =:= 2; AlCase_1 =:= 44; AlCase_1 =:= 187; AlCase_1 =:= 72; AlCase_1 =:= 73; AlCase_1 =:= 74; AlCase_1 =:= 19; AlCase_1 =:= 70; AlCase_1 =:= 4; AlCase_1 =:= 148; AlCase_1 =:= 16; AlCase_1 =:= 15; AlCase_1 =:= 11; AlCase_1 =:= 14; AlCase_1 =:= 12; AlCase_1 =:= 24; AlCase_1 =:= 27; AlCase_1 =:= 163; AlCase_1 =:= 71 -> true;
        _ -> nil
    end.

%% True when GPR `s` holds the value of r10 in environment word `e` (r10 itself or a Q copy).
% local
% -spec xav_cfe_r10_p(integer(), any()) -> boolean().
xav_cfe_r10_p(E, S) ->
    case al_truthy(fixnump(S)) of
        true ->
            ((S >= 0) andalso (S < 16) andalso ((S =:= 10) orelse (not ((E band xav_bitm(S)) =:= 0))));
        false -> nil
    end.

%% Environment word (slot 17) after non-call `ins` from `st` (`wmask` its GPR write mask, `nb` the post-step `cfb`):
%% a write that may change r10 empties Q and WR (`mov r10, s` / `lea r10, [s+0]` of a register outside Q restarts Q
%% as {s}; a copy from r10 or a Q register, or a cmov between two of them, keeps r10's value); a copy of r10 or a Q
%% register joins Q, any other write leaves it; a copy keeps the WR mark of its source, a cmov only when both sides
%% carry it, and `mov d, [c+4]` of a guarded closure `c` (a W code word, xav-amir-cfi-load-dst) is WR when `c` is
%% r10 or in Q. WR stays a subset of the post-step W marks, and EN survives only while r10 keeps its value.
% -spec xav_amir_cfi_env_step(list(), xai_amir_st(), integer(), integer()) -> integer().
xav_amir_cfi_env_step(Ins, St, Wmask, Nb) ->
    Ew = al_at(St, 17),
    case (Wmask =:= 0) of
        true ->
            case ((Ew < 4294967296) orelse ((xav_gpr_write_superset(Ins) band 1024) =:= 0)) of
                true -> Ew;
                false -> (Ew band 4294967295)
            end;
        false ->
            Op = al_car(Ins),
            En = (Ew band 4294967296),
            E = (Ew band 65535),
            Wr = ((Ew bsr 16) band 65535),
            Cp = ((Op =:= 1) orelse ((Op =:= 14) andalso (xav_i3(Ins) =:= 0))),
            D = case al_truthy(Cp) of
                true -> xav_i1(Ins);
                false -> case (Op =:= 76) of
                    true -> xav_i2(Ins);
                    false -> case (Op =:= 2) of
                        true -> xav_i1(Ins);
                        false -> -1
                    end
                end
            end,
            S = case al_truthy(Cp) of
                true -> xav_i2(Ins);
                false -> case (Op =:= 76) of
                    true -> xav_i3(Ins);
                    false -> case (Op =:= 2) of
                        true -> xav_i2(Ins);
                        false -> -1
                    end
                end
            end,
            SR10 = xav_cfe_r10_p(E, S),
            Keep = ((Wmask bxor -1) band 65535),
            E1 = (E band Keep),
            Wr1 = (Wr band Keep),
            case (not ((Wmask band 1024) =:= 0)) of
                true -> case ((al_truthy(Cp) orelse (Op =:= 76)) andalso (D =:= 10) andalso al_truthy(SR10)) of
                    true -> (Ew band (4294967296 bor (65535 bor (Nb band 4294901760))));
                    false -> case (al_truthy(Cp) andalso
                        (D =:= 10) andalso
                        al_truthy(fixnump(S)) andalso
                        (S >= 0) andalso
                        (S < 16)) of
                        true -> xav_bitm(S);
                        false -> 0
                    end
                end;
                false -> case (al_truthy(Cp) andalso al_truthy(fixnump(D)) andalso (D >= 0) andalso (D < 16)) of
                    true -> (En bor (case al_truthy(SR10) of
    true -> (E1 bor xav_bitm(D));
    false -> E1
end bor al_wrap((((Wr1 bor case (al_truthy(fixnump(S)) andalso
    (S >= 0) andalso
    (S < 16) andalso
    (not ((Wr band xav_bitm(S)) =:= 0))) of
    true -> xav_bitm(D);
    false -> 0
end) band (Nb bsr 16)) bsl 16))));
                    false -> case ((Op =:= 76) andalso al_truthy(fixnump(D)) andalso (D >= 0) andalso (D < 16)) of
                        true -> (En bor (case (al_truthy(SR10) andalso (not ((E band xav_bitm(D)) =:= 0))) of
    true -> (E1 bor xav_bitm(D));
    false -> E1
end bor al_wrap((((Wr1 bor case (al_truthy(fixnump(S)) andalso
    (S >= 0) andalso
    (S < 16) andalso
    (not ((Wr band xav_bitm(S)) =:= 0)) andalso
    (not ((Wr band xav_bitm(D)) =:= 0))) of
    true -> xav_bitm(D);
    false -> 0
end) band (Nb bsr 16)) bsl 16))));
                        false -> case ((Op =:= 2) andalso
                            (xav_i3(Ins) =:= 4) andalso
                            al_truthy(SR10) andalso
                            al_truthy(fixnump(D)) andalso
                            (D >= 0) andalso
                            (D < 16)) of
                            true -> (En bor (E1 bor al_wrap((((Wr1 bor xav_bitm(D)) band (Nb bsr 16)) bsl 16))));
                            false -> (En bor (E1 bor al_wrap(((Wr1 band (Nb bsr 16)) bsl 16))))
                        end
                    end
                end
            end
    end.

%% Indirect transfer check of target GPR `tr` (`what` names the transfer) under `cfa`/`cfb`/`cfe` words `a`/`b`/`e`:
%% "" when it holds the exact address of a user function entry, or the code word of a guarded closure that is
%% bit-identical to r10 (WR: the callee reads its captured values from the closure in r10, so the environment must be
%% the very closure the code word came from, not another guarded closure) while r10 is a guarded closure; else why not.
% local
% -spec xav_amir_cfi_tgt_err(integer(), integer(), integer(), integer(), string()) -> string().
xav_amir_cfi_tgt_err(Tr, A, B, E, What) ->
    case al_truthy(xav_cfi_has_p(A, 32, Tr)) of
        true -> "";
        false -> case (al_truthy(xav_cfi_has_p(B, 16, Tr)) andalso
            al_truthy(xav_cfi_has_p(B, 0, 10)) andalso
            al_truthy(xav_cfi_has_p(E, 16, Tr))) of
            true -> "";
            false -> case (al_truthy(xav_cfi_has_p(B, 16, Tr)) andalso al_truthy(xav_cfi_has_p(B, 0, 10))) of
                true -> (What ++ " through " ++ xav_reg_name(Tr) ++ " with the code word of a guarded closure other than the closure" ++ " environment r10 (mixed closure code word and environment)");
                false -> case al_truthy(xav_cfi_has_p(B, 16, Tr)) of
                    true -> (What ++ " through " ++ xav_reg_name(Tr) ++ " with a closure environment r10 that is not a guarded closure");
                    false -> ("unverified " ++ What ++ " target " ++ xav_reg_name(Tr) ++ ": not the code word of a tag-4-guarded closure nor a function entry address")
                end
            end
        end
    end.

%% rt_b_funcall / rt_b_apply check: "" unless the staged argv[0] (the closure, a counted frame word at the frame
%% pointer in rsi, verified by xav-amir-staged-window-err) may be forged.
% local
% -spec xav_amir_cfi_argv0_err(xai_amir_st(), string()) -> string().
xav_amir_cfi_argv0_err(St, Tgt) ->
    Fpm = al_at(St, 10),
    Be = case (al_len(Fpm) =:= 0) of
        true -> nil;
        false -> al_map_get_or(Fpm, 6, nil)
    end,
    case (not al_truthy(xav_amir_staged_cnt_pos_p(St, 7))) of
        true -> "";
        false -> case (not is_number(Be)) of
            true -> ("closure dispatcher " ++ Tgt ++ " argv[0] is not a tracked frame word");
            false -> case (not ((xav_cfm_get(al_at(St, 16), Be) band 1) =:= 0)) of
                true -> ("closure dispatcher " ++ Tgt ++ " called with a forged closure in argv[0]");
                false -> ""
            end
        end
    end.

%% CFI sink kind of a direct transfer target `tgt`, one length dispatch instead of a chain of string compares: 1
%% rt_tail_guard, 2 rt_call_clo / rt_call_clo_vec, 3 rt_alloc_clo, 4 rt_b_funcall / rt_b_apply, 5 a runtime routine
%% calling the closure in rdi, 6 one calling the closures in rdi and rsi (xav-amir-rt-clo-arg-mask), 7 rt_f16_widen_v
%% (needs half selector + cfm taint), 8 rt_f16_narrow_v / rt_fma_soft_v* (needs cfm taint), 0 anything else.
% -spec xav_amir_cfi_rt_kind(any()) -> integer().
xav_amir_cfi_rt_kind(Tgt) ->
    case (not (is_list(Tgt) andalso al_truthy(string_eq_at(Tgt, 0, "rt_")))) of
        true -> 0;
        false ->
            case al_len(Tgt) of
                9 -> case (Tgt =:= "rt_b_pmap") of
                    true -> 5;
                    false -> 0
                end;
                10 -> case (Tgt =:= "rt_b_apply") of
                    true -> 4;
                    false -> case (Tgt =:= "rt_b_spawn") of
                        true -> 5;
                        false -> case (Tgt =:= "rt_b_pfold") of
                            true -> 6;
                            false -> 0
                        end
                    end
                end;
                11 -> case (Tgt =:= "rt_call_clo") of
                    true -> 2;
                    false -> case (Tgt =:= "rt_b_xa_try") of
                        true -> 5;
                        false -> case (Tgt =:= "rt_acr_pmap") of
                            true -> 5;
                            false -> case (Tgt =:= "rt_b_future") of
                                true -> 5;
                                false -> 0
                            end
                        end
                    end
                end;
                12 -> case (Tgt =:= "rt_alloc_clo") of
                    true -> 3;
                    false -> case (Tgt =:= "rt_b_funcall") of
                        true -> 4;
                        false -> case (Tgt =:= "rt_acr_spawn") of
                            true -> 5;
                            false -> case (Tgt =:= "rt_acr_pfold") of
                                true -> 6;
                                false -> 0
                            end
                        end
                    end
                end;
                13 -> case (Tgt =:= "rt_tail_guard") of
                    true -> 1;
                    false -> case (Tgt =:= "rt_b_map_fold") of
                        true -> 5;
                        false -> case (Tgt =:= "rt_b_pmap_vec") of
                            true -> 5;
                            false -> case (Tgt =:= "rt_acr_future") of
                                true -> 5;
                                false -> 0
                            end
                        end
                    end
                end;
                14 -> case (Tgt =:= "rt_f16_widen_v") of
                    true -> 7;
                    false -> 0
                end;
                15 -> case (Tgt =:= "rt_call_clo_vec") of
                    true -> 2;
                    false -> case (Tgt =:= "rt_acr_pmap_vec") of
                        true -> 5;
                        false -> case (Tgt =:= "rt_f16_narrow_v") of
                            true -> 8;
                            false -> 0
                        end
                    end
                end;
                17 -> case ((Tgt =:= "rt_fma_soft_v2f64") orelse (Tgt =:= "rt_fma_soft_v4f32")) of
                    true -> 8;
                    false -> 0
                end;
                _ -> 0
            end
    end.

%% CFI and fuel sink check of `ins` in state `st` (before it; `jtbl-last` marks a verified jump-table dispatch): every
%% indirect call or jump (call-r, jmp-r, rt_tail_guard's r11) goes to a guarded closure's code word or a function
%% entry, the closure dispatchers get an unforged closure (rt_call_clo* in rdi, rt_b_funcall / rt_b_apply in argv[0],
%% the closure arguments of xav-amir-rt-clo-arg-mask), rt_alloc_clo gets a function entry, and gs:[328] only ever
%% receives the current fuel minus a positive immediate.
% -spec xav_amir_cfi_sink_err(list(), xai_amir_st(), boolean()) -> string().
xav_amir_cfi_sink_err(Ins, St, JtblLast) ->
    Op = al_car(Ins),
    A = al_at(St, 14),
    B = al_at(St, 15),
    case ((Op =:= 59) orelse (Op =:= 60)) of
        true -> case ((Op =:= 60) andalso al_truthy(JtblLast)) of
            true -> "";
            false ->
                xav_amir_cfi_tgt_err(
                    xav_i1(Ins),
                    A,
                    B,
                    al_at(St, 17),
                    case (Op =:= 59) of
                        true -> "call-r";
                        false -> "jmp-r"
                    end
                )
        end;
        false -> case ((Op =:= 71) andalso (xav_i1(Ins) =:= 328)) of
            true -> case al_truthy(xav_cfi_has_p(B, 48, xav_i2(Ins))) of
                true -> "";
                false -> "sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
            end;
            false -> case (not ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9))) of
                true -> "";
                false -> Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> xav_i2(Ins);
                    false -> xav_i1(Ins)
                end,
                K = xav_amir_cfi_rt_kind(Tgt),
                case K of
                    AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 7; AlCase_1 =:= 8 -> "";
                    1 -> xav_amir_cfi_tgt_err(11, A, B, al_at(St, 17), "rt_tail_guard");
                    2 -> case al_truthy(xav_amir_cfi_elig_p(St, 7)) of
                        true -> "";
                        false -> ("closure dispatcher " ++ Tgt ++ " called with a forged closure value in rdi")
                    end;
                    3 -> case al_truthy(xav_cfi_has_p(A, 32, 7)) of
                        true -> "";
                        false -> "rt_alloc_clo code pointer rdi is not the address of a user function entry"
                    end;
                    4 -> xav_amir_cfi_argv0_err(St, Tgt);
                    _ -> case (not al_truthy(xav_amir_cfi_elig_p(St, 7))) of
                        true -> ("runtime routine " ++ Tgt ++ " called with a forged closure value in rdi");
                        false -> case ((K =:= 6) andalso (not al_truthy(xav_amir_cfi_elig_p(St, 6)))) of
                            true -> ("runtime routine " ++ Tgt ++ " called with a forged closure value in rsi");
                            false -> ""
                        end
                    end
                end
            end
        end
    end.

%% Successor entered when the closure tag test ending block `[s, e)` (last instruction `i0`) matched (ZF=1: the
%% fallthrough of `ne`, the local target of `e`), or -1.
% local
% -spec xav_amir_clo_match_blk(list(), xai_str_int_map(), integer()) -> integer().
xav_amir_clo_match_blk(I0, L2b, FallBlk) ->
    Tgt = xav_i2(I0),
    Tk = xav_lbl_key(Tgt),
    Tb = case maps:is_key(Tk, L2b) of
        true -> maps:get(Tk, L2b, nil);
        false -> -1
    end,
    case (not ((al_car(I0) =:= 5) orelse (al_car(I0) =:= 6))) of
        true -> -1;
        false -> case ((xav_i1(I0) =:= "ne") andalso
            (al_truthy(xav_trap_label_p(Tgt)) orelse ((Tb >= 0) andalso (not (Tb =:= FallBlk))))) of
            true -> FallBlk;
            false -> case ((xav_i1(I0) =:= "e") andalso (Tb >= 0) andalso (not (Tb =:= FallBlk))) of
                true -> Tb;
                false -> -1
            end
        end
    end.

%% True when the last write to GPR `c` in `imap[s..i)` is a constant whose low 3 bits are not the closure tag 4 (so a
%% tag-4 test of it never matches), scanning back with the fail-closed write superset.
% local
% -spec xav_amir_clo_const_p(xai_inst_vec(), integer(), integer(), integer()) -> boolean().
xav_amir_clo_const_p(Imap, S, I, C) ->
    case (I < S) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            case ((xav_gpr_write_superset(Ins) band xav_bit(C)) =:= 0) of
                true -> xav_amir_clo_const_p(Imap, S, al_wrap((I - 1)), C);
                false -> case ((al_car(Ins) =:= 4) andalso
                    (xav_i1(Ins) =:= C) andalso
                    is_number(xav_i2(Ins)) andalso
                    (not is_float(xav_i2(Ins)))) of
                    true -> (not (al_mod(xav_i2(Ins), 8) =:= 4));
                    false -> nil
                end
            end
    end.

%% Closure tag guard ending block `[s, e)` (`eq0` / `slots0` the copy partition and rbp-slot equalities at its entry,
%% xav-amir-copy-eq): nil, or `(blk reg mask base disp drop eq-slots)` for the successor `blk` entered when the low 3 bits
%% matched the tag 4. Register forms `(14 t c -4) (13 t 7) (5|6 cc L)` and `(1 t c) (31 t 7) (10 t 4) (5|6 cc L)` test c
%% (`reg`; `mask` the GPRs and `eq-slots` the rbp frame slots then bit-identical to it); `(2 t base disp) (31 t 7)
%% (10 t 4) (5|6 cc L)` and `(3 base disp t) (31 t 7) (10 t 4) (5|6 cc L)` test a frame word (`reg` -1); `drop` is t when
%% c is a block-local constant whose low bits are not 4, so the matching edge is never taken.
% -spec xav_amir_clo_guard_info(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), any(), xai_int_int_map()) -> any().
xav_amir_clo_guard_info(Imap, S, E, L2b, FallBlk, Eq0, Slots0) ->
    case (al_wrap((E - S)) < 3) of
        true -> nil;
        false ->
            I0 = al_at(Imap, al_wrap((E - 1))),
            I1 = al_at(Imap, al_wrap((E - 2))),
            I2 = al_at(Imap, al_wrap((E - 3))),
            I3 = case (al_wrap((E - 4)) >= S) of
                true -> al_at(Imap, al_wrap((E - 4)));
                false -> [-1]
            end,
            LeaP = case (al_car(I2) =:= 14) of
                true ->
                    case (xav_i3(I2) =:= -4) of
                        true ->
                            case (al_car(I1) =:= 13) of
                                true ->
                                    case (xav_i2(I1) =:= 7) of
                                        true ->
                                            case (xav_i1(I1) =:= xav_i1(I2)) of
                                                true ->
                                                    case al_truthy(fixnump(xav_i2(I2))) of
                                                        true ->
                                                            (not (xav_i1(I2) =:= xav_i2(I2)));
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
            AndP = case (not al_truthy(LeaP)) of
                true ->
                    case (al_car(I1) =:= 10) of
                        true ->
                            case (xav_i2(I1) =:= 4) of
                                true ->
                                    case (al_car(I2) =:= 31) of
                                        true ->
                                            case (xav_i2(I2) =:= 7) of
                                                true ->
                                                    case (xav_i1(I1) =:= xav_i1(I2)) of
                                                        true ->
                                                            case ((al_car(I3) =:= 1) orelse (al_car(I3) =:= 2)) of
                                                                true ->
                                                                    case (xav_i1(I3) =:= xav_i1(I2)) of
                                                                        true ->
                                                                            case al_truthy(fixnump(xav_i2(I3))) of
                                                                                true ->
                                                                                    (not (xav_i1(I3) =:= xav_i2(I3)));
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            StP = case (not al_truthy(LeaP)) of
                true ->
                    case (not al_truthy(AndP)) of
                        true ->
                            case (al_car(I1) =:= 10) of
                                true ->
                                    case (xav_i2(I1) =:= 4) of
                                        true ->
                                            case (al_car(I2) =:= 31) of
                                                true ->
                                                    case (xav_i2(I2) =:= 7) of
                                                        true ->
                                                            case (xav_i1(I1) =:= xav_i1(I2)) of
                                                                true ->
                                                                    case (al_car(I3) =:= 3) of
                                                                        true ->
                                                                            case (xav_i3(I3) =:= xav_i1(I2)) of
                                                                                true ->
                                                                                    case al_truthy(fixnump(xav_i1(I3))) of
                                                                                        true ->
                                                                                            case (not (xav_i1(I3) =:= xav_i3(I3))) of
                                                                                                true ->
                                                                                                    begin
                                                                                                        Tr = xav_i3(I3),
                                                                                                        case al_truthy(fixnump(Tr)) of
                                                                                                            true ->
                                                                                                                ((Tr >= 0) andalso
                                                                                                                    (Tr < 16) andalso
                                                                                                                    (not (Tr =:= 4)) andalso
                                                                                                                    (not (Tr =:= 5)) andalso
                                                                                                                    (not (Tr =:= 12)) andalso
                                                                                                                    (not (Tr =:= 13)));
                                                                                                            false -> nil
                                                                                                        end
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
            Blk = case (al_truthy(LeaP) orelse al_truthy(AndP) orelse al_truthy(StP)) of
                true -> xav_amir_clo_match_blk(I0, L2b, FallBlk);
                false -> -1
            end,
            case (Blk < 0) of
                true -> nil;
                false -> case (al_truthy(AndP) andalso (al_car(I3) =:= 2)) of
                    true -> [Blk, -1, 0, xav_i2(I3), xav_i3(I3), nil, nil];
                    false -> case al_truthy(StP) of
                        true -> [
                            Blk,
                            -1,
                            0,
                            xav_i1(I3),
                            xav_i2(I3),
                            xav_amir_clo_const_p(Imap, S, al_wrap((E - 5)), xav_i3(I3)),
                            nil
                        ];
                        false -> C = xav_i2(
                            case al_truthy(LeaP) of
                                true -> I2;
                                false -> I3
                            end
                        ),
                        Lim = al_wrap((E - case al_truthy(LeaP) of
    true -> 3;
    false -> 4
end)),
                        {values, Vids, Slots1} = xav_slot_eq_sim(Imap, S, al_wrap((E - 1)), Eq0, Slots0),
                        V = al_map_get_or(Vids, C, C),
                        Gm = (xav_vid_match_mask_loop(Vids, V, V, 0, 0) band 53199),
                        [
                            Blk,
                            C,
                            Gm,
                            0,
                            0,
                            xav_amir_clo_const_p(Imap, S, al_wrap((Lim - 1)), C),
                            xav_slot_eq_match_list(Slots1, (Gm bor xav_bit(C)))
                        ]
                    end
                end
            end
    end.

%% Mark every eligible rbp frame slot in `disps` (proven bit-identical to the guarded register) with bit 4 (`G`) in `m`.
% local
% -spec xav_amir_mark_eq_slots(xai_amir_st(), xai_int_list(), any()) -> any().
xav_amir_mark_eq_slots(St, Disps, M) ->
    case (Disps =:= nil orelse Disps =:= []) of
        true -> M;
        false ->
            Disp = al_car(Disps),
            case al_truthy(xav_amir_cfi_slot_elig_p(St, 5, Disp)) of
                true ->
                    K = xav_amir_cfi_mem_key(St, 5, Disp),
                    xav_amir_mark_eq_slots(
                        St,
                        al_cdr(Disps),
                        case is_number(K) of
                            true -> xav_cfm_put(M, K, (xav_cfm_get(M, K) bor 4));
                            false -> M
                        end
                    );
                false -> xav_amir_mark_eq_slots(St, al_cdr(Disps), M)
            end
    end.

%% True when the aligned frame word at `[base+disp]` of state `st` may hold a real closure: an unforged memory-map
%% word holding a tagged value (no raw, uninitialized, allocation or call-clobbered slot tag) in a framed function.
% local
% -spec xav_amir_cfi_slot_elig_p(xai_amir_st(), integer(), any()) -> boolean().
xav_amir_cfi_slot_elig_p(St, Base, Disp) ->
    Framed = xav_flag_pm(al_at(St, 2), 1),
    Be = xav_fp_base_ea(Base, al_at(St, 0), Framed, al_at(St, 10)),
    case al_truthy(Framed) of
        true ->
            case is_number(Be) of
                true ->
                    case is_number(Disp) of
                        true ->
                            case (Disp >= -1000000000) of
                                true ->
                                    case (Disp =< 1000000000) of
                                        true ->
                                            begin
                                                Ea = al_wrap((Be + Disp)),
                                                Tag = xav_rs_get(al_at(St, 6), al_wrap((Ea + 8))),
                                                (((Ea band 7) =:= 0) andalso
                                                    (al_wrap((Ea + 8)) =< -16) andalso
                                                    ((xav_cfm_get(al_at(St, 16), Ea) band 5) =:= 0) andalso
                                                    ((Tag =:= nil orelse Tag =:= []) orelse (Tag =:= nfx) orelse (Tag =:= 'nfx-nil')))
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
    end.

%% Apply closure guard `gi` (xav-amir-clo-guard-info) to `edges`: the matching edge into `(car gi)` is dropped when it is
%% never taken, otherwise a closure-eligible guarded register, its register copies, and its bit-identical eligible rbp
%% frame slots become guarded closures (G), and a guarded eligible frame word is marked guarded (memory-map bit 4).
% -spec xav_amir_mark_clo_edges(xai_edge_list(), any(), xai_edge_list()) -> xai_edge_list().
xav_amir_mark_clo_edges(Edges, Gi, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ed = al_car(Edges),
            St = al_cdr(Ed),
            C = al_nth(1, Gi),
            case (not (al_car(Ed) =:= al_car(Gi))) of
                true -> xav_amir_mark_clo_edges(al_cdr(Edges), Gi, al_cons(Ed, Acc));
                false -> case al_truthy(al_nth(5, Gi)) of
                    true -> xav_amir_mark_clo_edges(al_cdr(Edges), Gi, Acc);
                    false -> case ((C >= 0) andalso al_truthy(xav_amir_cfi_elig_p(St, C))) of
                        true -> Gm = (al_nth(2, Gi) bor xav_bit(C)),
                        Q = case ((Gm band 1024) =:= 0) of
                            true -> 0;
                            false -> (Gm band (1024 bxor 65535))
                        end,
                        M2 = xav_amir_mark_eq_slots(St, al_nth(6, Gi), al_at(St, 16)),
                        xav_amir_mark_clo_edges(
                            al_cdr(Edges),
                            Gi,
                            al_cons(al_cons(al_car(Ed), xav_amir_st_cfie(St, al_at(St, 14), (al_at(St, 15) bor Gm), M2, (al_at(St, 17) bor Q))), Acc)
                        );
                        false -> case ((C < 0) andalso al_truthy(xav_amir_cfi_slot_elig_p(St, al_nth(3, Gi), al_nth(4, Gi)))) of
                            true -> K = xav_amir_cfi_mem_key(St, al_nth(3, Gi), al_nth(4, Gi)),
                            xav_amir_mark_clo_edges(
                                al_cdr(Edges),
                                Gi,
                                al_cons(al_cons(al_car(Ed), xav_amir_st_cfi(
                                    St,
                                    al_at(St, 14),
                                    al_at(St, 15),
                                    xav_cfm_put(al_at(St, 16), K, (xav_cfm_get(al_at(St, 16), K) bor 4))
                                )), Acc)
                            );
                            false -> xav_amir_mark_clo_edges(al_cdr(Edges), Gi, al_cons(Ed, Acc))
                        end
                    end
                end
            end
    end.

%% True when the user function `lbl` of this dump reads r10 on entry (its live-on-entry mask, rt-tbls slot 7, computed
%% by xav-amir-compute-interproc): a closure body that takes its captured values from the closure in r10. A function of
%% another unit is verified there, against the same rule for its own callers.
% local
% -spec xav_amir_env_reader_p(any(), any()) -> boolean().
xav_amir_env_reader_p(Lbl, RtTbls) ->
    Amap = xav_rt_tbl(RtTbls, 7, nil),
    (is_list(Lbl) andalso
        (not (Amap =:= nil orelse Amap =:= [])) andalso
        maps:is_key(Lbl, Amap) andalso
        (not ((maps:get(Lbl, Amap, nil) band 1024) =:= 0))).

%% Label that the same-block `lea-rip` feeding GPR `r` at `imap[i]` (scanning back at most `rem` instructions through
%% `mov` and `lea r, [s+0]` copies) materialized, or nil when a label, call, other write or the scan limit comes first.
% local
% -spec xav_amir_lrip_src(xai_inst_vec(), integer(), integer(), integer()) -> any().
xav_amir_lrip_src(Imap, I, R, Rem) ->
    case ((I < 0) orelse (Rem < 0)) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Op =:= 9) orelse (Op =:= 59)) of
                true -> nil;
                false -> case ((xav_gpr_write_superset(Ins) band xav_bit(R)) =:= 0) of
                    true -> xav_amir_lrip_src(Imap, al_wrap((I - 1)), R, al_wrap((Rem - 1)));
                    false -> case ((Op =:= 15) andalso (xav_i1(Ins) =:= R) andalso is_list(xav_i2(Ins))) of
                        true -> xav_i2(Ins);
                        false -> case ((Op =:= 1) andalso (xav_i1(Ins) =:= R) andalso al_truthy(fixnump(xav_i2(Ins)))) of
                            true -> xav_amir_lrip_src(Imap, al_wrap((I - 1)), xav_i2(Ins), al_wrap((Rem - 1)));
                            false -> case ((Op =:= 14) andalso
                                (xav_i1(Ins) =:= R) andalso
                                al_truthy(fixnump(xav_i2(Ins))) andalso
                                (xav_i3(Ins) =:= 0)) of
                                true -> xav_amir_lrip_src(Imap, al_wrap((I - 1)), xav_i2(Ins), al_wrap((Rem - 1)));
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Immediate last stored into GPR `r` before `imap[i]` within the same straight-line block, following plain `mov` and
%% `lea r, [s+0]` copies up to `rem` instructions back, or nil when a label, call, other write, or the limit comes first.
% local
% -spec xav_amir_const_copy_src(xai_inst_vec(), integer(), integer(), integer()) -> any().
xav_amir_const_copy_src(Imap, I, R, Rem) ->
    case ((I < 0) orelse (Rem < 0)) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Op =:= 9) orelse (Op =:= 59)) of
                true -> nil;
                false -> case ((xav_gpr_write_superset(Ins) band xav_bit(R)) =:= 0) of
                    true -> xav_amir_const_copy_src(Imap, al_wrap((I - 1)), R, al_wrap((Rem - 1)));
                    false -> case ((Op =:= 4) andalso (xav_i1(Ins) =:= R) andalso al_truthy(fixnump(xav_i2(Ins)))) of
                        true -> xav_i2(Ins);
                        false -> case (((Op =:= 24) orelse (Op =:= 27) orelse (Op =:= 163)) andalso
                            (xav_i1(Ins) =:= R) andalso
                            (xav_i2(Ins) =:= R)) of
                            true -> 0;
                            false -> case ((Op =:= 1) andalso (xav_i1(Ins) =:= R) andalso al_truthy(fixnump(xav_i2(Ins)))) of
                                true -> xav_amir_const_copy_src(Imap, al_wrap((I - 1)), xav_i2(Ins), al_wrap((Rem - 1)));
                                false -> case ((Op =:= 14) andalso
                                    (xav_i1(Ins) =:= R) andalso
                                    al_truthy(fixnump(xav_i2(Ins))) andalso
                                    (xav_i3(Ins) =:= 0)) of
                                    true -> xav_amir_const_copy_src(Imap, al_wrap((I - 1)), xav_i2(Ins), al_wrap((Rem - 1)));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when `rt_f16_widen_v`'s `half` selector in `rsi` (reg 6) is proven in `{0, 1}` via a same-block constant/copy
%% or an active unsigned upper bound `<= 2`, bounding `[buf + (half << 3) .. +8)` inside the 16-byte scratch buffer.
% local
% -spec xav_amir_half_ok_p(xai_amir_st(), xai_inst_vec(), integer()) -> boolean().
xav_amir_half_ok_p(St, Imap, Idx) ->
    H = xav_amir_const_copy_src(Imap, al_wrap((Idx - 1)), 6, 64),
    case case al_truthy(fixnump(H)) of true -> ((H =:= 0) orelse (H =:= 1)); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((not ((al_at(St, 12) band 64) =:= 0)) andalso (maps:get(6, al_at(St, 11), nil) =< 2))
    end.

%% Closure-environment check of transfer `ins` at `idx` of function `fn-name` in state `st`: a user function that reads
%% r10 on entry (xav-amir-env-reader-p) takes its captured values from the closure in r10, which holds them only when it
%% is the closure the body was allocated for, the one whose code word an indirect closure transfer jumps through
%% (xav-amir-cfi-tgt-err). Any other entry is refused: a direct call or jump naming the reader, and an indirect
%% transfer through an exact entry address (E, resolved to its same-block lea-rip by xav-amir-lrip-src, unresolved
%% while the dump has a reader: fail closed), except a self transfer whose r10 is still its entry closure (EN).
%% Also verifies that `rt_f16_widen_v`'s `half` selector in `rsi` is proven in `{0, 1}`.
% -spec xav_amir_cfi_env_err(list(), xai_amir_st(), xai_inst_vec(), any(), integer(), string()) -> string().
xav_amir_cfi_env_err(Ins, St, Imap, RtTbls, Idx, FnName) ->
    Op = al_car(Ins),
    Tgt = case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) of
        true -> xav_i1(Ins);
        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
            true -> xav_i2(Ins);
            false -> nil
        end
    end,
    Ireg = case ((Op =:= 59) orelse (Op =:= 60)) of
        true -> xav_i1(Ins);
        false -> case (Tgt =:= "rt_tail_guard") of
            true -> 11;
            false -> -1
        end
    end,
    Lbl = case (is_list(Tgt) andalso (not al_truthy(string_eq_at(Tgt, 0, "rt_")))) of
        true -> Tgt;
        false -> case (al_truthy(fixnump(Ireg)) andalso
            (Ireg >= 0) andalso
            al_truthy(xav_cfi_has_p(al_at(St, 14), 32, Ireg)) andalso
            (al_len(xav_rt_tbl(RtTbls, 12, #{})) > 0)) of
            true -> L = xav_amir_lrip_src(Imap, al_wrap((Idx - 1)), Ireg, 24),
            case (L =:= nil orelse L =:= []) of
                true -> unknown;
                false -> L
            end;
            false -> nil
        end
    end,
    case (Tgt =:= "rt_f16_widen_v") of
        true -> case al_truthy(xav_amir_half_ok_p(St, Imap, Idx)) of
            true -> "";
            false -> "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        end;
        false -> case (not ((Lbl =:= unknown) orelse (is_list(Lbl) andalso al_truthy(xav_amir_env_reader_p(Lbl, RtTbls))))) of
            true -> "";
            false -> case ((Lbl =:= FnName) andalso al_truthy(xav_cfe_en_p(al_at(St, 17)))) of
                true -> "";
                false -> ("function " ++ case is_list(Lbl) of
    true -> Lbl;
    false -> "<indirect entry>"
end ++ " reads r10 as its closure environment but is entered " ++ xav_amir_env_entry_why(St, (Lbl =:= FnName)))
            end
        end
    end.

%% Why state `st` may not enter a function that reads r10 on entry (xav-amir-cfi-env-err; `self-p` a self transfer,
%% the edge back into its entry block included): the existing guard and static-record reasons first, then the
%% identity reason (another closure, even a guarded one, may hold fewer captured slots than the body reads).
% local
% -spec xav_amir_env_entry_why(xai_amir_st(), boolean()) -> string().
xav_amir_env_entry_why(St, SelfP) ->
    case (not al_truthy(xav_cfi_has_p(al_at(St, 15), 0, 10))) of
        true -> "with an r10 that is not a guarded closure";
        false -> case al_truthy(xav_cfi_has_p(al_at(St, 14), 16, 10)) of
            true -> "with a static closure record in r10 (no captured slots)";
            false -> case al_truthy(SelfP) of
                true -> "again with an r10 other than its unmodified entry closure";
                false -> "directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
            end
        end
    end.

%% Immediate the last same-block write of GPR `r` before `imap[i]` stored (`mov r, imm`, or a zeroing `xor` / `sub r,
%% r`; scanning back at most `rem` instructions), or nil when a label, call, any other write or the limit comes first.
% local
% -spec xav_amir_const_src(xai_inst_vec(), integer(), integer(), integer()) -> any().
xav_amir_const_src(Imap, I, R, Rem) ->
    case ((I < 0) orelse (Rem < 0)) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Op =:= 9) orelse (Op =:= 59)) of
                true -> nil;
                false -> case ((xav_gpr_write_superset(Ins) band xav_bit(R)) =:= 0) of
                    true -> xav_amir_const_src(Imap, al_wrap((I - 1)), R, al_wrap((Rem - 1)));
                    false -> case ((Op =:= 4) andalso (xav_i1(Ins) =:= R) andalso al_truthy(fixnump(xav_i2(Ins)))) of
                        true -> xav_i2(Ins);
                        false -> case (((Op =:= 24) orelse (Op =:= 27) orelse (Op =:= 163)) andalso
                            (xav_i1(Ins) =:= R) andalso
                            (xav_i2(Ins) =:= R)) of
                            true -> 0;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Number of SysV argument registers (rdi, rsi, rdx, rcx, r8, r9 in order) up to the last one GPR mask `m` holds: the
%% arity a closure body with live-on-entry mask `m` must declare.
% -spec xav_amir_arity_need(integer()) -> integer().
xav_amir_arity_need(M) ->
    case (not ((M band 512) =:= 0)) of
        true -> 6;
        false -> case (not ((M band 256) =:= 0)) of
            true -> 5;
            false -> case (not ((M band 2) =:= 0)) of
                true -> 4;
                false -> case (not ((M band 4) =:= 0)) of
                    true -> 3;
                    false -> case (not ((M band 64) =:= 0)) of
                        true -> 2;
                        false -> case (not ((M band 128) =:= 0)) of
                            true -> 1;
                            false -> 0
                        end
                    end
                end
            end
        end
    end.

%% Capture-count and arity check of a transfer to rt_alloc_clo at `idx` of `imap` from state `st`: the closure body it
%% allocates for (the same-block lea-rip of rdi, xav-amir-lrip-src) reads `k` captured slots of its environment (rt-tbls
%% slot 12, xav-amir-env-extents; 0 when it reads none), so `nenv` in rdx must be a same-block constant of at least `k`
%% (xav-amir-const-src); and it reads the argument registers of its live-on-entry mask (rt-tbls slot 7), so the arity
%% in rsi must be a same-block constant covering them (a negative one never passes an arity guard): a guarded closure
%% call trusts the arity word for the registers it passes (xav-amir-clo-arity-mask). An rdi that is no exact entry
%% address is xav-amir-cfi-sink-err's to refuse; an unresolved one, an unbounded extent and a body the dump does not
%% define (but in Tier A another unit's export) fail closed.
% local
% -spec xav_amir_alloc_clo_err(xai_amir_st(), xai_inst_vec(), integer(), any()) -> string().
xav_amir_alloc_clo_err(St, Imap, Idx, RtTbls) ->
    case (not al_truthy(xav_cfi_has_p(al_at(St, 14), 32, 7))) of
        true -> "";
        false ->
            Lbl = xav_amir_lrip_src(Imap, al_wrap((Idx - 1)), 7, 64),
            Ext = xav_rt_tbl(RtTbls, 12, #{}),
            Amap = xav_rt_tbl(RtTbls, 7, #{}),
            K = case (not is_list(Lbl)) of
                true -> 0;
                false -> case maps:is_key(Lbl, Ext) of
                    true -> maps:get(Lbl, Ext, nil);
                    false -> 0
                end
            end,
            Need = case (is_list(Lbl) andalso maps:is_key(Lbl, Amap)) of
                true -> xav_amir_arity_need(maps:get(Lbl, Amap, nil));
                false -> 0
            end,
            Arity = case (Need > 0) of
                true -> xav_amir_const_src(Imap, al_wrap((Idx - 1)), 6, 64);
                false -> 0
            end,
            Nenv = case (K > 0) of
                true -> xav_amir_const_src(Imap, al_wrap((Idx - 1)), 2, 64);
                false -> 0
            end,
            case (not is_list(Lbl)) of
                true -> "rt_alloc_clo code pointer rdi is not a same-block lea-rip of a function entry";
                false -> case ((not maps:is_key(Lbl, Amap)) andalso
                    (al_truthy(xav_rt_strict_unpriv_p(RtTbls)) orelse al_truthy(xav_amir_fn_same_unit_p(Lbl)))) of
                    true -> ("rt_alloc_clo of " ++ Lbl ++ ", a closure body this dump does not define (its captured slots are unknown)");
                    false -> case ((Need > 0) andalso
                        ((not al_truthy(fixnump(Arity))) orelse ((Arity >= 0) andalso (Arity < Need)))) of
                        true -> ("rt_alloc_clo of " ++ Lbl ++ " declares arity " ++ case al_truthy(fixnump(Arity)) of
    true -> al_str(Arity);
    false -> "<no same-block constant>"
end ++ " in rsi, but its body reads " ++ al_str(Need) ++ " argument registers");
                        false -> case (K =:= 0) of
                            true -> "";
                            false -> case (K >= xav_env_unbounded()) of
                                true -> ("rt_alloc_clo of " ++ Lbl ++ ", whose closure environment escapes or is read at an unknown offset");
                                false -> case (not al_truthy(fixnump(Nenv))) of
                                    true -> ("rt_alloc_clo of " ++ Lbl ++ " (its body reads " ++ al_str(K) ++ " captured slots) with no same-block constant nenv in rdx");
                                    false -> case (Nenv < K) of
                                        true -> ("rt_alloc_clo of " ++ Lbl ++ " allocates " ++ al_str(Nenv) ++ " captured slots, but its body reads " ++ al_str(K));
                                        false -> ""
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when local label `lbl` of `imap` starts a block whose first instruction calls or jumps to rt_sandbox_fuel_err:
%% the cold fuel-exhaustion stub of a framed loop-header tick (xa-be-x64-emit-sb-fuel-loop).
% local
% -spec xav_amir_fuel_stub_p(xai_inst_vec(), any(), integer(), integer()) -> boolean().
xav_amir_fuel_stub_p(Imap, Lbl, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_at(Imap, I),
            ((al_car(Ins) =:= 0) andalso (xav_lbl_key(xav_i1(Ins)) =:= xav_lbl_key(Lbl)))
        end) of
            true -> J = xav_amir_skip_lbl_idx(Imap, al_wrap((I + 1)), N),
            case (J < N) of
                true ->
                    begin
                        Nx = al_at(Imap, J),
                        (((al_car(Nx) =:= 9) orelse (al_car(Nx) =:= 7)) andalso (xav_i1(Nx) =:= "rt_sandbox_fuel_err"))
                    end;
                false -> nil
            end;
            false -> xav_amir_fuel_stub_p(Imap, Lbl, al_wrap((I + 1)), N)
        end
    end.

%% First index at or after `i` (below `n`) of `imap` that is no label pseudo-instruction.
% local
% -spec xav_amir_skip_lbl_idx(xai_inst_vec(), integer(), integer()) -> integer().
xav_amir_skip_lbl_idx(Imap, I, N) ->
    case ((I < N) andalso (al_car(al_at(Imap, I)) =:= 0)) of
        true -> xav_amir_skip_lbl_idx(Imap, al_wrap((I + 1)), N);
        false -> I
    end.

%% Fuel tick shape check of the fuel store `ins` = `(71 328 r)` at `idx`: "" when the instruction before it is the
%% `sub r, imm` that produced r (its flags reach the check) and the one after it is `jl` to rt_sandbox_fuel_err or to
%% a cold stub calling it (xav-amir-fuel-stub-p), the compiler fuel tick; else why not. Without that trap a guest could
%% keep storing smaller budgets past zero until the signed 64-bit fuel wraps around to a huge positive value.
% -spec xav_amir_fuel_tick_err(list(), xai_inst_vec(), integer()) -> string().
xav_amir_fuel_tick_err(Ins, Imap, Idx) ->
    N = al_len(Imap),
    R = xav_i2(Ins),
    Pv = case (Idx > 0) of
        true -> al_at(Imap, al_wrap((Idx - 1)));
        false -> [-1]
    end,
    Nx = case (al_wrap((Idx + 1)) < N) of
        true -> al_at(Imap, al_wrap((Idx + 1)));
        false -> [-1]
    end,
    Tgt = case (al_car(Nx) =:= 5) of
        true -> xav_i2(Nx);
        false -> nil
    end,
    case (not ((al_car(Pv) =:= 12) andalso (xav_i1(Pv) =:= R))) of
        true -> "sandbox fuel gs:[328] store not directly after the subtraction of its fuel tick";
        false -> case (not ((al_car(Nx) =:= 5) andalso
            (xav_i1(Nx) =:= "l") andalso
            ((Tgt =:= "rt_sandbox_fuel_err") orelse al_truthy(xav_amir_fuel_stub_p(Imap, Tgt, 0, N))))) of
            true -> "sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick";
            false -> ""
        end
    end.

%% Why some edge of `edges` into the entry block 0 of a function that reads r10 on entry may not re-enter its body
%% (`need` bit 2, xav-amir-verify-fn), or "": every such edge must still carry the unmodified entry closure in r10
%% (EN, xav-cfe-en-p), since a jump back re-enters the body with that environment (xav-amir-cfi-env-err).
% -spec xav_amir_entry_edges_err(xai_edge_list()) -> string().
xav_amir_entry_edges_err(Edges) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> "";
        false -> case ((al_car(al_car(Edges)) =:= 0) andalso
            (not al_truthy(xav_cfe_en_p(al_at(al_cdr(al_car(Edges)), 17))))) of
            true -> St = al_cdr(al_car(Edges)),
            ("jump back to the entry of a function that reads r10 as its closure environment with an r10 " ++ case ((not al_truthy(xav_cfi_has_p(al_at(St, 15), 0, 10))) orelse
    al_truthy(xav_cfi_has_p(al_at(St, 14), 16, 10))) of
    true -> "that is not a guarded closure (or is a static closure record)";
    false -> "other than its unmodified entry closure"
end);
            false -> xav_amir_entry_edges_err(al_cdr(Edges))
        end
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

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

