% [Alien pure view (erlang) | 226 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_amir_top_entry_lbl_p/1, xav_env_ext_entry_p/1, xav_env_ext_call_p/1, xav_a64_fn_lbl_ok_p/2, xav_env_ungrounded/2, xav_sclo_lbl_p/1, xav_sclo_code_lbls/1, xav_sclo_err/5, xav_sclo_roots/7, xav_amir_compute_interproc/3, xav_env_unbounded/0, xav_env_a_clo_use/5, xav_a64_env_extents/3, xav_a64_blk_reg_src/5, xav_a64_arena_uw_bracket_p/3, xav_a64_cg_order_callers/2, xav_a64_arg_masks/1, xav_a64_alloc_roots_with_am/6, xav_a64_alloc_roots/5, xav_a64_alloc_roots_am/5, xav_a64_arg_mask_for/2, xav_amir_fn_same_unit_p/1, xav_a64_env_cfgs/3, xav_a64_env_roots/3, xav_a64_env_fix_rounds/4, xav_amir_compute_ipra/3, xav_a64_tc_wr_overlap_p/2, xav_a64_tcf_has_sa_p/1, xav_a64_sa_sink_msg/4, xav_a64_tcf_clr_ovr/1, xav_a64_sa_tr_or/2, xav_a64_tcf_hits_rd_p/2, xav_a64_p_get/7, xav_a64_p_put_w/3, xav_a64_p_set/8, xav_a64_p_read_mask/8, xav_a64_p_set_mask/8, xav_a64_fp_get/4, xav_a64_fp_read_mask/5, xav_a64_fp_set/5, xav_a64_fp_set_mask/5, xav_a64_fp_caller_union/3, xav_a64_sa_apply_dep/5, xav_a64_sa_stk_read/4, xav_a64_sa_stk_all/2, xav_a64_sa_stk_put/3, xav_a64_sa_stk_join/2, xav_a64_sa_stk_eq_p/2, xav_a64_sa_acc_gpr/5, xav_a64_sa_acc_fp/5, xav_a64_sa_tc_out/1, xav_a64_sa_tc_rd_bit/2, xav_a64_sa_tc_arg_for/5, xav_a64_sa_tc_read_info/4, xav_a64_sa_tc_put/3, xav_a64_sa_tc_or_unk/2, xav_a64_sa_tc_join/2, xav_a64_sa_tc_eq_p/2, xav_a64_sa_errk_join/2, xav_a64_sa_step_x0k/3]).

%% SysV GPR argument mask for a fixed arity `n` (rdi, rsi, rdx, rcx, r8, r9 in order; 6 or more means all six).
% local
% -spec xav_amir_arity_mask(integer()) -> integer().
xav_amir_arity_mask(N) ->
    case N of
        0 -> 0;
        1 -> 128;
        2 -> 192;
        3 -> 196;
        4 -> 198;
        5 -> 454;
        _ -> 966
    end.

%% GPRs a direct `rt_*` call or jump reads as arguments (the registers xav-amir-call-prov-err checks), or 0 for a trap.
%% rt_tail_guard reads all nine it forwards (xav-amir-check-tg-regs): rdi..r9, the closure environment r10, the guard
%% code rax and the target address r11.
% local
% -spec xav_amir_rt_use_mask(string()) -> integer().
xav_amir_rt_use_mask(Tgt) ->
    case (Tgt =:= "rt_call_clo") of
        true -> 196;
        false -> case al_truthy(xav_rt_variadic_name_p(Tgt)) of
            true -> 192;
            false -> case (Tgt =:= "rt_unwind_return") of
                true -> 128;
                false -> case al_truthy(xav_trap_label_p(Tgt)) of
                    true -> 0;
                    false -> case (Tgt =:= "rt_tail_guard") of
                        true -> 4039;
                        false -> case (Tgt =:= "rt_tail_guard_chk") of
                            true -> 2049;
                            false -> case (Tgt =:= "rt_x64_wr_slow") of
                                true -> 1024;
                                false -> case (Tgt =:= "rt_alloc_clo") of
                                    true -> 198;
                                    false -> xav_amir_arity_mask(xav_amir_rt_arity(Tgt))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Locate the `lea-rip r11, lbl` target of a `rt_tail_guard` transfer within the preceding `rem` instructions of
%% the same straight-line code, or nil.
% local
% -spec xav_amir_tg_target(xai_inst_vec(), integer(), integer()) -> any().
xav_amir_tg_target(Imap, I, Rem) ->
    case ((I < 0) orelse (Rem < 0)) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 15) andalso (xav_i1(Ins) =:= 11) andalso is_list(xav_i2(Ins))) of
                true -> xav_i2(Ins);
                false -> case ((Op =:= 0) orelse (Op =:= 9) orelse (Op =:= 59)) of
                    true -> nil;
                    false -> case (not ((xav_gpr_write_superset(Ins) band 2048) =:= 0)) of
                        true -> nil;
                        false -> xav_amir_tg_target(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)))
                    end
                end
            end
    end.

%% Proven SysV argument mask of the dynamic closure dispatch through `treg` at `i + 1`: scanning backward within
%% straight-line code, `treg` must be last written by the code-pointer load `(2 treg clo 4)`, and `clo` (followed back
%% through plain `mov` copies, never otherwise rewritten) must have passed the exact arity guard
%% `(2 r clo 12) (10 r K) (5|6 "ne" ...)` whose fallthrough reaches the dispatch, proving `K` (0..6) arguments. The
%% guard may also test a register copied to or from `clo` before it (xav-amir-clo-chk-scan), across a label the scanned
%% path alone enters (xav-amir-lbl-pred-idx), or via the frame slot `clo` was reloaded from (xav-amir-clo-slot-scan).
%% Anything else (no guard, no branch, another register, a call, or a label another path may enter on the way) fails
%% closed to all six (966).
% local
% -spec xav_amir_clo_arity_mask(xai_inst_vec(), integer(), integer()) -> integer().
xav_amir_clo_arity_mask(Imap, I, Treg) ->
    xav_amir_clo_tgt_scan(Imap, I, 24, Treg).

%% Find the code-pointer load `(2 treg clo 4)` that last wrote `treg`, then look for `clo`'s arity guard.
% local
% -spec xav_amir_clo_tgt_scan(xai_inst_vec(), integer(), integer(), integer()) -> integer().
xav_amir_clo_tgt_scan(Imap, I, Rem, Treg) ->
    case ((I < 0) orelse (Rem < 0)) of
        true -> 966;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Op =:= 9) orelse (Op =:= 59)) of
                true -> 966;
                false -> case ((xav_gpr_write_superset(Ins) band xav_bitm(Treg)) =:= 0) of
                    true -> xav_amir_clo_tgt_scan(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), Treg);
                    false -> case ((Op =:= 2) andalso
                        (xav_i1(Ins) =:= Treg) andalso
                        (xav_i3(Ins) =:= 4) andalso
                        al_truthy(fixnump(xav_i2(Ins))) andalso
                        (not (xav_i2(Ins) =:= Treg))) of
                        true -> xav_amir_clo_chk_scan(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), 2, xav_i2(Ins), -1, 0);
                        false -> 966
                    end
                end
            end
    end.

%% The exact arity guard `(2 r x 12) (10 r K) (5|6 "ne" ...)` ending at `i`: `(x . K)`, `x` the closure register whose
%% arity field is tested and `K` its proven argument count (0..6), or nil. Callers check the loaded `r` themselves.
% local
% -spec xav_amir_clo_guard_at(xai_inst_vec(), integer()) -> any().
xav_amir_clo_guard_at(Imap, I) ->
    Ins = al_at(Imap, I),
    case ((I >= 2) andalso
        ((al_car(Ins) =:= 5) orelse (al_car(Ins) =:= 6)) andalso
        (xav_i1(Ins) =:= "ne")) of
        true ->
            Cmp = al_at(Imap, al_wrap((I - 1))),
            Ld = al_at(Imap, al_wrap((I - 2))),
            case ((al_car(Cmp) =:= 10) andalso
                (al_car(Ld) =:= 2) andalso
                (xav_i1(Cmp) =:= xav_i1(Ld)) andalso
                (xav_i3(Ld) =:= 12) andalso
                al_truthy(fixnump(xav_i2(Ld))) andalso
                al_truthy(fixnump(xav_i2(Cmp))) andalso
                (xav_i2(Cmp) >= 0) andalso
                (xav_i2(Cmp) =< 6)) of
                true -> al_cons(xav_i2(Ld), xav_i2(Cmp));
                false -> nil
            end;
        false -> nil
    end.

%% True when `ins` never continues at the next instruction: a jmp, ret, jmp-r or call of a non-returning trap (the
%% transfers xav-block-succs gives no fallthrough edge).
% local
% -spec xav_amir_no_fall_p(list()) -> boolean().
xav_amir_no_fall_p(Ins) ->
    Op = al_car(Ins),
    case (Op =:= 7) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= 8) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= 21) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= 60) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= 9) of true -> xav_trap_label_p(xav_i1(Ins)); false -> nil end
                            end
                    end
            end
    end.

%% Number of operands in `xs` that may name the numeric label `lbl`: a number equal to it, its key string `key` (which
%% xav-lbl-key resolves to the same label), or a nested list.
% local
% -spec xav_amir_lbl_opnd_refs(list(), integer(), string(), integer()) -> integer().
xav_amir_lbl_opnd_refs(Xs, Lbl, Key, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Xs)) orelse
            (is_number(al_car(Xs)) andalso (al_car(Xs) == Lbl)) orelse
            (al_car(Xs) =:= Key)) of
            true -> xav_amir_lbl_opnd_refs(al_cdr(Xs), Lbl, Key, al_wrap((Acc + 1)));
            false -> xav_amir_lbl_opnd_refs(al_cdr(Xs), Lbl, Key, Acc)
        end
    end.

%% References to the numeric label `lbl` (key `key`, defined at `def-i`) in `imap[j..n)`: `(values count branch-idx
%% jmp-r-p)`, with every operand outside the definition that may name it counted (xav-amir-lbl-opnd-refs), `branch-idx`
%% a direct jcc or jmp targeting the number itself (-1 when none), and `jmp-r-p` true once the function has an
%% indirect jump (whose jump-table metadata may name `lbl`). It stops early at a second reference or an indirect jump.
% local
% -spec xav_amir_lbl_refs(xai_inst_vec(), integer(), integer(), integer(), integer(), string(), integer(), integer(), boolean()) -> {integer(), integer(), boolean()}.
xav_amir_lbl_refs(Imap, J, N, DefI, Lbl, Key, Cnt, Bi, Jr) ->
    case ((J >= N) orelse al_truthy(Jr) orelse (Cnt > 1)) of
        true -> {values, Cnt, Bi, Jr};
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            K = case (J =:= DefI) of
                true -> 0;
                false -> xav_amir_lbl_opnd_refs(al_cdr(Ins), Lbl, Key, 0)
            end,
            Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                true -> xav_i2(Ins);
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> xav_i1(Ins);
                    false -> nil
                end
            end,
            xav_amir_lbl_refs(
                Imap,
                al_wrap((J + 1)),
                N,
                DefI,
                Lbl,
                Key,
                al_wrap((Cnt + K)),
                case ((K =:= 1) andalso (Tgt =:= Lbl)) of
                    true -> J;
                    false -> Bi
                end,
                (Op =:= 60)
            )
    end.

%% Largest function, in MIR instructions, whose labels a closure scan may cross: each crossing rescans the whole
%% function (xav-amir-lbl-refs), so larger functions keep the fail-closed mask instead of a quadratic cost.
% local
% -spec xav_amir_lbl_cross_max() -> integer().
xav_amir_lbl_cross_max() ->
    4096.

%% Index a backward closure scan continues at from the numeric label `(0 L)` at `i`, when the scanned path is the only
%% one into it: `i - 1` when nothing names L and the previous instruction falls into it, or `p - 1` when the only
%% reference is the direct jcc or jmp at `p` (its taken edge reaches L, so a guard ending at `p` proves nothing) and the
%% previous instruction never falls through (xav-amir-no-fall-p). Any other reference (a second branch, a catch
%% handler's lea-rip, a data word), an indirect jump anywhere in the function, a string label or a function longer
%% than xav-amir-lbl-cross-max gives -1.
% local
% -spec xav_amir_lbl_pred_idx(xai_inst_vec(), integer()) -> integer().
xav_amir_lbl_pred_idx(Imap, I) ->
    Lbl = xav_i1(al_at(Imap, I)),
    case ((I < 1) orelse (not al_truthy(fixnump(Lbl))) orelse (al_len(Imap) > xav_amir_lbl_cross_max())) of
        true -> -1;
        false ->
            {values, Cnt, Bi, Jr} = xav_amir_lbl_refs(Imap, 0, al_len(Imap), I, Lbl, xav_lbl_key(Lbl), 0, -1, nil),
            Nofall = xav_amir_no_fall_p(al_at(Imap, al_wrap((I - 1)))),
            case al_truthy(Jr) of
                true -> -1;
                false -> case ((Cnt =:= 0) andalso (not al_truthy(Nofall))) of
                    true -> al_wrap((I - 1));
                    false -> case ((Cnt =:= 1) andalso (Bi >= 1) andalso al_truthy(Nofall)) of
                        true -> al_wrap((Bi - 1));
                        false -> -1
                    end
                end
            end
    end.

%% Look backward for the arity guard of closure register `clo`, following plain `mov clo, src` copies to `src`; any
%% other write to `clo` or a call fails closed (966), and so does a label unless the scanned path is the only one into
%% it (xav-amir-lbl-pred-idx; at most `nx` more labels). A guard on another register `x` stays pending (`px` with
%% arity `pk`; `px` -1 when none) and proves `pk` when the nearest earlier write to `clo` or `x` is the copy
%% `mov clo, x` or `mov x, clo`, so `x` held the closure at the guard (any other write to `x` drops it). A reload
%% `(2 clo 5 off)` from a frame slot continues with that slot's guards (xav-amir-clo-slot-scan).
% local
% -spec xav_amir_clo_chk_scan(xai_inst_vec(), integer(), integer(), integer(), integer(), integer(), integer()) -> integer().
xav_amir_clo_chk_scan(Imap, I, Rem, Nx, Clo, Px, Pk) ->
    case ((I < 2) orelse (Rem < 0)) of
        true -> 966;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            W = xav_gpr_write_superset(Ins),
            G = xav_amir_clo_guard_at(Imap, I),
            case (Op =:= 0) of
                true -> P = case (Nx > 0) of
                    true -> xav_amir_lbl_pred_idx(Imap, I);
                    false -> -1
                end,
                case (P < 0) of
                    true -> 966;
                    false -> xav_amir_clo_chk_scan(Imap, P, al_wrap((Rem - 1)), al_wrap((Nx - 1)), Clo, Px, Pk)
                end;
                false -> case ((Op =:= 9) orelse (Op =:= 59)) of
                    true -> 966;
                    false -> case ((Px >= 0) andalso
                        (Op =:= 1) andalso
                        (((xav_i1(Ins) =:= Clo) andalso (xav_i2(Ins) =:= Px)) orelse
                            ((xav_i1(Ins) =:= Px) andalso (xav_i2(Ins) =:= Clo)))) of
                        true -> xav_amir_arity_mask(Pk);
                        false -> case ((is_list(G) andalso G =/= []) andalso
                            (al_car(G) =:= Clo) andalso
                            (not (xav_i1(al_at(Imap, al_wrap((I - 2)))) =:= Clo))) of
                            true -> xav_amir_arity_mask(al_cdr(G));
                            false -> case ((is_list(G) andalso G =/= []) andalso
                                (not (al_car(G) =:= Clo)) andalso
                                (not (xav_i1(al_at(Imap, al_wrap((I - 2)))) =:= Clo))) of
                                true -> xav_amir_clo_chk_scan(Imap, al_wrap((I - 3)), al_wrap((Rem - 3)), Nx, Clo, al_car(G), al_cdr(G));
                                false -> case ((W band xav_bitm(Clo)) =:= 0) of
                                    true -> xav_amir_clo_chk_scan(
                                        Imap,
                                        al_wrap((I - 1)),
                                        al_wrap((Rem - 1)),
                                        Nx,
                                        Clo,
                                        case ((Px >= 0) andalso (not ((W band xav_bitm(Px)) =:= 0))) of
                                            true -> -1;
                                            false -> Px
                                        end,
                                        Pk
                                    );
                                    false -> case ((Op =:= 1) andalso (xav_i1(Ins) =:= Clo) andalso al_truthy(fixnump(xav_i2(Ins)))) of
                                        true -> xav_amir_clo_chk_scan(
                                            Imap,
                                            al_wrap((I - 1)),
                                            al_wrap((Rem - 1)),
                                            Nx,
                                            xav_i2(Ins),
                                            case (xav_i2(Ins) =:= Px) of
                                                true -> -1;
                                                false -> Px
                                            end,
                                            Pk
                                        );
                                        false -> case ((Op =:= 2) andalso
                                            (xav_i1(Ins) =:= Clo) andalso
                                            (xav_i2(Ins) =:= 5) andalso
                                            al_truthy(fixnump(xav_i3(Ins)))) of
                                            true -> xav_amir_clo_slot_scan(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), xav_i3(Ins), -1, 0);
                                            false -> 966
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when `ins` may write the 8-byte frame slot `[rbp + off]`: a store to an overlapping rbp offset, any store
%% through another base or a SIB address (a frame address can escape into a register), a `push r` or `push imm`
%% (xav-amir-mem-info classes neither as a store, and after a `pop` or an rsp adjustment `[rsp - 8]` may be the slot),
%% a string move or syscall, or any write to rbp, which moves the slot (MIR rejects such writes on its own). A call
%% writes its return address below rsp: it writes every GPR in xav-gpr-write-superset, rbp included.
% local
% -spec xav_amir_may_write_slot_p(list(), integer()) -> boolean().
xav_amir_may_write_slot_p(Ins, Off) ->
    Op = al_car(Ins),
    case (Op =:= 18) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= 20) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= 53) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= 54) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= 55) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Op =:= 243) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Op =:= 244) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Op =:= 72) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Op =:= 73) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Op =:= 74) of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (not ((xav_gpr_write_superset(Ins) band 32) =:= 0)) of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            begin
                                                                                                {values, Mk, B, D, W} = xav_amir_mem_info(Ins),
                                                                                                ((Mk =:= 7) orelse
                                                                                                    (((Mk =:= 3) orelse (Mk =:= 4) orelse (Mk =:= 5)) andalso
                                                                                                        ((not (B =:= 5)) orelse
                                                                                                            (not al_truthy(fixnump(D))) orelse
                                                                                                            (not al_truthy(fixnump(W))) orelse
                                                                                                            ((D < al_wrap((Off + 8))) andalso (Off < al_wrap((D + W)))))))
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

%% Look backward for the arity guard of the closure held in frame slot `[rbp + off]` while nothing between the guard
%% or save and the dispatch's reload may write the slot (xav-amir-may-write-slot-p); a call, label or non-fallthrough
%% transfer fails closed (966). Accepts a guard on a reload `(2 y 5 off)` of the same slot (directly or with
%% intervening non-clobbering instructions), a save-then-check pattern where `(3 5 off x)` saved `x` before an arity
%% guard on `x` (tracked as pending `px`/`pk`, killed on any write to `px`, and followed back through plain `mov`
%% copies), or a guard-then-save where `(3 5 off y)` is reached with no pending guard (handing off straight-line to
%% xav-amir-clo-chk-scan on `y`).
% local
% -spec xav_amir_clo_slot_scan(xai_inst_vec(), integer(), integer(), integer(), integer(), integer()) -> integer().
xav_amir_clo_slot_scan(Imap, I, Rem, Off, Px, Pk) ->
    case ((I < 0) orelse (Rem < 0) orelse ((Px < 0) andalso (I < 2))) of
        true -> 966;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            W = xav_gpr_write_superset(Ins),
            G = xav_amir_clo_guard_at(Imap, I),
            case ((Op =:= 0) orelse (Op =:= 9) orelse (Op =:= 59) orelse al_truthy(xav_amir_no_fall_p(Ins))) of
                true -> 966;
                false -> case ((Px >= 0) andalso
                    (((Op =:= 3) andalso
                            (xav_i1(Ins) =:= 5) andalso
                            (xav_i2(Ins) =:= Off) andalso
                            (xav_i3(Ins) =:= Px)) orelse
                        ((Op =:= 2) andalso
                            (xav_i1(Ins) =:= Px) andalso
                            (xav_i2(Ins) =:= 5) andalso
                            (xav_i3(Ins) =:= Off)))) of
                    true -> xav_amir_arity_mask(Pk);
                    false -> case ((is_list(G) andalso G =/= []) andalso
                        (not (al_car(G) =:= 5)) andalso
                        (not al_truthy(xav_amir_may_write_slot_p(al_at(Imap, al_wrap((I - 2))), Off)))) of
                        true -> case ((I >= 3) andalso
                            (al_car(al_at(Imap, al_wrap((I - 3)))) =:= 2) andalso
                            (xav_i1(al_at(Imap, al_wrap((I - 3)))) =:= al_car(G)) andalso
                            (xav_i2(al_at(Imap, al_wrap((I - 3)))) =:= 5) andalso
                            (xav_i3(al_at(Imap, al_wrap((I - 3)))) =:= Off)) of
                            true -> xav_amir_arity_mask(al_cdr(G));
                            false -> xav_amir_clo_slot_scan(Imap, al_wrap((I - 3)), al_wrap((Rem - 3)), Off, al_car(G), al_cdr(G))
                        end;
                        false -> case ((Px < 0) andalso
                            (Op =:= 3) andalso
                            (xav_i1(Ins) =:= 5) andalso
                            (xav_i2(Ins) =:= Off) andalso
                            al_truthy(fixnump(xav_i3(Ins))) andalso
                            (not (xav_i3(Ins) =:= 5))) of
                            true -> xav_amir_clo_chk_scan(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), 0, xav_i3(Ins), -1, 0);
                            false -> case al_truthy(xav_amir_may_write_slot_p(Ins, Off)) of
                                true -> 966;
                                false -> case ((Px >= 0) andalso
                                    (Op =:= 1) andalso
                                    (xav_i1(Ins) =:= Px) andalso
                                    al_truthy(fixnump(xav_i2(Ins))) andalso
                                    (not (xav_i2(Ins) =:= 5))) of
                                    true -> xav_amir_clo_slot_scan(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), Off, xav_i2(Ins), Pk);
                                    false -> xav_amir_clo_slot_scan(
                                        Imap,
                                        al_wrap((I - 1)),
                                        al_wrap((Rem - 1)),
                                        Off,
                                        case ((Px >= 0) andalso (not ((W band xav_bitm(Px)) =:= 0))) of
                                            true -> -1;
                                            false -> Px
                                        end,
                                        Pk
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when block `[idx, end)` is a trap-only leaf: it touches no memory and no stack (no load, store, lea, push,
%% pop or string move) and ends in a non-returning trap transfer, so frame spills feeding only it are dead.
% local
% -spec xav_amir_trap_leaf_blk_p(xai_inst_vec(), integer(), integer(), boolean()) -> boolean().
xav_amir_trap_leaf_blk_p(Imap, Idx, End, SawTrap) ->
    case (Idx >= End) of
        true -> SawTrap;
        false ->
            Ins = al_at(Imap, Idx),
            Op = al_car(Ins),
            case (((Op =:= 9) orelse (Op =:= 7) orelse (Op =:= 8)) andalso
                al_truthy(xav_trap_label_p(xav_i1(Ins)))) of
                true -> xav_amir_trap_leaf_blk_p(Imap, al_wrap((Idx + 1)), End, true);
                false -> case ((Op =:= 9) orelse
                    (Op =:= 59) orelse
                    (Op =:= 60) orelse
                    (Op =:= 21) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 14) orelse
                    (Op =:= 18) orelse
                    (Op =:= 19) orelse
                    (Op =:= 20) orelse
                    (Op =:= 53) orelse
                    (Op =:= 54) orelse
                    (Op =:= 55) orelse
                    (Op =:= 243) orelse
                    (Op =:= 244) orelse
                    (Op =:= 148)) of
                    true -> nil;
                    false -> case ((Op =:= 1) andalso ((xav_i2(Ins) =:= 4) orelse (xav_i2(Ins) =:= 5))) of
                        true -> nil;
                        false -> case al_truthy(begin
                            {values, Mk, _B, _D, _W} = xav_amir_mem_info(Ins),
                            (not (Mk =:= 0))
                        end) of
                            true -> nil;
                            false -> xav_amir_trap_leaf_blk_p(Imap, al_wrap((Idx + 1)), End, SawTrap)
                        end
                    end
                end
            end
    end.

%% Scan backward before a `ret` at `i + 1` within straight-line code for the explicit publication `(4 11 K)
%% (71 216 11)` or `(150 216 K)` plus a `(71 224 r)` marker with no intervening call, label, branch, syscall or
%% `(150 224 0)`: the proven count 2..4, or 1 when unproven. The count must come from the gs:[216] write closest to
%% the `ret`, so any other gs:[216] or gs:[224] immediate write, a second gs:[216] write, or an r11 rewrite between
%% `(4 11 K)` and `(71 216 11)` fails closed to 1.
% local
% -spec xav_amir_ret_mv_k_loop(xai_inst_vec(), integer(), integer(), boolean(), boolean(), integer()) -> integer().
xav_amir_ret_mv_k_loop(Imap, I, Rem, Has224, Saw216, K) ->
    case ((I < 0) orelse (Rem < 0) orelse (al_truthy(Has224) andalso (K >= 2))) of
        true ->
            case (al_truthy(Has224) andalso (K >= 2)) of
                true ->
                    case (K > 4) of
                        true -> 4;
                        false -> K
                    end;
                false -> 1
            end;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            GsOff = case ((Op =:= 71) orelse (Op =:= 150)) of
                true -> xav_i1(Ins);
                false -> -1
            end,
            case ((Op =:= 0) orelse
                (Op =:= 9) orelse
                (Op =:= 59) orelse
                (Op =:= 53) orelse
                (Op =:= 5) orelse
                (Op =:= 6) orelse
                (Op =:= 7) orelse
                (Op =:= 8) orelse
                (Op =:= 21) orelse
                (Op =:= 60)) of
                true -> 1;
                false -> case ((Op =:= 71) andalso (GsOff =:= 224)) of
                    true -> xav_amir_ret_mv_k_loop(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), true, Saw216, K);
                    false -> case (((Op =:= 150) andalso (GsOff =:= 224)) orelse
                        ((GsOff =:= 216) andalso (al_truthy(Saw216) orelse (K >= 2)))) of
                        true -> 1;
                        false -> case ((Op =:= 71) andalso (GsOff =:= 216)) of
                            true -> case (xav_i2(Ins) =:= 11) of
                                true -> xav_amir_ret_mv_k_loop(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), Has224, true, K);
                                false -> 1
                            end;
                            false -> case ((Op =:= 150) andalso (GsOff =:= 216)) of
                                true -> Iv = xav_i2(Ins),
                                case (al_truthy(fixnump(Iv)) andalso (Iv >= 2) andalso (Iv =< 8)) of
                                    true -> xav_amir_ret_mv_k_loop(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), Has224, nil, Iv);
                                    false -> 1
                                end;
                                false -> case (al_truthy(Saw216) andalso (Op =:= 4) andalso (xav_i1(Ins) =:= 11)) of
                                    true -> Iv_1 = xav_i2(Ins),
                                    case (al_truthy(fixnump(Iv_1)) andalso (Iv_1 >= 2) andalso (Iv_1 =< 8)) of
                                        true -> xav_amir_ret_mv_k_loop(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), Has224, nil, Iv_1);
                                        false -> 1
                                    end;
                                    false -> case (al_truthy(Saw216) andalso (not ((xav_gpr_write_superset(Ins) band 2048) =:= 0))) of
                                        true -> 1;
                                        false -> xav_amir_ret_mv_k_loop(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), Has224, Saw216, K)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Uses of a direct, conditional or indirect transfer `ins` at `idx` for xav-amir-blk-arg-sum:
%% `(values use-mask def-mask callee)`, `callee` a user target string whose live-on-entry mask also flows in, or nil.
% local
% -spec xav_amir_xfer_arg_use(xai_inst_vec(), list(), integer(), boolean()) -> {integer(), integer(), any()}.
xav_amir_xfer_arg_use(Imap, Ins, Idx, IsJtbl) ->
    Op = al_car(Ins),
    Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
        true -> xav_i2(Ins);
        false -> xav_i1(Ins)
    end,
    CallP = ((Op =:= 9) orelse (Op =:= 59)),
    case ((Op =:= 59) orelse (Op =:= 60)) of
        true -> {values, (xav_bitm(Tgt) bor case ((Op =:= 60) andalso al_truthy(IsJtbl)) of
    true -> 0;
    false -> (1024 bor xav_amir_clo_arity_mask(Imap, al_wrap((Idx - 1)), Tgt))
end), case al_truthy(CallP) of
    true -> 263;
    false -> 0
end, nil};
        false -> case (Tgt =:= "rt_tail_guard") of
            true -> Rtgt = xav_amir_tg_target(Imap, al_wrap((Idx - 1)), 12),
            case ((Rtgt =:= "rt_b_apply") orelse (Rtgt =:= "rt_b_funcall")) of
                true -> {values, 2241, 0, nil};
                false -> case (is_list(Rtgt) andalso (not al_truthy(string_eq_at(Rtgt, 0, "rt_")))) of
                    true -> {values, 2049, 0, Rtgt};
                    false -> {values, (3073 bor xav_amir_clo_arity_mask(Imap, al_wrap((Idx - 1)), 11)), 0, nil}
                end
            end;
            false -> case (is_list(Tgt) andalso al_truthy(string_eq_at(Tgt, 0, "rt_"))) of
                true -> {values, case ((not al_truthy(CallP)) andalso (Tgt =:= "rt_x64_wr_slow")) of
    true -> (1024 bor 263);
    false -> xav_amir_rt_use_mask(Tgt)
end, case (not al_truthy(CallP)) of
    true -> 0;
    false -> case (Tgt =:= "rt_x64_wr_slow") of
        true -> 1024;
        false -> case ((Tgt =:= "rt_b_funcall") orelse (Tgt =:= "rt_b_apply") orelse (Tgt =:= "rt_call_clo")) of
            true -> 263;
            false -> 1
        end
    end
end, nil};
                false -> case is_list(Tgt) of
                    true -> {values, 0, case al_truthy(CallP) of
    true -> 263;
    false -> 0
end, Tgt};
                    false -> {values, 966, case al_truthy(CallP) of
    true -> 263;
    false -> 0
end, nil}
                end
            end
        end
    end.

%% True when `imap[i..n)` is a pure x86-64 epilogue restore tail ending in `mov rsp, rbp; pop rbp; ret`.
% local
% -spec xav_amir_isr_epi_tail_p(xai_inst_vec(), integer(), integer()) -> boolean().
xav_amir_isr_epi_tail_p(Imap, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Ins =:= [1, 4, 5]) andalso
                (al_wrap((I + 2)) < N) andalso
                (al_at(Imap, al_wrap((I + 1))) =:= [19, 5]) andalso
                (al_at(Imap, al_wrap((I + 2))) =:= [21])) of
                true -> true;
                false -> case ((Op =:= 2) andalso (xav_i2(Ins) =:= 5)) of
                    true -> xav_amir_isr_epi_tail_p(Imap, al_wrap((I + 1)), N);
                    false -> nil
                end
            end
    end.

%% True when `imap[i..save-idx)` consists solely of contiguous prologue saves `(3 5 off r)` to negative slots distinct
%% from `slot`.
% local
% -spec xav_amir_isr_pro_saves_p(xai_inst_vec(), integer(), integer(), integer()) -> boolean().
xav_amir_isr_pro_saves_p(Imap, I, SaveIdx, Slot) ->
    case (I >= SaveIdx) of
        true -> true;
        false ->
            Ins = al_at(Imap, I),
            case (al_car(Ins) =:= 3) of
                true ->
                    case (xav_i1(Ins) =:= 5) of
                        true ->
                            case al_truthy(fixnump(xav_i2(Ins))) of
                                true ->
                                    case (xav_i2(Ins) =< -16) of
                                        true ->
                                            case (not (xav_i2(Ins) =:= Slot)) of
                                                true ->
                                                    xav_amir_isr_pro_saves_p(Imap, al_wrap((I + 1)), SaveIdx, Slot);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when `imap[0..save-idx)` matches the exact uncounted ISR prologue: entry label(s) `(0 lbl)`, `push rbp`,
%% `mov rbp, rsp`, `push tag`, `sub rsp, frame` covering `[rbp + slot]`, and contiguous prologue saves.
% local
% -spec xav_amir_isr_pro_ok_p(xai_inst_vec(), integer(), integer(), integer()) -> boolean().
xav_amir_isr_pro_ok_p(Imap, I, SaveIdx, Slot) ->
    case ((Slot > -16) orelse (not ((Slot band 7) =:= 0))) of
        true -> nil;
        false -> case ((I < SaveIdx) andalso (al_car(al_at(Imap, I)) =:= 0)) of
            true -> xav_amir_isr_pro_ok_p(Imap, al_wrap((I + 1)), SaveIdx, Slot);
            false -> case ((I =:= 0) orelse (al_wrap((SaveIdx - I)) < 4)) of
                true -> nil;
                false -> I0 = al_at(Imap, I),
                I1 = al_at(Imap, al_wrap((I + 1))),
                I2 = al_at(Imap, al_wrap((I + 2))),
                I3 = al_at(Imap, al_wrap((I + 3))),
                case (I0 =:= [18, 5]) of
                    true ->
                        case (I1 =:= [1, 5, 4]) of
                            true ->
                                case (al_car(I2) =:= 20) of
                                    true ->
                                        case al_truthy(fixnump(xav_i1(I2))) of
                                            true ->
                                                case (al_car(I3) =:= 12) of
                                                    true ->
                                                        case (xav_i1(I3) =:= 4) of
                                                            true ->
                                                                case al_truthy(fixnump(xav_i2(I3))) of
                                                                    true ->
                                                                        case (xav_i2(I3) >= al_wrap((al_wrap((0 - Slot)) - 8))) of
                                                                            true ->
                                                                                xav_amir_isr_pro_saves_p(Imap, al_wrap((I + 4)), SaveIdx, Slot);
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
                end
            end
        end
    end.

%% True when `op` is a modelled zero-GPR-mask x86-64 MIR op that touches neither `rsp`/`rbp` nor stack memory.
% local
% -spec xav_amir_isr_zero_rw_ok_p(integer()) -> boolean().
xav_amir_isr_zero_rw_ok_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 21; AlCase_1 =:= 46; AlCase_1 =:= 47; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 75; AlCase_1 =:= 105; AlCase_1 =:= 186; AlCase_1 =:= 191 -> true;
        _ -> nil
    end.

%% True when `imap[i..n)` after an exact ISR prologue save at `save-idx` never escapes `rbp` or aliases `[rbp + slot]`
%% via `rsp`, never runs stack/TLS/string/syscall/indirect/unmodelled ops, only accesses `[rbp + slot]` via epilogue
%% reloads into `reg`, and sees at least one such epilogue reload (`seen-reload`). Only sound for the 8 caller-saved
%% GPRs (mask 4038), never `rax`.
% local
% -spec xav_amir_isr_slot_ok_p(xai_inst_vec(), integer(), integer(), integer(), integer(), integer(), boolean()) -> boolean().
xav_amir_isr_slot_ok_p(Imap, I, N, SaveIdx, Slot, Reg, SeenReload) ->
    case (I >= N) of
        true -> SeenReload;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 70) orelse
                (Op =:= 71) orelse
                (Op =:= 150) orelse
                (Op =:= 18) orelse
                (Op =:= 20) orelse
                (Op =:= 53) orelse
                (Op =:= 54) orelse
                (Op =:= 55) orelse
                (Op =:= 243) orelse
                (Op =:= 244) orelse
                (Op =:= 59) orelse
                (Op =:= 60) orelse
                (Op =:= 103) orelse
                (Op =:= 104)) of
                true -> nil;
                false -> case (Op =:= 19) of
                    true -> case (Ins =:= [19, 5]) of
                        true ->
                            case (I > 0) of
                                true ->
                                    case (al_at(Imap, al_wrap((I - 1))) =:= [1, 4, 5]) of
                                        true ->
                                            case (al_wrap((I + 1)) < N) of
                                                true ->
                                                    case (al_at(Imap, al_wrap((I + 1))) =:= [21]) of
                                                        true ->
                                                            xav_amir_isr_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload);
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
                    false -> case (Ins =:= [1, 4, 5]) of
                        true -> case (al_wrap((I + 2)) < N) of
                            true ->
                                case (al_at(Imap, al_wrap((I + 1))) =:= [19, 5]) of
                                    true ->
                                        case (al_at(Imap, al_wrap((I + 2))) =:= [21]) of
                                            true ->
                                                xav_amir_isr_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case ((Op =:= 2) andalso (xav_i2(Ins) =:= 5) andalso al_truthy(fixnump(xav_i3(Ins)))) of
                            true -> O = xav_i3(Ins),
                            case ((O < al_wrap((Slot + 8))) andalso (al_wrap((O + 8)) > Slot)) of
                                true ->
                                    case (O =:= Slot) of
                                        true ->
                                            case (xav_i1(Ins) =:= Reg) of
                                                true ->
                                                    case al_truthy(xav_amir_isr_epi_tail_p(Imap, al_wrap((I + 1)), N)) of
                                                        true ->
                                                            xav_amir_isr_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, true);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> xav_amir_isr_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload)
                            end;
                            false -> case ((Op =:= 3) andalso (xav_i1(Ins) =:= 5) andalso al_truthy(fixnump(xav_i2(Ins)))) of
                                true -> O_1 = xav_i2(Ins),
                                case ((O_1 < al_wrap((Slot + 8))) andalso (al_wrap((O_1 + 8)) > Slot)) of
                                    true -> nil;
                                    false -> xav_amir_isr_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload)
                                end;
                                false -> case al_truthy(xav_amir_isr_zero_rw_ok_p(Op)) of
                                    true -> xav_amir_isr_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload);
                                    false -> {values, Rm, Wm, Xr, Xw} = xav_amir_rw_masks(Ins),
                                    case ((not (((Rm bor Wm) band 48) =:= 0)) orelse
                                        ((Rm =:= 0) andalso (Wm =:= 0) andalso (Xr =:= 0) andalso (Xw =:= 0))) of
                                        true -> nil;
                                        false -> xav_amir_isr_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when `imap[i]` (not the save at `si`) cannot observe the frame slot `[rbp + off]` that the save parks register
%% `r` in: it reads no rsp/rbp, or is an exact reload `(2 r 5 off)`, an 8-byte rbp load or store missing the slot whose
%% stored value is no frame register, a frame setup before the save, the epilogue pair `mov rsp, rbp; pop rbp` directly
%% followed by an exit (xav-amir-tsv-exit-p, so no instruction of the function runs on the caller's rbp), a push of
%% another register or an immediate, `sub rsp, imm` with `imm >= 0`, or the stack-guard compare. A lea or copy of
%% rsp/rbp, an rsp-based or other rbp access, any other pop or `mov rsp, rbp` (which may read the frame or let a push
%% land on the frame header), `add rsp` and string or system ops fail closed. So no frame address escapes, rsp never
%% climbs back into the frame, and an access through any other register (SIB forms included) misses the frame.
% local
% -spec xav_amir_tsv_ins_ok_p(xai_inst_vec(), integer(), integer(), integer(), integer(), xai_str_int_map()) -> boolean().
xav_amir_tsv_ins_ok_p(Imap, I, Si, Off, R, Lmap) ->
    Ins = al_at(Imap, I),
    Op = al_car(Ins),
    N = al_len(Imap),
    case ((Op =:= 53) orelse
        (Op =:= 54) orelse
        (Op =:= 55) orelse
        (Op =:= 243) orelse
        (Op =:= 244) orelse
        (Op =:= 72) orelse
        (Op =:= 73) orelse
        (Op =:= 74)) of
        true -> nil;
        false -> case (Ins =:= [1, 4, 5]) of
            true -> case (al_wrap((I + 2)) < N) of
                true ->
                    case (al_at(Imap, al_wrap((I + 1))) =:= [19, 5]) of
                        true ->
                            xav_amir_tsv_exit_p(al_at(Imap, al_wrap((I + 2))), Lmap);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (Ins =:= [19, 5]) of
                true -> case (I > 0) of
                    true ->
                        case (al_wrap((I + 1)) < N) of
                            true ->
                                case (al_at(Imap, al_wrap((I - 1))) =:= [1, 4, 5]) of
                                    true ->
                                        xav_amir_tsv_exit_p(al_at(Imap, al_wrap((I + 1))), Lmap);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (Op =:= 19) of
                    true -> nil;
                    false -> case ((Ins =:= [18, 5]) orelse (Ins =:= [1, 5, 4])) of
                        true -> (I < Si);
                        false -> case (Op =:= 18) of
                            true -> case al_truthy(fixnump(xav_i1(Ins))) of
                                true ->
                                    ((not (xav_i1(Ins) =:= 4)) andalso (not (xav_i1(Ins) =:= 5)));
                                false -> nil
                            end;
                            false -> case (Op =:= 20) of
                                true -> true;
                                false -> case ((Op =:= 12) andalso (xav_i1(Ins) =:= 4) andalso al_truthy(fixnump(xav_i2(Ins)))) of
                                    true -> (xav_i2(Ins) >= 0);
                                    false -> case ((Op =:= 22) andalso
                                        (xav_i1(Ins) =:= 4) andalso
                                        al_truthy(fixnump(xav_i2(Ins))) andalso
                                        (not (xav_i2(Ins) =:= 4)) andalso
                                        (not (xav_i2(Ins) =:= 5))) of
                                        true -> true;
                                        false -> case (((Op =:= 2) orelse (Op =:= 3) orelse (Op =:= 142)) andalso
                                            (xav_amir_tsv_mop(Op, 2, Ins) =:= 5) andalso
                                            al_truthy(fixnump(xav_amir_tsv_mop(Op, 3, Ins)))) of
                                            true -> O = xav_amir_tsv_mop(Op, 3, Ins),
                                            case ((Op =:= 2) andalso (xav_i1(Ins) =:= R) andalso (O =:= Off)) of
                                                true -> true;
                                                false -> case ((O < al_wrap((Off + 8))) andalso (Off < al_wrap((O + 8)))) of
                                                    true -> nil;
                                                    false -> case (Op =:= 2) of
                                                        true -> case al_truthy(fixnump(xav_i1(Ins))) of
                                                            true ->
                                                                ((not (xav_i1(Ins) =:= 4)) andalso (not (xav_i1(Ins) =:= 5)));
                                                            false -> nil
                                                        end;
                                                        false -> case (Op =:= 3) of
                                                            true -> case al_truthy(fixnump(xav_i3(Ins))) of
                                                                true ->
                                                                    ((not (xav_i3(Ins) =:= 4)) andalso (not (xav_i3(Ins) =:= 5)));
                                                                false -> nil
                                                            end;
                                                            false -> true
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> {values, Rm, Wm, _Xr, _Xw} = xav_amir_rw_masks(Ins),
                                            (((Rm bor Wm) band 48) =:= 0)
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

%% The base (`k = 2`) or offset (`k = 3`) operand of a load `(2 dst base off)` or a store `(3 base off src)` or
%% `(142 base off imm)`.
% local
% -spec xav_amir_tsv_mop(integer(), integer(), list()) -> any().
xav_amir_tsv_mop(Op, K, Ins) ->
    case (Op =:= 2) of
        true -> case (K =:= 2) of
            true -> xav_i2(Ins);
            false -> xav_i3(Ins)
        end;
        false -> case (K =:= 2) of
            true -> xav_i1(Ins);
            false -> xav_i2(Ins)
        end
    end.

%% True when every instruction of `imap[i..n)` but the save at `si` passes xav-amir-tsv-ins-ok-p.
% local
% -spec xav_amir_tsv_slot_ok_p(xai_inst_vec(), integer(), integer(), integer(), integer(), integer(), xai_str_int_map()) -> boolean().
xav_amir_tsv_slot_ok_p(Imap, I, N, Si, Off, R, Lmap) ->
    case (I >= N) of
        true -> true;
        false -> case ((I =:= Si) orelse al_truthy(xav_amir_tsv_ins_ok_p(Imap, I, Si, Off, R, Lmap))) of
            true -> xav_amir_tsv_slot_ok_p(Imap, al_wrap((I + 1)), N, Si, Off, R, Lmap);
            false -> nil
        end
    end.

%% True when `ins` leaves the function at once: `ret`, or a direct jump to a label this function does not define
%% (`lmap`, xav-amir-tsv-lbl-idx): a tail call, a runtime tail transfer or a trap.
% local
% -spec xav_amir_tsv_exit_p(list(), xai_str_int_map()) -> boolean().
xav_amir_tsv_exit_p(Ins, Lmap) ->
    ((Ins =:= [21]) orelse
        ((al_car(Ins) =:= 7) andalso
            is_list(xav_i1(Ins)) andalso
            (not maps:is_key(xav_lbl_key(xav_i1(Ins)), Lmap)))).

%% True when transfer `ins` may continue inside this function: a direct jump, conditional jump or call to one of its
%% own labels (`lmap`; a target that is no label name fails closed too), an indirect call or jump, or a jump table.
% local
% -spec xav_amir_tsv_local_xfer_p(list(), xai_str_int_map()) -> boolean().
xav_amir_tsv_local_xfer_p(Ins, Lmap) ->
    Op = al_car(Ins),
    Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
        true -> xav_i2(Ins);
        false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) of
            true -> xav_i1(Ins);
            false -> nil
        end
    end,
    case ((Op =:= 59) orelse (Op =:= 60)) of
        true -> true;
        false -> case (not ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9))) of
            true -> nil;
            false -> case (not (is_list(Tgt) orelse al_truthy(fixnump(Tgt)))) of
                true -> true;
                false -> maps:is_key(xav_lbl_key(Tgt), Lmap)
            end
        end
    end.

%% Index of the frame setup `mov rbp, rsp` that a temporary save at `si` relies on, or -1: the only `(1 5 4)` before
%% `si`, directly after `push rbp`, with no label between the entry and it and no transfer before it that may continue
%% inside the function (xav-amir-tsv-local-xfer-p). Every path then runs that setup before any later instruction, and
%% xav-amir-tsv-ins-ok-p keeps rbp fixed until an epilogue that leaves at once, so every instruction after it reads the
%% function's own frame; an exact reload counts only there (an unframed path would read the caller's frame instead).
% local
% -spec xav_amir_tsv_frame_idx(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer()) -> integer().
xav_amir_tsv_frame_idx(Imap, I, Si, Lmap, Fs) ->
    case (I >= Si) of
        true -> Fs;
        false ->
            Ins = al_at(Imap, I),
            case (Ins =:= [1, 5, 4]) of
                true -> case ((Fs < 0) andalso (I >= 2) andalso (al_at(Imap, al_wrap((I - 1))) =:= [18, 5])) of
                    true -> xav_amir_tsv_frame_idx(Imap, al_wrap((I + 1)), Si, Lmap, I);
                    false -> -1
                end;
                false -> case (Fs >= 0) of
                    true -> xav_amir_tsv_frame_idx(Imap, al_wrap((I + 1)), Si, Lmap, Fs);
                    false -> case ((al_car(Ins) =:= 0) orelse al_truthy(xav_amir_tsv_local_xfer_p(Ins, Lmap))) of
                        true -> -1;
                        false -> xav_amir_tsv_frame_idx(Imap, al_wrap((I + 1)), Si, Lmap, Fs)
                    end
                end
            end
    end.

%% The GC slot count a frame header value `v` (a push-i or `(142 5 -8 v)` immediate) makes a collection scan, folded into
%% `hi`: `v` itself in 1..65535 (rt_gc_run scans `[rbp - 8*(v+1), rbp - 8)`), 6 for a no-heap-regs header (its save
%% slots `[rbp - 8q]`, q 2..6, are what rt_restore_heap_regs reloads r12/r13 from), `hi` for any other value (no scan),
%% and -1 for an operand that is no fixnum.
% local
% -spec xav_amir_tsv_hdr_hi(any(), integer()) -> integer().
xav_amir_tsv_hdr_hi(V, Hi) ->
    case (not al_truthy(fixnump(V))) of
        true -> -1;
        false -> case ((V bsr 8) =:= 5921370) of
            true -> case (Hi > 6) of
                true -> Hi;
                false -> 6
            end;
            false -> case ((V > 0) andalso (V < 65536) andalso (V > Hi)) of
                true -> V;
                false -> Hi
            end
        end
    end.

%% True when the push-i at `i` may be a frame header push: no push lies between it and the nearest earlier label or
%% `mov rbp, rsp`. A framed path has rsp <= rbp, so after any push this push-i writes at or below `[rbp-16]`: the
%% per-function check takes only a push-i made with rsp = rbp as the header, refuses a register push there, and refuses
%% any later push onto `[rbp-8, rbp)`.
% local
% -spec xav_amir_tsv_hdr_pos_p(xai_inst_vec(), integer()) -> boolean().
xav_amir_tsv_hdr_pos_p(Imap, I) ->
    case (I < 1) of
        true -> true;
        false ->
            Ins = al_at(Imap, al_wrap((I - 1))),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Ins =:= [1, 5, 4])) of
                true -> true;
                false -> case ((Op =:= 18) orelse (Op =:= 20)) of
                    true -> nil;
                    false -> xav_amir_tsv_hdr_pos_p(Imap, al_wrap((I - 1)))
                end
            end
    end.

%% Largest GC slot count the frame header `[rbp-8]` of `imap[i..n)` may hold while a collection scans the frame, from
%% `hi` (the declared meta-ngc) up: every push-i that may be a header push (xav-amir-tsv-hdr-pos-p) and every
%% running-count store `(142 5 -8 c)` (xav-amir-tsv-hdr-hi). Any other store that may write the header bytes
%% `[rbp-8, rbp)` (a register store, a misaligned or partial count store) gives -1, so the scanned window is unbounded.
% local
% -spec xav_amir_tsv_gc_hi(xai_inst_vec(), integer(), integer(), integer()) -> integer().
xav_amir_tsv_gc_hi(Imap, I, N, Hi) ->
    case ((I >= N) orelse (Hi < 0)) of
        true -> Hi;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            xav_amir_tsv_gc_hi(
                Imap,
                al_wrap((I + 1)),
                N,
                case (Op =:= 20) of
                    true -> case al_truthy(xav_amir_tsv_hdr_pos_p(Imap, I)) of
                        true -> xav_amir_tsv_hdr_hi(xav_i1(Ins), Hi);
                        false -> Hi
                    end;
                    false -> case (not (((Op =:= 3) orelse (Op =:= 142)) andalso (xav_i1(Ins) =:= 5))) of
                        true -> Hi;
                        false -> case (not al_truthy(fixnump(xav_i2(Ins)))) of
                            true -> -1;
                            false -> case ((xav_i2(Ins) =< -16) orelse (xav_i2(Ins) >= 0)) of
                                true -> Hi;
                                false -> case ((Op =:= 142) andalso (xav_i2(Ins) =:= -8)) of
                                    true -> xav_amir_tsv_hdr_hi(xav_i3(Ins), Hi);
                                    false -> -1
                                end
                            end
                        end
                    end
                end
            )
    end.

%% True when direct `gs:` store `ins` (op 71 or 150) may write the multi-value count gs:[216] or marker gs:[224]: its
%% 8 bytes overlap gs:[216..232) or its offset is no fixnum, but the marker clear `(150 224 0)`.
% local
% -spec xav_amir_tsv_gs_mv_p(list()) -> boolean().
xav_amir_tsv_gs_mv_p(Ins) ->
    case ((al_car(Ins) =:= 71) orelse (al_car(Ins) =:= 150)) of
        true ->
            case (not (Ins =:= [150, 224, 0])) of
                true ->
                    begin
                        O = xav_i1(Ins),
                        ((not al_truthy(fixnump(O))) orelse ((O < 232) andalso (al_wrap((O + 8)) > 216)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `ins` loads the thread-context base gs:[0] (op 70 at offset 0, or at an offset that is no fixnum): the only
%% source of the exact TC pointer through which unprivileged code may store into gs:[216..264) (xav-tc-writable-p).
% local
% -spec xav_amir_tsv_tcb_p(list()) -> boolean().
xav_amir_tsv_tcb_p(Ins) ->
    case (al_car(Ins) =:= 70) of
        true ->
            begin
                O = xav_i2(Ins),
                ((not al_truthy(fixnump(O))) orelse (O =:= 0))
            end;
        false -> nil
    end.

%% Multi-value exposure of `imap[i..n)` for xav-amir-tsv-dead-p, folded into `acc`: bits 0..15 the registers besides
%% rax a `ret` may return, rdx/rcx/r8 (mask 262) when the function may write the multi-value count gs:[216] or marker
%% gs:[224] (a direct `gs:` store there, xav-amir-tsv-gs-mv-p, or a load of the TC base, xav-amir-tsv-tcb-p, through
%% which any store may reach `[tcb+216]`), since the per-function check of a published return (xav-amir-ret-prov-err)
%% trusts those registers as the values its caller reads; bit 16 (65536) when the function loads the TC base.
% local
% -spec xav_amir_tsv_ret_mask(xai_inst_vec(), integer(), integer(), integer()) -> integer().
xav_amir_tsv_ret_mask(Imap, I, N, Acc) ->
    case ((I >= N) orelse (Acc =:= 65798)) of
        true -> Acc;
        false ->
            Ins = al_at(Imap, I),
            xav_amir_tsv_ret_mask(
                Imap,
                al_wrap((I + 1)),
                N,
                case al_truthy(xav_amir_tsv_tcb_p(Ins)) of
                    true -> 65798;
                    false -> case al_truthy(xav_amir_tsv_gs_mv_p(Ins)) of
                        true -> (Acc bor 262);
                        false -> Acc
                    end
                end
            )
    end.

%% True when `ins` may store into the multi-value words gs:[216..232) of a function of multi-value exposure `rret`
%% (xav-amir-tsv-ret-mask): a direct `gs:` store there, or, when the function loads the TC base (bit 16), any memory
%% store whose base is not rsp or rbp (a TC pointer reaches `[tcb+216]` through a copy, an `add` or any register).
% local
% -spec xav_amir_tsv_mv_store_p(list(), integer()) -> boolean().
xav_amir_tsv_mv_store_p(Ins, Rret) ->
    case xav_amir_tsv_gs_mv_p(Ins) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not ((Rret band 65536) =:= 0)) of
                true ->
                    begin
                        {values, Mk, Base, _Disp, _W} = xav_amir_mem_info(Ins),
                        (((Mk =:= 3) orelse (Mk =:= 4) orelse (Mk =:= 5) orelse (Mk =:= 7)) andalso
                            (not (Base =:= 4)) andalso
                            (not (Base =:= 5)))
                    end;
                false -> nil
            end
    end.

%% Map of every local label key of `imap[i..n)` to its instruction index.
% local
% -spec xav_amir_tsv_lbl_idx(xai_inst_vec(), integer(), integer(), xai_str_int_map()) -> xai_str_int_map().
xav_amir_tsv_lbl_idx(Imap, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Imap, I),
            xav_amir_tsv_lbl_idx(
                Imap,
                al_wrap((I + 1)),
                N,
                case (al_car(Ins) =:= 0) of
                    true -> al_put(M, xav_lbl_key(xav_i1(Ins)), I);
                    false -> M
                end
            )
    end.

%% True when GPR bit `rb` is dead on every path from `i`: each path fully rewrites it (never cmov, setcc or another
%% partial write) or ends in `ud2`, a `ret` that returns no register of `rret` (xav-amir-tsv-ret-mask), or a runtime
%% tail transfer whose xav-amir-rt-use-mask omits it, before any read. A store that may write the multi-value count or
%% marker (xav-amir-tsv-mv-store-p) reads rdx/rcx/r8, a runtime call its argument mask and leaves `rb` as it was; a user
%% call or transfer, an indirect one, a jump table, any transfer to rt_unwind_return (which hands the unwind target the
%% multi-value registers too), an unknown label or running out of `fuel` fails closed. Labels already walked (`seen`)
%% count as covered, which closes loops. Returns `(values dead seen fuel)`.
% local
% -spec xav_amir_tsv_dead_p(xai_inst_vec(), integer(), xai_str_int_map(), integer(), integer(), integer(), xai_int_set(), integer()) -> {boolean(), xai_int_set(), integer()}.
xav_amir_tsv_dead_p(Imap, N, Lmap, Rb, Rret, I, Seen, Fuel) ->
    case ((I >= N) orelse (Fuel =< 0)) of
        true -> {values, nil, Seen, 0};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> case maps:is_key(I, Seen) of
                    true -> {values, true, Seen, Fuel};
                    false ->
                        xav_amir_tsv_dead_p(
                            Imap,
                            N,
                            Lmap,
                            Rb,
                            Rret,
                            al_wrap((I + 1)),
                            al_put(Seen, I, true),
                            al_wrap((Fuel - 1))
                        )
                end;
                false -> case (Op =:= 21) of
                    true -> {values, (((Rret band 65535) band Rb) =:= 0), Seen, Fuel};
                    false -> case (Op =:= 75) of
                        true -> {values, true, Seen, Fuel};
                        false -> case ((Op =:= 5) orelse (Op =:= 7) orelse (Op =:= 9)) of
                            true -> xav_amir_tsv_dead_xfer(Imap, N, Lmap, Rb, Rret, I, Ins, Op, Seen, Fuel);
                            false -> case ((Op =:= 6) orelse (Op =:= 8) orelse (Op =:= 59) orelse (Op =:= 60)) of
                                true -> {values, nil, Seen, Fuel};
                                false -> {values, Rm, Wm, _Xr, _Xw} = xav_amir_rw_masks(Ins),
                                Rm1 = case al_truthy(xav_amir_tsv_mv_store_p(Ins, Rret)) of
                                    true -> (Rm bor 262);
                                    false -> Rm
                                end,
                                case (not ((Rm1 band Rb) =:= 0)) of
                                    true -> {values, nil, Seen, Fuel};
                                    false -> case ((not ((Wm band Rb) =:= 0)) andalso
                                        (not ((Op =:= 76) orelse (Op =:= 140) orelse (Op =:= 78) orelse (Op =:= 139) orelse (Op =:= 53)))) of
                                        true -> {values, true, Seen, Fuel};
                                        false -> xav_amir_tsv_dead_p(Imap, N, Lmap, Rb, Rret, al_wrap((I + 1)), Seen, al_wrap((Fuel - 1)))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% xav-amir-tsv-dead-p step for a direct call `(9 tgt)`, jump `(7 tgt)` or conditional jump `(5 cc tgt)` at `i`.
% local
% -spec xav_amir_tsv_dead_xfer(xai_inst_vec(), integer(), xai_str_int_map(), integer(), integer(), integer(), list(), integer(), xai_int_set(), integer()) -> {boolean(), xai_int_set(), integer()}.
xav_amir_tsv_dead_xfer(Imap, N, Lmap, Rb, Rret, I, Ins, Op, Seen, Fuel) ->
    Tgt = case (Op =:= 5) of
        true -> xav_i2(Ins);
        false -> xav_i1(Ins)
    end,
    Li = case ((not (Op =:= 9)) andalso (is_list(Tgt) orelse al_truthy(fixnump(Tgt)))) of
        true -> al_map_get_or(Lmap, xav_lbl_key(Tgt), -1);
        false -> -1
    end,
    case ((Li >= 0) andalso (Op =:= 7)) of
        true -> xav_amir_tsv_dead_p(Imap, N, Lmap, Rb, Rret, Li, Seen, al_wrap((Fuel - 1)));
        false -> case (Li >= 0) of
            true -> {values, Ok, S2, F2} = xav_amir_tsv_dead_p(Imap, N, Lmap, Rb, Rret, Li, Seen, al_wrap((Fuel - 1))),
            case al_truthy(Ok) of
                true -> xav_amir_tsv_dead_p(Imap, N, Lmap, Rb, Rret, al_wrap((I + 1)), S2, F2);
                false -> {values, nil, S2, F2}
            end;
            false -> case (not (is_list(Tgt) andalso al_truthy(string_eq_at(Tgt, 0, "rt_")))) of
                true -> {values, nil, Seen, Fuel};
                false -> case (Tgt =:= "rt_unwind_return") of
                    true -> {values, nil, Seen, Fuel};
                    false -> case (not ((xav_amir_rt_use_mask(Tgt) band Rb) =:= 0)) of
                        true -> {values, nil, Seen, Fuel};
                        false -> case ((Op =:= 7) andalso (Tgt =:= "rt_x64_wr_slow")) of
                            true -> {values, nil, Seen, Fuel};
                            false -> case (Op =:= 7) of
                                true -> {values, true, Seen, Fuel};
                                false -> xav_amir_tsv_dead_p(Imap, N, Lmap, Rb, Rret, al_wrap((I + 1)), Seen, al_wrap((Fuel - 1)))
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `imap[i..n)` has an exact reload `(2 r 5 off)` (or `seen` one already) and every one leaves `r` dead
%% (xav-amir-tsv-dead-p, `ret` returning the registers of `rret`).
% local
% -spec xav_amir_tsv_reloads_dead_p(xai_inst_vec(), integer(), integer(), integer(), integer(), xai_str_int_map(), integer(), boolean()) -> boolean().
xav_amir_tsv_reloads_dead_p(Imap, I, N, Off, R, Lmap, Rret, Seen) ->
    case (I >= N) of
        true -> Seen;
        false -> case al_truthy(begin
            Ins = al_at(Imap, I),
            ((al_car(Ins) =:= 2) andalso
                (xav_i1(Ins) =:= R) andalso
                (xav_i2(Ins) =:= 5) andalso
                (xav_i3(Ins) =:= Off))
        end) of
            true -> {values, Ok, _S, _F} = xav_amir_tsv_dead_p(Imap, N, Lmap, xav_bitm(R), Rret, al_wrap((I + 1)), #{}, 16384),
            case al_truthy(Ok) of
                true ->
                    xav_amir_tsv_reloads_dead_p(Imap, al_wrap((I + 1)), N, Off, R, Lmap, Rret, true);
                false -> nil
            end;
            false -> xav_amir_tsv_reloads_dead_p(Imap, al_wrap((I + 1)), N, Off, R, Lmap, Rret, Seen)
        end
    end.

%% True when the spill `(3 5 off r)` at `si` of caller-saved `r` only parks r for reloads that leave r dead: the slot is
%% an aligned frame word below every GC slot a collection may scan (xav-amir-tsv-gc-hi from the declared `ngc`, so the
%% parked word, which may be any caller's dead, frame or thread-context value, is never a root), nothing else can
%% observe `[rbp + off]` (xav-amir-tsv-slot-ok-p), at least one exact reload exists after the frame setup
%% (xav-amir-tsv-frame-idx, so it reads the function's own slot), and r is dead after every such reload, so the parked
%% value reaches no use and the spill reads nothing that matters, in whichever block it sits. The x86-64 RA emits such a
%% temporary save around a hoisted computation (the `lib/sat_gen.aln` `shuffle` loop preheader parks rcx in `[rbp-80]`
%% below its 5 GC slots, just after the stack-guard block), and counting it as a read made a tail caller's dead,
%% clobbered rcx an argument.
% local
% -spec xav_amir_tsv_save_p(xai_inst_vec(), integer(), integer(), integer(), integer()) -> boolean().
xav_amir_tsv_save_p(Imap, Si, Off, R, Ngc) ->
    N = al_len(Imap),
    Hi = xav_amir_tsv_gc_hi(Imap, 0, N, Ngc),
    case (Hi >= 0) of
        true ->
            case ((Off band 7) =:= 0) of
                true ->
                    case (Off =< al_wrap((-8 * al_wrap((Hi + 2))))) of
                        true ->
                            begin
                                Lmap = xav_amir_tsv_lbl_idx(Imap, 0, N, #{}),
                                Fs = xav_amir_tsv_frame_idx(Imap, 1, Si, Lmap, -1),
                                case (Fs >= 0) of
                                    true ->
                                        case al_truthy(xav_amir_tsv_slot_ok_p(Imap, 0, N, Si, Off, R, Lmap)) of
                                            true ->
                                                xav_amir_tsv_reloads_dead_p(
                                                    Imap,
                                                    al_wrap((Fs + 1)),
                                                    N,
                                                    Off,
                                                    R,
                                                    Lmap,
                                                    xav_amir_tsv_ret_mask(Imap, 0, N, 0),
                                                    nil
                                                );
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Summarize block `[idx, end)` for conservative live-on-entry GPR reads (mask 53199: every GPR but rsp/rbp/r12/r13):
%% `(values use-mask def-mask user-callees)` where each user callee is `(tgt . avail)`, `avail` the registers the
%% block has not yet defined at the transfer. Only full writes define a register (cmov, setcc, bsf/bsr, partial and
%% implicit writes never do), and so do the two pairs that never read their destination: setcc + movzx and bsf/bsr +
%% cmove (xav-amir-bsx-cmove-p); a frame spill feeding a trap-only leaf successor (`trap-succ`), a pure ISR prologue
%% callee-save restored only in epilogue tails, or a spill whose reloads all leave the register dead
%% (xav-amir-tsv-save-p) is no use. A multi-value count store `(71 216 r)` or `(150 216 K)` uses the
%% rdx/rcx/r8 registers its count returns (all three when the count is not an adjacent constant), since a caller reads
%% them as values after the call.
% local
% -spec xav_amir_blk_arg_sum(xai_inst_vec(), integer(), integer(), xai_str_int_map(), boolean(), boolean(), boolean(), integer(), integer(), integer(), list()) -> any().
xav_amir_blk_arg_sum(Imap, Idx, End, L2b, IsJtbl, TrapSucc, EntryP, Ngc, Used, Defd, Callees) ->
    case (Idx >= End) of
        true -> {values, Used, Defd, Callees};
        false ->
            Ins = al_at(Imap, Idx),
            Op = al_car(Ins),
            Avail = (53199 band (Defd bxor 65535)),
            case Op of
                AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8 -> case maps:is_key(xav_lbl_key(
                    case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> xav_i2(Ins);
                        false -> xav_i1(Ins)
                    end
                ), L2b) of
                    true ->
                        xav_amir_blk_arg_sum(
                            Imap,
                            al_wrap((Idx + 1)),
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees
                        );
                    false ->
                        xav_amir_blk_arg_xfer(
                            Imap,
                            Ins,
                            Idx,
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees,
                            Avail
                        )
                end;
                AlCase_2 when AlCase_2 =:= 9; AlCase_2 =:= 59; AlCase_2 =:= 60 -> xav_amir_blk_arg_xfer(
                    Imap,
                    Ins,
                    Idx,
                    End,
                    L2b,
                    IsJtbl,
                    TrapSucc,
                    EntryP,
                    Ngc,
                    Used,
                    Defd,
                    Callees,
                    Avail
                );
                21 -> xav_amir_blk_arg_sum(
                    Imap,
                    al_wrap((Idx + 1)),
                    End,
                    L2b,
                    IsJtbl,
                    TrapSucc,
                    EntryP,
                    Ngc,
                    (Used bor (1 band Avail)),
                    Defd,
                    Callees
                );
                18 -> case ((al_wrap((Idx + 20)) =:= End) andalso al_truthy(xav_amir_catch_arena_unwind_p(Imap, Idx, End))) of
                    true -> {values, (Used bor (512 band Avail)), Defd, Callees};
                    false ->
                        xav_amir_blk_arg_plain(
                            Imap,
                            Ins,
                            Op,
                            Idx,
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees,
                            Avail
                        )
                end;
                4 -> case ((al_wrap((Idx + 11)) =:= End) andalso al_truthy(xav_amir_catch_ret_tail_p(Imap, Idx, End))) of
                    true ->
                        K = xav_i2(Ins),
                        Rm = case (K >= 4) of
                            true -> 902;
                            false -> case (K =:= 3) of
                                true -> 646;
                                false -> 644
                            end
                        end,
                        {values, (Used bor (Rm band Avail)), Defd, Callees};
                    false ->
                        xav_amir_blk_arg_plain(
                            Imap,
                            Ins,
                            Op,
                            Idx,
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees,
                            Avail
                        )
                end;
                71 -> case (xav_i1(Ins) =:= 216) of
                    true ->
                        R = xav_i2(Ins),
                        Prv = case (Idx > 0) of
                            true -> al_at(Imap, al_wrap((Idx - 1)));
                            false -> nil
                        end,
                        K_1 = case ((is_list(Prv) andalso Prv =/= []) andalso
                            (al_car(Prv) =:= 4) andalso
                            (xav_i1(Prv) =:= R) andalso
                            al_truthy(fixnump(xav_i2(Prv)))) of
                            true -> xav_i2(Prv);
                            false -> 4
                        end,
                        Rm_1 = (xav_bitm(R) bor xav_amir_mv_need_mask(K_1)),
                        xav_amir_blk_arg_sum(
                            Imap,
                            al_wrap((Idx + 1)),
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            (Used bor (Rm_1 band Avail)),
                            Defd,
                            Callees
                        );
                    false ->
                        xav_amir_blk_arg_plain(
                            Imap,
                            Ins,
                            Op,
                            Idx,
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees,
                            Avail
                        )
                end;
                150 -> case (xav_i1(Ins) =:= 216) of
                    true ->
                        Iv = xav_i2(Ins),
                        Rm_2 = xav_amir_mv_need_mask(
                            case al_truthy(fixnump(Iv)) of
                                true -> Iv;
                                false -> 4
                            end
                        ),
                        xav_amir_blk_arg_sum(
                            Imap,
                            al_wrap((Idx + 1)),
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            (Used bor (Rm_2 band Avail)),
                            Defd,
                            Callees
                        );
                    false ->
                        xav_amir_blk_arg_plain(
                            Imap,
                            Ins,
                            Op,
                            Idx,
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees,
                            Avail
                        )
                end;
                140 -> case ((al_wrap((Idx + 1)) < End) andalso
                    al_truthy(xav_amir_setcc_zext_p(al_at(Imap, al_wrap((Idx + 1))), Ins))) of
                    true ->
                        xav_amir_blk_arg_sum(
                            Imap,
                            al_wrap((Idx + 2)),
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            (Defd bor (xav_bitm(xav_i2(Ins)) band 53199)),
                            Callees
                        );
                    false ->
                        xav_amir_blk_arg_plain(
                            Imap,
                            Ins,
                            Op,
                            Idx,
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees,
                            Avail
                        )
                end;
                AlCase_3 when AlCase_3 =:= 78; AlCase_3 =:= 139 -> case ((al_wrap((Idx + 1)) < End) andalso
                    al_truthy(xav_amir_bsx_cmove_p(al_at(Imap, al_wrap((Idx + 1))), Ins))) of
                    true ->
                        Rm_3 = (xav_bitm(xav_i2(Ins)) bor xav_bitm(al_nth(3, al_at(Imap, al_wrap((Idx + 1)))))),
                        xav_amir_blk_arg_sum(
                            Imap,
                            al_wrap((Idx + 2)),
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            (Used bor (Rm_3 band Avail)),
                            (Defd bor (xav_bitm(xav_i1(Ins)) band 53199)),
                            Callees
                        );
                    false ->
                        xav_amir_blk_arg_plain(
                            Imap,
                            Ins,
                            Op,
                            Idx,
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees,
                            Avail
                        )
                end;
                3 -> case ((xav_i1(Ins) =:= 5) andalso
                    (al_truthy(TrapSucc) orelse
                        (al_truthy(fixnump(xav_i2(Ins))) andalso
                            al_truthy(fixnump(xav_i3(Ins))) andalso
                            (not ((xav_bitm(xav_i3(Ins)) band 4038) =:= 0)) andalso
                            ((al_truthy(EntryP) andalso
                                    al_truthy(xav_amir_isr_pro_ok_p(Imap, 0, Idx, xav_i2(Ins))) andalso
                                    al_truthy(xav_amir_isr_slot_ok_p(Imap, al_wrap((Idx + 1)), al_len(Imap), Idx, xav_i2(Ins), xav_i3(Ins), nil))) orelse
                                ((not ((xav_bitm(xav_i3(Ins)) band Avail) =:= 0)) andalso
                                    al_truthy(xav_amir_tsv_save_p(Imap, Idx, xav_i2(Ins), xav_i3(Ins), Ngc))))))) of
                    true ->
                        xav_amir_blk_arg_sum(
                            Imap,
                            al_wrap((Idx + 1)),
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees
                        );
                    false ->
                        xav_amir_blk_arg_plain(
                            Imap,
                            Ins,
                            Op,
                            Idx,
                            End,
                            L2b,
                            IsJtbl,
                            TrapSucc,
                            EntryP,
                            Ngc,
                            Used,
                            Defd,
                            Callees,
                            Avail
                        )
                end;
                _ -> xav_amir_blk_arg_plain(
                    Imap,
                    Ins,
                    Op,
                    Idx,
                    End,
                    L2b,
                    IsJtbl,
                    TrapSucc,
                    EntryP,
                    Ngc,
                    Used,
                    Defd,
                    Callees,
                    Avail
                )
            end
    end.

%% xav-amir-blk-arg-sum step for a non-local transfer (xav-amir-xfer-arg-use): its argument uses, return-register
%% definitions and user callee edge.
% local
% -spec xav_amir_blk_arg_xfer(xai_inst_vec(), list(), integer(), integer(), xai_str_int_map(), boolean(), boolean(), boolean(), integer(), integer(), integer(), list(), integer()) -> any().
xav_amir_blk_arg_xfer(Imap, Ins, Idx, End, L2b, IsJtbl, TrapSucc, EntryP, Ngc, Used, Defd, Callees, Avail) ->
    {values, Rm, Dm, Callee} = xav_amir_xfer_arg_use(Imap, Ins, Idx, IsJtbl),
    xav_amir_blk_arg_sum(
        Imap,
        al_wrap((Idx + 1)),
        End,
        L2b,
        IsJtbl,
        TrapSucc,
        EntryP,
        Ngc,
        (Used bor (Rm band Avail)),
        (Defd bor (Dm band 53199)),
        case (Callee =:= nil orelse Callee =:= []) of
            true -> Callees;
            false -> al_cons(al_cons(Callee, Avail), Callees)
        end
    ).

%% xav-amir-blk-arg-sum step for any other instruction: its GPR reads are uses, and only a full write (never cmov,
%% setcc, bsf/bsr or syscall) defines its destination.
% local
% -spec xav_amir_blk_arg_plain(xai_inst_vec(), list(), integer(), integer(), integer(), xai_str_int_map(), boolean(), boolean(), boolean(), integer(), integer(), integer(), list(), integer()) -> any().
xav_amir_blk_arg_plain(Imap, Ins, Op, Idx, End, L2b, IsJtbl, TrapSucc, EntryP, Ngc, Used, Defd, Callees, Avail) ->
    {values, Rm, Wm, _Xr, _Xw} = xav_amir_rw_masks(Ins),
    FullW = (not ((Op =:= 76) orelse (Op =:= 140) orelse (Op =:= 78) orelse (Op =:= 139) orelse (Op =:= 53))),
    xav_amir_blk_arg_sum(
        Imap,
        al_wrap((Idx + 1)),
        End,
        L2b,
        IsJtbl,
        TrapSucc,
        EntryP,
        Ngc,
        (Used bor (Rm band Avail)),
        case al_truthy(FullW) of
            true -> (Defd bor (Wm band 53199));
            false -> Defd
        end,
        Callees
    ).

%% Summarize every block `b` in `[b, nb)` of one MIR function into `!vec` slot `b` = `(vec use-mask def-mask succs callees)`.
% local
% !unique: Acc: (!vec any)
% -spec xav_amir_fn_arg_blks(integer(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), string(), integer(), boolean(), xai_jtbl_map(), list(any()), boolean(), list()) -> any().
xav_amir_fn_arg_blks(B, Nb, Bmap, Imap, Llist, L2b, FnName, Ngc, HasJtbl, JtblMap, Acc, Acyc, Cl) ->
    case (B >= Nb) of
        true -> {values, true, Acc, Acyc, Cl};
        false ->
            {values, Succs, IsJtbl, Err, _Dt} = xav_amir_block_succs(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtbl, JtblMap),
            case (not (Err =:= nil orelse Err =:= [])) of
                true ->
                    xav_amir_fn_arg_blks(
                        al_wrap((B + 1)),
                        Nb,
                        Bmap,
                        Imap,
                        Llist,
                        L2b,
                        FnName,
                        Ngc,
                        HasJtbl,
                        JtblMap,
                        al_put(Acc, B, al_vec([53199, 0, nil, nil])),
                        Acyc,
                        Cl
                    );
                false ->
                    Br = al_at(Bmap, B),
                    TrapSucc = case (is_list(Succs) andalso Succs =/= []) of
                        true ->
                            case al_null(al_cdr(Succs)) of
                                true ->
                                    begin
                                        Sbr = al_at(Bmap, al_car(Succs)),
                                        xav_amir_trap_leaf_blk_p(Imap, al_car(Sbr), al_cdr(Sbr), nil)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    {values, U, D, Cs} = xav_amir_blk_arg_sum(Imap, al_car(Br), al_cdr(Br), L2b, IsJtbl, TrapSucc, (B =:= 0), Ngc, 0, 0, nil),
                    xav_amir_fn_arg_blks(
                        al_wrap((B + 1)),
                        Nb,
                        Bmap,
                        Imap,
                        Llist,
                        L2b,
                        FnName,
                        Ngc,
                        HasJtbl,
                        JtblMap,
                        al_put(Acc, B, al_vec([U, D, Succs, Cs])),
                        case al_truthy(Acyc) of true -> xav_amir_succs_after_p(Succs, B); false -> nil end,
                        begin
                            Cl1 = case (Cs =:= nil orelse Cs =:= []) of
                                true -> Cl;
                                false -> xav_amir_cs_tgts(Cs, Cl)
                            end,
                            case al_truthy(xav_amir_has_blk_p(Succs, 0)) of
                                true -> al_cons(FnName, Cl1);
                                false -> Cl1
                            end
                        end
                    )
            end
    end.

%% True when block id `k` is in `succs`.
% local
% -spec xav_amir_has_blk_p(xai_int_list(), integer()) -> boolean().
xav_amir_has_blk_p(Succs, K) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> nil;
        false -> case (al_car(Succs) =:= K) of
            true -> true;
            false -> xav_amir_has_blk_p(al_cdr(Succs), K)
        end
    end.

%% True when every successor block id in `succs` is greater than `b` (no back edge or self loop).
% local
% -spec xav_amir_succs_after_p(xai_int_list(), integer()) -> boolean().
xav_amir_succs_after_p(Succs, B) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> true;
        false -> case (al_car(Succs) =< B) of
            true -> nil;
            false -> xav_amir_succs_after_p(al_cdr(Succs), B)
        end
    end.

%% Live-on-entry mask of block 0 under the current callee masks using a flat `!i64-vec` (slot `nb` = changed flag).
% local
% -spec xav_amir_fn_live_in(integer(), list(), xai_str_int_map(), boolean()) -> integer().
xav_amir_fn_live_in(Nb, Bsum, Masks, Acyc) ->
    case (Nb =< 0) of
        true -> 0;
        false -> case al_truthy(Acyc) of
            true -> al_at(xav_amir_fn_liveness_pass(
    al_wrap((Nb - 1)),
    Nb,
    Bsum,
    Masks,
    al_vec(lists:duplicate(al_wrap((Nb + 1)), 0))
), 0);
            false -> xav_amir_fn_liveness_fix(
                Nb,
                Bsum,
                Masks,
                al_vec(lists:duplicate(al_wrap((Nb + 1)), 0)),
                al_wrap((24 + Nb))
            )
        end
    end.

%% Union the live-in masks `lin` (borrowed `&i64-vec`) of successor blocks `succs`.
% local
% &borrow: Lin: &i64-vec
% -spec xav_amir_succ_live_or(xai_int_list(), list(integer()), integer()) -> integer().
xav_amir_succ_live_or(Succs, Lin, Acc) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Acc;
        false -> xav_amir_succ_live_or(al_cdr(Succs), Lin, (Acc bor al_at(Lin, al_car(Succs))))
    end.

%% Fold the current callee masks `masks` over one block's `(tgt . avail)` callee list.
% local
% -spec xav_amir_arg_edges_or(list(), xai_str_int_map(), integer()) -> integer().
xav_amir_arg_edges_or(Cs, Masks, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            C = al_car(Cs),
            xav_amir_arg_edges_or(
                al_cdr(Cs),
                Masks,
                (Acc bor (al_map_get_or(Masks, al_car(C), 53199) band al_cdr(C)))
            )
    end.

%% One in-place backward liveness pass over blocks `b` down to 0 on `!i64-vec` `lin` (sets `lin[nb] = 1` on change).
% local
% !unique: Lin: !i64-vec, -> !i64-vec
% -spec xav_amir_fn_liveness_pass(integer(), integer(), list(), xai_str_int_map(), list(integer())) -> list(integer()).
xav_amir_fn_liveness_pass(B, Nb, Bsum, Masks, Lin) ->
    case (B < 0) of
        true -> Lin;
        false ->
            V = al_at(Bsum, B),
            Cs = al_at(V, 3),
            U = case (Cs =:= nil orelse Cs =:= []) of
                true -> al_at(V, 0);
                false -> xav_amir_arg_edges_or(Cs, Masks, al_at(V, 0))
            end,
            Nv = (U bor (xav_amir_succ_live_or(al_at(V, 2), Lin, 0) band (53199 band (al_at(V, 1) bxor 65535)))),
            Ov = al_at(Lin, B),
            case (Nv =:= Ov) of
                true -> xav_amir_fn_liveness_pass(al_wrap((B - 1)), Nb, Bsum, Masks, Lin);
                false ->
                    xav_amir_fn_liveness_pass(
                        al_wrap((B - 1)),
                        Nb,
                        Bsum,
                        Masks,
                        i64_vec_set(i64_vec_set(Lin, B, Nv), Nb, 1)
                    )
            end
    end.

%% Iterate intra-procedural liveness to its fixed point in place on `!i64-vec` and return block 0's live-in mask.
% local
% !unique: Lin: !i64-vec
% -spec xav_amir_fn_liveness_fix(integer(), list(), xai_str_int_map(), list(integer()), integer()) -> integer().
xav_amir_fn_liveness_fix(Nb, Bsum, Masks, Lin, Steps) ->
    case (Steps =< 0) of
        true -> 53199;
        false ->
            Lin2 = xav_amir_fn_liveness_pass(al_wrap((Nb - 1)), Nb, Bsum, Masks, i64_vec_set(Lin, Nb, 0)),
            case (al_at(Lin2, Nb) =:= 1) of
                true -> xav_amir_fn_liveness_fix(Nb, Bsum, Masks, Lin2, al_wrap((Steps - 1)));
                false -> al_at(Lin2, 0)
            end
    end.

%% True when some block in `[b, nb)` has a user callee.
% local
% -spec xav_amir_fn_has_callees_p(integer(), integer(), list()) -> boolean().
xav_amir_fn_has_callees_p(B, Nb, Bsum) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (not al_null(al_at(al_at(Bsum, B), 3))) of
            true -> true;
            false -> xav_amir_fn_has_callees_p(al_wrap((B + 1)), Nb, Bsum)
        end
    end.

%% Minimum straight-line MV count over every `ret` of a function and its non-local tail callees: (values k callees);
%% an indirect tail jump that is no verified jump-table dispatch, or a tail transfer into the runtime, proves only 1.
% local
% -spec xav_amir_fn_mv_scan(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), list()) -> any().
xav_amir_fn_mv_scan(Imap, I, N, L2b, Mink, Tcallees) ->
    case ((I >= N) orelse (Mink =< 1)) of
        true -> {values, Mink, Tcallees};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case (Op =:= 21) of
                true -> K = xav_amir_ret_mv_k_loop(Imap, al_wrap((I - 1)), 16, nil, nil, 0),
                xav_amir_fn_mv_scan(
                    Imap,
                    al_wrap((I + 1)),
                    N,
                    L2b,
                    case (K < Mink) of
                        true -> K;
                        false -> Mink
                    end,
                    Tcallees
                );
                false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 5) orelse (Op =:= 6)) of
                    true -> Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> xav_i2(Ins);
                        false -> xav_i1(Ins)
                    end,
                    case (maps:is_key(xav_lbl_key(Tgt), L2b) orelse al_truthy(xav_trap_label_p(Tgt))) of
                        true -> xav_amir_fn_mv_scan(Imap, al_wrap((I + 1)), N, L2b, Mink, Tcallees);
                        false -> case (is_list(Tgt) andalso (not al_truthy(string_eq_at(Tgt, 0, "rt_")))) of
                            true -> xav_amir_fn_mv_scan(Imap, al_wrap((I + 1)), N, L2b, Mink, al_cons(Tgt, Tcallees));
                            false -> {values, 1, nil}
                        end
                    end;
                    false -> case (Op =:= 60) of
                        true -> {values, _Jl, Tlbl} = xav_amir_jtbl_load_site(Imap, 0, al_wrap((I - 1)), xav_i1(Ins), 3),
                        case (Tlbl =:= nil orelse Tlbl =:= []) of
                            true -> {values, 1, nil};
                            false -> xav_amir_fn_mv_scan(Imap, al_wrap((I + 1)), N, L2b, Mink, Tcallees)
                        end;
                        false -> xav_amir_fn_mv_scan(Imap, al_wrap((I + 1)), N, L2b, Mink, Tcallees)
                    end
                end
            end
    end.

%% Targets of one block's `(tgt . avail)` callee list consed onto `acc`, a self transfer included (a function that
%% reads r10 and calls or jumps to itself is a closure-environment sink, xav-amir-env-callers).
% local
% -spec xav_amir_cs_tgts(list(), any()) -> list().
xav_amir_cs_tgts(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> xav_amir_cs_tgts(al_cdr(Cs), al_cons(al_car(al_car(Cs)), Acc))
    end.

%% Per-function pre-pass: index one well-formed MIR function entry (kept in `icache` for xav-amir-verify-fn) and fold
%% its argument-liveness block summaries, local live-in mask and MV-count scan into `(masks cfgs mvmap edges)`, and
%% its references to other user functions (direct transfers, lea-rip entry addresses) and static closure records into
%% `xrefs` as `(fn callees erefs crefs)` (xav-amir-env-callers, xav-env-ungrounded, xav-sclo-roots).
% local
% -spec xav_amir_interproc_fn(any(), xai_str_int_map(), list(), xai_str_int_map(), list(), map(), list()) -> any().
xav_amir_interproc_fn(Fe, Masks, Cfgs, Mvmap, Edges, Icache, Xrefs) ->
    FnName = al_str(al_nth(0, Fe)),
    IdxRes = xav_index_fn(al_nth(4, Fe)),
    N = al_nth(0, IdxRes),
    Imap = al_nth(1, IdxRes),
    Bmap = al_nth(2, IdxRes),
    Nb = al_nth(3, IdxRes),
    L2b = al_nth(4, IdxRes),
    Llist = al_nth(5, IdxRes),
    HasJtbl = (xav_list_len(Fe) =:= 6),
    Jmap = case al_truthy(HasJtbl) of
        true ->
            {values, Jok, _Je, Jm, _Cl} = xav_amir_build_jtbl_map(al_nth(5, Fe), L2b, FnName, #{}, #{}),
            case al_truthy(Jok) of
                true -> Jm;
                false -> #{}
            end;
        false -> #{}
    end,
    {values, OkS, Bsum, Acyc, Cl} = xav_amir_fn_arg_blks(
        0,
        Nb,
        Bmap,
        Imap,
        Llist,
        L2b,
        FnName,
        al_nth(1, Fe),
        HasJtbl,
        Jmap,
        al_vec(lists:duplicate(Nb, nil)),
        true,
        nil
    ),
    {values, Mk, Tcs} = xav_amir_fn_mv_scan(Imap, 0, N, L2b, 5, nil),
    M0 = case al_truthy(OkS) of
        true -> xav_amir_fn_live_in(Nb, Bsum, Masks, Acyc);
        false -> 53199
    end,
    InitK = case (Mk =< 1) of
        true -> 1;
        false -> case (Mk > 4) of
            true -> case (Tcs =:= nil orelse Tcs =:= []) of
                true -> 1;
                false -> 4
            end;
            false -> Mk
        end
    end,
    Er = al_nth(9, IdxRes),
    Cr = al_nth(10, IdxRes),
    {values, al_put(Masks, FnName, M0), case (al_truthy(OkS) andalso al_truthy(xav_amir_fn_has_callees_p(0, Nb, Bsum))) of
    true -> al_cons([FnName, Nb, Bsum, Acyc], Cfgs);
    false -> Cfgs
end, case (InitK > 1) of
    true -> al_put(Mvmap, FnName, InitK);
    false -> Mvmap
end, case ((InitK > 1) andalso (not (Tcs =:= nil orelse Tcs =:= []))) of
    true -> al_cons(al_cons(FnName, Tcs), Edges);
    false -> Edges
end, al_put(Icache, FnName, IdxRes), case ((Cl =:= nil orelse Cl =:= []) andalso
    (Er =:= nil orelse Er =:= []) andalso
    (Cr =:= nil orelse Cr =:= [])) of
    true -> Xrefs;
    false -> al_cons([FnName, Cl, Er, Cr], Xrefs)
end}.

%% Run the Analysis 1 bounds check (xav-amir-fn-bounds-err with the local labels of `llmaps`, rt context `bx` =
%% `(fn-entries code-lbls strict-p)`) and then xav-amir-interproc-fn over every function entry in order, so each
%% function's code is walked while it is cache-hot and the summaries only ever read operands that passed the check:
%% (values berr masks cfgs mvmap edges icache xrefs), berr the first bounds error (the walk stops there).
% local
% -spec xav_amir_interproc_init(list(), list(), list(), xai_str_int_map(), list(), xai_str_int_map(), list(), map(), list()) -> any().
xav_amir_interproc_init(Fents, Llmaps, Bx, Masks, Cfgs, Mvmap, Edges, Icache, Xrefs) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> {values, nil, Masks, Cfgs, Mvmap, Edges, Icache, Xrefs};
        false ->
            Berr = xav_amir_fn_bounds_err(
                al_car(Fents),
                case (is_list(Llmaps) andalso Llmaps =/= []) of
                    true -> al_car(Llmaps);
                    false -> nil
                end,
                al_nth(0, Bx),
                al_nth(1, Bx),
                al_nth(2, Bx),
                case (xav_list_len(Bx) >= 4) of
                    true -> al_nth(3, Bx);
                    false -> nil
                end
            ),
            case (not (Berr =:= nil orelse Berr =:= [])) of
                true -> {values, Berr, Masks, Cfgs, Mvmap, Edges, Icache, Xrefs};
                false ->
                    {values, M1, C1, V1, E1, I1, X1} = xav_amir_interproc_fn(al_car(Fents), Masks, Cfgs, Mvmap, Edges, Icache, Xrefs),
                    xav_amir_interproc_init(
                        al_cdr(Fents),
                        case (is_list(Llmaps) andalso Llmaps =/= []) of
                            true -> al_cdr(Llmaps);
                            false -> nil
                        end,
                        Bx,
                        M1,
                        C1,
                        V1,
                        E1,
                        I1,
                        X1
                    )
            end
    end.

%% One inter-procedural least-fixed-point pass of the argument masks over the summaries `cfgs`: (values masks chg).
% local
% -spec xav_amir_arg_masks_pass(list(), xai_str_int_map(), boolean()) -> any().
xav_amir_arg_masks_pass(Cfgs, Masks, Chg) ->
    case (Cfgs =:= nil orelse Cfgs =:= []) of
        true -> {values, Masks, Chg};
        false ->
            E = al_car(Cfgs),
            Fn = al_nth(0, E),
            Ov = al_map_get_or(Masks, Fn, 0),
            Nv = (Ov bor xav_amir_fn_live_in(al_nth(1, E), al_nth(2, E), Masks, al_nth(3, E))),
            case (Nv =:= Ov) of
                true -> xav_amir_arg_masks_pass(al_cdr(Cfgs), Masks, Chg);
                false -> xav_amir_arg_masks_pass(al_cdr(Cfgs), al_put(Masks, Fn, Nv), true)
            end
    end.

%% Set every function of `cfgs` to the all-GPR mask 53199 (fail closed when the fixed point is not reached).
% local
% -spec xav_amir_arg_masks_top(list(), xai_str_int_map()) -> xai_str_int_map().
xav_amir_arg_masks_top(Cfgs, Masks) ->
    case (Cfgs =:= nil orelse Cfgs =:= []) of
        true -> Masks;
        false -> xav_amir_arg_masks_top(al_cdr(Cfgs), al_put(Masks, al_nth(0, al_car(Cfgs)), 53199))
    end.

%% Iterate the argument masks to their least fixed point; each pass grows some mask by a bit, so 16 bits per function
%% plus one bound it, and an unconverged result fails closed to 53199 for every function with callees.
% local
% -spec xav_amir_arg_masks_fix(list(), xai_str_int_map(), integer()) -> xai_str_int_map().
xav_amir_arg_masks_fix(Cfgs, Masks, Steps) ->
    case (Steps =< 0) of
        true -> xav_amir_arg_masks_top(Cfgs, Masks);
        false ->
            {values, M2, Chg} = xav_amir_arg_masks_pass(Cfgs, Masks, nil),
            case al_truthy(Chg) of
                true -> xav_amir_arg_masks_fix(Cfgs, M2, al_wrap((Steps - 1)));
                false -> M2
            end
    end.

%% Minimum MV count over the tail callees `tcs` (an unknown callee counts as 1).
% local
% -spec xav_amir_mv_min_tcs(list(), xai_str_int_map(), integer()) -> integer().
xav_amir_mv_min_tcs(Tcs, Mvmap, Acc) ->
    case ((Tcs =:= nil orelse Tcs =:= []) orelse (Acc =< 1)) of
        true -> Acc;
        false ->
            Ck = al_map_get_or(Mvmap, al_car(Tcs), 1),
            xav_amir_mv_min_tcs(
                al_cdr(Tcs),
                Mvmap,
                case (Ck < Acc) of
                    true -> Ck;
                    false -> Acc
                end
            )
    end.

%% One greatest-fixed-point pruning pass of `fn-mv-min` over the tail-call edges: (values mvmap chg).
% local
% -spec xav_amir_mv_min_pass(list(), xai_str_int_map(), boolean()) -> any().
xav_amir_mv_min_pass(Edges, Mvmap, Chg) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> {values, Mvmap, Chg};
        false ->
            E = al_car(Edges),
            Fn = al_car(E),
            Ov = al_map_get_or(Mvmap, Fn, 1),
            Nv = xav_amir_mv_min_tcs(al_cdr(E), Mvmap, Ov),
            case (Nv =:= Ov) of
                true -> xav_amir_mv_min_pass(al_cdr(Edges), Mvmap, Chg);
                false ->
                    xav_amir_mv_min_pass(
                        al_cdr(Edges),
                        case (Nv =< 1) of
                            true -> maps:remove(Fn, Mvmap);
                            false -> al_put(Mvmap, Fn, Nv)
                        end,
                        true
                    )
            end
    end.

%% Iterate `fn-mv-min` pruning to convergence; an unconverged result fails closed to the empty map (every count 1).
% local
% -spec xav_amir_mv_min_fix(list(), xai_str_int_map(), integer()) -> xai_str_int_map().
xav_amir_mv_min_fix(Edges, Mvmap, Steps) ->
    case (Steps =< 0) of
        true -> #{};
        false ->
            {values, M2, Chg} = xav_amir_mv_min_pass(Edges, Mvmap, nil),
            case al_truthy(Chg) of
                true -> xav_amir_mv_min_fix(Edges, M2, al_wrap((Steps - 1)));
                false -> M2
            end
    end.

%% Seed every function of the dump with mask 0 (the least-fixed-point bottom); callees outside the dump default to 53199.
%% It runs before the bounds check of xav-amir-interproc-init, so a malformed (non-list) entry is skipped here.
% local
% -spec xav_amir_arg_masks_seed(list(), xai_str_int_map()) -> xai_str_int_map().
xav_amir_arg_masks_seed(Fents, Masks) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Masks;
        false -> case (not al_pairp(al_car(Fents))) of
            true -> xav_amir_arg_masks_seed(al_cdr(Fents), Masks);
            false -> xav_amir_arg_masks_seed(al_cdr(Fents), al_put(Masks, al_str(al_nth(0, al_car(Fents))), 0))
        end
    end.

%% True when `masks` marks user function `lbl` of this dump as reading r10 on entry (live-on-entry bit 1024).
% local
% -spec xav_amir_reads_r10_p(any(), xai_str_int_map()) -> boolean().
xav_amir_reads_r10_p(Lbl, Masks) ->
    (is_list(Lbl) andalso
        maps:is_key(Lbl, Masks) andalso
        (not ((maps:get(Lbl, Masks, nil) band 1024) =:= 0))).

%% True when some target in `ts` reads r10 on entry (xav-amir-reads-r10-p).
% local
% -spec xav_amir_any_r10_reader_p(list(), xai_str_int_map()) -> boolean().
xav_amir_any_r10_reader_p(Ts, Masks) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xav_amir_reads_r10_p(al_car(Ts), Masks)) of
            true -> true;
            false -> xav_amir_any_r10_reader_p(al_cdr(Ts), Masks)
        end
    end.

%% Functions of the `(fn callees erefs)` references `xrefs` with a direct transfer (a self transfer included) into
%% an r10-reading closure body under the final masks: CFI sinks, so their CFI words are tracked (xav-amir-verify-fn).
% local
% -spec xav_amir_env_callers(list(), xai_str_int_map(), xai_str_set()) -> xai_str_set().
xav_amir_env_callers(Xrefs, Masks, Callers) ->
    case (Xrefs =:= nil orelse Xrefs =:= []) of
        true -> Callers;
        false ->
            X = al_car(Xrefs),
            xav_amir_env_callers(
                al_cdr(Xrefs),
                Masks,
                case al_truthy(xav_amir_any_r10_reader_p(al_nth(1, X), Masks)) of
                    true -> al_put(Callers, al_nth(0, X), true);
                    false -> Callers
                end
            )
    end.

%% Reference graph `(fn . targets)` of every function entry of `fents`, the targets its direct transfers name and the
%% entries whose exact address it takes (the `xrefs` of xav-amir-interproc-fn), for xav-env-ungrounded.
% local
% -spec xav_amir_env_adjl(list(), map(), list()) -> list().
xav_amir_env_adjl(Fents, Xm, Acc) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Acc;
        false ->
            Fn = case al_pairp(al_car(Fents)) of
                true -> al_str(al_nth(0, al_car(Fents)));
                false -> ""
            end,
            xav_amir_env_adjl(al_cdr(Fents), Xm, al_cons(al_cons(Fn, al_map_get_or(Xm, Fn, nil)), Acc))
    end.

%% Map from each function of `xrefs` to its callee and entry-address targets.
% local
% -spec xav_amir_xrefs_map(list(), map()) -> map().
xav_amir_xrefs_map(Xrefs, M) ->
    case (Xrefs =:= nil orelse Xrefs =:= []) of
        true -> M;
        false ->
            X = al_car(Xrefs),
            xav_amir_xrefs_map(
                al_cdr(Xrefs),
                al_put(M, al_nth(0, X), xav_append_fast(al_nth(1, X), al_nth(2, X)))
            )
    end.

%% Functions of `fents` that read r10 on entry (xav-amir-reads-r10-p), as a set.
% local
% -spec xav_amir_r10_readers(list(), xai_str_int_map(), xai_str_set()) -> xai_str_set().
xav_amir_r10_readers(Fents, Masks, Acc) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Acc;
        false ->
            Fn = case al_pairp(al_car(Fents)) of
                true -> al_str(al_nth(0, al_car(Fents)));
                false -> ""
            end,
            xav_amir_r10_readers(
                al_cdr(Fents),
                Masks,
                case al_truthy(xav_amir_reads_r10_p(Fn, Masks)) of
                    true -> al_put(Acc, Fn, true);
                    false -> Acc
                end
            )
    end.

%% True when `lbl` names the program's synthetic top-level entry, which the runtime start code calls by name
%% (`xfn___air_top_init*`, or the XAO `xa_top_*` / `xfn_xa_top_*` init of an object module).
% -spec xav_amir_top_entry_lbl_p(any()) -> boolean().
xav_amir_top_entry_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (string_find(Lbl, "__air_top_init", 0) >= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case string_eq_at(Lbl, 0, "xa_top_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            string_eq_at(Lbl, 0, "xfn_xa_top_")
                    end
            end;
        false -> nil
    end.

%% True when `lbl` names an externally callable entry (`xfn:*` bare or object-prefixed, non-lambda `<objpfx>xfn_*`,
%% or C-ABI `alien_*`) whose entry or 0-capture static closure record another unit or C caller may invoke without a
%% verified closure environment (matching the cross-unit complement of xav-sclo-same-unit-p).
% -spec xav_env_ext_entry_p(any()) -> boolean().
xav_env_ext_entry_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case xav_amir_user_ns_p(Lbl, "xfn:") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(Lbl, "alien_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (xav_amir_objpfx_len(Lbl) > 0) of
                                true ->
                                    case al_truthy(xav_amir_user_ns_p(Lbl, "xfn_")) of
                                        true ->
                                            (not al_truthy(xav_amir_user_ns_p(Lbl, "xfn_lam_")));
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end;
        false -> nil
    end.

%% True when another Tier A unit may branch to, call, or take the entry address of undefined code label `lbl`:
%% an externally callable Alien entry (xav-env-ext-entry-p), never a C-ABI `alien_*` wrapper, `rt_*`, or a
%% runtime-reserved namespace. Exact caller-side dual of xav-env-ext-entry-p.
% -spec xav_env_ext_call_p(any()) -> boolean().
xav_env_ext_call_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (not al_truthy(xav_str_starts_with_p(Lbl, "rt_"))) of
                true ->
                    case (not al_truthy(xav_str_starts_with_p(Lbl, "alien_"))) of
                        true ->
                            case (not al_truthy(xav_amir_rt_reserved_lbl_p(Lbl))) of
                                true ->
                                    xav_env_ext_entry_p(Lbl);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `lbl` may be defined as a function entry in an AArch64 MIR dump: user code namespaces (`xfn_*` / `xfn:*`,
%% bare or behind an XAO object prefix), or (only for Tier B `a64-alien-s` Layer-0 leaf modules, `s-mode-p`) non-data,
%% non-local identifiers; never `rt_*`, runtime-reserved namespaces, or C/M4b trampolines (`main`, `alien_*`).
% -spec xav_a64_fn_lbl_ok_p(any(), boolean()) -> boolean().
xav_a64_fn_lbl_ok_p(Lbl, SModeP) ->
    case is_list(Lbl) of
        true ->
            case (al_len(Lbl) > 0) of
                true ->
                    case (not al_truthy(xav_str_starts_with_p(Lbl, "rt_"))) of
                        true ->
                            case (not al_truthy(xav_amir_rt_reserved_lbl_p(Lbl))) of
                                true ->
                                    case (not al_truthy(xav_amir_rt_tramp_code_lbl_p(Lbl))) of
                                        true ->
                                            case al_truthy(SModeP) of
                                                true -> ((not al_truthy(xav_a64_data_lbl_p(Lbl))) andalso (not al_truthy(xav_a64_local_lbl_p(Lbl))));
                                                false ->
                                                    case xav_amir_user_ns_p(Lbl, "xfn_") of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            xav_amir_user_ns_p(Lbl, "xfn:")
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
    end.

%% Reverse edges of the reference graph `adjl` (`(fn . targets)` pairs) restricted to the functions of `nset`: a map
%% from each such target to its referrers other than itself.
% local
% -spec xav_env_rev(list(), xai_str_set(), map()) -> map().
xav_env_rev(Adjl, Nset, Rev) ->
    case (Adjl =:= nil orelse Adjl =:= []) of
        true -> Rev;
        false ->
            xav_env_rev(
                al_cdr(Adjl),
                Nset,
                xav_env_rev_tgts(al_cdr(al_car(Adjl)), al_car(al_car(Adjl)), Nset, Rev)
            )
    end.

%% xav-env-rev over the targets `ts` of function `fn`.
% local
% -spec xav_env_rev_tgts(list(), any(), xai_str_set(), map()) -> map().
xav_env_rev_tgts(Ts, Fn, Nset, Rev) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Rev;
        false -> case ((al_car(Ts) =:= Fn) orelse (not maps:is_key(al_car(Ts), Nset))) of
            true -> xav_env_rev_tgts(al_cdr(Ts), Fn, Nset, Rev);
            false -> xav_env_rev_tgts(
                al_cdr(Ts),
                Fn,
                Nset,
                al_put(Rev, al_car(Ts), al_cons(Fn, al_map_get_or(Rev, al_car(Ts), nil)))
            )
        end
    end.

%% True when every label of `ls` is in `m`.
% local
% -spec xav_env_all_in_p(list(), any()) -> boolean().
xav_env_all_in_p(Ls, M) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Ls), M)) of
            true -> nil;
            false -> xav_env_all_in_p(al_cdr(Ls), M)
        end
    end.

%% One pass of the dead-lambda greatest fixed point over the lambda names `ls`: drop from `dead` every lambda with a
%% referrer outside `dead`; (values dead changed).
% local
% -spec xav_env_dead_pass(list(), map(), xai_str_set(), boolean()) -> {xai_str_set(), boolean()}.
xav_env_dead_pass(Ls, Rev, Dead, Chg) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> {values, Dead, Chg};
        false -> case (maps:is_key(al_car(Ls), Dead) andalso
            (not al_truthy(xav_env_all_in_p(al_map_get_or(Rev, al_car(Ls), nil), Dead)))) of
            true -> xav_env_dead_pass(al_cdr(Ls), Rev, maps:remove(al_car(Ls), Dead), true);
            false -> xav_env_dead_pass(al_cdr(Ls), Rev, Dead, Chg)
        end
    end.

%% Iterate xav-env-dead-pass until no lambda leaves `dead` (at most one pass per lambda plus one).
% local
% -spec xav_env_dead_fix(list(), map(), xai_str_set(), integer()) -> xai_str_set().
xav_env_dead_fix(Ls, Rev, Dead, K) ->
    {values, D2, Chg} = xav_env_dead_pass(Ls, Rev, Dead, nil),
    case (al_truthy(Chg) andalso (K > 0)) of
        true -> xav_env_dead_fix(Ls, Rev, D2, al_wrap((K - 1)));
        false -> D2
    end.

%% Forward closure of the grounded set `g` from the worklist `wl` over the reference map `adj`.
% local
% -spec xav_env_ground(list(), map(), xai_str_set()) -> xai_str_set().
xav_env_ground(Wl, Adj, G) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> G;
        false ->
            {values, G2, Wl2} = xav_env_ground_tgts(al_map_get_or(Adj, al_car(Wl), nil), G, al_cdr(Wl)),
            xav_env_ground(Wl2, Adj, G2)
    end.

%% Add the targets `ts` not yet in `g` to `g` and to the worklist `wl`: (values g wl).
% local
% -spec xav_env_ground_tgts(list(), xai_str_set(), list()) -> {xai_str_set(), list()}.
xav_env_ground_tgts(Ts, G, Wl) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> {values, G, Wl};
        false -> case maps:is_key(al_car(Ts), G) of
            true -> xav_env_ground_tgts(al_cdr(Ts), G, Wl);
            false -> xav_env_ground_tgts(al_cdr(Ts), al_put(G, al_car(Ts), true), al_cons(al_car(Ts), Wl))
        end
    end.

%% Environment readers of the reference graph `adjl` (`(fn . targets)` for every function of the dump) with no verified
%% producer: maps each refused reader name (`readers`) to `t` when it is the named program entry
%% (xav-amir-top-entry-lbl-p), an externally callable entry (xav-env-ext-entry-p), or ungrounded (no non-reader outside
%% the dead lambdas reaches it, unless dead itself), and to `'wp-top` when it is a locally grounded bare whole-program
%% top-level function (`xfn_*` outside `xfn_lam_*`, which the host can enter via its static closure record or C/lib
%% trampoline). O(V + E) apart from the dead-lambda fixpoint.
% -spec xav_env_ungrounded(list(), xai_str_set()) -> map().
xav_env_ungrounded(Adjl, Readers) ->
    Nset = xav_list_fold(fun(Acc, C) -> al_put(Acc, al_car(C), true) end, #{}, Adjl),
    Adj = xav_list_fold(fun(Acc_1, C_1) -> al_put(Acc_1, al_car(C_1), al_cdr(C_1)) end, #{}, Adjl),
    Rev = xav_env_rev(Adjl, Nset, #{}),
    Lams = xav_list_fold(
        fun(Acc_2, C_2) -> case al_truthy(xav_amir_user_ns_p(al_car(C_2), "xfn_lam_")) of
                true -> al_cons(al_car(C_2), Acc_2);
                false -> Acc_2
            end end,
        nil,
        Adjl
    ),
    Dead = xav_env_dead_fix(
        Lams,
        Rev,
        xav_list_fold(fun(Acc_3, L) -> al_put(Acc_3, L, true) end, #{}, Lams),
        al_wrap((xav_list_len(Lams) + 1))
    ),
    Seeds = xav_list_fold(
        fun(Acc_4, C_3) -> case (maps:is_key(al_car(C_3), Readers) orelse maps:is_key(al_car(C_3), Dead)) of
                true -> Acc_4;
                false -> al_cons(al_car(C_3), Acc_4)
            end end,
        nil,
        Adjl
    ),
    G = xav_env_ground(
        Seeds,
        Adj,
        xav_list_fold(fun(Acc_5, L_1) -> al_put(Acc_5, L_1, true) end, #{}, Seeds)
    ),
    xav_list_fold(
        fun(Acc_6, C_4) -> Fn = al_car(C_4),
            case (not maps:is_key(Fn, Readers)) of
                true -> Acc_6;
                false -> case (al_truthy(xav_amir_top_entry_lbl_p(Fn)) orelse
                    al_truthy(xav_env_ext_entry_p(Fn)) orelse
                    ((not maps:is_key(Fn, G)) andalso (not maps:is_key(Fn, Dead)))) of
                    true -> al_put(Acc_6, Fn, true);
                    false -> case (al_truthy(xav_amir_user_ns_p(Fn, "xfn_")) andalso
                        (not al_truthy(xav_amir_user_ns_p(Fn, "xfn_lam_")))) of
                        true -> al_put(Acc_6, Fn, 'wp-top');
                        false -> Acc_6
                    end
                end
            end end,
        #{},
        Adjl
    ).

%% True when `lbl` names a static closure record of the user namespace (`xclo_*` / `xclo:*`, bare or behind an object
%% prefix, xav-amir-user-ns-p).
% -spec xav_sclo_lbl_p(any()) -> boolean().
xav_sclo_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case xav_amir_user_ns_p(Lbl, "xclo_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_amir_user_ns_p(Lbl, "xclo:")
            end;
        false -> nil
    end.

%% Index `k` of the `<digits>` that end `lbl` at `n` when its rest from `i` is `lam_t_<digits>` or
%% `lam_f<digits>_<digits>` (a lifted-lambda record), else -1.
% local
% -spec xav_sclo_lam_idx(string(), integer(), integer()) -> integer().
xav_sclo_lam_idx(Lbl, I, N) ->
    case (not ((al_wrap((I + 5)) < N) andalso al_truthy(string_eq_at(Lbl, I, "lam_")))) of
        true -> -1;
        false -> case al_truthy(string_eq_at(Lbl, al_wrap((I + 4)), "t_")) of
            true -> K = al_wrap((I + 6)),
            case ((K < N) andalso (xav_amir_digit_end(Lbl, K, N) =:= N)) of
                true -> K;
                false -> -1
            end;
            false -> case al_truthy(string_eq_at(Lbl, al_wrap((I + 4)), "f")) of
                true -> E = xav_amir_digit_end(Lbl, al_wrap((I + 5)), N),
                case ((E > al_wrap((I + 5))) andalso
                    (al_wrap((E + 1)) < N) andalso
                    (al_at(Lbl, E) =:= 95) andalso
                    (xav_amir_digit_end(Lbl, al_wrap((E + 1)), N) =:= N)) of
                    true -> al_wrap((E + 1));
                    false -> -1
                end;
                false -> -1
            end
        end
    end.

%% Function labels static closure record `lbl` may hold under the compiler's naming (the lambda body and, for an
%% `xclo_lam_*` record, also the plain `xfn_lam_*` reading, so either spelling is checked), or nil when `lbl` is no
%% static closure record (xav-sclo-lbl-p).
% -spec xav_sclo_code_lbls(any()) -> list().
xav_sclo_code_lbls(Lbl) ->
    case (not al_truthy(xav_sclo_lbl_p(Lbl))) of
        true -> nil;
        false ->
            P = xav_amir_objpfx_len(Lbl),
            N = al_len(Lbl),
            Pf = al_sub(Lbl, 0, P),
            Rest = al_sub(Lbl, al_wrap((P + 5)), N),
            case al_truthy(string_eq_at(Lbl, P, "xclo:")) of
                true -> [(Pf ++ "xfn:" ++ Rest)];
                false ->
                    K = xav_sclo_lam_idx(Lbl, al_wrap((P + 5)), N),
                    Direct = (Pf ++ "xfn_" ++ Rest),
                    case (K < 0) of
                        true -> [Direct];
                        false -> [(Pf ++ "xfn_lam_" ++ al_sub(Lbl, K, N)), Direct]
                    end
            end
    end.

%% First label of `ls` in `m`, or nil.
% local
xav_sclo_first_in(Ls, M) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Ls), M) of
            true -> al_car(Ls);
            false -> xav_sclo_first_in(al_cdr(Ls), M)
        end
    end.

%% True when static closure record `lbl` must hold a function of the dump itself: any lambda record (`<pfx>xclo_lam_*`,
%% since the entire lambda namespace is private to its unit and never externally callable) or an unprefixed `xclo_*`
%% record. Exact complement of xav-env-ext-entry-p on user static closure records: only non-lambda `<pfx>xclo_*` or
%% exported `xclo:` records may name code outside the dump in Tier A.
% local
% -spec xav_sclo_same_unit_p(string()) -> boolean().
xav_sclo_same_unit_p(Lbl) ->
    P = xav_amir_objpfx_len(Lbl),
    case al_truthy(string_eq_at(Lbl, P, "xclo_")) of
        true ->
            case (P =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    string_eq_at(Lbl, P, "xclo_lam_")
            end;
        false -> nil
    end.

%% Why the dump may not materialize static closure record `lbl`, or nil: its function (xav-sclo-code-lbls) reads the
%% closure environment register `env` on entry (`readers`), or it is none of the dump's functions `fns` while the record
%% is a same-unit one (xav-sclo-same-unit-p) or Tier B (`strict-p`) is on. In Tier A a top-level record of another unit
%% names an externally callable entry (xav-env-ext-entry-p), which that unit forbids from reading the environment.
% -spec xav_sclo_err(any(), any(), xai_str_set(), string(), boolean()) -> string() | nil.
xav_sclo_err(Lbl, Fns, Readers, Env, StrictP) ->
    Cs = xav_sclo_code_lbls(Lbl),
    Rd = xav_sclo_first_in(Cs, Readers),
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case (not (Rd =:= nil orelse Rd =:= [])) of
            true -> ("static closure record " ++ Lbl ++ " materialized for " ++ Rd ++ ", which reads " ++ Env ++ " as its closure environment (its captured slots lie past the 0-capture static record)");
            false -> case (al_null(xav_sclo_first_in(Cs, Fns)) andalso
                (al_truthy(StrictP) orelse al_truthy(xav_sclo_same_unit_p(Lbl)))) of
                true -> ("static closure record " ++ Lbl ++ " of a function this dump does not define");
                false -> nil
            end
        end
    end.

%% First refusal (xav-sclo-err) among the static closure labels `ls` (a function's lea-rip `(idx . lbl)` records when
%% `pairs`, else its AArch64 transfer and `adr-lbl` targets, of which only static closure records count), or nil.
% local
% -spec xav_sclo_first_err(list(), boolean(), any(), xai_str_set(), string(), boolean()) -> string() | nil.
xav_sclo_first_err(Ls, Pairs, Fns, Readers, Env, StrictP) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> nil;
        false ->
            L = case al_truthy(Pairs) of
                true -> al_cdr(al_car(Ls));
                false -> al_car(Ls)
            end,
            E = case (is_list(L) andalso (string_find(L, "xclo", 0) >= 0)) of
                true -> xav_sclo_err(L, Fns, Readers, Env, StrictP);
                false -> nil
            end,
            case (E =:= nil orelse E =:= []) of
                true -> xav_sclo_first_err(al_cdr(Ls), Pairs, Fns, Readers, Env, StrictP);
                false -> case al_truthy(Pairs) of
                    true -> ("@" ++ al_str(al_car(al_car(Ls))) ++ ": " ++ E);
                    false -> (": " ++ E)
                end
            end
    end.

%% Environment roots `roots` (xav-env-ungrounded) plus every function of `refs` (`(fn . labels)` pairs, see
%% xav-sclo-first-err) that materializes a refused static closure record, mapped to its diagnostic suffix; a function
%% already rejected as a root keeps that diagnostic (xav-amir-verify-fn, xav-a64-verify-fns-loop report both after
%% the function's own body verifies).
% -spec xav_sclo_roots(list(), boolean(), any(), xai_str_set(), string(), boolean(), any()) -> map().
xav_sclo_roots(Refs, Pairs, Fns, Readers, Env, StrictP, Roots) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Roots;
        false ->
            Fn = al_car(al_car(Refs)),
            E = case maps:is_key(Fn, Roots) of
                true -> nil;
                false -> xav_sclo_first_err(al_cdr(al_car(Refs)), Pairs, Fns, Readers, Env, StrictP)
            end,
            xav_sclo_roots(
                al_cdr(Refs),
                Pairs,
                Fns,
                Readers,
                Env,
                StrictP,
                case (E =:= nil orelse E =:= []) of
                    true -> Roots;
                    false -> al_put(Roots, Fn, E)
                end
            )
    end.

%% Module-wide Analysis 1 bounds check fused with the inter-procedural summaries of a dump whose shape and labels
%% passed (xav-amir-dump-pre; `llmaps` its local label maps, `bx` = `(fn-entries code-lbls strict-p)`): (values berr
%% fn-amasks fn-mv-min icache env-callers env-roots env-ext), berr nil or the first bounds error (then no summary is
%% used), `icache` each function's xav-index-fn result, reused by xav-amir-verify-fn instead of indexing the function
%% twice, `env-callers` (xav-amir-env-callers), `env-roots` the r10 readers with no verified producer
%% (xav-env-ungrounded, value t) plus the functions materializing a refused static closure record (xav-sclo-roots,
%% value its diagnostic), and `env-ext` each r10 reader's capture extent (xav-amir-env-extents).
% -spec xav_amir_compute_interproc(list(), list(), list()) -> {string() | nil, xai_str_int_map(), xai_str_int_map(), map(), xai_str_set(), map(), xai_str_int_map()}.
xav_amir_compute_interproc(Fents, Llmaps, Bx) ->
    {values, Berr, Masks0, Cfgs, Mvmap, Edges, Icache, Xrefs} = xav_amir_interproc_init(
        Fents,
        Llmaps,
        Bx,
        xav_amir_arg_masks_seed(Fents, #{}),
        nil,
        #{},
        nil,
        #{},
        nil
    ),
    case (not (Berr =:= nil orelse Berr =:= [])) of
        true -> {values, Berr, #{}, #{}, #{}, #{}, #{}, #{}};
        false ->
            Nf = xav_list_len(Fents),
            Masks = case (Cfgs =:= nil orelse Cfgs =:= []) of
                true -> Masks0;
                false -> xav_amir_arg_masks_fix(Cfgs, Masks0, al_wrap((2 + al_wrap((16 * Nf)))))
            end,
            Readers = xav_amir_r10_readers(Fents, Masks, #{}),
            {values, nil, Masks, case (Edges =:= nil orelse Edges =:= []) of
    true -> Mvmap;
    false -> xav_amir_mv_min_fix(Edges, Mvmap, al_wrap((2 + al_wrap((3 * Nf)))))
end, Icache, xav_amir_env_callers(Xrefs, Masks, #{}), xav_sclo_roots(
    xav_amir_sclo_refs(Xrefs, nil),
    true,
    Masks,
    Readers,
    "r10",
    al_nth(2, Bx),
    xav_env_ungrounded(xav_amir_env_adjl(Fents, xav_amir_xrefs_map(Xrefs, #{}), nil), Readers)
), case (al_len(Readers) =:= 0) of
    true -> #{};
    false -> xav_amir_env_extents(Fents, Readers, Icache, Masks, #{})
end}
    end.

%% `(fn . crefs)` pairs of the functions of `xrefs` (`(fn callees erefs crefs)`) that materialize static closure records.
% local
% -spec xav_amir_sclo_refs(list(), list()) -> list().
xav_amir_sclo_refs(Xrefs, Acc) ->
    case (Xrefs =:= nil orelse Xrefs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xrefs),
            xav_amir_sclo_refs(
                al_cdr(Xrefs),
                case al_null(al_nth(3, X)) of
                    true -> Acc;
                    false -> al_cons(al_cons(al_nth(0, X), lists:reverse(al_nth(3, X))), Acc)
                end
            )
    end.

%% Capture extent no allocation satisfies (an environment read at an unknown offset, or escaping): fail closed.
% -spec xav_env_unbounded() -> integer().
xav_env_unbounded() ->
    1073741824.

%% Byte offset of an environment-derived pointer whose offset is unknown (xav-env-acc-ext makes any access unbounded).
% local
% -spec xav_env_unk() -> integer().
xav_env_unk() ->
    1099511627776.

%% Extent `ext` widened by an access of `w` bytes at byte offset `a` from the tagged environment pointer: the head
%% `[env - 4, env + 36)` holds no captured slot and slot k covers `[env + 36 + 8k, env + 44 + 8k)`; an access below the
%% head or at an unknown or huge offset is unbounded.
% local
% -spec xav_env_acc_ext(integer(), integer(), integer()) -> integer().
xav_env_acc_ext(Ext, A, W) ->
    case ((A < -4) orelse (A >= 1000000000)) of
        true -> xav_env_unbounded();
        false -> case (al_wrap((A + W)) =< 36) of
            true -> Ext;
            false -> K = (al_wrap((al_wrap((A + W)) + -29)) bsr 3),
            case (K > Ext) of
                true -> K;
                false -> Ext
            end
        end
    end.

%% Environment byte offset of GPR `r` in extent state `s` (`(vec mask offsets)` over x0..x30 / rax..r15), or nil.
% local
% -spec xav_env_off(list(), any()) -> any().
xav_env_off(S, R) ->
    case (al_truthy(fixnump(R)) andalso
        (R >= 0) andalso
        (R < 31) andalso
        (not ((al_at(S, 0) band xav_bit(R)) =:= 0))) of
        true -> maps:get(R, al_at(S, 1), nil);
        false -> nil
    end.

%% Extent state `s` with GPR `r` holding an environment pointer at offset `o` (none when `o` is nil); `s` itself when
%% nothing changes, so a join that adds nothing is recognized by identity (xav-env-prop).
% local
% -spec xav_env_put(list(), integer(), any()) -> list().
xav_env_put(S, R, O) ->
    B = xav_bit(R),
    case (not (O =:= nil orelse O =:= [])) of
        true -> case (xav_env_off(S, R) =:= O) of
            true -> S;
            false -> al_vec([(al_at(S, 0) bor B), al_put(al_at(S, 1), R, O)])
        end;
        false -> case ((al_at(S, 0) band B) =:= 0) of
            true -> S;
            false -> al_vec([(al_at(S, 0) band (B bxor -1)), maps:remove(R, al_at(S, 1))])
        end
    end.

%% Extent state `s` with no environment pointer left in the GPRs of mask `k`.
% local
% -spec xav_env_kill(list(), integer()) -> list().
xav_env_kill(S, K) ->
    Hit = (al_at(S, 0) band K),
    case (Hit =:= 0) of
        true -> S;
        false -> al_vec([(al_at(S, 0) band (Hit bxor -1)), xav_a64_del_mask_loop(al_at(S, 1), Hit, 0)])
    end.

%% Extent state `s` with every GPR of mask `m` (from bit `r` up) holding an environment pointer of unknown offset.
% local
% -spec xav_env_unk_mask(list(), integer(), integer()) -> list().
xav_env_unk_mask(S, M, R) ->
    case ((M =:= 0) orelse (R >= 31)) of
        true -> S;
        false -> case ((M band 1) =:= 0) of
            true -> xav_env_unk_mask(S, (M bsr 1), al_wrap((R + 1)));
            false -> xav_env_unk_mask(xav_env_put(S, R, xav_env_unk()), (M bsr 1), al_wrap((R + 1)))
        end
    end.

%% Environment offset `o` (nil: none) shifted by the immediate `k`: unknown once it leaves [-10^9, 10^9] (an access there
%% is unbounded anyway, xav-env-acc-ext) or `k` is no fixnum, so no chain of shifts walks an unknown offset back.
% local
xav_env_shift(O, K) ->
    case (O =:= nil orelse O =:= []) of
        true -> nil;
        false -> case (not (al_truthy(fixnump(K)) andalso (K < 1000000000) andalso (K > -1000000000))) of
            true -> xav_env_unk();
            false -> R = al_wrap((O + K)),
            case ((R > 1000000000) orelse (R < -1000000000)) of
                true -> xav_env_unk();
                false -> R
            end
        end
    end.

%% Join of two environment offsets (a CFG merge or a conditional move): one side's when the other holds none, else
%% the common offset or unknown.
% local
xav_env_join_off(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> case (A =:= B) of
                true -> A;
                false -> xav_env_unk()
            end
        end
    end.

%% Extent state `a` joined with `b` from GPR `r` up (xav-env-join-off per register of `b`); `a` itself when it already
%% covers `b`.
% local
% -spec xav_env_join(list(), list(), integer()) -> list().
xav_env_join(A, B, R) ->
    case ((R >= 31) orelse ((al_at(B, 0) bsr (R band 63)) =:= 0)) of
        true -> A;
        false -> case ((al_at(B, 0) band xav_bit(R)) =:= 0) of
            true -> xav_env_join(A, B, al_wrap((R + 1)));
            false -> xav_env_join(
                xav_env_put(A, R, xav_env_join_off(xav_env_off(A, R), xav_env_off(B, R))),
                B,
                al_wrap((R + 1))
            )
        end
    end.

%% Merge the post-block state `s` into the in-states `ins-m` of successors `succs`, pushing each that grew onto `wl`.
% local
% -spec xav_env_prop(list(), list(), map(), list()) -> {map(), list()}.
xav_env_prop(Succs, S, InsM, Wl) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> {values, InsM, Wl};
        false ->
            Sb = al_car(Succs),
            Old = al_map_get_or(InsM, Sb, nil),
            J = case (Old =:= nil orelse Old =:= []) of
                true -> S;
                false -> xav_env_join(Old, S, 0)
            end,
            case (J =:= Old) of
                true -> xav_env_prop(al_cdr(Succs), S, InsM, Wl);
                false -> xav_env_prop(al_cdr(Succs), S, al_put(InsM, Sb, J), al_cons(Sb, Wl))
            end
    end.

%% Extent step of a call (9 call / 59 call-r at `imap[i]`) from `s` (`masks` the live-on-entry masks of the dump's
%% functions): the caller-saved GPRs lose their environment pointers, and one passed in a register the callee reads (a
%% runtime routine's arguments, xav-amir-rt-use-mask; a user function's live-on-entry mask; a closure call's arguments,
%% xav-amir-clo-arity-mask, all six unless an arity guard proves fewer; never r10, whose closure environment only the
%% reader itself reads) may come back in the result registers rax, rcx, rdx and r8 at an unknown offset. A call
%% through an environment pointer is unbounded.
% local
% -spec xav_env_x_call(list(), list(), integer(), xai_str_int_map(), xai_inst_vec(), integer()) -> {list(), integer()}.
xav_env_x_call(Ins, S, Ext, Masks, Imap, I) ->
    Tgt = case (al_car(Ins) =:= 9) of
        true -> xav_i1(Ins);
        false -> nil
    end,
    Use = case (not is_list(Tgt)) of
        true -> case al_truthy(fixnump(xav_i1(Ins))) of
            true -> xav_amir_clo_arity_mask(Imap, al_wrap((I - 1)), xav_i1(Ins));
            false -> 966
        end;
        false -> case al_truthy(string_eq_at(Tgt, 0, "rt_")) of
            true -> xav_amir_rt_use_mask(Tgt);
            false -> (al_map_get_or(Masks, Tgt, 3015) band 3015)
        end
    end,
    case (Tgt =:= "rt_x64_wr_slow") of
        true -> case (not al_null(xav_env_off(S, 10))) of
            true -> {values, S, xav_env_unbounded()};
            false -> {values, xav_env_kill(S, 3072), Ext}
        end;
        false -> case ((al_car(Ins) =:= 59) andalso (not al_null(xav_env_off(S, xav_i1(Ins))))) of
            true -> {values, S, xav_env_unbounded()};
            false -> case ((al_at(S, 0) band Use) =:= 0) of
                true -> {values, xav_env_kill(S, 4039), Ext};
                false -> {values, xav_env_unk_mask(xav_env_kill(S, 4039), 263, 0), Ext}
            end
        end
    end.

%% Environment registers written by non-memory instruction `ins` that reads one: `mov` copies the source's offset,
%% `lea d, [b + k]` and `add` / `sub d, imm` shift it, `cmov` joins both sides, and any other write (ALU, setcc,
%% partial or implicit, over the fail-closed write superset) may hold an environment-derived word of unknown offset.
% local
% -spec xav_env_x_def(list(), integer(), list()) -> list().
xav_env_x_def(Ins, Op, S) ->
    case Op of
        1 -> xav_env_put(S, xav_i1(Ins), xav_env_off(S, xav_i2(Ins)));
        14 -> xav_env_put(S, xav_i1(Ins), xav_env_shift(xav_env_off(S, xav_i2(Ins)), xav_i3(Ins)));
        11 -> xav_env_put(S, xav_i1(Ins), xav_env_shift(xav_env_off(S, xav_i1(Ins)), xav_i2(Ins)));
        12 -> xav_env_put(
            S,
            xav_i1(Ins),
            xav_env_shift(
                xav_env_off(S, xav_i1(Ins)),
                case al_truthy(fixnump(xav_i2(Ins))) of
                    true -> al_wrap((0 - xav_i2(Ins)));
                    false -> nil
                end
            )
        );
        76 -> xav_env_put(
            S,
            xav_i2(Ins),
            xav_env_join_off(xav_env_off(S, xav_i2(Ins)), xav_env_off(S, xav_i3(Ins)))
        );
        _ -> xav_env_unk_mask(S, xav_gpr_write_superset(Ins), 0)
    end.

%% GPR mask of the value operand x86-64 store `ins` (opcode `op`, xav-amir-mem-info kinds 3 and 4) writes to memory:
%% the source of a qword, partial, exchange or add store, rax too for cmpxchg, so a store of the base register itself
%% (`mov [r10 + 36], r10`) still stores that value.
% local
% -spec xav_env_x_store_src(list(), integer()) -> integer().
xav_env_x_store_src(Ins, Op) ->
    Src = case al_truthy(fixnump(xav_i3(Ins))) of
        true -> xav_bit(xav_i3(Ins));
        false -> 0
    end,
    case Op of
        AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 39; AlCase_1 =:= 136; AlCase_1 =:= 144; AlCase_1 =:= 72; AlCase_1 =:= 73 -> Src;
        74 -> (1 bor Src);
        _ -> 0
    end.

%% xav-env-x-step for an instruction reading an environment register (GPR read mask `rm`, write mask `wm`, XMM write
%% mask `xw`): an access through one widens the extent (indexed: unbounded), an environment value stored (its own
%% base register included, xav-env-x-store-src), pushed, copied block-wise or moved into a vector register is
%% unbounded, a memory access defines its destinations with loaded words, and any other instruction derives its writes
%% (xav-env-x-def).
% local
% -spec xav_env_x_read(list(), integer(), list(), integer(), integer(), integer(), integer()) -> {list(), integer()}.
xav_env_x_read(Ins, Op, S, Ext, Rm, Wm, Xw) ->
    {values, Mk, Base, Disp, W} = xav_amir_mem_info(Ins),
    Bd = case (Mk >= 1) of
        true ->
            case (Mk =< 5) of true -> fixnump(Base); false -> nil end;
        false -> nil
    end,
    Bo = case al_truthy(Bd) of
        true -> xav_env_off(S, Base);
        false -> nil
    end,
    Vt = (al_at(S, 0) band ((Rm band (case al_truthy(Bd) of
    true -> xav_bit(Base);
    false -> 0
end bxor -1)) bor case ((Mk =:= 3) orelse (Mk =:= 4)) of
    true -> xav_env_x_store_src(Ins, Op);
    false -> 0
end)),
    Ext1 = case ((Mk =:= 6) orelse (Mk =:= 7)) of
        true -> xav_env_unbounded();
        false -> case (Bo =:= nil orelse Bo =:= []) of
            true -> Ext;
            false -> xav_env_acc_ext(Ext, xav_env_shift(Bo, Disp), W)
        end
    end,
    case ((not (Vt =:= 0)) andalso
        ((Mk =:= 3) orelse
            (Mk =:= 4) orelse
            (Mk =:= 5) orelse
            (Op =:= 17) orelse
            (Op =:= 18) orelse
            (Op =:= 71) orelse
            (Op =:= 54) orelse
            (Op =:= 55) orelse
            (Op =:= 243) orelse
            (Op =:= 244) orelse
            (not (Xw =:= 0)))) of
        true -> {values, S, xav_env_unbounded()};
        false -> case (Mk >= 1) of
            true -> {values, xav_env_kill(S, Wm), Ext1};
            false -> {values, xav_env_x_def(Ins, Op, S), Ext1}
        end
    end.

%% Extent step of x86-64 instruction `ins` = `imap[i]` from state `s` with extent `ext`: (values state extent).
% local
% -spec xav_env_x_step(list(), list(), integer(), xai_str_int_map(), xai_inst_vec(), integer()) -> {list(), integer()}.
xav_env_x_step(Ins, S, Ext, Masks, Imap, I) ->
    Op = al_car(Ins),
    case ((Op =:= 9) orelse (Op =:= 59)) of
        true -> xav_env_x_call(Ins, S, Ext, Masks, Imap, I);
        false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso (xav_i1(Ins) =:= "rt_x64_wr_slow")) of
            true -> {values, S, xav_env_unbounded()};
            false -> case (Op =:= 53) of
                true -> case ((al_at(S, 0) band 1989) =:= 0) of
                    true -> {values, xav_env_kill(S, 2051), Ext};
                    false -> {values, S, xav_env_unbounded()}
                end;
                false -> {values, Rm, Wm, _Xr, Xw} = xav_amir_rw_masks(Ins),
                case ((al_at(S, 0) band Rm) =:= 0) of
                    true -> {values, xav_env_kill(S, Wm), Ext};
                    false -> xav_env_x_read(Ins, Op, S, Ext, Rm, Wm, Xw)
                end
            end
        end
    end.

%% xav-env-x-step over the instructions `imap[i..e)` of one block; a state without environment pointers stays so.
% local
% -spec xav_env_x_blk(xai_inst_vec(), integer(), integer(), list(), integer(), xai_str_int_map()) -> {list(), integer()}.
xav_env_x_blk(Imap, I, E, S, Ext, Masks) ->
    case ((I >= E) orelse (al_at(S, 0) =:= 0) orelse (Ext >= xav_env_unbounded())) of
        true -> {values, S, Ext};
        false ->
            {values, S2, E2} = xav_env_x_step(al_at(Imap, I), S, Ext, Masks, Imap, I),
            xav_env_x_blk(Imap, al_wrap((I + 1)), E, S2, E2, Masks)
    end.

%% Worklist of the x86-64 capture extent over the blocks of `cx` = `(vec imap bmap nb l2b llist fn-name has-jtbl
%% jtbl-map masks)` (in-states `ins-m`): the extent, unbounded when a reached block's successors are unresolved or `steps`
%% runs out.
% local
% -spec xav_env_x_wl(list(), map(), integer(), list(), integer()) -> integer().
xav_env_x_wl(Wl, InsM, Ext, Cx, Steps) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Ext;
        false -> case ((Steps =< 0) orelse (Ext >= xav_env_unbounded())) of
            true -> xav_env_unbounded();
            false -> B = al_car(Wl),
            Br = al_at(al_at(Cx, 1), B),
            {values, S2, E2} = xav_env_x_blk(al_at(Cx, 0), al_car(Br), al_cdr(Br), maps:get(B, InsM, nil), Ext, al_at(Cx, 8)),
            case (al_at(S2, 0) =:= 0) of
                true -> xav_env_x_wl(al_cdr(Wl), InsM, E2, Cx, al_wrap((Steps - 1)));
                false ->
                    {values, Succs, _Ij, Err, _Dt} = xav_amir_block_succs(
                        B,
                        al_at(Cx, 2),
                        al_at(Cx, 1),
                        al_at(Cx, 0),
                        al_at(Cx, 4),
                        al_at(Cx, 3),
                        al_at(Cx, 5),
                        al_at(Cx, 6),
                        al_at(Cx, 7)
                    ),
                    case (not (Err =:= nil orelse Err =:= [])) of
                        true -> xav_env_unbounded();
                        false ->
                            {values, M2, Wl2} = xav_env_prop(Succs, S2, InsM, al_cdr(Wl)),
                            xav_env_x_wl(Wl2, M2, E2, Cx, al_wrap((Steps - 1)))
                    end
            end
        end
    end.

%% Capture extent of the x86-64 r10 reader `fe` (its xav-index-fn result `idx-res`, `masks` the dump's live-on-entry
%% masks): r10 holds the environment at offset 0 on entry.
% local
% -spec xav_amir_env_extent(any(), any(), xai_str_int_map()) -> integer().
xav_amir_env_extent(Fe, IdxRes, Masks) ->
    FnName = al_str(al_nth(0, Fe)),
    Nb = al_nth(3, IdxRes),
    L2b = al_nth(4, IdxRes),
    HasJtbl = (xav_list_len(Fe) =:= 6),
    Jmap = case al_truthy(HasJtbl) of
        true ->
            {values, Jok, _Je, Jm, _Cl} = xav_amir_build_jtbl_map(al_nth(5, Fe), L2b, FnName, #{}, #{}),
            case al_truthy(Jok) of
                true -> Jm;
                false -> #{}
            end;
        false -> #{}
    end,
    case (Nb =< 0) of
        true -> xav_env_unbounded();
        false ->
            xav_env_x_wl(
                [0],
                al_put(#{}, 0, al_vec([xav_bit(10), al_put(#{}, 10, 0)])),
                0,
                al_vec([
                    al_nth(1, IdxRes),
                    al_nth(2, IdxRes),
                    Nb,
                    L2b,
                    al_nth(5, IdxRes),
                    FnName,
                    HasJtbl,
                    Jmap,
                    Masks
                ]),
                al_wrap((64 + al_wrap((40 * Nb))))
            )
    end.

%% Capture extents of the r10 readers `readers` among the function entries `fents` (their xav-index-fn results in
%% `icache`, `masks` the live-on-entry masks), folded into `acc`: rt-tbls slot 12, read by xav-amir-alloc-clo-err.
% local
% -spec xav_amir_env_extents(list(), xai_str_set(), map(), xai_str_int_map(), xai_str_int_map()) -> xai_str_int_map().
xav_amir_env_extents(Fents, Readers, Icache, Masks, Acc) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Acc;
        false ->
            Fn = case al_pairp(al_car(Fents)) of
                true -> al_str(al_nth(0, al_car(Fents)));
                false -> ""
            end,
            xav_amir_env_extents(
                al_cdr(Fents),
                Readers,
                Icache,
                Masks,
                case (maps:is_key(Fn, Readers) andalso maps:is_key(Fn, Icache)) of
                    true -> al_put(Acc, Fn, xav_amir_env_extent(al_car(Fents), maps:get(Fn, Icache, nil), Masks));
                    false -> Acc
                end
            )
    end.

%% AArch64 memory operand of `ins` for the capture extent: (values base off width wb), `base` -1 when no GPR addresses
%% memory, `width` -1 for a register-offset, acquire / release, exclusive or atomic access (unbounded through an
%% environment pointer) and `wb` the base writeback of `ldp-post` / `stp-pre` (else 0).
% local
% -spec xav_env_a_mem(list()) -> {integer(), integer(), integer(), integer()}.
xav_env_a_mem(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldur-q' -> {values, xav_i2(Ins), xav_i3(Ins), xav_a64_load_width(Op), 0};
        AlCase_2 when AlCase_2 =:= 'ldp-off'; AlCase_2 =:= 'ldp-d-off'; AlCase_2 =:= 'ldp-q-off' -> {values, xav_i3(Ins), xav_a64_load_off(Ins), xav_a64_load_width(Op), 0};
        'ldp-post' -> {values, xav_i3(Ins), 0, 16, al_wrap((8 * xav_i4(Ins)))};
        AlCase_3 when AlCase_3 =:= 'ldr-rx'; AlCase_3 =:= 'ldr-rw'; AlCase_3 =:= 'ldrsw-rx'; AlCase_3 =:= 'ldr-rh'; AlCase_3 =:= 'ldrsh-rx'; AlCase_3 =:= 'ldr-rb'; AlCase_3 =:= 'ldrsb-rx'; AlCase_3 =:= 'ldr-rd'; AlCase_3 =:= 'ldr-rs'; AlCase_3 =:= 'ldr-rq'; AlCase_3 =:= 'str-rx'; AlCase_3 =:= 'str-rw'; AlCase_3 =:= 'str-rh'; AlCase_3 =:= 'str-rb'; AlCase_3 =:= 'str-rd'; AlCase_3 =:= 'str-rs'; AlCase_3 =:= 'str-rq'; AlCase_3 =:= 'ldar-x'; AlCase_3 =:= 'ldar-w'; AlCase_3 =:= 'ldar-h'; AlCase_3 =:= 'ldar-b'; AlCase_3 =:= 'ldaxr-x'; AlCase_3 =:= 'ldaxr-w'; AlCase_3 =:= 'ldaxr-h'; AlCase_3 =:= 'ldaxr-b'; AlCase_3 =:= 'stlr-x'; AlCase_3 =:= 'stlr-w'; AlCase_3 =:= 'stlr-h'; AlCase_3 =:= 'stlr-b' -> {values, xav_i2(Ins), 0, -1, 0};
        AlCase_4 when AlCase_4 =:= 'stlxr-x'; AlCase_4 =:= 'stlxr-w'; AlCase_4 =:= 'stlxr-h'; AlCase_4 =:= 'stlxr-b'; AlCase_4 =:= 'casal-x'; AlCase_4 =:= 'casal-w'; AlCase_4 =:= 'casal-h'; AlCase_4 =:= 'casal-b'; AlCase_4 =:= 'ldaddal-x'; AlCase_4 =:= 'ldaddal-w'; AlCase_4 =:= 'ldaddal-h'; AlCase_4 =:= 'ldaddal-b'; AlCase_4 =:= 'swpal-x'; AlCase_4 =:= 'swpal-w'; AlCase_4 =:= 'swpal-h'; AlCase_4 =:= 'swpal-b'; AlCase_4 =:= 'ldsetal-x'; AlCase_4 =:= 'ldsetal-w'; AlCase_4 =:= 'ldclral-x'; AlCase_4 =:= 'ldclral-w' -> {values, xav_i3(Ins), 0, -1, 0};
        _ -> {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
        case al_truthy(IsSt) of
            true ->
                {values, Base, Lo, al_wrap((Hi - Lo)), case (Op =:= 'stp-pre') of
    true -> Lo;
    false -> 0
end};
            false -> {values, -1, 0, 0, 0}
        end
    end.

%% AArch64 argument registers x0..x7 a direct call to `tgt` may read: the arguments of a runtime routine (its SysV
%% mask, xav-amir-rt-use-mask, mapped to x0..x5; a rax or r11 operand stands for all eight), else all eight.
% local
% -spec xav_env_a_use_mask(any()) -> integer().
xav_env_a_use_mask(Tgt) ->
    case (not (is_list(Tgt) andalso al_truthy(string_eq_at(Tgt, 0, "rt_")))) of
        true -> 255;
        false -> case (Tgt =:= "rt_tail_guard_chk") of
            true -> 1;
            false -> M = xav_amir_rt_use_mask(Tgt),
            case (not ((M band 2049) =:= 0)) of
                true -> 255;
                false ->
                    ((case ((M band 128) =:= 0) of
    true -> 0;
    false -> 1
end bor case ((M band 64) =:= 0) of
    true -> 0;
    false -> 2
end) bor ((case ((M band 4) =:= 0) of
    true -> 0;
    false -> 4
end bor case ((M band 2) =:= 0) of
    true -> 0;
    false -> 8
end) bor (case ((M band 256) =:= 0) of
    true -> 0;
    false -> 16
end bor case ((M band 512) =:= 0) of
    true -> 0;
    false -> 32
end)))
            end
        end
    end.

%% Argument registers x0..x(K-1) of the closure call through `r` (code word phase `code`) before `imap[i + 1]`, the
%% analog of xav-amir-clo-arity-mask: `r` last written by the code-word load `ldur-x r c 4`, then `c` (followed through
%% `mov-rr` copies) past the arity guard `ldur-x t c 12; cmp-i t K; bcond ne` (K 0..8) or the zero-arity guard
%% `ldur-x t c 12; cbnz t` proves K arguments; a label, call, other write or the scan limit `rem` first leaves all
%% eight (255).
% -spec xav_env_a_clo_use(list(), integer(), integer(), integer(), boolean()) -> integer().
xav_env_a_clo_use(Imap, I, Rem, R, Code) ->
    case ((I < 0) orelse (Rem < 0)) of
        true -> 255;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= lbl) orelse (Op =:= bl) orelse (Op =:= blr)) of
                true -> 255;
                false -> case ((not al_truthy(Code)) andalso (Op =:= bcond) andalso (xav_i1(Ins) =:= "ne") andalso (I >= 2)) of
                    true -> Cmp = al_at(Imap, al_wrap((I - 1))),
                    Ld = al_at(Imap, al_wrap((I - 2))),
                    case ((al_car(Cmp) =:= 'cmp-i') andalso
                        (al_car(Ld) =:= 'ldur-x') andalso
                        (xav_i1(Cmp) =:= xav_i1(Ld)) andalso
                        (xav_i2(Ld) =:= R) andalso
                        (xav_i3(Ld) =:= 12) andalso
                        (not (xav_i1(Ld) =:= R)) andalso
                        al_truthy(fixnump(xav_i2(Cmp))) andalso
                        (xav_i2(Cmp) >= 0) andalso
                        (xav_i2(Cmp) =< 8)) of
                        true -> al_wrap((xav_bit(xav_i2(Cmp)) - 1));
                        false -> xav_env_a_clo_use(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), R, Code)
                    end;
                    false -> case ((not al_truthy(Code)) andalso
                        (Op =:= cbnz) andalso
                        (I >= 1) andalso
                        al_truthy(begin
                            Ld_1 = al_at(Imap, al_wrap((I - 1))),
                            ((al_car(Ld_1) =:= 'ldur-x') andalso
                                (xav_i1(Ld_1) =:= xav_i1(Ins)) andalso
                                (xav_i2(Ld_1) =:= R) andalso
                                (xav_i3(Ld_1) =:= 12) andalso
                                (not (xav_i1(Ld_1) =:= R)))
                        end)) of
                        true -> 0;
                        false -> case ((xav_a64_gpr_write_mask(Ins) band xav_bit(R)) =:= 0) of
                            true -> xav_env_a_clo_use(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), R, Code);
                            false -> case (al_truthy(Code) andalso
                                (Op =:= 'ldur-x') andalso
                                (xav_i1(Ins) =:= R) andalso
                                (xav_i3(Ins) =:= 4) andalso
                                al_truthy(fixnump(xav_i2(Ins))) andalso
                                (xav_i2(Ins) < 31) andalso
                                (not (xav_i2(Ins) =:= R))) of
                                true -> xav_env_a_clo_use(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), xav_i2(Ins), nil);
                                false -> case ((not al_truthy(Code)) andalso
                                    (Op =:= 'mov-rr') andalso
                                    (xav_i1(Ins) =:= R) andalso
                                    al_truthy(fixnump(xav_i2(Ins))) andalso
                                    (xav_i2(Ins) < 31)) of
                                    true -> xav_env_a_clo_use(Imap, al_wrap((I - 1)), al_wrap((Rem - 1)), xav_i2(Ins), nil);
                                    false -> 255
                                end
                            end
                        end
                    end
                end
            end
    end.

%% AArch64 analog of xav-env-x-call for `bl` / `blr` at `imap[i]`: the call clobbers its write mask, an environment
%% pointer in an argument register the callee may read (a runtime routine's arguments, a closure call's guarded arity,
%% else all eight; never x9) comes back in x0..x7 at an unknown offset, and a `blr` through one is unbounded.
% local
% -spec xav_env_a_call(list(), list(), integer(), list(), integer()) -> {list(), integer()}.
xav_env_a_call(Ins, S, Ext, Imap, I) ->
    Use = case (al_car(Ins) =:= bl) of
        true -> xav_env_a_use_mask(xav_i1(Ins));
        false -> case al_truthy(fixnump(xav_i1(Ins))) of
            true -> xav_env_a_clo_use(Imap, al_wrap((I - 1)), 32, xav_i1(Ins), true);
            false -> 255
        end
    end,
    K = xav_env_kill(S, xav_a64_gpr_write_mask(Ins)),
    case ((al_car(Ins) =:= blr) andalso (not al_null(xav_env_off(S, xav_i1(Ins))))) of
        true -> {values, S, xav_env_unbounded()};
        false -> case ((al_at(S, 0) band Use) =:= 0) of
            true -> {values, K, Ext};
            false -> {values, xav_env_unk_mask(K, 255, 0), Ext}
        end
    end.

%% Environment registers written by AArch64 instruction `ins` that reads one as a value and accesses no memory:
%% `mov-rr` copies, `add` / `sub` immediates shift (x31 is sp, never an environment pointer), `csel` joins both
%% sources, and any other write may hold an environment-derived word of unknown offset.
% local
% -spec xav_env_a_def(list(), list()) -> list().
xav_env_a_def(Ins, S) ->
    Op = al_car(Ins),
    D = xav_i1(Ins),
    case (not (al_truthy(fixnump(D)) andalso (D >= 0) andalso (D < 31))) of
        true -> xav_env_unk_mask(S, xav_a64_gpr_write_mask(Ins), 0);
        false -> case (Op =:= 'mov-rr') of
            true -> xav_env_put(S, D, xav_env_off(S, xav_i2(Ins)));
            false -> case ((Op =:= 'add-i') orelse (Op =:= 'sub-i') orelse (Op =:= 'add-i12') orelse (Op =:= 'sub-i12')) of
                true -> K = xav_i3(Ins),
                Mag = case (al_truthy(fixnump(K)) andalso ((Op =:= 'add-i12') orelse (Op =:= 'sub-i12'))) of
                    true -> al_wrap((K * 4096));
                    false -> K
                end,
                xav_env_put(
                    S,
                    D,
                    xav_env_shift(
                        xav_env_off(S, xav_i2(Ins)),
                        case (not al_truthy(fixnump(Mag))) of
                            true -> nil;
                            false -> case ((Op =:= 'add-i') orelse (Op =:= 'add-i12')) of
                                true -> Mag;
                                false -> al_wrap((0 - Mag))
                            end
                        end
                    )
                );
                false -> case (Op =:= csel) of
                    true -> xav_env_put(S, D, xav_env_join_off(xav_env_off(S, xav_i2(Ins)), xav_env_off(S, xav_i3(Ins))));
                    false -> xav_env_unk_mask(S, xav_a64_gpr_write_mask(Ins), 0)
                end
            end
        end
    end.

%% Extent step of AArch64 instruction `ins` = `imap[i]` from state `s` (xav-env-x-step's analog): an access through an
%% environment pointer widens the extent (register-offset, ordered or atomic ones: unbounded), one stored, moved to a
%% global or into an FP/SIMD register is unbounded, a memory access defines its destinations with loaded words (a
%% writeback base keeps its pointer, shifted), and a value read defines through xav-env-a-def.
% local
% -spec xav_env_a_step(list(), list(), integer(), list(), integer()) -> {list(), integer()}.
xav_env_a_step(Ins, S, Ext, Imap, I) ->
    Op = al_car(Ins),
    case ((Op =:= bl) orelse (Op =:= blr)) of
        true -> xav_env_a_call(Ins, S, Ext, Imap, I);
        false ->
            {values, Base, Off, W, Wb} = xav_env_a_mem(Ins),
            Tv = (al_at(S, 0) band xav_a64_gpr_val_read_mask(Ins)),
            Bo = xav_env_off(S, Base),
            Ti = xav_env_off(S, xav_a64_dyn_index(Ins)),
            case ((Tv =:= 0) andalso (Bo =:= nil orelse Bo =:= []) andalso (Ti =:= nil orelse Ti =:= [])) of
                true -> {values, xav_env_kill(S, xav_a64_gpr_write_mask(Ins)), Ext};
                false -> case ((W < 0) orelse (not (Ti =:= nil orelse Ti =:= []))) of
                    true -> {values, S, xav_env_unbounded()};
                    false -> case ((not (Tv =:= 0)) andalso
                        ((Base >= 0) orelse
                            (Op =:= 'adr-str-x') orelse
                            (Op =:= 'fmov-dx') orelse
                            (Op =:= 'fmov-sx') orelse
                            (Op =:= 'scvtf-dx') orelse
                            (Op =:= 'v-dup-gpr'))) of
                        true -> {values, S, xav_env_unbounded()};
                        false -> case (Base >= 0) of
                            true -> K = xav_env_kill(S, xav_a64_gpr_write_mask(Ins)),
                            {values, case ((Wb =:= 0) orelse (Bo =:= nil orelse Bo =:= []) orelse (Base =:= 31)) of
    true -> K;
    false -> xav_env_put(K, Base, xav_env_shift(Bo, Wb))
end, case (Bo =:= nil orelse Bo =:= []) of
    true -> Ext;
    false -> xav_env_acc_ext(Ext, xav_env_shift(Bo, Off), W)
end};
                            false -> {values, xav_env_a_def(Ins, S), Ext}
                        end
                    end
                end
            end
    end.

%% xav-env-a-step over `imap[i..e)` of one AArch64 block (a state without environment pointers stays so).
% local
% -spec xav_env_a_blk(list(), integer(), integer(), list(), integer()) -> {list(), integer()}.
xav_env_a_blk(Imap, I, E, S, Ext) ->
    case ((I >= E) orelse (al_at(S, 0) =:= 0) orelse (Ext >= xav_env_unbounded())) of
        true -> {values, S, Ext};
        false ->
            {values, S2, E2} = xav_env_a_step(al_at(Imap, I), S, Ext, Imap, I),
            xav_env_a_blk(Imap, al_wrap((I + 1)), E, S2, E2)
    end.

%% Worklist of the AArch64 capture extent over liveness CFG `cfg` (xav-a64-x9-cfg; its successors xav-a64-x9-succs,
%% every address-taken handler block included, so a handler sees what any block may hold).
% local
% -spec xav_env_a_wl(list(), map(), integer(), list(), integer()) -> integer().
xav_env_a_wl(Wl, InsM, Ext, Cfg, Steps) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Ext;
        false -> case ((Steps =< 0) orelse (Ext >= xav_env_unbounded())) of
            true -> xav_env_unbounded();
            false -> B = al_car(Wl),
            Imap = al_nth(0, Cfg),
            Bmap = al_nth(1, Cfg),
            Br = al_at(Bmap, B),
            {values, S2, E2} = xav_env_a_blk(Imap, al_car(Br), al_cdr(Br), maps:get(B, InsM, nil), Ext),
            case (al_at(S2, 0) =:= 0) of
                true -> xav_env_a_wl(al_cdr(Wl), InsM, E2, Cfg, al_wrap((Steps - 1)));
                false ->
                    {values, M2, Wl2} = xav_env_prop(
                        xav_a64_x9_succs(Imap, Bmap, B, al_nth(2, Cfg), al_nth(3, Cfg), al_nth(4, Cfg), al_nth(5, Cfg)),
                        S2,
                        InsM,
                        al_cdr(Wl)
                    ),
                    xav_env_a_wl(Wl2, M2, E2, Cfg, al_wrap((Steps - 1)))
            end
        end
    end.

%% Capture extents of the x9 readers of `cfgs` (`(name . cfg)` pairs; `env` marks the readers, xav-a64-env-fn-p),
%% folded into `acc`: x9 holds the environment at offset 0 on entry.
% -spec xav_a64_env_extents(list(), xai_str_set(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_env_extents(Cfgs, Env, Acc) ->
    case (Cfgs =:= nil orelse Cfgs =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(al_car(Cfgs)),
            Cfg = al_cdr(al_car(Cfgs)),
            xav_a64_env_extents(
                al_cdr(Cfgs),
                Env,
                case ((is_list(Cfg) andalso Cfg =/= []) andalso
                    al_truthy(xav_a64_env_fn_p(Nm, Env)) andalso
                    (al_nth(2, Cfg) > 0)) of
                    true ->
                        al_put(Acc, Nm, xav_env_a_wl(
                    [0],
                    al_put(#{}, 0, al_vec([xav_bit(9), al_put(#{}, 9, 0)])),
                    0,
                    Cfg,
                    al_wrap((64 + al_wrap((40 * al_nth(2, Cfg)))))
                ));
                    false -> Acc
                end
            )
    end.

%% The value the last same-block write of GPR `r` before `imap[i]` gave it (scanning back at most `rem` instructions,
%% following `mov-rr` copies): the label of an `adr-lbl` (`want-lbl`) or the constant of a `movz`, else nil (a label,
%% branch, call, any other write or the limit first).
% -spec xav_a64_blk_reg_src(list(), integer(), integer(), integer(), boolean()) -> any().
xav_a64_blk_reg_src(Imap, I, R, Rem, WantLbl) ->
    case ((I < 0) orelse (Rem < 0)) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= lbl) orelse (Op =:= bl) orelse (Op =:= blr) orelse al_truthy(xav_a64_term_op_p(Op))) of
                true -> nil;
                false -> case ((xav_a64_gpr_write_mask(Ins) band xav_bit(R)) =:= 0) of
                    true -> xav_a64_blk_reg_src(Imap, al_wrap((I - 1)), R, al_wrap((Rem - 1)), WantLbl);
                    false -> case ((Op =:= 'mov-rr') andalso al_truthy(fixnump(xav_i2(Ins))) andalso (xav_i2(Ins) < 31)) of
                        true -> xav_a64_blk_reg_src(Imap, al_wrap((I - 1)), xav_i2(Ins), al_wrap((Rem - 1)), WantLbl);
                        false -> case (al_truthy(WantLbl) andalso (Op =:= 'adr-lbl') andalso is_list(xav_i2(Ins))) of
                            true -> xav_i2(Ins);
                            false -> case ((not al_truthy(WantLbl)) andalso
                                (Op =:= movz) andalso
                                al_truthy(fixnump(xav_i2(Ins))) andalso
                                al_truthy(fixnump(xav_i3(Ins)))) of
                                true -> al_wrap((xav_i2(Ins) bsl (al_wrap((16 * xav_i3(Ins))) band 63)));
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% GPR mask (x0..x30) of the registers AArch64 `ins` reads: its value operands plus its memory base and index.
% local
% -spec xav_a64_arg_read_mask(list()) -> integer().
xav_a64_arg_read_mask(Ins) ->
    {values, Base, _O, _W, _Wb} = xav_env_a_mem(Ins),
    Di = xav_a64_dyn_index(Ins),
    (xav_a64_gpr_val_read_mask(Ins) bor (case ((Base >= 0) andalso (Base < 31)) of
    true -> xav_bit(Base);
    false -> 0
end bor case ((Di >= 0) andalso (Di < 31)) of
    true -> xav_bit(Di);
    false -> 0
end)).

%% True when `imap[i..i+13)` (inside `[i, e)`) is the exact AArch64 `h.catch-ret` save/restore bracket around
%% `rt_arena_unwind_to` (`stp-pre` x0..x7 + x9/x30, `ldr-x 0 9 8; mov-rr 1 9; bl rt_arena_unwind_to`, `ldp-post` back),
%% which preserves `x0..x7` identically without consuming dead argument lanes.
% -spec xav_a64_arena_uw_bracket_p(list(), integer(), integer()) -> boolean().
xav_a64_arena_uw_bracket_p(Imap, I, E) ->
    ((al_wrap((I + 13)) =< E) andalso
        (al_at(Imap, I) =:= ['stp-pre', 0, 1, 31, -2]) andalso
        (al_at(Imap, al_wrap((I + 1))) =:= ['stp-pre', 2, 3, 31, -2]) andalso
        (al_at(Imap, al_wrap((I + 2))) =:= ['stp-pre', 4, 5, 31, -2]) andalso
        (al_at(Imap, al_wrap((I + 3))) =:= ['stp-pre', 6, 7, 31, -2]) andalso
        (al_at(Imap, al_wrap((I + 4))) =:= ['stp-pre', 9, 30, 31, -2]) andalso
        (al_at(Imap, al_wrap((I + 5))) =:= ['ldr-x', 0, 9, 8]) andalso
        (al_at(Imap, al_wrap((I + 6))) =:= ['mov-rr', 1, 9]) andalso
        (al_at(Imap, al_wrap((I + 7))) =:= [bl, "rt_arena_unwind_to"]) andalso
        (al_at(Imap, al_wrap((I + 8))) =:= ['ldp-post', 9, 30, 31, 2]) andalso
        (al_at(Imap, al_wrap((I + 9))) =:= ['ldp-post', 6, 7, 31, 2]) andalso
        (al_at(Imap, al_wrap((I + 10))) =:= ['ldp-post', 4, 5, 31, 2]) andalso
        (al_at(Imap, al_wrap((I + 11))) =:= ['ldp-post', 2, 3, 31, 2]) andalso
        (al_at(Imap, al_wrap((I + 12))) =:= ['ldp-post', 0, 1, 31, 2])).

%% True when `imap[s..i)` contains a multi-value count store `[x28 + 216]` (whose delivered lanes `x1..x(K-1)` were
%% already recorded by `xav-a64-arg-xfer-use`).
% local
% -spec xav_a64_blk_has_mv_cnt_store_p(list(), integer(), integer()) -> boolean().
xav_a64_blk_has_mv_cnt_store_p(Imap, S, I) ->
    case (S >= I) of
        true -> nil;
        false ->
            Ins = al_at(Imap, S),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                ((al_car(Ins) =:= 'str-x') orelse (al_car(Ins) =:= 'stur-x')) andalso
                (xav_i2(Ins) =:= 28) andalso
                (xav_i3(Ins) =:= 216)) of
                true -> true;
                false -> xav_a64_blk_has_mv_cnt_store_p(Imap, al_wrap((S + 1)), I)
            end
    end.

%% Argument registers (x0..x7 mask) the transfer `ins` = `imap[i]` of the block starting at `s` passes beyond its value
%% operands to a non-user target: a runtime routine's arguments (rt_tail_guard: the arity guard of the code word in
%% x10), a closure call or tail its guarded arity (a verified jump-table `br` none; an inline catch unwind tail `x0`
%% once `[x28 + 216]` was stored in the block, else all eight), `ret` x0, a multi-value count store [x28 + 216] of an
%% adjacent `movz` count K x1..x(K-1) (else x1..x7); 0 for anything else.
% local
% -spec xav_a64_arg_xfer_use(list(), integer(), integer(), list(), any(), any(), boolean()) -> integer().
xav_a64_arg_xfer_use(Imap, S, I, Ins, Op, Tgt, Rt) ->
    case (al_truthy(Rt) andalso (Tgt =:= "rt_tail_guard")) of
        true -> xav_env_a_clo_use(Imap, al_wrap((I - 1)), 32, 10, true);
        false -> case al_truthy(Rt) of
            true -> xav_env_a_use_mask(Tgt);
            false -> case (Op =:= blr) of
                true -> case al_truthy(fixnump(xav_i1(Ins))) of
                    true -> xav_env_a_clo_use(Imap, al_wrap((I - 1)), 32, xav_i1(Ins), true);
                    false -> 255
                end;
                false -> case (Op =:= br) of
                    true -> {values, Jt, _L, _R} = xav_a64_match_jtbl_br(Imap, S, I, xav_i1(Ins)),
                    case al_truthy(Jt) of
                        true -> 0;
                        false -> case (xav_a64_catch_unwind_len(Imap, S, al_wrap((I + 1))) > 0) of
                            true -> case al_truthy(xav_a64_blk_has_mv_cnt_store_p(Imap, S, I)) of
                                true -> 1;
                                false -> 255
                            end;
                            false -> case al_truthy(fixnump(xav_i1(Ins))) of
                                true -> xav_env_a_clo_use(Imap, al_wrap((I - 1)), 32, xav_i1(Ins), true);
                                false -> 255
                            end
                        end
                    end;
                    false -> case (Op =:= ret) of
                        true -> 1;
                        false -> case (((Op =:= 'str-x') orelse (Op =:= 'stur-x')) andalso
                            (xav_i2(Ins) =:= 28) andalso
                            (xav_i3(Ins) =:= 216)) of
                            true -> K = case (I > 0) of
                                true -> xav_a64_blk_reg_src(Imap, al_wrap((I - 1)), xav_i1(Ins), 64, nil);
                                false -> nil
                            end,
                            case (al_truthy(fixnump(K)) andalso (K >= 1) andalso (K =< 8)) of
                                true -> al_wrap((xav_bit(K) - 2));
                                false -> 254
                            end;
                            false -> 0
                        end
                    end
                end
            end
        end
    end.

%% Return the bitmask of `x1..x7` saved by an ISR prologue store `ins = imap[i]` whose private frame slot is only
%% restored verbatim in pure epilogue tails (never read/aliased in the body, no `[x28 + 216]` MV count store).
% local
% -spec xav_a64_arg_pro_skip(list(), integer(), list(), list(), xai_str_int_map()) -> integer().
xav_a64_arg_pro_skip(Imap, I, Ins, Bmap, L2b) ->
    Op = al_car(Ins),
    N = al_len(Imap),
    case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso
        (xav_i2(Ins) =:= 29) andalso
        al_truthy(fixnump(xav_i1(Ins))) andalso
        al_truthy(fixnump(xav_i3(Ins)))) of
        true -> R = xav_i1(Ins),
        Sl = xav_i3(Ins),
        case ((R >= 1) andalso
            (R =< 7) andalso
            (Sl >= -4096) andalso
            (Sl =< -8) andalso
            al_truthy(xav_a64_reg_slot_ok_p(Imap, 0, N, I, Sl, R, nil, 0, Bmap, L2b))) of
            true -> xav_bit(R);
            false -> 0
        end;
        false -> case ((Op =:= 'stp-off') andalso
            (xav_i3(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i1(Ins))) andalso
            al_truthy(fixnump(xav_i2(Ins))) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            (not (xav_i1(Ins) =:= xav_i2(Ins)))) of
            true -> R1 = xav_i1(Ins),
            R2 = xav_i2(Ins),
            Sl_1 = al_wrap((8 * xav_i4(Ins))),
            M1 = case ((R1 >= 1) andalso
                (R1 =< 7) andalso
                (Sl_1 >= -4096) andalso
                (Sl_1 =< -8) andalso
                al_truthy(xav_a64_reg_slot_ok_p(Imap, 0, N, I, Sl_1, R1, nil, 0, Bmap, L2b))) of
                true -> xav_bit(R1);
                false -> 0
            end,
            M2 = case ((R2 >= 1) andalso
                (R2 =< 7) andalso
                (al_wrap((Sl_1 + 8)) >= -4096) andalso
                (al_wrap((Sl_1 + 8)) =< -8) andalso
                al_truthy(xav_a64_reg_slot_ok_p(Imap, 0, N, I, al_wrap((Sl_1 + 8)), R2, nil, 0, Bmap, L2b))) of
                true -> xav_bit(R2);
                false -> 0
            end,
            (M1 bor M2);
            false -> 0
        end
    end.

%% Argument summary of AArch64 block `imap[i..e)` (start `s`): (values use def callees), `use` the x0..x7 it reads before
%% writing them, `def` those it writes (a call all eight) and `callees` its `(user-target . available-mask)` calls and
%% tail transfers (an `rt_tail_guard` to a same-block `adr-lbl x10` of a user function counts as one; a verified
%% `rt_arena_unwind_to` save/restore bracket is a transparent identity on `x0..x7`; pure ISR prologue saves of `x1..x7`
%% in block 0 restored only in epilogue tails do not count as argument reads).
% local
% -spec xav_a64_arg_blk(list(), integer(), integer(), integer(), list(), xai_str_int_map(), boolean(), integer(), integer(), list()) -> {integer(), integer(), list()}.
xav_a64_arg_blk(Imap, S, I, E, Bmap, L2b, EntryP, Use, Def, Cs) ->
    case (I >= E) of
        true -> {values, Use, Def, Cs};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 'stp-pre') andalso al_truthy(xav_a64_arena_uw_bracket_p(Imap, I, E))) of
                true -> xav_a64_arg_blk(Imap, S, al_wrap((I + 13)), E, Bmap, L2b, EntryP, Use, Def, Cs);
                false ->
                    Avail = (255 band (Def bxor -1)),
                    Tgt = case Op of
                        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= bl -> xav_i1(Ins);
                        AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= cbz; AlCase_2 =:= cbnz -> xav_i2(Ins);
                        AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= tbnz -> xav_i3(Ins);
                        _ -> nil
                    end,
                    Far = (is_list(Tgt) andalso (not maps:is_key(xav_lbl_key(Tgt), L2b))),
                    Rt = case al_truthy(Far) of true -> string_eq_at(Tgt, 0, "rt_"); false -> nil end,
                    Tg = case (al_truthy(Rt) andalso (Tgt =:= "rt_tail_guard")) of
                        true -> xav_a64_blk_reg_src(Imap, al_wrap((I - 1)), 10, 256, true);
                        false -> nil
                    end,
                    Tgu = (is_list(Tg) andalso (not al_truthy(string_eq_at(Tg, 0, "rt_")))),
                    Xu = case al_truthy(Tgu) of
                        true -> 0;
                        false -> xav_a64_arg_xfer_use(Imap, S, I, Ins, Op, Tgt, Rt)
                    end,
                    Pskip = case al_truthy(EntryP) of
                        true -> xav_a64_arg_pro_skip(Imap, I, Ins, Bmap, L2b);
                        false -> 0
                    end,
                    Rm = ((xav_a64_arg_read_mask(Ins) band 255) band (Pskip bxor -1)),
                    U1 = (Use bor ((Rm bor Xu) band Avail)),
                    xav_a64_arg_blk(
                        Imap,
                        S,
                        al_wrap((I + 1)),
                        E,
                        Bmap,
                        L2b,
                        EntryP,
                        U1,
                        case ((Op =:= bl) orelse (Op =:= blr)) of
                            true -> (Def bor 255);
                            false -> (Def bor (xav_a64_gpr_write_mask(Ins) band 255))
                        end,
                        case al_truthy(Tgu) of
                            true -> al_cons(al_cons(Tg, Avail), Cs);
                            false -> case (al_truthy(Far) andalso (not al_truthy(Rt))) of
                                true -> al_cons(al_cons(Tgt, Avail), Cs);
                                false -> Cs
                            end
                        end
                    )
            end
    end.

%% Block summaries `(vec use def succs callees)` of liveness CFG `cfg` (xav-a64-x9-cfg) from block `b` up, consed onto
%% `acc` in reverse block order.
% local
% -spec xav_a64_arg_sums(list(), integer(), list()) -> list().
xav_a64_arg_sums(Cfg, B, Acc) ->
    case (B >= al_nth(2, Cfg)) of
        true -> Acc;
        false ->
            Imap = al_nth(0, Cfg),
            Bmap = al_nth(1, Cfg),
            Br = al_at(Bmap, B),
            {values, U, D, Cs} = xav_a64_arg_blk(
                Imap,
                al_car(Br),
                al_car(Br),
                al_cdr(Br),
                Bmap,
                al_nth(3, Cfg),
                (B =:= 0),
                0,
                0,
                nil
            ),
            xav_a64_arg_sums(
                Cfg,
                al_wrap((B + 1)),
                al_cons(al_vec([
                    U,
                    D,
                    xav_a64_x9_succs(Imap, Bmap, B, al_nth(2, Cfg), al_nth(3, Cfg), al_nth(4, Cfg), al_nth(5, Cfg)),
                    Cs
                ]), Acc)
            )
    end.

%% Union of the argument masks of successors `succs` in `lin` (catch handlers of `addr` excluded: the unwinder enters
%% them with its own x0..x7) and of the `(callee . available)` contributions `cs` under the callee masks `masks`.
% local
% -spec xav_a64_arg_out(list(), list(), map(), list(), xai_str_int_map()) -> integer().
xav_a64_arg_out(Succs, Addr, Lin, Cs, Masks) ->
    (xav_list_fold(
    fun(Acc, Sb) -> case al_truthy(xav_amir_has_blk_p(Addr, Sb)) of
            true -> Acc;
            false -> (Acc bor al_map_get_or(Lin, Sb, 0))
        end end,
    0,
    Succs
) bor xav_list_fold(
    fun(Acc_1, C) -> (Acc_1 bor (al_map_get_or(Masks, al_car(C), 255) band al_cdr(C))) end,
    0,
    Cs
)).

%% One backward pass over the summaries `bs` (block `b` down to 0): (values lin changed).
% local
% -spec xav_a64_arg_pass(list(), integer(), list(), xai_str_int_map(), map(), boolean()) -> {map(), boolean()}.
xav_a64_arg_pass(Bs, B, Addr, Masks, Lin, Chg) ->
    case (B < 0) of
        true -> {values, Lin, Chg};
        false ->
            V = al_at(Bs, B),
            Out = xav_a64_arg_out(al_at(V, 2), Addr, Lin, nil, Masks),
            Nv = (al_at(V, 0) bor (xav_a64_arg_out(nil, Addr, Lin, al_at(V, 3), Masks) bor (Out band (al_at(V, 1) bxor -1)))),
            case ((Nv band 255) =:= al_map_get_or(Lin, B, 0)) of
                true -> xav_a64_arg_pass(Bs, al_wrap((B - 1)), Addr, Masks, Lin, Chg);
                false -> xav_a64_arg_pass(Bs, al_wrap((B - 1)), Addr, Masks, al_put(Lin, B, (Nv band 255)), true)
            end
    end.

%% Entry argument mask of one function's summaries `bs` (`addr` its handler blocks) under callee masks `masks`: the
%% iterated backward passes, all eight when `k` passes do not converge.
% local
% -spec xav_a64_arg_fn(list(), list(), xai_str_int_map(), map(), integer()) -> integer().
xav_a64_arg_fn(Bs, Addr, Masks, Lin, K) ->
    {values, L2, Chg} = xav_a64_arg_pass(Bs, al_wrap((al_len(Bs) - 1)), Addr, Masks, Lin, nil),
    case (not al_truthy(Chg)) of
        true -> al_map_get_or(L2, 0, 0);
        false -> case (K > 0) of
            true -> xav_a64_arg_fn(Bs, Addr, Masks, L2, al_wrap((K - 1)));
            false -> 255
        end
    end.

%% Add unique valid in-module callees from `tgts` of caller `nm` into `callers` map and count them into `deg`.
% local
% -spec xav_a64_cg_add_edges(string(), list(), map(), xai_str_set(), map(), integer()) -> {map(), integer()}.
xav_a64_cg_add_edges(Nm, Tgts, Cfgm, Seen, Callers, Deg) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> {values, Callers, Deg};
        false ->
            T0 = al_car(Tgts),
            case ((not is_list(T0)) orelse
                (T0 =:= Nm) orelse
                maps:is_key(T0, Seen) orelse
                (not maps:is_key(T0, Cfgm))) of
                true -> xav_a64_cg_add_edges(Nm, al_cdr(Tgts), Cfgm, Seen, Callers, Deg);
                false ->
                    xav_a64_cg_add_edges(
                        Nm,
                        al_cdr(Tgts),
                        Cfgm,
                        al_put(Seen, T0, true),
                        al_put(Callers, T0, al_cons(Nm, al_map_get_or(Callers, T0, nil))),
                        al_wrap((Deg + 1))
                    )
            end
    end.

%% Build `(values callers outdeg)` across `cfgs` over in-module direct/address-taken edges (`nth 6 cfg`).
% local
% -spec xav_a64_cg_build(list(), map(), map(), xai_str_int_map()) -> {map(), xai_str_int_map()}.
xav_a64_cg_build(Cfgs, Cfgm, Callers, Outdeg) ->
    case (Cfgs =:= nil orelse Cfgs =:= []) of
        true -> {values, Callers, Outdeg};
        false ->
            C = al_car(Cfgs),
            Nm = al_car(C),
            Cfg = al_cdr(C),
            case (not (is_list(Cfg) andalso Cfg =/= [])) of
                true -> xav_a64_cg_build(al_cdr(Cfgs), Cfgm, Callers, Outdeg);
                false ->
                    {values, C1, D} = xav_a64_cg_add_edges(Nm, al_nth(6, Cfg), Cfgm, #{}, Callers, 0),
                    xav_a64_cg_build(al_cdr(Cfgs), Cfgm, C1, al_put(Outdeg, Nm, D))
            end
    end.

%% Decrement Kahn out-degrees for `cs` (callers of a finished callee), pushing newly zero-degree callers onto `qb`.
% local
% -spec xav_a64_cg_kahn_dec(list(), xai_str_int_map(), list()) -> {xai_str_int_map(), list()}.
xav_a64_cg_kahn_dec(Cs, Outdeg, Qb) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> {values, Outdeg, Qb};
        false ->
            C = al_car(Cs),
            D = al_wrap((al_map_get_or(Outdeg, C, 1) - 1)),
            xav_a64_cg_kahn_dec(
                al_cdr(Cs),
                al_put(Outdeg, C, D),
                case (D =:= 0) of
                    true -> al_cons(C, Qb);
                    false -> Qb
                end
            )
    end.

%% Kahn callee-first topological sort loop over FIFO queue `(qf, qb)`, returning `(values ord-rev done)`.
% local
% -spec xav_a64_cg_kahn_loop(list(), list(), map(), xai_str_int_map(), list(), xai_str_set()) -> {list(), xai_str_set()}.
xav_a64_cg_kahn_loop(Qf, Qb, Callers, Outdeg, OrdRev, Done) ->
    case ((Qf =:= nil orelse Qf =:= []) andalso (Qb =:= nil orelse Qb =:= [])) of
        true -> {values, OrdRev, Done};
        false -> case (Qf =:= nil orelse Qf =:= []) of
            true -> xav_a64_cg_kahn_loop(lists:reverse(Qb), nil, Callers, Outdeg, OrdRev, Done);
            false -> U = al_car(Qf),
            case maps:is_key(U, Done) of
                true -> xav_a64_cg_kahn_loop(al_cdr(Qf), Qb, Callers, Outdeg, OrdRev, Done);
                false ->
                    {values, Od1, Qb1} = xav_a64_cg_kahn_dec(al_map_get_or(Callers, U, nil), Outdeg, Qb),
                    xav_a64_cg_kahn_loop(al_cdr(Qf), Qb1, Callers, Od1, al_cons(U, OrdRev), al_put(Done, U, true))
            end
        end
    end.

%% Append any cyclic functions of `cfgs` not yet in `done` to `ord-rev` and return callee-first list.
% local
% -spec xav_a64_cg_append_rem(list(), xai_str_set(), list()) -> list().
xav_a64_cg_append_rem(Cfgs, Done, OrdRev) ->
    case (Cfgs =:= nil orelse Cfgs =:= []) of
        true -> lists:reverse(OrdRev);
        false ->
            C = al_car(Cfgs),
            Nm = al_car(C),
            xav_a64_cg_append_rem(
                al_cdr(Cfgs),
                Done,
                case (al_pairp(al_cdr(C)) andalso (not maps:is_key(Nm, Done))) of
                    true -> al_cons(Nm, OrdRev);
                    false -> OrdRev
                end
            )
    end.

%% Compute `(values order callers)` in O(V + E): `order` lists functions callee-before-caller via Kahn's algorithm
%% (appending cycle members last), and `callers` maps each callee name to its unique in-module callers.
% -spec xav_a64_cg_order_callers(list(), map()) -> {list(), map()}.
xav_a64_cg_order_callers(Cfgs, Cfgm) ->
    {values, Callers, Outdeg} = xav_a64_cg_build(Cfgs, Cfgm, #{}, #{}),
    Q0 = xav_list_fold(
        fun(Acc, C) -> case (al_pairp(al_cdr(C)) andalso (al_map_get_or(Outdeg, al_car(C), 1) =:= 0)) of
                true -> al_cons(al_car(C), Acc);
                false -> Acc
            end end,
        nil,
        Cfgs
    ),
    {values, OrdRev, Done} = xav_a64_cg_kahn_loop(Q0, nil, Callers, Outdeg, nil, #{}),
    {values, xav_a64_cg_append_rem(Cfgs, Done, OrdRev), Callers}.

%% Enqueue callers `cs` that exist in `smap` and are not yet in `inq` onto FIFO tail `qb`.
% local
% -spec xav_a64_wl_push_names(list(), map(), list(), xai_str_set()) -> {list(), xai_str_set()}.
xav_a64_wl_push_names(Cs, Smap, Qb, Inq) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> {values, Qb, Inq};
        false ->
            C = al_car(Cs),
            case (maps:is_key(C, Inq) orelse (not maps:is_key(C, Smap))) of
                true -> xav_a64_wl_push_names(al_cdr(Cs), Smap, Qb, Inq);
                false -> xav_a64_wl_push_names(al_cdr(Cs), Smap, al_cons(C, Qb), al_put(Inq, C, true))
            end
    end.

%% Amortized-O(1) FIFO worklist computing entry argument masks (x0..x7) in callee-first order; fails closed to 255 on
%% fuel exhaustion.
% local
% -spec xav_a64_arg_wl(list(), list(), xai_str_set(), map(), map(), xai_str_int_map(), list(), integer()) -> xai_str_int_map().
xav_a64_arg_wl(Qf, Qb, Inq, Smap, Callers, Masks, Order, Fuel) ->
    case ((Qf =:= nil orelse Qf =:= []) andalso (Qb =:= nil orelse Qb =:= [])) of
        true -> Masks;
        false -> case (Fuel =< 0) of
            true -> xav_list_fold(fun(Acc, Nm) -> al_put(Acc, Nm, 255) end, Masks, Order);
            false -> case (Qf =:= nil orelse Qf =:= []) of
                true -> xav_a64_arg_wl(lists:reverse(Qb), nil, Inq, Smap, Callers, Masks, Order, Fuel);
                false -> Nm_1 = al_car(Qf),
                Qf1 = al_cdr(Qf),
                Inq1 = maps:remove(Nm_1, Inq),
                E = maps:get(Nm_1, Smap, nil),
                Ov = al_map_get_or(Masks, Nm_1, 0),
                Nv = (Ov bor xav_a64_arg_fn(al_car(E), al_cdr(E), Masks, #{}, al_wrap((2 + al_len(al_car(E)))))),
                case (Nv =:= Ov) of
                    true -> xav_a64_arg_wl(Qf1, Qb, Inq1, Smap, Callers, Masks, Order, al_wrap((Fuel - 1)));
                    false ->
                        {values, Qb1, Inq2} = xav_a64_wl_push_names(al_map_get_or(Callers, Nm_1, nil), Smap, Qb, Inq1),
                        xav_a64_arg_wl(Qf1, Qb1, Inq2, Smap, Callers, al_put(Masks, Nm_1, Nv), Order, al_wrap((Fuel - 1)))
                end
            end
        end
    end.

%% Entry argument masks (x0..x7) of every function of the liveness CFGs `cfgs` (`(name . cfg)` pairs) in linear time.
% -spec xav_a64_arg_masks(list()) -> xai_str_int_map().
xav_a64_arg_masks(Cfgs) ->
    Cfgm = xav_list_fold(
        fun(Acc, C) -> case al_pairp(al_cdr(C)) of
                true -> al_put(Acc, al_car(C), al_cdr(C));
                false -> Acc
            end end,
        #{},
        Cfgs
    ),
    Smap = xav_list_fold(
        fun(Acc_1, C_1) -> case al_pairp(al_cdr(C_1)) of
                true -> al_put(Acc_1, al_car(C_1), al_cons(al_apply(vec, lists:reverse(xav_a64_arg_sums(al_cdr(C_1), 0, nil))), al_nth(4, al_cdr(C_1))));
                false -> Acc_1
            end end,
        #{},
        Cfgs
    ),
    {values, Order, Callers} = xav_a64_cg_order_callers(Cfgs, Cfgm),
    Inq0 = xav_list_fold(fun(Acc_2, Nm) -> al_put(Acc_2, Nm, true) end, #{}, Order),
    M0 = xav_list_fold(fun(Acc_3, Nm_1) -> al_put(Acc_3, Nm_1, 0) end, #{}, Order),
    xav_a64_arg_wl(
        Order,
        nil,
        Inq0,
        Smap,
        Callers,
        M0,
        Order,
        al_wrap((64 + al_wrap((16 * xav_list_len(Order)))))
    ).

%% Number of argument registers x0..x(K-1) up to the last one x0..x7 mask `m` holds.
% local
% -spec xav_a64_arity_need(integer()) -> integer().
xav_a64_arity_need(M) ->
    case ((M band 255) =:= 0) of
        true -> 0;
        false -> al_wrap((1 + xav_a64_hi_bit((M band 255), 7)))
    end.

%% Index of the highest set bit of `m` at or below `b` (`m` non-zero).
% local
% -spec xav_a64_hi_bit(integer(), integer()) -> integer().
xav_a64_hi_bit(M, B) ->
    case ((B =< 0) orelse (not ((M band xav_bit(B)) =:= 0))) of
        true -> B;
        false -> xav_a64_hi_bit(M, al_wrap((B - 1)))
    end.

%% Why the transfer to rt_alloc_clo at `imap[i]` may not allocate its closure (xav-amir-alloc-clo-err's AArch64 analog
%% over the dump's x9 readers `env`, their extents `ext` and the entry argument masks `am`), or nil: x0 must be a
%% same-block `adr-lbl` of a function entry, x1 (arity) a same-block constant covering the argument registers its body
%% reads, and x2 (nenv) a same-block constant covering the captured slots it reads.
% local
% -spec xav_a64_alloc_clo_err(list(), integer(), xai_str_set(), xai_str_int_map(), xai_str_int_map(), boolean()) -> string() | nil.
xav_a64_alloc_clo_err(Imap, I, Env, Ext, Am, StrictP) ->
    L = xav_a64_blk_reg_src(Imap, al_wrap((I - 1)), 0, 256, true),
    K = case is_list(L) of
        true -> al_map_get_or(Ext, L, 0);
        false -> 0
    end,
    Need = case (is_list(L) andalso maps:is_key(L, Am)) of
        true -> xav_a64_arity_need(maps:get(L, Am, nil));
        false -> 0
    end,
    Arity = case (Need > 0) of
        true -> xav_a64_blk_reg_src(Imap, al_wrap((I - 1)), 1, 256, nil);
        false -> 0
    end,
    Nenv = case (K > 0) of
        true -> xav_a64_blk_reg_src(Imap, al_wrap((I - 1)), 2, 256, nil);
        false -> 0
    end,
    case (not is_list(L)) of
        true -> ("@" ++ al_str(I) ++ ": rt_alloc_clo code pointer x0 is not a same-block adr-lbl of a function entry");
        false -> case ((not maps:is_key(L, Env)) andalso
            (al_truthy(StrictP) orelse al_truthy(xav_amir_fn_same_unit_p(L)))) of
            true -> ("@" ++ al_str(I) ++ ": rt_alloc_clo of " ++ L ++ ", a closure body this dump does not define (its captured slots are unknown)");
            false -> case ((Need > 0) andalso ((not al_truthy(fixnump(Arity))) orelse (Arity < Need))) of
                true -> ("@" ++ al_str(I) ++ ": rt_alloc_clo of " ++ L ++ " declares arity " ++ case al_truthy(fixnump(Arity)) of
    true -> al_str(Arity);
    false -> "<no same-block constant>"
end ++ " in x1, but its body reads " ++ al_str(Need) ++ " argument registers");
                false -> case (K =:= 0) of
                    true -> nil;
                    false -> case (K >= xav_env_unbounded()) of
                        true -> ("@" ++ al_str(I) ++ ": rt_alloc_clo of " ++ L ++ ", whose closure environment escapes or is read at an unknown offset");
                        false -> case (not al_truthy(fixnump(Nenv))) of
                            true -> ("@" ++ al_str(I) ++ ": rt_alloc_clo of " ++ L ++ " (its body reads " ++ al_str(K) ++ " captured slots) with no same-block constant nenv in x2");
                            false -> case (Nenv < K) of
                                true -> ("@" ++ al_str(I) ++ ": rt_alloc_clo of " ++ L ++ " allocates " ++ al_str(Nenv) ++ " captured slots, but its body reads " ++ al_str(K));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% First refusal (xav-a64-alloc-clo-err) among the rt_alloc_clo transfer sites of a function's `scl` list (the fixnum
%% instruction indexes xav-a64-addr-tgts records next to its static closure labels), or nil.
% local
% -spec xav_a64_alloc_first_err(list(), list(), xai_str_set(), xai_str_int_map(), xai_str_int_map(), boolean()) -> string() | nil.
xav_a64_alloc_first_err(Scl, Imap, Env, Ext, Am, StrictP) ->
    case (Scl =:= nil orelse Scl =:= []) of
        true -> nil;
        false -> case (not al_truthy(fixnump(al_car(Scl)))) of
            true -> xav_a64_alloc_first_err(al_cdr(Scl), Imap, Env, Ext, Am, StrictP);
            false -> E = xav_a64_alloc_clo_err(Imap, al_car(Scl), Env, Ext, Am, StrictP),
            case (E =:= nil orelse E =:= []) of
                true -> xav_a64_alloc_first_err(al_cdr(Scl), Imap, Env, Ext, Am, StrictP);
                false -> E
            end
        end
    end.

%% Loop of xav-a64-alloc-roots over the remaining `cfgs` with the entry argument masks `am`.
% local
% -spec xav_a64_alloc_roots_loop(list(), xai_str_set(), xai_str_int_map(), xai_str_int_map(), boolean(), any()) -> map().
xav_a64_alloc_roots_loop(Cfgs, Env, Ext, Am, StrictP, Roots) ->
    case (Cfgs =:= nil orelse Cfgs =:= []) of
        true -> Roots;
        false ->
            Nm = al_car(al_car(Cfgs)),
            Cfg = al_cdr(al_car(Cfgs)),
            E = case ((not (is_list(Cfg) andalso Cfg =/= [])) orelse maps:is_key(Nm, Roots)) of
                true -> nil;
                false -> xav_a64_alloc_first_err(al_nth(8, Cfg), al_nth(0, Cfg), Env, Ext, Am, StrictP)
            end,
            xav_a64_alloc_roots_loop(
                al_cdr(Cfgs),
                Env,
                Ext,
                Am,
                StrictP,
                case (E =:= nil orelse E =:= []) of
                    true -> Roots;
                    false -> al_put(Roots, Nm, E)
                end
            )
    end.

%% Environment roots `roots` (xav-a64-env-roots) plus every function of `cfgs` whose rt_alloc_clo under-declares the
%% arity or the captured slots of its closure body (xav-a64-alloc-first-err), mapped to the diagnostic suffix; reported
%% like a root once the function's own body verifies (xav-a64-verify-fns-loop). Reuses precomputed argument masks `am`
%% when non-nil, else computes them only for a dump with an rt_alloc_clo site.
% -spec xav_a64_alloc_roots_with_am(list(), xai_str_set(), xai_str_int_map(), any(), boolean(), any()) -> map().
xav_a64_alloc_roots_with_am(Cfgs, Env, Ext, Am, StrictP, Roots) ->
    case (not al_truthy(xav_list_fold(
        fun(Acc, C) -> case Acc of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_pairp(al_cdr(C)) of
                        true ->
                            xav_list_fold(
                                fun(A, X) -> case A of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> fixnump(X) end end,
                                nil,
                                al_nth(8, al_cdr(C))
                            );
                        false -> nil
                    end
            end end,
        nil,
        Cfgs
    ))) of
        true -> Roots;
        false ->
            xav_a64_alloc_roots_loop(
                Cfgs,
                Env,
                Ext,
                case (Am =:= nil orelse Am =:= []) of
                    true -> xav_a64_arg_masks(Cfgs);
                    false -> Am
                end,
                StrictP,
                Roots
            )
    end.

%% Compatibility wrapper for `xav-a64-alloc-roots-with-am` computing argument masks lazily only when `rt_alloc_clo` is present.
% -spec xav_a64_alloc_roots(list(), xai_str_set(), xai_str_int_map(), boolean(), any()) -> map().
xav_a64_alloc_roots(Cfgs, Env, Ext, StrictP, Roots) ->
    xav_a64_alloc_roots_with_am(Cfgs, Env, Ext, nil, StrictP, Roots).

%% Compute `(values roots am)` where `am` is the dump's entry argument-mask map when `rt_alloc_clo` is present, else nil.
% -spec xav_a64_alloc_roots_am(list(), xai_str_set(), xai_str_int_map(), boolean(), any()) -> {map(), any()}.
xav_a64_alloc_roots_am(Cfgs, Env, Ext, StrictP, Roots) ->
    case (not al_truthy(xav_list_fold(
        fun(Acc, C) -> case Acc of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_pairp(al_cdr(C)) of
                        true ->
                            xav_list_fold(
                                fun(A, X) -> case A of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> fixnump(X) end end,
                                nil,
                                al_nth(8, al_cdr(C))
                            );
                        false -> nil
                    end
            end end,
        nil,
        Cfgs
    ))) of
        true -> {values, Roots, nil};
        false ->
            Am = xav_a64_arg_masks(Cfgs),
            {values, xav_a64_alloc_roots_loop(Cfgs, Env, Ext, Am, StrictP, Roots), Am}
    end.

%% Collect the `(name . cfg)` subgraph of `cfgm` reachable from worklist `wl` via each CFG's `tgts` (slot 6).
% local
% -spec xav_a64_reach_cfgs(list(), map(), xai_str_set(), list()) -> list().
xav_a64_reach_cfgs(Wl, Cfgm, Seen, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Wl),
            case ((not is_list(Nm)) orelse maps:is_key(Nm, Seen) orelse (not maps:is_key(Nm, Cfgm))) of
                true -> xav_a64_reach_cfgs(al_cdr(Wl), Cfgm, Seen, Acc);
                false ->
                    Cfg = maps:get(Nm, Cfgm, nil),
                    case (not (is_list(Cfg) andalso Cfg =/= [])) of
                        true -> xav_a64_reach_cfgs(al_cdr(Wl), Cfgm, al_put(Seen, Nm, true), Acc);
                        false ->
                            xav_a64_reach_cfgs(
                                (al_nth(6, Cfg) ++ al_cdr(Wl)),
                                Cfgm,
                                al_put(Seen, Nm, true),
                                al_cons(al_cons(Nm, Cfg), Acc)
                            )
                    end
            end
    end.

%% Exact entry `x0..x7` live-in bitmask of `tgt` on demand over the reachable subgraph of `cfgm` (255 if absent).
% -spec xav_a64_arg_mask_for(string(), map()) -> integer().
xav_a64_arg_mask_for(Tgt, Cfgm) ->
    case (not maps:is_key(Tgt, Cfgm)) of
        true -> 255;
        false -> al_map_get_or(xav_a64_arg_masks(xav_a64_reach_cfgs([Tgt], Cfgm, #{}, nil)), Tgt, 255)
    end.

%% True when function label `lbl` must name a function of the dump itself: a lifted lambda (`xfn_lam_*`, private to
%% its unit behind any object prefix) or an unprefixed `xfn_*` function; only another unit's exports may be missing.
% -spec xav_amir_fn_same_unit_p(string()) -> boolean().
xav_amir_fn_same_unit_p(Lbl) ->
    P = xav_amir_objpfx_len(Lbl),
    case al_truthy(string_eq_at(Lbl, P, "xfn_")) of
        true ->
            case (P =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    string_eq_at(Lbl, al_wrap((P + 4)), "lam_")
            end;
        false -> nil
    end.

%% True when transfer target `lbl` is a function of the dump that reads x9 on entry: fn-entries holds the key
%% newline + `lbl` (xav-a64-env-cfgs; no function label starts with a newline, and a stray key could only add checks).
%% Only a function entry of the dump can carry the mark, so other labels skip building the key.
% local
% -spec xav_a64_env_fn_p(any(), xai_str_set()) -> boolean().
xav_a64_env_fn_p(Lbl, Env) ->
    (is_list(Lbl) andalso maps:is_key(Lbl, Env) andalso maps:is_key(("\n" ++ Lbl), Env)).

%% True when x9 of `st` still holds the closure this x9 reader was entered with (env-w EN, slot 30).
% local
% -spec xav_a64_env_en_p(list()) -> boolean().
xav_a64_env_en_p(St) ->
    (not ((al_at(St, 30) band 288230376151711744) =:= 0)).

%% Why state `st` may not enter an x9 reader (xav-a64-sink-err; `self-p` a self transfer): guard, static record, then
%% identity (another closure, even a guarded one, may hold fewer captured slots than the body reads).
% local
% -spec xav_a64_env_entry_why(list(), boolean()) -> string().
xav_a64_env_entry_why(St, SelfP) ->
    case ((al_at(St, 11) band 512) =:= 0) of
        true -> "with an x9 that is not a guarded closure";
        false -> case (not ((al_at(St, 25) band 549755814400) =:= 0)) of
            true -> "with a static closure record in x9 (no captured slots)";
            false -> case al_truthy(SelfP) of
                true -> "again with an x9 other than its unmodified entry closure";
                false -> "directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
            end
        end
    end.

%% Marker value in `consts` of a register holding the address of the current x9 reader's own entry (xav-a64-step-consts):
%% a rt_tail_guard target only while x9 is still its unmodified entry closure (xav-a64-env-en-p).
% local
% -spec xav_a64_self_entry_mark() -> integer().
xav_a64_self_entry_mark() ->
    -1152921504606846967.

%% True when `ins` may read GPR x9: as a value operand (xav-a64-gpr-val-read-mask), a memory base or index register, or
%% by a direct transfer to a function of `env` that reads x9 on entry.
% local
% -spec xav_a64_x9_read_p(list(), xai_str_set()) -> boolean().
xav_a64_x9_read_p(Ins, Env) ->
    Op = al_car(Ins),
    case (not ((xav_a64_gpr_val_read_mask(Ins) band 512) =:= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case Op of
                AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'ldar-w'; AlCase_1 =:= 'ldar-h'; AlCase_1 =:= 'ldar-b'; AlCase_1 =:= 'ldaxr-x'; AlCase_1 =:= 'ldaxr-w'; AlCase_1 =:= 'ldaxr-h'; AlCase_1 =:= 'ldaxr-b'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b' -> (xav_i2(Ins) =:= 9);
                AlCase_2 when AlCase_2 =:= 'ldr-rx'; AlCase_2 =:= 'ldr-rw'; AlCase_2 =:= 'ldrsw-rx'; AlCase_2 =:= 'ldr-rh'; AlCase_2 =:= 'ldrsh-rx'; AlCase_2 =:= 'ldr-rb'; AlCase_2 =:= 'ldrsb-rx'; AlCase_2 =:= 'ldr-rd'; AlCase_2 =:= 'ldr-rs'; AlCase_2 =:= 'ldr-rq'; AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb'; AlCase_2 =:= 'str-rd'; AlCase_2 =:= 'str-rs'; AlCase_2 =:= 'str-rq' -> ((xav_i2(Ins) =:= 9) orelse (xav_i3(Ins) =:= 9));
                AlCase_3 when AlCase_3 =:= 'stp-pre'; AlCase_3 =:= 'stp-off'; AlCase_3 =:= 'stp-d-off'; AlCase_3 =:= 'stp-q-off'; AlCase_3 =:= 'ldp-post'; AlCase_3 =:= 'ldp-off'; AlCase_3 =:= 'ldp-d-off'; AlCase_3 =:= 'ldp-q-off'; AlCase_3 =:= 'stlxr-x'; AlCase_3 =:= 'stlxr-w'; AlCase_3 =:= 'stlxr-h'; AlCase_3 =:= 'stlxr-b'; AlCase_3 =:= 'casal-x'; AlCase_3 =:= 'casal-w'; AlCase_3 =:= 'casal-h'; AlCase_3 =:= 'casal-b'; AlCase_3 =:= 'ldaddal-x'; AlCase_3 =:= 'ldaddal-w'; AlCase_3 =:= 'ldaddal-h'; AlCase_3 =:= 'ldaddal-b'; AlCase_3 =:= 'swpal-x'; AlCase_3 =:= 'swpal-w'; AlCase_3 =:= 'swpal-h'; AlCase_3 =:= 'swpal-b'; AlCase_3 =:= 'ldsetal-x'; AlCase_3 =:= 'ldsetal-w'; AlCase_3 =:= 'ldclral-x'; AlCase_3 =:= 'ldclral-w' -> (xav_i3(Ins) =:= 9);
                AlCase_4 when AlCase_4 =:= b; AlCase_4 =:= bl -> xav_a64_env_fn_p(xav_i1(Ins), Env);
                AlCase_5 when AlCase_5 =:= bcond; AlCase_5 =:= cbz; AlCase_5 =:= cbnz -> xav_a64_env_fn_p(xav_i2(Ins), Env);
                AlCase_6 when AlCase_6 =:= tbz; AlCase_6 =:= tbnz -> xav_a64_env_fn_p(xav_i3(Ins), Env);
                _ -> nil
            end
    end.

%% Frame slot (x29-relative byte offset, at least -4096) a store `ins` spills x9 into (`stur-x 9 29 off`, or x9 in an
%% `stp-off` pair through x29), else -1000000: a spill the same block restores untouched (xav-a64-x9-restored-p) only
%% saves x9 around a call (the compiler's slow-path allocation spills) and reads no environment.
% local
% -spec xav_a64_x9_spill_slot(list()) -> integer().
xav_a64_x9_spill_slot(Ins) ->
    Op = al_car(Ins),
    case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso
        (xav_i1(Ins) =:= 9) andalso
        (xav_i2(Ins) =:= 29) andalso
        al_truthy(fixnump(xav_i3(Ins)))) of
        true -> xav_i3(Ins);
        false -> case ((Op =:= 'stp-off') andalso
            (xav_i3(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            (not (xav_i1(Ins) =:= xav_i2(Ins)))) of
            true -> case (xav_i1(Ins) =:= 9) of
                true -> al_wrap((8 * xav_i4(Ins)));
                false -> case (xav_i2(Ins) =:= 9) of
                    true -> al_wrap((al_wrap((8 * xav_i4(Ins))) + 8));
                    false -> -1000000
                end
            end;
            false -> -1000000
        end
    end.

%% Frame byte range `(lo . hi)` accessed through x29 by a 64-bit or pair load/store `ins` (`nil` for any other op):
%% used by xav-a64-x9-restore-idx to verify that nothing between an x9 save and its reload aliases or reads `slot`.
% local
% -spec xav_a64_x29_slot_range(list()) -> any().
xav_a64_x29_slot_range(Ins) ->
    Op = al_car(Ins),
    case (((Op =:= 'ldur-x') orelse
            (Op =:= 'ldr-x') orelse
            (Op =:= 'ldur-d') orelse
            (Op =:= 'ldr-d') orelse
            (Op =:= 'stur-x') orelse
            (Op =:= 'str-x') orelse
            (Op =:= 'stur-d') orelse
            (Op =:= 'str-d')) andalso
        (xav_i2(Ins) =:= 29) andalso
        al_truthy(fixnump(xav_i3(Ins)))) of
        true -> al_cons(xav_i3(Ins), al_wrap((xav_i3(Ins) + 8)));
        false -> case (((Op =:= 'ldp-off') orelse
                (Op =:= 'ldp-d-off') orelse
                (Op =:= 'stp-off') orelse
                (Op =:= 'stp-d-off')) andalso
            (xav_i3(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i4(Ins)))) of
            true -> Lo = al_wrap((8 * xav_i4(Ins))),
            al_cons(Lo, al_wrap((Lo + 16)));
            false -> nil
        end
    end.

%% True when `ins` is any AArch64 memory load or store instruction (other than the safe x29 64-bit/pair forms checked
%% separately): rejecting all other memory ops inside an x9 save/reload window blocks partial-width loads/stores and
%% pre-aliased-base reads of `slot`.
% local
% -spec xav_a64_any_mem_p(list()) -> boolean().
xav_a64_any_mem_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'ldp-d-off'; AlCase_1 =:= 'ldp-q-off'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'ldar-w'; AlCase_1 =:= 'ldar-h'; AlCase_1 =:= 'ldar-b'; AlCase_1 =:= 'ldaxr-x'; AlCase_1 =:= 'ldaxr-w'; AlCase_1 =:= 'ldaxr-h'; AlCase_1 =:= 'ldaxr-b'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b'; AlCase_1 =:= 'stlxr-x'; AlCase_1 =:= 'stlxr-w'; AlCase_1 =:= 'stlxr-h'; AlCase_1 =:= 'stlxr-b'; AlCase_1 =:= 'casal-x'; AlCase_1 =:= 'casal-w'; AlCase_1 =:= 'casal-h'; AlCase_1 =:= 'casal-b'; AlCase_1 =:= 'ldaddal-x'; AlCase_1 =:= 'ldaddal-w'; AlCase_1 =:= 'ldaddal-h'; AlCase_1 =:= 'ldaddal-b'; AlCase_1 =:= 'swpal-x'; AlCase_1 =:= 'swpal-w'; AlCase_1 =:= 'swpal-h'; AlCase_1 =:= 'swpal-b'; AlCase_1 =:= 'ldsetal-x'; AlCase_1 =:= 'ldsetal-w'; AlCase_1 =:= 'ldclral-x'; AlCase_1 =:= 'ldclral-w' -> true;
        _ -> nil
    end.

%% Instruction index in `imap[i..e)` of the matching reload of x9 from frame slot `slot` (x29-relative), or -1 when
%% not cleanly restored: rejects any overlapping x29 load/store, any other memory op (blocking partial-width and
%% aliased-x29 accesses to `slot`), any x9 read, any x29 write/alias, rt_tail_guard, or control-flow op in between.
% local
% -spec xav_a64_x9_restore_idx(list(), integer(), integer(), integer(), xai_str_set()) -> integer().
xav_a64_x9_restore_idx(Imap, I, E, Slot, Env) ->
    case (I >= E) of
        true -> -1;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            Rng = xav_a64_x29_slot_range(Ins),
            Lo = case (is_list(Rng) andalso Rng =/= []) of
                true -> al_car(Rng);
                false -> -1000000
            end,
            Hi = case (is_list(Rng) andalso Rng =/= []) of
                true -> al_cdr(Rng);
                false -> -1000000
            end,
            case (((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) andalso (xav_i1(Ins) =:= 9) andalso (Lo =:= Slot)) of
                true -> I;
                false -> case ((Op =:= 'ldp-off') andalso
                    (xav_i1(Ins) =:= 9) andalso
                    (not (xav_i2(Ins) =:= 9)) andalso
                    (Lo =:= Slot)) of
                    true -> I;
                    false -> case ((Op =:= 'ldp-off') andalso
                        (xav_i2(Ins) =:= 9) andalso
                        (not (xav_i1(Ins) =:= 9)) andalso
                        (al_wrap((Lo + 8)) =:= Slot)) of
                        true -> I;
                        false -> case ((is_list(Rng) andalso Rng =/= []) andalso (Lo < al_wrap((Slot + 8))) andalso (Hi > Slot)) of
                            true -> -1;
                            false -> case ((not (is_list(Rng) andalso Rng =/= [])) andalso al_truthy(xav_a64_any_mem_p(Ins))) of
                                true -> -1;
                                false -> case ((not (is_list(Rng) andalso Rng =/= [])) andalso
                                    (not ((xav_a64_gpr_val_read_mask(Ins) band xav_bit(29)) =:= 0))) of
                                    true -> -1;
                                    false -> case al_truthy(xav_a64_x9_read_p(Ins, Env)) of
                                        true -> -1;
                                        false -> case ((Op =:= 'adr-lbl') andalso (xav_i1(Ins) =:= 10)) of
                                            true -> -1;
                                            false -> case (((Op =:= b) orelse (Op =:= bl)) andalso (xav_i1(Ins) =:= "rt_tail_guard")) of
                                                true -> -1;
                                                false -> case (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(29)) =:= 0)) of
                                                    true -> -1;
                                                    false -> case ((Op =:= lbl) orelse
                                                        (Op =:= b) orelse
                                                        (Op =:= br) orelse
                                                        (Op =:= ret) orelse
                                                        (Op =:= bcond) orelse
                                                        (Op =:= cbz) orelse
                                                        (Op =:= cbnz) orelse
                                                        (Op =:= tbz) orelse
                                                        (Op =:= tbnz)) of
                                                        true -> -1;
                                                        false -> xav_a64_x9_restore_idx(Imap, al_wrap((I + 1)), E, Slot, Env)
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

%% True when instruction `ins` may matter to the x9 liveness of xav-a64-x9-blk-eff: it names register 9 or 10 in some
%% operand (every explicit GPR read, write, spill and `adr-lbl x10` does), or it is a call (bl / blr clobber x9 and
%% x10 implicitly) or a branch whose target may read x9. Any other instruction neither reads nor writes x9 or x10.
% local
% -spec xav_a64_x9_cand_p(list()) -> boolean().
xav_a64_x9_cand_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz -> true;
        _ -> xav_a64_names_9_10_p(al_cdr(Ins))
    end.

%% True when some element of operand list `xs` is the register number 9 or 10.
% local
% -spec xav_a64_names_9_10_p(any()) -> boolean().
xav_a64_names_9_10_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case ((al_car(Xs) =:= 9) orelse (al_car(Xs) =:= 10)) of
            true -> true;
            false -> xav_a64_names_9_10_p(al_cdr(Xs))
        end
    end.

%% True when `imap[i..n)` is a pure AArch64 epilogue restore tail ending in `mov sp, x29; ldp x29, x30, [sp], #16; ret`,
%% crossing shared epilogue labels `(lbl L)` and bounded local branches `(b L)` to tail-merged epilogues.
% local
% -spec xav_a64_x9_epi_tail_p(list(), integer(), integer(), list(), xai_str_int_map(), integer()) -> boolean().
xav_a64_x9_epi_tail_p(Imap, I, N, Bmap, L2b, Hops) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 'mov-rr') andalso
                (xav_i1(Ins) =:= 31) andalso
                (xav_i2(Ins) =:= 29) andalso
                (al_wrap((I + 2)) < N) andalso
                (al_at(Imap, al_wrap((I + 1))) =:= ['ldp-post', 29, 30, 31, 2]) andalso
                (al_at(Imap, al_wrap((I + 2))) =:= [ret])) of
                true -> true;
                false -> case (Op =:= lbl) of
                    true -> xav_a64_x9_epi_tail_p(Imap, al_wrap((I + 1)), N, Bmap, L2b, Hops);
                    false -> case ((Op =:= b) andalso (Hops > 0) andalso maps:is_key(xav_lbl_key(xav_i1(Ins)), L2b)) of
                        true -> Tb = maps:get(xav_lbl_key(xav_i1(Ins)), L2b, nil),
                        xav_a64_x9_epi_tail_p(Imap, al_car(al_at(Bmap, Tb)), N, Bmap, L2b, al_wrap((Hops - 1)));
                        false -> case (((Op =:= 'ldp-off') orelse
                                (Op =:= 'ldp-d-off') orelse
                                (Op =:= 'ldur-x') orelse
                                (Op =:= 'ldr-x') orelse
                                (Op =:= 'ldur-d') orelse
                                (Op =:= 'ldr-d')) andalso
                            (case ((Op =:= 'ldp-off') orelse (Op =:= 'ldp-d-off')) of
                                true -> xav_i3(Ins);
                                false -> xav_i2(Ins)
                            end =:= 29)) of
                            true -> xav_a64_x9_epi_tail_p(Imap, al_wrap((I + 1)), N, Bmap, L2b, Hops);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% True when `ins` is a load from x29-relative `slot` exclusively into `reg` (and not aliasing `reg` with another reg).
% local
% -spec xav_a64_reg_slot_reload_p(list(), integer(), integer()) -> boolean().
xav_a64_reg_slot_reload_p(Ins, Slot, Reg) ->
    Op = al_car(Ins),
    case (((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) andalso
        (xav_i1(Ins) =:= Reg) andalso
        (xav_i2(Ins) =:= 29) andalso
        (xav_i3(Ins) =:= Slot)) of
        true -> true;
        false -> case ((Op =:= 'ldp-off') andalso
            (xav_i3(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            (not (xav_i1(Ins) =:= xav_i2(Ins)))) of
            true -> (((xav_i1(Ins) =:= Reg) andalso (al_wrap((8 * xav_i4(Ins))) =:= Slot)) orelse
                ((xav_i2(Ins) =:= Reg) andalso (al_wrap((al_wrap((8 * xav_i4(Ins))) + 8)) =:= Slot)));
            false -> nil
        end
    end.

%% Base GPR index for any instruction matched by `xav-a64-any-mem-p`, or -1 for non-memory ops.
% local
% -spec xav_a64_any_mem_base(list()) -> integer().
xav_a64_any_mem_base(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldp-post'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'ldp-d-off'; AlCase_1 =:= 'ldp-q-off'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= 'stlxr-x'; AlCase_1 =:= 'stlxr-w'; AlCase_1 =:= 'stlxr-h'; AlCase_1 =:= 'stlxr-b'; AlCase_1 =:= 'casal-x'; AlCase_1 =:= 'casal-w'; AlCase_1 =:= 'casal-h'; AlCase_1 =:= 'casal-b'; AlCase_1 =:= 'ldaddal-x'; AlCase_1 =:= 'ldaddal-w'; AlCase_1 =:= 'ldaddal-h'; AlCase_1 =:= 'ldaddal-b'; AlCase_1 =:= 'swpal-x'; AlCase_1 =:= 'swpal-w'; AlCase_1 =:= 'swpal-h'; AlCase_1 =:= 'swpal-b'; AlCase_1 =:= 'ldsetal-x'; AlCase_1 =:= 'ldsetal-w'; AlCase_1 =:= 'ldclral-x'; AlCase_1 =:= 'ldclral-w' -> xav_i3(Ins);
        AlCase_2 when AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldr-h'; AlCase_2 =:= 'ldrsh-x'; AlCase_2 =:= 'ldr-b'; AlCase_2 =:= 'ldrsb-x'; AlCase_2 =:= 'ldr-d'; AlCase_2 =:= 'ldr-s'; AlCase_2 =:= 'ldr-q'; AlCase_2 =:= 'ldur-x'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldursw-x'; AlCase_2 =:= 'ldur-h'; AlCase_2 =:= 'ldursh-x'; AlCase_2 =:= 'ldur-b'; AlCase_2 =:= 'ldursb-x'; AlCase_2 =:= 'ldur-d'; AlCase_2 =:= 'ldur-s'; AlCase_2 =:= 'ldur-q'; AlCase_2 =:= 'ldr-rx'; AlCase_2 =:= 'ldr-rw'; AlCase_2 =:= 'ldrsw-rx'; AlCase_2 =:= 'ldr-rh'; AlCase_2 =:= 'ldrsh-rx'; AlCase_2 =:= 'ldr-rb'; AlCase_2 =:= 'ldrsb-rx'; AlCase_2 =:= 'ldr-rd'; AlCase_2 =:= 'ldr-rs'; AlCase_2 =:= 'ldr-rq'; AlCase_2 =:= 'str-x'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'str-h'; AlCase_2 =:= 'str-b'; AlCase_2 =:= 'str-d'; AlCase_2 =:= 'str-s'; AlCase_2 =:= 'str-q'; AlCase_2 =:= 'stur-x'; AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'stur-h'; AlCase_2 =:= 'stur-b'; AlCase_2 =:= 'stur-d'; AlCase_2 =:= 'stur-s'; AlCase_2 =:= 'stur-q'; AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb'; AlCase_2 =:= 'str-rd'; AlCase_2 =:= 'str-rs'; AlCase_2 =:= 'str-rq'; AlCase_2 =:= 'ldar-x'; AlCase_2 =:= 'ldar-w'; AlCase_2 =:= 'ldar-h'; AlCase_2 =:= 'ldar-b'; AlCase_2 =:= 'ldaxr-x'; AlCase_2 =:= 'ldaxr-w'; AlCase_2 =:= 'ldaxr-h'; AlCase_2 =:= 'ldaxr-b'; AlCase_2 =:= 'stlr-x'; AlCase_2 =:= 'stlr-w'; AlCase_2 =:= 'stlr-h'; AlCase_2 =:= 'stlr-b' -> xav_i2(Ins);
        _ -> -1
    end.

%% True when `imap[i..n)` never escapes `x29` or aliases `[x29 + slot]` via `sp`, only accesses `[x29 + slot]`
%% via epilogue reloads into `reg`, balances any scratch `(stp-pre r1 r2 31 -2)`/`(ldp-post r1 r2 31 2)` pairs below
%% `sp` (`depth` tracks push depth and must return to 0), sees at least one such epilogue reload (`seen-reload`), and
%% for `reg != 9` (ISR callee-saves of `x1..x7`) never stores a multi-value count `[x28 + 216]`.
% local
% -spec xav_a64_reg_slot_ok_p(list(), integer(), integer(), integer(), integer(), integer(), boolean(), integer(), list(), xai_str_int_map()) -> boolean().
xav_a64_reg_slot_ok_p(Imap, I, N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b) ->
    case (I >= N) of
        true -> case al_truthy(SeenReload) of true -> (Depth =:= 0); false -> nil end;
        false -> case (I =:= SaveIdx) of
            true -> xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b);
            false -> Ins = al_at(Imap, I),
            Op = al_car(Ins),
            Rng = xav_a64_x29_slot_range(Ins),
            case ((not (Reg =:= 9)) andalso
                ((Op =:= 'str-x') orelse (Op =:= 'stur-x')) andalso
                (xav_i2(Ins) =:= 28) andalso
                (xav_i3(Ins) =:= 216)) of
                true -> nil;
                false -> case (not (Rng =:= nil orelse Rng =:= [])) of
                    true -> case ((al_car(Rng) < al_wrap((Slot + 8))) andalso (al_cdr(Rng) > Slot)) of
                        true ->
                            case al_truthy(xav_a64_reg_slot_reload_p(Ins, Slot, Reg)) of
                                true ->
                                    case al_truthy(xav_a64_x9_epi_tail_p(Imap, al_wrap((I + 1)), N, Bmap, L2b, 4)) of
                                        true ->
                                            xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, true, Depth, Bmap, L2b);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b)
                    end;
                    false -> case (Op =:= lbl) of
                        true -> xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b);
                        false -> case ((I < SaveIdx) andalso
                            ((Ins =:= ['stp-pre', 29, 30, 31, -2]) orelse
                                (Ins =:= ['mov-rr', 29, 31]) orelse
                                (((Op =:= 'sub-i') orelse (Op =:= 'sub-i12') orelse (Op =:= 'sub-ext')) andalso
                                    (xav_i1(Ins) =:= 31) andalso
                                    (xav_i2(Ins) =:= 31)))) of
                            true -> xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b);
                            false -> case ((I > SaveIdx) andalso
                                (Ins =:= ['mov-rr', 31, 29]) andalso
                                (al_wrap((I + 2)) < N) andalso
                                (al_at(Imap, al_wrap((I + 1))) =:= ['ldp-post', 29, 30, 31, 2]) andalso
                                (al_at(Imap, al_wrap((I + 2))) =:= [ret])) of
                                true -> xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b);
                                false -> case ((I > SaveIdx) andalso
                                    (Ins =:= ['ldp-post', 29, 30, 31, 2]) andalso
                                    (I > 0) andalso
                                    (al_at(Imap, al_wrap((I - 1))) =:= ['mov-rr', 31, 29]) andalso
                                    (al_wrap((I + 1)) < N) andalso
                                    (al_at(Imap, al_wrap((I + 1))) =:= [ret])) of
                                    true -> xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b);
                                    false -> case ((I > SaveIdx) andalso
                                        (Op =:= 'stp-pre') andalso
                                        (xav_i3(Ins) =:= 31) andalso
                                        (xav_i4(Ins) =:= -2) andalso
                                        (not (xav_i1(Ins) =:= 29)) andalso
                                        (not (xav_i2(Ins) =:= 29)) andalso
                                        (not (xav_i1(Ins) =:= 31)) andalso
                                        (not (xav_i2(Ins) =:= 31))) of
                                        true -> xav_a64_reg_slot_ok_p(
                                            Imap,
                                            al_wrap((I + 1)),
                                            N,
                                            SaveIdx,
                                            Slot,
                                            Reg,
                                            SeenReload,
                                            al_wrap((Depth + 1)),
                                            Bmap,
                                            L2b
                                        );
                                        false -> case ((I > SaveIdx) andalso
                                            (Depth > 0) andalso
                                            (Op =:= 'ldp-post') andalso
                                            (xav_i3(Ins) =:= 31) andalso
                                            (xav_i4(Ins) =:= 2) andalso
                                            (not (xav_i1(Ins) =:= 29)) andalso
                                            (not (xav_i2(Ins) =:= 29)) andalso
                                            (not (xav_i1(Ins) =:= 31)) andalso
                                            (not (xav_i2(Ins) =:= 31))) of
                                            true -> xav_a64_reg_slot_ok_p(
                                                Imap,
                                                al_wrap((I + 1)),
                                                N,
                                                SaveIdx,
                                                Slot,
                                                Reg,
                                                SeenReload,
                                                al_wrap((Depth - 1)),
                                                Bmap,
                                                L2b
                                            );
                                            false -> case ((Op =:= 'stp-pre') orelse (Op =:= 'ldp-post')) of
                                                true -> nil;
                                                false -> case al_truthy(xav_a64_any_mem_p(Ins)) of
                                                    true -> B = xav_a64_any_mem_base(Ins),
                                                    Ix = xav_a64_any_mem_idx_reg(Ins),
                                                    case ((B =:= 29) orelse
                                                        (B =:= 31) orelse
                                                        (Ix =:= 29) orelse
                                                        (not ((xav_a64_gpr_val_read_mask(Ins) band (xav_bit(29) bor xav_bit(31))) =:= 0)) orelse
                                                        (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(29)) =:= 0))) of
                                                        true -> nil;
                                                        false -> xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b)
                                                    end;
                                                    false -> case ((not ((xav_a64_gpr_val_read_mask(Ins) band (xav_bit(29) bor xav_bit(31))) =:= 0)) orelse
                                                        (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(29)) =:= 0)) orelse
                                                        (al_truthy(case Op of
                                                                AlCase_1 when AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-ext'; AlCase_1 =:= 'sub-ext' -> true;
                                                                _ -> nil
                                                            end) andalso
                                                            (xav_i1(Ins) =:= 31))) of
                                                        true -> nil;
                                                        false -> xav_a64_reg_slot_ok_p(Imap, al_wrap((I + 1)), N, SaveIdx, Slot, Reg, SeenReload, Depth, Bmap, L2b)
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

%% Index GPR for register-indexed AArch64 loads/stores (`ldr-r*`/`str-r*`), or -1 for all other instructions.
% local
% -spec xav_a64_any_mem_idx_reg(list()) -> integer().
xav_a64_any_mem_idx_reg(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq' -> xav_i3(Ins);
        _ -> -1
    end.

%% x9 effect of the instructions `imap[i..e)` of a block: 1 when one may read the x9 the block was entered with
%% (xav-a64-x9-read-p, or a rt_tail_guard transfer while x10 holds a same-block `adr-lbl` of an x9 reader, `x10e`),
%% 2 when x9 is overwritten first, 0 when neither; a frame spill of x9 cleanly restored in the same block (or an ISR
%% prologue callee-save in block 0 restored only in epilogue tails) is treated as a pass-through.
% local
% -spec xav_a64_x9_blk_eff(list(), integer(), integer(), xai_str_set(), boolean(), boolean(), list(), xai_str_int_map()) -> integer().
xav_a64_x9_blk_eff(Imap, I, E, Env, X10e, EntryP, Bmap, L2b) ->
    case (I >= E) of
        true -> 0;
        false -> case (not al_truthy(xav_a64_x9_cand_p(al_at(Imap, I)))) of
            true -> xav_a64_x9_blk_eff(Imap, al_wrap((I + 1)), E, Env, X10e, EntryP, Bmap, L2b);
            false -> Ins = al_at(Imap, I),
            Op = al_car(Ins),
            Wm = xav_a64_gpr_write_mask(Ins),
            Sl = xav_a64_x9_spill_slot(Ins),
            Ri = case (Sl >= -4096) of
                true -> xav_a64_x9_restore_idx(Imap, al_wrap((I + 1)), E, Sl, Env);
                false -> -1
            end,
            case (Ri >= 0) of
                true -> xav_a64_x9_blk_eff(Imap, al_wrap((Ri + 1)), E, Env, X10e, EntryP, Bmap, L2b);
                false -> case (al_truthy(EntryP) andalso
                    (Sl >= -4096) andalso
                    (Sl =< -8) andalso
                    al_truthy(xav_a64_reg_slot_ok_p(Imap, 0, al_len(Imap), I, Sl, 9, nil, 0, Bmap, L2b))) of
                    true -> xav_a64_x9_blk_eff(Imap, al_wrap((I + 1)), E, Env, X10e, nil, Bmap, L2b);
                    false -> case (al_truthy(xav_a64_x9_read_p(Ins, Env)) orelse
                        (al_truthy(X10e) andalso
                            ((Op =:= b) orelse (Op =:= bl)) andalso
                            (xav_i1(Ins) =:= "rt_tail_guard"))) of
                        true -> 1;
                        false -> case (not ((Wm band 512) =:= 0)) of
                            true -> 2;
                            false -> xav_a64_x9_blk_eff(
                                Imap,
                                al_wrap((I + 1)),
                                E,
                                Env,
                                case ((Op =:= 'adr-lbl') andalso (xav_i1(Ins) =:= 10)) of
                                    true -> xav_a64_env_fn_p(xav_i2(Ins), Env);
                                    false -> case (not ((Wm band 1024) =:= 0)) of
                                        true -> nil;
                                        false -> X10e
                                    end
                                end,
                                EntryP,
                                Bmap,
                                L2b
                            )
                        end
                    end
                end
            end
        end
    end.

%% CFG successors of block `b` (of `nb`, `bmap` holding `(s . e)` ranges) for the x9 liveness pre-pass: its local branch
%% targets and fallthrough, the jump-table arms after a `br` (xav-a64-br-arms; a `br` outside a verified dispatch
%% leaves the function), and the address-taken blocks `addr` (catch handlers, entered by the unwinder from any throw point).
% local
% -spec xav_a64_x9_succs(list(), list(), integer(), integer(), xai_str_int_map(), list(), list()) -> list().
xav_a64_x9_succs(Imap, Bmap, B, Nb, L2b, Addr, Jt) ->
    Ins = al_at(Imap, al_wrap((al_cdr(al_at(Bmap, B)) - 1))),
    Op = al_car(Ins),
    Tl = case Op of
        b -> xav_i1(Ins);
        AlCase_1 when AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz -> xav_i2(Ins);
        AlCase_2 when AlCase_2 =:= tbz; AlCase_2 =:= tbnz -> xav_i3(Ins);
        _ -> nil
    end,
    Tb = case ((not (Tl =:= nil orelse Tl =:= [])) andalso maps:is_key(xav_lbl_key(Tl), L2b)) of
        true -> [maps:get(xav_lbl_key(Tl), L2b, nil)];
        false -> nil
    end,
    Fall = case (al_wrap((B + 1)) < Nb) of
        true -> [al_wrap((B + 1))];
        false -> nil
    end,
    (Addr ++ case Op of
    b -> Tb;
    AlCase_3 when AlCase_3 =:= bcond; AlCase_3 =:= cbz; AlCase_3 =:= cbnz; AlCase_3 =:= tbz; AlCase_3 =:= tbnz -> (Tb ++ Fall);
    br -> xav_a64_br_arms(Imap, al_car(al_at(Bmap, B)), al_wrap((al_cdr(al_at(Bmap, B)) - 1)), Jt);
    AlCase_4 when AlCase_4 =:= ret; AlCase_4 =:= brk -> nil;
    _ -> Fall
end).

%% Successor blocks of the `br` at `imap[i0]` (its block starts at `s`) under the arms `jt` (xav-a64-jt-blks): a
%% dispatch through table T (xav-a64-match-jtbl-br; xav-a64-verify-fn proves its index inside T's span) reaches only
%% T's own arms, and any other `br` keeps every arm of every table.
% local
% -spec xav_a64_br_arms(list(), integer(), integer(), list()) -> list().
xav_a64_br_arms(Imap, S, I0, Jt) ->
    R = xav_i1(al_at(Imap, I0)),
    case (not al_truthy(fixnump(R))) of
        true -> al_at(Jt, 0);
        false ->
            {values, IsJt, Tlbl, _Ir} = xav_a64_match_jtbl_br(Imap, S, I0, R),
            case (al_truthy(IsJt) andalso maps:is_key(Tlbl, al_at(Jt, 1))) of
                true -> maps:get(Tlbl, al_at(Jt, 1), nil);
                false -> al_at(Jt, 0)
            end
    end.

%% Arm blocks of the function's jump-table metadata `jtbls` (`(xjtbl_* lbl ...)` lists) as `#(all by)`: `all` those of
%% every table and `by` each table label's own (the union over repeated metadata entries of one label).
% local
% -spec xav_a64_jt_blks(any(), xai_str_int_map(), list(), any()) -> list().
xav_a64_jt_blks(Jtbls, L2b, All, By) ->
    case (not (is_list(Jtbls) andalso Jtbls =/= [])) of
        true -> al_vec([All, By]);
        false ->
            Tb = al_car(Jtbls),
            Bs = case (is_list(Tb) andalso Tb =/= []) of
                true ->
                    xav_list_fold(
                        fun(A, L) -> case maps:is_key(xav_lbl_key(L), L2b) of
                                true -> al_cons(maps:get(xav_lbl_key(L), L2b, nil), A);
                                false -> A
                            end end,
                        nil,
                        al_cdr(Tb)
                    );
                false -> nil
            end,
            xav_a64_jt_blks(
                al_cdr(Jtbls),
                L2b,
                (Bs ++ All),
                case ((is_list(Tb) andalso Tb =/= []) andalso is_list(al_car(Tb))) of
                    true -> al_put(By, al_car(Tb), (Bs ++ al_map_get_or(By, al_car(Tb), nil)));
                    false -> By
                end
            )
    end.

%% One backward pass of the x9 liveness of a function: the blocks from `b` down to 0 joining `live` (a set), returning
%% `(values live changed)`.
% local
% -spec xav_a64_x9_pass(list(), integer(), xai_str_set(), xai_int_set(), boolean()) -> {xai_int_set(), boolean()}.
xav_a64_x9_pass(Cfg, B, Env, Live, Changed) ->
    case (B < 0) of
        true -> {values, Live, Changed};
        false ->
            Imap = al_nth(0, Cfg),
            Bmap = al_nth(1, Cfg),
            Nb = al_nth(2, Cfg),
            L2b = al_nth(3, Cfg),
            Addr = al_nth(4, Cfg),
            Jt = al_nth(5, Cfg),
            Eff = case maps:is_key(B, Live) of
                true -> 3;
                false ->
                    xav_a64_x9_blk_eff(
                        Imap,
                        al_car(al_at(Bmap, B)),
                        al_cdr(al_at(Bmap, B)),
                        Env,
                        nil,
                        (B =:= 0),
                        Bmap,
                        L2b
                    )
            end,
            On = case (Eff =:= 1) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Eff =:= 0) of
                        true ->
                            xav_list_fold(
                                fun(Acc, Sb) -> case Acc of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            maps:is_key(Sb, Live)
                                    end end,
                                nil,
                                xav_a64_x9_succs(Imap, Bmap, B, Nb, L2b, Addr, Jt)
                            );
                        false -> nil
                    end
            end,
            case ((not (Eff =:= 3)) andalso al_truthy(On)) of
                true -> xav_a64_x9_pass(Cfg, al_wrap((B - 1)), Env, al_put(Live, B, true), true);
                false -> xav_a64_x9_pass(Cfg, al_wrap((B - 1)), Env, Live, Changed)
            end
    end.

%% True when the function of `cfg` (xav-a64-x9-cfg) may read the x9 it was entered with on some path (backward passes
%% until no block changes; a pass budget `k` that runs out answers t, fail closed).
% local
% -spec xav_a64_x9_live_in_p(list(), xai_str_set(), xai_int_set(), integer()) -> boolean().
xav_a64_x9_live_in_p(Cfg, Env, Live, K) ->
    {values, Nlive, Ch} = xav_a64_x9_pass(Cfg, al_wrap((al_nth(2, Cfg) - 1)), Env, Live, nil),
    case maps:is_key(0, Nlive) of
        true -> true;
        false -> case (not al_truthy(Ch)) of
            true -> nil;
            false -> case (K > 0) of
                true -> xav_a64_x9_live_in_p(Cfg, Env, Nlive, al_wrap((K - 1)));
                false -> true
            end
        end
    end.

%% Liveness CFG `(imap bmap nb l2b addr jt tgts llbls scl)` of the function entry `fe`, or nil when it is malformed or
%% fails the operand pre-check (xav-a64-verify-fn rejects it then); `tgts` the labels its transfers and `adr-lbl`s name
%% and `scl` the static closure records its `adr-lbl`s name (xav-a64-addr-tgts), and the whole CFG is reused by
%% xav-a64-verify-fn instead of indexing the function twice.
% local
% -spec xav_a64_x9_cfg(any(), boolean()) -> list().
xav_a64_x9_cfg(Fe, StrictP) ->
    case (not ((is_list(Fe) andalso Fe =/= []) andalso
        (xav_list_len(Fe) >= 5) andalso
        is_list(al_nth(0, Fe)) andalso
        al_pairp(al_nth(4, Fe)))) of
        true -> nil;
        false ->
            Insts = al_nth(4, Fe),
            Imap = al_apply(vec, Insts),
            N = al_len(Imap),
            case (not (xav_a64_precheck_loop(Imap, 0, N, nil, al_nth(0, Fe), StrictP) =:= "")) of
                true -> nil;
                false ->
                    Ix = xav_a64_index_loop(Insts, 0, 0, 0, nil, nil, #{}, #{}),
                    Bmap = al_apply(vec, al_nth(0, Ix)),
                    L2b = al_nth(1, Ix),
                    {values, Addr, Tgts, Scl} = xav_a64_addr_tgts(Imap, 0, N, L2b, al_nth(0, Fe), nil, nil, nil),
                    [
                        Imap,
                        Bmap,
                        al_len(Bmap),
                        L2b,
                        Addr,
                        xav_a64_jt_blks(
                            case (xav_list_len(Fe) >= 6) of
                                true -> al_nth(5, Fe);
                                false -> nil
                            end,
                            L2b,
                            nil,
                            #{}
                        ),
                        Tgts,
                        al_nth(2, Ix),
                        lists:reverse(Scl)
                    ]
            end
    end.

%% One walk over `imap[i..n)` (function `fn`): (values addr tgts scl), `addr` the blocks of the local labels that
%% `adr-lbl` / `adr-lbl-add` take the address of (catch handlers, xav-a64-x9-succs), `tgts` the labels other than `fn`
%% that the transfers (b, bl, b.cond, cbz/cbnz, tbz/tbnz) and `adr-lbl`s name: the functions whose x9 summary can change
%% this function's (its callees and rt_tail_guard targets), and the references that give a function a verified caller
%% (xav-a64-env-roots), and `scl` the static closure records (`xclo_*` / `xclo:*`) the `adr-lbl`s name (xav-sclo-roots)
%% and the indexes of the transfers to rt_alloc_clo (xav-a64-alloc-roots).
% local
% -spec xav_a64_addr_tgts(list(), integer(), integer(), xai_str_int_map(), string(), list(), list(), list()) -> any().
xav_a64_addr_tgts(Imap, I, N, L2b, Fn, Addr, Tgts, Scl) ->
    case (I >= N) of
        true -> {values, Addr, Tgts, Scl};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            L = case Op of
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= bl -> xav_i1(Ins);
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= cbz; AlCase_2 =:= cbnz; AlCase_2 =:= 'adr-lbl'; AlCase_2 =:= 'adr-lbl-add' -> xav_i2(Ins);
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= tbnz -> xav_i3(Ins);
                _ -> nil
            end,
            Adr = ((Op =:= 'adr-lbl') orelse (Op =:= 'adr-lbl-add')),
            xav_a64_addr_tgts(
                Imap,
                al_wrap((I + 1)),
                N,
                L2b,
                Fn,
                case (al_truthy(Adr) andalso maps:is_key(xav_lbl_key(L), L2b)) of
                    true -> al_cons(maps:get(xav_lbl_key(L), L2b, nil), Addr);
                    false -> Addr
                end,
                case (is_list(L) andalso (not (L =:= Fn))) of
                    true -> al_cons(L, Tgts);
                    false -> Tgts
                end,
                case (al_truthy(Adr) andalso is_list(L) andalso (string_find(L, "xclo", 0) >= 0)) of
                    true -> al_cons(L, Scl);
                    false -> case ((not al_truthy(Adr)) andalso (L =:= "rt_alloc_clo")) of
                        true -> al_cons(I, Scl);
                        false -> Scl
                    end
                end
            )
    end.

%% True when some label of `ts` is in `fresh` (the functions the previous round marked).
% local
% -spec xav_a64_any_fresh_p(list(), xai_str_set()) -> boolean().
xav_a64_any_fresh_p(Ts, Fresh) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Ts), Fresh) of
            true -> true;
            false -> xav_a64_any_fresh_p(al_cdr(Ts), Fresh)
        end
    end.

%% One round of the inter-procedural x9 summary: mark in `env` (xav-a64-env-fn-p) every function of `cfgs` (`(name . cfg)` pairs)
%% that reads x9 on entry, transfers to such a function included; `(values env added)`. Only the first round (`fresh`
%% nil) evaluates every function: a later one re-evaluates only a function naming one that the previous round added
%% (`fresh`), since nothing else its liveness reads has changed.
% local
% -spec xav_a64_env_round(list(), xai_str_set(), any(), xai_str_set()) -> {xai_str_set(), xai_str_set()}.
xav_a64_env_round(Cfgs, Env, Fresh, Added) ->
    case (Cfgs =:= nil orelse Cfgs =:= []) of
        true -> {values, Env, Added};
        false ->
            Nm = al_car(al_car(Cfgs)),
            Cfg = al_cdr(al_car(Cfgs)),
            case ((Cfg =:= nil orelse Cfg =:= []) orelse
                al_truthy(xav_a64_env_fn_p(Nm, Env)) orelse
                ((not (Fresh =:= nil orelse Fresh =:= [])) andalso
                    (not al_truthy(xav_a64_any_fresh_p(al_nth(6, Cfg), Fresh)))) orelse
                (not al_truthy(xav_a64_x9_live_in_p(Cfg, Env, #{}, al_wrap((al_nth(2, Cfg) + 2)))))) of
                true -> xav_a64_env_round(al_cdr(Cfgs), Env, Fresh, Added);
                false -> xav_a64_env_round(al_cdr(Cfgs), al_put(Env, ("\n" ++ Nm), true), Fresh, al_put(Added, Nm, true))
            end
    end.

%% First round of the inter-procedural x9 summary fused with building the liveness CFGs, so each function's code is
%% walked while it is still cache-hot: (values cfgs env added), `cfgs` the `(name . cfg)` pairs (xav-a64-x9-cfg) of the
%% dump functions `fents`, `env` the function entries with every function found to read x9 on entry marked
%% (xav-a64-env-fn-p, as in xav-a64-env-round), and `added` the functions this round marked.
% -spec xav_a64_env_cfgs(any(), xai_str_set(), boolean()) -> {list(), xai_str_set(), xai_str_set()}.
xav_a64_env_cfgs(Fents, Env, StrictP) ->
    xav_a64_env_cfgs_loop(
        case (is_list(Fents) andalso Fents =/= []) of
            true -> Fents;
            false -> nil
        end,
        nil,
        Env,
        #{},
        StrictP
    ).

%% Loop of xav-a64-env-cfgs over the remaining entries `fents`.
% local
% -spec xav_a64_env_cfgs_loop(list(), list(), xai_str_set(), xai_str_set(), boolean()) -> {list(), xai_str_set(), xai_str_set()}.
xav_a64_env_cfgs_loop(Fents, Cfgs, Env, Added, StrictP) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> {values, Cfgs, Env, Added};
        false ->
            Fe = al_car(Fents),
            Nm = case (is_list(Fe) andalso Fe =/= []) of
                true -> al_car(Fe);
                false -> nil
            end,
            Cfg = xav_a64_x9_cfg(Fe, StrictP),
            case ((is_list(Cfg) andalso Cfg =/= []) andalso
                is_list(Nm) andalso
                (not al_truthy(xav_a64_env_fn_p(Nm, Env))) andalso
                al_truthy(xav_a64_x9_live_in_p(Cfg, Env, #{}, al_wrap((al_nth(2, Cfg) + 2))))) of
                true ->
                    xav_a64_env_cfgs_loop(
                        al_cdr(Fents),
                        al_cons(al_cons(Nm, Cfg), Cfgs),
                        al_put(Env, ("\n" ++ Nm), true),
                        al_put(Added, Nm, true),
                        StrictP
                    );
                false -> xav_a64_env_cfgs_loop(al_cdr(Fents), al_cons(al_cons(Nm, Cfg), Cfgs), Env, Added, StrictP)
            end
    end.

%% Environment readers of an AArch64 dump with no verified producer (xav-env-ungrounded over the liveness CFGs `cfgs`,
%% whose targets are the labels each function transfers to or takes the address of; `env` the x9 readers of
%% xav-a64-env-fix-rounds), value t, plus the functions whose `adr-lbl` / `adr-lbl-add` name a refused static closure
%% record (xav-sclo-roots over each CFG's `scl`, value its diagnostic), as on x86-64.
% -spec xav_a64_env_roots(list(), xai_str_set(), boolean()) -> map().
xav_a64_env_roots(Cfgs, Env, StrictP) ->
    Adjl = xav_list_fold(
        fun(Acc, C) -> al_cons(al_cons(al_car(C), case al_pairp(al_cdr(C)) of
            true -> al_nth(6, al_cdr(C));
            false -> nil
        end), Acc) end,
        nil,
        Cfgs
    ),
    Refs = xav_list_fold(
        fun(Acc_1, C_1) -> case (al_pairp(al_cdr(C_1)) andalso al_pairp(al_nth(8, al_cdr(C_1)))) of
                true -> al_cons(al_cons(al_car(C_1), al_nth(8, al_cdr(C_1))), Acc_1);
                false -> Acc_1
            end end,
        nil,
        Cfgs
    ),
    Readers = xav_list_fold(
        fun(Acc_2, C_2) -> case al_truthy(xav_a64_env_fn_p(al_car(C_2), Env)) of
                true -> al_put(Acc_2, al_car(C_2), true);
                false -> Acc_2
            end end,
        #{},
        Cfgs
    ),
    xav_sclo_roots(Refs, nil, Env, Readers, "x9", StrictP, xav_env_ungrounded(Adjl, Readers)).

%% Function entries `env` marked (xav-a64-env-fn-p) for each function of `cfgs` that reads x9 (its closure
%% environment) on entry, a least fixed point over direct and tail transfers: after the first round (xav-a64-env-cfgs),
%% iterate xav-a64-env-round from the functions `fresh` the previous round added until a round adds none or `k` rounds
%% ran. A function that loads through or computes from its entry x9 is found in the first round; a summary that has not
%% converged can only miss functions that merely forward x9 to a reader, whose own forwarding transfer then fails
%% xav-a64-sink-err, so it never accepts more.
% -spec xav_a64_env_fix_rounds(list(), xai_str_set(), any(), integer()) -> xai_str_set().
xav_a64_env_fix_rounds(Cfgs, Env, Fresh, K) ->
    {values, Env2, Added} = xav_a64_env_round(Cfgs, Env, Fresh, #{}),
    case ((al_len(Added) > 0) andalso (K > 0)) of
        true -> xav_a64_env_fix_rounds(Cfgs, Env2, Added, al_wrap((K - 1)));
        false -> Env2
    end.

%% Scan one `mir-nhr` function's instruction list for IPRA eligibility and local written caller-saved GPR mask:
%% returns `(values w0 deps)` with `w0 = -1` if disqualified.
% local
% -spec xav_amir_ipra_scan_insts(list(), integer(), integer(), any(), xai_str_int_map(), xai_str_int_map(), any(), integer(), list()) -> {integer(), list()}.
xav_amir_ipra_scan_insts(Insts, Idx, BlkStart, Imap, L2b, MirNhr, Jtbls, W0, Deps) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> {values, W0, Deps};
        false -> case (not al_pairp(al_car(Insts))) of
            true -> {values, -1, nil};
            false -> Ins = al_car(Insts),
            Op = al_car(Ins),
            NextBs = case ((Op =:= 0) orelse
                (Op =:= 5) orelse
                (Op =:= 6) orelse
                (Op =:= 7) orelse
                (Op =:= 8) orelse
                (Op =:= 21) orelse
                (Op =:= 60)) of
                true -> al_wrap((Idx + 1));
                false -> BlkStart
            end,
            {values, _Rm, _Wm, Xrm, Xwm} = xav_amir_rw_masks(Ins),
            case ((Op =:= 53) orelse
                (Op =:= 54) orelse
                (Op =:= 55) orelse
                (Op =:= 243) orelse
                (Op =:= 244) orelse
                (Op =:= 59) orelse
                (Op =:= 70) orelse
                (Op =:= 71) orelse
                (Op =:= 103) orelse
                (Op =:= 104) orelse
                (Op =:= 105) orelse
                (Op =:= 150) orelse
                (Op =:= 177) orelse
                (Op =:= 178) orelse
                (Op =:= 180) orelse
                (not ((Xrm bor Xwm) =:= 0))) of
                true -> {values, -1, nil};
                false -> case (Op =:= 60) of
                    true -> Tlbl = case ((is_list(Jtbls) andalso Jtbls =/= []) andalso (not (Imap =:= nil orelse Imap =:= []))) of
                        true -> xav_amir_jtbl_find_mov(Imap, BlkStart, al_wrap((Idx - 1)), xav_i1(Ins), 3);
                        false -> nil
                    end,
                    case ((not (Tlbl =:= nil orelse Tlbl =:= [])) andalso
                        al_truthy(xav_amir_jtbl_meta_local_p(Jtbls, Tlbl, L2b))) of
                        true ->
                            xav_amir_ipra_scan_insts(
                                al_cdr(Insts),
                                al_wrap((Idx + 1)),
                                NextBs,
                                Imap,
                                L2b,
                                MirNhr,
                                Jtbls,
                                W0,
                                Deps
                            );
                        false -> {values, -1, nil}
                    end;
                    false -> case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) of
                        true -> Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> xav_i2(Ins);
                            false -> xav_i1(Ins)
                        end,
                        case ((not (Op =:= 9)) andalso maps:is_key(xav_lbl_key(Tgt), L2b)) of
                            true -> xav_amir_ipra_scan_insts(
                                al_cdr(Insts),
                                al_wrap((Idx + 1)),
                                NextBs,
                                Imap,
                                L2b,
                                MirNhr,
                                Jtbls,
                                W0,
                                Deps
                            );
                            false -> case (is_list(Tgt) andalso al_truthy(xav_amir_ipra_noreturn_p(Tgt))) of
                                true -> xav_amir_ipra_scan_insts(
                                    al_cdr(Insts),
                                    al_wrap((Idx + 1)),
                                    NextBs,
                                    Imap,
                                    L2b,
                                    MirNhr,
                                    Jtbls,
                                    W0,
                                    Deps
                                );
                                false -> case (is_list(Tgt) andalso maps:is_key(Tgt, MirNhr)) of
                                    true -> xav_amir_ipra_scan_insts(
                                        al_cdr(Insts),
                                        al_wrap((Idx + 1)),
                                        NextBs,
                                        Imap,
                                        L2b,
                                        MirNhr,
                                        Jtbls,
                                        W0,
                                        al_cons(Tgt, Deps)
                                    );
                                    false -> {values, -1, nil}
                                end
                            end
                        end;
                        false -> Iw = (xav_gpr_write_superset(Ins) band 4039),
                        xav_amir_ipra_scan_insts(
                            al_cdr(Insts),
                            al_wrap((Idx + 1)),
                            NextBs,
                            Imap,
                            L2b,
                            MirNhr,
                            Jtbls,
                            (W0 bor Iw),
                            Deps
                        )
                    end
                end
            end
        end
    end.

%% Collect optimistic IPRA candidates (`wmap`: fn -> local caller-saved write mask) and callee edges across `fents`.
% local
% -spec xav_amir_ipra_init(list(), xai_str_int_map(), map(), xai_str_int_map(), list()) -> {xai_str_int_map(), list()}.
xav_amir_ipra_init(Fents, MirNhr, Icache, Wmap, Edges) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> {values, Wmap, Edges};
        false ->
            Fe = al_car(Fents),
            Flen = case (is_list(Fe) andalso Fe =/= []) of
                true -> xav_list_len(Fe);
                false -> -1
            end,
            Nm = case (Flen >= 5) of
                true -> al_str(al_nth(0, Fe));
                false -> nil
            end,
            case ((Nm =:= nil orelse Nm =:= []) orelse
                (not maps:is_key(Nm, MirNhr)) orelse
                (Icache =:= nil orelse Icache =:= []) orelse
                (not maps:is_key(Nm, Icache))) of
                true -> xav_amir_ipra_init(al_cdr(Fents), MirNhr, Icache, Wmap, Edges);
                false ->
                    Ix = maps:get(Nm, Icache, nil),
                    Imap = al_nth(1, Ix),
                    L2b = al_nth(4, Ix),
                    Jtbls = case (Flen =:= 6) of
                        true -> al_nth(5, Fe);
                        false -> nil
                    end,
                    {values, W0, Deps} = xav_amir_ipra_scan_insts(al_nth(4, Fe), 0, 0, Imap, L2b, MirNhr, Jtbls, 0, nil),
                    case (W0 < 0) of
                        true -> xav_amir_ipra_init(al_cdr(Fents), MirNhr, Icache, Wmap, Edges);
                        false ->
                            xav_amir_ipra_init(
                                al_cdr(Fents),
                                MirNhr,
                                Icache,
                                al_put(Wmap, Nm, W0),
                                case (Deps =:= nil orelse Deps =:= []) of
                                    true -> Edges;
                                    false -> al_cons(al_cons(Nm, Deps), Edges)
                                end
                            )
                    end
            end
    end.

%% True when every callee target in `ds` remains in IPRA map `wmap`.
% local
% -spec xav_amir_ipra_deps_ok_p(list(), xai_str_int_map()) -> boolean().
xav_amir_ipra_deps_ok_p(Ds, Wmap) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Ds), Wmap)) of
            true -> nil;
            false -> xav_amir_ipra_deps_ok_p(al_cdr(Ds), Wmap)
        end
    end.

%% One GFP eligibility pruning pass over IPRA callee edges: drops any function calling a disqualified callee.
% local
% -spec xav_amir_ipra_prune_pass(list(), xai_str_int_map(), list(), boolean()) -> {xai_str_int_map(), list(), boolean()}.
xav_amir_ipra_prune_pass(Edges, Wmap, Keep, Chg) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> {values, Wmap, Keep, Chg};
        false ->
            E = al_car(Edges),
            Nm = al_car(E),
            case (not maps:is_key(Nm, Wmap)) of
                true -> xav_amir_ipra_prune_pass(al_cdr(Edges), Wmap, Keep, Chg);
                false -> case al_truthy(xav_amir_ipra_deps_ok_p(al_cdr(E), Wmap)) of
                    true -> xav_amir_ipra_prune_pass(al_cdr(Edges), Wmap, al_cons(E, Keep), Chg);
                    false -> xav_amir_ipra_prune_pass(al_cdr(Edges), maps:remove(Nm, Wmap), Keep, true)
                end
            end
    end.

%% Iterate IPRA GFP pruning until all surviving functions call only surviving IPRA functions.
% local
% -spec xav_amir_ipra_prune_fix(list(), xai_str_int_map()) -> {xai_str_int_map(), list()}.
xav_amir_ipra_prune_fix(Edges, Wmap) ->
    {values, W2, K2, Chg} = xav_amir_ipra_prune_pass(Edges, Wmap, nil, nil),
    case al_truthy(Chg) of
        true -> xav_amir_ipra_prune_fix(K2, W2);
        false -> {values, W2, K2}
    end.

%% Bitwise OR of `wmap[t]` over all callee labels `ds`.
% local
% -spec xav_amir_ipra_union_deps(list(), xai_str_int_map(), integer()) -> integer().
xav_amir_ipra_union_deps(Ds, Wmap, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false -> xav_amir_ipra_union_deps(al_cdr(Ds), Wmap, (Acc bor al_map_get_or(Wmap, al_car(Ds), 4039)))
    end.

%% One LFP pass propagating transitive caller-saved GPR write masks across surviving IPRA edges.
% local
% -spec xav_amir_ipra_lfp_pass(list(), xai_str_int_map(), boolean()) -> {xai_str_int_map(), boolean()}.
xav_amir_ipra_lfp_pass(Edges, Wmap, Chg) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> {values, Wmap, Chg};
        false ->
            E = al_car(Edges),
            Nm = al_car(E),
            Ov = al_map_get_or(Wmap, Nm, 4039),
            Nv = xav_amir_ipra_union_deps(al_cdr(E), Wmap, Ov),
            case (Nv =:= Ov) of
                true -> xav_amir_ipra_lfp_pass(al_cdr(Edges), Wmap, Chg);
                false -> xav_amir_ipra_lfp_pass(al_cdr(Edges), al_put(Wmap, Nm, Nv), true)
            end
    end.

%% Iterate IPRA LFP write-mask propagation to convergence, failing closed to empty map if the step cap expires.
% local
% -spec xav_amir_ipra_lfp_fix(list(), xai_str_int_map(), integer()) -> xai_str_int_map().
xav_amir_ipra_lfp_fix(Edges, Wmap, Steps) ->
    case (Steps =< 0) of
        true -> #{};
        false ->
            {values, W2, Chg} = xav_amir_ipra_lfp_pass(Edges, Wmap, nil),
            case al_truthy(Chg) of
                true -> xav_amir_ipra_lfp_fix(Edges, W2, al_wrap((Steps - 1)));
                false -> W2
            end
    end.

%% Independently compute per-function conservative caller-saved GPR clobber masks (`0..4039`) for closed `no-tc`
%% integer-only `mir-nhr` functions in `fents` (rt-tbls slot 13).
% -spec xav_amir_compute_ipra(list(), xai_str_int_map(), map()) -> xai_str_int_map().
xav_amir_compute_ipra(Fents, MirNhr, Icache) ->
    case ((Fents =:= nil orelse Fents =:= []) orelse (al_len(MirNhr) =:= 0)) of
        true -> #{};
        false ->
            {values, W0, Edges0} = xav_amir_ipra_init(Fents, MirNhr, Icache, #{}, nil),
            case (Edges0 =:= nil orelse Edges0 =:= []) of
                true -> W0;
                false ->
                    {values, W1, Edges1} = xav_amir_ipra_prune_fix(Edges0, W0),
                    case (Edges1 =:= nil orelse Edges1 =:= []) of
                        true -> W1;
                        false -> xav_amir_ipra_lfp_fix(Edges1, W1, al_wrap((2 + al_wrap((16 * al_len(W1))))))
                    end
            end
    end.

%% True when TC byte span `[lo, hi)` overlaps any user-writable data TC slot (`extra-argc` 200, `mv-count` 216,
%% `mv-roots` [232, 264), `extra-args` [512, 8704), or FFI scratch [70016, 70064)).
% -spec xav_a64_tc_wr_overlap_p(integer(), integer()) -> boolean().
xav_a64_tc_wr_overlap_p(Lo, Hi) ->
    (((Lo < 208) andalso (Hi > 200)) orelse
        ((Lo < 224) andalso (Hi > 216)) orelse
        ((Lo < 264) andalso (Hi > 232)) orelse
        ((Lo < 8704) andalso (Hi > 512)) orelse
        ((Lo < 70064) andalso (Hi > 70016))).

%% True when TC word map `tcf` holds static-label taint in any writable TC slot (or callee sentinel `-16`).
% -spec xav_a64_tcf_has_sa_p(xai_int_int_map()) -> boolean().
xav_a64_tcf_has_sa_p(Tcf) ->
    case (al_len(Tcf) > 0) of
        true ->
            case maps:is_key(-16, Tcf) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_map_fold(fun(Acc, K, V) -> case Acc of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            ((K >= 0) andalso (not ((V band 2) =:= 0)))
    end end, nil, Tcf)
            end;
        false -> nil
    end.

%% Format diagnostic when static-label-tainted input mask `hit` (bits 0..7 GPR, bit 8 FP, bit 9 TC) enters `who`.
% -spec xav_a64_sa_sink_msg(integer(), string(), string(), integer()) -> string().
xav_a64_sa_sink_msg(Hit, Who, FnName, Idx) ->
    (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden static code/data label address passed in " ++ case (not ((Hit band 255) =:= 0)) of
    true -> ("x" ++ al_str(xav_a64_first_bit((Hit band 255), 0)));
    false -> case (not ((Hit band 256) =:= 0)) of
        true -> "fp";
        false -> "tc"
    end
end ++ " to " ++ Who ++ " (stores through parameter)").

%% Clear clean-overwrite bit 16 on every key in `tcf` when a callee sets sentinel `-16` (`tc-out`).
% -spec xav_a64_tcf_clr_ovr(xai_int_int_map()) -> xai_int_int_map().
xav_a64_tcf_clr_ovr(Tcf) ->
    case (al_len(Tcf) =:= 0) of
        true -> Tcf;
        false ->
            al_map_fold(fun(M, K, V) -> case ((V band 16) =:= 0) of
        true -> M;
        false ->
            Nv = (V band 15),
            case (Nv =:= 0) of
                true -> maps:remove(K, M);
                false -> al_put(M, K, Nv)
            end
    end end, Tcf, Tcf)
    end.

%% Join two packed TC-read masks `a` and `b`: bitwise OR on bits 0..50 and `max` on the 8-bit `hi-n` slot count (bits 51..58).
% -spec xav_a64_sa_tr_or(integer(), integer()) -> integer().
xav_a64_sa_tr_or(A, B) ->
    Ha = ((A bsr 51) band 255),
    Hb = ((B bsr 51) band 255),
    Hm = case (Ha > Hb) of
        true -> Ha;
        false -> Hb
    end,
    (((A band 2251799813685247) bor (B band 2251799813685247)) bor al_wrap((Hm bsl 51))).

%% True when `tcf` has static-label taint on any high TC extra-arg slot `k` in `[k, end)` (`[512+8*k]`).
% local
% -spec xav_a64_tcf_hits_hi_p(xai_int_int_map(), integer(), integer()) -> boolean().
xav_a64_tcf_hits_hi_p(Tcf, K, End) ->
    case (K >= End) of
        true -> nil;
        false ->
            Lo = al_wrap((512 + al_wrap((K * 8)))),
            V = al_map_get_or(Tcf, Lo, 0),
            case ((not ((V band 2) =:= 0)) orelse (maps:is_key(-16, Tcf) andalso ((V band 16) =:= 0))) of
                true -> true;
                false -> xav_a64_tcf_hits_hi_p(Tcf, al_wrap((K + 1)), End)
            end
    end.

%% True when `tcf` has static-label taint on any TC slot read by mask `tcrd` (bits 0..31 = `[512+8k]`, bit 32 = wildcard,
%% bits 51..58 = high slots `32..32+hi-n-1`); respects bit 16 clean overwrites performed after a callee set sentinel `-16`.
% -spec xav_a64_tcf_hits_rd_p(xai_int_int_map(), integer()) -> boolean().
xav_a64_tcf_hits_rd_p(Tcf, Tcrd) ->
    Hn = ((Tcrd bsr 51) band 255),
    case ((Tcrd =:= 0) orelse (al_len(Tcf) =:= 0)) of
        true -> nil;
        false -> case (not ((Tcrd band 4294967296) =:= 0)) of
            true -> xav_a64_tcf_has_sa_p(Tcf);
            false -> case ((Hn > 0) andalso al_truthy(xav_a64_tcf_hits_hi_p(Tcf, 32, al_wrap((32 + Hn))))) of
                true -> true;
                false -> Lo32 = (Tcrd band 4294967295),
                case (Lo32 =:= 0) of
                    true -> nil;
                    false ->
                        K = xav_a64_first_bit(Lo32, 0),
                        Lo = al_wrap((512 + al_wrap((K * 8)))),
                        V = al_map_get_or(Tcf, Lo, 0),
                        case ((not ((V band 2) =:= 0)) orelse (maps:is_key(-16, Tcf) andalso ((V band 16) =:= 0))) of
                            true -> true;
                            false -> xav_a64_tcf_hits_rd_p(Tcf, (Lo32 band al_wrap((Lo32 - 1))))
                        end
                end
            end
        end
    end.

%% Read the 12-bit provenance mask of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 regs per word).
%% Extract 12-bit provenance of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 lanes per word) via balanced split.
% -spec xav_a64_p_get(integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_p_get(R, P0, P1, P2, P3, P4, P5) ->
    case (R < 15) of
        true -> case (R < 5) of
            true -> case ((R < 0) orelse (P0 =:= 0)) of
                true -> 0;
                false -> ((P0 bsr (al_wrap((R * 12)) band 63)) band 4095)
            end;
            false -> case (R < 10) of
                true -> case (P1 =:= 0) of
                    true -> 0;
                    false -> ((P1 bsr (al_wrap((al_wrap((R - 5)) * 12)) band 63)) band 4095)
                end;
                false -> case (P2 =:= 0) of
                    true -> 0;
                    false -> ((P2 bsr (al_wrap((al_wrap((R - 10)) * 12)) band 63)) band 4095)
                end
            end
        end;
        false -> case (R < 20) of
            true -> case (P3 =:= 0) of
                true -> 0;
                false -> ((P3 bsr (al_wrap((al_wrap((R - 15)) * 12)) band 63)) band 4095)
            end;
            false -> case (R < 25) of
                true -> case (P4 =:= 0) of
                    true -> 0;
                    false -> ((P4 bsr (al_wrap((al_wrap((R - 20)) * 12)) band 63)) band 4095)
                end;
                false -> case (R < 30) of
                    true -> case (P5 =:= 0) of
                        true -> 0;
                        false -> ((P5 bsr (al_wrap((al_wrap((R - 25)) * 12)) band 63)) band 4095)
                    end;
                    false -> 0
                end
            end
        end
    end.

%% Replace 12-bit slot `idx` (0..4) in packed 60-bit word `w` with `v`.
% -spec xav_a64_p_put_w(integer(), integer(), integer()) -> integer().
xav_a64_p_put_w(W, Idx, V) ->
    Sh = al_wrap((Idx * 12)),
    Clr = (al_wrap((4095 bsl (Sh band 63))) bxor 1152921504606846975),
    ((W band Clr) bor al_wrap(((V band 4095) bsl (Sh band 63)))).

%% Return updated `(p0..p5)` with GPR `r` (0..29) set to 12-bit provenance `v`.
% -spec xav_a64_p_set(integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer(), integer(), integer(), integer()}.
xav_a64_p_set(R, V, P0, P1, P2, P3, P4, P5) ->
    case ((R < 0) orelse (R >= 30)) of
        true -> {values, P0, P1, P2, P3, P4, P5};
        false -> case (R < 5) of
            true -> {values, xav_a64_p_put_w(P0, R, V), P1, P2, P3, P4, P5};
            false -> case (R < 10) of
                true -> {values, P0, xav_a64_p_put_w(P1, al_wrap((R - 5)), V), P2, P3, P4, P5};
                false -> case (R < 15) of
                    true -> {values, P0, P1, xav_a64_p_put_w(P2, al_wrap((R - 10)), V), P3, P4, P5};
                    false -> case (R < 20) of
                        true -> {values, P0, P1, P2, xav_a64_p_put_w(P3, al_wrap((R - 15)), V), P4, P5};
                        false -> case (R < 25) of
                            true -> {values, P0, P1, P2, P3, xav_a64_p_put_w(P4, al_wrap((R - 20)), V), P5};
                            false -> {values, P0, P1, P2, P3, P4, xav_a64_p_put_w(P5, al_wrap((R - 25)), V)}
                        end
                    end
                end
            end
        end
    end.

%% Union of 12-bit provenances across all GPRs set in 30-bit mask `rm`.
% -spec xav_a64_p_read_mask(integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_p_read_mask(Rm, P0, P1, P2, P3, P4, P5, Acc) ->
    case (Rm =:= 0) of
        true -> Acc;
        false ->
            R = xav_a64_first_bit(Rm, 0),
            xav_a64_p_read_mask(
                (Rm band al_wrap((Rm - 1))),
                P0,
                P1,
                P2,
                P3,
                P4,
                P5,
                (Acc bor xav_a64_p_get(R, P0, P1, P2, P3, P4, P5))
            )
    end.

%% Write 12-bit provenance `v` into every GPR set in 30-bit mask `wm`.
% -spec xav_a64_p_set_mask(integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer(), integer(), integer(), integer()}.
xav_a64_p_set_mask(Wm, V, P0, P1, P2, P3, P4, P5) ->
    case (Wm =:= 0) of
        true -> {values, P0, P1, P2, P3, P4, P5};
        false ->
            R = xav_a64_first_bit(Wm, 0),
            {values, Q0, Q1, Q2, Q3, Q4, Q5} = xav_a64_p_set(R, V, P0, P1, P2, P3, P4, P5),
            xav_a64_p_set_mask((Wm band al_wrap((Wm - 1))), V, Q0, Q1, Q2, Q3, Q4, Q5)
    end.

%% Read 12-bit provenance of FP register `d` (0..31) from `(fp0, fp1, fph)`.
% -spec xav_a64_fp_get(integer(), integer(), integer(), integer()) -> integer().
xav_a64_fp_get(D, Fp0, Fp1, Fph) ->
    case ((D < 0) orelse (D >= 32)) of
        true -> 0;
        false -> case (D < 5) of
            true -> ((Fp0 bsr (al_wrap((D * 12)) band 63)) band 4095);
            false -> case (D < 8) of
                true -> ((Fp1 bsr (al_wrap((al_wrap((D - 5)) * 12)) band 63)) band 4095);
                false -> case (D < 16) of
                    true -> ((Fp1 bsr 48) band 4095);
                    false -> (case ((Fph band xav_bit(al_wrap((D - 16)))) =:= 0) of
    true -> 0;
    false -> ((Fp1 bsr 36) band 4095)
end bor case ((Fph band xav_bit(D)) =:= 0) of
    true -> 0;
    false -> 256
end)
                end
            end
        end
    end.

%% Union of 12-bit provenances across all FP registers set in 32-bit mask `fm`.
% -spec xav_a64_fp_read_mask(integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_fp_read_mask(Fm, Fp0, Fp1, Fph, Acc) ->
    case (Fm =:= 0) of
        true -> Acc;
        false ->
            D = xav_a64_first_bit(Fm, 0),
            xav_a64_fp_read_mask(
                (Fm band al_wrap((Fm - 1))),
                Fp0,
                Fp1,
                Fph,
                (Acc bor xav_a64_fp_get(D, Fp0, Fp1, Fph))
            )
    end.

%% Write 12-bit provenance `v` into FP register `d` (0..31) in `(fp0, fp1, fph)`.
% -spec xav_a64_fp_set(integer(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer()}.
xav_a64_fp_set(D, V, Fp0, Fp1, Fph) ->
    case ((D < 0) orelse (D >= 32)) of
        true -> {values, Fp0, Fp1, Fph};
        false -> case (D < 5) of
            true -> {values, xav_a64_p_put_w(Fp0, D, V), Fp1, Fph};
            false -> case (D < 8) of
                true -> {values, Fp0, xav_a64_p_put_w(Fp1, al_wrap((D - 5)), V), Fph};
                false -> case (D < 16) of
                    true -> {values, Fp0, (Fp1 bor al_wrap(((V band 4095) bsl 48))), Fph};
                    false -> Gb = xav_bit(al_wrap((D - 16))),
                    Ib = xav_bit(D),
                    H0 = (Fph band (Ib bxor 4294967295)),
                    case (V =:= 0) of
                        true -> {values, Fp0, Fp1, (H0 band (Gb bxor 4294967295))};
                        false -> {values, Fp0, (Fp1 bor al_wrap(((V band 4095) bsl 36))), (H0 bor Gb)}
                    end
                end
            end
        end
    end.

%% Write 12-bit provenance `v` into every FP register set in 32-bit mask `dm`.
% -spec xav_a64_fp_set_mask(integer(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer()}.
xav_a64_fp_set_mask(Dm, V, Fp0, Fp1, Fph) ->
    case (Dm =:= 0) of
        true -> {values, Fp0, Fp1, Fph};
        false ->
            D = xav_a64_first_bit(Dm, 0),
            {values, Q0, Q1, Qh} = xav_a64_fp_set(D, V, Fp0, Fp1, Fph),
            xav_a64_fp_set_mask((Dm band al_wrap((Dm - 1))), V, Q0, Q1, Qh)
    end.

%% Union of all caller-saved FP provenances (`d0..d7` and active `d16..d31`) for passing `fp-in` into a callee.
% -spec xav_a64_fp_caller_union(integer(), integer(), integer()) -> integer().
xav_a64_fp_caller_union(Fp0, Fp1, Fph) ->
    ((Fp0 band 4095) bor (((Fp0 bsr 12) band 4095) bor (((Fp0 bsr 24) band 4095) bor (((Fp0 bsr 36) band 4095) bor (((Fp0 bsr 48) band 4095) bor ((Fp1 band 4095) bor (((Fp1 bsr 12) band 4095) bor (((Fp1 bsr 24) band 4095) bor (case ((Fph band 65535) =:= 0) of
    true -> 0;
    false -> ((Fp1 bsr 36) band 4095)
end bor case ((Fph bsr 16) =:= 0) of
    true -> 0;
    false -> 256
end))))))))).

%% Apply a 10-bit callee input dependency mask `dep` to caller's current `(p0, p1, afp, atc)` -> 12-bit provenance.
% -spec xav_a64_sa_apply_dep(integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_sa_apply_dep(Dep, P0, P1, Afp, Atc) ->
    case (Dep =:= 0) of
        true -> 0;
        false ->
            ((case ((Dep band 1) =:= 0) of
    true -> 0;
    false -> (P0 band 4095)
end bor (case ((Dep band 2) =:= 0) of
    true -> 0;
    false -> ((P0 bsr 12) band 4095)
end bor (case ((Dep band 4) =:= 0) of
    true -> 0;
    false -> ((P0 bsr 24) band 4095)
end bor (case ((Dep band 8) =:= 0) of
    true -> 0;
    false -> ((P0 bsr 36) band 4095)
end bor case ((Dep band 16) =:= 0) of
    true -> 0;
    false -> ((P0 bsr 48) band 4095)
end)))) bor (case ((Dep band 32) =:= 0) of
    true -> 0;
    false -> (P1 band 4095)
end bor (case ((Dep band 64) =:= 0) of
    true -> 0;
    false -> ((P1 bsr 12) band 4095)
end bor (case ((Dep band 128) =:= 0) of
    true -> 0;
    false -> ((P1 bsr 24) band 4095)
end bor (case ((Dep band 256) =:= 0) of
    true -> 0;
    false -> Afp
end bor case ((Dep band 512) =:= 0) of
    true -> 0;
    false -> Atc
end)))))
    end.

%% Union of 12-bit provenances in `x29`-slot map `sp-sa` whose 8-byte word overlaps `[lo, lo + w)`, plus `sp-unk`.
% -spec xav_a64_sa_stk_read(any(), integer(), integer(), integer()) -> integer().
xav_a64_sa_stk_read(SpSa, SpUnk, Lo, W) ->
    case (SpSa =:= nil orelse SpSa =:= []) of
        true -> SpUnk;
        false ->
            Hi = al_wrap((Lo + W)),
            al_map_fold(fun(Acc, K, V) -> case ((K < Hi) andalso (al_wrap((K + 8)) > Lo)) of
        true -> (Acc bor V);
        false -> Acc
    end end, SpUnk, SpSa)
    end.

%% Union of all 12-bit provenances stored anywhere in `sp-sa` plus `sp-unk` (for unknown-offset `sp`/`spm` loads).
% -spec xav_a64_sa_stk_all(any(), integer()) -> integer().
xav_a64_sa_stk_all(SpSa, SpUnk) ->
    case (SpSa =:= nil orelse SpSa =:= []) of
        true -> SpUnk;
        false -> al_map_fold(fun(Acc, _K, V) -> (Acc bor V) end, SpUnk, SpSa)
    end.

%% Update one exact 8-byte `x29` stack slot `lo` in `sp-sa` to 12-bit provenance `v` (dropping 0 entries).
% -spec xav_a64_sa_stk_put(any(), integer(), integer()) -> any().
xav_a64_sa_stk_put(SpSa, Lo, V) ->
    case (V =:= 0) of
        true -> case ((not (SpSa =:= nil orelse SpSa =:= [])) andalso maps:is_key(Lo, SpSa)) of
            true ->
                M1 = maps:remove(Lo, SpSa),
                case (al_len(M1) =:= 0) of
                    true -> nil;
                    false -> M1
                end;
            false -> SpSa
        end;
        false -> case (SpSa =:= nil orelse SpSa =:= []) of
            true -> al_put(#{}, Lo, V);
            false -> al_put(SpSa, Lo, V)
        end
    end.

%% Join two `x29`-slot provenance maps by pointwise bitwise OR of 12-bit masks.
xav_a64_sa_stk_join(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> case (A =:= B) of
                true -> A;
                false -> al_map_fold(fun(Acc, K, V) -> Ov = al_map_get_or(Acc, K, 0),
    case ((Ov bor V) =:= Ov) of
        true -> Acc;
        false -> al_put(Acc, K, (Ov bor V))
    end end, A, B)
            end
        end
    end.

%% Exact equality of two `x29`-slot provenance maps.
% -spec xav_a64_sa_stk_eq_p(any(), any()) -> boolean().
xav_a64_sa_stk_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> case (not (al_len(A) =:= al_len(B))) of
                true -> nil;
                false -> al_map_fold(fun(Acc, K, V) -> case al_truthy(Acc) of true -> (al_map_get_or(B, K, -1) =:= V); false -> nil end end, true, A)
            end
        end
    end.

%% Accumulate a single 12-bit provenance `v` for return GPR lane `r` (0..7) into `(gen, g0, g1)`.
% -spec xav_a64_sa_acc_gpr(integer(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer()}.
xav_a64_sa_acc_gpr(R, V, Gen, G0, G1) ->
    case (V =:= 0) of
        true -> {values, Gen, G0, G1};
        false ->
            Ng = case ((V band 1024) =:= 0) of
                true -> Gen;
                false -> (Gen bor xav_bit(R))
            end,
            D = ((V band 1023) bor case ((V band 2048) =:= 0) of
    true -> 0;
    false -> 512
end),
            case (R < 4) of
                true -> {values, Ng, (G0 bor al_wrap((D bsl (al_wrap((R * 10)) band 63)))), G1};
                false -> {values, Ng, G0, (G1 bor al_wrap((D bsl (al_wrap((al_wrap((R - 4)) * 10)) band 63))))}
            end
    end.

%% Accumulate a single 12-bit provenance `v` for return FP lane `d` (0..7) into `(gen, f0, f1)`.
% -spec xav_a64_sa_acc_fp(integer(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer()}.
xav_a64_sa_acc_fp(D, V, Gen, F0, F1) ->
    case (V =:= 0) of
        true -> {values, Gen, F0, F1};
        false ->
            Ng = case ((V band 1024) =:= 0) of
                true -> Gen;
                false -> (Gen bor xav_bit(al_wrap((D + 8))))
            end,
            Dep = ((V band 1023) bor case ((V band 2048) =:= 0) of
    true -> 0;
    false -> 512
end),
            case (D < 4) of
                true -> {values, Ng, (F0 bor al_wrap((Dep bsl (al_wrap((D * 10)) band 63)))), F1};
                false -> {values, Ng, F0, (F1 bor al_wrap((Dep bsl (al_wrap((al_wrap((D - 4)) * 10)) band 63))))}
            end
    end.

%% Union of all 12-bit provenances written to TC slots in `tc` (`nil` or `(cons tc-map tc-unk)`).
% -spec xav_a64_sa_tc_out(any()) -> integer().
xav_a64_sa_tc_out(Tc) ->
    case (Tc =:= nil orelse Tc =:= []) of
        true -> 0;
        false -> al_map_fold(fun(Acc, _K, V) -> (Acc bor V) end, al_cdr(Tc), al_car(Tc))
    end.

%% Convert TC read `[lo, lo + w)` to a 33-bit read mask (bits 0..31 = exact 8B slots `[512..768)`, bit 32 = any other);
%% `[216, 224)` (`mv-count`) is tracked lazily via provenance bit 11 (`2048`) and promotes to bit 32 only if it reaches
%% a store, call argument, or return.
% -spec xav_a64_sa_tc_rd_bit(integer(), integer()) -> integer().
xav_a64_sa_tc_rd_bit(Lo, W) ->
    case (not al_truthy(xav_a64_tc_wr_overlap_p(Lo, al_wrap((Lo + W))))) of
        true -> 0;
        false -> case ((Lo =:= 216) andalso (W =:= 8)) of
            true -> 0;
            false -> case ((W =:= 8) andalso (Lo >= 512) andalso (Lo < 768) andalso ((Lo band 7) =:= 0)) of
                true -> xav_bit((al_wrap((Lo - 512)) bsr 3));
                false -> case ((W =:= 8) andalso (Lo >= 768) andalso (Lo < 2808) andalso ((Lo band 7) =:= 0)) of
                    true -> al_wrap((al_wrap(((al_wrap((Lo - 512)) bsr 3) - 31)) bsl 51));
                    false -> 4294967296
                end
            end
        end
    end.

%% Fold high TC extra-arg slots `k` in `[k, end)` (`lo = 512 + 8*k >= 768`) against caller TC state `tc`.
% local
% -spec xav_a64_sa_tc_arg_hi(any(), integer(), integer(), integer(), integer()) -> {integer(), integer()}.
xav_a64_sa_tc_arg_hi(Tc, K, End, AccV, AccR) ->
    case (K >= End) of
        true -> {values, AccV, AccR};
        false ->
            Lo = al_wrap((512 + al_wrap((K * 8)))),
            case ((not (Tc =:= nil orelse Tc =:= [])) andalso maps:is_key(Lo, al_car(Tc))) of
                true ->
                    xav_a64_sa_tc_arg_hi(
                        Tc,
                        al_wrap((K + 1)),
                        End,
                        (AccV bor (maps:get(Lo, al_car(Tc), nil) bor al_cdr(Tc))),
                        AccR
                    );
                false ->
                    xav_a64_sa_tc_arg_hi(
                        Tc,
                        al_wrap((K + 1)),
                        End,
                        (AccV bor (512 bor case (Tc =:= nil orelse Tc =:= []) of
                            true -> 0;
                            false -> al_cdr(Tc)
                        end)),
                        xav_a64_sa_tr_or(AccR, al_wrap((al_wrap((K - 31)) bsl 51)))
                    )
            end
    end.

%% Compute `(values atc pass-tcrd)` for a callee reading TC slot mask `tcrd` under caller TC state `tc`: slots
%% overwritten in `tc` pass their stored provenance (not `tc-in`), while unwritten slots pass `512` (or exact slot bit
%% `1 << k` when `tc-probe` is set for `k < 8`) and propagate upward.
% -spec xav_a64_sa_tc_arg_for(any(), integer(), integer(), integer(), integer()) -> {integer(), integer()}.
xav_a64_sa_tc_arg_for(Tc, Tcrd, AccV, AccR, TcProbe) ->
    Hn = ((Tcrd bsr 51) band 255),
    case (Tcrd =:= 0) of
        true -> {values, AccV, AccR};
        false -> case (not ((Tcrd band 4294967296) =:= 0)) of
            true -> {values, (AccV bor (512 bor xav_a64_sa_tc_out(Tc))), xav_a64_sa_tr_or(AccR, 4294967296)};
            false -> case (Hn > 0) of
                true -> {values, Av1, Ar1} = xav_a64_sa_tc_arg_hi(Tc, 32, al_wrap((32 + Hn)), AccV, AccR),
                xav_a64_sa_tc_arg_for(Tc, (Tcrd band 4294967295), Av1, Ar1, TcProbe);
                false -> K = xav_a64_first_bit(Tcrd, 0),
                Lo = al_wrap((512 + al_wrap((K * 8)))),
                Rest = (Tcrd band al_wrap((Tcrd - 1))),
                Ib = case ((TcProbe =:= 1) andalso (K < 8)) of
                    true -> xav_bit(K);
                    false -> case ((TcProbe =:= 2) andalso (K >= 8) andalso (K < 16)) of
                        true -> xav_bit(al_wrap((K - 8)));
                        false -> 512
                    end
                end,
                case ((not (Tc =:= nil orelse Tc =:= [])) andalso maps:is_key(Lo, al_car(Tc))) of
                    true ->
                        xav_a64_sa_tc_arg_for(
                            Tc,
                            Rest,
                            (AccV bor (maps:get(Lo, al_car(Tc), nil) bor al_cdr(Tc))),
                            AccR,
                            TcProbe
                        );
                    false ->
                        xav_a64_sa_tc_arg_for(
                            Tc,
                            Rest,
                            (AccV bor (Ib bor case (Tc =:= nil orelse Tc =:= []) of
                                true -> 0;
                                false -> al_cdr(Tc)
                            end)),
                            xav_a64_sa_tr_or(AccR, xav_bit(K)),
                            TcProbe
                        )
                end
            end
        end
    end.

%% Read `(values prov rd-bit)` for TC bytes `[lo, lo + w)` under `tc`: overwritten exact slots yield their stored
%% provenance and `rd-bit = 0`, `[216, 224)` yields lazy bit 11 (`2048`), and other untouched writable slots yield `512`
%% (or exact slot bit `1 << (k - 8*(tc-probe - 1))` when `tc-probe` is `1` for `0..7` or `2` for `8..15`).
% -spec xav_a64_sa_tc_read_info(any(), integer(), integer(), integer()) -> {integer(), integer()}.
xav_a64_sa_tc_read_info(Tc, Lo, W, TcProbe) ->
    IsMv = ((Lo =:= 216) andalso (W =:= 8)),
    InEa = xav_a64_tc_wr_overlap_p(Lo, al_wrap((Lo + W))),
    InBit = case al_truthy(IsMv) of
        true -> 2048;
        false -> case ((TcProbe =:= 1) andalso
            (W =:= 8) andalso
            (Lo >= 512) andalso
            (Lo < 576) andalso
            ((Lo band 7) =:= 0)) of
            true -> xav_bit((al_wrap((Lo - 512)) bsr 3));
            false -> case ((TcProbe =:= 2) andalso
                (W =:= 8) andalso
                (Lo >= 576) andalso
                (Lo < 640) andalso
                ((Lo band 7) =:= 0)) of
                true -> xav_bit(al_wrap(((al_wrap((Lo - 512)) bsr 3) - 8)));
                false -> case al_truthy(InEa) of
                    true -> 512;
                    false -> 0
                end
            end
        end
    end,
    case (Tc =:= nil orelse Tc =:= []) of
        true -> case (InBit =:= 0) of
            true -> {values, 0, 0};
            false -> {values, InBit, xav_a64_sa_tc_rd_bit(Lo, W)}
        end;
        false -> case ((W =:= 8) andalso maps:is_key(Lo, al_car(Tc))) of
            true -> {values, (maps:get(Lo, al_car(Tc), nil) bor al_cdr(Tc)), 0};
            false -> {values, (InBit bor al_cdr(Tc)), case (InBit =:= 0) of
    true -> 0;
    false -> xav_a64_sa_tc_rd_bit(Lo, W)
end}
        end
    end.

%% Record an exact 8-byte TC extra-arg store at `lo` with provenance `v` (preserving 0 to clear `tc-in` at `lo`).
% -spec xav_a64_sa_tc_put(any(), integer(), integer()) -> any().
xav_a64_sa_tc_put(Tc, Lo, V) ->
    case (Tc =:= nil orelse Tc =:= []) of
        true -> al_cons(al_put(#{}, Lo, V), 0);
        false -> al_cons(al_put(al_car(Tc), Lo, V), al_cdr(Tc))
    end.

%% Record an unknown-offset or callee-returned TC taint `v` into `tc`.
% -spec xav_a64_sa_tc_or_unk(any(), integer()) -> any().
xav_a64_sa_tc_or_unk(Tc, V) ->
    case (V =:= 0) of
        true -> Tc;
        false -> case (Tc =:= nil orelse Tc =:= []) of
            true -> al_cons(#{}, V);
            false -> al_cons(al_car(Tc), (al_cdr(Tc) bor V))
        end
    end.

%% Sound join of two TC state representations `a` and `b` (an extra-arg slot overwritten on only one edge keeps `512`).
xav_a64_sa_tc_join(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case (A =:= nil orelse A =:= []) of
            true -> al_cons(al_map_fold(fun(M, K, V) -> al_put(M, K, (V bor 512)) end, #{}, al_car(B)), al_cdr(B));
            false -> case (B =:= nil orelse B =:= []) of
                true -> al_cons(al_map_fold(fun(M_1, K_1, V_1) -> al_put(M_1, K_1, (V_1 bor 512)) end, #{}, al_car(A)), al_cdr(A));
                false -> Ma = al_car(A),
                Mb = al_car(B),
                M1 = al_map_fold(fun(M_2, K_2, Va) -> al_put(M_2, K_2, (Va bor case maps:is_key(K_2, Mb) of
    true -> maps:get(K_2, Mb, nil);
    false -> 512
end)) end, #{}, Ma),
                M2 = al_map_fold(fun(M_3, K_3, Vb) -> case maps:is_key(K_3, M_3) of
        true -> M_3;
        false -> al_put(M_3, K_3, (Vb bor 512))
    end end, M1, Mb),
                al_cons(M2, (al_cdr(A) bor al_cdr(B)))
            end
        end
    end.

%% Exact equality of two TC state representations `a` and `b`.
% -spec xav_a64_sa_tc_eq_p(any(), any()) -> boolean().
xav_a64_sa_tc_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> case (not (al_cdr(A) =:= al_cdr(B))) of
                true -> nil;
                false -> xav_a64_sa_stk_eq_p(al_car(A), al_car(B))
            end
        end
    end.

%% Flat-lattice join for `err-k` (slot 6 of 7-vec summary): `-281474976710658` = empty (no tainted-`x1` return yet),
%% any 48-bit constant (`xav-a64-k48-p`) = single proven `x0` discriminant, `-281474976710657` = multiple/unknown.
% -spec xav_a64_sa_errk_join(integer(), integer()) -> integer().
xav_a64_sa_errk_join(A, B) ->
    case (A =:= -281474976710658) of
        true -> B;
        false -> case (B =:= -281474976710658) of
            true -> A;
            false -> case (A =:= B) of
                true -> A;
                false -> -281474976710657
            end
        end
    end.

%% Update tracked exact 48-bit `x0` constant `x0k` (`-281474976710657` = unknown) across `movz`/`movk` on `x0`.
% -spec xav_a64_sa_step_x0k(atom(), list(), integer()) -> integer().
xav_a64_sa_step_x0k(Op, Ins, X0k) ->
    case (not (xav_i1(Ins) =:= 0)) of
        true -> X0k;
        false -> case ((Op =:= movz) andalso (xav_i3(Ins) =< 2)) of
            true -> al_wrap((xav_i2(Ins) bsl (al_wrap((xav_i3(Ins) * 16)) band 63)));
            false -> case ((Op =:= movk) andalso al_truthy(xav_a64_k48_p(X0k)) andalso (xav_i3(Ins) =< 2)) of
                true -> Hw = xav_i3(Ins),
                Lo = (X0k band 281474976710655),
                Nlo = ((Lo band (al_wrap((65535 bsl (al_wrap((Hw * 16)) band 63))) bxor 281474976710655)) bor al_wrap((xav_i2(Ins) bsl (al_wrap((Hw * 16)) band 63)))),
                case (X0k < 0) of
                    true -> al_wrap((Nlo - 281474976710656));
                    false -> Nlo
                end;
                false -> -281474976710657
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

