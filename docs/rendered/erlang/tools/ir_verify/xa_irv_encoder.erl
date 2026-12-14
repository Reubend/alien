% [Alien pure view (erlang) | 64 fns, 0 structs | 12 effectful]
-module(alien_mod).
-export([xav_esc_str_loop/4, xav_fmt_atom/1, xav_fmt_inst_args/2, xav_fmt_ir_loop/2, xav_gen_mov_rm_mr_disps/3, xav_gen_mov_mem_bases/3, xav_gen_mov_ri_imms/3, xav_gen_mov_ri_for_reg/3, xav_gen_jcc_all/4, xav_gen_cmov_all/2, xav_gen_sib_for_base/3, xav_gen_sib_all/3, xav_gen_aluri_ops/4, xav_int_range/3, xav_gen_aluri_regs/4, xav_gen_aluri_imms/4, xav_gen_rr_ops/3, xav_gen_rr_pairs/3, xav_gen_sse_mem/5, xav_gen_sse_mem_bases/5, xav_gen_sse_mem_disps/5, xav_push_rax_n/2, xav_gen_align16_shifts_loop/2, xav_gen_align16_shifts/1, xav_gen_align32_shifts_loop/2, xav_gen_align64_shifts_loop/2, xav_cross_ext/3, xav_cross_ext_vals/3, xav_cross_loop/2, xav_cross_emit/3, xav_gen_cross/3, xav_gen_r5_ops/2, xav_build_enc_code_ir/0, xav_build_enc_all114_ir/0, xav_collapse_ws/1, xav_strip_from_char/2, xav_extract_comment_addr/1, xav_pre_clean_disasm/1, xav_norm_rip_expr/4, xav_reg32_to_64/1, xav_reg8_to_64/1, xav_is_branch_mnem_p/1, xav_is_nop_line_p/1, xav_norm_disasm_insn/3, xav_parse_objdump_p1/5, xav_parse_objdump_p2/4, xav_parse_objdump/1, xav_cmp_disasm_loop/3, xav_disasm_elf/2, xav_run_check_sizes_only_quiet/2, xav_run_check_encoder_quiet/2, xav_run_check_encoder/2, xav_print_lines/1, xav_write_n22_reg/1, xav_write_r3_reg/1, xav_write_tailfall_reg/1]).

%% Format a single raw IR instruction as S-expression text (tail-recursive, zero-overhead)
%% Escape quotes, backslashes, and newlines when serializing IR string operands.
% -spec xav_esc_str_loop(string(), integer(), integer(), xai_str_list()) -> string().
xav_esc_str_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(al_cons("\"", lists:reverse(al_cons("\"", Acc))));
        false ->
            Cc = al_at(S, I),
            case (Cc =:= 34) of
                true -> xav_esc_str_loop(S, al_wrap((I + 1)), N, al_cons("\\\"", Acc));
                false -> case (Cc =:= 92) of
                    true -> xav_esc_str_loop(S, al_wrap((I + 1)), N, al_cons("\\\\", Acc));
                    false -> case (Cc =:= 10) of
                        true -> xav_esc_str_loop(S, al_wrap((I + 1)), N, al_cons("\\n", Acc));
                        false -> xav_esc_str_loop(S, al_wrap((I + 1)), N, al_cons(bytes_byte(Cc), Acc))
                    end
                end
            end
    end.

%% Format a single IR operand atom as S-expression text.
% -spec xav_fmt_atom(any()) -> string().
xav_fmt_atom(X) ->
    case is_list(X) of
        true -> xav_esc_str_loop(X, 0, al_len(X), nil);
        false -> case is_number(X) of
            true -> al_str(X);
            false -> case (X =:= nil orelse X =:= []) of
                true -> "nil";
                false -> case (X =:= true) of
                    true -> "t";
                    false -> al_str(X)
                end
            end
        end
    end.

%% Format one raw IR instruction list as a parenthesized S-expression line.
% -spec xav_fmt_inst_args(list(), xai_str_list()) -> string().
xav_fmt_inst_args(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(al_cons("(", lists:reverse(al_cons(")\n", Acc))));
        false ->
            Acc1 = case (Acc =:= nil orelse Acc =:= []) of
                true -> Acc;
                false -> al_cons(" ", Acc)
            end,
            xav_fmt_inst_args(al_cdr(Xs), al_cons(xav_fmt_atom(al_car(Xs)), Acc1))
    end.

%% Serialize a list of raw IR instructions into S-expression text for encoder testing.
% -spec xav_fmt_ir_loop(list(), xai_str_list()) -> string().
xav_fmt_ir_loop(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xav_fmt_ir_loop(al_cdr(Insts), al_cons(xav_fmt_inst_args(al_car(Insts), nil), Acc))
    end.

%% Exhaustive generator helpers (all 177 active opcodes in 0..179, tricky REX/ModRM/SIB/VEX edge cases!)
%% Emit mov-rm, mov-mr, and lea-rm test cases across displacements for one base register.
% -spec xav_gen_mov_rm_mr_disps(integer(), xai_int_list(), list()) -> list().
xav_gen_mov_rm_mr_disps(Base, Disps, Acc) ->
    case (Disps =:= nil orelse Disps =:= []) of
        true -> Acc;
        false ->
            D = al_car(Disps),
            _Th1 = Acc,
            _Th2 = al_cons([2, 0, Base, D], _Th1),
            _Th3 = al_cons([2, 15, Base, D], _Th2),
            _Th4 = al_cons([3, Base, D, 0], _Th3),
            _Th5 = al_cons([3, Base, D, 15], _Th4),
            _Th6 = al_cons([14, 8, Base, D], _Th5),
            xav_gen_mov_rm_mr_disps(Base, al_cdr(Disps), _Th6)
    end.

%% Sweep mov/lea memory encodings across all tricky base registers (rsp/rbp/r12/r13) and displacements.
% -spec xav_gen_mov_mem_bases(xai_int_list(), xai_int_list(), list()) -> list().
xav_gen_mov_mem_bases(Bases, Disps, Acc) ->
    case (Bases =:= nil orelse Bases =:= []) of
        true -> Acc;
        false -> xav_gen_mov_mem_bases(al_cdr(Bases), Disps, xav_gen_mov_rm_mr_disps(al_car(Bases), Disps, Acc))
    end.

%% Generate mov-ri encoding tests across registers and 8/32/64-bit signed/unsigned immediate classes.
% -spec xav_gen_mov_ri_imms(xai_int_list(), list(any()), list()) -> list().
xav_gen_mov_ri_imms(Regs, Imms, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xav_gen_mov_ri_imms(al_cdr(Regs), Imms, xav_gen_mov_ri_for_reg(al_car(Regs), Imms, Acc))
    end.

%% Emit mov-ri test instructions for one destination register over all immediate values.
% -spec xav_gen_mov_ri_for_reg(integer(), list(any()), list()) -> list().
xav_gen_mov_ri_for_reg(R, Imms, Acc) ->
    case (Imms =:= nil orelse Imms =:= []) of
        true -> Acc;
        false -> xav_gen_mov_ri_for_reg(R, al_cdr(Imms), al_cons([4, R, al_car(Imms)], Acc))
    end.

%% Emit conditional jump instructions (short or near) across all 14 x86-64 condition codes.
% -spec xav_gen_jcc_all(integer(), xai_str_list(), string(), list()) -> list().
xav_gen_jcc_all(Op, Ccs, Lbl, Acc) ->
    case (Ccs =:= nil orelse Ccs =:= []) of
        true -> Acc;
        false -> xav_gen_jcc_all(Op, al_cdr(Ccs), Lbl, al_cons([Op, al_car(Ccs), Lbl], Acc))
    end.

%% Emit low- and high-register cmovcc instructions across all 14 condition codes.
% -spec xav_gen_cmov_all(xai_str_list(), list()) -> list().
xav_gen_cmov_all(Ccs, Acc) ->
    case (Ccs =:= nil orelse Ccs =:= []) of
        true -> Acc;
        false ->
            Cc = al_car(Ccs),
            _Th1 = Acc,
            _Th2 = al_cons([76, Cc, 0, 3], _Th1),
            _Th3 = al_cons([76, Cc, 15, 8], _Th2),
            xav_gen_cmov_all(al_cdr(Ccs), _Th3)
    end.

%% Emit 1/4/8-byte SIB indexed load and store tests for one base register across valid index registers.
% -spec xav_gen_sib_for_base(integer(), xai_int_list(), list()) -> list().
xav_gen_sib_for_base(Base, Idxs, Acc) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> Acc;
        false ->
            Idx = al_car(Idxs),
            _Th1 = Acc,
            _Th2 = al_cons([40, 0, Base, Idx], _Th1),
            _Th3 = al_cons([40, 15, Base, Idx], _Th2),
            _Th4 = al_cons([41, Base, Idx, 7], _Th3),
            _Th5 = al_cons([41, Base, Idx, 15], _Th4),
            _Th6 = al_cons([42, 0, Base, Idx], _Th5),
            _Th7 = al_cons([42, 12, Base, Idx], _Th6),
            _Th8 = al_cons([43, Base, Idx, 1], _Th7),
            _Th9 = al_cons([43, Base, Idx, 14], _Th8),
            _Th10 = al_cons([44, 0, Base, Idx], _Th9),
            _Th11 = al_cons([44, 13, Base, Idx], _Th10),
            _Th12 = al_cons([45, Base, Idx, 2], _Th11),
            _Th13 = al_cons([45, Base, Idx, 15], _Th12),
            _Th14 = al_cons([187, 0, Base, Idx], _Th13),
            _Th15 = al_cons([187, 13, Base, Idx], _Th14),
            _Th16 = al_cons([188, Base, Idx, 2], _Th15),
            _Th17 = al_cons([188, Base, Idx, 15], _Th16),
            _Th18 = al_cons([246, 0, Base, Idx], _Th17),
            _Th19 = al_cons([246, 15, Base, Idx], _Th18),
            _Th20 = al_cons([247, 0, Base, Idx], _Th19),
            _Th21 = al_cons([247, 12, Base, Idx], _Th20),
            _Th22 = al_cons([248, Base, Idx, 1], _Th21),
            _Th23 = al_cons([248, Base, Idx, 14], _Th22),
            _Th24 = al_cons([190, Base, Idx, 3, 0, 26], _Th23),
            _Th25 = al_cons([190, Base, Idx, 14, 0, 23], _Th24),
            _Th26 = al_cons([196, 0, Base, Idx, 0, 0], _Th25),
            _Th27 = al_cons([196, 15, Base, Idx, 0, 3], _Th26),
            _Th28 = al_cons([197, 8, Base, Idx, 0, 2], _Th27),
            _Th29 = al_cons([197, 7, Base, Idx, 0, 1], _Th28),
            xav_gen_sib_for_base(Base, al_cdr(Idxs), _Th29)
    end.

%% Sweep all SIB indexed load/store opcodes (40..45, 187, 188, 190, 196, 197) across tricky bases and non-rsp indices.
% -spec xav_gen_sib_all(xai_int_list(), xai_int_list(), list()) -> list().
xav_gen_sib_all(Bases, Idxs, Acc) ->
    case (Bases =:= nil orelse Bases =:= []) of
        true -> Acc;
        false -> xav_gen_sib_all(al_cdr(Bases), Idxs, xav_gen_sib_for_base(al_car(Bases), Idxs, Acc))
    end.

%% Generate register-immediate ALU/shift encoder tests across opcodes, registers, and immediates.
% -spec xav_gen_aluri_ops(xai_int_list(), xai_int_list(), xai_int_list(), list()) -> list().
xav_gen_aluri_ops(Ops, Regs, Imms, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false -> xav_gen_aluri_ops(al_cdr(Ops), Regs, Imms, xav_gen_aluri_regs(al_car(Ops), Regs, Imms, Acc))
    end.

%% The integers lo, lo+1, ..., hi-1 in increasing order (operand sweeps for the encoder cross-check).
% -spec xav_int_range(integer(), integer(), xai_int_list()) -> xai_int_list().
xav_int_range(Lo, Hi, Acc) ->
    case (Lo >= Hi) of
        true -> lists:reverse(Acc);
        false -> xav_int_range(al_wrap((Lo + 1)), Hi, al_cons(Lo, Acc))
    end.

%% Emit register-immediate tests for one ALU opcode across a list of target registers.
% -spec xav_gen_aluri_regs(integer(), xai_int_list(), xai_int_list(), list()) -> list().
xav_gen_aluri_regs(Op, Regs, Imms, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xav_gen_aluri_regs(Op, al_cdr(Regs), Imms, xav_gen_aluri_imms(Op, al_car(Regs), Imms, Acc))
    end.

%% Emit register-immediate tests for one opcode/register pair over all immediate classes.
% -spec xav_gen_aluri_imms(integer(), integer(), xai_int_list(), list()) -> list().
xav_gen_aluri_imms(Op, R, Imms, Acc) ->
    case (Imms =:= nil orelse Imms =:= []) of
        true -> Acc;
        false -> xav_gen_aluri_imms(Op, R, al_cdr(Imms), al_cons([Op, R, al_car(Imms)], Acc))
    end.

%% Generate register-register encoder tests across a list of opcodes and register pairs.
% -spec xav_gen_rr_ops(xai_int_list(), xai_int_pair_list(), list()) -> list().
xav_gen_rr_ops(Ops, Pairs, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false -> xav_gen_rr_ops(al_cdr(Ops), Pairs, xav_gen_rr_pairs(al_car(Ops), Pairs, Acc))
    end.

%% Emit one register-register opcode across low/high REX-boundary register pairs.
% -spec xav_gen_rr_pairs(integer(), xai_int_pair_list(), list()) -> list().
xav_gen_rr_pairs(Op, Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pairs),
            xav_gen_rr_pairs(Op, al_cdr(Pairs), al_cons([Op, al_car(P), al_cdr(P)], Acc))
    end.

%% Generate SSE2/AVX2/32-bit memory-operand encoder tests across registers, bases, and displacements.
% -spec xav_gen_sse_mem(integer(), xai_int_list(), xai_int_list(), xai_int_list(), list()) -> list().
xav_gen_sse_mem(Op, Xregs, Bases, Disps, Acc) ->
    case (Xregs =:= nil orelse Xregs =:= []) of
        true -> Acc;
        false ->
            xav_gen_sse_mem(
                Op,
                al_cdr(Xregs),
                Bases,
                Disps,
                xav_gen_sse_mem_bases(Op, al_car(Xregs), Bases, Disps, Acc)
            )
    end.

%% Sweep one SSE/AVX memory opcode for a fixed vector/GPR register across tricky base registers.
% -spec xav_gen_sse_mem_bases(integer(), integer(), xai_int_list(), xai_int_list(), list()) -> list().
xav_gen_sse_mem_bases(Op, Xr, Bases, Disps, Acc) ->
    case (Bases =:= nil orelse Bases =:= []) of
        true -> Acc;
        false ->
            xav_gen_sse_mem_bases(
                Op,
                Xr,
                al_cdr(Bases),
                Disps,
                xav_gen_sse_mem_disps(Op, Xr, al_car(Bases), Disps, Acc)
            )
    end.

%% Emit load or store memory-operand test instructions across displacements for one reg/base pair.
% -spec xav_gen_sse_mem_disps(integer(), integer(), integer(), xai_int_list(), list()) -> list().
xav_gen_sse_mem_disps(Op, Xr, Base, Disps, Acc) ->
    case (Disps =:= nil orelse Disps =:= []) of
        true -> Acc;
        false ->
            D = al_car(Disps),
            Ins = case ((Op =:= 96) orelse
                (Op =:= 98) orelse
                (Op =:= 107) orelse
                (Op =:= 136) orelse
                (Op =:= 115) orelse
                (Op =:= 122) orelse
                (Op =:= 128) orelse
                (Op =:= 151)) of
                true -> [Op, Base, D, Xr];
                false -> [Op, Xr, Base, D]
            end,
            xav_gen_sse_mem_disps(Op, Xr, Base, al_cdr(Disps), al_cons(Ins, Acc))
    end.

%% Emit k 1-byte push-rax instructions to step alignment offset before testing align16 padding.
% -spec xav_push_rax_n(integer(), list()) -> list().
xav_push_rax_n(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xav_push_rax_n(al_wrap((K - 1)), al_cons([18, 0], Acc))
    end.

%% Loop over alignment shifts 1..15 to cover every multi-byte NOP length emitted by align16.
% -spec xav_gen_align16_shifts_loop(integer(), list()) -> list().
xav_gen_align16_shifts_loop(K, Acc) ->
    case (K > 15) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = xav_push_rax_n(K, _Th1),
            _Th3 = al_cons([51], _Th2),
            xav_gen_align16_shifts_loop(al_wrap((K + 1)), _Th3)
    end.

%% Exercise all 15 16-byte alignment residues (testing all 7 NOP lengths 1..7 in xa-push-nops-raw!)
% -spec xav_gen_align16_shifts(list()) -> list().
xav_gen_align16_shifts(Acc) ->
    xav_gen_align16_shifts_loop(1, al_cons([51], Acc)).

%% Exercise all 31 32-byte alignment residues of align32 (191), covering pads of 1..31 bytes.
% -spec xav_gen_align32_shifts_loop(integer(), list()) -> list().
xav_gen_align32_shifts_loop(K, Acc) ->
    case (K > 31) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = xav_push_rax_n(K, _Th1),
            _Th3 = al_cons([191], _Th2),
            xav_gen_align32_shifts_loop(al_wrap((K + 1)), _Th3)
    end.

%% Exercise all 63 64-byte alignment residues of align64 (267), covering pads of 1..63 bytes.
% -spec xav_gen_align64_shifts_loop(integer(), list()) -> list().
xav_gen_align64_shifts_loop(K, Acc) ->
    case (K > 63) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = xav_push_rax_n(K, _Th1),
            _Th3 = al_cons([267], _Th2),
            xav_gen_align64_shifts_loop(al_wrap((K + 1)), _Th3)
    end.

%% Cross product helpers for the R5 opcodes 140..150 and indexed-with-displacement forms:
%% (xav-gen-cross op (list vals1 vals2 ...) acc) conses (op v1 v2 ...) for every combination.
%% Extend every accumulated operand prefix tuple with each candidate value for Cartesian test generation.
% -spec xav_cross_ext(list(list()), list(), list(list())) -> list(list()).
xav_cross_ext(Prefixes, Vals, Acc) ->
    case (Prefixes =:= nil orelse Prefixes =:= []) of
        true -> Acc;
        false -> xav_cross_ext(al_cdr(Prefixes), Vals, xav_cross_ext_vals(al_car(Prefixes), Vals, Acc))
    end.

%% Append each value in a domain list onto a single operand prefix tuple.
% -spec xav_cross_ext_vals(list(), list(), list(list())) -> list(list()).
xav_cross_ext_vals(P, Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> Acc;
        false -> xav_cross_ext_vals(P, al_cdr(Vals), al_cons(al_cons(al_car(Vals), P), Acc))
    end.

%% Build the full Cartesian product of operand value lists for exhaustive encoder matrix tests.
% -spec xav_cross_loop(list(list()), list()) -> list(list()).
xav_cross_loop(Prefixes, Lists) ->
    case (Lists =:= nil orelse Lists =:= []) of
        true -> Prefixes;
        false -> xav_cross_loop(xav_cross_ext(Prefixes, al_car(Lists), nil), al_cdr(Lists))
    end.

%% Prepend an opcode onto each generated operand tuple and push onto the IR accumulator.
% -spec xav_cross_emit(integer(), list(list()), list()) -> list().
xav_cross_emit(Op, Tuples, Acc) ->
    case (Tuples =:= nil orelse Tuples =:= []) of
        true -> Acc;
        false -> xav_cross_emit(Op, al_cdr(Tuples), al_cons(al_cons(Op, lists:reverse(al_car(Tuples))), Acc))
    end.

%% Emit instructions for the Cartesian product of operand lists under one opcode.
% -spec xav_gen_cross(integer(), list(), list()) -> list().
xav_gen_cross(Op, Lists, Acc) ->
    xav_cross_emit(Op, xav_cross_loop([nil], Lists), Acc).

%% Sweep extended encodings over their register, displacement, and immediate boundaries.
% -spec xav_gen_r5_ops(xai_str_list(), list()) -> list().
xav_gen_r5_ops(Ccs, A0) ->
    Regs16 = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15],
    Dst = [0, 15],
    Tb = [0, 3, 4, 5, 8, 12, 13, 15],
    Ti = [0, 1, 5, 12, 13, 15],
    Ds = [0, 1, -1, 127, -128, 128, -129, 65536, -65536],
    Ids = [0, -128, 127, 128, -129, 70000],
    Vds = [0, 8, 127, 128, -128, -129, 4096],
    _Th1 = A0,
    _Th2 = xav_gen_cross(140, [Ccs, Regs16], _Th1),
    _Th3 = xav_gen_cross(141, [Regs16], _Th2),
    _Th4 = xav_gen_cross(142, [Tb, Ds, [-1, -2147483648, 0, 127, 2147483647]], _Th3),
    _Th5 = xav_gen_cross(143, [[0, 8, 15], Tb, Ds], _Th4),
    _Th6 = xav_gen_cross(245, [[0, 8, 15], Tb, Ds], _Th5),
    _Th7 = xav_gen_cross(144, [Tb, Ds, [0, 3, 4, 5, 8, 12, 15]], _Th6),
    _Th8 = xav_gen_cross(145, [[8, 16, 32], [0, 5, 8, 15], Regs16], _Th7),
    _Th9 = xav_gen_cross(148, [Dst, [0, 3, 4, 5, 12, 13], Ti, [0, 1, 2, 3], Ids], _Th8),
    _Th10 = xav_gen_cross(
        150,
        [[0, 8, 4096, 65496, 63424, 2147483647], [-1, -2147483648, 0, 2147483647, 7]],
        _Th9
    ),
    _Th11 = xav_gen_cross(40, [Dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids], _Th10),
    _Th12 = xav_gen_cross(41, [[0, 4, 5, 12, 13], [1, 5, 12, 15], Dst, Ids], _Th11),
    _Th13 = xav_gen_cross(42, [Dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids], _Th12),
    _Th14 = xav_gen_cross(43, [[0, 4, 5, 12, 13], [1, 5, 12, 15], Dst, Ids], _Th13),
    _Th15 = xav_gen_cross(44, [Dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids], _Th14),
    _Th16 = xav_gen_cross(45, [[0, 4, 5, 12, 13], [1, 5, 12, 15], Dst, Ids], _Th15),
    _Th17 = xav_gen_cross(187, [Dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids], _Th16),
    _Th18 = xav_gen_cross(188, [[0, 4, 5, 12, 13], [1, 5, 12, 15], Dst, Ids], _Th17),
    _Th19 = xav_gen_cross(246, [Dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids], _Th18),
    _Th20 = xav_gen_cross(247, [Dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids], _Th19),
    _Th21 = xav_gen_cross(248, [[0, 4, 5, 12, 13], [1, 5, 12, 15], Dst, Ids], _Th20),
    _Th22 = xav_gen_cross(190, [[0, 4, 5, 12, 13], [1, 5, 12, 15], Dst, Ids, [23, 24, 25, 26, 27]], _Th21),
    _Th23 = xav_gen_cross(120, [Dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids], _Th22),
    _Th24 = xav_gen_cross(196, [[0, 7, 8, 15], [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids, [0, 1, 2, 3]], _Th23),
    _Th25 = xav_gen_cross(197, [[0, 7, 8, 15], [0, 4, 5, 12, 13], [1, 5, 12, 15], Ids, [0, 1, 2, 3]], _Th24),
    _Th26 = xav_gen_cross(
        210,
        [[0, 7, 8, 15], [0, 4, 5, 8, 12, 13], [0, 1, 5, 8, 12, 13], Vds, [0, 3], [0, 1, 2, 3]],
        _Th25
    ),
    _Th27 = xav_gen_cross(
        211,
        [[0, 4, 5, 8, 12, 13], [0, 1, 5, 8, 12, 13], [0, 7, 8, 15], Vds, [0, 3], [0, 1, 2, 3]],
        _Th26
    ),
    _Th28 = xav_gen_sse_mem(151, [0, 7, 8, 12, 15], [0, 4, 5, 12, 13], [0, 16, -16, 256], _Th27),
    _Th29 = xav_gen_rr_ops(
        [
            152,
            153,
            154,
            156,
            158,
            159,
            160,
            179,
            181,
            184,
            185,
            192,
            193,
            194,
            195,
            198,
            199,
            200,
            201,
            202,
            203,
            204,
            205,
            206,
            208,
            209,
            240,
            241,
            242
        ],
        [al_cons(0, 1), al_cons(0, 7), al_cons(7, 8), al_cons(8, 12), al_cons(12, 15), al_cons(15, 0)],
        _Th28
    ),
    _Th30 = xav_gen_cross(239, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 1, 2, 3]], _Th29),
    _Th31 = xav_gen_cross(155, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 14, 27, 177, 255]], _Th30),
    _Th32 = xav_gen_cross(157, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 4, 8, 12, 16, 255]], _Th31),
    _Th33 = xav_gen_cross(161, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 7, 8, 15]], _Th32),
    _Th34 = xav_gen_cross(162, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 7, 8, 15]], _Th33),
    _Th35 = xav_gen_cross(163, [Regs16, Regs16], _Th34),
    _Th36 = xav_gen_rr_ops(
        [164, 165, 166, 167, 168, 169, 170, 173],
        [al_cons(0, 1), al_cons(0, 7), al_cons(7, 8), al_cons(8, 12), al_cons(12, 15), al_cons(15, 0)],
        _Th35
    ),
    _Th37 = xav_gen_sse_mem(171, [0, 7, 8, 12, 15], [0, 4, 5, 12, 13], [0, 16, -16, 256], _Th36),
    _Th38 = xav_gen_cross(172, [[0, 8, 15], [0, 7, 12], [0, 8, 15]], _Th37),
    _Th39 = xav_gen_cross(174, [[0, 8, 15], [0, 7, 12], [0, 8, 15]], _Th38),
    _Th40 = xav_gen_cross(175, [[0, 8, 15], [0, 7, 12], [0, 8, 15]], _Th39),
    _Th41 = xav_gen_cross(176, [[0, 8, 15], [0, 7, 12], [0, 8, 15]], _Th40),
    _Th42 = xav_gen_cross(212, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 7, 8, 15]], _Th41),
    _Th43 = xav_gen_cross(213, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 7, 8, 15]], _Th42),
    _Th44 = xav_gen_rr_ops(
        [214],
        [
            al_cons(0, 1),
            al_cons(0, 7),
            al_cons(7, 8),
            al_cons(8, 12),
            al_cons(12, 15),
            al_cons(15, 0),
            al_cons(9, 9)
        ],
        _Th43
    ),
    _Th45 = xav_gen_fpx_ops(_Th44),
    _Th46 = xav_gen_cross(177, [Regs16], _Th45),
    xav_gen_cross(178, [Regs16], _Th46).

%% Exercise both REX/VEX extension bits and each VEX.vvvv extension independently.
% local
% -spec xav_gen_fpx_ops(list()) -> list().
xav_gen_fpx_ops(Acc) ->
    R = [0, 7, 8, 15],
    Rr = [R, R],
    Rrr = [R, R, R],
    _Th1 = Acc,
    _Th2 = xav_gen_cross(215, Rrr, _Th1),
    _Th3 = xav_gen_cross(216, Rrr, _Th2),
    _Th4 = xav_gen_cross(217, Rr, _Th3),
    _Th5 = xav_gen_cross(218, Rr, _Th4),
    _Th6 = xav_gen_cross(219, Rr, _Th5),
    _Th7 = xav_gen_cross(220, [R, [0, 8, 15]], _Th6),
    _Th8 = xav_gen_cross(221, [R, R, [0, 136, 221, 255]], _Th7),
    _Th9 = xav_gen_cross(222, Rr, _Th8),
    _Th10 = xav_gen_cross(223, [R, R, [0, 3, 7]], _Th9),
    _Th11 = xav_gen_cross(224, Rr, _Th10),
    _Th12 = xav_gen_cross(225, Rr, _Th11),
    _Th13 = xav_gen_cross(226, [R, R, [0]], _Th12),
    _Th14 = xav_gen_cross(235, [[0, 3, 7, 8, 11, 15]], _Th13),
    _Th15 = xav_gen_cross(236, [[0, 3, 7, 8, 11, 15]], _Th14),
    _Th16 = xav_gen_cross(238, [[0, 3, 6, 7, 8, 11, 15]], _Th15),
    _Th17 = xav_gen_cross(249, Rrr, _Th16),
    _Th18 = xav_gen_cross(250, Rrr, _Th17),
    _Th19 = xav_gen_cross(251, Rrr, _Th18),
    _Th20 = xav_gen_cross(252, Rrr, _Th19),
    _Th21 = xav_gen_cross(253, [R, R, [0, 1, 27, 30, 31, 32, 63, 255]], _Th20),
    _Th22 = xav_gen_cross(254, [R, R, [0, 1, 27, 30, 31, 32, 63, 255]], _Th21),
    _Th23 = xav_gen_cross(255, [R, R, [0, 177, 238, 255]], _Th22),
    _Th24 = xav_gen_cross(256, Rr, _Th23),
    _Th25 = xav_gen_cross(257, [R, R, R, [0, 1]], _Th24),
    _Th26 = xav_gen_cross(258, [R, R, [0, 1]], _Th25),
    _Th27 = xav_gen_cross(259, Rr, _Th26),
    _Th28 = xav_gen_cross(260, Rr, _Th27),
    _Th29 = xav_gen_cross(262, [R, R, [0, 1, 2, 3, 8, 9, 10, 11]], _Th28),
    _Th30 = xav_gen_cross(264, Rrr, _Th29),
    _Th31 = xav_gen_cross(265, [R, R, [0, 1, 7, 31, 63, 128, 255]], _Th30),
    _Th32 = xav_gen_cross(268, Rrr, _Th31),
    _Th33 = xav_gen_cross(269, Rrr, _Th32),
    _Th34 = xav_gen_cross(270, [R, R, R, [0, 1, 2, 14, 17, 30, 31]], _Th33),
    _Th35 = xav_gen_cross(271, [[0, 4, 5, 7, 8, 12, 13, 15], R], _Th34),
    _Th36 = xav_gen_cross(272, [[0, 4, 5, 7, 8, 12, 13, 15], R], _Th35),
    ([[227], [228], [229], [230], [231], [232], [233], [234], [237], [243], [244]] ++ _Th36).

%% Build exhaustive executable IR covering all 172 executable opcodes in 0..179 (excluding data pseudos 46..50 and
%% reserved 146, 147, 149) plus indexed-with-displacement forms (40..45, 120, 148).
% -spec xav_build_enc_code_ir() -> list().
xav_build_enc_code_ir() ->
    Ccs = ["e", "ne", "l", "le", "g", "ge", "b", "be", "a", "ae", "o", "no", "s", "ns"],
    TrickyBases = [0, 3, 4, 5, 8, 12, 13, 15],
    TrickyIdxs = [0, 1, 5, 12, 13, 15],
    Disps = [0, 1, -1, 127, -128, 128, -129, 65536, -65536],
    MovriImms = [
        0,
        1,
        -1,
        127,
        -128,
        128,
        2147483647,
        -2147483648,
        4294967295,
        -4294967296,
        1152921504606846975,
        -1152921504606846976,
        -9223372036854775808
    ],
    RrPairs = [al_cons(0, 1), al_cons(3, 4), al_cons(5, 12), al_cons(8, 13), al_cons(14, 15), al_cons(15, 0)],
    XPairs = [al_cons(0, 1), al_cons(0, 7), al_cons(7, 8), al_cons(8, 12), al_cons(12, 15), al_cons(15, 0)],
    Xregs = [0, 7, 8, 12, 15],
    MBases = [0, 4, 5, 12, 13],
    MDisps = [0, 16, -16, 256],
    A = xav_push_insts(nil, (0)(".Lstart"), (0)("_start")),
    A_1 = xav_gen_rr_pairs(1, RrPairs, A),
    A_2 = xav_gen_mov_mem_bases(TrickyBases, Disps, A_1),
    A_3 = xav_gen_mov_ri_imms([0, 3, 4, 5, 8, 12, 13, 15], MovriImms, A_2),
    A_4 = xav_gen_jcc_all(5, Ccs, ".Lfar", A_3),
    A_5 = xav_push_insts(A_4, (7)(".Lfar")),
    A_6 = xav_push_insts(A_5, (9)(".Lfar")),
    A_7 = xav_push_insts(A_6, (0)(".Lsh_bwd")),
    A_8 = xav_gen_jcc_all(6, Ccs, ".Lsh_fwd", A_7),
    A_9 = xav_push_insts(A_8, (8)(".Lsh_fwd")),
    A_10 = xav_push_insts(A_9, (6)("e", ".Lsh_bwd")),
    A_11 = xav_push_insts(A_10, (8)(".Lsh_bwd")),
    A_12 = xav_push_insts(A_11, (0)(".Lsh_fwd")),
    A_13 = xav_gen_aluri_ops(
        [10, 11, 12, 31, 32, 33],
        [0, 4, 5, 8, 12, 15],
        [0, 1, -1, 127, -128, 128, -1000, 100000],
        A_12
    ),
    A_14 = xav_gen_aluri_regs(13, [0, 1, 3, 4, 5, 7, 8, 12, 15], [0, 7, 127, 128, 65535, -1], A_13),
    A_15 = xav_push_insts(A_14, (15)(0, ".Lfar"), (15)(12, ".Lfar"), (15)(15, ".Lstart")),
    A_16 = xav_push_insts(A_15, (16)(0, ".Lfar"), (16)(13, ".Lfar"), (16)(15, ".Lstart")),
    A_17 = xav_push_insts(A_16, (17)(".Lfar", 0), (17)(".Lfar", 12), (17)(".Lstart", 15)),
    A_18 = xav_push_insts(A_17, (180)(0, ".Lfar"), (180)(7, ".Lfar"), (180)(8, ".Lfar"), (180)(15, ".Lstart")),
    A_19 = xav_push_insts(A_18, (18)(0), (18)(5), (18)(8), (18)(15)),
    A_20 = xav_push_insts(A_19, (19)(15), (19)(8), (19)(5), (19)(0)),
    A_21 = xav_push_insts(
        A_20,
        (20)(0),
        (20)(7),
        (20)(-128),
        (20)(127),
        (20)(128),
        (20)(100000),
        (20)(-100000)
    ),
    A_22 = xav_gen_rr_ops([22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 263], RrPairs, A_21),
    A_23 = xav_gen_aluri_ops([34, 35, 36], [0, 1, 8, 12, 15], [1, 3, 7, 31, 63], A_22),
    A_24 = xav_push_insts(A_23, (57)(0), (57)(12), (58)(1), (58)(15), (67)(8), (67)(13)),
    A_25 = xav_push_insts(
        A_24,
        (38)(0, 0, 0),
        (38)(15, 4, 0),
        (38)(8, 5, 0),
        (38)(12, 12, 16),
        (38)(13, 13, 128)
    ),
    A_26 = xav_push_insts(
        A_25,
        (39)(0, 0, 0),
        (39)(4, 0, 4),
        (39)(5, 0, 7),
        (39)(12, 16, 12),
        (39)(13, 128, 15)
    ),
    A_27 = xav_gen_sib_all([0, 4, 5, 12, 13], TrickyIdxs, A_26),
    A_28 = xav_gen_align16_shifts(A_27),
    A_29 = xav_gen_align32_shifts_loop(1, al_cons([191], A_28)),
    A_30 = xav_gen_align64_shifts_loop(1, al_cons([267], A_29)),
    A_31 = xav_push_insts(A_30, (52)(), (53)(), (54)(), (55)()),
    A_32 = xav_gen_rr_pairs(56, RrPairs, A_31),
    A_33 = xav_push_insts(A_32, (59)(0), (59)(11), (59)(15), (60)(2), (60)(11), (60)(12)),
    A_34 = xav_push_insts(
        A_33,
        (61)(0),
        (61)(12),
        (62)(3),
        (62)(15),
        (63)(1),
        (63)(13),
        (64)(2),
        (64)(14),
        (65)(6),
        (65)(11),
        (66)(7),
        (66)(15),
        (238)(6),
        (238)(11)
    ),
    A_35 = xav_push_insts(A_34, (68)(), (75)()),
    A_36 = xav_gen_rr_ops([69, 78, 139, 189], RrPairs, A_35),
    A_37 = xav_push_insts(
        A_36,
        (70)(0, 0),
        (70)(9, 224),
        (70)(15, 65496),
        (71)(0, 0),
        (71)(216, 9),
        (71)(65496, 15)
    ),
    A_38 = xav_push_insts(
        A_37,
        (72)(3, 0, 0),
        (72)(4, 8, 12),
        (72)(13, 0, 15),
        (73)(0, 0, 1),
        (73)(12, 16, 14),
        (73)(5, 0, 9),
        (74)(3, 0, 2),
        (74)(12, 128, 15),
        (74)(13, 0, 8)
    ),
    A_39 = xav_gen_cmov_all(Ccs, A_38),
    A_40 = xav_push_insts(A_39, (77)(0, 3, 8), (77)(8, 15, -128), (77)(12, 13, 100000)),
    A_41 = xav_gen_rr_ops([79, 80, 84, 92, 93], XPairs, A_40),
    A_42 = xav_gen_sse_mem(81, Xregs, MBases, MDisps, A_41),
    A_43 = xav_gen_rr_ops([82, 83, 85, 86, 87, 88, 89, 90, 91, 94, 99, 100, 101, 102], XPairs, A_42),
    A_44 = xav_gen_sse_mem(95, Xregs, MBases, MDisps, A_43),
    A_45 = xav_gen_sse_mem(96, Xregs, MBases, MDisps, A_44),
    A_46 = xav_gen_sse_mem(97, Xregs, MBases, MDisps, A_45),
    A_47 = xav_gen_sse_mem(98, Xregs, MBases, MDisps, A_46),
    A_48 = xav_push_insts(A_47, (103)(), (104)(), (105)()),
    A_49 = xav_gen_sse_mem(106, Xregs, MBases, MDisps, A_48),
    A_50 = xav_gen_sse_mem(107, Xregs, MBases, MDisps, A_49),
    A_51 = xav_push_insts(A_50, (108)(0, 7, 8), (108)(8, 12, 15), (108)(15, 0, 12)),
    A_52 = xav_push_insts(A_51, (109)(0, 7, 8), (109)(12, 15, 0), (109)(8, 8, 15)),
    A_53 = xav_push_insts(A_52, (110)(0, 7, 8), (110)(8, 12, 15), (110)(15, 8, 0), (110)(15, 8, 12, 0)),
    A_54 = xav_gen_sse_mem(111, Xregs, MBases, MDisps, A_53),
    A_55 = xav_push_insts(A_54, (112)(0, 7, 0), (112)(0, 7, 1), (112)(8, 15, 0), (112)(15, 12, 1)),
    A_56 = xav_push_insts(A_55, (113)(0, 0, 0), (113)(8, 12, 15), (113)(15, 15, 15)),
    A_57 = xav_gen_sse_mem(114, Xregs, MBases, MDisps, A_56),
    A_58 = xav_gen_sse_mem(115, Xregs, MBases, MDisps, A_57),
    A_59 = xav_gen_rr_ops([116, 117, 118, 119, 132, 133], XPairs, A_58),
    A_60 = xav_push_insts(A_59, (132)(4, 0), (132)(5, 8), (132)(13, 15)),
    A_61 = xav_push_insts(
        A_60,
        (120)(0, 0, 1),
        (120)(15, 4, 5),
        (120)(8, 5, 12),
        (120)(12, 12, 13),
        (120)(14, 13, 15)
    ),
    A_62 = xav_gen_sse_mem(121, Xregs, MBases, MDisps, A_61),
    A_63 = xav_gen_sse_mem(134, Xregs, MBases, MDisps, A_62),
    A_64 = xav_gen_sse_mem(135, Xregs, MBases, MDisps, A_63),
    A_65 = xav_gen_sse_mem(261, Xregs, MBases, MDisps, A_64),
    A_66 = xav_gen_sse_mem(136, Xregs, MBases, MDisps, A_65),
    A_67 = xav_gen_aluri_ops([137], [0, 1, 3, 8, 12, 15], [0, 1, 7, 13, 16, 31], A_66),
    A_68 = xav_gen_aluri_ops([266], [0, 1, 3, 8, 12, 15], [-128, -1, 0, 1, 127, 1000, -1000], A_67),
    A_69 = xav_gen_aluri_ops([183], xav_int_range(0, 16, nil), xav_int_range(1, 64, nil), A_68),
    A_70 = xav_push_insts(A_69, (186)(0), (186)(1), (186)(2)),
    A_71 = xav_push_insts(A_70, (138)(0), (138)(1), (138)(3), (138)(7), (138)(8), (138)(12), (138)(15)),
    A_72 = xav_push_insts(
        A_71,
        (207)(0),
        (207)(1),
        (207)(3),
        (207)(4),
        (207)(5),
        (207)(7),
        (207)(8),
        (207)(12),
        (207)(13),
        (207)(15)
    ),
    A_73 = xav_gen_sse_mem(122, Xregs, MBases, MDisps, A_72),
    A_74 = xav_push_insts(A_73, (123)(0, 7, 8), (123)(8, 12, 15), (123)(15, 0, 12)),
    A_75 = xav_push_insts(A_74, (124)(0, 7, 8), (124)(12, 15, 0), (124)(8, 8, 15)),
    A_76 = xav_push_insts(A_75, (125)(0, 7, 8), (125)(8, 12, 15), (125)(15, 8, 0), (125)(0, 15, 8, 0)),
    A_77 = xav_gen_sse_mem(126, Xregs, MBases, MDisps, A_76),
    A_78 = xav_gen_sse_mem(127, Xregs, MBases, MDisps, A_77),
    A_79 = xav_gen_sse_mem(128, Xregs, MBases, MDisps, A_78),
    A_80 = xav_push_insts(A_79, (129)(0, 7, 8), (129)(8, 12, 15), (129)(15, 0, 12)),
    A_81 = xav_push_insts(A_80, (130)(0, 7, 8), (130)(12, 15, 0), (130)(8, 8, 15)),
    A_82 = xav_push_insts(A_81, (131)(0, 7, 8), (131)(8, 12, 15), (131)(15, 8, 0)),
    A_83 = xav_gen_r5_ops(Ccs, A_82),
    A_84 = xav_push_insts(A_83, (21)(), (0)(".Lfar")),
    lists:reverse(A_84).

%% Build IR for xa-check-enc-sizes covering all 177 active opcodes in 0..179 (adds data pseudos 46..50).
% -spec xav_build_enc_all114_ir() -> list().
xav_build_enc_all114_ir() ->
    Tail = [[50], [46, 123456789], [47, "_start"], [48, "hello_alien"], [49, 13], [50], [51]],
    xav_append_fast(xav_build_enc_code_ir(), Tail).

%% Skip one horizontal whitespace run without constructing a list of individual bytes.
% local
% -spec xav_skip_hws(string(), integer(), integer()) -> integer().
xav_skip_hws(S, I, N) ->
    case ((I < N) andalso
        al_truthy(begin
            B = al_at(S, I),
            ((B =:= 32) orelse (B =:= 9))
        end)) of
        true -> xav_skip_hws(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Preserve existing single spaces and slice only at tabs or runs that actually need normalizing.
% local
% -spec xav_collapse_ws_loop(string(), integer(), integer(), integer(), xai_str_list()) -> string().
xav_collapse_ws_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> S;
                false -> bytes_concat(lists:reverse(al_cons(al_sub(S, Start, N), Acc)))
            end;
        false ->
            B = al_at(S, I),
            case ((B =:= 32) orelse (B =:= 9)) of
                true ->
                    End = xav_skip_hws(S, al_wrap((I + 1)), N),
                    case ((B =:= 32) andalso (End =:= al_wrap((I + 1)))) of
                        true -> xav_collapse_ws_loop(S, End, N, Start, Acc);
                        false -> xav_collapse_ws_loop(S, End, N, End, [" " | al_cons(al_sub(S, Start, I), Acc)])
                    end;
                false -> xav_collapse_ws_loop(S, al_wrap((I + 1)), N, Start, Acc)
            end
    end.

%% Trim and normalize horizontal whitespace without changing instruction boundaries or operands.
% -spec xav_collapse_ws(string()) -> string().
xav_collapse_ws(S) ->
    T1 = xav_trim(S),
    xav_collapse_ws_loop(T1, 0, al_len(T1), 0, nil).

%% Truncate a disassembly line at the first occurrence of a delimiter byte (e.g. '#' or '<').
% -spec xav_strip_from_char(string(), integer()) -> string().
xav_strip_from_char(S, ChByte) ->
    P = bytes_find_byte(S, 0, ChByte),
    case (P < 0) of
        true -> S;
        false -> al_sub(S, 0, P)
    end.

%% Extract the resolved hex target address from an objdump '# <hex>' RIP-relative comment.
% -spec xav_extract_comment_addr(string()) -> any().
xav_extract_comment_addr(Raw) ->
    H = bytes_find_byte(Raw, 0, 35),
    case (H < 0) of
        true -> nil;
        false ->
            After = xav_trim(al_sub(Raw, al_wrap((H + 1)), al_len(Raw))),
            Sp = bytes_find_byte(After, 0, 32),
            Tok = case (Sp < 0) of
                true -> After;
                false -> al_sub(After, 0, Sp)
            end,
            xav_parse_hex(Tok)
    end.

%% Strip objdump comments, symbol tags, extra whitespace, and redundant bare 'rex ' prefixes.
% -spec xav_pre_clean_disasm(string()) -> string().
xav_pre_clean_disasm(Raw) ->
    S0 = xav_strip_from_char(Raw, 35),
    S1 = xav_strip_from_char(S0, 60),
    S2 = xav_collapse_ws(S1),
    case al_truthy(xav_str_starts_with_p(S2, "rex ")) of
        true -> al_sub(S2, 4, al_len(S2));
        false -> S2
    end.

%% Replace [rip+...] / [rip-...] with exact resolved target index TGT#<idx> or offset OFF#<off>!
% -spec xav_norm_rip_expr(string(), any(), xai_int_int_map(), any()) -> any().
xav_norm_rip_expr(S, RipTgt, A2i, BaseAddr) ->
    P0 = string_find(S, "[rip+", 0),
    P = case (P0 >= 0) of
        true -> P0;
        false -> string_find(S, "[rip-", 0)
    end,
    case (P < 0) of
        true -> {values, true, S, nil};
        false ->
            Rb = bytes_find_byte(S, P, 93),
            case (Rb < 0) of
                true -> {values, nil, S, "malformed [rip...] operand"};
                false -> case (RipTgt =:= nil orelse RipTgt =:= []) of
                    true -> {values, nil, S, ("missing resolved target address for RIP-relative insn: " ++ S)};
                    false -> Rep = case maps:is_key(RipTgt, A2i) of
                        true -> ("[rip->TGT#" ++ al_str(maps:get(RipTgt, A2i, nil)) ++ "]");
                        false -> ("[rip->OFF#" ++ al_str((RipTgt - BaseAddr)) ++ "]")
                    end,
                    {values, true, (al_sub(S, 0, P) ++ Rep ++ al_sub(S, al_wrap((Rb + 1)), al_len(S))), nil}
                end
            end
    end.

%% Canonicalize 32-bit GPR names to 64-bit names when comparing zero-extending mov-u32 encodings.
% -spec xav_reg32_to_64(string()) -> string().
xav_reg32_to_64(R) ->
    case (R =:= "eax") of
        true -> "rax";
        false -> case (R =:= "ecx") of
            true -> "rcx";
            false -> case (R =:= "edx") of
                true -> "rdx";
                false -> case (R =:= "ebx") of
                    true -> "rbx";
                    false -> case (R =:= "esp") of
                        true -> "rsp";
                        false -> case (R =:= "ebp") of
                            true -> "rbp";
                            false -> case (R =:= "esi") of
                                true -> "rsi";
                                false -> case (R =:= "edi") of
                                    true -> "rdi";
                                    false -> case (R =:= "r8d") of
                                        true -> "r8";
                                        false -> case (R =:= "r9d") of
                                            true -> "r9";
                                            false -> case (R =:= "r10d") of
                                                true -> "r10";
                                                false -> case (R =:= "r11d") of
                                                    true -> "r11";
                                                    false -> case (R =:= "r12d") of
                                                        true -> "r12";
                                                        false -> case (R =:= "r13d") of
                                                            true -> "r13";
                                                            false -> case (R =:= "r14d") of
                                                                true -> "r14";
                                                                false -> case (R =:= "r15d") of
                                                                    true -> "r15";
                                                                    false -> R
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

%% Canonicalize 8-bit GPR names to 64-bit names when comparing short test-imm7 encodings.
% -spec xav_reg8_to_64(string()) -> string().
xav_reg8_to_64(R) ->
    case (R =:= "al") of
        true -> "rax";
        false -> case (R =:= "cl") of
            true -> "rcx";
            false -> case (R =:= "dl") of
                true -> "rdx";
                false -> case (R =:= "bl") of
                    true -> "rbx";
                    false -> case (R =:= "spl") of
                        true -> "rsp";
                        false -> case (R =:= "bpl") of
                            true -> "rbp";
                            false -> case (R =:= "sil") of
                                true -> "rsi";
                                false -> case (R =:= "dil") of
                                    true -> "rdi";
                                    false -> case (R =:= "r8b") of
                                        true -> "r8";
                                        false -> case (R =:= "r9b") of
                                            true -> "r9";
                                            false -> case (R =:= "r10b") of
                                                true -> "r10";
                                                false -> case (R =:= "r11b") of
                                                    true -> "r11";
                                                    false -> case (R =:= "r12b") of
                                                        true -> "r12";
                                                        false -> case (R =:= "r13b") of
                                                            true -> "r13";
                                                            false -> case (R =:= "r14b") of
                                                                true -> "r14";
                                                                false -> case (R =:= "r15b") of
                                                                    true -> "r15";
                                                                    false -> R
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

%% Return true if a disassembled mnemonic is an x86-64 direct jump, call, or conditional branch.
% -spec xav_is_branch_mnem_p(string()) -> boolean().
xav_is_branch_mnem_p(M) ->
    ((M =:= "jmp") orelse
        (M =:= "call") orelse
        (M =:= "je") orelse
        (M =:= "jne") orelse
        (M =:= "jl") orelse
        (M =:= "jle") orelse
        (M =:= "jg") orelse
        (M =:= "jge") orelse
        (M =:= "jb") orelse
        (M =:= "jbe") orelse
        (M =:= "ja") orelse
        (M =:= "jae") orelse
        (M =:= "jo") orelse
        (M =:= "jno") orelse
        (M =:= "js") orelse
        (M =:= "jns")).

%% Tight NOP filter: match ONLY genuine NOP encodings (never arbitrary "data16 ..." instructions!)
% -spec xav_is_nop_line_p(string()) -> boolean().
xav_is_nop_line_p(S) ->
    case (S =:= "nop") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xav_str_starts_with_p(S, "nop ") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xav_str_starts_with_p(S, "cs nop") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xav_str_starts_with_p(S, "data16 cs nop") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xav_str_starts_with_p(S, "data16 nop") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            ((S =:= "data16 xchg ax,ax") orelse (S =:= "xchg ax,ax"))
                                    end
                            end
                    end
            end
    end.

%% Canonicalize one objdump Intel-syntax instruction, resolving exact branch and RIP targets to indices.
% -spec xav_norm_disasm_insn(string(), xai_int_int_map(), any()) -> any().
xav_norm_disasm_insn(Raw, A2i, BaseAddr) ->
    RipTgt = xav_extract_comment_addr(Raw),
    S3 = xav_pre_clean_disasm(Raw),
    S4 = case al_truthy(xav_str_starts_with_p(S3, "movabs ")) of
        true -> ("mov " ++ al_sub(S3, 7, al_len(S3)));
        false -> S3
    end,
    {values, OkR, S5, ErrR} = xav_norm_rip_expr(S4, RipTgt, A2i, BaseAddr),
    case (OkR =:= nil orelse OkR =:= []) of
        true -> {values, nil, S5, ErrR};
        false ->
            Sp = bytes_find_byte(S5, 0, 32),
            case (Sp < 0) of
                true -> {values, true, S5, nil};
                false ->
                    Mnem = al_sub(S5, 0, Sp),
                    Ops = al_sub(S5, al_wrap((Sp + 1)), al_len(S5)),
                    Cm = bytes_find_byte(Ops, 0, 44),
                    case (al_truthy(xav_is_branch_mnem_p(Mnem)) andalso
                        al_truthy(xav_all_hex_p(
                            case al_truthy(xav_str_starts_with_p(Ops, "0x")) of
                                true -> al_sub(Ops, 2, al_len(Ops));
                                false -> Ops
                            end
                        ))) of
                        true -> Btgt = xav_parse_hex(Ops),
                        case ((not (Btgt =:= nil orelse Btgt =:= [])) andalso maps:is_key(Btgt, A2i)) of
                            true -> {values, true, (Mnem ++ " TGT#" ++ al_str(maps:get(Btgt, A2i, nil))), nil};
                            false -> {values, nil, S5, ("branch/call target address " ++ Ops ++ " does not land on an instruction boundary")}
                        end;
                        false -> case (((Mnem =:= "shl") orelse (Mnem =:= "shr") orelse (Mnem =:= "sar") orelse (Mnem =:= "ror")) andalso
                            al_truthy(xav_str_ends_with_p(Ops, ",1"))) of
                            true -> {values, true, (Mnem ++ " " ++ al_sub(Ops, 0, al_wrap((al_len(Ops) - 2))) ++ ",0x1"), nil};
                            false -> case ((Mnem =:= "mov") andalso (Cm > 0)) of
                                true -> Lhs = al_sub(Ops, 0, Cm),
                                Rhs = al_sub(Ops, al_wrap((Cm + 1)), al_len(Ops)),
                                case (al_truthy(xav_str_starts_with_p(Rhs, "0x")) andalso (al_len(Rhs) =< 10)) of
                                    true -> {values, true, ("mov " ++ xav_reg32_to_64(Lhs) ++ "," ++ Rhs), nil};
                                    false -> {values, true, S5, nil}
                                end;
                                false -> case ((Mnem =:= "test") andalso (Cm > 0)) of
                                    true -> Lhs_1 = al_sub(Ops, 0, Cm),
                                    Rhs_1 = al_sub(Ops, al_wrap((Cm + 1)), al_len(Ops)),
                                    case al_truthy(xav_str_starts_with_p(Rhs_1, "0x")) of
                                        true ->
                                            V = xav_parse_hex(Rhs_1),
                                            case ((not (V =:= nil orelse V =:= [])) andalso (V >= 0) andalso (V =< 127)) of
                                                true -> {values, true, ("test " ++ xav_reg8_to_64(Lhs_1) ++ "," ++ Rhs_1), nil};
                                                false -> {values, true, S5, nil}
                                            end;
                                        false -> {values, true, S5, nil}
                                    end;
                                    false -> {values, true, S5, nil}
                                end
                            end
                        end
                    end
            end
    end.

%% Pass 1: collect (addr . body) for non-NOP insns, build addr->next-real-idx map, reject "(bad)"!
% -spec xav_parse_objdump_p1(xai_str_list(), integer(), any(), xai_int_int_map(), list({integer(), string()})) -> any().
xav_parse_objdump_p1(Lines, CurIdx, BaseAddr, A2i, Acc) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> {values, true, lists:reverse(Acc), A2i, BaseAddr, nil};
        false ->
            Ln = al_car(Lines),
            Tab = bytes_find_byte(Ln, 0, 9),
            case (Tab < 0) of
                true -> xav_parse_objdump_p1(al_cdr(Lines), CurIdx, BaseAddr, A2i, Acc);
                false ->
                    Pfx = xav_trim(al_sub(Ln, 0, Tab)),
                    Plen = al_len(Pfx),
                    case ((Plen =:= 0) orelse (not (al_at(Pfx, al_wrap((Plen - 1))) =:= 58))) of
                        true -> xav_parse_objdump_p1(al_cdr(Lines), CurIdx, BaseAddr, A2i, Acc);
                        false ->
                            Addr = xav_parse_hex(al_sub(Pfx, 0, al_wrap((Plen - 1)))),
                            Body = xav_trim(al_sub(Ln, al_wrap((Tab + 1)), al_len(Ln))),
                            case ((Addr =:= nil orelse Addr =:= []) orelse (al_len(Body) =:= 0)) of
                                true -> xav_parse_objdump_p1(al_cdr(Lines), CurIdx, BaseAddr, A2i, Acc);
                                false -> case al_truthy(xav_str_contains_p(Body, "(bad)")) of
                                    true -> {values, nil, nil, A2i, BaseAddr, ("illegal/bad x86-64 encoding at " ++ Pfx ++ " " ++ Body)};
                                    false -> Base2 = case (BaseAddr =:= nil orelse BaseAddr =:= []) of
                                        true -> Addr;
                                        false -> BaseAddr
                                    end,
                                    A2i2 = al_put(A2i, Addr, CurIdx),
                                    Clean = xav_pre_clean_disasm(Body),
                                    case al_truthy(xav_is_nop_line_p(Clean)) of
                                        true -> xav_parse_objdump_p1(al_cdr(Lines), CurIdx, Base2, A2i2, Acc);
                                        false ->
                                            xav_parse_objdump_p1(
                                                al_cdr(Lines),
                                                al_wrap((CurIdx + 1)),
                                                Base2,
                                                A2i2,
                                                al_cons(al_cons(Addr, Body), Acc)
                                            )
                                    end
                                end
                            end
                    end
            end
    end.

%% Pass 2: normalize every instruction resolving exact branch & RIP target indices!
% -spec xav_parse_objdump_p2(list({integer(), string()}), xai_int_int_map(), any(), xai_str_list()) -> any().
xav_parse_objdump_p2(RawList, A2i, BaseAddr, Acc) ->
    case (RawList =:= nil orelse RawList =:= []) of
        true -> {values, true, lists:reverse(Acc), nil};
        false ->
            Body = al_cdr(al_car(RawList)),
            {values, Ok, Norm, Err} = xav_norm_disasm_insn(Body, A2i, BaseAddr),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, nil, Err};
                false -> xav_parse_objdump_p2(al_cdr(RawList), A2i, BaseAddr, al_cons(Norm, Acc))
            end
    end.

%% Parse objdump output into normalized instruction list with exact branch/RIP target verification!
%% Returns (values ok-p norm-insts err-msg)
% -spec xav_parse_objdump(xai_str_list()) -> any().
xav_parse_objdump(Lines) ->
    {values, Ok1, RawList, A2i, BaseAddr, Err1} = xav_parse_objdump_p1(Lines, 0, nil, #{}, nil),
    case (Ok1 =:= nil orelse Ok1 =:= []) of
        true -> {values, nil, nil, Err1};
        false -> xav_parse_objdump_p2(RawList, A2i, BaseAddr, nil)
    end.

%% Compare normalized direct-ELF64 and GNU-as disassembly streams 1-to-1 and report the first divergence.
% -spec xav_cmp_disasm_loop(xai_str_list(), xai_str_list(), integer()) -> any().
xav_cmp_disasm_loop(Xs, Ys, Idx) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> {values, true, Idx, nil};
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
            true -> {values, nil, Idx, ("instruction count mismatch at #" ++ al_str(Idx) ++ " (ELF=" ++ case (Xs =:= nil orelse Xs =:= []) of
    true -> "<EOF>";
    false -> al_car(Xs)
end ++ ", GAS=" ++ case (Ys =:= nil orelse Ys =:= []) of
    true -> "<EOF>";
    false -> al_car(Ys)
end ++ ")")};
            false -> case (not (al_car(Xs) =:= al_car(Ys))) of
                true -> {values, nil, Idx, ("disassembly mismatch at #" ++ al_str(Idx) ++ ": ELF='" ++ al_car(Xs) ++ "' vs GAS='" ++ al_car(Ys) ++ "'")};
                false -> xav_cmp_disasm_loop(al_cdr(Xs), al_cdr(Ys), al_wrap((Idx + 1)))
            end
        end
    end.

%% Disassemble an ELF64 binary (handles sectionless Alien ELF64 via PT_LOAD[0] p_filesz!)
% !caps: (!fs-ro !exec)
% -spec xav_disasm_elf(string(), string()) -> any().
xav_disasm_elf(Objdump, ElfPath) ->
    xav_bind_ok(
        'xav-fail3',
        ((ok1(out1))(xav_run_cmd([Objdump, "-d", "-M", "intel", "--no-show-raw-insn", ElfPath], "objdump ELF"), out1))((pok1(ins1, err1))(xav_parse_objdump(xav_split_lines(out1)))),
        case (not (ins1 =:= nil orelse ins1 =:= [])) of
            true -> {values, true, ins1, nil};
            false ->
                Raw = read_file(ElfPath),
                Rlen = al_len(Raw),
                case (Rlen < 192) of
                    true -> {values, nil, nil, "ELF binary smaller than 192 bytes"};
                    false ->
                        Entry = bytes_u64_at(Raw, 24),
                        CodeOff = (Entry - 4194304),
                        CodeEnd = bytes_u64_at(Raw, 96),
                        case ((CodeOff < 176) orelse
                            (not ((CodeOff band 31) =:= 0)) orelse
                            (CodeEnd < CodeOff) orelse
                            (CodeEnd > Rlen)) of
                            true -> {values, nil, nil, ("invalid ELF entry/PT_LOAD[0] code-off=" ++ al_str(CodeOff) ++ " filesz=" ++ al_str(CodeEnd))};
                            false ->
                                xav_bind_ok(
                                    'xav-fail3',
                                    ((ok2(out2))(xav_run_cmd(
                                        [
                                            Objdump,
                                            "-D",
                                            "-b",
                                            "binary",
                                            "-m",
                                            "i386:x86-64",
                                            "-M",
                                            "intel",
                                            "--no-show-raw-insn",
                                            ("--start-address=" ++ al_str(CodeOff)),
                                            ("--stop-address=" ++ al_str(CodeEnd)),
                                            ElfPath
                                        ],
                                        "objdump binary ELF"
                                    ), out2))(),
                                    xav_parse_objdump(xav_split_lines(out2))
                                )
                        end
                end
        end
    ).

%% Full Part B encoder cross-checker
%% Returns (values ok-p summary-msg)
%% Fallback encoder gate returning (values ok msg skip-line) without stdout I/O so workers never interleave output.
% !caps: (!fs !exec)
% -spec xav_run_check_sizes_only_quiet(string(), string()) -> any().
xav_run_check_sizes_only_quiet(Comp, Td) ->
    PAll = xav_path_join(Td, "enc_all114.ir"),
    SkipMsg = "[SKIP] encoder ELF64-vs-objdump (and GAS) cross-check: objdump not found",
    write_file(PAll, xav_fmt_ir_loop(xav_build_enc_all114_ir(), nil)),
    {values, OkSz, OutSz} = xav_run_cmd([Comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", PAll], "xa-check-enc-sizes"),
    case (OkSz =:= nil orelse OkSz =:= []) of
        true -> {values, nil, OutSz, SkipMsg};
        false ->
            SSz = xav_trim(OutSz),
            case (not al_truthy(xav_str_contains_p(SSz, "OK:"))) of
                true -> {values, nil, ("xa-check-enc-sizes did not report OK:<N>: " ++ SSz), SkipMsg};
                false -> {values, true, ("sizes=" ++ SSz ++ " elf_vs_gas=SKIPPED(objdump not found)"), SkipMsg}
            end
    end.

%% Compare exact bytes at a fixed ELF offset without depending on a host disassembler.
% local
% -spec xav_enc_hex_at_p(string(), integer(), string(), integer()) -> boolean().
xav_enc_hex_at_p(Raw, Off, Hex, I) ->
    case (I =:= al_len(Hex)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Want = al_wrap((al_wrap((xav_hex_val(al_at(Hex, I)) bsl 4)) + xav_hex_val(al_at(Hex, al_wrap((I + 1)))))),
                case (al_at(Raw, Off) =:= Want) of
                    true ->
                        xav_enc_hex_at_p(Raw, al_wrap((Off + 1)), Hex, al_wrap((I + 2)));
                    false -> nil
                end
            end
    end.

%% Pin the compact encodings, including the rel8 cutoffs and the label that blocks TC-store reuse.
% local
% !caps: (!fs !exec)
% -spec xav_check_compact_encoding(string(), string()) -> {boolean(), string()}.
xav_check_compact_encoding(Comp, Td) ->
    Path = xav_path_join(Td, "enc_compact.elf"),
    Args = ("(((0 \"_start\") (10 0 127) (10 0 128) (34 13 1) (163 0 0) (150 224 0) (0 42) (150 224 0) " ++ "(7 1) (49 127) (0 1) (5 \"e\" 2) (49 128) (0 2) (49 126) (7 2) " ++ "(0 3) (49 127) (5 \"ne\" 3) (21)) ((46 1)) 0)"),
    {values, Ok, Msg} = xav_run_cmd(
        [Comp, "--call", "xa-emit-elf-packed", "--args", Args, "--out-elf", Path],
        "compact x86 encoder fixture"
    ),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Msg};
        false ->
            Raw = read_file(Path),
            case ((al_len(Raw) >= 754) andalso
                (bytes_u64_at(Raw, 24) == 4194496) andalso
                (bytes_u64_at(Raw, 96) == 754) andalso
                al_truthy(xav_enc_hex_at_p(Raw, 176, "00000000000000000000000000000000", 0)) andalso
                al_truthy(xav_enc_hex_at_p(
                    Raw,
                    192,
                    ("4883f87f483d8000000049d1e531c0" ++ "6548890425e0000000" ++ "6548c70425e000000000000000eb7f"),
                    0
                )) andalso
                al_truthy(xav_enc_hex_at_p(Raw, 358, "0f8480000000", 0)) andalso
                al_truthy(xav_enc_hex_at_p(Raw, 618, "eb80", 0)) andalso
                al_truthy(xav_enc_hex_at_p(Raw, 747, "0f857bffffffc3", 0))) of
                true -> {values, true, "compact_bytes=OK"};
                false -> {values, nil, "compact x86 encoding fixture: text bytes or rel8 cutoffs differ"}
            end
    end.

%% Part B encoder cross-checker returning (values ok msg skip-line) for race-free worker execution.
% local
% !caps: (!fs !exec !try)
% -spec xav_run_check_enc_vs_gas_quiet(string(), string()) -> any().
xav_run_check_enc_vs_gas_quiet(Comp, Td) ->
    Objdump = xav_resolve_tool("objdump"),
    Gas = xav_resolve_tool("as"),
    case (Objdump =:= nil orelse Objdump =:= []) of
        true -> xav_run_check_sizes_only_quiet(Comp, Td);
        false ->
            Ir114 = xav_build_enc_all114_ir(),
            Ircode = xav_build_enc_code_ir(),
            PAll = xav_path_join(Td, "enc_all114.ir"),
            PCode = xav_path_join(Td, "enc_code.ir"),
            PElf = xav_path_join(Td, "enc_direct.elf"),
            PGas = xav_path_join(Td, "enc_gas.s"),
            PObj = xav_path_join(Td, "enc_gas.o"),
            write_file(PAll, xav_fmt_ir_loop(Ir114, nil)),
            write_file(PCode, xav_fmt_ir_loop(Ircode, nil)),
            {values, OkSz, OutSz} = xav_run_cmd([Comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", PAll], "xa-check-enc-sizes"),
            case (OkSz =:= nil orelse OkSz =:= []) of
                true -> {values, nil, OutSz, nil};
                false ->
                    SSz = xav_trim(OutSz),
                    case (not al_truthy(xav_str_contains_p(SSz, "OK:"))) of
                        true -> {values, nil, ("xa-check-enc-sizes did not report OK:<N>: " ++ SSz), nil};
                        false ->
                            {values, OkElf, OutElf} = xav_run_cmd(
                                [Comp, "--call", "xa-assemble-raw-ir-elf", "--aln-file-arg", PCode, "--out-elf", PElf],
                                "xa-assemble-raw-ir-elf"
                            ),
                            case (OkElf =:= nil orelse OkElf =:= []) of
                                true -> {values, nil, OutElf, nil};
                                false ->
                                    {values, OkDe, ElfIns, ErrDe} = xav_disasm_elf(Objdump, PElf),
                                    case (OkDe =:= nil orelse OkDe =:= []) of
                                        true -> {values, nil, ErrDe, nil};
                                        false ->
                                            NElf = xav_list_len(ElfIns),
                                            case (NElf =:= 0) of
                                                true -> {values, nil, "ELF disassembly produced 0 instructions", nil};
                                                false -> case (Gas =:= nil orelse Gas =:= []) of
                                                    true -> {values, true, ("sizes=" ++ SSz ++ " elf_insns=" ++ al_str(NElf) ++ " elf_vs_gas=SKIPPED(as not found)"), "[SKIP] encoder ELF64-vs-GAS cross-check: as not found"};
                                                    false -> {values, OkG, OutG} = xav_run_cmd(
                                                        [Comp, "--call", "xa-emit-raw-ir-gas-to", "--aln-file-arg", PCode, "--arg", PGas],
                                                        "xa-emit-raw-ir-gas-to"
                                                    ),
                                                    case (OkG =:= nil orelse OkG =:= []) of
                                                        true -> {values, nil, OutG, nil};
                                                        false ->
                                                            {values, OkAs, OutAs} = xav_run_cmd([Gas, "--64", PGas, "-o", PObj], "gnu-as"),
                                                            case (OkAs =:= nil orelse OkAs =:= []) of
                                                                true -> {values, nil, OutAs, nil};
                                                                false ->
                                                                    {values, OkDg, OutDg} = xav_run_cmd([Objdump, "-d", "-M", "intel", "--no-show-raw-insn", PObj], "objdump GAS .o"),
                                                                    case (OkDg =:= nil orelse OkDg =:= []) of
                                                                        true -> {values, nil, OutDg, nil};
                                                                        false ->
                                                                            {values, PokG, GasIns, ErrG} = xav_parse_objdump(xav_split_lines(OutDg)),
                                                                            case (PokG =:= nil orelse PokG =:= []) of
                                                                                true -> {values, nil, ErrG, nil};
                                                                                false ->
                                                                                    {values, OkCmp, Cnt, Cerr} = xav_cmp_disasm_loop(ElfIns, GasIns, 0),
                                                                                    case (OkCmp =:= nil orelse OkCmp =:= []) of
                                                                                        true -> {values, nil, Cerr, nil};
                                                                                        false -> {values, true, ("sizes=" ++ SSz ++ " elf_vs_gas=" ++ al_str(Cnt) ++ "/" ++ al_str(Cnt) ++ " exact_match=100%"), nil}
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

%% Pin every W13-D opcode against independently assembled bytes, including reversed F16C narrow ModRM operands.
% local
% !caps: (!fs !exec)
% -spec xav_check_fpx_encoding(string(), string()) -> {boolean(), string()}.
xav_check_fpx_encoding(Comp, Td) ->
    Path = xav_path_join(Td, "enc_fpx.elf"),
    Args = ("(((0 \"_start\") (215 15 8 12) (216 0 15 8) (217 15 8) (218 0 15) (219 8 0) (220 15 8) " ++ "(221 8 15 136) (222 12 0) (223 15 8 3) (224 0 8) (225 15 8) (226 15 0 0) " ++ "(110 15 8 12 0) (125 0 15 8 0) (21)) ((46 1)) 0)"),
    Hex = ("c442b9bdfcc4c201bdc066450ff5f866410f60c766440f68c066410f71e708" ++ "450fc6c78866440f6be0450fc2f80366410fdfc0c4427913f8c4c3791dc700c442b9b8fcc4c201b8c0c3"),
    {values, Ok, Msg} = xav_run_cmd(
        [Comp, "--call", "xa-emit-elf-packed", "--args", Args, "--out-elf", Path],
        "numeric SIMD x86 encoder fixture"
    ),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Msg};
        false ->
            Raw = read_file(Path),
            case ((al_len(Raw) >= 255) andalso al_truthy(xav_enc_hex_at_p(Raw, 192, Hex, 0))) of
                true -> {values, true, "fpx_bytes=OK"};
                false -> {values, nil, "numeric SIMD x86 fixture: text bytes differ"}
            end
    end.

%% Pin every 256-bit AVX/AVX2 integer/compare/movemask & VEX.128 vmovq opcode 249..260, 268..272 against exact VEX bytes.
% local
% !caps: (!fs !exec)
% -spec xav_check_avx2_int_encoding(string(), string()) -> {boolean(), string()}.
xav_check_avx2_int_encoding(Comp, Td) ->
    Path = xav_path_join(Td, "enc_avx2_int.elf"),
    Args = ("(((0 \"_start\") (249 15 8 12) (250 0 15 8) (251 8 15 0) (252 15 0 8) " ++ "(253 15 8 30) (254 0 15 32) (255 8 15 177) (256 15 8) " ++ "(257 15 8 7 1) (258 8 15 1) (259 15 8) (260 8 15) " ++ "(268 15 8 12) (269 0 15 8) (270 10 4 10 1) (271 13 10) (272 13 10) (21)) ((46 1)) 0)"),
    Hex = ("c4413dfbfcc4c105dbc0c46105f4c0c4417d6cf8c4c10573d01ec4c17d73f720" ++ "c4417d70c7b1c4427d59f8c4633d38ff01c4437d39f801c441f96ef8c441f97ef8" ++ "c4413d64fcc4c10566c0c4415dc2d201c4417c50eac4417d50eac3"),
    {values, Ok, Msg} = xav_run_cmd(
        [Comp, "--call", "xa-emit-elf-packed", "--args", Args, "--out-elf", Path],
        "AVX2 integer x86 encoder fixture"
    ),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Msg};
        false ->
            Raw = read_file(Path),
            case ((al_len(Raw) >= 284) andalso al_truthy(xav_enc_hex_at_p(Raw, 192, Hex, 0))) of
                true -> {values, true, "avx2_int_bytes=OK"};
                false -> {values, nil, "AVX2 integer x86 fixture: text bytes differ"}
            end
    end.

%% Check exact bytes and code size before disassembly comparison, even on hosts without assembler tools.
% !caps: (!fs !exec !try)
% -spec xav_run_check_encoder_quiet(string(), string()) -> any().
xav_run_check_encoder_quiet(Comp, Td) ->
    {values, Ok, Msg} = xav_check_compact_encoding(Comp, Td),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Msg, nil};
        false ->
            {values, OkF, FpxMsg} = xav_check_fpx_encoding(Comp, Td),
            case (OkF =:= nil orelse OkF =:= []) of
                true -> {values, nil, FpxMsg, nil};
                false ->
                    {values, OkA, AvxMsg} = xav_check_avx2_int_encoding(Comp, Td),
                    case (OkA =:= nil orelse OkA =:= []) of
                        true -> {values, nil, AvxMsg, nil};
                        false ->
                            {values, OkG, GasMsg, SkipMsg} = xav_run_check_enc_vs_gas_quiet(Comp, Td),
                            case al_truthy(OkG) of
                                true -> {values, true, (Msg ++ " " ++ FpxMsg ++ " " ++ AvxMsg ++ " " ++ GasMsg), SkipMsg};
                                false -> {values, nil, GasMsg, SkipMsg}
                            end
                    end
            end
    end.

%% Part B driver: verify opcode size predictions, direct ELF64 disassembly, and 1-to-1 ELF64 vs GNU-as parity.
% !caps: (!io !fs !exec !try)
% -spec xav_run_check_encoder(string(), string()) -> any().
xav_run_check_encoder(Comp, Td) ->
    {values, Ok, Msg, SkipMsg} = xav_run_check_encoder_quiet(Comp, Td),
    case (not (SkipMsg =:= nil orelse SkipMsg =:= [])) of
        true -> print(SkipMsg);
        false -> nil
    end,
    {values, Ok, Msg}.

%% Print a list of buffered diagnostic lines in canonical order.
% !caps: !io
% -spec xav_print_lines(xai_str_list()) -> any().
xav_print_lines(Lines) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> nil;
        false ->
            print(al_car(Lines)),
            xav_print_lines(al_cdr(Lines))
    end.

%% Write the N-22 AIR multi-value `(return-val (values ...))` regression source file into `td` and return its path.
% !caps: !fs
% -spec xav_write_n22_reg(string()) -> string().
xav_write_n22_reg(Td) ->
    Lp = (Td ++ "/reg_n22.aln"),
    _W = write_file(
        Lp,
        ("(def throw2 () (return-val (values 10 20)))\n" ++ "(def throw3 () (return-val (values 10 20 30)))\n" ++ "(def throw8 () (return-val (values 1 2 3 4 5 6 7 8)))\n" ++ "(def throw-loop ((i i64) (n i64))\n" ++ "  (if (>= i n)\n" ++ "    (return-val (values i (+ i 1) (+ i 2)))\n" ++ "    (if (= i 3)\n" ++ "      (return-val (values 100 200))\n" ++ "      (throw-loop (+ i 1) n))))\n" ++ "(def throw-arena ((x i64))\n" ++ "  (with-arena\n" ++ "    (let ((xs (list x (+ x 1))))\n" ++ "      (return-val (values (car xs) (car (cdr xs)))))))\n" ++ "(def main ()\n" ++ "  (list\n" ++ "    (mv-let (a b) (catch-return (throw2)) (list a b))\n" ++ "    (mv-let (a b c) (catch-return (throw3)) (list a b c))\n" ++ "    (mv-let (a b c d e f g h) (catch-return (throw8)) (list a b c d e f g h))\n" ++ "    (mv-let (a b) (catch-return (throw-loop 0 5)) (list a b))\n" ++ "    (mv-let (a b c) (catch-return (throw-loop 4 6)) (list a b c))\n" ++ "    (mv-let (a b) (catch-return (throw-arena 41)) (list a b))))\n")
    ),
    Lp.

%% Write the Opus-3 R3 AIR MIR false-positive regression source into `td` and return its path: two case jump tables in
%% one loop whose edge-copy trampolines see different register state (one table also has an `xjtd_` default and the
%% outer join has no direct arm), and fixnum lengths scaled by non-multiple-of-8 immediates live across allocations.
%% Each was reported as an R1 violation before per-table .data jump-table targets, referenced-only `xjta_b_` aliases,
%% and immediate-multiplier imul kinds.
% !caps: !fs
% -spec xav_write_r3_reg(string()) -> string().
xav_write_r3_reg(Td) ->
    Lp = (Td ++ "/reg_r3.aln"),
    _W = write_file(
        Lp,
        ("(def lp0 (i acc a b)\n" ++ "  (if (<= i 0) acc\n" ++ "    (lp0 (- i 1) (case acc ((2 7) i) (1 (len (list 0 (case b (2 b) (10 a) (5 a) (11 b) (8 a) (6 a) (else b)))))\n" ++ "                   (10 i) (else 0)) a b)))\n" ++ "(def g (y) (cons y y))\n" ++ "(def scaled (x y) (let ((n (* (len x) 3))) (list n (g y))))\n" ++ "(def scaled-neg (x y) (let ((n (* (len x) -7))) (vec n (g y) (g n))))\n" ++ "(def main () (list (lp0 5 1 2 3) (lp0 7 1 6 8) (scaled \"abc\" 2) (scaled-neg (list 1 2) 3)))\n")
    ),
    Lp.

%% Write the tail-call regression source into `td` and return its path: adjacent mutually recursive typed functions,
%% an AIR tail call that the x64 backend folds into a conditional tail jcc to another function's entry, MV values
%% returned through rt_b_funcall inside with-arena (re-tagged only by the gs:[224]/gs:[216] cmovle clamp), and a
%% first-class `xa-try` builtin closure reference (`h.clo.new (sym xa-try)`).
% !caps: !fs
% -spec xav_write_tailfall_reg(string()) -> string().
xav_write_tailfall_reg(Td) ->
    Lp = (Td ++ "/reg_tailfall.aln"),
    _W = write_file(
        Lp,
        ("(def tf-even ((n i64)) -> i64 (if (fx= n 0) 1 (tf-odd (fx- n 1))))\n" ++ "(def tf-odd ((n i64)) -> i64 (if (fx= n 0) 0 (tf-even (fx- n 1))))\n" ++ "(def tf-ping ((n i64)) -> i64 (if (= n 0) 0 (tf-pong (- n 1))))\n" ++ "(def tf-pong ((n i64)) -> i64 (tf-ping n))\n" ++ "(def tf-arena (x) (with-arena (funcall (lambda (y) (values (list y) (list y y))) x)))\n" ++ "(def tf-try-clo () (!try !dyn) (let ((f xa-try)) (funcall f (lambda () 42))))\n" ++ "(def main () (!try !dyn) (list (tf-even 10) (tf-odd 7) (tf-ping 5) (mv-let (a b) (tf-arena 3) (list a b)) (tf-try-clo)))\n")
    ),
    Lp.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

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

