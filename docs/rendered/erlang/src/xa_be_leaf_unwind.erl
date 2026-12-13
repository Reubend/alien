% [Alien pure view (erlang) | 72 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_md_prefix_p/2, xa_be_leaf_md_lbl/2, xa_be_leaf_md_bodies/3, xa_be_leaf_md_until/4, xa_be_leaf_md_after/3, xa_be_x64_leaf_md_restores/2, xa_be_a64_leaf_md_restores/2, xa_be_x64_leaf_md_pushes/2, xa_be_a64_leaf_md_pairs/2, xa_be_leaf_md_desc/4, xa_be_leaf_md_has_lbl_p/3, xa_be_leaf_md_nth/2, xa_be_leaf_md_starts_p/2, xa_be_leaf_md_size/3, xa_be_leaf_md_ends/5, xa_be_leaf_md_npro/1, xa_be_leaf_md_epi_n/1, xa_be_leaf_md_epis/6, xa_be_leaf_md_slice/4, xa_be_leaf_md_off/2, xa_be_leaf_md_next/3, xa_be_leaf_md_x64_ends/6, xa_be_leaf_md_x64_pad/3, xa_be_leaf_md_record/7, xa_be_leaf_md_records/7, xa_be_leaf_md_text_len/1, xa_obj_leaf_attach/4, xa_be_leaf_md_set_nth/5, xa_obj_b_leaf_meta/1, xa_be_leaf_md_u/3, xa_be_leaf_md_u16s/2, xa_be_leaf_md_str/3, xa_be_leaf_md_pad4/2, xa_be_leaf_md_enc_rec/2, xa_be_leaf_md_enc_bytes/2, xa_be_leaf_md_enc_saves/2, xa_be_leaf_md_enc_epis/2, xa_be_leaf_md_encode/1, xa_be_leaf_md_enc_recs/2, xa_be_leaf_md_rd/3, xa_be_leaf_md_rd_loop/4, xa_be_leaf_md_decode/1, xa_be_leaf_md_dec_recs/4, xa_be_leaf_md_dec_bytes/4, xa_be_leaf_md_dec_u16s/4, xa_be_leaf_md_dec_saves/4, xa_be_leaf_md_dec_epis/5, xa_be_leaf_cfi_x64_dw/1, xa_be_leaf_cfi_uleb/2, xa_be_leaf_cfi_same/2, xa_be_leaf_cfi_off/3, xa_be_leaf_cfi_adv/4, xa_be_leaf_cfi_ops/1, xa_be_leaf_cfi_x64/1, xa_be_leaf_cfi_x64_dws/2, xa_be_leaf_cfi_x64_pushes/5, xa_be_leaf_cfi_x64_epis/4, xa_be_leaf_cfi_x64_pops/4, xa_be_leaf_md_drop/2, xa_be_leaf_cfi_a64/1, xa_be_leaf_cfi_a64_pairs/5, xa_be_leaf_cfi_a64_epis/4, xa_be_leaf_cfi_a64_lpairs/4, xa_be_leaf_cfi_funcs/3, xa_be_leaf_cfi_find/3, xa_be_leaf_cfi_guard_ops/1, xa_obj_leaf_elf_note/1, xa_obj_leaf_coff_dsecs/2, xa_be_leaf_elf_note_shdr/4, xa_be_leaf_drop_nils/2, xa_be_leaf_note_desc/1, xa_be_leaf_extra_recs/1]).

%% True when string s starts with prefix p.
xa_be_leaf_md_prefix_p(S, P) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= al_len(P)) of true -> string_eq_at(S, 0, P); false -> nil end;
        false -> nil
    end.

%% Label of a label instruction (x86-64 `(0 l)`, AArch64 `(lbl l)`), or nil.
xa_be_leaf_md_lbl(Ins, Isa) ->
    case ((is_list(Ins) andalso Ins =/= []) andalso
        (al_car(Ins) =:= case (Isa =:= "x86-64") of
            true -> 0;
            false -> lbl
        end)) of
        true -> al_nth(1, Ins);
        false -> nil
    end.

%% Collect `(c-sym . fast-insts)` for every `xa_lf_fast_<c-sym>` body of code (instructions after the fast label up to
%% the `xa_lf_slow_<c-sym>` label).
xa_be_leaf_md_bodies(Code, Isa, Acc) ->
    case (Code =:= nil orelse Code =:= []) of
        true -> lists:reverse(Acc);
        false ->
            L = xa_be_leaf_md_lbl(al_car(Code), Isa),
            case al_truthy(xa_be_leaf_md_prefix_p(L, "xa_lf_fast_")) of
                true ->
                    C = al_sub(L, 11, al_len(L)),
                    R = xa_be_leaf_md_until(al_cdr(Code), Isa, xa_be_leaf_slow_lbl(C), nil),
                    xa_be_leaf_md_bodies(
                        al_cdr(R),
                        Isa,
                        case al_null(al_car(R)) of
                            true -> Acc;
                            false -> al_cons(al_cons(C, al_car(R)), Acc)
                        end
                    );
                false -> xa_be_leaf_md_bodies(al_cdr(Code), Isa, Acc)
            end
    end.

%% `(insts . rest)`: the instructions of xs before label stop (insts nil when stop never appears).
xa_be_leaf_md_until(Xs, Isa, Stop, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [nil];
        false -> case (xa_be_leaf_md_lbl(al_car(Xs), Isa) =:= Stop) of
            true -> al_cons(lists:reverse(Acc), Xs);
            false -> xa_be_leaf_md_until(al_cdr(Xs), Isa, Stop, al_cons(al_car(Xs), Acc))
        end
    end.

%% Instructions of xs after label l (nil when absent).
xa_be_leaf_md_after(Xs, Isa, L) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_md_lbl(al_car(Xs), Isa) =:= L) of
            true -> al_cdr(Xs);
            false -> xa_be_leaf_md_after(al_cdr(Xs), Isa, L)
        end
    end.

%% x86-64 save slots `(kind reg off)` read from the bailout stub's restores (`mov r, [rbp+off]` / `movsd x, [rbp+off]`).
xa_be_x64_leaf_md_restores(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (al_car(al_car(Xs)) =:= 2) andalso
        (al_nth(2, al_car(Xs)) =:= 5)) of
        true -> xa_be_x64_leaf_md_restores(
            al_cdr(Xs),
            al_cons([g, al_nth(1, al_car(Xs)), al_nth(3, al_car(Xs))], Acc)
        );
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_car(al_car(Xs)) =:= 95) andalso
            (al_nth(2, al_car(Xs)) =:= 5)) of
            true -> xa_be_x64_leaf_md_restores(
                al_cdr(Xs),
                al_cons([f, al_nth(1, al_car(Xs)), al_nth(3, al_car(Xs))], Acc)
            );
            false -> lists:reverse(Acc)
        end
    end.

%% AArch64 save slots read from the bailout stub's `ldur-x` / `ldur-d` restores via x29.
xa_be_a64_leaf_md_restores(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (al_car(al_car(Xs)) =:= 'ldur-x') andalso
        (al_nth(2, al_car(Xs)) =:= 29)) of
        true -> xa_be_a64_leaf_md_restores(
            al_cdr(Xs),
            al_cons([g, al_nth(1, al_car(Xs)), al_nth(3, al_car(Xs))], Acc)
        );
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_car(al_car(Xs)) =:= 'ldur-d') andalso
            (al_nth(2, al_car(Xs)) =:= 29)) of
            true -> xa_be_a64_leaf_md_restores(
                al_cdr(Xs),
                al_cons([f, al_nth(1, al_car(Xs)), al_nth(3, al_car(Xs))], Acc)
            );
            false -> lists:reverse(Acc)
        end
    end.

%% x86-64 pushes after `push rbp; mov rbp, rsp` (callee-saved set in push order).
xa_be_x64_leaf_md_pushes(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(al_car(Xs)) =:= 18)) of
        true -> xa_be_x64_leaf_md_pushes(al_cdr(Xs), al_cons(al_nth(1, al_car(Xs)), Acc));
        false -> lists:reverse(Acc)
    end.

%% AArch64 callee-saved registers of the `stp-off r1 r2 29 k` pairs after the allocation (an xzr partner skipped).
xa_be_a64_leaf_md_pairs(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (al_car(al_car(Xs)) =:= 'stp-off') andalso
        (al_nth(3, al_car(Xs)) =:= 29)) of
        true ->
            xa_be_a64_leaf_md_pairs(
                al_cdr(Xs),
                begin
                    A1 = al_cons(al_nth(1, al_car(Xs)), Acc),
                    case (al_nth(2, al_car(Xs)) =:= 31) of
                        true -> A1;
                        false -> al_cons(al_nth(2, al_car(Xs)), A1)
                    end
                end
            );
        false -> lists:reverse(Acc)
    end.

%% Recover and check the descriptor of a fast body: `#(desc tier)` or nil. The descriptor is rebuilt from the
%% canonical prologue / stub, regenerated by the template emitter and compared exactly, and checked by
%% `xa-be-leaf-desc-ok-p`.
xa_be_leaf_md_desc(Insts, CSym, Isa, Abi) ->
    Bail = xa_be_leaf_bail_lbl(CSym),
    Stub = xa_be_leaf_md_after(Insts, Isa, Bail),
    Tier = case al_truthy(xa_be_leaf_md_has_lbl_p(Insts, Isa, Bail)) of
        true -> 2;
        false -> 1
    end,
    X64P = (Isa =:= "x86-64"),
    case (al_truthy(X64P) andalso (not (al_car(Insts) =:= [18, 5]))) of
        true -> al_vec([xa_be_leaf_frameless_desc(Isa, Abi), Tier]);
        false -> case ((not al_truthy(X64P)) andalso (not (al_car(Insts) =:= ['stp-pre', 29, 30, 31, -2]))) of
            true -> al_vec([xa_be_leaf_frameless_desc(Isa, Abi), Tier]);
            false -> Saves = case (Tier =:= 2) of
                true ->
                    case al_truthy(X64P) of
                        true -> xa_be_x64_leaf_md_restores(Stub, nil);
                        false -> xa_be_a64_leaf_md_restores(Stub, nil)
                    end;
                false -> nil
            end,
            A64SubP = case (not al_truthy(X64P)) of
                true ->
                    begin
                        Si = xa_be_leaf_md_nth(Insts, 2),
                        ((is_list(Si) andalso Si =/= []) andalso
                            (al_car(Si) =:= 'sub-i') andalso
                            (al_nth(1, Si) =:= 31) andalso
                            (al_nth(2, Si) =:= 31))
                    end;
                false -> nil
            end,
            Cs = case al_truthy(X64P) of
                true -> xa_be_x64_leaf_md_pushes(al_cdr(al_cdr(Insts)), nil);
                false ->
                    xa_be_a64_leaf_md_pairs(
                        case al_truthy(A64SubP) of
                            true -> al_cdr(al_cdr(al_cdr(Insts)));
                            false -> al_cdr(al_cdr(Insts))
                        end,
                        nil
                    )
            end,
            K = xa_list_len(Cs),
            SubIns = case al_truthy(X64P) of
                true -> xa_be_leaf_md_nth(Insts, al_wrap((2 + K)));
                false -> xa_be_leaf_md_nth(Insts, 2)
            end,
            N = case (al_truthy(X64P) andalso
                (is_list(SubIns) andalso SubIns =/= []) andalso
                (al_car(SubIns) =:= 12) andalso
                (al_nth(1, SubIns) =:= 4)) of
                true -> al_nth(2, SubIns);
                false -> case al_truthy(X64P) of
                    true -> 0;
                    false -> case al_truthy(A64SubP) of
                        true -> al_nth(3, SubIns);
                        false -> 0
                    end
                end
            end,
            D = xa_be_leaf_mk_desc(Isa, Abi, true, (Tier =:= 2), Cs, N, Saves),
            Pro = case al_truthy(X64P) of
                true -> xa_be_x64_leaf_prologue(D);
                false -> xa_be_a64_leaf_prologue(D)
            end,
            case ((N >= 0) andalso
                al_truthy(xa_be_leaf_md_starts_p(Insts, Pro)) andalso
                al_truthy(xa_be_leaf_desc_ok_p(D, Tier))) of
                true -> al_vec([D, Tier]);
                false -> nil
            end
        end
    end.

%% True when label l is defined in xs.
xa_be_leaf_md_has_lbl_p(Xs, Isa, L) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_md_lbl(al_car(Xs), Isa) =:= L) of
            true -> true;
            false -> xa_be_leaf_md_has_lbl_p(al_cdr(Xs), Isa, L)
        end
    end.

%% Element i of xs, or nil.
xa_be_leaf_md_nth(Xs, I) ->
    case (I < xa_list_len(Xs)) of
        true -> al_nth(I, Xs);
        false -> nil
    end.

%% True when list xs begins with list p.
xa_be_leaf_md_starts_p(Xs, P) ->
    case (P =:= nil orelse P =:= []) of
        true -> true;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> nil;
            false -> case (al_car(Xs) =:= al_car(P)) of
                true -> xa_be_leaf_md_starts_p(al_cdr(Xs), al_cdr(P));
                false -> nil
            end
        end
    end.

%% Byte size of instruction ins at absolute text offset pos.
xa_be_leaf_md_size(Ins, Pos, Isa) ->
    case (Isa =:= "x86-64") of
        true -> xa_inst_size_opts(Ins, Pos, nil);
        false -> xa_be_a64_form_size(Ins, Pos)
    end.

%% Vector of the end offset (relative to base) of every instruction of xs, starting at absolute offset base.
xa_be_leaf_md_ends(Xs, Isa, Base, Pos, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Np = al_wrap((Pos + xa_be_leaf_md_size(al_car(Xs), Pos, Isa))),
            xa_be_leaf_md_ends(al_cdr(Xs), Isa, Base, Np, al_cons(al_wrap((Np - Base)), Acc))
    end.

%% Number of prologue instructions that change the CFA or save a nonvolatile: x86-64 `push rbp`, `mov rbp, rsp`,
%% the k pushes and the allocation when n > 0; AArch64 `stp x29, x30`, `mov x29, sp`, optional `sub sp`, and pairs.
xa_be_leaf_md_npro(D) ->
    K = xa_list_len(xa_be_leaf_desc_cs(D)),
    AllocP = (xa_be_leaf_desc_n(D) > 0),
    case (not al_truthy(xa_be_leaf_desc_framed_p(D))) of
        true -> 0;
        false -> case (xa_be_leaf_desc_isa(D) =:= "x86-64") of
            true -> al_wrap((2 + al_wrap((K + case al_truthy(AllocP) of
    true -> 1;
    false -> 0
end))));
            false -> al_wrap((2 + al_wrap((case al_truthy(AllocP) of
    true -> 1;
    false -> 0
end + (al_wrap((K + 1)) bsr 1)))))
        end
    end.

%% Epilogue instruction count before the tail (x86-64 `[add] pops pop-rbp`; AArch64 `ldp pairs, mov sp, ldp-post`).
xa_be_leaf_md_epi_n(D) ->
    K = xa_list_len(xa_be_leaf_desc_cs(D)),
    case (xa_be_leaf_desc_isa(D) =:= "x86-64") of
        true ->
            al_wrap((K + case (xa_be_leaf_desc_n(D) > 0) of
    true -> 2;
    false -> 1
end));
        false -> al_wrap(((al_wrap((K + 1)) bsr 1) + 2))
    end.

%% Epilogues `(kind start ends)` of the code vector: one per `ret` or bailout jump to slow (framed bodies only).
xa_be_leaf_md_epis(Code, Ends, I, D, Slow, Acc) ->
    case (I >= al_len(Code)) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Code, I),
            Isa = xa_be_leaf_desc_isa(D),
            RetP = (Ins =:= case (Isa =:= "x86-64") of
    true -> [21];
    false -> [ret]
end),
            BailP = (Ins =:= case (Isa =:= "x86-64") of
    true -> [7, Slow];
    false -> [b, Slow]
end),
            M = xa_be_leaf_md_epi_n(D),
            case ((al_truthy(RetP) orelse al_truthy(BailP)) andalso (I >= M)) of
                true ->
                    xa_be_leaf_md_epis(
                        Code,
                        Ends,
                        al_wrap((I + 1)),
                        D,
                        Slow,
                        al_cons([
                            case al_truthy(RetP) of
                                true -> 0;
                                false -> 1
                            end,
                            case (al_wrap((I - M)) > 0) of
                                true -> al_at(Ends, al_wrap((al_wrap((I - M)) - 1)));
                                false -> 0
                            end,
                            xa_be_leaf_md_slice(Ends, al_wrap((I - M)), al_wrap((I + 1)), nil)
                        ], Acc)
                    );
                false -> xa_be_leaf_md_epis(Code, Ends, al_wrap((I + 1)), D, Slow, Acc)
            end
    end.

%% Elements [i, j) of vector v as a list.
xa_be_leaf_md_slice(V, I, J, Acc) ->
    case (I >= J) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_md_slice(V, al_wrap((I + 1)), J, al_cons(al_at(V, I), Acc))
    end.

%% Offset of the text symbol named nm among ObjBundle symbol records defs, or -1.
xa_be_leaf_md_off(Defs, Nm) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> -1;
        false -> case ((xa_obj_sym_name(al_car(Defs)) =:= Nm) andalso (xa_obj_sym_sec(al_car(Defs)) =:= text)) of
            true -> xa_obj_sym_off(al_car(Defs));
            false -> xa_be_leaf_md_off(al_cdr(Defs), Nm)
        end
    end.

%% Smallest offset > off of a non-dot text symbol of defs (the next owner), else lim.
xa_be_leaf_md_next(Defs, Off, Lim) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Lim;
        false -> case al_truthy(begin
            D = al_car(Defs),
            ((xa_obj_sym_sec(D) =:= text) andalso
                (xa_obj_sym_off(D) > Off) andalso
                (xa_obj_sym_off(D) < Lim) andalso
                is_list(xa_obj_sym_name(D)) andalso
                (not al_truthy(xa_obj_dot_lbl_p(xa_obj_sym_name(D)))))
        end) of
            true -> xa_be_leaf_md_next(al_cdr(Defs), Off, xa_obj_sym_off(al_car(Defs)));
            false -> xa_be_leaf_md_next(al_cdr(Defs), Off, Lim)
        end
    end.

%% x86-64 instruction end offsets (relative to fast-off) of every MIR instruction of insts, read from the ENCODED
%% bytes of text (the assembler may shorten branches, so MIR sizes are not used): each non-label instruction consumes
%% one decoded instruction, alignment padding consumes decoded NOPs up to the next 16-byte boundary, labels are empty.
%% Returns the vector of ends, or nil unless the walk ends exactly at slow-off.
xa_be_leaf_md_x64_ends(Insts, Text, Pos, FastOff, SlowOff, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true ->
            case (Pos =:= SlowOff) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Op = al_car(al_car(Insts)),
            case (Op =:= 0) of
                true -> xa_be_leaf_md_x64_ends(
                    al_cdr(Insts),
                    Text,
                    Pos,
                    FastOff,
                    SlowOff,
                    al_cons(al_wrap((Pos - FastOff)), Acc)
                );
                false -> case ((Op =:= 51) orelse (Op =:= 191)) of
                    true -> Np = xa_be_leaf_md_x64_pad(Text, Pos, SlowOff),
                    case (Np < 0) of
                        true -> nil;
                        false ->
                            xa_be_leaf_md_x64_ends(
                                al_cdr(Insts),
                                Text,
                                Np,
                                FastOff,
                                SlowOff,
                                al_cons(al_wrap((Np - FastOff)), Acc)
                            )
                    end;
                    false -> N = case (Pos < SlowOff) of
                        true -> xa_dwc_pk_len(xa_dwc_decode(Text, Pos, SlowOff));
                        false -> 0
                    end,
                    case (N =< 0) of
                        true -> nil;
                        false ->
                            xa_be_leaf_md_x64_ends(
                                al_cdr(Insts),
                                Text,
                                al_wrap((Pos + N)),
                                FastOff,
                                SlowOff,
                                al_cons(al_wrap((al_wrap((Pos + N)) - FastOff)), Acc)
                            )
                    end
                end
            end
    end.

%% Skip decoded padding instructions from pos to the next 16-byte boundary (-1 when it overshoots the range).
xa_be_leaf_md_x64_pad(Text, Pos, Lim) ->
    case ((Pos band 15) =:= 0) of
        true -> Pos;
        false -> case (Pos >= Lim) of
            true -> -1;
            false -> N = xa_dwc_pk_len(xa_dwc_decode(Text, Pos, Lim)),
            case (N =< 0) of
                true -> -1;
                false -> xa_be_leaf_md_x64_pad(Text, al_wrap((Pos + N)), Lim)
            end
        end
    end.

%% One record `#(c-sym c-off fast-off slow-off slow-end isa abi tier desc pro-ends epis)` or nil.
xa_be_leaf_md_record(CSym, Insts, Defs, TextSz, Isa, Abi, Text) ->
    COff = xa_be_leaf_md_off(Defs, CSym),
    FastOff = xa_be_leaf_md_off(Defs, xa_be_leaf_fast_lbl(CSym)),
    SlowOff = xa_be_leaf_md_off(Defs, xa_be_leaf_slow_lbl(CSym)),
    Dt = case ((COff < 0) orelse
        (FastOff < 0) orelse
        (SlowOff < 0) orelse
        (Insts =:= nil orelse Insts =:= [])) of
        true -> nil;
        false -> xa_be_leaf_md_desc(Insts, CSym, Isa, Abi)
    end,
    case (Dt =:= nil orelse Dt =:= []) of
        true -> nil;
        false ->
            D = al_at(Dt, 0),
            Code = xa_air_list_to_vec(Insts),
            Ends = case (Isa =:= "x86-64") of
                true -> xa_be_leaf_md_x64_ends(Insts, Text, FastOff, FastOff, SlowOff, nil);
                false -> xa_be_leaf_md_ends(Insts, Isa, FastOff, FastOff, nil)
            end,
            Total = case ((is_tuple(Ends) andalso element(1, Ends) =:= al_vec) andalso (al_len(Ends) > 0)) of
                true -> al_at(Ends, al_wrap((al_len(Ends) - 1)));
                false -> -1
            end,
            case ((Ends =:= nil orelse Ends =:= []) orelse
                (not (al_wrap((FastOff + Total)) =:= SlowOff)) orelse
                (COff > FastOff)) of
                true -> nil;
                false ->
                    al_vec([
                        CSym,
                        COff,
                        FastOff,
                        SlowOff,
                        xa_be_leaf_md_next(Defs, SlowOff, TextSz),
                        Isa,
                        Abi,
                        al_at(Dt, 1),
                        D,
                        xa_be_leaf_md_slice(Ends, 0, xa_be_leaf_md_npro(D), nil),
                        case al_truthy(xa_be_leaf_desc_framed_p(D)) of
                            true -> xa_be_leaf_md_epis(Code, Ends, 0, D, xa_be_leaf_slow_lbl(CSym), nil);
                            false -> nil
                        end
                    ])
            end
    end.

%% Records of every fast body of code in a bundle (isa "x86-64" or "aarch64").
xa_be_leaf_md_records(Bodies, Defs, TextSz, Isa, Abi, Text, Acc) ->
    case (Bodies =:= nil orelse Bodies =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = xa_be_leaf_md_record(al_car(al_car(Bodies)), al_cdr(al_car(Bodies)), Defs, TextSz, Isa, Abi, Text),
            xa_be_leaf_md_records(
                al_cdr(Bodies),
                Defs,
                TextSz,
                Isa,
                Abi,
                Text,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> al_cons(R, Acc)
                end
            )
    end.

%% Byte length of an ObjBundle text payload.
xa_be_leaf_md_text_len(P) ->
    case is_list(P) of
        true -> al_len(P);
        false -> xa_obj_elf_payload_len(P)
    end.

%% Attach the leaf metadata of the final code: ObjBundle field 16 gets the Section 6.3 gate payload (one record per
%% export of exps, see `src/xa_be_leaf_meta.aln`) and field 17 the per-PC unwind descriptors of the accepted fast
%% bodies (read only by the `-g` post-passes). A bundle with neither is returned unchanged, so its bytes do not change.
xa_obj_leaf_attach(Bundle, Code, Isa, Exps) ->
    Bodies = xa_be_leaf_md_bodies(Code, Isa, nil),
    Abi = case (not (Isa =:= "x86-64")) of
        true -> "aapcs64";
        false -> case (xa_obj_b_fmt(Bundle) =:= "coff64") of
            true -> "win64";
            false -> "sysv"
        end
    end,
    Recs = case (Bodies =:= nil orelse Bodies =:= []) of
        true -> nil;
        false ->
            xa_be_leaf_md_records(
                Bodies,
                xa_append_fast(xa_obj_b_locals(Bundle), xa_obj_b_globals(Bundle)),
                xa_be_leaf_md_text_len(xa_obj_b_text(Bundle)),
                Isa,
                Abi,
                case (Isa =:= "x86-64") of
                    true -> xa_obj_elf_payload_str(xa_obj_b_text(Bundle));
                    false -> ""
                end,
                nil
            )
    end,
    Unw = case (Recs =:= nil orelse Recs =:= []) of
        true -> nil;
        false -> xa_be_leaf_md_encode(Recs)
    end,
    Gate = xa_be_leaf_gm_payload(Bundle, Code, Isa, Exps),
    case ((Unw =:= nil orelse Unw =:= []) andalso (Gate =:= nil orelse Gate =:= [])) of
        true -> Bundle;
        false -> xa_be_leaf_gm_set(Bundle, Gate, Unw)
    end.

%% List xs with element n replaced by v.
xa_be_leaf_md_set_nth(Xs, N, V, I, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_md_set_nth(
                al_cdr(Xs),
                N,
                V,
                al_wrap((I + 1)),
                al_cons(case (I =:= N) of
                    true -> V;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% The leaf metadata bytes of a bundle (field 16), or nil.
xa_obj_b_leaf_meta(B) ->
    case (xa_list_len(B) > 16) of
        true ->
            M = al_nth(16, B),
            case (is_list(M) andalso (al_len(M) > 0)) of
                true -> M;
                false -> nil
            end;
        false -> nil
    end.

%% Push the little-endian bytes of v (n bytes) onto reversed byte list acc.
xa_be_leaf_md_u(V, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_be_leaf_md_u((V bsr 8), al_wrap((N - 1)), al_cons((V band 255), Acc))
    end.

%% Push a list of u16 values.
xa_be_leaf_md_u16s(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_md_u16s(al_cdr(Xs), xa_be_leaf_md_u(al_car(Xs), 2, Acc))
    end.

%% Push the bytes of string s.
xa_be_leaf_md_str(S, I, Acc) ->
    case (I >= al_len(S)) of
        true -> Acc;
        false -> xa_be_leaf_md_str(S, al_wrap((I + 1)), al_cons(al_at(S, I), Acc))
    end.

%% Push zero padding until the byte count n is a multiple of 4.
xa_be_leaf_md_pad4(N, Acc) ->
    case ((N band 3) =:= 0) of
        true -> Acc;
        false -> xa_be_leaf_md_pad4(al_wrap((N + 1)), al_cons(0, Acc))
    end.

%% Encode one record onto reversed acc.
xa_be_leaf_md_enc_rec(R, Acc) ->
    D = al_at(R, 8),
    Cs = xa_be_leaf_desc_cs(D),
    Sv = xa_be_leaf_desc_saves(D),
    Pro = al_at(R, 9),
    Epis = al_at(R, 10),
    Fl = (case al_truthy(xa_be_leaf_desc_framed_p(D)) of
    true -> 1;
    false -> 0
end bor (case al_truthy(xa_be_leaf_desc_raw_p(D)) of
    true -> 2;
    false -> 0
end bor case (al_at(R, 7) =:= 2) of
    true -> 4;
    false -> 0
end)),
    _Th1_1 = begin
        _Th1 = Acc,
        _Th2 = xa_be_leaf_md_u(al_at(R, 1), 4, _Th1),
        _Th3 = xa_be_leaf_md_u(al_at(R, 2), 4, _Th2),
        _Th4 = xa_be_leaf_md_u(al_at(R, 3), 4, _Th3),
        _Th5 = xa_be_leaf_md_u(al_at(R, 4), 4, _Th4),
        _Th6 = al_cons(case (al_at(R, 5) =:= "x86-64") of
    true -> 1;
    false -> 2
end, _Th5),
        _Th7 = al_cons(case (al_at(R, 6) =:= "win64") of
    true -> 2;
    false -> case (al_at(R, 6) =:= "aapcs64") of
        true -> 3;
        false -> 1
    end
end, _Th6),
        _Th8 = al_cons(al_at(R, 7), _Th7),
        _Th9 = al_cons(Fl, _Th8),
        _Th10 = xa_be_leaf_md_u(xa_be_leaf_desc_n(D), 4, _Th9),
        _Th11 = al_cons(xa_list_len(Cs), _Th10),
        _Th12 = al_cons(xa_list_len(Sv), _Th11),
        _Th13 = al_cons(xa_list_len(Pro), _Th12),
        _Th14 = al_cons(xa_list_len(Epis), _Th13),
        _Th15 = xa_be_leaf_md_u(al_len(al_at(R, 0)), 2, _Th14),
        xa_be_leaf_md_str(al_at(R, 0), 0, _Th15)
    end,
    _Th2_1 = xa_be_leaf_md_enc_bytes(Cs, _Th1_1),
    _Th3_1 = xa_be_leaf_md_enc_saves(Sv, _Th2_1),
    _Th4_1 = xa_be_leaf_md_u16s(Pro, _Th3_1),
    xa_be_leaf_md_enc_epis(Epis, _Th4_1).

xa_be_leaf_md_enc_bytes(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_md_enc_bytes(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

xa_be_leaf_md_enc_saves(Sv, Acc) ->
    case (Sv =:= nil orelse Sv =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_md_enc_saves(
                al_cdr(Sv),
                xa_be_leaf_md_u(
                    (al_nth(2, al_car(Sv)) band 65535),
                    2,
                    [al_nth(1, al_car(Sv)) | al_cons(case (al_nth(0, al_car(Sv)) =:= g) of
                        true -> 0;
                        false -> 1
                    end, Acc)]
                )
            )
    end.

xa_be_leaf_md_enc_epis(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            E = al_car(Es),
            xa_be_leaf_md_enc_epis(
                al_cdr(Es),
                xa_be_leaf_md_u16s(
                    al_nth(2, E),
                    xa_be_leaf_md_u(al_nth(1, E), 2, [xa_list_len(al_nth(2, E)) | al_cons(al_nth(0, E), Acc)])
                )
            )
    end.

%% Encode records as the metadata desc bytes (header + records + padding).
xa_be_leaf_md_encode(Recs) ->
    Body = xa_be_leaf_md_enc_recs(Recs, xa_be_leaf_md_u(xa_list_len(Recs), 4, xa_be_leaf_md_u(1, 4, nil))),
    Padded = xa_be_leaf_md_pad4(xa_list_len(Body), Body),
    xa_dwc_bytes(Padded).

xa_be_leaf_md_enc_recs(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_md_enc_recs(al_cdr(Rs), xa_be_leaf_md_enc_rec(al_car(Rs), Acc))
    end.

%% Little-endian unsigned n-byte read of string s at off.
xa_be_leaf_md_rd(S, Off, N) ->
    xa_be_leaf_md_rd_loop(S, Off, al_wrap((N - 1)), 0).

xa_be_leaf_md_rd_loop(S, Off, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            xa_be_leaf_md_rd_loop(
                S,
                Off,
                al_wrap((I - 1)),
                (al_wrap((Acc bsl 8)) bor al_at(S, al_wrap((Off + I))))
            )
    end.

%% Decode metadata desc bytes into records `#(name c-off fast-off slow-off slow-end isa abi tier flags n cs saves pro
%% epis)` (cs a list, saves `(kind reg off)`, pro a list of ends, epis `(kind start ends)`), or nil when malformed.
xa_be_leaf_md_decode(S) ->
    case ((not is_list(S)) orelse (al_len(S) < 8) orelse (not (xa_be_leaf_md_rd(S, 0, 4) =:= 1))) of
        true -> nil;
        false -> xa_be_leaf_md_dec_recs(S, 8, xa_be_leaf_md_rd(S, 4, 4), nil)
    end.

xa_be_leaf_md_dec_recs(S, P, K, Acc) ->
    Sz = al_len(S),
    case (K =< 0) of
        true -> lists:reverse(Acc);
        false -> case (al_wrap((P + 30)) > Sz) of
            true -> nil;
            false -> Ncs = al_at(S, al_wrap((P + 24))),
            Nsv = al_at(S, al_wrap((P + 25))),
            Npro = al_at(S, al_wrap((P + 26))),
            Nepi = al_at(S, al_wrap((P + 27))),
            Nl = xa_be_leaf_md_rd(S, al_wrap((P + 28)), 2),
            Q0 = al_wrap((P + 30)),
            Q1 = al_wrap((Q0 + Nl)),
            Q2 = al_wrap((Q1 + Ncs)),
            Q3 = al_wrap((Q2 + al_wrap((4 * Nsv)))),
            Q4 = al_wrap((Q3 + al_wrap((2 * Npro)))),
            case (Q4 > Sz) of
                true -> nil;
                false ->
                    Er = xa_be_leaf_md_dec_epis(S, Q4, Nepi, Sz, nil),
                    case (Er =:= bad) of
                        true -> nil;
                        false ->
                            xa_be_leaf_md_dec_recs(
                                S,
                                al_cdr(Er),
                                al_wrap((K - 1)),
                                al_cons(al_vec([
                                    al_sub(S, Q0, Q1),
                                    xa_be_leaf_md_rd(S, P, 4),
                                    xa_be_leaf_md_rd(S, al_wrap((P + 4)), 4),
                                    xa_be_leaf_md_rd(S, al_wrap((P + 8)), 4),
                                    xa_be_leaf_md_rd(S, al_wrap((P + 12)), 4),
                                    case (al_at(S, al_wrap((P + 16))) =:= 1) of
                                        true -> "x86-64";
                                        false -> "aarch64"
                                    end,
                                    al_at(S, al_wrap((P + 17))),
                                    al_at(S, al_wrap((P + 18))),
                                    al_at(S, al_wrap((P + 19))),
                                    xa_be_leaf_md_rd(S, al_wrap((P + 20)), 4),
                                    xa_be_leaf_md_dec_bytes(S, Q1, Ncs, nil),
                                    xa_be_leaf_md_dec_saves(S, Q2, Nsv, nil),
                                    xa_be_leaf_md_dec_u16s(S, Q3, Npro, nil),
                                    al_car(Er)
                                ]), Acc)
                            )
                    end
            end
        end
    end.

xa_be_leaf_md_dec_bytes(S, P, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_md_dec_bytes(S, al_wrap((P + 1)), al_wrap((N - 1)), al_cons(al_at(S, P), Acc))
    end.

xa_be_leaf_md_dec_u16s(S, P, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_md_dec_u16s(
                S,
                al_wrap((P + 2)),
                al_wrap((N - 1)),
                al_cons(xa_be_leaf_md_rd(S, P, 2), Acc)
            )
    end.

xa_be_leaf_md_dec_saves(S, P, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false ->
            O = xa_be_leaf_md_rd(S, al_wrap((P + 2)), 2),
            xa_be_leaf_md_dec_saves(
                S,
                al_wrap((P + 4)),
                al_wrap((N - 1)),
                al_cons([
                    case (al_at(S, P) =:= 0) of
                        true -> g;
                        false -> f
                    end,
                    al_at(S, al_wrap((P + 1))),
                    case (O >= 32768) of
                        true -> al_wrap((O - 65536));
                        false -> O
                    end
                ], Acc)
            )
    end.

xa_be_leaf_md_dec_epis(S, P, N, Sz, Acc) ->
    case (N =< 0) of
        true -> al_cons(lists:reverse(Acc), P);
        false -> case (al_wrap((P + 4)) > Sz) of
            true -> bad;
            false -> M = al_at(S, al_wrap((P + 1))),
            Nxt = al_wrap((al_wrap((P + 4)) + al_wrap((2 * M)))),
            case (Nxt > Sz) of
                true -> bad;
                false ->
                    xa_be_leaf_md_dec_epis(
                        S,
                        Nxt,
                        al_wrap((N - 1)),
                        Sz,
                        al_cons([
                            al_at(S, P),
                            xa_be_leaf_md_rd(S, al_wrap((P + 2)), 2),
                            xa_be_leaf_md_dec_u16s(S, al_wrap((P + 4)), M, nil)
                        ], Acc)
                    )
            end
        end
    end.

%% DWARF register number of x86-64 register id r (Alien ids rax rcx rdx rbx rsp rbp rsi rdi r8..r15).
xa_be_leaf_cfi_x64_dw(R) ->
    case (R < 8) of
        true -> al_nth(R, [0, 2, 1, 3, 7, 6, 4, 5]);
        false -> R
    end.

%% Push a ULEB128 value onto the reversed op list.
xa_be_leaf_cfi_uleb(V, Acc) ->
    xa_dwc_uleb(V, Acc).

%% `DW_CFA_same_value r` (0x08) for each register of rs.
xa_be_leaf_cfi_same(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_cfi_same(al_cdr(Rs), xa_be_leaf_cfi_uleb(al_car(Rs), al_cons(8, Acc)))
    end.

%% `DW_CFA_offset r, f` (0x80 | r) with factored offset f.
xa_be_leaf_cfi_off(R, F, Acc) ->
    xa_be_leaf_cfi_uleb(F, al_cons((128 bor R), Acc)).

%% Advance from loc to pc (code units of `unit` bytes): `(new-loc . acc)`.
xa_be_leaf_cfi_adv(Loc, Pc, Unit, Acc) ->
    case (Pc =< Loc) of
        true -> al_cons(Loc, Acc);
        false -> al_cons(Pc, xa_dwc_emit_advance(al_div(al_wrap((Pc - Loc)), Unit), Acc))
    end.

%% Reversed CFI ops of a decoded record (see `xa-be-leaf-md-decode`): a frameless body keeps the CIE rule (one
%% `DW_CFA_nop`); a framed body gets the initial same_value rows, per-prologue rows and per-epilogue rows.
xa_be_leaf_cfi_ops(R) ->
    case ((al_at(R, 8) band 1) =:= 0) of
        true -> [0];
        false -> case (al_at(R, 5) =:= "x86-64") of
            true -> xa_be_leaf_cfi_x64(R);
            false -> xa_be_leaf_cfi_a64(R)
        end
    end.

%% x86-64: initial same_value rbp + <cs>; after `push rbp`: def_cfa_offset 16, offset rbp at CFA-16; after
%% `mov rbp, rsp`: def_cfa_register rbp; after each `push <cs_i>` (1-based i): offset <cs_i> at CFA-(16+8i).
xa_be_leaf_cfi_x64(R) ->
    Cs = xa_be_leaf_cfi_x64_dws(al_at(R, 10), nil),
    Pro = al_at(R, 12),
    A0 = xa_be_leaf_cfi_same(al_cons(6, Cs), nil),
    S1 = xa_be_leaf_cfi_adv(0, al_nth(0, Pro), 1, A0),
    A1 = xa_be_leaf_cfi_off(6, 2, xa_be_leaf_cfi_uleb(16, al_cons(14, al_cdr(S1)))),
    S2 = xa_be_leaf_cfi_adv(al_car(S1), al_nth(1, Pro), 1, A1),
    A2 = xa_be_leaf_cfi_uleb(6, al_cons(13, al_cdr(S2))),
    S3 = xa_be_leaf_cfi_x64_pushes(Cs, al_cdr(al_cdr(Pro)), 3, al_car(S2), A2),
    al_cdr(xa_be_leaf_cfi_x64_epis(al_at(R, 13), Cs, al_car(S3), al_cdr(S3))).

xa_be_leaf_cfi_x64_dws(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_cfi_x64_dws(al_cdr(Rs), al_cons(xa_be_leaf_cfi_x64_dw(al_car(Rs)), Acc))
    end.

xa_be_leaf_cfi_x64_pushes(Cs, Pro, F, Loc, Acc) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Pro =:= nil orelse Pro =:= [])) of
        true -> al_cons(Loc, Acc);
        false ->
            S = xa_be_leaf_cfi_adv(Loc, al_car(Pro), 1, Acc),
            xa_be_leaf_cfi_x64_pushes(
                al_cdr(Cs),
                al_cdr(Pro),
                al_wrap((F + 1)),
                al_car(S),
                xa_be_leaf_cfi_off(al_car(Cs), F, al_cdr(S))
            )
    end.

%% x86-64 epilogues: remember_state at the start; after `add rsp, N` no change; after each `pop <cs>` same_value;
%% after `pop rbp` def_cfa rsp+8 and same_value rbp; restore_state after the `ret` / `jmp xa_lf_slow_<c-sym>`.
xa_be_leaf_cfi_x64_epis(Es, Cs, Loc, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(Loc, Acc);
        false ->
            E = al_car(Es),
            Ends = al_nth(2, E),
            M = xa_list_len(Ends),
            S0 = xa_be_leaf_cfi_adv(Loc, al_nth(1, E), 1, Acc),
            Nalloc = al_wrap((al_wrap((M - 2)) - xa_list_len(Cs))),
            S1 = xa_be_leaf_cfi_x64_pops(
                lists:reverse(Cs),
                xa_be_leaf_md_drop(Ends, Nalloc),
                al_car(S0),
                al_cons(10, al_cdr(S0))
            ),
            Pr = al_car(xa_be_leaf_md_drop(Ends, al_wrap((Nalloc + xa_list_len(Cs))))),
            S2 = xa_be_leaf_cfi_adv(al_car(S1), Pr, 1, al_cdr(S1)),
            A2 = xa_be_leaf_cfi_same([6], xa_be_leaf_cfi_uleb(8, xa_be_leaf_cfi_uleb(7, al_cons(12, al_cdr(S2))))),
            S3 = xa_be_leaf_cfi_adv(al_car(S2), al_nth(al_wrap((M - 1)), Ends), 1, A2),
            xa_be_leaf_cfi_x64_epis(al_cdr(Es), Cs, al_car(S3), al_cons(11, al_cdr(S3)))
    end.

xa_be_leaf_cfi_x64_pops(Rs, Ends, Loc, Acc) ->
    case ((Rs =:= nil orelse Rs =:= []) orelse (Ends =:= nil orelse Ends =:= [])) of
        true -> al_cons(Loc, Acc);
        false ->
            S = xa_be_leaf_cfi_adv(Loc, al_car(Ends), 1, Acc),
            xa_be_leaf_cfi_x64_pops(
                al_cdr(Rs),
                al_cdr(Ends),
                al_car(S),
                xa_be_leaf_cfi_same([al_car(Rs)], al_cdr(S))
            )
    end.

%% The list xs without its first n elements.
xa_be_leaf_md_drop(Xs, N) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> Xs;
        false -> xa_be_leaf_md_drop(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% AArch64: initial same_value x29, x30, <cs>; after `stp x29, x30, [sp, #-16]!`: def_cfa_offset 16, offset x29 at
%% CFA-16, x30 at CFA-8; after `mov x29, sp`: def_cfa_register x29; after pair j (`[x29, #-16(j+1)]`): offsets of its
%% registers at CFA-(32+16j) and CFA-(24+16j) (an xzr partner gets no row).
xa_be_leaf_cfi_a64(R) ->
    Cs = al_at(R, 10),
    Pro = al_at(R, 12),
    A0 = xa_be_leaf_cfi_same([29 | al_cons(30, Cs)], nil),
    S1 = xa_be_leaf_cfi_adv(0, al_nth(0, Pro), 4, A0),
    A1 = xa_be_leaf_cfi_off(
        30,
        1,
        xa_be_leaf_cfi_off(29, 2, xa_be_leaf_cfi_uleb(16, al_cons(14, al_cdr(S1))))
    ),
    S2 = xa_be_leaf_cfi_adv(al_car(S1), al_nth(1, Pro), 4, A1),
    A2 = xa_be_leaf_cfi_uleb(29, al_cons(13, al_cdr(S2))),
    S3 = xa_be_leaf_cfi_a64_pairs(
        Cs,
        xa_be_leaf_md_drop(
            Pro,
            case (al_at(R, 9) > 0) of
                true -> 3;
                false -> 2
            end
        ),
        4,
        al_car(S2),
        A2
    ),
    al_cdr(xa_be_leaf_cfi_a64_epis(al_at(R, 13), Cs, al_car(S3), al_cdr(S3))).

xa_be_leaf_cfi_a64_pairs(Cs, Pro, F, Loc, Acc) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Pro =:= nil orelse Pro =:= [])) of
        true -> al_cons(Loc, Acc);
        false ->
            S = xa_be_leaf_cfi_adv(Loc, al_car(Pro), 4, Acc),
            A1 = xa_be_leaf_cfi_off(al_car(Cs), F, al_cdr(S)),
            A2 = case al_pairp(al_cdr(Cs)) of
                true -> xa_be_leaf_cfi_off(al_car(al_cdr(Cs)), al_wrap((F - 1)), A1);
                false -> A1
            end,
            xa_be_leaf_cfi_a64_pairs(
                case al_pairp(al_cdr(Cs)) of
                    true -> al_cdr(al_cdr(Cs));
                    false -> nil
                end,
                al_cdr(Pro),
                al_wrap((F + 2)),
                al_car(S),
                A2
            )
    end.

%% AArch64 epilogues: remember_state; after each `ldp` pair same_value for its registers; after `mov sp, x29`
%% def_cfa sp+16; after `ldp x29, x30, [sp], #16` def_cfa_offset 0 + same_value x29 + same_value x30; restore_state
%% after the `ret` / `b xa_lf_slow_<c-sym>` (an advance past that 4-byte instruction precedes it).
xa_be_leaf_cfi_a64_epis(Es, Cs, Loc, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(Loc, Acc);
        false ->
            E = al_car(Es),
            Ends = al_nth(2, E),
            M = xa_list_len(Ends),
            Np = (al_wrap((xa_list_len(Cs) + 1)) bsr 1),
            S0 = xa_be_leaf_cfi_adv(Loc, al_nth(1, E), 4, Acc),
            S1 = xa_be_leaf_cfi_a64_lpairs(Cs, Ends, al_car(S0), al_cons(10, al_cdr(S0))),
            S2 = xa_be_leaf_cfi_adv(al_car(S1), al_nth(Np, Ends), 4, al_cdr(S1)),
            A2 = xa_be_leaf_cfi_uleb(16, xa_be_leaf_cfi_uleb(31, al_cons(12, al_cdr(S2)))),
            S3 = xa_be_leaf_cfi_adv(al_car(S2), al_nth(al_wrap((Np + 1)), Ends), 4, A2),
            A3 = xa_be_leaf_cfi_same([29, 30], xa_be_leaf_cfi_uleb(0, al_cons(14, al_cdr(S3)))),
            S4 = xa_be_leaf_cfi_adv(al_car(S3), al_nth(al_wrap((M - 1)), Ends), 4, A3),
            xa_be_leaf_cfi_a64_epis(al_cdr(Es), Cs, al_car(S4), al_cons(11, al_cdr(S4)))
    end.

xa_be_leaf_cfi_a64_lpairs(Cs, Ends, Loc, Acc) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Ends =:= nil orelse Ends =:= [])) of
        true -> al_cons(Loc, Acc);
        false ->
            S = xa_be_leaf_cfi_adv(Loc, al_car(Ends), 4, Acc),
            xa_be_leaf_cfi_a64_lpairs(
                case al_pairp(al_cdr(Cs)) of
                    true -> al_cdr(al_cdr(Cs));
                    false -> nil
                end,
                al_cdr(Ends),
                al_car(S),
                xa_be_leaf_cfi_same(
                    case al_pairp(al_cdr(Cs)) of
                        true -> [al_car(Cs), al_car(al_cdr(Cs))];
                        false -> [al_car(Cs)]
                    end,
                    al_cdr(S)
                )
            )
    end.

%% Replace the CFI seed of every function record `(off len seed)` that starts a fast body of recs with that body's
%% descriptor-driven op list, and of every record that starts its frameless `c-sym` guard with the fast body's initial
%% `DW_CFA_same_value` rows (Section 3.6: the guard writes none of the tracked registers; Sol R1 B2), both consumed by
%% `xa-dw-fn-ops` for `.debug_frame` and `.eh_frame` alike; other functions keep their seed.
xa_be_leaf_cfi_funcs(Cf, Recs, Acc) ->
    case (Cf =:= nil orelse Cf =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Cf),
            R = xa_be_leaf_cfi_find(Recs, al_nth(0, F), 2),
            G = xa_be_leaf_cfi_find(Recs, al_nth(0, F), 1),
            xa_be_leaf_cfi_funcs(
                al_cdr(Cf),
                Recs,
                al_cons(case (al_truthy(R) andalso (al_nth(1, F) =:= al_wrap((al_at(R, 3) - al_at(R, 2))))) of
                    true -> [al_nth(0, F), al_nth(1, F), xa_be_leaf_cfi_ops(R)];
                    false -> case (al_truthy(G) andalso (al_nth(1, F) =:= al_wrap((al_at(G, 2) - al_at(G, 1))))) of
                        true -> [al_nth(0, F), al_nth(1, F), xa_be_leaf_cfi_guard_ops(G)];
                        false -> F
                    end
                end, Acc)
            )
    end.

xa_be_leaf_cfi_find(Recs, Off, K) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Recs), K) =:= Off) of
            true -> al_car(Recs);
            false -> xa_be_leaf_cfi_find(al_cdr(Recs), Off, K)
        end
    end.

%% Reversed CFI ops of the frameless `c-sym` guard of record r: the initial `DW_CFA_same_value` rows of its framed fast
%% body (x86-64 rbp and every `<cs_i>`, AArch64 x29, x30 and every `<cs_i>`), or the CIE rule for a frameless fast body.
xa_be_leaf_cfi_guard_ops(R) ->
    case ((al_at(R, 8) band 1) =:= 0) of
        true -> [0];
        false -> case (al_at(R, 5) =:= "x86-64") of
            true -> xa_be_leaf_cfi_same(al_cons(6, xa_be_leaf_cfi_x64_dws(al_at(R, 10), nil)), nil);
            false -> xa_be_leaf_cfi_same([29 | al_cons(30, al_at(R, 10))], nil)
        end
    end.

%% ELF note of the gate payload desc: namesz 6 ("Alien\0" padded to 8), descsz, type 1 (`NT_ALIEN_LEAF`), then the
%% desc padded with zero bytes to a multiple of 4 (the padding lies outside descsz).
xa_obj_leaf_elf_note(Desc) ->
    Acc = xa_be_leaf_md_str(
        "Alien",
        0,
        xa_be_leaf_md_u(1, 4, xa_be_leaf_md_u(al_len(Desc), 4, xa_be_leaf_md_u(6, 4, nil)))
    ),
    Hdr = xa_dwc_bytes([0 | [0 | al_cons(0, Acc)]]),
    bytes_concat([Hdr, Desc, xa_dwc_bytes(xa_be_leaf_md_pad4(al_len(Desc), nil))]).

%% COFF metadata section record `(name data patches relocs flags)` appended LAST after any DWARF sections:
%% IMAGE_SCN_CNT_INITIALIZED_DATA | LNK_REMOVE | ALIGN_4BYTES | MEM_DISCARDABLE | MEM_READ (0x42300840), never loaded.
xa_obj_leaf_coff_dsecs(Bundle, Dsecs) ->
    M = xa_obj_b_leaf_meta(Bundle),
    case (M =:= nil orelse M =:= []) of
        true -> Dsecs;
        false -> xa_append_fast(Dsecs, [[".alienlf", M, #{}, nil, 1110444096]])
    end.

%% Push the ELF section header of the optional `.note.alien.leaf` section (SHT_NOTE, no flags, align 4) onto acc.
xa_be_leaf_elf_note_shdr(Note, Nm, Off, Acc) ->
    case (Note =:= nil orelse Note =:= []) of
        true -> Acc;
        false -> xa_obj_elf_push_shdr(Nm, 7, 0, 0, Off, al_len(Note), 0, 0, 4, 0, Acc)
    end.

%% The elements of xs that are not nil (in order).
xa_be_leaf_drop_nils(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_car(Xs)) of
            true -> xa_be_leaf_drop_nils(al_cdr(Xs), Acc);
            false -> xa_be_leaf_drop_nils(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% The desc bytes of an ELF `NT_ALIEN_LEAF` note section payload (12-byte header, 8-byte "Alien" name), or nil.
xa_be_leaf_note_desc(S) ->
    case ((not is_list(S)) orelse (al_len(S) < 20) orelse (not (xa_be_leaf_md_rd(S, 0, 4) =:= 6))) of
        true -> nil;
        false ->
            N = xa_be_leaf_md_rd(S, 4, 4),
            case (al_wrap((20 + N)) > al_len(S)) of
                true -> nil;
                false -> al_sub(S, 20, al_wrap((20 + N)))
            end
    end.

%% Decoded per-PC unwind records carried in slot 4 of a `-g` post-pass `extra` vector (ObjBundle field 17; the
%% object's metadata section holds only the Section 6.3 gate payload), or nil.
xa_be_leaf_extra_recs(Extra) ->
    case ((is_tuple(Extra) andalso element(1, Extra) =:= al_vec) andalso
        (al_len(Extra) > 4) andalso
        is_list(al_at(Extra, 4))) of
        true -> xa_be_leaf_md_decode(al_at(Extra, 4));
        false -> nil
    end.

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

