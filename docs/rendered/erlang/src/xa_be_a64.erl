% [Alien pure view (erlang) | 133 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_fixnum_fits/1, xa_be_a64_i32_fits/1, xa_be_a64_align_up/2, xa_be_a64_max2/2, xa_be_a64_op_sym/1, xa_be_a64_op_str/1, xa_be_a64_in_list_p/2, xa_be_a64_join_errs_loop/2, xa_be_a64_join_errs/1, xa_be_a64_hex_digit/1, xa_be_a64_parse_hex_loop/4, xa_be_a64_u64_to_i64/1, xa_be_a64_parse_hex_i64/1, xa_be_a64_float_special_bits/1, xa_be_a64_norm_qval_push_vec/4, xa_be_a64_norm_qval_map_alist/3, xa_be_a64_norm_qval_loop/2, xa_be_a64_norm_qval_take/4, xa_be_a64_norm_qval/1, xa_be_a64_fn_lbl/2, xa_be_a64_clo_lbl/2, xa_be_a64_fn_arity/2, xa_be_a64_vec_to_list_loop/4, xa_be_a64_vec_to_list/1, xa_be_a64_cc_code/1, xa_be_a64_invert_cc/1, xa_be_a64_chk_reg31/2, xa_be_a64_chk_u/3, xa_be_a64_chk_s/4, xa_be_a64_u32/1, xa_be_a64_movw_word/4, xa_be_a64_dproc2_word/4, xa_be_a64_dproc2_sh_word/5, xa_be_a64_dproc3_word/5, xa_be_a64_imm12_word/4, xa_be_a64_bitm_word/6, xa_be_a64_ldst_unscaled_word/4, xa_be_a64_ldst_reg_word/5, xa_be_a64_ldst_scaled_word/5, xa_be_a64_pair_word/5, xa_be_a64_v_arr_bits/2, xa_be_a64_v_fp_arr_bits/1, xa_be_a64_v_arr_ebits/1, xa_be_a64_v_across_bits/1, xa_be_a64_v_shr_word/5, xa_be_a64_v_imm5/2, xa_be_a64_v_copy_word/5, xa_be_a64_lookup_lbl/3, xa_be_a64_adrp_words_addr/3, xa_be_a64_adrp_words/4, xa_be_a64_adrp_add_words_addr/4, xa_be_a64_adrp_add_words/5, xa_be_a64_adrp_ldr_words_addr/3, xa_be_a64_adrp_ldr_words/4, xa_be_a64_adrp_str_words_addr/4, xa_be_a64_adrp_str_words/5, xa_be_a64_branch_delta_word/3, xa_be_a64_branch_word/4, xa_be_a64_bcond_word/4, xa_be_a64_bcond_far_words/4, xa_be_a64_cbz_word/5, xa_be_a64_cbz_far_words/5, xa_be_a64_tbz_word/6, xa_be_a64_tbz_far_words/6, xa_be_a64_inst_word/3, xa_be_a64_u64_chunks/1, xa_be_a64_count_eq/3, xa_be_a64_emit_imm64_movk_loop/6, xa_be_a64_emit_imm64_onto/3, xa_be_a64_fx_ctz_shift/2, xa_be_a64_fx_ones_len/2, xa_be_a64_encode_bm_u32/1, xa_be_a64_encode_bm_neg32/1, xa_be_a64_bitmask_match_loop/2, xa_be_a64_count_ones_u64/2, xa_be_a64_encode_bitmask_sub_one/4, xa_be_a64_encode_bitmask_sub/2, xa_be_a64_encode_bitmask/1, xa_be_a64_bm0_op/1, xa_be_a64_emit_bitm_op_onto/7, xa_be_a64_emit_add_off_onto/5, xa_be_a64_ld_unscaled_op/1, xa_be_a64_st_unscaled_op/1, xa_be_a64_ld_scaled_op/1, xa_be_a64_st_scaled_op/1, xa_be_a64_wk_scale/1, xa_be_a64_off_direct_p/2, xa_be_a64_emit_load_off_onto/6, xa_be_a64_emit_store_off_onto/6, xa_be_a64_align_pad/2, xa_be_a64_data_form_p/1, xa_be_a64_bind_pending/4, xa_be_a64_form_size/2, xa_be_a64_layout_loop/5, xa_be_a64_widen_bcond_loop/6, xa_be_a64_has_oob_tbz_p/4, xa_be_a64_layout_code_fixpoint/3, xa_be_a64_encode_loop_ex/6, xa_be_a64_encode_loop/5, xa_be_a64_push_ehdr/3, xa_be_a64_push_phdr/7, xa_be_a64_data_seg_layout/2, xa_be_a64_emit_elf/3, xa_be_a64_obj_opt/3, xa_be_a64_obj_ext_set/2, xa_be_a64_obj_bss_map/2, xa_be_a64_obj_sym_kind/5, xa_be_a64_obj_ldst_info/2, xa_be_a64_obj_collect_defs/6, xa_be_a64_obj_collect_bss_defs/3, xa_be_a64_obj_resolve_globals/5, xa_be_a64_obj_encode_code/10, xa_be_a64_obj_encode_data/8, xa_be_a64_qs_routines_ir/0, xa_be_a64_qs_roots_set/3, xa_be_a64_qs_shift_bss_pairs/3, xa_be_a64_init_program_ir_as/5, xa_be_a64_init_program_qs_dispatch/3, xa_be_a64_init_program_qs/4, xa_be_a64_emit_obj_bundle/7]).
-export_type([xa_be_a64_str_list/0, xa_be_a64_i64_list/0, xa_be_a64_i64_pair/0, xa_be_a64_slot_map/0, xa_be_a64_reg_off_list/0, xa_be_a64_reg_pair_list/0, xa_be_a64_alist/2]).

%% List of AArch64 register names, labels, or symbol strings.
-type xa_be_a64_str_list() :: list(string()).

%% List of 64-bit integer register IDs, offsets, or immediates for AArch64 codegen.
-type xa_be_a64_i64_list() :: list(integer()).

%% Pair of 64-bit integers representing AArch64 offsets, bounds, or register pairs.
-type xa_be_a64_i64_pair() :: {integer(), integer()}.

%% Map from integer vreg or slot indices to 64-bit stack frame offsets.
-type xa_be_a64_slot_map() :: #{integer() => integer()}.

%% Association list pairing physical register names with saved stack offsets.
-type xa_be_a64_reg_off_list() :: list({string(), integer()}).

%% List of integer register-ID pairs used for AArch64 `stp`/`ldp` pair grouping.
-type xa_be_a64_reg_pair_list() :: list({integer(), integer()}).

%% Generic association list mapping keys of type `k` to values of type `v`.
-type xa_be_a64_alist(K, V) :: list({K, V}).

%% Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
%% ([-2^60, 2^60 - 1]) so immediate constants avoid heap bigint boxing.
xa_be_a64_fixnum_fits(N) ->
    ((N >= -1152921504606846976) andalso (N =< 1152921504606846975)).

%% Check whether a signed integer fits in signed 32-bit range ([-2^31, 2^31 - 1]).
xa_be_a64_i32_fits(N) ->
    ((N >= -2147483648) andalso (N =< 2147483647)).

%% Round a non-negative integer up to the next multiple of `align` (used for
%% 16B stack frames, 64KiB ELF segments, and static data object alignment).
% -spec xa_be_a64_align_up(integer(), integer()) -> integer().
xa_be_a64_align_up(N, Align) ->
    case ((Align =< 1) orelse (N =< 0)) of
        true ->
            case (N < 0) of
                true -> 0;
                false -> N
            end;
        false ->
            Rem = al_mod(N, Align),
            case (Rem =:= 0) of
                true -> N;
                false -> (N + (Align - Rem))
            end
    end.

%% Return the larger of two fixnums; used to compute peak frame staging slots.
% -spec xa_be_a64_max2(integer(), integer()) -> integer().
xa_be_a64_max2(A, B) ->
    case (A >= B) of
        true -> A;
        false -> B
    end.

%% Fast O(1) AIR opcode symbol extractor avoiding string allocation when already a symbol.
xa_be_a64_op_sym(Op) ->
    case is_atom(Op) of
        true -> Op;
        false -> case is_list(Op) of
            true -> al_sym(Op);
            false -> al_sym(al_str(Op))
        end
    end.

%% Fast AIR opcode string extractor using zero-alloc `symbol-to-string` when already a symbol.
xa_be_a64_op_str(Op) ->
    case is_list(Op) of
        true -> Op;
        false -> case is_atom(Op) of
            true -> al_str(Op);
            false -> al_str(Op)
        end
    end.

%% Structural list membership predicate used for forbidden-register filtering and selftests.
% -spec xa_be_a64_in_list_p(A, list(A)) -> boolean().
xa_be_a64_in_list_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_be_a64_in_list_p(X, al_cdr(Xs))
        end
    end.

%% Tail-recursive helper concatenating diagnostic entries with "; " separators.
xa_be_a64_join_errs_loop(Errs, Acc) ->
    case (Errs =:= nil orelse Errs =:= []) of
        true -> Acc;
        false -> case (is_list(Errs) andalso Errs =/= []) of
            true -> S = case is_list(al_car(Errs)) of
                true -> al_car(Errs);
                false -> format_sexp(al_car(Errs))
            end,
            xa_be_a64_join_errs_loop(
                al_cdr(Errs),
                case (Acc =:= "") of
                    true -> S;
                    false -> xa_cat3(Acc, "; ", S)
                end
            );
            false -> case is_list(Errs) of
                true -> Errs;
                false -> format_sexp(Errs)
            end
        end
    end.

%% Format a list of verifier or IR-checker error values into a single message string.
xa_be_a64_join_errs(Errs) ->
    xa_be_a64_join_errs_loop(Errs, "").

%% Decode an ASCII hex character ('0'-'9', 'a'-'f', 'A'-'F') to 0..15, or -1.
% -spec xa_be_a64_hex_digit(integer()) -> integer().
xa_be_a64_hex_digit(Cc) ->
    case ((Cc >= 48) andalso (Cc =< 57)) of
        true -> al_wrap((Cc - 48));
        false -> case ((Cc >= 97) andalso (Cc =< 102)) of
            true -> al_wrap((10 + al_wrap((Cc - 97))));
            false -> case ((Cc >= 65) andalso (Cc =< 70)) of
                true -> al_wrap((10 + al_wrap((Cc - 65))));
                false -> -1
            end
        end
    end.

%% Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
xa_be_a64_parse_hex_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            D = xa_be_a64_hex_digit(al_at(S, I)),
            case (D < 0) of
                true -> Acc;
                false -> xa_be_a64_parse_hex_loop(S, al_wrap((I + 1)), N, ((Acc * 16) + D))
            end
    end.

%% Reinterpret an unsigned 64-bit value above INT64_MAX as a signed two's-complement i64.
xa_be_a64_u64_to_i64(U) ->
    case (U > 9223372036854775807) of
        true -> (U - 18446744073709551616);
        false -> U
    end.

%% Parse a "0x..." float bit-pattern literal into a signed 64-bit integer.
xa_be_a64_parse_hex_i64(S) ->
    xa_be_a64_u64_to_i64(xa_be_a64_parse_hex_loop(S, 2, al_len(S), 0)).

%% Map symbolic IEEE-754 special literals (+inf, -inf, nan) to their signed 64-bit encodings.
xa_be_a64_float_special_bits(S) ->
    Low = string:lowercase(S),
    case ((Low =:= "inf") orelse (Low =:= "+inf")) of
        true -> 9218868437227405312;
        false -> case (Low =:= "-inf") of
            true -> -4503599627370496;
            false -> case (Low =:= "nan") of
                true -> 9221120237041090560;
                false -> nil
            end
        end
    end.

%% Push vector elements in reverse index order onto the quote-normalizer work stack.
xa_be_a64_norm_qval_push_vec(V, I, N, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xa_be_a64_norm_qval_push_vec(V, al_wrap((I - 1)), N, al_cons([eval, al_at(V, I)], Stk))
    end.

%% Convert a compile-time map literal into an association list for quote initialization.
% -spec xa_be_a64_norm_qval_map_alist(list(Tk), #{Tk => Tv}, xa_be_a64_alist(Tk, Tv)) -> xa_be_a64_alist(Tk, Tv).
xa_be_a64_norm_qval_map_alist(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xa_be_a64_norm_qval_map_alist(al_cdr(Ks), M, al_cons(al_cons(K, maps:get(K, M, nil)), Acc))
    end.

%% Iterative stack machine rewriting nested vectors and maps in quoted AIR data
%% into tagged __xa_vec_lit / __xa_map_lit lists for module quote interning.
xa_be_a64_norm_qval_loop(Stk, Valstk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            case (is_list(Valstk) andalso Valstk =/= []) of
                true -> al_car(Valstk);
                false -> nil
            end;
        false ->
            Cmd = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Cmd),
            case (Tag =:= eval) of
                true -> X = al_nth(1, Cmd),
                case is_map(X) of
                    true -> Alist = xa_be_a64_norm_qval_map_alist(maps:keys(X), X, nil),
                    xa_be_a64_norm_qval_loop([[eval, Alist] | al_cons([mkmap], Rem)], Valstk);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> N = al_len(X),
                        xa_be_a64_norm_qval_loop(
                            xa_be_a64_norm_qval_push_vec(X, al_wrap((N - 1)), N, al_cons([mkvec, N], Rem)),
                            Valstk
                        );
                        false -> case (is_list(X) andalso X =/= []) of
                            true -> xa_be_a64_norm_qval_loop([[eval, al_car(X)] | [[eval, al_cdr(X)] | al_cons([mkcons], Rem)]], Valstk);
                            false -> xa_be_a64_norm_qval_loop(Rem, al_cons(X, Valstk))
                        end
                    end
                end;
                false -> case (Tag =:= mkcons) of
                    true -> D = al_car(Valstk),
                    A = al_car(al_cdr(Valstk)),
                    xa_be_a64_norm_qval_loop(Rem, al_cons(al_cons(A, D), al_cdr(al_cdr(Valstk))));
                    false -> case (Tag =:= mkmap) of
                        true -> xa_be_a64_norm_qval_loop(Rem, al_cons(al_cons('__xa_map_lit', al_car(Valstk)), al_cdr(Valstk)));
                        false -> case (Tag =:= mkvec) of
                            true -> xa_be_a64_norm_qval_take(al_nth(1, Cmd), Rem, Valstk, nil);
                            false -> xa_be_a64_norm_qval_loop(Rem, Valstk)
                        end
                    end
                end
            end
    end.

%% Pop k normalized elements from the value stack and wrap them in a __xa_vec_lit list.
xa_be_a64_norm_qval_take(K, Rem, Valstk, Acc) ->
    case (K =< 0) of
        true -> xa_be_a64_norm_qval_loop(Rem, al_cons(al_cons('__xa_vec_lit', Acc), Valstk));
        false -> xa_be_a64_norm_qval_take(al_wrap((K - 1)), Rem, al_cdr(Valstk), al_cons(al_car(Valstk), Acc))
    end.

%% Normalize a quoted constant datum so xa-cmod-add-quote and init-qval can serialize it.
xa_be_a64_norm_qval(X) ->
    xa_be_a64_norm_qval_loop([[eval, X]], nil).

%% Resolve an AIR function name to its AArch64 code label, defaulting to "xfn_<name>".
xa_be_a64_fn_lbl(Fname, FnLblMap) ->
    H = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
        true -> nil;
        false -> maps:get(Fname, FnLblMap, nil)
    end,
    case (H =:= nil orelse H =:= []) of
        true -> ("xfn_" ++ Fname);
        false -> al_nth(0, H)
    end.

%% Resolve a function or __xa_b_ builtin name to its static closure label, keeping
%% builtin closures protected from user function-map overrides.
xa_be_a64_clo_lbl(Fname, FnLblMap) ->
    case ((al_len(Fname) >= 7) andalso (al_sub(Fname, 0, 7) =:= "__xa_b_")) of
        true ->
            Bi = xa_builtin_info(al_sub(Fname, 7, al_len(Fname))),
            case (not (Bi =:= nil orelse Bi =:= [])) of
                true -> al_nth(2, Bi);
                false -> nil
            end;
        false ->
            H = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
                true -> nil;
                false -> maps:get(Fname, FnLblMap, nil)
            end,
            case (not (H =:= nil orelse H =:= [])) of
                true -> al_nth(1, H);
                false ->
                    Bi_1 = xa_builtin_info(Fname),
                    case (not (Bi_1 =:= nil orelse Bi_1 =:= [])) of
                        true -> al_nth(2, Bi_1);
                        false -> ("xclo_" ++ Fname)
                    end
            end
    end.

%% Look up a compiled function's declared fixed arity in the label map, or -1.
xa_be_a64_fn_arity(Fname, FnLblMap) ->
    H = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
        true -> nil;
        false -> maps:get(Fname, FnLblMap, nil)
    end,
    case (H =:= nil orelse H =:= []) of
        true -> -1;
        false -> al_nth(2, H)
    end.

%% Tail-recursively copy elements of a vector into a list.
% -spec xa_be_a64_vec_to_list_loop(list(A), integer(), integer(), list(A)) -> list(A).
xa_be_a64_vec_to_list_loop(V, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_be_a64_vec_to_list_loop(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Convert a vector datum into a list (passing lists through unchanged) for data emission.
xa_be_a64_vec_to_list(V) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> xa_be_a64_vec_to_list_loop(V, 0, al_len(V), nil);
        false -> V
    end.

%% Map AArch64 (and x86-alias) condition code strings or 4-bit integers to ARMv8 cond nibble 0..15.
xa_be_a64_cc_code(Cc) ->
    case ((Cc =:= "eq") orelse (Cc =:= "e")) of
        true -> 0;
        false -> case (Cc =:= "ne") of
            true -> 1;
            false -> case ((Cc =:= "cs") orelse (Cc =:= "hs") orelse (Cc =:= "ae")) of
                true -> 2;
                false -> case ((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b")) of
                    true -> 3;
                    false -> case ((Cc =:= "mi") orelse (Cc =:= "s")) of
                        true -> 4;
                        false -> case ((Cc =:= "pl") orelse (Cc =:= "ns")) of
                            true -> 5;
                            false -> case ((Cc =:= "vs") orelse (Cc =:= "o")) of
                                true -> 6;
                                false -> case ((Cc =:= "vc") orelse (Cc =:= "no")) of
                                    true -> 7;
                                    false -> case ((Cc =:= "hi") orelse (Cc =:= "a")) of
                                        true -> 8;
                                        false -> case ((Cc =:= "ls") orelse (Cc =:= "be")) of
                                            true -> 9;
                                            false -> case (Cc =:= "ge") of
                                                true -> 10;
                                                false -> case ((Cc =:= "lt") orelse (Cc =:= "l")) of
                                                    true -> 11;
                                                    false -> case ((Cc =:= "gt") orelse (Cc =:= "g")) of
                                                        true -> 12;
                                                        false -> case (Cc =:= "le") of
                                                            true -> 13;
                                                            false -> case (Cc =:= "al") of
                                                                true -> 14;
                                                                false -> case (Cc =:= "nv") of
                                                                    true -> 15;
                                                                    false -> case is_number(Cc) of
                                                                        true -> (Cc band 15);
                                                                        false -> error(("Unknown AArch64 cond: " ++ al_str(Cc)))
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

%% Return the inverted ARMv8 condition mnemonic (used for fallthrough branches and far-branch widening).
xa_be_a64_invert_cc(Cc) ->
    case xa_be_a64_cc_code(Cc) of
        0 -> "ne";
        1 -> "eq";
        2 -> "cc";
        3 -> "cs";
        4 -> "pl";
        5 -> "mi";
        6 -> "vc";
        7 -> "vs";
        8 -> "ls";
        9 -> "hi";
        10 -> "lt";
        11 -> "ge";
        12 -> "le";
        13 -> "gt";
        14 -> "nv";
        15 -> "al";
        _ -> "ne"
    end.

%% Raise a formatted AArch64 encoder bounds error out-of-line so hot `chk-*` validators stay small enough to inline.
% local
xa_be_a64_chk_err(Pfx, What, V) ->
    error((Pfx ++ (What ++ (": " ++ al_str(V))))).

%% Validate that a hardware register index is an integer in 0..31 before bit-packing.
xa_be_a64_chk_reg31(R, What) ->
    case (is_number(R) andalso (not is_float(R)) andalso (R >= 0) andalso (R =< 31)) of
        true -> R;
        false -> xa_be_a64_chk_err("Invalid AArch64 register for ", What, R)
    end.

%% Bounds-check an unsigned immediate field against [0, max] during instruction encoding.
xa_be_a64_chk_u(V, Max, What) ->
    case (is_number(V) andalso (V >= 0) andalso (V =< Max)) of
        true -> V;
        false -> xa_be_a64_chk_err("Invalid AArch64 ", What, V)
    end.

%% Bounds-check a signed immediate field against [lo, hi] during instruction encoding.
xa_be_a64_chk_s(V, Lo, Hi, What) ->
    case (is_number(V) andalso (V >= Lo) andalso (V =< Hi)) of
        true -> V;
        false -> xa_be_a64_chk_err("Invalid AArch64 ", What, V)
    end.

%% Mask an encoded AArch64 instruction word to 32 unsigned bits.
xa_be_a64_u32(W) ->
    (W band 4294967295).

%% Encode a 64-bit move-wide instruction (MOVZ/MOVK/MOVN) with imm16 and 16-bit lane shift hw (0..3).
xa_be_a64_movw_word(Base, Rd, Imm16, Hw) ->
    xa_be_a64_u32((Base bor (al_wrap((xa_be_a64_chk_u(Hw, 3, "movw hw") bsl 21)) bor (al_wrap((xa_be_a64_chk_u(Imm16, 65535, "movw imm16") bsl 5)) bor xa_be_a64_chk_reg31(Rd, "movw rd"))))).

%% Encode a standard 3-register ARMv8 data-processing/FP instruction word (rd, rn, rm).
xa_be_a64_dproc2_word(Base, Rd, Rn, Rm) ->
    xa_be_a64_u32((Base bor (al_wrap((xa_be_a64_chk_reg31(Rm, "rm") bsl 16)) bor (al_wrap((xa_be_a64_chk_reg31(Rn, "rn") bsl 5)) bor xa_be_a64_chk_reg31(Rd, "rd"))))).

%% Encode a shifted 3-register ARMv8 ALU/logical instruction word (rd, rn, rm, shift 0..63).
xa_be_a64_dproc2_sh_word(Base, Rd, Rn, Rm, Sh) ->
    xa_be_a64_u32((xa_be_a64_dproc2_word(Base, Rd, Rn, Rm) bor al_wrap((xa_be_a64_chk_u(Sh, 63, "shift") bsl 10)))).

%% Encode a 4-register ARMv8 multiply-accumulate instruction word (MADD/MSUB/FMADD: rd, rn, rm, ra).
xa_be_a64_dproc3_word(Base, Rd, Rn, Rm, Ra) ->
    xa_be_a64_u32((Base bor (al_wrap((xa_be_a64_chk_reg31(Rm, "rm") bsl 16)) bor (al_wrap((xa_be_a64_chk_reg31(Ra, "ra") bsl 10)) bor (al_wrap((xa_be_a64_chk_reg31(Rn, "rn") bsl 5)) bor xa_be_a64_chk_reg31(Rd, "rd")))))).

%% Encode an ARMv8 12-bit unsigned immediate ALU/load-store word (rd, rn, imm12).
xa_be_a64_imm12_word(Base, Rd, Rn, Imm12) ->
    xa_be_a64_u32((Base bor (al_wrap((xa_be_a64_chk_u(Imm12, 4095, "imm12") bsl 10)) bor (al_wrap((xa_be_a64_chk_reg31(Rn, "rn") bsl 5)) bor xa_be_a64_chk_reg31(Rd, "rd"))))).

%% Encode an ARMv8 logical-immediate or bitfield instruction word (N, immr, imms, rn, rd).
xa_be_a64_bitm_word(Base, Rd, Rn, N, Immr, Imms) ->
    xa_be_a64_u32((Base bor (al_wrap(((N band 1) bsl 22)) bor (al_wrap((xa_be_a64_chk_u(Immr, 63, "immr") bsl 16)) bor (al_wrap((xa_be_a64_chk_u(Imms, 63, "imms") bsl 10)) bor (al_wrap((xa_be_a64_chk_reg31(Rn, "rn") bsl 5)) bor xa_be_a64_chk_reg31(Rd, "rd"))))))).

%% Encode an ARMv8 unscaled load/store (LDUR*/STUR*) with 9-bit signed byte offset [-256, 255].
xa_be_a64_ldst_unscaled_word(Base, Rt, Rn, Simm9) ->
    S = xa_be_a64_chk_s(Simm9, -256, 255, "simm9"),
    xa_be_a64_u32((Base bor (al_wrap(((S band 511) bsl 12)) bor (al_wrap((xa_be_a64_chk_reg31(Rn, "rn") bsl 5)) bor xa_be_a64_chk_reg31(Rt, "rt"))))).

%% Encode an ARMv8 register-offset load/store `[Xn, Xm, LSL #scale]` with S-bit scaling toggle (0 or 1, else raises).
xa_be_a64_ldst_reg_word(Base, Rt, Rn, Rm, Sbit) ->
    xa_be_a64_u32((Base bor (al_wrap((xa_be_a64_chk_reg31(Rm, "rm") bsl 16)) bor (al_wrap((xa_be_a64_chk_u(Sbit, 1, "ldst-reg S bit") bsl 12)) bor (al_wrap((xa_be_a64_chk_reg31(Rn, "rn") bsl 5)) bor xa_be_a64_chk_reg31(Rt, "rt")))))).

%% Encode an ARMv8 unsigned scaled-offset load/store (LDR*/STR*), verifying alignment and imm12 range via bit-shifts.
xa_be_a64_ldst_scaled_word(Base, Rt, Rn, Off, Scale) ->
    Lg = case Scale of
        1 -> 0;
        2 -> 1;
        4 -> 2;
        8 -> 3;
        16 -> 4;
        _ -> -1
    end,
    U = xa_be_a64_chk_u(
        Off,
        case (Lg >= 0) of
            true -> al_wrap((4095 bsl (Lg band 63)));
            false -> (4095 * Scale)
        end,
        "scaled offset"
    ),
    case (Lg >= 0) of
        true -> case (not ((U band al_wrap((Scale - 1))) =:= 0)) of
            true -> error(("Unaligned scaled offset: " ++ al_str(Off)));
            false -> xa_be_a64_imm12_word(Base, Rt, Rn, (U bsr (Lg band 63)))
        end;
        false -> case (not (al_mod(U, Scale) =:= 0)) of
            true -> error(("Unaligned scaled offset: " ++ al_str(Off)));
            false -> xa_be_a64_imm12_word(Base, Rt, Rn, al_div(U, Scale))
        end
    end.

%% Encode an ARMv8 64-bit register-pair load/store (STP/LDP pre, post, or signed offset) with simm7.
xa_be_a64_pair_word(Base, Rt1, Rt2, Rn, Simm7) ->
    S = xa_be_a64_chk_s(Simm7, -64, 63, "pair simm7"),
    xa_be_a64_u32((Base bor (al_wrap(((S band 127) bsl 15)) bor (al_wrap((xa_be_a64_chk_reg31(Rt2, "rt2") bsl 10)) bor (al_wrap((xa_be_a64_chk_reg31(Rn, "rn") bsl 5)) bor xa_be_a64_chk_reg31(Rt1, "rt1")))))).

%% NEON (AdvSIMD) integer arrangement bits Q<<30 | size<<22 for `b8 b16 h4 h8 s2 s4 d2`; `d2-ok` is nil for the
%% ops that reserve 64-bit lanes (MUL, MLA). Raises on any other arrangement.
xa_be_a64_v_arr_bits(Arr, D2Ok) ->
    case Arr of
        b8 -> 0;
        b16 -> 1073741824;
        h4 -> 4194304;
        h8 -> 1077936128;
        s2 -> 8388608;
        s4 -> 1082130432;
        d2 -> case al_truthy(D2Ok) of
            true -> 1086324736;
            false -> error("Invalid AArch64 NEON arrangement d2 for this op")
        end;
        _ -> error(("Invalid AArch64 NEON arrangement: " ++ al_str(Arr)))
    end.

%% NEON floating-point arrangement bits Q<<30 | sz<<22 for `s2 s4 d2` (bit 23 belongs to the FP opcode).
xa_be_a64_v_fp_arr_bits(Arr) ->
    case Arr of
        s2 -> 0;
        s4 -> 1073741824;
        d2 -> 1077936128;
        _ -> error(("Invalid AArch64 NEON FP arrangement: " ++ al_str(Arr)))
    end.

%% Element width in bits of a NEON arrangement symbol.
xa_be_a64_v_arr_ebits(Arr) ->
    case Arr of
        AlCase_1 when AlCase_1 =:= b8; AlCase_1 =:= b16 -> 8;
        AlCase_2 when AlCase_2 =:= h4; AlCase_2 =:= h8 -> 16;
        AlCase_3 when AlCase_3 =:= s2; AlCase_3 =:= s4 -> 32;
        d2 -> 64;
        _ -> error(("Invalid AArch64 NEON arrangement: " ++ al_str(Arr)))
    end.

%% NEON across-lanes (ADDV/SMINV/SMAXV) arrangement bits: as xa-be-a64-v-arr-bits minus the reserved s2 and d2.
xa_be_a64_v_across_bits(Arr) ->
    case (Arr =:= s2) of
        true -> error("Invalid AArch64 NEON across-lanes arrangement s2");
        false -> xa_be_a64_v_arr_bits(Arr, nil)
    end.

%% Encode a NEON shift-by-immediate (USHR/USRA): immh:immb = 2*esize - shift for a shift of 1..esize bits; only
%% the Q bit of the arrangement is used (immh carries the element size).
xa_be_a64_v_shr_word(Base, Arr, Rd, Rn, Sh) ->
    Eb = xa_be_a64_v_arr_ebits(Arr),
    S = xa_be_a64_chk_s(Sh, 1, Eb, "NEON shift"),
    Qbit = (xa_be_a64_v_arr_bits(Arr, true) band 1073741824),
    xa_be_a64_dproc2_word(
        ((Base bor Qbit) bor al_wrap((al_wrap((al_wrap((2 * Eb)) - S)) bsl 16))),
        Rd,
        Rn,
        0
    ).

%% imm5 field of a NEON element copy (DUP/UMOV/SMOV): index << (log2(bytes) + 1) | 1 << log2(bytes), the index
%% ranging over one 128-bit register.
xa_be_a64_v_imm5(Ebits, Idx) ->
    Lg = case Ebits of
        8 -> 0;
        16 -> 1;
        32 -> 2;
        64 -> 3;
        _ -> error("Invalid AArch64 NEON element width")
    end,
    (al_wrap((xa_be_a64_chk_u(Idx, al_wrap(((16 bsr (Lg band 63)) - 1)), "NEON lane index") bsl (al_wrap((Lg + 1)) band 63))) bor al_wrap((1 bsl (Lg band 63)))).

%% Encode a NEON element copy word: base | imm5<<16 | Rn<<5 | Rd (imm5 occupies the 3-register Rm field).
xa_be_a64_v_copy_word(Base, Ebits, Rd, Rn, Idx) ->
    xa_be_a64_dproc2_word(Base, Rd, Rn, xa_be_a64_v_imm5(Ebits, Idx)).

%% Look up a label's resolved virtual address in the assembler symbol table, enforcing code-label checks.
xa_be_a64_lookup_lbl(Name, Lbls, CodeP) ->
    Info = case (Lbls =:= nil orelse Lbls =:= []) of
        true -> nil;
        false -> maps:get(Name, Lbls, nil)
    end,
    case (Info =:= nil orelse Info =:= []) of
        true -> error(("Unknown AArch64 label: " ++ al_str(Name)));
        false -> case (is_list(Info) andalso Info =/= []) of
            true -> case (al_truthy(CodeP) andalso al_null(al_cdr(Info))) of
                true -> error(("AArch64 code label required: " ++ al_str(Name)));
                false -> al_car(Info)
            end;
            false -> Info
        end
    end.

%% Encode a 2-instruction `ADRP rd, page; ADD rd, rd, #pageoff` PC-relative address sequence (±4 GiB).
xa_be_a64_adrp_words_addr(Rd, TgtVaddr, PcVaddr) ->
    PcPage = (PcVaddr bsr 12),
    TgtPage = (TgtVaddr bsr 12),
    Imm21 = (TgtPage - PcPage),
    _Chk = xa_be_a64_chk_s(Imm21, -1048576, 1048575, "adrp imm21"),
    Immlo = (Imm21 band 3),
    Immhi = ((Imm21 bsr 2) band 524287),
    W0 = xa_be_a64_u32((2415919104 bor (al_wrap((Immlo bsl 29)) bor (al_wrap((Immhi bsl 5)) bor xa_be_a64_chk_reg31(Rd, "adrp rd"))))),
    _Th1 = (TgtVaddr band 4095),
    _Th2 = xa_be_a64_imm12_word(2432696320, Rd, Rd, _Th1),
    al_cons(W0, _Th2).

%% Resolve a label address and encode its 2-word ADRP+ADD sequence relative to pc-vaddr.
xa_be_a64_adrp_words(Rd, Lbl, PcVaddr, Lbls) ->
    xa_be_a64_adrp_words_addr(Rd, xa_be_a64_lookup_lbl(Lbl, Lbls, nil), PcVaddr).

%% Encode a 2-word `ADRP rd, page; ADD rd, rd, #(pageoff + addend)` for an 8B-aligned label and tag addend in 0..7.
xa_be_a64_adrp_add_words_addr(Rd, TgtVaddr, Addend, PcVaddr) ->
    _A = xa_be_a64_chk_u(Addend, 7, "adrp addend"),
    _Al = case ((TgtVaddr band 7) =:= 0) of
        true -> true;
        false -> error("Unaligned AArch64 adr-lbl-add target")
    end,
    _R = case (is_number(Rd) andalso (not is_float(Rd)) andalso (Rd >= 0) andalso (Rd =< 30)) of
        true -> Rd;
        false -> error(("Invalid AArch64 adr-lbl-add rd: " ++ al_str(Rd)))
    end,
    PcPage = (PcVaddr bsr 12),
    TgtPage = (TgtVaddr bsr 12),
    Imm21 = (TgtPage - PcPage),
    _Chk = xa_be_a64_chk_s(Imm21, -1048576, 1048575, "adrp imm21"),
    Immlo = (Imm21 band 3),
    Immhi = ((Imm21 bsr 2) band 524287),
    W0 = xa_be_a64_u32((2415919104 bor (al_wrap((Immlo bsl 29)) bor (al_wrap((Immhi bsl 5)) bor Rd)))),
    W1 = xa_be_a64_imm12_word(2432696320, Rd, Rd, al_wrap(((TgtVaddr band 4095) + Addend))),
    al_cons(W0, W1).

%% Resolve a label and encode its 2-word `ADRP + ADD #(pageoff + addend)` tagged-address sequence.
xa_be_a64_adrp_add_words(Rd, Lbl, Addend, PcVaddr, Lbls) ->
    xa_be_a64_adrp_add_words_addr(Rd, xa_be_a64_lookup_lbl(Lbl, Lbls, nil), Addend, PcVaddr).

%% Encode a 2-word `ADRP rt, page; LDR rt, [rt, #pageoff]` for an 8B-aligned global label.
xa_be_a64_adrp_ldr_words_addr(Rt, TgtVaddr, PcVaddr) ->
    _Al = case ((TgtVaddr band 7) =:= 0) of
        true -> true;
        false -> error("Unaligned AArch64 adr-ldr-x target")
    end,
    _R = case (is_number(Rt) andalso (not is_float(Rt)) andalso (Rt >= 0) andalso (Rt =< 30)) of
        true -> Rt;
        false -> error(("Invalid AArch64 adr-ldr-x rt: " ++ al_str(Rt)))
    end,
    PcPage = (PcVaddr bsr 12),
    TgtPage = (TgtVaddr bsr 12),
    Imm21 = (TgtPage - PcPage),
    _Chk = xa_be_a64_chk_s(Imm21, -1048576, 1048575, "adrp imm21"),
    Immlo = (Imm21 band 3),
    Immhi = ((Imm21 bsr 2) band 524287),
    W0 = xa_be_a64_u32((2415919104 bor (al_wrap((Immlo bsl 29)) bor (al_wrap((Immhi bsl 5)) bor Rt)))),
    W1 = xa_be_a64_ldst_scaled_word(4181721088, Rt, Rt, (TgtVaddr band 4095), 8),
    al_cons(W0, W1).

%% Resolve an 8B-aligned label and encode its 2-word `ADRP + LDR` global load sequence.
xa_be_a64_adrp_ldr_words(Rt, Lbl, PcVaddr, Lbls) ->
    xa_be_a64_adrp_ldr_words_addr(Rt, xa_be_a64_lookup_lbl(Lbl, Lbls, nil), PcVaddr).

%% Encode a 2-word `ADRP rd, page; STR rt, [rd, #pageoff]` for an 8B-aligned global label (`rt != rd`).
xa_be_a64_adrp_str_words_addr(Rt, Rd, TgtVaddr, PcVaddr) ->
    _Al = case ((TgtVaddr band 7) =:= 0) of
        true -> true;
        false -> error("Unaligned AArch64 adr-str-x target")
    end,
    _R = case (is_number(Rd) andalso
        (not is_float(Rd)) andalso
        (Rd >= 0) andalso
        (Rd =< 30) andalso
        (not (Rt =:= Rd))) of
        true -> Rd;
        false -> error(("Invalid AArch64 adr-str-x rd: " ++ al_str(Rd)))
    end,
    PcPage = (PcVaddr bsr 12),
    TgtPage = (TgtVaddr bsr 12),
    Imm21 = (TgtPage - PcPage),
    _Chk = xa_be_a64_chk_s(Imm21, -1048576, 1048575, "adrp imm21"),
    Immlo = (Imm21 band 3),
    Immhi = ((Imm21 bsr 2) band 524287),
    W0 = xa_be_a64_u32((2415919104 bor (al_wrap((Immlo bsl 29)) bor (al_wrap((Immhi bsl 5)) bor Rd)))),
    W1 = xa_be_a64_ldst_scaled_word(4177526784, Rt, Rd, (TgtVaddr band 4095), 8),
    al_cons(W0, W1).

%% Resolve an 8B-aligned label and encode its 2-word `ADRP + STR` global store sequence.
xa_be_a64_adrp_str_words(Rt, Rd, Lbl, PcVaddr, Lbls) ->
    xa_be_a64_adrp_str_words_addr(Rt, Rd, xa_be_a64_lookup_lbl(Lbl, Lbls, nil), PcVaddr).

%% Encode an unconditional PC-relative branch (`B`/`BL`) from a 4-byte-aligned ±128 MiB byte delta.
xa_be_a64_branch_delta_word(Base, Delta, Lbl) ->
    case ((Delta >= -134217728) andalso (Delta < 134217728) andalso ((Delta band 3) =:= 0)) of
        true -> xa_be_a64_u32((Base bor ((Delta bsr 2) band 67108863)));
        false -> error(("AArch64 branch target out of ±128MiB range: " ++ al_str(Lbl)))
    end.

%% Resolve a code label and encode a PC-relative `B` or `BL` instruction word.
xa_be_a64_branch_word(Base, Lbl, PcVaddr, Lbls) ->
    Tgt = xa_be_a64_lookup_lbl(Lbl, Lbls, true),
    xa_be_a64_branch_delta_word(Base, (Tgt - PcVaddr), Lbl).

%% Encode `B.<cond> label` within ARMv8's ±1 MiB signed imm19 branch range.
xa_be_a64_bcond_word(Cc, Lbl, PcVaddr, Lbls) ->
    Tgt = xa_be_a64_lookup_lbl(Lbl, Lbls, true),
    Delta = (Tgt - PcVaddr),
    Code = xa_be_a64_cc_code(Cc),
    case ((Delta >= -1048576) andalso (Delta < 1048576) andalso ((Delta band 3) =:= 0)) of
        true -> xa_be_a64_u32((1409286144 bor (al_wrap((((Delta bsr 2) band 524287) bsl 5)) bor Code)));
        false -> error(("AArch64 b.cond target out of ±1MiB range: " ++ al_str(Lbl)))
    end.

%% Encode a widened 8-byte conditional branch (`B.!cond +8; B label`, or `B label; NOP` for AL/NV)
%% to reach targets beyond ±1 MiB up to ±128 MiB.
xa_be_a64_bcond_far_words(Cc, Lbl, PcVaddr, Lbls) ->
    C = xa_be_a64_cc_code(Cc),
    case (C >= 14) of
        true -> al_cons(xa_be_a64_branch_word(335544320, Lbl, PcVaddr, Lbls), 3573751839);
        false -> Inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(Cc)),
        W0 = xa_be_a64_u32((1409286144 bor (al_wrap((2 bsl 5)) bor Inv))),
        W1 = xa_be_a64_branch_word(335544320, Lbl, (PcVaddr + 4), Lbls),
        al_cons(W0, W1)
    end.

%% Encode `CBZ`/`CBNZ Xt, label` within ARMv8's ±1 MiB signed imm19 range.
xa_be_a64_cbz_word(IsNz, Rt, Lbl, PcVaddr, Lbls) ->
    Tgt = xa_be_a64_lookup_lbl(Lbl, Lbls, true),
    Delta = (Tgt - PcVaddr),
    Base = case al_truthy(IsNz) of
        true -> 3036676096;
        false -> 3019898880
    end,
    R = xa_be_a64_chk_reg31(Rt, "cbz rt"),
    case ((Delta >= -1048576) andalso (Delta < 1048576) andalso ((Delta band 3) =:= 0)) of
        true -> xa_be_a64_u32((Base bor (al_wrap((((Delta bsr 2) band 524287) bsl 5)) bor R)));
        false -> error(("AArch64 cbz/cbnz target out of ±1MiB range: " ++ al_str(Lbl)))
    end.

%% Encode a widened 8-byte `CB(N)Z Xt, +8; B label` branch for targets beyond ±1 MiB.
xa_be_a64_cbz_far_words(IsNz, Rt, Lbl, PcVaddr, Lbls) ->
    InvBase = case al_truthy(IsNz) of
        true -> 3019898880;
        false -> 3036676096
    end,
    R = xa_be_a64_chk_reg31(Rt, "cbz rt"),
    W0 = xa_be_a64_u32((InvBase bor (al_wrap((2 bsl 5)) bor R))),
    W1 = xa_be_a64_branch_word(335544320, Lbl, (PcVaddr + 4), Lbls),
    al_cons(W0, W1).

%% Encode `TBZ`/`TBNZ Xt, #bit, label` within ARMv8's ±32 KiB signed imm14 range.
xa_be_a64_tbz_word(IsNz, Rt, Bit, Lbl, PcVaddr, Lbls) ->
    Tgt = xa_be_a64_lookup_lbl(Lbl, Lbls, true),
    Delta = (Tgt - PcVaddr),
    Base = case al_truthy(IsNz) of
        true -> 922746880;
        false -> 905969664
    end,
    B = xa_be_a64_chk_u(Bit, 63, "tbz bit"),
    B5 = (B bsr 5),
    B40 = (B band 31),
    R = xa_be_a64_chk_reg31(Rt, "tbz rt"),
    case ((Delta >= -32768) andalso (Delta < 32768) andalso ((Delta band 3) =:= 0)) of
        true -> xa_be_a64_u32((Base bor (al_wrap((B5 bsl 31)) bor (al_wrap((B40 bsl 19)) bor (al_wrap((((Delta bsr 2) band 16383) bsl 5)) bor R)))));
        false -> error(("AArch64 tbz/tbnz target out of ±32KiB range: " ++ al_str(Lbl)))
    end.

%% Encode a widened 8-byte `TB(N)Z Xt, #bit, +8; B label` branch for targets beyond ±32 KiB.
xa_be_a64_tbz_far_words(IsNz, Rt, Bit, Lbl, PcVaddr, Lbls) ->
    InvBase = case al_truthy(IsNz) of
        true -> 905969664;
        false -> 922746880
    end,
    B = xa_be_a64_chk_u(Bit, 63, "tbz bit"),
    B5 = (B bsr 5),
    B40 = (B band 31),
    R = xa_be_a64_chk_reg31(Rt, "tbz rt"),
    W0 = xa_be_a64_u32((InvBase bor (al_wrap((B5 bsl 31)) bor (al_wrap((B40 bsl 19)) bor (al_wrap((2 bsl 5)) bor R))))),
    W1 = xa_be_a64_branch_word(335544320, Lbl, (PcVaddr + 4), Lbls),
    al_cons(W0, W1).

%% Assemble one symbolic AArch64 IR instruction into its 32-bit little-endian ARMv8-A machine word.
xa_be_a64_inst_word(Ins, PcVaddr, Lbls) ->
    Op = al_car(Ins),
    Args = al_cdr(Ins),
    A1 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    R1 = case (is_list(Args) andalso Args =/= []) of
        true -> al_cdr(Args);
        false -> nil
    end,
    A2 = case (is_list(R1) andalso R1 =/= []) of
        true -> al_car(R1);
        false -> nil
    end,
    R2 = case (is_list(R1) andalso R1 =/= []) of
        true -> al_cdr(R1);
        false -> nil
    end,
    A3 = case (is_list(R2) andalso R2 =/= []) of
        true -> al_car(R2);
        false -> nil
    end,
    R3 = case (is_list(R2) andalso R2 =/= []) of
        true -> al_cdr(R2);
        false -> nil
    end,
    A4 = case (is_list(R3) andalso R3 =/= []) of
        true -> al_car(R3);
        false -> nil
    end,
    case Op of
        movz -> xa_be_a64_movw_word(3531603968, A1, A2, A3);
        movk -> xa_be_a64_movw_word(4068474880, A1, A2, A3);
        movn -> xa_be_a64_movw_word(2457862144, A1, A2, A3);
        'mov-rr' -> case ((A1 =:= 31) orelse (A2 =:= 31)) of
            true -> xa_be_a64_imm12_word(2432696320, A1, A2, 0);
            false -> xa_be_a64_dproc2_word(2852126720, A1, 31, A2)
        end;
        'add-r' -> xa_be_a64_dproc2_word(2332033024, A1, A2, A3);
        'adds-r' -> xa_be_a64_dproc2_word(2868903936, A1, A2, A3);
        'sub-r' -> xa_be_a64_dproc2_word(3405774848, A1, A2, A3);
        'subs-r' -> xa_be_a64_dproc2_word(3942645760, A1, A2, A3);
        'add-r-lsl' -> xa_be_a64_dproc2_sh_word(2332033024, A1, A2, A3, A4);
        'add-r-lsr' -> xa_be_a64_dproc2_sh_word(2336227328, A1, A2, A3, A4);
        'add-r-asr' -> xa_be_a64_dproc2_sh_word(2340421632, A1, A2, A3, A4);
        'sub-r-lsl' -> xa_be_a64_dproc2_sh_word(3405774848, A1, A2, A3, A4);
        'sub-r-lsr' -> xa_be_a64_dproc2_sh_word(3409969152, A1, A2, A3, A4);
        'sub-r-asr' -> xa_be_a64_dproc2_sh_word(3414163456, A1, A2, A3, A4);
        'and-r-lsl' -> xa_be_a64_dproc2_sh_word(2315255808, A1, A2, A3, A4);
        'and-r-lsr' -> xa_be_a64_dproc2_sh_word(2319450112, A1, A2, A3, A4);
        'and-r-asr' -> xa_be_a64_dproc2_sh_word(2323644416, A1, A2, A3, A4);
        'orr-r-lsl' -> xa_be_a64_dproc2_sh_word(2852126720, A1, A2, A3, A4);
        'orr-r-lsr' -> xa_be_a64_dproc2_sh_word(2856321024, A1, A2, A3, A4);
        'orr-r-asr' -> xa_be_a64_dproc2_sh_word(2860515328, A1, A2, A3, A4);
        'eor-r-lsl' -> xa_be_a64_dproc2_sh_word(3388997632, A1, A2, A3, A4);
        'eor-r-lsr' -> xa_be_a64_dproc2_sh_word(3393191936, A1, A2, A3, A4);
        'eor-r-asr' -> xa_be_a64_dproc2_sh_word(3397386240, A1, A2, A3, A4);
        'add-ext' -> xa_be_a64_dproc2_word(2334154752, A1, A2, A3);
        'sub-ext' -> xa_be_a64_dproc2_word(3407896576, A1, A2, A3);
        'cmp-sp' -> xa_be_a64_dproc2_word(3944767488, 31, A1, A2);
        'add-i' -> xa_be_a64_imm12_word(2432696320, A1, A2, A3);
        'add-i12' -> xa_be_a64_imm12_word(2436890624, A1, A2, A3);
        'sub-i' -> xa_be_a64_imm12_word(3506438144, A1, A2, A3);
        'sub-i12' -> xa_be_a64_imm12_word(3510632448, A1, A2, A3);
        'adds-i' -> xa_be_a64_imm12_word(2969567232, A1, A2, A3);
        'adds-i12' -> xa_be_a64_imm12_word(2973761536, A1, A2, A3);
        'subs-i' -> xa_be_a64_imm12_word(4043309056, A1, A2, A3);
        'subs-i12' -> xa_be_a64_imm12_word(4047503360, A1, A2, A3);
        'cmp-r' -> xa_be_a64_dproc2_word(3942645760, 31, A1, A2);
        'cmp-r-lsl' -> xa_be_a64_dproc2_sh_word(3942645760, 31, A1, A2, A3);
        'cmp-r-lsr' -> xa_be_a64_dproc2_sh_word(3946840064, 31, A1, A2, A3);
        'cmp-r-asr' -> xa_be_a64_dproc2_sh_word(3951034368, 31, A1, A2, A3);
        'cmp-i' -> xa_be_a64_imm12_word(4043309056, 31, A1, A2);
        'ccmp-i' -> Rn = xa_be_a64_chk_reg31(A1, "ccmp rn"),
        Imm5 = xa_be_a64_chk_u(A2, 31, "ccmp imm5"),
        Nzcv = xa_be_a64_chk_u(A3, 15, "ccmp nzcv"),
        Cc = xa_be_a64_cc_code(A4),
        xa_be_a64_u32((4198500352 bor (al_wrap((Imm5 bsl 16)) bor (al_wrap((Cc bsl 12)) bor (al_wrap((Rn bsl 5)) bor Nzcv)))));
        'cmp-i12' -> xa_be_a64_imm12_word(4047503360, 31, A1, A2);
        'cmn-i' -> xa_be_a64_imm12_word(2969567232, 31, A1, A2);
        'cmn-i12' -> xa_be_a64_imm12_word(2973761536, 31, A1, A2);
        'cmp-r-asr63' -> xa_be_a64_dproc2_word(3951098880, 31, A1, A2);
        'and-r' -> xa_be_a64_dproc2_word(2315255808, A1, A2, A3);
        'bic-r' -> xa_be_a64_dproc2_word(2317352960, A1, A2, A3);
        'orr-r' -> xa_be_a64_dproc2_word(2852126720, A1, A2, A3);
        'eor-r' -> xa_be_a64_dproc2_word(3388997632, A1, A2, A3);
        'orn-r' -> xa_be_a64_dproc2_word(2854223872, A1, A2, A3);
        'mvn-r' -> xa_be_a64_dproc2_word(2854223872, A1, 31, A2);
        'tst-r' -> xa_be_a64_dproc2_word(3925868544, 31, A1, A2);
        'tst-r-lsl' -> xa_be_a64_dproc2_sh_word(3925868544, 31, A1, A2, A3);
        'tst-r-lsr' -> xa_be_a64_dproc2_sh_word(3930062848, 31, A1, A2, A3);
        'tst-r-asr' -> xa_be_a64_dproc2_sh_word(3934257152, 31, A1, A2, A3);
        'neg-r' -> xa_be_a64_dproc2_word(3405774848, A1, 31, A2);
        'and-bm' -> xa_be_a64_bitm_word(2449473536, A1, A2, 1, A3, A4);
        'orr-bm' -> xa_be_a64_bitm_word(2986344448, A1, A2, 1, A3, A4);
        'eor-bm' -> xa_be_a64_bitm_word(3523215360, A1, A2, 1, A3, A4);
        'tst-bm' -> xa_be_a64_bitm_word(4060086272, 31, A1, 1, A2, A3);
        'and-bm0' -> xa_be_a64_bitm_word(2449473536, A1, A2, 0, A3, A4);
        'orr-bm0' -> xa_be_a64_bitm_word(2986344448, A1, A2, 0, A3, A4);
        'eor-bm0' -> xa_be_a64_bitm_word(3523215360, A1, A2, 0, A3, A4);
        'tst-bm0' -> xa_be_a64_bitm_word(4060086272, 31, A1, 0, A2, A3);
        mul -> xa_be_a64_dproc2_word(2600500224, A1, A2, A3);
        madd -> xa_be_a64_dproc3_word(2600468480, A1, A2, A3, A4);
        msub -> xa_be_a64_dproc3_word(2600501248, A1, A2, A3, A4);
        smulh -> xa_be_a64_dproc2_word(2604694528, A1, A2, A3);
        umulh -> xa_be_a64_dproc2_word(2613083136, A1, A2, A3);
        sdiv -> xa_be_a64_dproc2_word(2596277248, A1, A2, A3);
        udiv -> xa_be_a64_dproc2_word(2596276224, A1, A2, A3);
        udiv32 -> xa_be_a64_dproc2_word(448792576, A1, A2, A3);
        lslv -> xa_be_a64_dproc2_word(2596282368, A1, A2, A3);
        lsrv -> xa_be_a64_dproc2_word(2596283392, A1, A2, A3);
        asrv -> xa_be_a64_dproc2_word(2596284416, A1, A2, A3);
        rorv -> xa_be_a64_dproc2_word(2596285440, A1, A2, A3);
        rorv32 -> xa_be_a64_dproc2_word(448801792, A1, A2, A3);
        'ror-i32' -> Sh = xa_be_a64_chk_u(A3, 31, "ror-i32"),
        xa_be_a64_u32((327155712 bor (al_wrap((xa_be_a64_chk_reg31(A2, "rn") bsl 16)) bor (al_wrap((Sh bsl 10)) bor (al_wrap((A2 bsl 5)) bor xa_be_a64_chk_reg31(A1, "rd"))))));
        'ror-i64' -> Sh_1 = xa_be_a64_chk_u(A3, 63, "ror-i64"),
        xa_be_a64_u32((2478833664 bor (al_wrap((xa_be_a64_chk_reg31(A2, "rn") bsl 16)) bor (al_wrap((Sh_1 bsl 10)) bor (al_wrap((A2 bsl 5)) bor xa_be_a64_chk_reg31(A1, "rd"))))));
        ubfm -> xa_be_a64_bitm_word(3544186880, A1, A2, 1, A3, A4);
        sbfm -> xa_be_a64_bitm_word(2470445056, A1, A2, 1, A3, A4);
        clz -> xa_be_a64_dproc2_word(3670020096, A1, A2, 0);
        rbit -> xa_be_a64_dproc2_word(3670016000, A1, A2, 0);
        rev -> xa_be_a64_dproc2_word(3670019072, A1, A2, 0);
        rev32 -> xa_be_a64_dproc2_word(1522534400, A1, A2, 0);
        csel -> xa_be_a64_u32((xa_be_a64_dproc2_word(2592079872, A1, A2, A3) bor al_wrap((xa_be_a64_cc_code(A4) bsl 12))));
        csinc -> xa_be_a64_u32((xa_be_a64_dproc2_word(2592080896, A1, A2, A3) bor al_wrap((xa_be_a64_cc_code(A4) bsl 12))));
        csinv -> xa_be_a64_u32((xa_be_a64_dproc2_word(3665821696, A1, A2, A3) bor al_wrap((xa_be_a64_cc_code(A4) bsl 12))));
        csneg -> xa_be_a64_u32((xa_be_a64_dproc2_word(3665822720, A1, A2, A3) bor al_wrap((xa_be_a64_cc_code(A4) bsl 12))));
        cset -> Inv = (xa_be_a64_cc_code(A2) bxor 1),
        xa_be_a64_u32((xa_be_a64_dproc2_word(2592080896, A1, 31, 31) bor al_wrap((Inv bsl 12))));
        'ldur-x' -> xa_be_a64_ldst_unscaled_word(4164943872, A1, A2, A3);
        'stur-x' -> xa_be_a64_ldst_unscaled_word(4160749568, A1, A2, A3);
        'ldur-w' -> xa_be_a64_ldst_unscaled_word(3091202048, A1, A2, A3);
        'stur-w' -> xa_be_a64_ldst_unscaled_word(3087007744, A1, A2, A3);
        'ldursw-x' -> xa_be_a64_ldst_unscaled_word(3095396352, A1, A2, A3);
        _ -> xa_be_a64_inst_word_g2(PcVaddr, Lbls, Op, A1, A2, A3, A4)
    end.

%% Encodes AArch64 system, exception, cache-maintenance, and sysreg instructions into 32-bit machine words.
% local
xa_be_a64_sys_word(Op, A1, A2) ->
    case Op of
        svc -> xa_be_a64_u32((3556769793 bor al_wrap((xa_be_a64_chk_u(A1, 65535, "svc") bsl 5))));
        hvc -> xa_be_a64_u32((3556769794 bor al_wrap((xa_be_a64_chk_u(A1, 65535, "hvc") bsl 5))));
        smc -> xa_be_a64_u32((3556769795 bor al_wrap((xa_be_a64_chk_u(A1, 65535, "smc") bsl 5))));
        brk -> xa_be_a64_u32((3558866944 bor al_wrap((xa_be_a64_chk_u(A1, 65535, "brk") bsl 5))));
        'dc-cvau' -> xa_be_a64_u32((3574299424 bor xa_be_a64_chk_reg31(A1, "dc-cvau")));
        'dc-cvac' -> xa_be_a64_u32((3574299168 bor xa_be_a64_chk_reg31(A1, "dc-cvac")));
        'dc-civac' -> xa_be_a64_u32((3574300192 bor xa_be_a64_chk_reg31(A1, "dc-civac")));
        'dc-ivac' -> xa_be_a64_u32((3574101536 bor xa_be_a64_chk_reg31(A1, "dc-ivac")));
        'ic-ivau' -> xa_be_a64_u32((3574297888 bor xa_be_a64_chk_reg31(A1, "ic-ivau")));
        'mrs-ctr-el0' -> xa_be_a64_u32((3577413664 bor xa_be_a64_chk_reg31(A1, "mrs-ctr-el0")));
        'msr-tpidr' -> xa_be_a64_u32((3575369792 bor xa_be_a64_chk_reg31(A1, "msr")));
        'mrs-tpidr' -> xa_be_a64_u32((3577466944 bor xa_be_a64_chk_reg31(A1, "mrs")));
        'mrs-cntvct' -> xa_be_a64_u32((3577471040 bor xa_be_a64_chk_reg31(A1, "cntvct")));
        'mrs-sysreg' -> xa_be_a64_u32((3576692736 bor (al_wrap((xa_be_a64_chk_u(A2, 32767, "mrs-sysreg") bsl 5)) bor xa_be_a64_chk_reg31(A1, "mrs-sysreg"))));
        _ -> xa_be_a64_u32((3574595584 bor (al_wrap((xa_be_a64_chk_u(A2, 32767, "msr-sysreg") bsl 5)) bor xa_be_a64_chk_reg31(A1, "msr-sysreg"))))
    end.

%% Dispatch group 2 of `xa-be-a64-inst-word` covering the `ldur-h` through `v-fmul` arms, split out to
%% respect the function size cap; unmatched keys fall through to `xa-be-a64-inst-word-g3`.
% local
xa_be_a64_inst_word_g2(PcVaddr, Lbls, Op, A1, A2, A3, A4) ->
    case Op of
        'ldur-h' -> xa_be_a64_ldst_unscaled_word(2017460224, A1, A2, A3);
        'stur-h' -> xa_be_a64_ldst_unscaled_word(2013265920, A1, A2, A3);
        'ldursh-x' -> xa_be_a64_ldst_unscaled_word(2021654528, A1, A2, A3);
        'ldur-b' -> xa_be_a64_ldst_unscaled_word(943718400, A1, A2, A3);
        'stur-b' -> xa_be_a64_ldst_unscaled_word(939524096, A1, A2, A3);
        'ldursb-x' -> xa_be_a64_ldst_unscaled_word(947912704, A1, A2, A3);
        'ldur-d' -> xa_be_a64_ldst_unscaled_word(4232052736, A1, A2, A3);
        'stur-d' -> xa_be_a64_ldst_unscaled_word(4227858432, A1, A2, A3);
        'ldur-s' -> xa_be_a64_ldst_unscaled_word(3158310912, A1, A2, A3);
        'stur-s' -> xa_be_a64_ldst_unscaled_word(3154116608, A1, A2, A3);
        'ldur-q' -> xa_be_a64_ldst_unscaled_word(1019215872, A1, A2, A3);
        'stur-q' -> xa_be_a64_ldst_unscaled_word(1015021568, A1, A2, A3);
        'ldr-x' -> xa_be_a64_ldst_scaled_word(4181721088, A1, A2, A3, 8);
        'str-x' -> xa_be_a64_ldst_scaled_word(4177526784, A1, A2, A3, 8);
        'ldr-w' -> xa_be_a64_ldst_scaled_word(3107979264, A1, A2, A3, 4);
        'str-w' -> xa_be_a64_ldst_scaled_word(3103784960, A1, A2, A3, 4);
        'ldrsw-x' -> xa_be_a64_ldst_scaled_word(3112173568, A1, A2, A3, 4);
        'ldr-h' -> xa_be_a64_ldst_scaled_word(2034237440, A1, A2, A3, 2);
        'str-h' -> xa_be_a64_ldst_scaled_word(2030043136, A1, A2, A3, 2);
        'ldrsh-x' -> xa_be_a64_ldst_scaled_word(2038431744, A1, A2, A3, 2);
        'ldr-b' -> xa_be_a64_ldst_scaled_word(960495616, A1, A2, A3, 1);
        'str-b' -> xa_be_a64_ldst_scaled_word(956301312, A1, A2, A3, 1);
        'ldrsb-x' -> xa_be_a64_ldst_scaled_word(964689920, A1, A2, A3, 1);
        'ldr-d' -> xa_be_a64_ldst_scaled_word(4248829952, A1, A2, A3, 8);
        'str-d' -> xa_be_a64_ldst_scaled_word(4244635648, A1, A2, A3, 8);
        'ldr-s' -> xa_be_a64_ldst_scaled_word(3175088128, A1, A2, A3, 4);
        'str-s' -> xa_be_a64_ldst_scaled_word(3170893824, A1, A2, A3, 4);
        'ldr-q' -> xa_be_a64_ldst_scaled_word(1035993088, A1, A2, A3, 16);
        'str-q' -> xa_be_a64_ldst_scaled_word(1031798784, A1, A2, A3, 16);
        'ldr-rx' -> xa_be_a64_ldst_reg_word(4167067648, A1, A2, A3, A4);
        'str-rx' -> xa_be_a64_ldst_reg_word(4162873344, A1, A2, A3, A4);
        'ldr-rw' -> xa_be_a64_ldst_reg_word(3093325824, A1, A2, A3, A4);
        'str-rw' -> xa_be_a64_ldst_reg_word(3089131520, A1, A2, A3, A4);
        'ldrsw-rx' -> xa_be_a64_ldst_reg_word(3097520128, A1, A2, A3, A4);
        'ldr-rh' -> xa_be_a64_ldst_reg_word(2019584000, A1, A2, A3, A4);
        'str-rh' -> xa_be_a64_ldst_reg_word(2015389696, A1, A2, A3, A4);
        'ldrsh-rx' -> xa_be_a64_ldst_reg_word(2023778304, A1, A2, A3, A4);
        'ldr-rb' -> xa_be_a64_ldst_reg_word(945842176, A1, A2, A3, A4);
        'str-rb' -> xa_be_a64_ldst_reg_word(941647872, A1, A2, A3, A4);
        'ldrsb-rx' -> xa_be_a64_ldst_reg_word(950036480, A1, A2, A3, A4);
        'ldr-rd' -> xa_be_a64_ldst_reg_word(4234176512, A1, A2, A3, A4);
        'str-rd' -> xa_be_a64_ldst_reg_word(4229982208, A1, A2, A3, A4);
        'ldr-rs' -> xa_be_a64_ldst_reg_word(3160434688, A1, A2, A3, A4);
        'str-rs' -> xa_be_a64_ldst_reg_word(3156240384, A1, A2, A3, A4);
        'stp-pre' -> xa_be_a64_pair_word(2843738112, A1, A2, A3, A4);
        'ldp-post' -> xa_be_a64_pair_word(2831155200, A1, A2, A3, A4);
        'stp-off' -> xa_be_a64_pair_word(2835349504, A1, A2, A3, A4);
        'ldp-off' -> xa_be_a64_pair_word(2839543808, A1, A2, A3, A4);
        'stp-d-off' -> xa_be_a64_pair_word(1828716544, A1, A2, A3, A4);
        'ldp-d-off' -> xa_be_a64_pair_word(1832910848, A1, A2, A3, A4);
        'stp-q-off' -> xa_be_a64_pair_word(2902458368, A1, A2, A3, A4);
        'ldp-q-off' -> xa_be_a64_pair_word(2906652672, A1, A2, A3, A4);
        'ldar-x' -> xa_be_a64_dproc2_word(3370122240, A1, A2, 0);
        'stlr-x' -> xa_be_a64_dproc2_word(3365927936, A1, A2, 0);
        'ldaxr-x' -> xa_be_a64_dproc2_word(3361733632, A1, A2, 0);
        'stlxr-x' -> xa_be_a64_dproc2_word(3355507712, A2, A3, A1);
        'ldar-w' -> xa_be_a64_dproc2_word(2296380416, A1, A2, 0);
        'stlr-w' -> xa_be_a64_dproc2_word(2292186112, A1, A2, 0);
        'ldaxr-w' -> xa_be_a64_dproc2_word(2287991808, A1, A2, 0);
        'stlxr-w' -> xa_be_a64_dproc2_word(2281765888, A2, A3, A1);
        'ldar-h' -> xa_be_a64_dproc2_word(1222638592, A1, A2, 0);
        'stlr-h' -> xa_be_a64_dproc2_word(1218444288, A1, A2, 0);
        'ldaxr-h' -> xa_be_a64_dproc2_word(1214249984, A1, A2, 0);
        'stlxr-h' -> xa_be_a64_dproc2_word(1208024064, A2, A3, A1);
        'ldar-b' -> xa_be_a64_dproc2_word(148896768, A1, A2, 0);
        'stlr-b' -> xa_be_a64_dproc2_word(144702464, A1, A2, 0);
        'ldaxr-b' -> xa_be_a64_dproc2_word(140508160, A1, A2, 0);
        'stlxr-b' -> xa_be_a64_dproc2_word(134282240, A2, A3, A1);
        'dmb-oshld' -> 3573756351;
        'dmb-osh' -> 3573756863;
        'dmb-ishld' -> 3573758399;
        'dmb-ish' -> 3573758911;
        'dsb-ish' -> 3573758879;
        'dsb-ishst' -> 3573758623;
        'dsb-sy' -> 3573759903;
        isb -> 3573759967;
        wfi -> 3573751935;
        yield -> 3573751871;
        clrex -> 3573759839;
        b -> xa_be_a64_branch_word(335544320, A1, PcVaddr, Lbls);
        bl -> xa_be_a64_branch_word(2483027968, A1, PcVaddr, Lbls);
        bcond -> xa_be_a64_bcond_word(A1, A2, PcVaddr, Lbls);
        cbz -> xa_be_a64_cbz_word(nil, A1, A2, PcVaddr, Lbls);
        cbnz -> xa_be_a64_cbz_word(true, A1, A2, PcVaddr, Lbls);
        tbz -> xa_be_a64_tbz_word(nil, A1, A2, A3, PcVaddr, Lbls);
        tbnz -> xa_be_a64_tbz_word(true, A1, A2, A3, PcVaddr, Lbls);
        br -> xa_be_a64_dproc2_word(3592355840, 0, A1, 0);
        blr -> xa_be_a64_dproc2_word(3594452992, 0, A1, 0);
        ret -> 3596551104;
        AlCase_1 when AlCase_1 =:= svc; AlCase_1 =:= hvc; AlCase_1 =:= smc; AlCase_1 =:= brk; AlCase_1 =:= 'dc-cvau'; AlCase_1 =:= 'dc-cvac'; AlCase_1 =:= 'dc-civac'; AlCase_1 =:= 'dc-ivac'; AlCase_1 =:= 'ic-ivau'; AlCase_1 =:= 'mrs-ctr-el0'; AlCase_1 =:= 'msr-tpidr'; AlCase_1 =:= 'mrs-tpidr'; AlCase_1 =:= 'mrs-cntvct'; AlCase_1 =:= 'mrs-sysreg'; AlCase_1 =:= 'msr-sysreg' -> xa_be_a64_sys_word(Op, A1, A2);
        nop -> 3573751839;
        'fadd-d' -> xa_be_a64_dproc2_word(509618176, A1, A2, A3);
        'fsub-d' -> xa_be_a64_dproc2_word(509622272, A1, A2, A3);
        'fmul-d' -> xa_be_a64_dproc2_word(509609984, A1, A2, A3);
        'fdiv-d' -> xa_be_a64_dproc2_word(509614080, A1, A2, A3);
        'fsqrt-d' -> xa_be_a64_dproc2_word(509722624, A1, A2, 0);
        'frintm-d' -> xa_be_a64_dproc2_word(509952000, A1, A2, 0);
        'frintp-d' -> xa_be_a64_dproc2_word(509919232, A1, A2, 0);
        'frintz-d' -> xa_be_a64_dproc2_word(509984768, A1, A2, 0);
        'fmadd-d' -> xa_be_a64_dproc3_word(524288000, A1, A2, A3, A4);
        'fcmp-d' -> xa_be_a64_dproc2_word(509616128, 0, A1, A2);
        'fcsel-d' -> xa_be_a64_u32((xa_be_a64_dproc2_word(509611008, A1, A2, A3) bor al_wrap((xa_be_a64_cc_code(A4) bsl 12))));
        'fmov-dd' -> xa_be_a64_dproc2_word(509624320, A1, A2, 0);
        'fmov-dx' -> xa_be_a64_dproc2_word(2657550336, A1, A2, 0);
        'fmov-xd' -> xa_be_a64_dproc2_word(2657484800, A1, A2, 0);
        'scvtf-dx' -> xa_be_a64_dproc2_word(2657222656, A1, A2, 0);
        'fcvtzs-xd' -> xa_be_a64_dproc2_word(2658664448, A1, A2, 0);
        'fadd-s' -> xa_be_a64_dproc2_word(505423872, A1, A2, A3);
        'fsub-s' -> xa_be_a64_dproc2_word(505427968, A1, A2, A3);
        'fmul-s' -> xa_be_a64_dproc2_word(505415680, A1, A2, A3);
        'fdiv-s' -> xa_be_a64_dproc2_word(505419776, A1, A2, A3);
        'fsqrt-s' -> xa_be_a64_dproc2_word(505528320, A1, A2, 0);
        'fmadd-s' -> xa_be_a64_dproc3_word(520093696, A1, A2, A3, A4);
        'fcmp-s' -> xa_be_a64_dproc2_word(505421824, 0, A1, A2);
        'fmov-ss' -> xa_be_a64_dproc2_word(505430016, A1, A2, 0);
        'fmov-sx' -> xa_be_a64_dproc2_word(505872384, A1, A2, 0);
        'fmov-xs' -> xa_be_a64_dproc2_word(505806848, A1, A2, 0);
        'fcvt-ds' -> xa_be_a64_dproc2_word(505593856, A1, A2, 0);
        'fcvt-sd' -> xa_be_a64_dproc2_word(509755392, A1, A2, 0);
        'cnt-8b' -> xa_be_a64_dproc2_word(237000704, A1, A2, 0);
        'addv-8b' -> xa_be_a64_dproc2_word(238139392, A1, A2, 0);
        'v-add' -> xa_be_a64_dproc2_word((237011968 bor xa_be_a64_v_arr_bits(A1, true)), A2, A3, A4);
        'v-sub' -> xa_be_a64_dproc2_word((773882880 bor xa_be_a64_v_arr_bits(A1, true)), A2, A3, A4);
        'v-mul' -> xa_be_a64_dproc2_word((237018112 bor xa_be_a64_v_arr_bits(A1, nil)), A2, A3, A4);
        'v-mla' -> xa_be_a64_dproc2_word((237016064 bor xa_be_a64_v_arr_bits(A1, nil)), A2, A3, A4);
        'v-smin' -> xa_be_a64_dproc2_word((237005824 bor xa_be_a64_v_arr_bits(A1, nil)), A2, A3, A4);
        'v-smax' -> xa_be_a64_dproc2_word((237003776 bor xa_be_a64_v_arr_bits(A1, nil)), A2, A3, A4);
        'v-cmeq' -> xa_be_a64_dproc2_word((773884928 bor xa_be_a64_v_arr_bits(A1, true)), A2, A3, A4);
        'v-fadd' -> xa_be_a64_dproc2_word((237032448 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, A4);
        'v-fsub' -> xa_be_a64_dproc2_word((245421056 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, A4);
        'v-fmul' -> xa_be_a64_dproc2_word((773905408 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, A4);
        _ -> xa_be_a64_inst_word_g3(Op, A1, A2, A3, A4)
    end.

%% Dispatch group 3 of `xa-be-a64-inst-word` covering the `v-fmla` through `str-rq` arms, split out to
%% respect the function size cap; it also holds the original fallback.
% local
xa_be_a64_inst_word_g3(Op, A1, A2, A3, A4) ->
    case Op of
        'v-fmla' -> xa_be_a64_dproc2_word((237030400 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, A4);
        'v-fmls' -> xa_be_a64_dproc2_word((245419008 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, A4);
        'v-fcmeq' -> xa_be_a64_dproc2_word((237036544 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, A4);
        'v-cmgt' -> xa_be_a64_dproc2_word((236991488 bor xa_be_a64_v_arr_bits(A1, true)), A2, A3, A4);
        'v-fcmgt' -> xa_be_a64_dproc2_word((782296064 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, A4);
        'v-fdiv' -> xa_be_a64_dproc2_word((773913600 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, A4);
        'v-fsqrt' -> xa_be_a64_dproc2_word((782366720 bor xa_be_a64_v_fp_arr_bits(A1)), A2, A3, 0);
        'v-orr' -> xa_be_a64_dproc2_word(
            (245373952 bor case A1 of
                b8 -> 0;
                b16 -> 1073741824;
                _ -> error("Invalid AArch64 NEON orr arrangement")
            end),
            A2,
            A3,
            A4
        );
        'v-and' -> xa_be_a64_dproc2_word(
            (236985344 bor case A1 of
                b8 -> 0;
                b16 -> 1073741824;
                _ -> error("Invalid AArch64 NEON and arrangement")
            end),
            A2,
            A3,
            A4
        );
        'v-bsl' -> xa_be_a64_dproc2_word(
            (778050560 bor case A1 of
                b8 -> 0;
                b16 -> 1073741824;
                _ -> error("Invalid AArch64 NEON bsl arrangement")
            end),
            A2,
            A3,
            A4
        );
        'v-eor' -> case is_number(A1) of
            true -> xa_be_a64_dproc2_word(1847598080, A1, A2, A3);
            false ->
                xa_be_a64_dproc2_word(
                    (773856256 bor case A1 of
                        b8 -> 0;
                        b16 -> 1073741824;
                        _ -> error("Invalid AArch64 NEON eor arrangement")
                    end),
                    A2,
                    A3,
                    A4
                )
        end;
        'v-mov' -> xa_be_a64_dproc2_word(1319115776, A1, A2, A2);
        'v-fcvtl' -> xa_be_a64_dproc2_word(241268736, A1, A2, 0);
        'v-fcvtl2' -> xa_be_a64_dproc2_word(1315010560, A1, A2, 0);
        'v-sxtl' -> xa_be_a64_dproc2_word(253797376, A1, A2, 0);
        'v-ushr' -> xa_be_a64_v_shr_word(788530176, A1, A2, A3, A4);
        'v-usra' -> xa_be_a64_v_shr_word(788534272, A1, A2, A3, A4);
        'v-addv' -> xa_be_a64_dproc2_word((238139392 bor xa_be_a64_v_across_bits(A1)), A2, A3, 0);
        'v-sminv' -> xa_be_a64_dproc2_word((238135296 bor xa_be_a64_v_across_bits(A1)), A2, A3, 0);
        'v-smaxv' -> xa_be_a64_dproc2_word((238069760 bor xa_be_a64_v_across_bits(A1)), A2, A3, 0);
        'v-addp-d' -> xa_be_a64_dproc2_word(1592899584, A1, A2, 0);
        'v-faddp-d' -> xa_be_a64_dproc2_word(2121324544, A1, A2, 0);
        'v-dup-gpr' -> Ab = xa_be_a64_v_arr_bits(A1, true),
        xa_be_a64_v_copy_word((234884096 bor (Ab band 1073741824)), xa_be_a64_v_arr_ebits(A1), A2, A3, 0);
        'v-dup-elt' -> Ab_1 = xa_be_a64_v_arr_bits(A1, true),
        xa_be_a64_v_copy_word((234882048 bor (Ab_1 band 1073741824)), xa_be_a64_v_arr_ebits(A1), A2, A3, A4);
        'v-dup-s' -> xa_be_a64_v_copy_word(1577059328, 32, A1, A2, A3);
        'v-dup-d' -> xa_be_a64_v_copy_word(1577059328, 64, A1, A2, A3);
        'v-umov-b' -> xa_be_a64_v_copy_word(234896384, 8, A1, A2, A3);
        'v-umov-h' -> xa_be_a64_v_copy_word(234896384, 16, A1, A2, A3);
        'v-umov-s' -> xa_be_a64_v_copy_word(234896384, 32, A1, A2, A3);
        'v-umov-d' -> xa_be_a64_v_copy_word(1308638208, 64, A1, A2, A3);
        'v-smov-b' -> xa_be_a64_v_copy_word(1308634112, 8, A1, A2, A3);
        'v-smov-h' -> xa_be_a64_v_copy_word(1308634112, 16, A1, A2, A3);
        'v-smov-s' -> xa_be_a64_v_copy_word(1308634112, 32, A1, A2, A3);
        'v-movi0' -> xa_be_a64_u32((1862329344 bor xa_be_a64_chk_reg31(A1, "rd")));
        'fmov-di' -> xa_be_a64_u32((509612032 bor (al_wrap((xa_be_a64_chk_u(A2, 255, "fmov imm8") bsl 13)) bor xa_be_a64_chk_reg31(A1, "rd"))));
        'ldr-rq' -> xa_be_a64_ldst_reg_word(1021339648, A1, A2, A3, A4);
        'str-rq' -> xa_be_a64_ldst_reg_word(1017145344, A1, A2, A3, A4);
        'casal-x' -> xa_be_a64_dproc2_word(3370187776, A2, A3, A1);
        'casal-w' -> xa_be_a64_dproc2_word(2296445952, A2, A3, A1);
        'casal-h' -> xa_be_a64_dproc2_word(1222704128, A2, A3, A1);
        'casal-b' -> xa_be_a64_dproc2_word(148962304, A2, A3, A1);
        'ldaddal-x' -> xa_be_a64_dproc2_word(4175429632, A2, A3, A1);
        'ldaddal-w' -> xa_be_a64_dproc2_word(3101687808, A2, A3, A1);
        'ldaddal-h' -> xa_be_a64_dproc2_word(2027945984, A2, A3, A1);
        'ldaddal-b' -> xa_be_a64_dproc2_word(954204160, A2, A3, A1);
        'swpal-x' -> xa_be_a64_dproc2_word(4175462400, A2, A3, A1);
        'swpal-w' -> xa_be_a64_dproc2_word(3101720576, A2, A3, A1);
        'swpal-h' -> xa_be_a64_dproc2_word(2027978752, A2, A3, A1);
        'swpal-b' -> xa_be_a64_dproc2_word(954236928, A2, A3, A1);
        'ldsetal-x' -> xa_be_a64_dproc2_word(4175441920, A2, A3, A1);
        'ldsetal-w' -> xa_be_a64_dproc2_word(3101700096, A2, A3, A1);
        'ldclral-x' -> xa_be_a64_dproc2_word(4175433728, A2, A3, A1);
        'ldclral-w' -> xa_be_a64_dproc2_word(3101691904, A2, A3, A1);
        'fmsub-d' -> xa_be_a64_dproc3_word(524320768, A1, A2, A3, A4);
        'fmsub-s' -> xa_be_a64_dproc3_word(520126464, A1, A2, A3, A4);
        crc32cb -> xa_be_a64_dproc2_word(448811008, A1, A2, A3);
        crc32ch -> xa_be_a64_dproc2_word(448812032, A1, A2, A3);
        crc32cw -> xa_be_a64_dproc2_word(448813056, A1, A2, A3);
        crc32cx -> xa_be_a64_dproc2_word(2596297728, A1, A2, A3);
        'v-rev32' -> xa_be_a64_dproc2_word(1847592960, A1, A2, 0);
        'v-sha1c' -> xa_be_a64_dproc2_word(1577058304, A1, A2, A3);
        'v-sha1p' -> xa_be_a64_dproc2_word(1577062400, A1, A2, A3);
        'v-sha1m' -> xa_be_a64_dproc2_word(1577066496, A1, A2, A3);
        'v-sha1su0' -> xa_be_a64_dproc2_word(1577070592, A1, A2, A3);
        'v-sha1h' -> xa_be_a64_dproc2_word(1579681792, A1, A2, 0);
        'v-sha1su1' -> xa_be_a64_dproc2_word(1579685888, A1, A2, 0);
        'v-sha256h' -> xa_be_a64_dproc2_word(1577074688, A1, A2, A3);
        'v-sha256h2' -> xa_be_a64_dproc2_word(1577078784, A1, A2, A3);
        'v-sha256su0' -> xa_be_a64_dproc2_word(1579689984, A1, A2, 0);
        'v-sha256su1' -> xa_be_a64_dproc2_word(1577082880, A1, A2, A3);
        'v-aese' -> xa_be_a64_dproc2_word(1311262720, A1, A2, 0);
        'v-aesd' -> xa_be_a64_dproc2_word(1311266816, A1, A2, 0);
        'v-aesmc' -> xa_be_a64_dproc2_word(1311270912, A1, A2, 0);
        'v-aesimc' -> xa_be_a64_dproc2_word(1311275008, A1, A2, 0);
        'v-pmull' -> xa_be_a64_dproc2_word(249618432, A1, A2, A3);
        'v-pmull2' -> xa_be_a64_dproc2_word(1323360256, A1, A2, A3);
        'v-ext' -> xa_be_a64_dproc2_word(
            (1845493760 bor al_wrap((xa_be_a64_chk_u(A4, 15, "ext imm4") bsl 11))),
            A1,
            A2,
            A3
        );
        'v-rbit' -> xa_be_a64_dproc2_word(1851807744, A1, A2, 0);
        'v-zip1-d' -> xa_be_a64_dproc2_word(1321220096, A1, A2, A3);
        'v-ins-s' -> xa_be_a64_v_copy_word(1308630016, 32, A1, A2, A3);
        'v-sha512h' -> xa_be_a64_dproc2_word(3462430720, A1, A2, A3);
        'v-sha512h2' -> xa_be_a64_dproc2_word(3462431744, A1, A2, A3);
        'v-sha512su1' -> xa_be_a64_dproc2_word(3462432768, A1, A2, A3);
        'v-sha512su0' -> xa_be_a64_dproc2_word(3468722176, A1, A2, 0);
        'v-rev64' -> xa_be_a64_dproc2_word(1310722048, A1, A2, 0);
        'v-eor3' -> xa_be_a64_dproc3_word(3456106496, A1, A2, A3, A4);
        'v-bcax' -> xa_be_a64_dproc3_word(3458203648, A1, A2, A3, A4);
        'v-rax1' -> xa_be_a64_dproc2_word(3462433792, A1, A2, A3);
        'v-xar' -> xa_be_a64_dproc2_sh_word(3464495104, A1, A2, A3, A4);
        'v-rev32-h' -> xa_be_a64_dproc2_word(1851787264, A1, A2, 0);
        'v-shl-s4' -> xa_be_a64_dproc2_word(
            (1325421568 bor al_wrap(((32 + xa_be_a64_chk_u(A3, 31, "shl imm")) bsl 16))),
            A1,
            A2,
            0
        );
        'v-sri-s4' -> xa_be_a64_dproc2_word(
            (1862288384 bor al_wrap(((64 - xa_be_a64_chk_u(A3, 32, "sri imm")) bsl 16))),
            A1,
            A2,
            0
        );
        'v-zip1-s4' -> xa_be_a64_dproc2_word(1317025792, A1, A2, A3);
        'v-zip2-s4' -> xa_be_a64_dproc2_word(1317042176, A1, A2, A3);
        'v-zip2-d' -> xa_be_a64_dproc2_word(1321236480, A1, A2, A3);
        adcs -> xa_be_a64_dproc2_word(3120562176, A1, A2, A3);
        adc -> xa_be_a64_dproc2_word(2583691264, A1, A2, A3);
        _ -> xa_be_a64_inst_word_pq(Op, A1, A2, A3, A4)
    end.

%% Extended integer NEON and binary16 conversion encodings.
% local
xa_be_a64_inst_word_pq(Op, A1, A2, A3, A4) ->
    case Op of
        'v-uzp1-s4' -> xa_be_a64_dproc2_word(1317017600, A1, A2, A3);
        'v-rev64-s4' -> xa_be_a64_dproc2_word(1319110656, A1, A2, 0);
        'v-addp-s4' -> xa_be_a64_dproc2_word(1319156736, A1, A2, A3);
        'v-sdot-s4' -> xa_be_a64_dproc2_word(1317049344, A1, A2, A3);
        'v-umull-s2' -> xa_be_a64_dproc2_word(782286848, A1, A2, A3);
        'v-smull-s2' -> xa_be_a64_dproc2_word(245415936, A1, A2, A3);
        'v-smull-s4' -> xa_be_a64_dproc2_word(241221632, A1, A2, A3);
        'v-smull2-s4' -> xa_be_a64_dproc2_word(1314963456, A1, A2, A3);
        'v-smull-h8' -> xa_be_a64_dproc2_word(237027328, A1, A2, A3);
        'v-smull2-h8' -> xa_be_a64_dproc2_word(1310769152, A1, A2, A3);
        'v-saddlp-s4' -> xa_be_a64_dproc2_word(1314924544, A1, A2, 0);
        'fcvt-sh' -> xa_be_a64_dproc2_word(518144000, A1, A2, 0);
        'fcvt-hs' -> xa_be_a64_dproc2_word(505659392, A1, A2, 0);
        'v-fcvtl-h' -> xa_be_a64_dproc2_word(237074432, A1, A2, 0);
        'v-fcvtl2-h' -> xa_be_a64_dproc2_word(1310816256, A1, A2, 0);
        'v-fcvtn-h' -> xa_be_a64_dproc2_word(237070336, A1, A2, 0);
        'v-fcvtn2-h' -> xa_be_a64_dproc2_word(1310812160, A1, A2, 0);
        'v-shll-s2' -> xa_be_a64_dproc2_word(782317568, A1, A2, 0);
        'v-sshr' -> xa_be_a64_v_shr_word(251659264, A1, A2, A3, A4);
        'v-shl-d2' -> xa_be_a64_dproc2_word(
            (1329615872 bor al_wrap((xa_be_a64_chk_u(A3, 63, "shl imm") bsl 16))),
            A1,
            A2,
            0
        );
        'v-shl-s2' -> xa_be_a64_dproc2_word(
            (253776896 bor al_wrap((xa_be_a64_chk_u(A3, 31, "shl imm") bsl 16))),
            A1,
            A2,
            0
        );
        'raw-u32' -> A1;
        _ -> error(("Unknown AArch64 opcode: " ++ al_str(Op)))
    end.

%% Split a 64-bit integer into its four 16-bit unsigned halfwords (hw0..hw3) for MOVZ/MOVN/MOVK synthesis.
xa_be_a64_u64_chunks(N) ->
    W0 = al_mod(N, 65536),
    Q0 = al_div((N - W0), 65536),
    W1 = al_mod(Q0, 65536),
    Q1 = al_div((Q0 - W1), 65536),
    W2 = al_mod(Q1, 65536),
    Q2 = al_div((Q1 - W2), 65536),
    W3 = al_mod(Q2, 65536),
    [W0, W1, W2, W3].

%% Count how many 16-bit chunks equal 0 or 0xffff to choose the shorter MOVZ vs MOVN immediate sequence.
% -spec xa_be_a64_count_eq(xa_be_a64_i64_list(), integer(), integer()) -> integer().
xa_be_a64_count_eq(Xs, V, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xa_be_a64_count_eq(
                al_cdr(Xs),
                V,
                case (al_car(Xs) =:= V) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Emit minimal MOVZ/MOVN + MOVK instructions skipping all-zero (or all-one) 16-bit halfwords.
xa_be_a64_emit_imm64_movk_loop(Rd, Chunks, Hw, Started, InvP, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> Acc;
        false ->
            W = al_car(Chunks),
            Skip = case al_truthy(InvP) of
                true -> (W =:= 65535);
                false -> (W =:= 0)
            end,
            case al_truthy(Skip) of
                true -> xa_be_a64_emit_imm64_movk_loop(Rd, al_cdr(Chunks), al_wrap((Hw + 1)), Started, InvP, Acc);
                false ->
                    Ins = case al_truthy(Started) of
                        true -> [movk, Rd, W, Hw];
                        false -> case al_truthy(InvP) of
                            true -> [movn, Rd, (W bxor 65535), Hw];
                            false -> [movz, Rd, W, Hw]
                        end
                    end,
                    xa_be_a64_emit_imm64_movk_loop(Rd, al_cdr(Chunks), al_wrap((Hw + 1)), true, InvP, al_cons(Ins, Acc))
            end
    end.

%% Materialize any 64-bit constant into `rd` using fast fixnum MOVZ/MOVN, 1-word logical-immediate ORR when encodable,
%% else the shortest MOVZ/MOVN + MOVK sequence.
xa_be_a64_emit_imm64_onto(Rd, Val, Acc) ->
    case ((Val >= 0) andalso (Val =< 65535)) of
        true -> al_cons([movz, Rd, Val, 0], Acc);
        false -> case ((Val < 0) andalso (Val >= -65536)) of
            true -> al_cons([movn, Rd, al_wrap((-1 - Val)), 0], Acc);
            false -> Cs = xa_be_a64_u64_chunks(Val),
            N0 = xa_be_a64_count_eq(Cs, 0, 0),
            Nf = xa_be_a64_count_eq(Cs, 65535, 0),
            case (N0 =:= 4) of
                true -> al_cons([movz, Rd, 0, 0], Acc);
                false -> case (Nf =:= 4) of
                    true -> al_cons([movn, Rd, 0, 0], Acc);
                    false -> case ((Rd < 31) andalso (N0 < 3) andalso (Nf < 3)) of
                        true -> Bm = xa_be_a64_encode_bitmask(Val),
                        case (not (Bm =:= nil orelse Bm =:= [])) of
                            true -> al_cons([
    case (al_nth(0, Bm) =:= 1) of
        true -> 'orr-bm';
        false -> 'orr-bm0'
    end,
    Rd,
    31,
    al_nth(1, Bm),
    al_nth(2, Bm)
], Acc);
                            false -> case (Nf > N0) of
                                true -> xa_be_a64_emit_imm64_movk_loop(Rd, Cs, 0, nil, true, Acc);
                                false -> xa_be_a64_emit_imm64_movk_loop(Rd, Cs, 0, nil, nil, Acc)
                            end
                        end;
                        false -> case (Nf > N0) of
                            true -> xa_be_a64_emit_imm64_movk_loop(Rd, Cs, 0, nil, true, Acc);
                            false -> xa_be_a64_emit_imm64_movk_loop(Rd, Cs, 0, nil, nil, Acc)
                        end
                    end
                end
            end
        end
    end.

%% Fast fixnum trailing-zero scanner for positive 32-bit masks (zero BigInt allocations).
xa_be_a64_fx_ctz_shift(W, R) ->
    case ((W band 1) =:= 1) of
        true -> al_cons(R, W);
        false -> xa_be_a64_fx_ctz_shift((W bsr 1), al_wrap((R + 1)))
    end.

%% Fast fixnum bit-length counter for all-ones positive fixnum `(1<<k)-1`.
xa_be_a64_fx_ones_len(W, Acc) ->
    case (W =:= 0) of
        true -> Acc;
        false -> xa_be_a64_fx_ones_len((W bsr 1), al_wrap((Acc + 1)))
    end.

%% Fast N=1 bitmask encoder for positive 32-bit integers (`0 < u < 2^32`) using pure fixnum ops.
xa_be_a64_encode_bm_u32(U) ->
    P = xa_be_a64_fx_ctz_shift(U, 0),
    R = al_car(P),
    S = al_cdr(P),
    case ((S band al_wrap((S + 1))) =:= 0) of
        true -> [1, (al_wrap((64 - R)) band 63), al_wrap((xa_be_a64_fx_ones_len(S, 0) - 1))];
        false -> nil
    end.

%% Fast N=1 bitmask encoder for negative 32-bit integers (`-2^32 <= val <= -2`) via `inv = -1 - val`.
xa_be_a64_encode_bm_neg32(Val) ->
    Inv = al_wrap((-1 - Val)),
    P = xa_be_a64_fx_ctz_shift(Inv, 0),
    R0 = al_car(P),
    S0 = al_cdr(P),
    case ((S0 band al_wrap((S0 + 1))) =:= 0) of
        true ->
            K0 = xa_be_a64_fx_ones_len(S0, 0),
            K = al_wrap((64 - K0)),
            R = (al_wrap((R0 + K0)) band 63),
            [1, (al_wrap((64 - R)) band 63), al_wrap((K - 1))];
        false -> nil
    end.

%% Bitmask encoder: returns (list n immr imms) for N=1 (64b) and N=0 (32/16/8/4/2b) or nil
%% Find the lowest set bit position `r` and shifted remainder of a candidate bitmask pattern.
xa_be_a64_bitmask_match_loop(W, R) ->
    case (R >= 64) of
        true -> nil;
        false ->
            Lsb = al_mod(W, 2),
            Next = al_div((W - Lsb), 2),
            case (Lsb =:= 1) of
                true -> al_cons(R, W);
                false -> xa_be_a64_bitmask_match_loop(Next, al_wrap((R + 1)))
            end
    end.

%% Verify that a shifted value consists solely of a contiguous run of 1-bits and return its length, or nil.
xa_be_a64_count_ones_u64(W, Acc) ->
    case (W =:= 0) of
        true -> Acc;
        false ->
            B = al_mod(W, 2),
            case (B =:= 0) of
                true -> nil;
                false -> xa_be_a64_count_ones_u64(al_div((W - 1), 2), al_wrap((Acc + 1)))
            end
    end.

%% Attempt ARMv8 N=0 repeating sub-element bitmask encoding (element width 2/4/8/16/32 bits).
xa_be_a64_encode_bitmask_sub_one(U, Esize, Mode, Mult) ->
    Pat = al_mod(U, Mode),
    case ((Pat =:= 0) orelse (Pat =:= al_wrap((Mode - 1))) orelse (not (U =:= (Pat * Mult)))) of
        true -> nil;
        false ->
            Emask = al_wrap((Mode - 1)),
            case ((Pat band 1) =:= 0) of
                true ->
                    M = xa_be_a64_bitmask_match_loop(Pat, 0),
                    R = al_car(M),
                    K = xa_be_a64_count_ones_u64(al_cdr(M), 0),
                    case ((not (K =:= nil orelse K =:= [])) andalso (K >= 1) andalso (K < Esize)) of
                        true ->
                            [
                                0,
                                (al_wrap((Esize - R)) band al_wrap((Esize - 1))),
                                al_wrap((al_wrap((64 - al_wrap((2 * Esize)))) + al_wrap((K - 1))))
                            ];
                        false -> nil
                    end;
                false ->
                    InvP = al_wrap((Emask - Pat)),
                    M_1 = xa_be_a64_bitmask_match_loop(InvP, 0),
                    R0 = al_car(M_1),
                    K0 = xa_be_a64_count_ones_u64(al_cdr(M_1), 0),
                    case ((not (K0 =:= nil orelse K0 =:= [])) andalso (K0 >= 1) andalso (K0 < Esize)) of
                        true ->
                            K_1 = al_wrap((Esize - K0)),
                            R_1 = (al_wrap((R0 + K0)) band al_wrap((Esize - 1))),
                            [
                                0,
                                (al_wrap((Esize - R_1)) band al_wrap((Esize - 1))),
                                al_wrap((al_wrap((64 - al_wrap((2 * Esize)))) + al_wrap((K_1 - 1))))
                            ];
                        false -> nil
                    end
            end
    end.

%% Search ARMv8 sub-64-bit repeating element widths (32..2) for a valid N=0 logical immediate encoding.
xa_be_a64_encode_bitmask_sub(U, Esizes) ->
    case (Esizes =:= nil orelse Esizes =:= []) of
        true -> nil;
        false ->
            E = al_car(Esizes),
            Mode = case E of
                32 -> 4294967296;
                16 -> 65536;
                8 -> 256;
                4 -> 16;
                _ -> 4
            end,
            Mult = case E of
                32 -> 4294967297;
                16 -> 281479271743489;
                8 -> 72340172838076673;
                4 -> 1229782938247303441;
                _ -> 6148914691236517205
            end,
            Hit = xa_be_a64_encode_bitmask_sub_one(U, E, Mode, Mult),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_be_a64_encode_bitmask_sub(U, al_cdr(Esizes))
            end
    end.

%% Encode a 64-bit integer as an ARMv8 logical bitmask immediate `(N immr imms)` for AND/ORR/EOR/TST, or nil.
xa_be_a64_encode_bitmask(Val) ->
    case (Val =:= 7) of
        true -> [1, 0, 2];
        false -> case (Val =:= -8) of
            true -> [1, 61, 60];
            false -> case (Val =:= 248) of
                true -> [1, 61, 4];
                false -> case (Val =:= 255) of
                    true -> [1, 0, 7];
                    false -> case (Val =:= 1) of
                        true -> [1, 0, 0];
                        false -> case (Val =:= 3) of
                            true -> [1, 0, 1];
                            false -> case (Val =:= 15) of
                                true -> [1, 0, 3];
                                false -> case (Val =:= 31) of
                                    true -> [1, 0, 4];
                                    false -> case (Val =:= 63) of
                                        true -> [1, 0, 5];
                                        false -> case (Val =:= 127) of
                                            true -> [1, 0, 6];
                                            false -> case (Val =:= 65535) of
                                                true -> [1, 0, 15];
                                                false -> case (Val =:= 4294967295) of
                                                    true -> [1, 0, 31];
                                                    false -> case (Val =:= -16) of
                                                        true -> [1, 60, 59];
                                                        false -> case (Val =:= -4096) of
                                                            true -> [1, 52, 51];
                                                            false -> case ((Val =:= 0) orelse (Val =:= -1)) of
                                                                true -> nil;
                                                                false -> case ((Val > 0) andalso (Val < 4294967296)) of
                                                                    true -> xa_be_a64_encode_bm_u32(Val);
                                                                    false -> case ((Val < -1) andalso (Val >= -4294967296)) of
                                                                        true -> xa_be_a64_encode_bm_neg32(Val);
                                                                        false -> U = al_mod(Val, 18446744073709551616),
                                                                        case ((U =:= 0) orelse (U =:= 18446744073709551615)) of
                                                                            true -> nil;
                                                                            false ->
                                                                                InvU = (18446744073709551615 - U),
                                                                                Lo1 = al_mod(U, 2),
                                                                                N1 = case (Lo1 =:= 0) of
                                                                                    true ->
                                                                                        M = xa_be_a64_bitmask_match_loop(U, 0),
                                                                                        R = al_car(M),
                                                                                        K = xa_be_a64_count_ones_u64(al_cdr(M), 0),
                                                                                        case ((not (K =:= nil orelse K =:= [])) andalso (K >= 1) andalso (K =< 63)) of
                                                                                            true -> [1, (al_wrap((64 - R)) band 63), al_wrap((K - 1))];
                                                                                            false -> nil
                                                                                        end;
                                                                                    false ->
                                                                                        M_1 = xa_be_a64_bitmask_match_loop(InvU, 0),
                                                                                        R0 = al_car(M_1),
                                                                                        K0 = xa_be_a64_count_ones_u64(al_cdr(M_1), 0),
                                                                                        case ((not (K0 =:= nil orelse K0 =:= [])) andalso (K0 >= 1) andalso (K0 =< 63)) of
                                                                                            true ->
                                                                                                K_1 = al_wrap((64 - K0)),
                                                                                                R_1 = al_mod(al_wrap((R0 + K0)), 64),
                                                                                                [1, (al_wrap((64 - R_1)) band 63), al_wrap((K_1 - 1))];
                                                                                            false -> nil
                                                                                        end
                                                                                end,
                                                                                case (not (N1 =:= nil orelse N1 =:= [])) of
                                                                                    true -> N1;
                                                                                    false -> xa_be_a64_encode_bitmask_sub(U, [32, 16, 8, 4, 2])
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

%% Convert an N=1 bitmask opcode (`and-bm`/`orr-bm`/`eor-bm`/`tst-bm`) to its N=0 (`*-bm0`) variant.
xa_be_a64_bm0_op(BmOp) ->
    case BmOp of
        'and-bm' -> 'and-bm0';
        'orr-bm' -> 'orr-bm0';
        'eor-bm' -> 'eor-bm0';
        'tst-bm' -> 'tst-bm0';
        _ -> BmOp
    end.

%% Emit a single-instruction logical immediate when the mask encodes cleanly, else materialize via `tmp`.
xa_be_a64_emit_bitm_op_onto(BmOp, RrOp, Rd, Rn, Val, Tmp, Acc) ->
    Bm = xa_be_a64_encode_bitmask(Val),
    case (not (Bm =:= nil orelse Bm =:= [])) of
        true ->
            Op = case (al_nth(0, Bm) =:= 1) of
                true -> BmOp;
                false -> xa_be_a64_bm0_op(BmOp)
            end,
            al_cons([Op, Rd, Rn, al_nth(1, Bm), al_nth(2, Bm)], Acc);
        false ->
            _Th1 = Acc,
            _Th2 = xa_be_a64_emit_imm64_onto(Tmp, Val, _Th1),
            al_cons([RrOp, Rd, Rn, Tmp], _Th2)
    end.

%% Emit `rd = rn + off` using ADD/SUB imm12, shifted imm12 (<<12), 2-step 24-bit imm, or imm64 + ADD/ADD-EXT.
xa_be_a64_emit_add_off_onto(Rd, Rn, Off, Tmp, Acc) ->
    case (Off =:= 0) of
        true -> case (Rd =:= Rn) of
            true -> Acc;
            false -> al_cons(['mov-rr', Rd, Rn], Acc)
        end;
        false -> case ((Off > 0) andalso (Off =< 4095)) of
            true -> al_cons(['add-i', Rd, Rn, Off], Acc);
            false -> case ((Off < 0) andalso (Off >= -4095)) of
                true -> al_cons(['sub-i', Rd, Rn, (0 - Off)], Acc);
                false -> case ((Off > 0) andalso (Off =< 16773120) andalso (al_mod(Off, 4096) =:= 0)) of
                    true -> al_cons(['add-i12', Rd, Rn, al_div(Off, 4096)], Acc);
                    false -> case ((Off < 0) andalso (Off >= -16773120) andalso (al_mod((0 - Off), 4096) =:= 0)) of
                        true -> al_cons(['sub-i12', Rd, Rn, al_div((0 - Off), 4096)], Acc);
                        false -> case ((Off > 0) andalso (Off =< 16777215)) of
                            true -> Hi = al_div(Off, 4096),
                            Lo = (Off band 4095),
                            _Th1 = Acc,
                            _Th2 = al_cons(['add-i12', Rd, Rn, Hi], _Th1),
                            al_cons(['add-i', Rd, Rd, Lo], _Th2);
                            false -> case ((Off < 0) andalso (Off >= -16777215)) of
                                true -> A = (0 - Off),
                                Hi_1 = al_div(A, 4096),
                                Lo_1 = (A band 4095),
                                _Th1_1 = Acc,
                                _Th2_1 = al_cons(['sub-i12', Rd, Rn, Hi_1], _Th1_1),
                                al_cons(['sub-i', Rd, Rd, Lo_1], _Th2_1);
                                false -> Treg = case ((Rd =:= Rn) orelse (Rd =:= 31)) of
                                    true -> Tmp;
                                    false -> Rd
                                end,
                                _Th1_2 = Acc,
                                _Th2_2 = xa_be_a64_emit_imm64_onto(Treg, Off, _Th1_2),
                                al_cons([
    case ((Rd =:= 31) orelse (Rn =:= 31)) of
        true -> 'add-ext';
        false -> 'add-r'
    end,
    Rd,
    Rn,
    Treg
], _Th2_2)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Smart load/store with arbitrary offset:
%% `width-kind`: 'x 'w 'sw 'h 'sh 'b 'sb 'd 's 'q
%% Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its unscaled LDUR* mnemonic.
xa_be_a64_ld_unscaled_op(Wk) ->
    case Wk of
        x -> 'ldur-x';
        w -> 'ldur-w';
        sw -> 'ldursw-x';
        h -> 'ldur-h';
        sh -> 'ldursh-x';
        b -> 'ldur-b';
        sb -> 'ldursb-x';
        d -> 'ldur-d';
        s -> 'ldur-s';
        q -> 'ldur-q';
        _ -> 'ldur-x'
    end.

%% Map a width-kind symbol (`x/w/h/b/d/s/q`) to its unscaled STUR* mnemonic.
xa_be_a64_st_unscaled_op(Wk) ->
    case Wk of
        x -> 'stur-x';
        w -> 'stur-w';
        h -> 'stur-h';
        b -> 'stur-b';
        d -> 'stur-d';
        s -> 'stur-s';
        q -> 'stur-q';
        _ -> 'stur-x'
    end.

%% Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its scaled unsigned-offset LDR* mnemonic.
xa_be_a64_ld_scaled_op(Wk) ->
    case Wk of
        x -> 'ldr-x';
        w -> 'ldr-w';
        sw -> 'ldrsw-x';
        h -> 'ldr-h';
        sh -> 'ldrsh-x';
        b -> 'ldr-b';
        sb -> 'ldrsb-x';
        d -> 'ldr-d';
        s -> 'ldr-s';
        q -> 'ldr-q';
        _ -> 'ldr-x'
    end.

%% Map a width-kind symbol (`x/w/h/b/d/s/q`) to its scaled unsigned-offset STR* mnemonic.
xa_be_a64_st_scaled_op(Wk) ->
    case Wk of
        x -> 'str-x';
        w -> 'str-w';
        h -> 'str-h';
        b -> 'str-b';
        d -> 'str-d';
        s -> 'str-s';
        q -> 'str-q';
        _ -> 'str-x'
    end.

%% Return the natural byte alignment/scale (1, 2, 4, 8, or 16) for a load/store width-kind.
xa_be_a64_wk_scale(Wk) ->
    case Wk of
        AlCase_1 when AlCase_1 =:= x; AlCase_1 =:= d -> 8;
        AlCase_2 when AlCase_2 =:= w; AlCase_2 =:= sw; AlCase_2 =:= s -> 4;
        AlCase_3 when AlCase_3 =:= h; AlCase_3 =:= sh -> 2;
        AlCase_4 when AlCase_4 =:= b; AlCase_4 =:= sb -> 1;
        q -> 16;
        _ -> 8
    end.

%% Test whether an offset fits directly in either LDUR/STUR simm9 [-256, 255] or scaled imm12.
xa_be_a64_off_direct_p(Off, Scale) ->
    (((Off >= -256) andalso (Off =< 255)) orelse
        ((Off >= 0) andalso (Off =< (4095 * Scale)) andalso (al_mod(Off, Scale) =:= 0))).

%% Emit a load from `[rn + off]` using LDUR/LDR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + LDR.
xa_be_a64_emit_load_off_onto(Wk, Rt, Rn, Off, TmpHint, Acc) ->
    Scale = xa_be_a64_wk_scale(Wk),
    case ((Off >= -256) andalso (Off =< 255)) of
        true -> al_cons([xa_be_a64_ld_unscaled_op(Wk), Rt, Rn, Off], Acc);
        false -> case ((Off >= 0) andalso (Off =< (4095 * Scale)) andalso (al_mod(Off, Scale) =:= 0)) of
            true -> al_cons([xa_be_a64_ld_scaled_op(Wk), Rt, Rn, Off], Acc);
            false -> IsFp = ((Wk =:= d) orelse (Wk =:= s) orelse (Wk =:= q)),
            Areg = case (not al_truthy(IsFp)) of
                true -> case ((Rt >= 0) andalso (Rt =< 30) andalso (not (Rt =:= Rn))) of
                    true -> Rt;
                    false -> TmpHint
                end;
                false -> TmpHint
            end,
            case ((Off > 0) andalso (Off =< 16777215)) of
                true -> Hi = al_div(Off, 4096),
                Lo = (Off band 4095),
                case (al_mod(Lo, Scale) =:= 0) of
                    true -> _Th1 = Acc,
                    _Th2 = al_cons(['add-i12', Areg, Rn, Hi], _Th1),
                    al_cons([xa_be_a64_ld_scaled_op(Wk), Rt, Areg, Lo], _Th2);
                    false -> case (Lo =< 255) of
                        true -> _Th1_1 = Acc,
                        _Th2_1 = al_cons(['add-i12', Areg, Rn, Hi], _Th1_1),
                        al_cons([xa_be_a64_ld_unscaled_op(Wk), Rt, Areg, Lo], _Th2_1);
                        false -> Acc1 = xa_be_a64_emit_add_off_onto(
                            Areg,
                            Rn,
                            Off,
                            case (Areg =:= 17) of
                                true -> 16;
                                false -> 17
                            end,
                            Acc
                        ),
                        al_cons([xa_be_a64_ld_scaled_op(Wk), Rt, Areg, 0], Acc1)
                    end
                end;
                false -> case ((Off < -256) andalso
                    (Off >= -16777215) andalso
                    (al_div((0 - Off), 4096) > 0) andalso
                    (((0 - Off) band 4095) =< 256)) of
                    true -> A = (0 - Off),
                    Hi_1 = al_div(A, 4096),
                    Lo_1 = (A band 4095),
                    _Th1_2 = Acc,
                    _Th2_2 = al_cons(['sub-i12', Areg, Rn, Hi_1], _Th1_2),
                    al_cons([xa_be_a64_ld_unscaled_op(Wk), Rt, Areg, al_wrap((0 - Lo_1))], _Th2_2);
                    false -> Acc1_1 = xa_be_a64_emit_add_off_onto(
                        Areg,
                        Rn,
                        Off,
                        case (Areg =:= 17) of
                            true -> 16;
                            false -> 17
                        end,
                        Acc
                    ),
                    al_cons([xa_be_a64_ld_scaled_op(Wk), Rt, Areg, 0], Acc1_1)
                end
            end
        end
    end.

%% Emit a store to `[rn + off]` using STUR/STR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + STR
%% (preserving live `rt`/`rn` and adjusting `off` by +16 if an emergency stack push is needed when `rn == sp`).
xa_be_a64_emit_store_off_onto(Wk, Rt, Rn, Off, TmpHint, Acc) ->
    Scale = xa_be_a64_wk_scale(Wk),
    case ((Off >= -256) andalso (Off =< 255)) of
        true -> al_cons([xa_be_a64_st_unscaled_op(Wk), Rt, Rn, Off], Acc);
        false -> case ((Off >= 0) andalso (Off =< (4095 * Scale)) andalso (al_mod(Off, Scale) =:= 0)) of
            true -> al_cons([xa_be_a64_st_scaled_op(Wk), Rt, Rn, Off], Acc);
            false -> IsFp = ((Wk =:= d) orelse (Wk =:= s) orelse (Wk =:= q)),
            Cand = case ((not al_truthy(IsFp)) andalso (TmpHint =:= Rt)) of
                true ->
                    case (TmpHint =:= 17) of
                        true -> 16;
                        false -> 17
                    end;
                false -> TmpHint
            end,
            Areg = case (Cand =:= Rn) of
                true ->
                    case (Cand =:= 17) of
                        true -> 16;
                        false -> 17
                    end;
                false -> Cand
            end,
            case (((not al_truthy(IsFp)) andalso (Areg =:= Rt)) orelse (Areg =:= Rn)) of
                true -> Sreg = case ((not (Rt =:= 15)) andalso (not (Rn =:= 15))) of
                    true -> 15;
                    false -> case ((not (Rt =:= 14)) andalso (not (Rn =:= 14))) of
                        true -> 14;
                        false -> 13
                    end
                end,
                _Th1 = Acc,
                _Th2 = al_cons(['sub-i', 31, 31, 16], _Th1),
                _Th3 = al_cons(['str-x', Sreg, 31, 0], _Th2),
                _Th4 = xa_be_a64_emit_add_off_onto(
                    Sreg,
                    Rn,
                    case (Rn =:= 31) of
                        true -> al_wrap((Off + 16));
                        false -> Off
                    end,
                    Sreg,
                    _Th3
                ),
                _Th5 = al_cons([xa_be_a64_st_scaled_op(Wk), Rt, Sreg, 0], _Th4),
                _Th6 = al_cons(['ldr-x', Sreg, 31, 0], _Th5),
                al_cons(['add-i', 31, 31, 16], _Th6);
                false -> case ((Off > 0) andalso (Off =< 16777215)) of
                    true -> Hi = al_div(Off, 4096),
                    Lo = (Off band 4095),
                    case (al_mod(Lo, Scale) =:= 0) of
                        true -> _Th1_1 = Acc,
                        _Th2_1 = al_cons(['add-i12', Areg, Rn, Hi], _Th1_1),
                        al_cons([xa_be_a64_st_scaled_op(Wk), Rt, Areg, Lo], _Th2_1);
                        false -> case (Lo =< 255) of
                            true -> _Th1_2 = Acc,
                            _Th2_2 = al_cons(['add-i12', Areg, Rn, Hi], _Th1_2),
                            al_cons([xa_be_a64_st_unscaled_op(Wk), Rt, Areg, Lo], _Th2_2);
                            false -> Acc1 = xa_be_a64_emit_add_off_onto(
                                Areg,
                                Rn,
                                Off,
                                case (Areg =:= 17) of
                                    true -> 16;
                                    false -> 17
                                end,
                                Acc
                            ),
                            al_cons([xa_be_a64_st_scaled_op(Wk), Rt, Areg, 0], Acc1)
                        end
                    end;
                    false -> case ((Off < -256) andalso
                        (Off >= -16777215) andalso
                        (al_div((0 - Off), 4096) > 0) andalso
                        (((0 - Off) band 4095) =< 256)) of
                        true -> A = (0 - Off),
                        Hi_1 = al_div(A, 4096),
                        Lo_1 = (A band 4095),
                        _Th1_3 = Acc,
                        _Th2_3 = al_cons(['sub-i12', Areg, Rn, Hi_1], _Th1_3),
                        al_cons([xa_be_a64_st_unscaled_op(Wk), Rt, Areg, al_wrap((0 - Lo_1))], _Th2_3);
                        false -> Acc1_1 = xa_be_a64_emit_add_off_onto(
                            Areg,
                            Rn,
                            Off,
                            case (Areg =:= 17) of
                                true -> 16;
                                false -> 17
                            end,
                            Acc
                        ),
                        al_cons([xa_be_a64_st_scaled_op(Wk), Rt, Areg, 0], Acc1_1)
                    end
                end
            end
        end
    end.

%% Compute the byte padding needed to advance `pos` to the next multiple of power-of-2 `align` (or general `align`).
xa_be_a64_align_pad(Pos, Align) ->
    Rem = case ((Align band al_wrap((Align - 1))) =:= 0) of
        true -> (Pos band al_wrap((Align - 1)));
        false -> al_mod(Pos, Align)
    end,
    case (Rem =:= 0) of
        true -> 0;
        false -> al_wrap((Align - Rem))
    end.

%% Test whether an assembler form is a data/directive item rather than an executable instruction.
xa_be_a64_data_form_p(Op) ->
    ((Op =:= lbl) orelse
        (Op =:= align8) orelse
        (Op =:= align16) orelse
        (Op =:= align32) orelse
        (Op =:= u64) orelse
        (Op =:= 'u64-lbl') orelse
        (Op =:= addr) orelse
        (Op =:= bytes) orelse
        (Op =:= zeros)).

%% Push `n` AArch64 `nop` (`0xd503201f`) 4-byte chunks onto `acc` (in reverse order).
% local
xa_be_a64_push_nops_enc(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_be_a64_push_nops_enc(al_wrap((N - 1)), al_cons(xa_pk_u32(3573751839), Acc))
    end.

%% Bind queued label names to a virtual address and code/data flag, rejecting duplicate definitions.
xa_be_a64_bind_pending(Pending, Vaddr, CodeP, Lbls) ->
    case (Pending =:= nil orelse Pending =:= []) of
        true -> Lbls;
        false ->
            Nm = al_car(Pending),
            case maps:is_key(Nm, Lbls) of
                true -> error(("Duplicate AArch64 label: " ++ al_str(Nm)));
                false -> xa_be_a64_bind_pending(al_cdr(Pending), Vaddr, CodeP, al_put(Lbls, Nm, al_cons(Vaddr, CodeP)))
            end
    end.

%% Return the encoded byte length of one AArch64 instruction, far-branch pair (8B), or data directive.
xa_be_a64_form_size(Form, Pos) ->
    Op = al_car(Form),
    case Op of
        lbl -> 0;
        align8 -> xa_be_a64_align_pad(Pos, 8);
        align16 -> xa_be_a64_align_pad(Pos, 16);
        align32 -> xa_be_a64_align_pad(Pos, 32);
        AlCase_1 when AlCase_1 =:= u64; AlCase_1 =:= 'u64-lbl'; AlCase_1 =:= addr -> 8;
        bytes -> al_len(al_nth(1, Form));
        zeros -> Cnt = al_nth(1, Form),
        case (Cnt > 0) of
            true -> Cnt;
            false -> 0
        end;
        AlCase_2 when AlCase_2 =:= 'adr-lbl'; AlCase_2 =:= 'adr-lbl-add'; AlCase_2 =:= 'adr-ldr-x'; AlCase_2 =:= 'adr-str-x'; AlCase_2 =:= 'adrp-lbl'; AlCase_2 =:= 'adrp-add-lbl'; AlCase_2 =:= 'adrp-ldr-lbl'; AlCase_2 =:= 'adrp-str-lbl'; AlCase_2 =:= 'adr-ldr-w'; AlCase_2 =:= 'adr-ldr-h'; AlCase_2 =:= 'adr-ldr-b'; AlCase_2 =:= 'adr-str-w'; AlCase_2 =:= 'adr-str-h'; AlCase_2 =:= 'adr-str-b'; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= 'tbnz-far' -> 8;
        'qs-chk' -> 12;
        _ -> 4
    end.

%% Pass-1 layout walk assigning virtual addresses to all labels and checking 4-byte instruction alignment.
xa_be_a64_layout_loop(Forms, Pos, Vbase, Pending, Lbls) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            al_cons(Pos, case (Pending =:= nil orelse Pending =:= []) of
    true -> Lbls;
    false -> xa_be_a64_bind_pending(Pending, (Vbase + Pos), nil, Lbls)
end);
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            case Op of
                lbl -> xa_be_a64_layout_loop(al_cdr(Forms), Pos, Vbase, al_cons(al_car(al_cdr(Form)), Pending), Lbls);
                AlCase_1 when AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32 -> Pad = xa_be_a64_align_pad(
                    Pos,
                    case (Op =:= align32) of
                        true -> 32;
                        false -> case (Op =:= align16) of
                            true -> 16;
                            false -> 8
                        end
                    end
                ),
                xa_be_a64_layout_loop(al_cdr(Forms), al_wrap((Pos + Pad)), Vbase, Pending, Lbls);
                AlCase_2 when AlCase_2 =:= u64; AlCase_2 =:= 'u64-lbl'; AlCase_2 =:= addr; AlCase_2 =:= bytes; AlCase_2 =:= zeros -> Sz = xa_be_a64_form_size(Form, Pos),
                xa_be_a64_layout_loop(
                    al_cdr(Forms),
                    al_wrap((Pos + Sz)),
                    Vbase,
                    nil,
                    case (Pending =:= nil orelse Pending =:= []) of
                        true -> Lbls;
                        false -> xa_be_a64_bind_pending(Pending, (Vbase + Pos), nil, Lbls)
                    end
                );
                _ -> case (not ((Pos band 3) =:= 0)) of
                    true -> error(("Unaligned AArch64 instruction at " ++ al_str(Pos)));
                    false ->
                        Sz_1 = case Op of
                            AlCase_3 when AlCase_3 =:= 'adr-lbl'; AlCase_3 =:= 'adr-lbl-add'; AlCase_3 =:= 'adr-ldr-x'; AlCase_3 =:= 'adr-str-x'; AlCase_3 =:= 'adrp-lbl'; AlCase_3 =:= 'adrp-add-lbl'; AlCase_3 =:= 'adrp-ldr-lbl'; AlCase_3 =:= 'adrp-str-lbl'; AlCase_3 =:= 'adr-ldr-w'; AlCase_3 =:= 'adr-ldr-h'; AlCase_3 =:= 'adr-ldr-b'; AlCase_3 =:= 'adr-str-w'; AlCase_3 =:= 'adr-str-h'; AlCase_3 =:= 'adr-str-b'; AlCase_3 =:= 'bcond-far'; AlCase_3 =:= 'cbz-far'; AlCase_3 =:= 'cbnz-far'; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= 'tbnz-far' -> 8;
                            _ -> 4
                        end,
                        xa_be_a64_layout_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + Sz_1)),
                            Vbase,
                            nil,
                            case (Pending =:= nil orelse Pending =:= []) of
                                true -> Lbls;
                                false -> xa_be_a64_bind_pending(Pending, (Vbase + Pos), true, Lbls)
                            end
                        )
                end
            end
    end.

%% Rewrite out-of-range conditional branches (`bcond`/`cbz`/`cbnz` > ±1 MiB, `tbz`/`tbnz` > ±32 KiB) to `*-far`.
xa_be_a64_widen_bcond_loop(Forms, Pos, Vbase, Lbls, Changed, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Changed, lists:reverse(Acc));
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            Sz = xa_be_a64_form_size(Form, Pos),
            case ((Op =:= bcond) orelse (Op =:= cbz) orelse (Op =:= cbnz)) of
                true -> Tgt = xa_be_a64_lookup_lbl(al_nth(2, Form), Lbls, true),
                Delta = (Tgt - (Vbase + Pos)),
                case ((Delta < -1048576) orelse (Delta >= 1048576)) of
                    true ->
                        FarOp = case Op of
                            bcond -> 'bcond-far';
                            cbz -> 'cbz-far';
                            _ -> 'cbnz-far'
                        end,
                        xa_be_a64_widen_bcond_loop(
                            al_cdr(Forms),
                            (Pos + Sz),
                            Vbase,
                            Lbls,
                            true,
                            al_cons([FarOp, al_nth(1, Form), al_nth(2, Form)], Acc)
                        );
                    false -> xa_be_a64_widen_bcond_loop(al_cdr(Forms), (Pos + Sz), Vbase, Lbls, Changed, al_cons(Form, Acc))
                end;
                false -> case ((Op =:= tbz) orelse (Op =:= tbnz)) of
                    true -> Tgt_1 = xa_be_a64_lookup_lbl(al_nth(3, Form), Lbls, true),
                    Delta_1 = (Tgt_1 - (Vbase + Pos)),
                    case ((Delta_1 < -32768) orelse (Delta_1 >= 32768)) of
                        true ->
                            FarOp_1 = case (Op =:= tbz) of
                                true -> 'tbz-far';
                                false -> 'tbnz-far'
                            end,
                            xa_be_a64_widen_bcond_loop(
                                al_cdr(Forms),
                                (Pos + Sz),
                                Vbase,
                                Lbls,
                                true,
                                al_cons([FarOp_1, al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)], Acc)
                            );
                        false -> xa_be_a64_widen_bcond_loop(al_cdr(Forms), (Pos + Sz), Vbase, Lbls, Changed, al_cons(Form, Acc))
                    end;
                    false -> xa_be_a64_widen_bcond_loop(al_cdr(Forms), (Pos + Sz), Vbase, Lbls, Changed, al_cons(Form, Acc))
                end
            end
    end.

%% Fast check for any `tbz`/`tbnz` exceeding ±32 KiB when total code span is between 32 KiB and 1 MiB.
xa_be_a64_has_oob_tbz_p(Forms, Pos, Vbase, Lbls) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            Sz = xa_be_a64_form_size(Form, Pos),
            case (((Op =:= tbz) orelse (Op =:= tbnz)) andalso
                al_truthy(begin
                    Delta = (xa_be_a64_lookup_lbl(al_nth(3, Form), Lbls, true) - (Vbase + Pos)),
                    ((Delta < -32768) orelse (Delta >= 32768))
                end)) of
                true -> true;
                false -> xa_be_a64_has_oob_tbz_p(al_cdr(Forms), (Pos + Sz), Vbase, Lbls)
            end
    end.

%% Iterate layout and conditional-branch widening until all branch displacements fit their instruction ranges.
xa_be_a64_layout_code_fixpoint(Forms, StartPos, Vbase) ->
    Lay = xa_be_a64_layout_loop(Forms, StartPos, Vbase, nil, #{}),
    Span = (al_car(Lay) - StartPos),
    case (Span < 32768) of
        true -> [al_car(Lay), al_cdr(Lay), Forms];
        false -> case ((Span < 1048576) andalso
            (not al_truthy(xa_be_a64_has_oob_tbz_p(Forms, StartPos, Vbase, al_cdr(Lay))))) of
            true -> [al_car(Lay), al_cdr(Lay), Forms];
            false -> Wr = xa_be_a64_widen_bcond_loop(Forms, StartPos, Vbase, al_cdr(Lay), nil, nil),
            case al_truthy(al_car(Wr)) of
                true -> xa_be_a64_layout_code_fixpoint(al_cdr(Wr), StartPos, Vbase);
                false -> [al_car(Lay), al_cdr(Lay), Forms]
            end
        end
    end.

%% Pass-2 encoder converting laid-out code (`code-p = t`) or data (`code-p = nil`) forms into little-endian chunks.
%% Emits AArch64 `nop` (`0xd503201f`) padding for `align32` in code, and zero bytes in data.
xa_be_a64_encode_loop_ex(Forms, Pos, Vbase, Lbls, CodeP, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            case Op of
                lbl -> xa_be_a64_encode_loop_ex(al_cdr(Forms), Pos, Vbase, Lbls, CodeP, Acc);
                AlCase_1 when AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32 -> Pad = xa_be_a64_align_pad(
                    Pos,
                    case (Op =:= align32) of
                        true -> 32;
                        false -> case (Op =:= align16) of
                            true -> 16;
                            false -> 8
                        end
                    end
                ),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + Pad),
                    Vbase,
                    Lbls,
                    CodeP,
                    case (al_truthy(CodeP) andalso (Op =:= align32) andalso ((Pad band 3) =:= 0)) of
                        true -> xa_be_a64_push_nops_enc((Pad bsr 2), Acc);
                        false -> xa_push_zeros_raw(Pad, Acc)
                    end
                );
                zeros -> Cnt = al_nth(1, Form),
                case (Cnt > 0) of
                    true ->
                        xa_be_a64_encode_loop_ex(
                            al_cdr(Forms),
                            (Pos + Cnt),
                            Vbase,
                            Lbls,
                            CodeP,
                            xa_push_zeros_raw(Cnt, Acc)
                        );
                    false -> xa_be_a64_encode_loop_ex(al_cdr(Forms), Pos, Vbase, Lbls, CodeP, Acc)
                end;
                bytes -> S = al_nth(1, Form),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + al_len(S)),
                    Vbase,
                    Lbls,
                    CodeP,
                    xa_push_ascii_raw(S, Acc)
                );
                u64 -> xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    xa_push_u64_raw(al_nth(1, Form), Acc)
                );
                AlCase_2 when AlCase_2 =:= 'u64-lbl'; AlCase_2 =:= addr -> Tgt = xa_be_a64_lookup_lbl(al_nth(1, Form), Lbls, nil),
                Addend = case (xa_list_len(Form) >= 3) of
                    true -> al_nth(2, Form);
                    false -> 0
                end,
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    xa_push_u64_raw((Tgt + Addend), Acc)
                );
                'adr-lbl' -> Ws = xa_be_a64_adrp_words(al_nth(1, Form), al_nth(2, Form), (Vbase + Pos), Lbls),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    [xa_pk_u32(al_cdr(Ws)) | al_cons(xa_pk_u32(al_car(Ws)), Acc)]
                );
                'adr-lbl-add' -> Ws_1 = xa_be_a64_adrp_add_words(al_nth(1, Form), al_nth(2, Form), al_nth(3, Form), (Vbase + Pos), Lbls),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    [xa_pk_u32(al_cdr(Ws_1)) | al_cons(xa_pk_u32(al_car(Ws_1)), Acc)]
                );
                'adr-ldr-x' -> Ws_2 = xa_be_a64_adrp_ldr_words(al_nth(1, Form), al_nth(2, Form), (Vbase + Pos), Lbls),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    [xa_pk_u32(al_cdr(Ws_2)) | al_cons(xa_pk_u32(al_car(Ws_2)), Acc)]
                );
                'adr-str-x' -> Ws_3 = xa_be_a64_adrp_str_words(al_nth(1, Form), al_nth(2, Form), al_nth(3, Form), (Vbase + Pos), Lbls),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    [xa_pk_u32(al_cdr(Ws_3)) | al_cons(xa_pk_u32(al_car(Ws_3)), Acc)]
                );
                'bcond-far' -> Ws_4 = xa_be_a64_bcond_far_words(al_nth(1, Form), al_nth(2, Form), (Vbase + Pos), Lbls),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    [xa_pk_u32(al_cdr(Ws_4)) | al_cons(xa_pk_u32(al_car(Ws_4)), Acc)]
                );
                AlCase_3 when AlCase_3 =:= 'cbz-far'; AlCase_3 =:= 'cbnz-far' -> Ws_5 = xa_be_a64_cbz_far_words((Op =:= 'cbnz-far'), al_nth(1, Form), al_nth(2, Form), (Vbase + Pos), Lbls),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    [xa_pk_u32(al_cdr(Ws_5)) | al_cons(xa_pk_u32(al_car(Ws_5)), Acc)]
                );
                AlCase_4 when AlCase_4 =:= 'tbz-far'; AlCase_4 =:= 'tbnz-far' -> Ws_6 = xa_be_a64_tbz_far_words(
                    (Op =:= 'tbnz-far'),
                    al_nth(1, Form),
                    al_nth(2, Form),
                    al_nth(3, Form),
                    (Vbase + Pos),
                    Lbls
                ),
                xa_be_a64_encode_loop_ex(
                    al_cdr(Forms),
                    (Pos + 8),
                    Vbase,
                    Lbls,
                    CodeP,
                    [xa_pk_u32(al_cdr(Ws_6)) | al_cons(xa_pk_u32(al_car(Ws_6)), Acc)]
                );
                _ -> W = xa_be_a64_inst_word(Form, (Vbase + Pos), Lbls),
                xa_be_a64_encode_loop_ex(al_cdr(Forms), (Pos + 4), Vbase, Lbls, CodeP, al_cons(xa_pk_u32(W), Acc))
            end
    end.

%% Pass-2 code encoder converting laid-out code forms into packed little-endian byte chunks.
xa_be_a64_encode_loop(Forms, Pos, Vbase, Lbls, Acc) ->
    xa_be_a64_encode_loop_ex(Forms, Pos, Vbase, Lbls, true, Acc).

%% Emit the 64-byte ELF64 executable header for Linux AArch64 (`e_machine = EM_AARCH64 = 183`).
xa_be_a64_push_ehdr(Entry, Phnum, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(xa_pk4(127, 69, 76, 70), _Th1),
    _Th3 = al_cons(xa_pk4(2, 1, 1, 0), _Th2),
    _Th4 = al_cons(-8, _Th3),
    _Th5 = al_cons(xa_pk4(2, 0, 183, 0), _Th4),
    _Th6 = al_cons(xa_pk4(1, 0, 0, 0), _Th5),
    _Th7 = xa_push_u64_raw(Entry, _Th6),
    _Th8 = xa_push_u64_raw(64, _Th7),
    _Th9 = al_cons(-12, _Th8),
    _Th10 = al_cons(xa_pk4(64, 0, 56, 0), _Th9),
    _Th11 = al_cons(xa_pk_u32(Phnum), _Th10),
    al_cons(-4, _Th11).

%% Emit one 56-byte `PT_LOAD` ELF64 program header describing an RX code or RW data+bss segment.
xa_be_a64_push_phdr(Flags, Off, Vaddr, Filesz, Memsz, Align, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(xa_pk_u32(1), _Th1),
    _Th3 = al_cons(xa_pk_u32(Flags), _Th2),
    _Th4 = xa_push_u64_raw(Off, _Th3),
    _Th5 = xa_push_u64_raw(Vaddr, _Th4),
    _Th6 = xa_push_u64_raw(Vaddr, _Th5),
    _Th7 = xa_push_u64_raw(Filesz, _Th6),
    _Th8 = xa_push_u64_raw(Memsz, _Th7),
    xa_push_u64_raw(Align, _Th8).

%% File offset and virtual address of the RW data segment behind `code-end` code bytes, as (offset . vaddr). The
%% offset is only 16-byte aligned, so no zero padding fills the file up to a 64 KiB boundary; the address keeps
%% it congruent modulo the 64 KiB maximum page size and starts past the code segment's last 64 KiB page, so
%% 4/16/64 KiB page kernels and qemu-aarch64 map the two segments without overlap.
% -spec xa_be_a64_data_seg_layout(integer(), integer()) -> any().
xa_be_a64_data_seg_layout(CodeEnd, Vbase) ->
    Off = xa_be_a64_align_up(CodeEnd, 16),
    al_cons(Off, ((Vbase + xa_be_a64_align_up(CodeEnd, 65536)) + (Off band 65535))).

%% Two-segment static Linux AArch64 ELF64 writer:
%% Segment 0 (RX): ELF header + 2 Phdrs (176B) + 16B zero pad (32B aligned, 0x4000c0) + code-forms
%% Segment 1 (RW): data-forms + bss, unpadded in the file and 64 KiB page-congruent in memory
xa_be_a64_emit_elf(CodeForms, DataForms, BssSize) ->
    Vbase = 4194304,
    CodeOff = xa_elf_code_off(),
    Cinfo = xa_be_a64_layout_code_fixpoint(CodeForms, CodeOff, Vbase),
    CodeEnd = al_nth(0, Cinfo),
    Tbl1 = al_nth(1, Cinfo),
    Wcode = al_nth(2, Cinfo),
    Dseg = xa_be_a64_data_seg_layout(CodeEnd, Vbase),
    DataOff = al_car(Dseg),
    DataVaddr = al_cdr(Dseg),
    Dlay = xa_be_a64_layout_loop(DataForms, 0, DataVaddr, nil, Tbl1),
    DataSz = al_car(Dlay),
    Tbl2 = al_cdr(Dlay),
    BssPad = xa_be_a64_align_pad(DataSz, 8),
    BssVaddr = ((DataVaddr + DataSz) + BssPad),
    Tbl3 = al_put(Tbl2, "xa_bss_base", [BssVaddr]),
    Entry = xa_be_a64_lookup_lbl("_start", Tbl3, true),
    Dmemsz = ((DataSz + BssPad) + BssSize),
    R0 = xa_be_a64_push_ehdr(Entry, 2, nil),
    R1 = xa_be_a64_push_phdr(5, 0, Vbase, CodeEnd, CodeEnd, 65536, R0),
    R2 = xa_be_a64_push_phdr(6, DataOff, DataVaddr, DataSz, Dmemsz, 65536, R1),
    R2p = xa_push_zeros_raw(xa_elf_hdr_pad(CodeOff, 176), R2),
    R3 = xa_be_a64_encode_loop(Wcode, CodeOff, Vbase, Tbl3, R2p),
    Gap = (DataOff - CodeEnd),
    R4 = xa_push_zeros_raw(Gap, R3),
    R5 = xa_be_a64_encode_loop_ex(DataForms, 0, DataVaddr, Tbl3, nil, R4),
    TotBytes = (DataOff + DataSz),
    al_cons(TotBytes, lists:reverse(R5)).

%% Push one packed instruction word onto the reversed chunk list shared with the x86-64 encoder.
% local
xa_be_a64_obj_push_u32(W, Acc) ->
    al_cons(xa_pk_u32(W), Acc).

%% Keep the existing modulo-2^64 encoding of arbitrary integer data words.
% local
xa_be_a64_obj_push_u64(V, Acc) ->
    U = case (V < 0) of
        true -> (V + 18446744073709551616);
        false -> V
    end,
    Lo = al_mod(U, 4294967296),
    Hi = al_mod(al_div(U, 4294967296), 4294967296),
    xa_be_a64_obj_push_u32(Hi, xa_be_a64_obj_push_u32(Lo, Acc)).

%% Query an option from an opts map or alist, returning `default` when absent.
xa_be_a64_obj_opt(Opts, Key, Default) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> Default;
        false -> case (is_list(Opts) andalso Opts =/= []) of
            true -> H = al_car(Opts),
            case ((is_list(H) andalso H =/= []) andalso
                ((al_car(H) =:= Key) orelse (al_str(al_car(H)) =:= al_str(Key)))) of
                true -> al_cdr(H);
                false -> xa_be_a64_obj_opt(al_cdr(Opts), Key, Default)
            end;
            false -> V = maps:get(Key, Opts, nil),
            case (V =:= nil orelse V =:= []) of
                true -> Default;
                false -> V
            end
        end
    end.

%% Build a name -> t membership map from a list of external symbol name strings.
xa_be_a64_obj_ext_set(Exts, M) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> M;
        false -> xa_be_a64_obj_ext_set(al_cdr(Exts), al_put(M, al_car(Exts), true))
    end.

%% Build a name -> offset map for extra .bss labels supplied via opts.
xa_be_a64_obj_bss_map(Pairs, M) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> M;
        false ->
            P = al_car(Pairs),
            xa_be_a64_obj_bss_map(al_cdr(Pairs), al_put(M, al_car(P), al_cdr(P)))
    end.

%% Classify a symbolic relocation target into its section/binding kind (text, data, bss, or ext).
xa_be_a64_obj_sym_kind(Name, TextLbls, DataLbls, BssLbls, ExtSet) ->
    case ((not (TextLbls =:= nil orelse TextLbls =:= [])) andalso maps:is_key(Name, TextLbls)) of
        true -> text;
        false -> case ((not (DataLbls =:= nil orelse DataLbls =:= [])) andalso maps:is_key(Name, DataLbls)) of
            true -> data;
            false -> case ((not (BssLbls =:= nil orelse BssLbls =:= [])) andalso maps:is_key(Name, BssLbls)) of
                true -> bss;
                false -> case ((not (ExtSet =:= nil orelse ExtSet =:= [])) andalso maps:is_key(Name, ExtSet)) of
                    true -> ext;
                    false -> error(("xa-be-a64-emit-obj-bundle: unresolved symbol: " ++ al_str(Name)))
                end
            end
        end
    end.

%% Select the AArch64 scaled LDR/STR base opcode and relocation kind for a bit width (8, 16, 32, or 64).
xa_be_a64_obj_ldst_info(IsStore, Width) ->
    case Width of
        64 -> al_cons(case al_truthy(IsStore) of
    true -> 4177526784;
    false -> 4181721088
end, 'a64-ldst64-lo12');
        32 -> al_cons(case al_truthy(IsStore) of
    true -> 3103784960;
    false -> 3107979264
end, 'a64-ldst32-lo12');
        16 -> al_cons(case al_truthy(IsStore) of
    true -> 2030043136;
    false -> 2034237440
end, 'a64-ldst16-lo12');
        8 -> al_cons(case al_truthy(IsStore) of
    true -> 956301312;
    false -> 960495616
end, 'a64-ldst8-lo12');
        _ -> error(("xa-be-a64-emit-obj-bundle: unsupported ldst width: " ++ al_str(Width)))
    end.

%% Collect ordered label definitions from a code or data form list into ObjBundle local-def records.
xa_be_a64_obj_collect_defs(Forms, Sec, Lbls, Kind, Seen, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Form = al_car(Forms),
            case ((is_list(Form) andalso Form =/= []) andalso (al_car(Form) =:= lbl)) of
                true ->
                    Nm = al_nth(1, Form),
                    case ((not is_list(Nm)) orelse maps:is_key(Nm, Seen)) of
                        true -> xa_be_a64_obj_collect_defs(al_cdr(Forms), Sec, Lbls, Kind, Seen, Acc);
                        false ->
                            Info = maps:get(Nm, Lbls, nil),
                            Off = case (is_list(Info) andalso Info =/= []) of
                                true -> al_car(Info);
                                false -> Info
                            end,
                            xa_be_a64_obj_collect_defs(
                                al_cdr(Forms),
                                Sec,
                                Lbls,
                                Kind,
                                al_put(Seen, Nm, true),
                                al_cons(xa_obj_mk_sym(Nm, Sec, Off, 0, Kind), Acc)
                            )
                    end;
                false -> xa_be_a64_obj_collect_defs(al_cdr(Forms), Sec, Lbls, Kind, Seen, Acc)
            end
    end.

%% Collect .bss local-def records from (name . off) pairs plus xa_bss_base.
xa_be_a64_obj_collect_bss_defs(Pairs, Seen, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pairs),
            Nm = al_car(P),
            Off = al_cdr(P),
            case maps:is_key(Nm, Seen) of
                true -> xa_be_a64_obj_collect_bss_defs(al_cdr(Pairs), Seen, Acc);
                false ->
                    xa_be_a64_obj_collect_bss_defs(
                        al_cdr(Pairs),
                        al_put(Seen, Nm, true),
                        al_cons(xa_obj_mk_sym(Nm, bss, Off, 0, obj), Acc)
                    )
            end
    end.

%% Resolve user-supplied global-defs entries (5-tuple, (c-name . lbl-name), or string) to ObjBundle sym records.
xa_be_a64_obj_resolve_globals(Gdefs, TextLbls, DataLbls, BssLbls, Acc) ->
    case (Gdefs =:= nil orelse Gdefs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            G = al_car(Gdefs),
            case ((is_list(G) andalso G =/= []) andalso
                (xa_list_len(G) >= 5) andalso
                is_number(xa_obj_sym_off(G))) of
                true -> xa_be_a64_obj_resolve_globals(al_cdr(Gdefs), TextLbls, DataLbls, BssLbls, al_cons(G, Acc));
                false -> Cname = case is_list(G) of
                    true -> G;
                    false -> case ((is_list(G) andalso G =/= []) andalso (xa_list_len(G) >= 5)) of
                        true -> xa_obj_sym_name(G);
                        false -> case (is_list(G) andalso G =/= []) of
                            true -> al_car(G);
                            false -> error("xa-be-a64-emit-obj-bundle: invalid global-def")
                        end
                    end
                end,
                Lname = case is_list(G) of
                    true -> G;
                    false -> case ((is_list(G) andalso G =/= []) andalso (xa_list_len(G) >= 5)) of
                        true -> case is_list(xa_obj_sym_off(G)) of
                            true -> xa_obj_sym_off(G);
                            false -> Cname
                        end;
                        false -> case (is_list(G) andalso G =/= []) of
                            true -> al_cdr(G);
                            false -> Cname
                        end
                    end
                end,
                Sym = case maps:is_key(Lname, TextLbls) of
                    true -> xa_obj_mk_sym(Cname, text, al_car(maps:get(Lname, TextLbls, nil)), 0, func);
                    false -> case maps:is_key(Lname, DataLbls) of
                        true -> xa_obj_mk_sym(Cname, data, al_car(maps:get(Lname, DataLbls, nil)), 0, obj);
                        false -> case maps:is_key(Lname, BssLbls) of
                            true -> xa_obj_mk_sym(Cname, bss, maps:get(Lname, BssLbls, nil), 0, obj);
                            false -> error(("xa-be-a64-emit-obj-bundle: global symbol not defined: " ++ al_str(Lname)))
                        end
                    end
                end,
                xa_be_a64_obj_resolve_globals(al_cdr(Gdefs), TextLbls, DataLbls, BssLbls, al_cons(Sym, Acc))
            end
    end.

%% Encode relocatable .text forms, resolving intra-.text branches directly and collecting relocations.
%% Compact 6-arg inner loop encoding relocatable .text forms using packed `oenv = (vec text-lbls data-lbls bss-lbls apple-p)`
%% and `ext-st = (cons ext-set exts-acc)` so loop state stays in registers on x86-64.
% local
xa_be_a64_obj_encode_code_loop(Forms, Pos, Oenv, BytesAcc, TrelsAcc, ExtSt) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [xa_obj_chunks_str(BytesAcc), lists:reverse(TrelsAcc), lists:reverse(al_cdr(ExtSt))];
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            TextLbls = al_at(Oenv, 0),
            case (al_truthy(al_at(Oenv, 3)) andalso (Op =:= svc)) of
                true -> error("Apple targets forbid raw Linux svc instruction");
                false ->
                    case Op of
                        lbl -> xa_be_a64_obj_encode_code_loop(al_cdr(Forms), Pos, Oenv, BytesAcc, TrelsAcc, ExtSt);
                        AlCase_1 when AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32 -> Pad = xa_be_a64_align_pad(
                            Pos,
                            case (Op =:= align32) of
                                true -> 32;
                                false -> case (Op =:= align16) of
                                    true -> 16;
                                    false -> 8
                                end
                            end
                        ),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + Pad)),
                            Oenv,
                            case ((Op =:= align32) andalso ((Pad band 3) =:= 0)) of
                                true -> xa_be_a64_push_nops_enc((Pad bsr 2), BytesAcc);
                                false -> xa_push_zeros_raw(Pad, BytesAcc)
                            end,
                            TrelsAcc,
                            ExtSt
                        );
                        zeros -> Cnt = al_car(al_cdr(Form)),
                        case (Cnt > 0) of
                            true ->
                                xa_be_a64_obj_encode_code_loop(
                                    al_cdr(Forms),
                                    al_wrap((Pos + Cnt)),
                                    Oenv,
                                    xa_push_zeros_raw(Cnt, BytesAcc),
                                    TrelsAcc,
                                    ExtSt
                                );
                            false -> xa_be_a64_obj_encode_code_loop(al_cdr(Forms), Pos, Oenv, BytesAcc, TrelsAcc, ExtSt)
                        end;
                        bytes -> S = al_car(al_cdr(Form)),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + al_len(S))),
                            Oenv,
                            xa_push_ascii_raw(S, BytesAcc),
                            TrelsAcc,
                            ExtSt
                        );
                        u64 -> xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            Oenv,
                            xa_be_a64_obj_push_u64(al_car(al_cdr(Form)), BytesAcc),
                            TrelsAcc,
                            ExtSt
                        );
                        AlCase_2 when AlCase_2 =:= bl; AlCase_2 =:= b -> Lbl = al_car(al_cdr(Form)),
                        case maps:is_key(Lbl, TextLbls) of
                            true ->
                                W = xa_be_a64_inst_word(Form, Pos, TextLbls),
                                xa_be_a64_obj_encode_code_loop(
                                    al_cdr(Forms),
                                    al_wrap((Pos + 4)),
                                    Oenv,
                                    xa_be_a64_obj_push_u32(W, BytesAcc),
                                    TrelsAcc,
                                    ExtSt
                                );
                            false ->
                                W_1 = case (Op =:= bl) of
                                    true -> 2483027968;
                                    false -> 335544320
                                end,
                                Rk = case (Op =:= bl) of
                                    true -> 'a64-call26';
                                    false -> 'a64-jump26'
                                end,
                                Tr = xa_obj_mk_treloc(Pos, Rk, ext, Lbl, 0, al_wrap((Pos + 4))),
                                ExtSet = al_car(ExtSt),
                                ExtsAcc = al_cdr(ExtSt),
                                ExtSt1 = case maps:is_key(Lbl, ExtSet) of
                                    true -> ExtSt;
                                    false -> [al_put(ExtSet, Lbl, true) | al_cons(Lbl, ExtsAcc)]
                                end,
                                xa_be_a64_obj_encode_code_loop(
                                    al_cdr(Forms),
                                    al_wrap((Pos + 4)),
                                    Oenv,
                                    xa_be_a64_obj_push_u32(W_1, BytesAcc),
                                    al_cons(Tr, TrelsAcc),
                                    ExtSt1
                                )
                        end;
                        AlCase_3 when AlCase_3 =:= 'adr-lbl'; AlCase_3 =:= 'adrp-lbl'; AlCase_3 =:= 'adr-lbl-add'; AlCase_3 =:= 'adrp-add-lbl' -> Rd = xa_be_a64_chk_reg31(al_car(al_cdr(Form)), "adrp rd"),
                        Lbl_1 = al_nth(2, Form),
                        Addend = case al_pairp(al_cdr(al_cdr(al_cdr(Form)))) of
                            true -> al_nth(3, Form);
                            false -> 0
                        end,
                        Sk = xa_be_a64_obj_sym_kind(Lbl_1, TextLbls, al_at(Oenv, 1), al_at(Oenv, 2), al_car(ExtSt)),
                        W0 = xa_be_a64_u32((2415919104 bor Rd)),
                        W1 = xa_be_a64_imm12_word(2432696320, Rd, Rd, 0),
                        Tr0 = xa_obj_mk_treloc(Pos, 'a64-adrp', Sk, Lbl_1, Addend, al_wrap((Pos + 4))),
                        Tr1 = xa_obj_mk_treloc(al_wrap((Pos + 4)), 'a64-add-lo12', Sk, Lbl_1, Addend, al_wrap((Pos + 8))),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            Oenv,
                            xa_be_a64_obj_push_u32(W1, xa_be_a64_obj_push_u32(W0, BytesAcc)),
                            [Tr1 | al_cons(Tr0, TrelsAcc)],
                            ExtSt
                        );
                        AlCase_4 when AlCase_4 =:= 'adr-ldr-x'; AlCase_4 =:= 'adr-ldr-w'; AlCase_4 =:= 'adr-ldr-h'; AlCase_4 =:= 'adr-ldr-b'; AlCase_4 =:= 'adrp-ldr-lbl' -> Rt = xa_be_a64_chk_reg31(al_car(al_cdr(Form)), "adrp-ldr rt"),
                        Lbl_2 = al_nth(2, Form),
                        Width = case (Op =:= 'adr-ldr-x') of
                            true -> 64;
                            false -> case (Op =:= 'adr-ldr-w') of
                                true -> 32;
                                false -> case (Op =:= 'adr-ldr-h') of
                                    true -> 16;
                                    false -> case (Op =:= 'adr-ldr-b') of
                                        true -> 8;
                                        false -> case al_pairp(al_cdr(al_cdr(al_cdr(Form)))) of
                                            true -> al_nth(3, Form);
                                            false -> 64
                                        end
                                    end
                                end
                            end
                        end,
                        Addend_1 = case ((Op =:= 'adrp-ldr-lbl') andalso (xa_list_len(Form) >= 5)) of
                            true -> al_nth(4, Form);
                            false -> 0
                        end,
                        Li = xa_be_a64_obj_ldst_info(nil, Width),
                        Sk_1 = xa_be_a64_obj_sym_kind(Lbl_2, TextLbls, al_at(Oenv, 1), al_at(Oenv, 2), al_car(ExtSt)),
                        W0_1 = xa_be_a64_u32((2415919104 bor Rt)),
                        W1_1 = xa_be_a64_ldst_scaled_word(al_car(Li), Rt, Rt, 0, (Width bsr 3)),
                        Tr0_1 = xa_obj_mk_treloc(Pos, 'a64-adrp', Sk_1, Lbl_2, Addend_1, al_wrap((Pos + 4))),
                        Tr1_1 = xa_obj_mk_treloc(al_wrap((Pos + 4)), al_cdr(Li), Sk_1, Lbl_2, Addend_1, al_wrap((Pos + 8))),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            Oenv,
                            xa_be_a64_obj_push_u32(W1_1, xa_be_a64_obj_push_u32(W0_1, BytesAcc)),
                            [Tr1_1 | al_cons(Tr0_1, TrelsAcc)],
                            ExtSt
                        );
                        AlCase_5 when AlCase_5 =:= 'adr-str-x'; AlCase_5 =:= 'adr-str-w'; AlCase_5 =:= 'adr-str-h'; AlCase_5 =:= 'adr-str-b'; AlCase_5 =:= 'adrp-str-lbl' -> Rt_1 = xa_be_a64_chk_reg31(al_car(al_cdr(Form)), "adrp-str rt"),
                        Rd_1 = xa_be_a64_chk_reg31(al_nth(2, Form), "adrp-str rd"),
                        Lbl_3 = al_nth(3, Form),
                        Width_1 = case (Op =:= 'adr-str-x') of
                            true -> 64;
                            false -> case (Op =:= 'adr-str-w') of
                                true -> 32;
                                false -> case (Op =:= 'adr-str-h') of
                                    true -> 16;
                                    false -> case (Op =:= 'adr-str-b') of
                                        true -> 8;
                                        false -> case (xa_list_len(Form) >= 5) of
                                            true -> al_nth(4, Form);
                                            false -> 64
                                        end
                                    end
                                end
                            end
                        end,
                        Addend_2 = case ((Op =:= 'adrp-str-lbl') andalso (xa_list_len(Form) >= 6)) of
                            true -> al_nth(5, Form);
                            false -> 0
                        end,
                        Li_1 = xa_be_a64_obj_ldst_info(true, Width_1),
                        Sk_2 = xa_be_a64_obj_sym_kind(Lbl_3, TextLbls, al_at(Oenv, 1), al_at(Oenv, 2), al_car(ExtSt)),
                        W0_2 = xa_be_a64_u32((2415919104 bor Rd_1)),
                        W1_2 = xa_be_a64_ldst_scaled_word(al_car(Li_1), Rt_1, Rd_1, 0, (Width_1 bsr 3)),
                        Tr0_2 = xa_obj_mk_treloc(Pos, 'a64-adrp', Sk_2, Lbl_3, Addend_2, al_wrap((Pos + 4))),
                        Tr1_2 = xa_obj_mk_treloc(al_wrap((Pos + 4)), al_cdr(Li_1), Sk_2, Lbl_3, Addend_2, al_wrap((Pos + 8))),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            Oenv,
                            xa_be_a64_obj_push_u32(W1_2, xa_be_a64_obj_push_u32(W0_2, BytesAcc)),
                            [Tr1_2 | al_cons(Tr0_2, TrelsAcc)],
                            ExtSt
                        );
                        'bcond-far' -> Ws = xa_be_a64_bcond_far_words(al_car(al_cdr(Form)), al_nth(2, Form), Pos, TextLbls),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            Oenv,
                            xa_be_a64_obj_push_u32(al_cdr(Ws), xa_be_a64_obj_push_u32(al_car(Ws), BytesAcc)),
                            TrelsAcc,
                            ExtSt
                        );
                        AlCase_6 when AlCase_6 =:= 'cbz-far'; AlCase_6 =:= 'cbnz-far' -> Ws_1 = xa_be_a64_cbz_far_words((Op =:= 'cbnz-far'), al_car(al_cdr(Form)), al_nth(2, Form), Pos, TextLbls),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            Oenv,
                            xa_be_a64_obj_push_u32(al_cdr(Ws_1), xa_be_a64_obj_push_u32(al_car(Ws_1), BytesAcc)),
                            TrelsAcc,
                            ExtSt
                        );
                        AlCase_7 when AlCase_7 =:= 'tbz-far'; AlCase_7 =:= 'tbnz-far' -> Ws_2 = xa_be_a64_tbz_far_words(
                            (Op =:= 'tbnz-far'),
                            al_car(al_cdr(Form)),
                            al_nth(2, Form),
                            al_nth(3, Form),
                            Pos,
                            TextLbls
                        ),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            Oenv,
                            xa_be_a64_obj_push_u32(al_cdr(Ws_2), xa_be_a64_obj_push_u32(al_car(Ws_2), BytesAcc)),
                            TrelsAcc,
                            ExtSt
                        );
                        _ -> W_2 = xa_be_a64_inst_word(Form, Pos, TextLbls),
                        xa_be_a64_obj_encode_code_loop(
                            al_cdr(Forms),
                            al_wrap((Pos + 4)),
                            Oenv,
                            xa_be_a64_obj_push_u32(W_2, BytesAcc),
                            TrelsAcc,
                            ExtSt
                        )
                    end
            end
    end.

%% Encode relocatable .text forms into bytes, AArch64 relocations, and discovered external symbols (enforcing Apple zero-svc).
xa_be_a64_obj_encode_code(Forms, Pos, TextLbls, DataLbls, BssLbls, ExtSet, AppleP, BytesAcc, TrelsAcc, ExtsAcc) ->
    xa_be_a64_obj_encode_code_loop(
        Forms,
        Pos,
        al_vec([TextLbls, DataLbls, BssLbls, AppleP]),
        BytesAcc,
        TrelsAcc,
        al_cons(ExtSet, ExtsAcc)
    ).

%% Encode relocatable .data forms into bytes and collect 64-bit pointer relocations for u64-lbl/addr.
xa_be_a64_obj_encode_data(Forms, Pos, TextLbls, DataLbls, BssLbls, ExtSet, BytesAcc, DrelsAcc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(xa_obj_chunks_str(BytesAcc), lists:reverse(DrelsAcc));
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            case Op of
                lbl -> xa_be_a64_obj_encode_data(
                    al_cdr(Forms),
                    Pos,
                    TextLbls,
                    DataLbls,
                    BssLbls,
                    ExtSet,
                    BytesAcc,
                    DrelsAcc
                );
                AlCase_1 when AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32 -> Pad = xa_be_a64_align_pad(
                    Pos,
                    case (Op =:= align32) of
                        true -> 32;
                        false -> case (Op =:= align16) of
                            true -> 16;
                            false -> 8
                        end
                    end
                ),
                xa_be_a64_obj_encode_data(
                    al_cdr(Forms),
                    al_wrap((Pos + Pad)),
                    TextLbls,
                    DataLbls,
                    BssLbls,
                    ExtSet,
                    xa_push_zeros_raw(Pad, BytesAcc),
                    DrelsAcc
                );
                zeros -> Cnt = al_nth(1, Form),
                case (Cnt > 0) of
                    true ->
                        xa_be_a64_obj_encode_data(
                            al_cdr(Forms),
                            al_wrap((Pos + Cnt)),
                            TextLbls,
                            DataLbls,
                            BssLbls,
                            ExtSet,
                            xa_push_zeros_raw(Cnt, BytesAcc),
                            DrelsAcc
                        );
                    false ->
                        xa_be_a64_obj_encode_data(
                            al_cdr(Forms),
                            Pos,
                            TextLbls,
                            DataLbls,
                            BssLbls,
                            ExtSet,
                            BytesAcc,
                            DrelsAcc
                        )
                end;
                bytes -> S = al_nth(1, Form),
                xa_be_a64_obj_encode_data(
                    al_cdr(Forms),
                    al_wrap((Pos + al_len(S))),
                    TextLbls,
                    DataLbls,
                    BssLbls,
                    ExtSet,
                    xa_push_ascii_raw(S, BytesAcc),
                    DrelsAcc
                );
                u64 -> V = al_nth(1, Form),
                case is_list(V) of
                    true ->
                        Sk = xa_be_a64_obj_sym_kind(V, TextLbls, DataLbls, BssLbls, ExtSet),
                        Dr = xa_obj_mk_dreloc(Pos, Sk, V, 0),
                        xa_be_a64_obj_encode_data(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            TextLbls,
                            DataLbls,
                            BssLbls,
                            ExtSet,
                            xa_push_zeros_raw(8, BytesAcc),
                            al_cons(Dr, DrelsAcc)
                        );
                    false ->
                        xa_be_a64_obj_encode_data(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            TextLbls,
                            DataLbls,
                            BssLbls,
                            ExtSet,
                            xa_be_a64_obj_push_u64(V, BytesAcc),
                            DrelsAcc
                        )
                end;
                AlCase_2 when AlCase_2 =:= 'u64-lbl'; AlCase_2 =:= addr -> Lbl = al_nth(1, Form),
                Addend = case (xa_list_len(Form) >= 3) of
                    true -> al_nth(2, Form);
                    false -> 0
                end,
                Sk_1 = xa_be_a64_obj_sym_kind(Lbl, TextLbls, DataLbls, BssLbls, ExtSet),
                Dr_1 = xa_obj_mk_dreloc(Pos, Sk_1, Lbl, Addend),
                xa_be_a64_obj_encode_data(
                    al_cdr(Forms),
                    al_wrap((Pos + 8)),
                    TextLbls,
                    DataLbls,
                    BssLbls,
                    ExtSet,
                    xa_push_zeros_raw(8, BytesAcc),
                    al_cons(Dr_1, DrelsAcc)
                );
                _ -> error(("xa-be-a64-emit-obj-bundle: unsupported .data form: " ++ al_str(Op)))
            end
    end.

%% Build a map of static quote IDs from `(qid . datum)` list `sq` for O(1) filtering.
% local
xa_be_a64_qs_qid_set(Sq, M) ->
    case (Sq =:= nil orelse Sq =:= []) of
        true -> M;
        false -> xa_be_a64_qs_qid_set(al_cdr(Sq), al_put(M, al_car(al_car(Sq)), true))
    end.

%% Append one field unpack of AArch64 `xa_qs_fix` onto reversed IR `acc`: load u32 `[x7+src-off]`,
%% decode tag 1 (DAG cell), 2 (source slot deref), 4 (static string), or sign-extended small fixnum / nil (7),
%% and store the 64-bit value at `[x2+dst-off]`.
% local
xa_be_a64_qs_fix_field_ir(SrcOff, DstOff, Sfx, Acc) ->
    La = (".Lxa_qs_fa" ++ Sfx),
    Lb = (".Lxa_qs_fb" ++ Sfx),
    Lc = (".Lxa_qs_fc" ++ Sfx),
    Le = (".Lxa_qs_fe" ++ Sfx),
    xa_rev_prepend(
        [
            ['ldr-w', 0, 7, SrcOff],
            ['and-bm', 9, 0, 0, 2],
            ['cmp-i', 9, 1],
            [bcond, "ne", La],
            [ubfm, 0, 0, 3, 63],
            ['add-r-lsl', 0, 0, 0, 1],
            ['add-r-lsl', 0, 6, 0, 3],
            ['add-i', 0, 0, 1],
            [b, Le],
            [lbl, La],
            ['cmp-i', 9, 2],
            [bcond, "ne", Lb],
            [ubfm, 0, 0, 3, 63],
            ['ldr-rx', 0, 8, 0, 1],
            ['ldr-x', 0, 0, 0],
            [b, Le],
            [lbl, Lb],
            ['cmp-i', 9, 4],
            [bcond, "ne", Lc],
            [ubfm, 0, 0, 3, 63],
            ['ldr-rx', 0, 8, 0, 1],
            ['add-i', 0, 0, 2],
            [b, Le],
            [lbl, Lc],
            [sbfm, 0, 0, 0, 31],
            [lbl, Le],
            ['str-x', 0, 2, DstOff]
        ],
        Acc
    ).

%% Self-contained AArch64 `xa_qs_chk` / `xa_qs_fix` routines (forward IR). Fast path uses acquire `ldar` on
%% `[xa_qs_state]` without touching NZCV; slow path preserves x0..x10, x16..x17, x29..x30, and NZCV, takes the
%% ARMv8.0 LL/SC spin lock at `[xa_qs_state+8]`, unpacks `xqp_all` into `.bss` `xa_qs_cells`, fills every `xq_*`
%% root slot, and publishes `[xa_qs_state] = 1` with release `stlr`.
xa_be_a64_qs_routines_ir() ->
    _Th1 = nil,
    _Th2 = xa_rev_prepend(
        [
            [lbl, "xa_qs_chk"],
            ['stp-pre', 16, 17, 31, -2],
            ['adr-lbl', 16, "xa_qs_state"],
            ['ldar-x', 17, 16],
            [cbz, 17, ".Lxa_qs_slow"],
            ['ldp-post', 16, 17, 31, 2],
            [ret],
            [lbl, ".Lxa_qs_slow"],
            ['sub-i', 31, 31, 112],
            ['stp-off', 0, 1, 31, 0],
            ['stp-off', 2, 3, 31, 2],
            ['stp-off', 4, 5, 31, 4],
            ['stp-off', 6, 7, 31, 6],
            ['stp-off', 8, 9, 31, 8],
            ['mrs-sysreg', 17, 23056],
            ['stp-off', 10, 17, 31, 10],
            ['stp-off', 29, 30, 31, 12],
            ['mov-rr', 3, 16],
            ['add-i', 4, 3, 8],
            [movz, 5, 1, 0],
            [lbl, ".Lxa_qs_retry"],
            ['ldar-x', 0, 3],
            [cbnz, 0, ".Lxa_qs_out"],
            ['ldaxr-x', 0, 4],
            [cbnz, 0, ".Lxa_qs_spin"],
            ['stlxr-x', 1, 5, 4],
            [cbnz, 1, ".Lxa_qs_spin"],
            ['ldar-x', 0, 3],
            [cbnz, 0, ".Lxa_qs_unlock"],
            [bl, "xa_qs_fix"],
            ['stlr-x', 5, 3],
            [lbl, ".Lxa_qs_unlock"],
            [movz, 0, 0, 0],
            ['stlr-x', 0, 4],
            [b, ".Lxa_qs_out"],
            [lbl, ".Lxa_qs_spin"],
            [clrex],
            [yield],
            [b, ".Lxa_qs_retry"],
            [lbl, ".Lxa_qs_out"],
            ['ldp-off', 29, 30, 31, 12],
            ['ldp-off', 10, 17, 31, 10],
            ['msr-sysreg', 17, 23056],
            ['ldp-off', 8, 9, 31, 8],
            ['ldp-off', 6, 7, 31, 6],
            ['ldp-off', 4, 5, 31, 4],
            ['ldp-off', 2, 3, 31, 2],
            ['ldp-off', 0, 1, 31, 0],
            ['add-i', 31, 31, 112],
            ['ldp-post', 16, 17, 31, 2],
            [ret],
            [lbl, "xa_qs_fix"],
            ['adr-lbl', 6, "xa_qs_cells"],
            ['mov-rr', 2, 6],
            ['adr-lbl', 7, "xqp_all"],
            ['ldr-x', 1, 3, 24],
            ['adr-lbl', 8, "xa_qs_src"],
            [movz, 10, 6152, 0],
            [lbl, ".Lxa_qs_cell"],
            [cbz, 1, ".Lxa_qs_roots"],
            ['str-x', 10, 2, 0]
        ],
        _Th1
    ),
    _Th3 = xa_be_a64_qs_fix_field_ir(0, 8, "a", _Th2),
    _Th4 = xa_be_a64_qs_fix_field_ir(4, 16, "d", _Th3),
    _Th5 = xa_rev_prepend(
        [
            ['add-i', 7, 7, 8],
            ['add-i', 2, 2, 24],
            ['sub-i', 1, 1, 1],
            [b, ".Lxa_qs_cell"],
            [lbl, ".Lxa_qs_roots"],
            ['adr-lbl', 7, "xa_qs_roots"],
            ['ldr-x', 1, 3, 32],
            [lbl, ".Lxa_qs_rloop"],
            [cbz, 1, ".Lxa_qs_done"],
            ['ldr-x', 0, 7, 0],
            ['add-r', 0, 0, 6],
            ['ldr-x', 9, 7, 8],
            ['str-x', 0, 9, 0],
            ['add-i', 7, 7, 16],
            ['sub-i', 1, 1, 1],
            [b, ".Lxa_qs_rloop"],
            [lbl, ".Lxa_qs_done"],
            [ret]
        ],
        _Th4
    ),
    lists:reverse(_Th5).

%% Collect the set of static quote slot labels (`xq_<qid>`) listed in `xa_qs_roots` of AArch64 `data-forms`.
xa_be_a64_qs_roots_set(DataForms, InRoots, M) ->
    case (DataForms =:= nil orelse DataForms =:= []) of
        true -> M;
        false ->
            F = al_car(DataForms),
            Op = case (is_list(F) andalso F =/= []) of
                true -> al_car(F);
                false -> nil
            end,
            case (Op =:= lbl) of
                true -> Nm = al_nth(1, F),
                case (Nm =:= "xa_qs_roots") of
                    true -> xa_be_a64_qs_roots_set(al_cdr(DataForms), true, M);
                    false -> case al_truthy(InRoots) of
                        true -> M;
                        false -> xa_be_a64_qs_roots_set(al_cdr(DataForms), nil, M)
                    end
                end;
                false -> case (al_truthy(InRoots) andalso
                    ((Op =:= addr) orelse (Op =:= 'u64-lbl')) andalso
                    is_list(al_nth(1, F))) of
                    true -> xa_be_a64_qs_roots_set(al_cdr(DataForms), true, al_put(M, al_nth(1, F), true));
                    false -> xa_be_a64_qs_roots_set(al_cdr(DataForms), InRoots, M)
                end
            end
    end.

%% Shift `(label . offset)` BSS pairs by `base`, prepending onto `acc`.
xa_be_a64_qs_shift_bss_pairs(Pairs, Base, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pairs),
            xa_be_a64_qs_shift_bss_pairs(
                al_cdr(Pairs),
                Base,
                al_cons(al_cons(al_car(P), al_wrap((Base + al_cdr(P)))), Acc)
            )
    end.

%% True when any string operand in `ops` is a static quote slot in `qs-set`.
% local
xa_be_a64_qs_ops_in_set_p(Ops, QsSet) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> nil;
        false -> case (is_list(al_car(Ops)) andalso maps:is_key(al_car(Ops), QsSet)) of
            true -> true;
            false -> xa_be_a64_qs_ops_in_set_p(al_cdr(Ops), QsSet)
        end
    end.

%% Guard every `(adr-ldr-x reg lbl)` targeting a static quote slot in `qs-set` with a register/flag-preserving
%% `stp x29, x30; bl xa_qs_chk; ldp x29, x30` prefix for relocatable object bundles; fail closed on other refs.
% local
xa_be_a64_qs_rewrite_obj_code(Forms, QsSet, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= 'adr-ldr-x') andalso
                maps:is_key(al_nth(2, F), QsSet)) of
                true -> xa_be_a64_qs_rewrite_obj_code(
                    al_cdr(Forms),
                    QsSet,
                    [F | [['ldp-post', 29, 30, 31, 2] | [[bl, "xa_qs_chk"] | al_cons(['stp-pre', 29, 30, 31, -2], Acc)]]]
                );
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (not (al_car(F) =:= lbl)) andalso
                    al_truthy(xa_be_a64_qs_ops_in_set_p(al_cdr(F), QsSet))) of
                    true -> error(("xa-be-a64-qs-rewrite-obj-code: unguarded static quote op: " ++ al_str(al_car(F))));
                    false -> xa_be_a64_qs_rewrite_obj_code(al_cdr(Forms), QsSet, al_cons(F, Acc))
                end
            end
    end.

%% Synthesize module init IR under `initlbl` building all quotes eagerly (used by XAO, JIT, and sandbox builds).
xa_be_a64_init_program_ir_as(Initlbl, Allowskip, Cmod, TopFn, FnLblMap) ->
    xa_be_a64_init_program_core(
        Initlbl,
        Allowskip,
        Cmod,
        lists:reverse(xa_cmod_xcmquos(Cmod)),
        TopFn,
        FnLblMap
    ).

%% Dispatch `xa_init_program` to the lazy global static-quote DAG builder when non-sandbox static quotes exist.
xa_be_a64_init_program_qs_dispatch(Cmod, TopFn, FnLblMap) ->
    Sq = case al_truthy(xa_cmod_sandbox_p(Cmod)) of
        true -> nil;
        false -> xa_qs_static_quos(lists:reverse(xa_cmod_xcmquos(Cmod)), nil)
    end,
    case (Sq =:= nil orelse Sq =:= []) of
        true -> xa_be_a64_init_program_ir_as("xa_init_program", true, Cmod, TopFn, FnLblMap);
        false -> xa_be_a64_init_program_qs(Cmod, Sq, TopFn, FnLblMap)
    end.

%% Build `xa_init_program` plus lazy global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`) and AArch64
%% unpack routines (`xa_qs_chk`, `xa_qs_fix`), keeping only eager quotes in `xa_init_program`.
xa_be_a64_init_program_qs(Cmod, Sq, TopFn, FnLblMap) ->
    St0 = al_vec([Cmod, #{}, nil, 0, #{}, nil, 0, #{}, #{}, nil, 0]),
    Ir = xa_qs_images_loop(Sq, nil, St0),
    St1 = al_at(Ir, 1),
    Qmod1 = al_at(St1, 0),
    Ncells = al_at(St1, 10),
    Packed = bytes_concat(lists:reverse(al_at(St1, 9))),
    Eager = xa_qs_eager_quos(lists:reverse(xa_cmod_xcmquos(Qmod1)), xa_be_a64_qs_qid_set(Sq, #{}), nil),
    Ipr = xa_be_a64_init_program_core("xa_init_program", true, Qmod1, Eager, TopFn, FnLblMap),
    Mod1 = al_car(Ipr),
    QsData = xa_qs_data(al_at(Ir, 0), al_at(St1, 5), lists:reverse(al_at(St1, 2)), Packed, Ncells, Mod1),
    Mod2 = xa_be_a64_cmod_set_data(Mod1, xa_rev_prepend(QsData, xa_cmod_xcmdata(Mod1))),
    al_cons(Mod2, xa_append_fast(al_cdr(Ipr), xa_be_a64_qs_routines_ir())).

%% Collect relocatable AArch64 code/data/bss forms into a unified ObjBundle feeding both ELF64 and Mach-O emitters.
xa_be_a64_emit_obj_bundle(CodeForms0, DataForms0, BssSize0, GlobalDefs, ExtSyms, TgtDesc, Opts) ->
    Dsplit = xa_rt_bss_split(DataForms0, lbl, zeros),
    DataForms = al_car(Dsplit),
    UbssSz = al_car(al_cdr(Dsplit)),
    UbssBase = case (UbssSz > 0) of
        true -> xa_be_a64_align_up(BssSize0, 16);
        false -> BssSize0
    end,
    BssSize = al_wrap((UbssBase + UbssSz)),
    QsSet = xa_be_a64_qs_roots_set(DataForms, nil, #{}),
    CodeForms = case (al_len(QsSet) > 0) of
        true -> xa_be_a64_qs_rewrite_obj_code(CodeForms0, QsSet, nil);
        false -> CodeForms0
    end,
    Cinfo = xa_be_a64_layout_code_fixpoint(CodeForms, 0, 0),
    TextLbls = al_nth(1, Cinfo),
    Wcode = al_nth(2, Cinfo),
    Dlay = xa_be_a64_layout_loop(DataForms, 0, 0, nil, #{}),
    DataLbls = al_cdr(Dlay),
    ExtraBss0 = xa_be_a64_obj_opt(Opts, 'bss-lbls', nil),
    ExtraBss = case (UbssSz > 0) of
        true -> xa_be_a64_qs_shift_bss_pairs(al_cdr(al_cdr(Dsplit)), UbssBase, ExtraBss0);
        false -> ExtraBss0
    end,
    BssPairs = al_cons(al_cons("xa_bss_base", 0), ExtraBss),
    BssLbls = xa_be_a64_obj_bss_map(BssPairs, #{}),
    ExtSet0 = xa_be_a64_obj_ext_set(ExtSyms, #{}),
    AppleP = case (not (TgtDesc =:= nil orelse TgtDesc =:= [])) of
        true ->
            xa_tgt_apple_p(TgtDesc);
        false -> nil
    end,
    Cres = xa_be_a64_obj_encode_code(Wcode, 0, TextLbls, DataLbls, BssLbls, ExtSet0, AppleP, nil, nil, ExtSyms),
    TextBytes = al_nth(0, Cres),
    AllExts = al_nth(2, Cres),
    Dres = xa_be_a64_obj_encode_data(DataForms, 0, TextLbls, DataLbls, BssLbls, ExtSet0, nil, nil),
    DataBytes = al_car(Dres),
    Tmap = xa_obj_map_num_trelocs(al_nth(1, Cres), TextLbls, DataLbls, #{}, nil, nil),
    Dmap = xa_obj_map_num_drelocs(al_cdr(Dres), TextLbls, DataLbls, al_nth(2, Tmap), al_nth(1, Tmap), nil),
    TextRelocs = al_nth(0, Tmap),
    DataRelocs = al_nth(0, Dmap),
    TDefs = xa_be_a64_obj_collect_defs(Wcode, text, TextLbls, func, #{}, nil),
    DDefs = xa_be_a64_obj_collect_defs(DataForms, data, DataLbls, obj, #{}, nil),
    BDefs = xa_be_a64_obj_collect_bss_defs(BssPairs, #{}, nil),
    LocalDefs = xa_append_fast(TDefs, xa_append_fast(DDefs, xa_append_fast(BDefs, lists:reverse(al_nth(1, Dmap))))),
    ResolvedGlobals = xa_be_a64_obj_resolve_globals(GlobalDefs, TextLbls, DataLbls, BssLbls, nil),
    Os = xa_tgt_os(TgtDesc),
    ObjFmt = xa_tgt_obj_fmt(TgtDesc),
    LibP = xa_be_a64_obj_opt(Opts, 'lib-p', nil),
    LibPfx = xa_be_a64_obj_opt(Opts, 'lib-pfx', ""),
    Minos = xa_be_a64_obj_opt(Opts, minos, 0),
    Sdk = xa_be_a64_obj_opt(Opts, sdk, 0),
    xa_obj_mk_bundle(
        "aarch64",
        Os,
        ObjFmt,
        LibP,
        LibPfx,
        Minos,
        Sdk,
        TextBytes,
        DataBytes,
        BssSize,
        TextRelocs,
        DataRelocs,
        LocalDefs,
        ResolvedGlobals,
        AllExts
    ).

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

