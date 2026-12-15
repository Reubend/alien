% [Alien pure view (erlang) | 200 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xan_write_stdout/1, xan_write_stderr/1, xan_err/1, xan_rev_append/2, xan_append_fast/2, xan_list_all_p/2, xan_list_any_p/2, xan_list_map_rev/3, xan_list_map/2, xan_proper_list_len_loop/2, xan_proper_list_len/1, xan_proper_list_p/1, xan_all_symbols_p/1, xan_law_form_valid_p/1, xan_abs/1, xan_gcd_loop/2, xan_ceil_div/2, xan_regular_file_p/1, xan_format_ms/1, xan_str_starts_with_p/2, xan_str_contains_p/2, xan_json_esc_loop/4, xan_json_str/1, xan_vec_to_list_loop/3, xan_vec_to_list/1, xan_fx_min/0, xan_fx_max/0, xan_i64_raw_min/0, xan_i64_raw_max/0, xan_vlen_max/0, xan_bigint_lit_p/1, xan_i32_min/0, xan_i32_max/0, xan_i64vec_cap/0, xan_i32vec_cap/0, xan_f32vec_cap/0, xan_u8vec_cap/0, xan_tylen_max/0, xan_has_f64_p/1, xan_parse_lisp/1, xan_bang_base_p/1, xan_packed_vec_base_p/1, xan_tylen_lit_p/1, xan_tylen_len_op/1, xan_unbang_type_str/1, xan_builtin_type_name_p/1, xan_decl_reserved_type_name_p/1, xan_known_prim_type_p/1, xan_name_sym_p/1, xan_arrow_sym_p/1, xan_sym_bang_p/1, xan_cap_name_valid_p/1, xan_eff_var_p/1, xan_cap_form_p/1, xan_parse_one_cap/2, xan_parse_cap_list_loop/4, xan_parse_fn_cap_spec/2, xan_valid_fn_eff_list_p/2, xan_valid_fn_eff_p/2, xan_str_lt_loop/5, xan_insert_str_sorted/2, xan_norm_fn_eff_list/2, xan_when_kw_p/1, xan_split_match_clause/1, xan_special_head_p/1, xan_def_head_p/1, xan_pure_special_p/1, xan_impure_op_p/1, xan_pure_builtin_p/1, xan_reserved_op_p/1, xan_mod_seg_start_p/1, xan_mod_seg_char_p/1, xan_mod_valid_name_loop/5, xan_mod_valid_name_p/1, xan_last_slash_loop/3, xan_has_slash_p/1, xan_mod_qual_sym/2, xan_mod_has_forms_p/1, xan_parse_type_header/1, xan_hdr_params_ok_p/1, xan_parse_def_header/1, xan_mod_where_split/2, xan_mod_parse_where_hdr/1, xan_validate_tparams_loop/3, xan_validate_tparams/2, xan_tparam_epflags_loop/3, xan_tparam_epflags/1, xan_tmap_entry/1, xan_tmap_entry_data/1, xan_tmap_arity/2, xan_tmap_epflags/2, xan_tmap_data_p/2, xan_hdr_param_tv/1, xan_split_def_params_loop/6, xan_split_def_params/2, xan_rest_kw_p/1, xan_rest_type_valid_p/1, xan_parse_bind_specs_loop/6, xan_parse_bind_specs/2, xan_parse_lambda_rest/6, xan_parse_lambda_params_loop/6, xan_split_lambda/2, xan_extract_binder_names/2, xan_mod_add_struct_names/3, xan_mod_add_data_var_fields/3, xan_mod_add_data_vars/4, xan_mod_collect_exps/4, xan_mod_assoc_entry_p/1, xan_mod_assoc_name/2, xan_mod_scan_trait_items/4, xan_mod_tyvar_list_p/1, xan_mod_scan_trait/4, xan_mod_scan_body/8, xan_mod_verify_exports/4, xan_mod_parse_import_opts/4, xan_mod_list_to_str_set/2, xan_mod_check_only_exported/3, xan_mod_is_nullary_orig_p/2, xan_mod_add_unqual_exps/8, xan_mod_build_impenv/8, xan_mod_cycle_dfs/4, xan_mod_cycle_imps/5, xan_mod_rewrite_sym/7, xan_mod_rw_type/6, xan_mod_rw_type_list/7, xan_mod_rw_expr_list/9, xan_let_lhs_parts/1, xan_mod_rw_let_binds/11, xan_mod_rw_typed_specs/7, xan_mod_rw_pat/7, xan_mod_rw_pat_list/8, xan_mod_rw_match_clauses/9, xan_mod_rw_cond_clauses/9, xan_mod_rw_case_clauses/9, xan_mod_rw_expr/8, xan_mod_bind_syms/2, xan_mod_rw_params/9, xan_mod_rw_struct_fields/7, xan_mod_rw_data_vars/7, xan_mod_is_type_head_p/5, xan_ret_mentions_result_loop/5, xan_ret_mentions_result_p/5, xan_mod_or_members_type_p/6, xan_mod_or_type_p/6, xan_mod_rw_ret_spec/8, xan_mod_rw_clauses_and_body/9, xan_mod_base_name/1, xan_mod_trait_prefix/2, xan_mod_rw_trait_names/6, xan_mod_rw_hdr_params/6, xan_mod_rw_supers/5, xan_mod_rw_supers_list/6, xan_mod_rw_method_spec/7, xan_mod_rw_trait_def/8, xan_mod_rw_trait_items/8, xan_mod_rw_assoc_decl/5, xan_mod_rw_assoc_bind/6, xan_mod_rw_trait/6, xan_mod_rw_impl_defs/9, xan_mod_rw_impl/6, xan_mod_impl_tyvars/2, xan_mod_rw_where_cons/7, xan_mod_rw_def_form/6, xan_mod_rw_def_tail/11, xan_mod_rw_form/6, xan_mod_rw_form_list/7, xan_mod_collect_all/5, xan_mod_trait_method_names/2, xan_mod_expand_trait_exports/4, xan_mod_add_new_exports/3, xan_mod_check_cycles/3, xan_mod_flatten_mods/3, xan_mod_top_assoc_typs/2, xan_mod_collect_top_typs/2, xan_mod_collect_top_defs/2, xan_mod_forged_name_p/2, xan_mod_scan_forged/2, xan_flatten_modules/1, xan_thread_bad_head_p/1, xan_has_thread_loop/1, xan_thread_used_loop/2, xan_thread_fresh/2, xan_thread_apply_step/2, xan_thread_build_letstar/5, xan_thread_pat_bind_list/2, xan_thread_pat_bind/2, xan_thread_expand_list/5, xan_thread_expand_bnds/7, xan_thread_expand_cond/5, xan_thread_expand_case/5, xan_thread_expand_match/5, xan_thread_expand_expr/4, xan_thread_expand_params/5, xan_thread_expand_rest/4, xan_thread_expand_top_loop/4, xan_expand_thread_forms/1]).
-export_type([xan_strlist/0, xan_symlist/0, xan_intlist/0, xan_strmap/0, xan_strset/0, xan_symset/0, xan_intset/0, xan_intuset/0, xan_intanyumap/0, xan_intcntumap/0, xan_anyumap/0, xan_strpair/0, xan_respair/0, xan_res/1, xan_pred/1]).

%% Type aliases for common native verifier container, result, and predicate shapes.
-type xan_strlist() :: list(string()).

-type xan_symlist() :: list(atom()).

-type xan_intlist() :: list(integer()).

-type xan_strmap() :: #{string() => string()}.

-type xan_strset() :: #{string() => boolean()}.

-type xan_symset() :: #{atom() => boolean()}.

-type xan_intset() :: #{integer() => boolean()}.

-type xan_intuset() :: #{integer() => boolean()}.

-type xan_intanyumap() :: #{integer() => any()}.

-type xan_intcntumap() :: #{integer() => integer()}.

-type xan_anyumap() :: #{any() => any()}.

-type xan_strpair() :: {string(), string()}.

-type xan_respair() :: {boolean(), any()}.

-type xan_res(A) :: {boolean(), A}.

-type xan_pred(A) :: fun((A) -> boolean()).

%% Hygienic Result short-circuiting binder: (cons t val) continues, (cons nil err) returns early.
% @macro
xan_let_ok(Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ([progn] ++ Body)
            end;
        false ->
            B = al_car(Bnds),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], 'res#', ['let', [[al_car(B), [cdr, 'res#']]], (['xan-let-ok'] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Discovered pure macro (via alien-fmt --discover-macros)
%% Construct a (cons nil msg) error Result by concatenating two string fragments.
% @macro
xan_err_cat(A, B) ->
    [cons, nil, [cat, A, B]].

%% Write text to stdout without duplicating a trailing newline.
% !caps: !io
% -spec xan_write_stdout(string()) -> any().
xan_write_stdout(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(S, -1) =:= 10) of
            true -> print(al_sub(S, 0, al_wrap((N - 1))));
            false -> print(S)
        end
    end.

%% Write text to stderr, falling back to stdout if /dev/stderr is absent.
% !caps: (!io !fs-ro)
% -spec xan_write_stderr(string()) -> any().
xan_write_stderr(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (not al_null(sys_stat("/dev/stderr"))) of
            true -> case (al_at(S, -1) =:= 10) of
                true -> print_err(al_sub(S, 0, al_wrap((N - 1))));
                false -> print_err(S)
            end;
            false -> xan_write_stdout(S)
        end
    end.

%% Print a formatted alien-verify CLI error to stderr and return exit code 1.
% !caps: (!io !fs-ro)
% -spec xan_err(string()) -> integer().
xan_err(Msg) ->
    xan_write_stderr(("alien-verify: error: " ++ Msg ++ "\n")),
    1.

%% Tail-recursively prepend reversed list elements onto a tail without stack growth.
% -spec xan_rev_append(list(A), list(A)) -> list(A).
xan_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xan_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Concatenate two lists in O(n) via tail-recursive reverse-append.
% -spec xan_append_fast(list(A), list(A)) -> list(A).
xan_append_fast(Xs, Ys) ->
    xan_rev_append(lists:reverse(Xs), Ys).

%% Tail-recursively verify that every element of a list satisfies a predicate function.
% -spec xan_list_all_p(xan_pred(A), list(A)) -> boolean().
xan_list_all_p(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> xan_list_all_p(Pred, al_cdr(Xs));
            false -> nil
        end
    end.

%% Tail-recursively check whether some element of a list satisfies a predicate function.
% -spec xan_list_any_p(xan_pred(A), list(A)) -> boolean().
xan_list_any_p(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> true;
            false -> xan_list_any_p(Pred, al_cdr(Xs))
        end
    end.

%% Tail-recursively transform each list element through a pure function into a reversed accumulator.
% -spec xan_list_map_rev(fun((A) -> B), list(A), list(B)) -> list(B).
xan_list_map_rev(F, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_list_map_rev(F, al_cdr(Xs), al_cons(F(al_car(Xs)), Acc))
    end.

%% Map a pure function over a list in linear time preserving element order.
% -spec xan_list_map(fun((A) -> B), list(A)) -> list(B).
xan_list_map(F, Xs) ->
    xan_list_map_rev(F, Xs, nil).

%% Tail-recursive proper-list length counter returning -1 on improper/dotted lists.
% -spec xan_proper_list_len_loop(any(), integer()) -> integer().
xan_proper_list_len_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xan_proper_list_len_loop(al_cdr(Xs), al_wrap((Acc + 1)));
            false -> -1
        end
    end.

%% Return the length of a proper list, or -1 if improper/dotted.
% -spec xan_proper_list_len(any()) -> integer().
xan_proper_list_len(Xs) ->
    xan_proper_list_len_loop(Xs, 0).

%% Return true if a value is a proper nil-terminated list.
% -spec xan_proper_list_p(any()) -> boolean().
xan_proper_list_p(Xs) ->
    (xan_proper_list_len(Xs) >= 0).

%% Verify that every element of a proper list is a symbol.
% -spec xan_all_symbols_p(any()) -> boolean().
xan_all_symbols_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_atom(al_car(Xs))) of
            true -> xan_all_symbols_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Validate the 5-element shape, non-boolean symbol name, and variable list of a law/verify-theorem form.
xan_law_form_valid_p(F) ->
    case (xan_proper_list_len(F) =:= 5) of
        true ->
            case al_truthy(xan_name_sym_p(al_car(al_cdr(F)))) of
                true ->
                    xan_all_symbols_p(al_nth(2, F));
                false -> nil
            end;
        false -> nil
    end.

%% Compute exact BigInt absolute value for GCD and linear-combination weights.
xan_abs(N) ->
    case (N < 0) of
        true -> (0 - N);
        false -> N
    end.

%% Euclidean GCD loop over non-negative exact BigInts for Chvatal-Gomory cuts.
xan_gcd_loop(A, B) ->
    case (B == 0) of
        true -> A;
        false -> xan_gcd_loop(B, al_mod(A, B))
    end.

%% Exact ceiling division for d > 0 using Alien's exact floor division / and mod
xan_ceil_div(A, D) ->
    Q = al_div(A, D),
    R = al_mod(A, D),
    case (R == 0) of
        true -> Q;
        false -> (Q + 1)
    end.

%% Return true if a filesystem path exists and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
% !caps: (!fs-ro !try)
% -spec xan_regular_file_p(string()) -> boolean().
xan_regular_file_p(Path) ->
    R = al_try(fun() -> sys_stat(Path) end),
    case (not ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok))) of
        true -> nil;
        false ->
            St = al_at(R, 1),
            ((not (St =:= nil orelse St =:= [])) andalso
                (not al_truthy(al_nth(3, St))) andalso
                ((al_nth(2, St) band 61440) =:= 32768))
    end.

%% Format a nanosecond duration as milliseconds with one decimal place.
% -spec xan_format_ms(any()) -> string().
xan_format_ms(DtNs) ->
    SafeDt = case (DtNs < 0) of
        true -> 0;
        false -> DtNs
    end,
    Tenths = al_div((SafeDt + 50000), 100000),
    Whole = al_div(Tenths, 10),
    Frac = al_mod(Tenths, 10),
    (al_str(Whole) ++ "." ++ al_str(Frac)).

%% Recognize a literal byte prefix without an interpreted per-byte loop.
% -spec xan_str_starts_with_p(string(), string()) -> boolean().
xan_str_starts_with_p(S, Pfx) ->
    string_eq_at(S, 0, Pfx).

%% Return true if a literal byte substring is present.
% -spec xan_str_contains_p(string(), string()) -> boolean().
xan_str_contains_p(Hay, Needle) ->
    (string_find(Hay, Needle, 0) >= 0).

%% Escape quotes, backslashes, and control characters for --json diagnostic output.
% -spec xan_json_esc_loop(string(), integer(), integer(), xan_strlist()) -> string().
xan_json_esc_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_at(S, I),
            xan_json_esc_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_cons(case (C =:= 34) of
                    true -> "\\\"";
                    false -> case (C =:= 92) of
                        true -> "\\\\";
                        false -> case (C =:= 10) of
                            true -> "\\n";
                            false -> case (C =:= 13) of
                                true -> "\\r";
                                false -> case (C =:= 9) of
                                    true -> "\\t";
                                    false -> case (C < 32) of
                                        true -> " ";
                                        false -> string_ref(S, I)
                                    end
                                end
                            end
                        end
                    end
                end, Acc)
            )
    end.

%% Format a string as a JSON-escaped double-quoted string literal.
% -spec xan_json_str(string()) -> string().
xan_json_str(S) ->
    ("\"" ++ xan_json_esc_loop(S, 0, al_len(S), nil) ++ "\"").

%% Convert vector elements from high to low index into a list.
% -spec xan_vec_to_list_loop(list(A), integer(), list(A)) -> list(A).
xan_vec_to_list_loop(V, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xan_vec_to_list_loop(V, al_wrap((I - 1)), al_cons(al_at(V, I), Acc))
    end.

%% Convert a vector literal into a list for AST scanning.
% -spec xan_vec_to_list(list(A)) -> list(A).
xan_vec_to_list(V) ->
    xan_vec_to_list_loop(V, al_wrap((al_len(V) - 1)), nil).

%% Runtime exact domain bounds (matching compiled Alien runtime & xa_lean)
xan_fx_min() ->
    (0 - 1152921504606846976).

%% Return Alien's maximum signed 61-bit tagged fixnum (2^60 - 1).
xan_fx_max() ->
    1152921504606846975.

%% Return the minimum signed 64-bit integer (-2^63) for raw struct fields and packed i64 lanes.
xan_i64_raw_min() ->
    (0 - 9223372036854775808).

%% Return the maximum signed 64-bit integer (2^63 - 1) for raw struct fields and packed i64 lanes.
xan_i64_raw_max() ->
    9223372036854775807.

%% Return the maximum sound runtime container length bound (2^47).
xan_vlen_max() ->
    140737488355328.

%% True for an exact integer literal outside the signed 64-bit range, whose only source type is the
%% arbitrary-precision `int` (`exint`): no `i64` annotation or `i64` impl can ever hold it.
% -spec xan_bigint_lit_p(any()) -> boolean().
xan_bigint_lit_p(V) ->
    (is_number(V) andalso ((V > xan_i64_raw_max()) orelse (V < xan_i64_raw_min()))).

%% Return the minimum signed 32-bit element value (-2^31) for i32-vec bounds.
xan_i32_min() ->
    (0 - 2147483648).

%% Return the maximum signed 32-bit element value (2^31 - 1) for i32-vec bounds.
xan_i32_max() ->
    2147483647.

%% Return the runtime maximum element count cap for i64-vec and f64-vec allocations.
xan_i64vec_cap() ->
    33554432.

%% Return the runtime maximum element count cap for i32-vec allocations.
xan_i32vec_cap() ->
    134217724.

%% Return the runtime maximum element count cap for f32-vec allocations.
xan_f32vec_cap() ->
    134217724.

%% Return the runtime maximum element count cap for u8-vec allocations.
xan_u8vec_cap() ->
    268435456.

%% Return the largest length accepted in a length-indexed vector type such as (i64-vec N) or (vec T N).
xan_tylen_max() ->
    1048576.

%% Source reader.  The verifier MUST read a program exactly as the compiler does, so it uses pure `try-parse-lisp` (the
%% compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, bare-`.` dotted tails, f64 literals,
%% ASCII case folding of symbols) instead of a private re-implementation.  The earlier private tokenizer did not know `|...|`
%% (so `|a b|`, `|;|` or `|"|` desynchronised it from the compiler, and a program could be verified against a different
%% AST than the one compiled) and read `1.5` as a symbol.  f64 values have no faithful model in the integer/Lean encoding, so a
%% float literal anywhere in the source (code or quoted data) is rejected rather than modelled (`|1.5|` is a symbol, not a
%% float literal, and is accepted).
% -spec xan_has_f64_p(list(any())) -> boolean().
xan_has_f64_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case is_float(X) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xan_has_f64_p([al_car(X) | al_cons(al_cdr(X), Rest)]);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xan_has_f64_p(xan_rev_append(lists:reverse(xan_vec_to_list(X)), Rest));
                        false -> xan_has_f64_p(Rest)
                    end
                end
            end
    end.

%% Push vector elements onto an explicit `(expr . depth)` worklist at depth `d1` in O(1) stack.
% local
% -spec xan_ast_depth_push_vec(any(), integer(), integer(), any()) -> any().
xan_ast_depth_push_vec(V, I, D1, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xan_ast_depth_push_vec(V, al_wrap((I - 1)), D1, al_cons(al_cons(al_at(V, I), D1), Stk))
    end.

%% Return true when any nested list or vector in worklist `stk` exceeds nesting depth `cap` (O(1) stack).
% local
% -spec xan_ast_depth_exceeds_p(any(), integer()) -> boolean().
xan_ast_depth_exceeds_p(Stk, Cap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Item = al_car(Stk),
            X = al_car(Item),
            D = al_cdr(Item),
            Rest = al_cdr(Stk),
            case (D > Cap) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> A = al_car(X),
                    B = al_cdr(X),
                    S1 = case ((is_list(B) andalso B =/= []) orelse (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                        true -> al_cons(al_cons(B, D), Rest);
                        false -> Rest
                    end,
                    S2 = case ((is_list(A) andalso A =/= []) orelse (is_tuple(A) andalso element(1, A) =:= al_vec)) of
                        true -> al_cons(al_cons(A, al_wrap((D + 1))), S1);
                        false -> S1
                    end,
                    xan_ast_depth_exceeds_p(S2, Cap);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xan_ast_depth_exceeds_p(
                            xan_ast_depth_push_vec(X, al_wrap((al_len(X) - 1)), al_wrap((D + 1)), Rest),
                            Cap
                        );
                        false -> xan_ast_depth_exceeds_p(Rest, Cap)
                    end
                end
            end
    end.

%% Parses Alien source with pure `try-parse-lisp` without `!try`, enforcing a 2048 AST nesting cap and rejecting f64 literals.
% -spec xan_parse_lisp(string()) -> xan_respair().
xan_parse_lisp(Src) ->
    R = al_try_parse_lisp(Src),
    case (not (al_at(R, 0) =:= ok)) of
        true -> al_cons(nil, ("parse error: " ++ al_str(al_at(R, 1))));
        false -> case al_truthy(xan_ast_depth_exceeds_p([al_cons(al_at(R, 1), 0)], 2048)) of
            true -> al_cons(nil, "parse error: AST nesting depth exceeds maximum (2048)");
            false -> case al_truthy(xan_has_f64_p([al_at(R, 1)])) of
                true -> al_cons(nil, "float literal is not modelled by the native verifier (f64 values are unmodelled; verification fails closed)");
                false -> al_cons(true, al_at(R, 1))
            end
        end
    end.

%% Recognize mutable/linear container base types that permit a leading '!' uniqueness sigil.
xan_bang_base_p(S) ->
    ((S =:= "strbuf") orelse
        (S =:= "vec") orelse
        (S =:= "map") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec")).

%% Recognize a packed vector base name that may carry a length index, as in (i64-vec N).
xan_packed_vec_base_p(S) ->
    ((S =:= "i64-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "f64-vec")).

%% Validate the N of a length-indexed vector type: an exact non-negative integer no larger than the type-length cap.
xan_tylen_lit_p(X) ->
    (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< xan_tylen_max())).

%% Map a length-indexed vector base name to the length builtin whose invariant is assumed, or nil to stay fail-closed
%% (f32-vec and f64-vec carry no modelled length fact, matching the verifier's refusal to model float lanes).
xan_tylen_len_op(S) ->
    case (S =:= "i64-vec") of
        true -> 'i64-vec-len';
        false -> case (S =:= "i32-vec") of
            true -> 'i32-vec-len';
            false -> case (S =:= "u8-vec") of
                true -> 'u8-vec-len';
                false -> case ((S =:= "vec") orelse (S =:= "vector")) of
                    true -> 'vec-len';
                    false -> nil
                end
            end
        end
    end.

%% Strip a valid leading '!' uniqueness prefix from a container type name and lowercase it.
xan_unbang_type_str(Sym) ->
    S = string:lowercase(case is_atom(Sym) of
    true -> al_str(Sym);
    false -> Sym
end),
    case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
        true ->
            Base = al_sub(S, 1, al_len(S)),
            case al_truthy(xan_bang_base_p(Base)) of
                true -> Base;
                false -> S
            end;
        false -> S
    end.

%% Recognize reserved built-in type and keyword names forbidden as type parameter or alias names.
xan_builtin_type_name_p(S) ->
    ((S =:= "any") orelse
        (S =:= "val") orelse
        (S =:= "t") orelse
        (S =:= "nil") orelse
        (S =:= "_") orelse
        (S =:= "i64") orelse
        (S =:= "int") orelse
        (S =:= "integer") orelse
        (S =:= "fixnum") orelse
        (S =:= "num") orelse
        (S =:= "number") orelse
        (S =:= "f64") orelse
        (S =:= "float") orelse
        (S =:= "bool") orelse
        (S =:= "boolean") orelse
        (S =:= "str") orelse
        (S =:= "string") orelse
        (S =:= "sym") orelse
        (S =:= "symbol") orelse
        (S =:= "slice") orelse
        (S =:= "strbuf") orelse
        (S =:= "ext-bytes") orelse
        (S =:= "mut-bytes") orelse
        (S =:= "f64-vec") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec") orelse
        (S =:= "vec") orelse
        (S =:= "vector") orelse
        (S =:= "pvec") orelse
        (S =:= "map") orelse
        (S =:= "pid") orelse
        (S =:= "pair") orelse
        (S =:= "list") orelse
        (S =:= "fn") orelse
        (S =:= "function") orelse
        (S =:= "?") orelse
        (S =:= "or") orelse
        (S =:= "&rest") orelse
        (S =:= "tuple") orelse
        (S =:= "future") orelse
        (S =:= "values") orelse
        (S =:= "struct") orelse
        (S =:= "defstruct") orelse
        (S =:= "data") orelse
        (S =:= "type") orelse
        (S =:= "module") orelse
        (S =:= "import") orelse
        (S =:= "export") orelse
        (S =:= "__xan_nom")).

%% Builtin type names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not
%% among them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
%% shadows the builtin cleanly, exactly as the compiler, `alien-eval` and `lib/semver.aln` expect. Type
%% PARAMETER positions keep using `xan-builtin-type-name-p` and so keep rejecting both names outright.
% -spec xan_decl_reserved_type_name_p(any()) -> boolean().
xan_decl_reserved_type_name_p(S) ->
    case al_truthy(xan_builtin_type_name_p(S)) of
        true ->
            ((not (S =:= "num")) andalso (not (S =:= "number")));
        false -> nil
    end.

%% Check whether a symbol names a built-in Alien primitive or container type.
xan_known_prim_type_p(Sym) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            S = xan_unbang_type_str(Sym),
            ((S =:= "i64") orelse
                (S =:= "int") orelse
                (S =:= "integer") orelse
                (S =:= "fixnum") orelse
                (S =:= "num") orelse
                (S =:= "number") orelse
                (S =:= "f64") orelse
                (S =:= "float") orelse
                (S =:= "bool") orelse
                (S =:= "boolean") orelse
                (S =:= "str") orelse
                (S =:= "string") orelse
                (S =:= "sym") orelse
                (S =:= "symbol") orelse
                (S =:= "slice") orelse
                (S =:= "strbuf") orelse
                (S =:= "ext-bytes") orelse
                (S =:= "mut-bytes") orelse
                (S =:= "f64-vec") orelse
                (S =:= "i64-vec") orelse
                (S =:= "f32-vec") orelse
                (S =:= "i32-vec") orelse
                (S =:= "u8-vec") orelse
                (S =:= "vec") orelse
                (S =:= "vector") orelse
                (S =:= "pvec") orelse
                (S =:= "map") orelse
                (S =:= "pid") orelse
                (S =:= "any") orelse
                (S =:= "val") orelse
                (S =:= "list") orelse
                (S =:= "pair") orelse
                (S =:= "fn") orelse
                (S =:= "function") orelse
                (S =:= "future"))
    end.

%% Return true if x is a bindable name: a symbol other than nil and t.
xan_name_sym_p(X) ->
    (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))).

%% Return true if a token is the '->' return-type separator symbol.
xan_arrow_sym_p(X) ->
    (is_atom(X) andalso (al_str(X) =:= "->")).

%% Return true if a symbol begins with '!' (capability annotation or uniqueness sigil).
xan_sym_bang_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Validate a lowercased capability name against Alien's static capability set.
xan_cap_name_valid_p(Low) ->
    ((Low =:= "io") orelse
        (Low =:= "fs-ro") orelse
        (Low =:= "fs-rw") orelse
        (Low =:= "fs") orelse
        (Low =:= "net") orelse
        (Low =:= "exec") orelse
        (Low =:= "actors") orelse
        (Low =:= "jit") orelse
        (Low =:= "try") orelse
        (Low =:= "dyn") orelse
        (Low =:= "ffi")).

%% Recognize an effect variable (!e): '!' followed by a non-builtin-cap, non-pure, non-unique-base name.
xan_eff_var_p(X) ->
    case al_truthy(xan_name_sym_p(X)) of
        true ->
            begin
                Raw = al_str(X),
                case (al_len(Raw) > 1) of
                    true ->
                        case (al_at(Raw, 0) =:= 33) of
                            true ->
                                case (not al_truthy(xan_has_slash_p(Raw))) of
                                    true ->
                                        begin
                                            Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                                            ((not (Low =:= "pure")) andalso
                                                (not al_truthy(xan_cap_name_valid_p(Low))) andalso
                                                (not al_truthy(xan_bang_base_p(Low))))
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Detect whether a header token is a capability annotation (!cap or (!cap ...)).
xan_cap_form_p(C0) ->
    case xan_sym_bang_p(C0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(C0) andalso C0 =/= []) of true -> xan_sym_bang_p(al_car(C0)); false -> nil end
    end.

%% Parse a single capability symbol or in-scope effect variable, rejecting removed !pure and undeclared effects.
xan_parse_one_cap(Sym, EpSet) ->
    case (not is_atom(Sym)) of
        true -> xan_err_cat("Unknown capability annotation: ", al_str(Sym));
        false ->
            Raw = al_str(Sym),
            case ((al_len(Raw) < 2) orelse (not (al_at(Raw, 0) =:= 33))) of
                true -> xan_err_cat("Unknown capability annotation: ", Raw);
                false ->
                    Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                    case (Low =:= "pure") of
                        true -> al_cons(nil, "Capability error: functions are pure by default; !pure is removed");
                        false -> case al_truthy(xan_cap_name_valid_p(Low)) of
                            true -> al_cons(true, Low);
                            false -> case (al_truthy(xan_eff_var_p(Sym)) andalso
                                (not (EpSet =:= nil orelse EpSet =:= [])) andalso
                                maps:is_key(Sym, EpSet)) of
                                true -> al_cons(true, string:lowercase(Raw));
                                false -> xan_err_cat("Unknown capability annotation: ", Raw)
                            end
                        end
                    end
            end
    end.

%% Validate and format a parenthesized list of capability annotations and in-scope effect variables.
xan_parse_cap_list_loop(Xs, Hasother, Acc, EpSet) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Hasother =:= nil orelse Hasother =:= []) of
            true -> al_cons(nil, "Unknown capability annotation: empty capability list");
            false -> al_cons(true, al_vec([effect, nil, bytes_concat(lists:reverse(al_cons(")", Acc)))]))
        end;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(nil, "Unknown capability annotation: invalid capability list");
            false -> xan_let_ok(
                (pr(xan_parse_one_cap(al_car(Xs), EpSet)))(),
                [begin
                    Sep = case al_null(al_cdr(Acc)) of
                        true -> "";
                        false -> " "
                    end,
                    Nacc = [al_str(al_car(Xs)) | al_cons(Sep, Acc)],
                    xan_parse_cap_list_loop(al_cdr(Xs), true, Nacc, EpSet)
                end]
            )
        end
    end.

%% Parse a function header capability clause into (vec cap-mode cap-err cap-spec).
xan_parse_fn_cap_spec(C0, EpSet) ->
    case is_atom(C0) of
        true -> Pr = xan_parse_one_cap(C0, EpSet),
        case al_null(al_car(Pr)) of
            true -> al_vec([effect, al_cdr(Pr), al_str(C0)]);
            false -> al_vec([effect, nil, al_str(C0)])
        end;
        false -> case ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xan_proper_list_p(C0))) of
            true -> Res = xan_parse_cap_list_loop(C0, nil, ["("], EpSet),
            case al_null(al_car(Res)) of
                true -> al_vec([effect, al_cdr(Res), ""]);
                false -> al_cdr(Res)
            end;
            false -> al_vec([effect, "Unknown capability annotation: invalid capability spec", ""])
        end
    end.

%% Validate every item in a non-empty (fn (...) R (!c1 !e ...)) effect list (rejecting !pure and undeclared !e).
xan_valid_fn_eff_list_p(Xs, EpSet) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> C = al_car(Xs),
            case (not is_atom(C)) of
                true -> nil;
                false ->
                    Raw = al_str(C),
                    case ((al_len(Raw) < 2) orelse (not (al_at(Raw, 0) =:= 33))) of
                        true -> nil;
                        false ->
                            Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                            case (al_truthy(xan_cap_name_valid_p(Low)) orelse
                                (al_truthy(xan_eff_var_p(C)) andalso
                                    (not (EpSet =:= nil orelse EpSet =:= [])) andalso
                                    maps:is_key(C, EpSet))) of
                                true -> xan_valid_fn_eff_list_p(al_cdr(Xs), EpSet);
                                false -> nil
                            end
                    end
            end
        end
    end.

%% Validate the 3rd effect argument of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e ...).
xan_valid_fn_eff_p(Eff, EpSet) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> true;
        false -> case is_atom(Eff) of
            true -> Raw = al_str(Eff),
            case ((al_len(Raw) < 2) orelse (not (al_at(Raw, 0) =:= 33))) of
                true -> nil;
                false ->
                    Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                    case (Low =:= "pure") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xan_cap_name_valid_p(Low) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(xan_eff_var_p(Eff)) of
                                        true ->
                                            ((not (EpSet =:= nil orelse EpSet =:= [])) andalso maps:is_key(Eff, EpSet));
                                        false -> nil
                                    end
                            end
                    end
            end;
            false -> case ((is_list(Eff) andalso Eff =/= []) andalso al_truthy(xan_proper_list_p(Eff))) of
                true -> xan_valid_fn_eff_list_p(Eff, EpSet);
                false -> nil
            end
        end
    end.

%% Compare two strings lexicographically by byte value for deterministic effect-set canonicalization.
xan_str_lt_loop(A, B, I, Na, Nb) ->
    case ((I >= Na) andalso (I >= Nb)) of
        true -> nil;
        false -> case (I >= Na) of
            true -> true;
            false -> case (I >= Nb) of
                true -> nil;
                false -> case (al_at(A, I) < al_at(B, I)) of
                    true -> true;
                    false -> case (al_at(A, I) > al_at(B, I)) of
                        true -> nil;
                        false -> xan_str_lt_loop(A, B, al_wrap((I + 1)), Na, Nb)
                    end
                end
            end
        end
    end.

%% Insert a lowercased effect name into a strictly sorted deduplicated list.
xan_insert_str_sorted(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [S];
        false -> case (S =:= al_car(Xs)) of
            true -> Xs;
            false -> case al_truthy(xan_str_lt_loop(S, al_car(Xs), 0, al_len(S), al_len(al_car(Xs)))) of
                true -> al_cons(S, Xs);
                false -> al_cons(al_car(Xs), xan_insert_str_sorted(S, al_cdr(Xs)))
            end
        end
    end.

%% Fold a list of validated effect tokens into a sorted deduplicated list of lowercased effect names.
xan_norm_fn_eff_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xan_norm_fn_eff_list(al_cdr(Xs), xan_insert_str_sorted(string:lowercase(al_str(al_car(Xs))), Acc))
    end.

%% Recognize the ':when' guard keyword inside match clauses.
xan_when_kw_p(X) ->
    (is_atom(X) andalso (string:lowercase(al_str(X)) =:= ":when")).

%% Decompose a match clause into validity flag, pattern, optional :when guard, and body expressions.
xan_split_match_clause(Cl) ->
    case ((not (is_list(Cl) andalso Cl =/= [])) orelse (not al_truthy(xan_proper_list_p(Cl)))) of
        true -> al_vec([nil, nil, nil, nil, nil]);
        false ->
            Pat = al_car(Cl),
            Rest = al_cdr(Cl),
            case ((is_list(Rest) andalso Rest =/= []) andalso al_truthy(xan_when_kw_p(al_car(Rest)))) of
                true -> case (al_pairp(al_cdr(Rest)) andalso al_pairp(al_cdr(al_cdr(Rest)))) of
                    true -> al_vec([true, Pat, true, al_nth(1, Rest), al_cdr(al_cdr(Rest))]);
                    false -> al_vec([nil, nil, nil, nil, nil])
                end;
                false -> case (Rest =:= nil orelse Rest =:= []) of
                    true -> al_vec([nil, nil, nil, nil, nil]);
                    false -> al_vec([true, Pat, nil, true, Rest])
                end
            end
    end.

%% Recognize all Alien special forms and top-level keywords that cannot be redefined or used as bare values.
xan_special_head_p(Op) ->
    case xan_pure_special_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xan_special_decl_head_p(Op)
    end.

%% Recognize the non-expression special heads: ->>, definition, declaration, module, and contract keywords.
% local
xan_special_decl_head_p(Op) ->
    case Op of
        '->>' -> true;
        def -> true;
        defun -> true;
        'def-' -> true;
        'defun-local' -> true;
        struct -> true;
        defstruct -> true;
        data -> true;
        law -> true;
        'bidi-law' -> true;
        'verify-theorem' -> true;
        module -> true;
        import -> true;
        export -> true;
        'extern-c' -> true;
        'export-c' -> true;
        requires -> true;
        ensures -> true;
        decreases -> true;
        _ -> nil
    end.

%% Recognize all top-level and module-level function definition heads.
xan_def_head_p(Hd) ->
    ((Hd =:= def) orelse (Hd =:= defun) orelse (Hd =:= 'def-') orelse (Hd =:= 'defun-local')).

%% Recognize pure special forms permitted inside verified pure expressions.
xan_pure_special_p(Op) ->
    case Op of
        quote -> true;
        '__xa_vec_lit' -> true;
        '__xan_float' -> true;
        'if' -> true;
        'let' -> true;
        'par-let' -> true;
        'let*' -> true;
        'mv-let' -> true;
        bind -> true;
        values -> true;
        progn -> true;
        'with-arena' -> true;
        'and' -> true;
        'or' -> true;
        'cond' -> true;
        'case' -> true;
        match -> true;
        lambda -> true;
        _ -> nil
    end.

%% Identify effectful, mutating, concurrency, dynamic-dispatch, and unmodeled float-reduction ops forbidden in pure code.
xan_impure_op_p(Sym) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            Raw = string:lowercase(al_str(Sym)),
            S = case ((al_len(Raw) > 7) andalso (al_sub(Raw, 0, 7) =:= "__xa_b_")) of
                true -> al_sub(Raw, 7, al_len(Raw));
                false -> Raw
            end,
            ((S =:= "defvar") orelse
                (S =:= "setq") orelse
                (S =:= "while") orelse
                (S =:= "print") orelse
                (S =:= "print-err") orelse
                (S =:= "write-stdout") orelse
                (S =:= "read-file") orelse
                (S =:= "write-file") orelse
                (S =:= "append-file") orelse
                (S =:= "bytes-write-file") orelse
                (S =:= "bytes-patch-u32") orelse
                (S =:= "read-line") orelse
                (S =:= "mmap-file") orelse
                (S =:= "cli-args") orelse
                (S =:= "spawn") orelse
                (S =:= "pmap") orelse
                (S =:= "pmap-vec") orelse
                (S =:= "pfold") orelse
                (S =:= "par-run") orelse
                (S =:= "future") orelse
                (S =:= "force") orelse
                (S =:= "futurep") orelse
                (S =:= "spawn-future") orelse
                (S =:= "await") orelse
                (S =:= "self") orelse
                (S =:= "send") orelse
                (S =:= "recv") orelse
                (S =:= "recv-timeout") orelse
                (S =:= "recv-match") orelse
                (S =:= "monitor") orelse
                (S =:= "demonitor") orelse
                (S =:= "make-pid") orelse
                (S =:= "spawn-link") orelse
                (S =:= "spawn-monitor") orelse
                (S =:= "trap-exit") orelse
                (S =:= "__xa_recv_stash_take") orelse
                (S =:= "__xa_recv_stash_put") orelse
                (S =:= "__xa_recv_deadline") orelse
                (S =:= "__xa_recv_mbox_raw") orelse
                (S =:= "xa-write-elf-raw") orelse
                (S =:= "xa-try") orelse
                (S =:= "error") orelse
                (S =:= "return-val") orelse
                (S =:= "catch-return") orelse
                (S =:= "apply") orelse
                (S =:= "funcall") orelse
                (S =:= "map-fold") orelse
                (S =:= "sys-argv") orelse
                (S =:= "sys-stat") orelse
                (S =:= "sys-lstat") orelse
                (S =:= "sys-readlink") orelse
                (S =:= "sys-getcwd") orelse
                (S =:= "sys-mkdir") orelse
                (S =:= "sys-rename") orelse
                (S =:= "sys-unlink") orelse
                (S =:= "sys-time-ns") orelse
                (S =:= "sys-wall-seconds") orelse
                (S =:= "sys-readdir") orelse
                (S =:= "sys-exec") orelse
                (S =:= "proc-spawn") orelse
                (S =:= "proc-write") orelse
                (S =:= "proc-read-line") orelse
                (S =:= "proc-wait") orelse
                (S =:= "unix-listen") orelse
                (S =:= "unix-accept") orelse
                (S =:= "unix-connect") orelse
                (S =:= "unix-read-line") orelse
                (S =:= "unix-read-line-bounded") orelse
                (S =:= "unix-write") orelse
                (S =:= "unix-write-bounded") orelse
                (S =:= "unix-close") orelse
                (S =:= "node-listen") orelse
                (S =:= "node-connect") orelse
                (S =:= "xa-jit-call") orelse
                (S =:= "xa-jit-sandbox") orelse
                (S =:= "xa-jit-sandbox-stats") orelse
                (S =:= "xa-jit-sandbox-isolated") orelse
                (S =:= "f64-vec-make") orelse
                (S =:= "f64-vec-from-list") orelse
                (S =:= "f64-vec-len") orelse
                (S =:= "f64-vec-ref") orelse
                (S =:= "f64-vec-set") orelse
                (S =:= "f64-vec-add") orelse
                (S =:= "f64-vec-mul") orelse
                (S =:= "f64-vec-scale") orelse
                (S =:= "f64-vec-axpy") orelse
                (S =:= "f64-vec-dot") orelse
                (S =:= "f64-vec-sum") orelse
                (S =:= "f32-vec-dot") orelse
                (S =:= "f32-vec-sum") orelse
                (S =:= "ffi-ptr-add") orelse
                (S =:= "ffi-read-bytes") orelse
                (S =:= "ffi-write-bytes") orelse
                (S =:= "ffi-read-str") orelse
                (S =:= "ffi-read-cstr") orelse
                (S =:= "ffi-read-i64") orelse
                (S =:= "ffi-read-i64-fx") orelse
                (S =:= "ffi-write-i64") orelse
                (S =:= "ffi-read-i32") orelse
                (S =:= "ffi-read-u32") orelse
                (S =:= "ffi-write-i32") orelse
                (S =:= "ffi-read-f64") orelse
                (S =:= "ffi-write-f64") orelse
                (S =:= "ffi-read-f32") orelse
                (S =:= "ffi-write-f32") orelse
                (S =:= "ffi-read-u32-be") orelse
                (S =:= "ffi-write-u32-be") orelse
                (S =:= "ffi-read-u64-be") orelse
                (S =:= "ffi-write-u64-be") orelse
                (S =:= "ffi-read-u8") orelse
                (S =:= "ffi-write-u8") orelse
                (S =:= "ffi-memcpy") orelse
                (S =:= "ffi-memset") orelse
                (S =:= "ffi-find-json-special") orelse
                (S =:= "ffi-skip-json-ws") orelse
                (S =:= "ffi-span-eq") orelse
                (S =:= "ffi-memeq") orelse
                (S =:= "ffi-copy-at") orelse
                (S =:= "ffi-scan-copy-json-str") orelse
                (S =:= "ffi-parse-i64-to") orelse
                (S =:= "ffi-parse-f64-to") orelse
                (S =:= "ffi-read-leb128-to") orelse
                (S =:= "ffi-read-zigzag-to") orelse
                (S =:= "ffi-read-zigzag-array") orelse
                (S =:= "ffi-write-i64-dec") orelse
                (S =:= "ffi-write-leb128") orelse
                (S =:= "ffi-write-zigzag") orelse
                (S =:= "ffi-write-zigzag-from") orelse
                (S =:= "ffi-write-zigzag-array") orelse
                (S =:= "ffi-read-f64-vec") orelse
                (S =:= "ffi-read-f64-vec-into!") orelse
                (S =:= "ffi-write-f64-vec") orelse
                (S =:= "ffi-read-i64-vec") orelse
                (S =:= "ffi-write-i64-vec") orelse
                (S =:= "ffi-f64-dot-ptr") orelse
                (S =:= "ffi-f64-dot-norm-ptr") orelse
                (S =:= "ffi-alloc-buf") orelse
                (S =:= "ffi-free-buf") orelse
                (S =:= "ffi-state-get") orelse
                (S =:= "ffi-state-set") orelse
                (S =:= "ffi-secret-alloc") orelse
                (S =:= "ffi-zeroize!") orelse
                (S =:= "ffi-ext-bytes-wrap") orelse
                (S =:= "mut-bytes-set-u8!") orelse
                (S =:= "mut-bytes-set-u16!") orelse
                (S =:= "mut-bytes-set-u32!") orelse
                (S =:= "mut-bytes-set-i64!") orelse
                (S =:= "mut-bytes-fill!") orelse
                (S =:= "mut-bytes-copy-from!") orelse
                (S =:= "mut-bytes-swizzle4!") orelse
                (S =:= "mut-bytes-color-conv!") orelse
                (S =:= "mut-bytes-png-unfilter-row!") orelse
                (S =:= "mut-bytes-yuv420-to-rgba!") orelse
                (S =:= "sys-fd-read-ptr") orelse
                (S =:= "sys-fd-read-exact-ptr") orelse
                (S =:= "sys-fd-write-ptr") orelse
                (S =:= "sys-fd-read-bytes") orelse
                (S =:= "sys-fd-write-bytes"))
    end.

%% Allowlist of pure built-in functions permitted during the static purity audit.
xan_pure_builtin_p(Op) ->
    case Op of
        '+' -> true;
        '-' -> true;
        '*' -> true;
        '/' -> true;
        mod -> true;
        'fx+' -> true;
        'fx-' -> true;
        'fx*' -> true;
        'fx/' -> true;
        fxmod -> true;
        fxand -> true;
        fxor -> true;
        fxxor -> true;
        fxshl -> true;
        fxshr -> true;
        '<' -> true;
        '>' -> true;
        '<=' -> true;
        '>=' -> true;
        '=' -> true;
        'fx<' -> true;
        'fx>' -> true;
        'fx<=' -> true;
        'fx>=' -> true;
        'fx=' -> true;
        eq -> true;
        equal -> true;
        cons -> true;
        car -> true;
        cdr -> true;
        cadr -> true;
        cddr -> true;
        caar -> true;
        cdar -> true;
        list -> true;
        append -> true;
        reverse -> true;
        length -> true;
        nth -> true;
        assoc -> true;
        member -> true;
        null -> true;
        'not' -> true;
        pairp -> true;
        numberp -> true;
        symbolp -> true;
        stringp -> true;
        fixnump -> true;
        vecp -> true;
        pvecp -> true;
        mapp -> true;
        pidp -> true;
        f64p -> true;
        slicep -> true;
        strbufp -> true;
        'ext-bytes-p' -> true;
        'mut-bytes-p' -> true;
        functionp -> true;
        'i64-vecp' -> true;
        'f64-vecp' -> true;
        'f32-vecp' -> true;
        'i32-vecp' -> true;
        'u8-vecp' -> true;
        vec -> true;
        'vec-make' -> true;
        'vec-ref' -> true;
        'vec-set' -> true;
        'vec-len' -> true;
        'vec-get-or' -> true;
        'vec-append' -> true;
        'vec-push' -> true;
        'vec-sub' -> true;
        'vec-take' -> true;
        'vec-drop' -> true;
        'vec-tail' -> true;
        'pvec-empty' -> true;
        'pvec-len' -> true;
        'pvec-ref' -> true;
        'pvec-set' -> true;
        'pvec-push' -> true;
        'pvec-get-or' -> true;
        'list-head-or' -> true;
        'try-parse-lisp' -> true;
        'i64-vec-make' -> true;
        'i64-vec-from-list' -> true;
        'i64-vec-len' -> true;
        'i64-vec-ref' -> true;
        'i64-vec-set' -> true;
        'i64-vec-sum' -> true;
        'f32-vec-make' -> true;
        'f32-vec-from-list' -> true;
        'f32-vec-len' -> true;
        'f32-vec-ref' -> true;
        'f32-vec-set' -> true;
        'f32-vec-add' -> true;
        'f32-vec-scale' -> true;
        'i32-vec-make' -> true;
        'i32-vec-from-list' -> true;
        'i32-vec-len' -> true;
        'i32-vec-ref' -> true;
        'i32-vec-set' -> true;
        'i32-vec-add' -> true;
        'i32-vec-dot' -> true;
        'i32-vec-sum' -> true;
        'u8-vec-make' -> true;
        'u8-vec-from-list' -> true;
        'u8-vec-len' -> true;
        'u8-vec-ref' -> true;
        'u8-vec-set' -> true;
        'u8-vec-find' -> true;
        'u8-vec-sum' -> true;
        'make-map' -> true;
        map -> true;
        'map-get' -> true;
        'map-get-or' -> true;
        'map-put' -> true;
        'map-has' -> true;
        'map-del' -> true;
        'map-len' -> true;
        get -> true;
        'get-or' -> true;
        put -> true;
        has -> true;
        del -> true;
        'string-length' -> true;
        'string-append' -> true;
        cat -> true;
        substring -> true;
        sub -> true;
        'char-code-at' -> true;
        byte -> true;
        'symbol-to-string' -> true;
        'string-to-symbol' -> true;
        sym -> true;
        'number-to-string' -> true;
        str -> true;
        'string-to-number' -> true;
        int -> true;
        f64 -> true;
        len -> true;
        at -> true;
        _ -> nil
    end.

%% Reserve the native byte and word primitives without treating them as proved or exempting their range checks.
xan_reserved_op_p(Sym) ->
    case xan_special_head_p(Sym) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xan_pure_builtin_p(Sym) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xan_impure_op_p(Sym) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Sym =:= 'bytes-find-non-ascii') of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Sym =:= 'u8-vec-copy-str') of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case Sym of
                                                AlCase_1 when AlCase_1 =:= 'u8-vec-copy-str-2d'; AlCase_1 =:= 'u8-vec-blit-2d'; AlCase_1 =:= 'bytes-find-html-special'; AlCase_1 =:= 'bytes-u16-at'; AlCase_1 =:= 'bytes-u56-at'; AlCase_1 =:= 'bytes-u16be-at'; AlCase_1 =:= 'bytes-u32be-at'; AlCase_1 =:= fxmulhi; AlCase_1 =:= 'strbuf-push-u16!'; AlCase_1 =:= 'strbuf-push-u32!'; AlCase_1 =:= 'strbuf-push-u56!'; AlCase_1 =:= 'strbuf-push-u64!'; AlCase_1 =:= 'bytes-f64-at'; AlCase_1 =:= 'bytes-f32-at'; AlCase_1 =:= 'bytes-f64be-at'; AlCase_1 =:= 'bytes-ascii-upcase'; AlCase_1 =:= 'bytes-ascii-downcase'; AlCase_1 =:= 'bytes-xxh32'; AlCase_1 =:= 'bytes-xxh64'; AlCase_1 =:= 'bytes-xxh64-low'; AlCase_1 =:= 'strbuf-push-f64!'; AlCase_1 =:= 'strbuf-push-f32!'; AlCase_1 =:= 'vec-make'; AlCase_1 =:= 'f64->bits'; AlCase_1 =:= 'bits->f64'; AlCase_1 =:= 'f64-fma'; AlCase_1 =:= 'f32-fma'; AlCase_1 =:= 'f64-floor'; AlCase_1 =:= 'f64-ceil'; AlCase_1 =:= 'f64-trunc'; AlCase_1 =:= 'f16-bits->f32'; AlCase_1 =:= 'f32->f16-bits'; AlCase_1 =:= 'i64-popcnt'; AlCase_1 =:= 'i64-ctz'; AlCase_1 =:= 'i64-clz'; AlCase_1 =:= 'crc32-ieee-str'; AlCase_1 =:= 'crc32-ieee-u8-vec'; AlCase_1 =:= 'adler32-update'; AlCase_1 =:= 'adler32-combine'; AlCase_1 =:= 'u8-vec-u16-at'; AlCase_1 =:= 'u8-vec-u32-at'; AlCase_1 =:= 'u8-vec-u56-at'; AlCase_1 =:= 'u8-vec-set-u16'; AlCase_1 =:= 'u8-vec-set-u32'; AlCase_1 =:= 'u8-vec-set-u56'; AlCase_1 =:= 'u8-vec-copy'; AlCase_1 =:= 'u8-vec-fill'; AlCase_1 =:= 'u8-vec-eq-range' -> true;
                                                _ -> nil
                                            end
                                    end
                            end
                    end
            end
    end.

%% Module name validation & flattening
%% Validate the leading ASCII letter or underscore of a module-name path segment.
xan_mod_seg_start_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122)) orelse (C =:= 95)).

%% Validate subsequent characters (letter, digit, underscore, hyphen) in a module-name segment.
xan_mod_seg_char_p(C) ->
    case xan_mod_seg_start_p(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((C >= 48) andalso (C =< 57)) orelse (C =:= 45))
    end.

%% Validate dot-separated module name segments (up to 8 segments, no empty segments).
xan_mod_valid_name_loop(S, I, N, SegLen, SegCnt) ->
    case (I >= N) of
        true -> ((SegLen > 0) andalso (SegCnt =< 8));
        false ->
            C = al_at(S, I),
            case (C =:= 46) of
                true -> case ((SegLen =:= 0) orelse (SegCnt >= 8)) of
                    true -> nil;
                    false -> xan_mod_valid_name_loop(S, al_wrap((I + 1)), N, 0, al_wrap((SegCnt + 1)))
                end;
                false -> case (SegLen =:= 0) of
                    true -> case al_truthy(xan_mod_seg_start_p(C)) of
                        true -> xan_mod_valid_name_loop(S, al_wrap((I + 1)), N, 1, SegCnt);
                        false -> nil
                    end;
                    false -> case al_truthy(xan_mod_seg_char_p(C)) of
                        true -> xan_mod_valid_name_loop(S, al_wrap((I + 1)), N, al_wrap((SegLen + 1)), SegCnt);
                        false -> nil
                    end
                end
            end
    end.

%% Validate module name syntax (1..64 chars, valid dot-separated segments, no path traversal).
xan_mod_valid_name_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 1) of
                true ->
                    case (al_len(S) =< 64) of
                        true ->
                            xan_mod_valid_name_loop(S, 0, al_len(S), 0, 1);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Find the index of the final '/' byte in a symbol/module string, or -1 if none.
xan_last_slash_loop(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false ->
            xan_last_slash_loop(
                S,
                al_wrap((I + 1)),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Return true if a string contains a '/' qualified-reference separator.
xan_has_slash_p(S) ->
    (xan_last_slash_loop(S, 0, -1) >= 0).

%% Construct the flattened module-qualified symbol <module>__<name>.
xan_mod_qual_sym(Mname, Name) ->
    al_sym((Mname ++ "__" ++ Name)).

%% Fast-path check for whether a program contains any top-level module or import forms.
xan_mod_has_forms_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                ((al_car(F) =:= module) orelse (al_car(F) =:= import))) of
                true -> true;
                false -> xan_mod_has_forms_p(al_cdr(Forms))
            end
    end.

%% Parse a plain or parameterized struct/data/type header into (name . type-params).
xan_parse_type_header(Hdr) ->
    case al_truthy(xan_name_sym_p(Hdr)) of
        true -> [Hdr];
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xan_proper_list_p(Hdr)) andalso
            (xan_proper_list_len(Hdr) >= 2) andalso
            al_truthy(xan_name_sym_p(al_car(Hdr))) andalso
            al_truthy(xan_all_symbols_p(al_cdr(Hdr)))) of
            true -> Hdr;
            false -> nil
        end
    end.

%% Every entry of a def header's parameter list is a bare type or effect parameter, or a Wave-T9C
%% `(tyvar Trait ...)` trait-constraint entry; anything else leaves the header unreadable.
xan_hdr_params_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_null(xan_hdr_param_tv(al_car(Ps))) of
                true -> nil;
                false -> xan_hdr_params_ok_p(al_cdr(Ps))
            end
        end
    end.

%% Parse a plain or polymorphic def/defun/def- header into (name . type-params). Unlike a struct or data
%% header, a def header may also bind a constrained type parameter, so `(mx (a Ord))` is read here.
xan_parse_def_header(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= [])) andalso (not (Hdr =:= true))) of
        true -> [Hdr];
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xan_proper_list_p(Hdr)) andalso
            (xan_proper_list_len(Hdr) >= 2) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr))) andalso
            (not (al_car(Hdr) =:= true)) andalso
            al_truthy(xan_hdr_params_ok_p(al_cdr(Hdr)))) of
            true -> Hdr;
            false -> nil
        end
    end.

%% Split a def header's parameter tail at a Wave-T15 `:where` keyword into `(cons pre post)`: `post` is nil
%% without one and the `(:where c ...)` tail with one, so module flattening can read both halves.
xan_mod_where_split(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> [lists:reverse(Acc)];
        false -> case (al_car(Ps) =:= ':where') of
            true -> al_cons(lists:reverse(Acc), Ps);
            false -> xan_mod_where_split(al_cdr(Ps), al_cons(al_car(Ps), Acc))
        end
    end.

%% Read a def header that may carry a `:where` tail: `(cons hdr post)` with `hdr` the pre-`:where` header as
%% xan-parse-def-header reads it (nil when unreadable) and `post` the `(:where ...)` tail or nil.
xan_mod_parse_where_hdr(H) ->
    case ((is_list(H) andalso H =/= []) andalso al_truthy(xan_proper_list_p(H))) of
        true ->
            Sp = xan_mod_where_split(al_cdr(H), nil),
            al_cons(xan_parse_def_header(
    case al_null(al_car(Sp)) of
        true -> al_car(H);
        false -> al_cons(al_car(H), al_car(Sp))
    end
), al_cdr(Sp));
        false -> [xan_parse_def_header(H)]
    end.

%% Tail-recursively validate generic/function type parameters against builtins, sigils, slashes, and duplicates,
%% admitting Wave-T9B effect binders (!e) alongside value type parameters.
xan_validate_tparams_loop(Tps, Seen, Ctx) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> [true];
        false ->
            Tp = al_car(Tps),
            case ((not is_atom(Tp)) orelse (Tp =:= nil orelse Tp =:= []) orelse (Tp =:= true)) of
                true -> al_cons(nil, ("Invalid type parameter in " ++ Ctx ++ ": " ++ al_str(Tp)));
                false ->
                    Raw = al_str(Tp),
                    Low = string:lowercase(Raw),
                    case ((al_len(Raw) > 0) andalso (al_at(Raw, 0) =:= 33)) of
                        true -> case (not al_truthy(xan_eff_var_p(Tp))) of
                            true -> al_cons(nil, ("Invalid effect parameter '" ++ Raw ++ "' in " ++ Ctx));
                            false -> case maps:is_key(Low, Seen) of
                                true -> al_cons(nil, ("Duplicate effect parameter '" ++ Low ++ "' in " ++ Ctx));
                                false -> xan_validate_tparams_loop(al_cdr(Tps), al_put(Seen, Low, true), Ctx)
                            end
                        end;
                        false -> case ((al_len(Raw) =:= 0) orelse
                            al_truthy(xan_has_slash_p(Raw)) orelse
                            al_truthy(xan_builtin_type_name_p(Low))) of
                            true -> al_cons(nil, ("Invalid type parameter '" ++ Raw ++ "' in " ++ Ctx));
                            false -> case maps:is_key(Low, Seen) of
                                true -> al_cons(nil, ("Duplicate type parameter '" ++ Low ++ "' in " ++ Ctx));
                                false -> xan_validate_tparams_loop(al_cdr(Tps), al_put(Seen, Low, true), Ctx)
                            end
                        end
                    end
            end
    end.

%% Validate a list of type parameter symbols for struct, data, or type alias declarations.
xan_validate_tparams(Tps, Ctx) ->
    xan_validate_tparams_loop(Tps, #{}, Ctx).

%% Build the positional effect-binder flag list of a struct/data/type header, or nil when it binds no effects.
xan_tparam_epflags_loop(Tps, Any, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true ->
            case al_truthy(Any) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            E = xan_sym_bang_p(al_car(Tps)),
            xan_tparam_epflags_loop(
                al_cdr(Tps),
                case Any of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> E end,
                al_cons(E, Acc)
            )
    end.

%% Return the positional effect-binder flags of a type header so use sites can check each argument's position.
xan_tparam_epflags(Tps) ->
    xan_tparam_epflags_loop(Tps, nil, nil).

%% Encode a declared type's arity, folding in positional effect flags only when the header binds effect parameters.
xan_tmap_entry(Tps) ->
    Fl = xan_tparam_epflags(Tps),
    case (Fl =:= nil orelse Fl =:= []) of
        true -> xan_proper_list_len(Tps);
        false -> al_cons(xan_proper_list_len(Tps), Fl)
    end.

%% Encode a declared `data` type's arity and effect flags with a `'data` tag so type resolution can distinguish
%% generic ADTs from structs, containers and type aliases before `dmap` is built.
xan_tmap_entry_data(Tps) ->
    al_vec([data, xan_proper_list_len(Tps), xan_tparam_epflags(Tps)]).

%% Read the declared arity of a type name whose tmap entry may be a bare count, a pair, or a tagged data vector.
xan_tmap_arity(Tmap, Tn) ->
    V = maps:get(Tn, Tmap, nil),
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> al_at(V, 1);
        false -> case (is_list(V) andalso V =/= []) of
            true -> al_car(V);
            false -> V
        end
    end.

%% Read the positional effect-binder flags of a declared type name, or nil when it binds only value parameters.
xan_tmap_epflags(Tmap, Tn) ->
    V = maps:get(Tn, Tmap, nil),
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> al_at(V, 2);
        false -> case (is_list(V) andalso V =/= []) of
            true -> al_cdr(V);
            false -> nil
        end
    end.

%% True when `tn` is registered in `tmap` as a declared `data` (ADT) type.
xan_tmap_data_p(Tmap, Tn) ->
    ((not (Tmap =:= nil orelse Tmap =:= [])) andalso
        maps:is_key(Tn, Tmap) andalso
        al_vecp(maps:get(Tn, Tmap, nil)) andalso
        (al_at(maps:get(Tn, Tmap, nil), 0) =:= data)).

%% Type variable one def-header parameter binds: a bare symbol, or the head of a Wave-T9C trait-constraint
%% entry `(tyvar Trait ...)`. Anything else yields nil, which fails the header closed.
xan_hdr_param_tv(P) ->
    case is_atom(P) of
        true -> P;
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xan_proper_list_p(P)) andalso
            (xan_proper_list_len(P) >= 2) andalso
            is_atom(al_car(P)) andalso
            al_truthy(xan_all_symbols_p(al_cdr(P)))) of
            true -> al_car(P);
            false -> nil
        end
    end.

%% Tail-recursively split and validate polymorphic function header params into value type params and !e effect params.
xan_split_def_params_loop(Ps, SeenTp, SeenEp, Tps, Eps, Ctx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true | al_cons(lists:reverse(Tps), lists:reverse(Eps))];
        false ->
            P = xan_hdr_param_tv(al_car(Ps)),
            case ((not is_atom(P)) orelse (P =:= nil orelse P =:= []) orelse (P =:= true)) of
                true -> al_cons(nil, ("Invalid parameter in " ++ Ctx ++ ": " ++ al_str(al_car(Ps))));
                false ->
                    Raw = al_str(P),
                    Low = string:lowercase(Raw),
                    case ((al_len(Raw) > 0) andalso (al_at(Raw, 0) =:= 33)) of
                        true -> case (not al_truthy(xan_eff_var_p(P))) of
                            true -> al_cons(nil, ("Invalid effect parameter '" ++ Raw ++ "' in " ++ Ctx));
                            false -> case maps:is_key(Low, SeenEp) of
                                true -> al_cons(nil, ("Duplicate effect parameter '" ++ Low ++ "' in " ++ Ctx));
                                false -> xan_split_def_params_loop(al_cdr(Ps), SeenTp, al_put(SeenEp, Low, true), Tps, al_cons(P, Eps), Ctx)
                            end
                        end;
                        false -> case ((al_len(Raw) =:= 0) orelse
                            al_truthy(xan_has_slash_p(Raw)) orelse
                            al_truthy(xan_builtin_type_name_p(Low))) of
                            true -> al_cons(nil, ("Invalid type parameter '" ++ Raw ++ "' in " ++ Ctx));
                            false -> case maps:is_key(Low, SeenTp) of
                                true -> al_cons(nil, ("Duplicate type parameter '" ++ Low ++ "' in " ++ Ctx));
                                false -> xan_split_def_params_loop(al_cdr(Ps), al_put(SeenTp, Low, true), SeenEp, al_cons(P, Tps), Eps, Ctx)
                            end
                        end
                    end
            end
    end.

%% Split and validate def/def-/defun/defun-local header parameters into (tparams . eparams).
xan_split_def_params(Ps, Ctx) ->
    xan_split_def_params_loop(Ps, #{}, #{}, nil, nil, Ctx).

%% Return true if a token is the '&rest' variadic parameter keyword.
xan_rest_kw_p(X) ->
    (is_atom(X) andalso (string:lowercase(al_str(X)) =:= "&rest")).

%% Validate that an alias-expanded &rest parameter type is bare list or parameterized (list T).
xan_rest_type_valid_p(Ty) ->
    case is_atom(Ty) of
        true -> (string:lowercase(al_str(Ty)) =:= "list");
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xan_proper_list_p(Ty)) andalso
            (xan_proper_list_len(Ty) =:= 2) andalso
            is_atom(al_car(Ty))) of
            true -> (string:lowercase(al_str(al_car(Ty))) =:= "list");
            false -> nil
        end
    end.

%% Parse mixed bare symbol and typed (sym T) binder items for bind/mv-let, rejecting duplicates and malformed entries.
xan_parse_bind_specs_loop(Specs, Seen, Names, HasT, Acc, Ctx) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Names), lists:reverse(Acc), HasT]));
        false ->
            S = al_car(Specs),
            case (al_truthy(xan_name_sym_p(S)) andalso (not al_truthy(xan_rest_kw_p(S)))) of
                true -> case maps:is_key(S, Seen) of
                    true -> al_cons(nil, ("Duplicate binder '" ++ al_str(S) ++ "' in " ++ Ctx));
                    false ->
                        xan_parse_bind_specs_loop(
                            al_cdr(Specs),
                            al_put(Seen, S, true),
                            al_cons(S, Names),
                            HasT,
                            al_cons(al_vec([S, nil, nil]), Acc),
                            Ctx
                        )
                end;
                false -> case ((is_list(S) andalso S =/= []) andalso
                    al_truthy(xan_proper_list_p(S)) andalso
                    (xan_proper_list_len(S) =:= 2) andalso
                    al_truthy(xan_name_sym_p(al_car(S))) andalso
                    (not al_truthy(xan_rest_kw_p(al_car(S))))) of
                    true -> Nm = al_car(S),
                    Ty = al_car(al_cdr(S)),
                    case maps:is_key(Nm, Seen) of
                        true -> al_cons(nil, ("Duplicate binder '" ++ al_str(Nm) ++ "' in " ++ Ctx));
                        false ->
                            xan_parse_bind_specs_loop(
                                al_cdr(Specs),
                                al_put(Seen, Nm, true),
                                al_cons(Nm, Names),
                                true,
                                al_cons(al_vec([Nm, true, Ty]), Acc),
                                Ctx
                            )
                    end;
                    false -> al_cons(nil, ("Malformed binder in " ++ Ctx ++ ": " ++ al_str(S)))
                end
            end
    end.

%% Parse a non-empty bind/mv-let binder list into (vec names parsed-specs has-typed).
xan_parse_bind_specs(Specs, Ctx) ->
    case ((not al_truthy(xan_proper_list_p(Specs))) orelse (Specs =:= nil orelse Specs =:= [])) of
        true -> al_cons(nil, ("Malformed binder list in " ++ Ctx));
        false -> xan_parse_bind_specs_loop(Specs, #{}, nil, nil, nil, Ctx)
    end.

%% Parse one trailing &rest lambda parameter (bare xs or typed (xs T)), rejecting duplicates and extra items.
xan_parse_lambda_rest(Tail, Seen, Names, HasT, Acc, Ctx) ->
    case ((Tail =:= nil orelse Tail =:= []) orelse
        (not (is_list(Tail) andalso Tail =/= [])) orelse
        (not al_null(al_cdr(Tail)))) of
        true -> al_cons(nil, ("Malformed &rest parameter in " ++ Ctx ++ ": expected exactly one trailing parameter"));
        false ->
            P = al_car(Tail),
            case (al_truthy(xan_name_sym_p(P)) andalso (not al_truthy(xan_rest_kw_p(P)))) of
                true -> case maps:is_key(P, Seen) of
                    true -> al_cons(nil, ("Duplicate lambda parameter '" ++ al_str(P) ++ "' in " ++ Ctx));
                    false -> al_cons(true, al_vec([lists:reverse(al_cons(P, Names)), lists:reverse(Acc), HasT, true, al_vec([P, nil, nil])]))
                end;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    al_truthy(xan_proper_list_p(P)) andalso
                    (xan_proper_list_len(P) =:= 2) andalso
                    al_truthy(xan_name_sym_p(al_car(P))) andalso
                    (not al_truthy(xan_rest_kw_p(al_car(P))))) of
                    true -> Nm = al_car(P),
                    Ty = al_car(al_cdr(P)),
                    case maps:is_key(Nm, Seen) of
                        true -> al_cons(nil, ("Duplicate lambda parameter '" ++ al_str(Nm) ++ "' in " ++ Ctx));
                        false -> al_cons(true, al_vec([lists:reverse(al_cons(Nm, Names)), lists:reverse(Acc), true, true, al_vec([Nm, true, Ty])]))
                    end;
                    false -> al_cons(nil, ("Malformed &rest lambda parameter in " ++ Ctx ++ ": " ++ al_str(P)))
                end
            end
    end.

%% Parse mixed bare symbol, typed (sym T), and trailing &rest lambda params into (vec pnames pspecs has-typed has-rest rest-spec).
xan_parse_lambda_params_loop(Ps, Seen, Names, HasT, Acc, Ctx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Names), lists:reverse(Acc), HasT, nil, nil]));
        false ->
            P = al_car(Ps),
            case al_truthy(xan_rest_kw_p(P)) of
                true -> xan_parse_lambda_rest(al_cdr(Ps), Seen, Names, HasT, Acc, Ctx);
                false -> case al_truthy(xan_name_sym_p(P)) of
                    true -> case maps:is_key(P, Seen) of
                        true -> al_cons(nil, ("Duplicate lambda parameter '" ++ al_str(P) ++ "' in " ++ Ctx));
                        false ->
                            xan_parse_lambda_params_loop(
                                al_cdr(Ps),
                                al_put(Seen, P, true),
                                al_cons(P, Names),
                                HasT,
                                al_cons(al_vec([P, nil, nil]), Acc),
                                Ctx
                            )
                    end;
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        al_truthy(xan_proper_list_p(P)) andalso
                        (xan_proper_list_len(P) =:= 2) andalso
                        al_truthy(xan_name_sym_p(al_car(P))) andalso
                        (not al_truthy(xan_rest_kw_p(al_car(P))))) of
                        true -> Nm = al_car(P),
                        Ty = al_car(al_cdr(P)),
                        case maps:is_key(Nm, Seen) of
                            true -> al_cons(nil, ("Duplicate lambda parameter '" ++ al_str(Nm) ++ "' in " ++ Ctx));
                            false ->
                                xan_parse_lambda_params_loop(
                                    al_cdr(Ps),
                                    al_put(Seen, Nm, true),
                                    al_cons(Nm, Names),
                                    true,
                                    al_cons(al_vec([Nm, true, Ty]), Acc),
                                    Ctx
                                )
                        end;
                        false -> al_cons(nil, ("Malformed lambda parameter in " ++ Ctx ++ ": " ++ al_str(P)))
                    end
                end
            end
    end.

%% Parse (lambda params [-> RetType] body...) into (vec pnames pspecs has-typed has-ret ret-ty body has-rest rest-spec).
xan_split_lambda(Expr, Ctx) ->
    case ((not (is_list(Expr) andalso Expr =/= [])) orelse
        (not al_truthy(xan_proper_list_p(Expr))) orelse
        (xan_proper_list_len(Expr) < 3) orelse
        (not al_truthy(xan_proper_list_p(al_car(al_cdr(Expr)))))) of
        true -> al_cons(nil, ("Malformed lambda in " ++ Ctx));
        false ->
            xan_let_ok(
                (pv(xan_parse_lambda_params_loop(al_car(al_cdr(Expr)), #{}, nil, nil, nil, Ctx)))(),
                [begin
                    Rest = al_cdr(al_cdr(Expr)),
                    case ((is_list(Rest) andalso Rest =/= []) andalso al_truthy(xan_arrow_sym_p(al_car(Rest)))) of
                        true ->
                            case ((not al_pairp(al_cdr(Rest))) orelse (not al_pairp(al_cdr(al_cdr(Rest))))) of
                                true -> al_cons(nil, ("Malformed lambda return annotation or empty body in " ++ Ctx));
                                false ->
                                    al_cons(true, al_vec([
                    al_at(pv, 0),
                    al_at(pv, 1),
                    al_at(pv, 2),
                    true,
                    al_car(al_cdr(Rest)),
                    al_cdr(al_cdr(Rest)),
                    al_at(pv, 3),
                    al_at(pv, 4)
                ]))
                            end;
                        false ->
                            case (Rest =:= nil orelse Rest =:= []) of
                                true -> al_cons(nil, ("Empty lambda body in " ++ Ctx));
                                false -> al_cons(true, al_vec([al_at(pv, 0), al_at(pv, 1), al_at(pv, 2), nil, nil, Rest, al_at(pv, 3), al_at(pv, 4)]))
                            end
                    end
                end]
            )
    end.

%% Non-failing extractor collecting bound symbol names from mixed bare, typed (sym T), and &rest binder lists.
xan_extract_binder_names(Specs, Acc) ->
    case (not (is_list(Specs) andalso Specs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xan_rest_kw_p(al_car(Specs))) of
            true -> xan_extract_binder_names(al_cdr(Specs), Acc);
            false -> case is_atom(al_car(Specs)) of
                true -> xan_extract_binder_names(al_cdr(Specs), al_cons(al_car(Specs), Acc));
                false -> case (al_pairp(al_car(Specs)) andalso is_atom(al_car(al_car(Specs)))) of
                    true -> xan_extract_binder_names(al_cdr(Specs), al_cons(al_car(al_car(Specs)), Acc));
                    false -> xan_extract_binder_names(al_cdr(Specs), Acc)
                end
            end
        end
    end.

%% Register module-local struct field accessors and updaters while forbidding builtin shadowing.
xan_mod_add_struct_names(Nstr, Fields, Defmap) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(true, Defmap);
        false ->
            F0 = al_car(Fields),
            Fsym = case (is_list(F0) andalso F0 =/= []) of
                true -> al_car(F0);
                false -> F0
            end,
            case ((not is_atom(Fsym)) orelse
                (Fsym =:= nil orelse Fsym =:= []) orelse
                (Fsym =:= true) orelse
                al_truthy(xan_has_slash_p(al_str(Fsym)))) of
                true -> xan_err_cat("Module error: invalid struct field in ", Nstr);
                false ->
                    Fnm = string:lowercase(al_str(Fsym)),
                    GetNm = (Nstr ++ "-" ++ Fnm),
                    WithNm = (Nstr ++ "-with-" ++ Fnm),
                    case (al_truthy(xan_reserved_op_p(al_sym(GetNm))) orelse
                        al_truthy(xan_reserved_op_p(al_sym(WithNm)))) of
                        true -> xan_err_cat("Module error: struct accessor/updater shadows builtin in ", Nstr);
                        false ->
                            D1 = al_put(Defmap, GetNm, true),
                            D2 = al_put(D1, WithNm, true),
                            xan_mod_add_struct_names(Nstr, al_cdr(Fields), D2)
                    end
            end
    end.

%% Register module-local ADT variant field accessors while forbidding builtin shadowing.
xan_mod_add_data_var_fields(Vn, Fspecs, Defmap) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> al_cons(true, Defmap);
        false ->
            F0 = al_car(Fspecs),
            Fsym = case (is_list(F0) andalso F0 =/= []) of
                true -> al_car(F0);
                false -> F0
            end,
            case ((not is_atom(Fsym)) orelse
                (Fsym =:= nil orelse Fsym =:= []) orelse
                (Fsym =:= true) orelse
                al_truthy(xan_has_slash_p(al_str(Fsym)))) of
                true -> xan_err_cat("Module error: invalid field in variant ", Vn);
                false ->
                    AccNm = (Vn ++ "-" ++ string:lowercase(al_str(Fsym))),
                    case al_truthy(xan_reserved_op_p(al_sym(AccNm))) of
                        true -> al_cons(nil, ("Module error: variant accessor '" ++ AccNm ++ "' shadows builtin"));
                        false -> xan_mod_add_data_var_fields(Vn, al_cdr(Fspecs), al_put(Defmap, AccNm, true))
                    end
            end
    end.

%% Register module-local ADT variant constructors, predicates, and nullary/ctor tags.
xan_mod_add_data_vars(Tname, Vars, Defmap, Adtset) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> [true | al_cons(Defmap, Adtset)];
        false ->
            V = al_car(Vars),
            Vsym = case is_atom(V) of
                true -> V;
                false -> case (is_list(V) andalso V =/= []) of
                    true -> al_car(V);
                    false -> nil
                end
            end,
            case ((not is_atom(Vsym)) orelse
                (Vsym =:= nil orelse Vsym =:= []) orelse
                (Vsym =:= true) orelse
                al_truthy(xan_has_slash_p(al_str(Vsym)))) of
                true -> xan_err_cat("Module error: invalid variant in ", Tname);
                false ->
                    Vn = string:lowercase(al_str(Vsym)),
                    Fspecs = case is_atom(V) of
                        true -> nil;
                        false -> case al_truthy(xan_proper_list_p(al_cdr(V))) of
                            true -> al_cdr(V);
                            false -> nil
                        end
                    end,
                    case (al_truthy(xan_reserved_op_p(Vsym)) orelse al_truthy(xan_reserved_op_p(al_sym((Vn ++ "-p"))))) of
                        true -> al_cons(nil, ("Module error: variant '" ++ Vn ++ "' shadows builtin/special op"));
                        false ->
                            D1 = al_put(al_put(Defmap, (Vn ++ "-p"), true), Vn, true),
                            xan_let_ok(
                                (fr(xan_mod_add_data_var_fields(Vn, Fspecs, D1)))(),
                                [begin
                                    A1 = al_put(Adtset, Vn, case (Fspecs =:= nil orelse Fspecs =:= []) of
                                    true -> nullary;
                                    false -> ctor
                                end),
                                    xan_mod_add_data_vars(Tname, al_cdr(Vars), fr, A1)
                                end]
                            )
                    end
            end
    end.

%% Collect and validate symbol names from an (export ...) declaration, keeping each distinct name once.
xan_mod_collect_exps(Syms, Mname, Exps, Seen) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> [true | al_cons(Exps, Seen)];
        false ->
            S = al_car(Syms),
            case ((not is_atom(S)) orelse
                (S =:= nil orelse S =:= []) orelse
                (S =:= true) orelse
                al_truthy(xan_has_slash_p(al_str(S)))) of
                true -> xan_err_cat("Module error: invalid export in module ", Mname);
                false ->
                    Nm = string:lowercase(al_str(S)),
                    case maps:is_key(Nm, Seen) of
                        true -> xan_mod_collect_exps(al_cdr(Syms), Mname, Exps, Seen);
                        false -> xan_mod_collect_exps(al_cdr(Syms), Mname, al_cons(Nm, Exps), al_put(Seen, Nm, true))
                    end
            end
    end.

%% A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
xan_mod_assoc_entry_p(E) ->
    ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E))) andalso
        (string:lowercase(al_str(al_car(E))) =:= ":type")).

%% Lowercased name an associated type declaration `(:type Name Bound ...)` introduces into its module's type
%% scope (exported and imported as `m/Name`, like the compiler); a missing, qualified or builtin name fails.
xan_mod_assoc_name(E, Mname) ->
    Nm = case al_pairp(al_cdr(E)) of
        true -> al_car(al_cdr(E));
        false -> nil
    end,
    case ((not is_atom(Nm)) orelse
        (Nm =:= nil orelse Nm =:= []) orelse
        (Nm =:= true) orelse
        al_truthy(xan_has_slash_p(al_str(Nm)))) of
        true -> xan_err_cat("Module error: malformed associated type in module ", Mname);
        false -> case al_truthy(xan_decl_reserved_type_name_p(string:lowercase(al_str(Nm)))) of
            true -> al_cons(nil, ("Module error: associated type '" ++ string:lowercase(al_str(Nm)) ++ "' shadows a builtin type name in module " ++ Mname));
            false -> al_cons(true, string:lowercase(al_str(Nm)))
        end
    end.

%% Register the names a module-scoped trait declaration introduces: the trait name itself, so an impl and a
%% bound can resolve it like a type, and every method name, so a call inside the module qualifies to it.
xan_mod_scan_trait_items(Items, Mname, Defmap, Typmap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> [true | al_cons(Defmap, Typmap)];
        false -> case (is_atom(al_car(Items)) andalso
            (string:lowercase(al_str(al_car(Items))) =:= ":super") andalso
            al_pairp(al_cdr(Items))) of
            true -> xan_mod_scan_trait_items(al_cdr(al_cdr(Items)), Mname, Defmap, Typmap);
            false -> case (not (al_pairp(al_car(Items)) andalso
                al_truthy(xan_proper_list_p(al_car(Items))) andalso
                is_atom(al_car(al_car(Items))))) of
                true -> xan_err_cat("Module error: malformed trait member in module ", Mname);
                false -> case al_truthy(xan_mod_assoc_entry_p(al_car(Items))) of
                    true -> xan_let_ok(
                        (an(xan_mod_assoc_name(al_car(Items), Mname)))(),
                        [xan_mod_scan_trait_items(al_cdr(Items), Mname, Defmap, al_put(Typmap, an, true))]
                    );
                    false -> It = al_car(Items),
                    Msym = case al_truthy(xan_def_head_p(al_car(It))) of
                        true ->
                            case al_pairp(al_cdr(It)) of
                                true -> al_car(al_cdr(It));
                                false -> nil
                            end;
                        false -> al_car(It)
                    end,
                    case ((not is_atom(Msym)) orelse
                        (Msym =:= nil orelse Msym =:= []) orelse
                        (Msym =:= true) orelse
                        al_truthy(xan_has_slash_p(al_str(Msym))) orelse
                        al_truthy(xan_reserved_op_p(Msym))) of
                        true -> xan_err_cat("Module error: invalid trait method name in module ", Mname);
                        false ->
                            xan_mod_scan_trait_items(
                                al_cdr(Items),
                                Mname,
                                al_put(Defmap, string:lowercase(al_str(Msym)), true),
                                Typmap
                            )
                    end
                end
            end
        end
    end.

%% True when every entry of a trait header's parameter list is a non-nil symbol; the Wave-T15 trait pass still
%% checks distinctness, keywords and reserved spellings after flattening, as it does for a top-level trait.
xan_mod_tyvar_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (not (al_car(Xs) =:= true)))) of
            true -> nil;
            false -> xan_mod_tyvar_list_p(al_cdr(Xs))
        end
    end.

%% Validate a module-scoped trait header and index the names it contributes to its module's scope.
xan_mod_scan_trait(F, Mname, Defmap, Typmap) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xan_proper_list_p(Hdr)) andalso
        (xan_proper_list_len(Hdr) >= 2) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))) andalso
        (not (al_car(Hdr) =:= true)) andalso
        (not al_truthy(xan_has_slash_p(al_str(al_car(Hdr))))) andalso
        al_truthy(xan_mod_tyvar_list_p(al_cdr(Hdr))))) of
        true -> xan_err_cat("Module error: malformed trait header in module ", Mname);
        false ->
            Tn = string:lowercase(al_str(al_car(Hdr))),
            case al_truthy(xan_decl_reserved_type_name_p(Tn)) of
                true -> al_cons(nil, ("Module error: trait '" ++ Tn ++ "' shadows a builtin type name in module " ++ Mname));
                false -> xan_mod_scan_trait_items(al_cdr(al_cdr(F)), Mname, Defmap, al_put(Typmap, Tn, true))
            end
    end.

%% Scan module body -> (cons t (vec exps defmap typmap adtset imps))
xan_mod_scan_body(Body, Mname, Exps, Expseen, Defmap, Typmap, Adtset, Imps) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Exps), Defmap, Typmap, Adtset, lists:reverse(Imps)]));
        false ->
            F = al_car(Body),
            case ((not (is_list(F) andalso F =/= [])) orelse
                (not al_truthy(xan_proper_list_p(F))) orelse
                (not is_atom(al_car(F)))) of
                true -> xan_err_cat("Module error: malformed form inside module ", Mname);
                false ->
                    Hd = al_car(F),
                    case (Hd =:= module) of
                        true -> al_cons(nil, "Module error: nested modules are not allowed");
                        false -> case (Hd =:= import) of
                            true -> case (al_null(al_cdr(F)) orelse
                                (not is_atom(al_car(al_cdr(F)))) orelse
                                (not al_truthy(xan_mod_valid_name_p(string:lowercase(al_str(al_car(al_cdr(F)))))))) of
                                true -> xan_err_cat("Module error: invalid import inside module ", Mname);
                                false -> xan_mod_scan_body(al_cdr(Body), Mname, Exps, Expseen, Defmap, Typmap, Adtset, al_cons(F, Imps))
                            end;
                            false -> case (Hd =:= export) of
                                true -> xan_let_ok(
                                    (er(xan_mod_collect_exps(al_cdr(F), Mname, Exps, Expseen)))(),
                                    [xan_mod_scan_body(al_cdr(Body), Mname, al_car(er), al_cdr(er), Defmap, Typmap, Adtset, Imps)]
                                );
                                false -> case al_truthy(xan_def_head_p(Hd)) of
                                    true -> Hdr = case al_pairp(al_cdr(F)) of
                                        true -> al_car(xan_mod_parse_where_hdr(al_car(al_cdr(F))));
                                        false -> nil
                                    end,
                                    case ((xan_proper_list_len(F) < 4) orelse
                                        (Hdr =:= nil orelse Hdr =:= []) orelse
                                        al_truthy(xan_has_slash_p(al_str(al_car(Hdr)))) orelse
                                        (not al_truthy(xan_proper_list_p(al_nth(2, F))))) of
                                        true -> xan_err_cat("Module error: invalid def in module ", Mname);
                                        false -> case al_truthy(xan_reserved_op_p(al_car(Hdr))) of
                                            true -> al_cons(nil, ("Module error: cannot redefine builtin/special op '" ++ al_str(al_car(Hdr)) ++ "' in module " ++ Mname));
                                            false -> xan_let_ok(
                                                (a__tchk(xan_split_def_params(al_cdr(Hdr), ("def " ++ al_str(al_car(Hdr)) ++ " in module " ++ Mname))))(),
                                                [xan_mod_scan_body(
                                                    al_cdr(Body),
                                                    Mname,
                                                    Exps,
                                                    Expseen,
                                                    al_put(Defmap, string:lowercase(al_str(al_car(Hdr))), true),
                                                    Typmap,
                                                    Adtset,
                                                    Imps
                                                )]
                                            )
                                        end
                                    end;
                                    false -> case (Hd =:= type) of
                                        true -> Hdr_1 = case (xan_proper_list_len(F) =:= 3) of
                                            true -> xan_parse_type_header(al_car(al_cdr(F)));
                                            false -> nil
                                        end,
                                        case ((Hdr_1 =:= nil orelse Hdr_1 =:= []) orelse
                                            al_truthy(xan_has_slash_p(al_str(al_car(Hdr_1)))) orelse
                                            al_truthy(xan_sym_bang_p(al_car(Hdr_1)))) of
                                            true -> xan_err_cat("Module error: invalid type alias in module ", Mname);
                                            false ->
                                                Tn = string:lowercase(al_str(al_car(Hdr_1))),
                                                case (al_truthy(xan_reserved_op_p(al_car(Hdr_1))) orelse
                                                    al_truthy(xan_decl_reserved_type_name_p(Tn))) of
                                                    true -> al_cons(nil, ("Module error: type alias '" ++ Tn ++ "' shadows reserved/builtin name in module " ++ Mname));
                                                    false ->
                                                        xan_let_ok(
                                                            (a__tchk(xan_validate_tparams(al_cdr(Hdr_1), ("type " ++ Tn ++ " in module " ++ Mname))))(),
                                                            [xan_mod_scan_body(
                                                                al_cdr(Body),
                                                                Mname,
                                                                Exps,
                                                                Expseen,
                                                                Defmap,
                                                                al_put(Typmap, Tn, true),
                                                                Adtset,
                                                                Imps
                                                            )]
                                                        )
                                                end
                                        end;
                                        false -> case ((Hd =:= struct) orelse (Hd =:= defstruct)) of
                                            true -> Hdr_2 = case al_pairp(al_cdr(F)) of
                                                true -> xan_parse_type_header(al_car(al_cdr(F)));
                                                false -> nil
                                            end,
                                            case ((Hdr_2 =:= nil orelse Hdr_2 =:= []) orelse al_truthy(xan_has_slash_p(al_str(al_car(Hdr_2))))) of
                                                true -> xan_err_cat("Module error: invalid struct in module ", Mname);
                                                false ->
                                                    Tn_1 = string:lowercase(al_str(al_car(Hdr_2))),
                                                    case (al_truthy(xan_reserved_op_p(al_car(Hdr_2))) orelse
                                                        al_truthy(xan_reserved_op_p(al_sym(("make-" ++ Tn_1)))) orelse
                                                        al_truthy(xan_reserved_op_p(al_sym((Tn_1 ++ "-p"))))) of
                                                        true -> al_cons(nil, ("Module error: struct '" ++ Tn_1 ++ "' shadows builtin/special op in module " ++ Mname));
                                                        false ->
                                                            xan_let_ok(
                                                                (a__tchk(xan_validate_tparams(al_cdr(Hdr_2), ("struct " ++ Tn_1 ++ " in module " ++ Mname))))(),
                                                                [begin
                                                                    D0 = al_put(al_put(al_put(Defmap, ("make-" ++ Tn_1), true), (Tn_1 ++ "-p"), true), Tn_1, true),
                                                                    xan_let_ok(
                                                                        (sr(xan_mod_add_struct_names(Tn_1, al_cdr(al_cdr(F)), D0)))(),
                                                                        [xan_mod_scan_body(al_cdr(Body), Mname, Exps, Expseen, sr, al_put(Typmap, Tn_1, true), Adtset, Imps)]
                                                                    )
                                                                end]
                                                            )
                                                    end
                                            end;
                                            false -> case (Hd =:= data) of
                                                true -> Hdr_3 = case al_pairp(al_cdr(F)) of
                                                    true -> xan_parse_type_header(al_car(al_cdr(F)));
                                                    false -> nil
                                                end,
                                                case ((Hdr_3 =:= nil orelse Hdr_3 =:= []) orelse al_truthy(xan_has_slash_p(al_str(al_car(Hdr_3))))) of
                                                    true -> xan_err_cat("Module error: invalid data in module ", Mname);
                                                    false ->
                                                        Tn_2 = string:lowercase(al_str(al_car(Hdr_3))),
                                                        case (al_truthy(xan_reserved_op_p(al_car(Hdr_3))) orelse
                                                            al_truthy(xan_reserved_op_p(al_sym((Tn_2 ++ "-p"))))) of
                                                            true -> al_cons(nil, ("Module error: data '" ++ Tn_2 ++ "' shadows builtin/special op in module " ++ Mname));
                                                            false ->
                                                                xan_let_ok(
                                                                    (a__tchk(xan_validate_tparams(al_cdr(Hdr_3), ("data " ++ Tn_2 ++ " in module " ++ Mname))))(vr(xan_mod_add_data_vars(Tn_2, al_cdr(al_cdr(F)), al_put(Defmap, (Tn_2 ++ "-p"), true), Adtset))),
                                                                    [xan_mod_scan_body(
                                                                        al_cdr(Body),
                                                                        Mname,
                                                                        Exps,
                                                                        Expseen,
                                                                        al_car(vr),
                                                                        al_put(Typmap, Tn_2, true),
                                                                        al_cdr(vr),
                                                                        Imps
                                                                    )]
                                                                )
                                                        end
                                                end;
                                                false -> case ((Hd =:= law) orelse (Hd =:= 'bidi-law') orelse (Hd =:= 'verify-theorem')) of
                                                    true -> xan_mod_scan_body(al_cdr(Body), Mname, Exps, Expseen, Defmap, Typmap, Adtset, Imps);
                                                    false -> case (Hd =:= trait) of
                                                        true -> xan_let_ok(
                                                            (tr(xan_mod_scan_trait(F, Mname, Defmap, Typmap)))(),
                                                            [xan_mod_scan_body(al_cdr(Body), Mname, Exps, Expseen, al_car(tr), al_cdr(tr), Adtset, Imps)]
                                                        );
                                                        false -> case (Hd =:= impl) of
                                                            true -> xan_mod_scan_body(al_cdr(Body), Mname, Exps, Expseen, Defmap, Typmap, Adtset, Imps);
                                                            false -> al_cons(nil, ("Module error: unsupported form (" ++ al_str(Hd) ++ ") inside module " ++ Mname))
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

%% Verify that every symbol listed in a module's export set is actually defined in that module.
xan_mod_verify_exports(Exps, Defmap, Typmap, Mname) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> [true];
        false ->
            Nm = al_car(Exps),
            case (maps:is_key(Nm, Defmap) orelse maps:is_key(Nm, Typmap)) of
                true -> xan_mod_verify_exports(al_cdr(Exps), Defmap, Typmap, Mname);
                false -> al_cons(nil, ("Module error: exported name '" ++ Nm ++ "' not defined in module " ++ Mname))
            end
    end.

%% Parse :as alias and :only symbol-list options on an (import ...) form.
xan_mod_parse_import_opts(Opts, Alias, Onlys, HasOnly) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> al_cons(true, al_vec([Alias, Onlys, HasOnly]));
        false ->
            Kw = al_car(Opts),
            case (is_atom(Kw) andalso
                (string:lowercase(al_str(Kw)) =:= ":as") andalso
                al_pairp(al_cdr(Opts)) andalso
                is_atom(al_car(al_cdr(Opts))) andalso
                (not al_truthy(xan_has_slash_p(al_str(al_car(al_cdr(Opts))))))) of
                true -> xan_mod_parse_import_opts(
                    al_cdr(al_cdr(Opts)),
                    string:lowercase(al_str(al_car(al_cdr(Opts)))),
                    Onlys,
                    HasOnly
                );
                false -> case (is_atom(Kw) andalso
                    (string:lowercase(al_str(Kw)) =:= ":only") andalso
                    al_pairp(al_cdr(Opts)) andalso
                    al_truthy(xan_proper_list_p(al_car(al_cdr(Opts)))) andalso
                    al_truthy(xan_all_symbols_p(al_car(al_cdr(Opts))))) of
                    true -> xan_mod_parse_import_opts(al_cdr(al_cdr(Opts)), Alias, al_car(al_cdr(Opts)), true);
                    false -> al_cons(nil, "Module error: invalid import option")
                end
            end
    end.

%% Convert a list of symbols or strings into a lowercased string membership map.
% -spec xan_mod_list_to_str_set(list(A), xan_strset()) -> xan_strset().
xan_mod_list_to_str_set(Syms, M) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false -> xan_mod_list_to_str_set(al_cdr(Syms), al_put(M, string:lowercase(al_str(al_car(Syms))), true))
    end.

%% Verify that every symbol requested in an import's :only list is exported by the target module.
% -spec xan_mod_check_only_exported(xan_symlist(), xan_strset(), string()) -> xan_respair().
xan_mod_check_only_exported(Onlys, ExpSet, Target) ->
    case (Onlys =:= nil orelse Onlys =:= []) of
        true -> [true];
        false ->
            Nm = string:lowercase(al_str(al_car(Onlys))),
            case maps:is_key(Nm, ExpSet) of
                true -> xan_mod_check_only_exported(al_cdr(Onlys), ExpSet, Target);
                false -> al_cons(nil, ("Module error: '" ++ Nm ++ "' is not exported by module " ++ Target))
            end
    end.

%% Check whether an imported symbol's (module . name) origin is a nullary ADT constructor.
xan_mod_is_nullary_orig_p(Orig, Mods) ->
    ((is_list(Orig) andalso Orig =/= []) andalso
        maps:is_key(al_car(Orig), Mods) andalso
        (maps:get(al_cdr(Orig), al_at(maps:get(al_car(Orig), Mods, nil), 3), nil) =:= nullary)).

%% Merge a module's unqualified exports into an import environment, tracking ambiguities and nullary ADT origins.
xan_mod_add_unqual_exps(Exps, Target, OnlySet, HasOnly, Mods, Umap, Amb, Uorig) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> al_vec([Umap, Amb, Uorig]);
        false ->
            Nm = al_car(Exps),
            case (al_truthy(HasOnly) andalso (not maps:is_key(Nm, OnlySet))) of
                true -> xan_mod_add_unqual_exps(al_cdr(Exps), Target, OnlySet, HasOnly, Mods, Umap, Amb, Uorig);
                false ->
                    Q = xan_mod_qual_sym(Target, Nm),
                    case (maps:is_key(Nm, Umap) andalso (not (maps:get(Nm, Umap, nil) =:= Q))) of
                        true ->
                            OldO = al_map_get_or(Uorig, Nm, nil),
                            AnyNull = case (OldO =:= 'amb-null') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case xan_mod_is_nullary_orig_p(OldO, Mods) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xan_mod_is_nullary_orig_p(al_cons(Target, Nm), Mods)
                                    end
                            end,
                            Uorig1 = case al_truthy(AnyNull) of
                                true -> al_put(Uorig, Nm, 'amb-null');
                                false -> maps:remove(Nm, Uorig)
                            end,
                            xan_mod_add_unqual_exps(
                                al_cdr(Exps),
                                Target,
                                OnlySet,
                                HasOnly,
                                Mods,
                                Umap,
                                al_put(Amb, Nm, true),
                                Uorig1
                            );
                        false ->
                            xan_mod_add_unqual_exps(
                                al_cdr(Exps),
                                Target,
                                OnlySet,
                                HasOnly,
                                Mods,
                                al_put(Umap, Nm, Q),
                                Amb,
                                al_put(Uorig, Nm, al_cons(Target, Nm))
                            )
                    end
            end
    end.

%% Build import resolution tables: (vec unqual-map ambig-map alias-map imported-set unqual-origin)
xan_mod_build_impenv(Imps, CurMod, Mods, Umap, Amb, Amap, Iset, Uorig) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> al_cons(true, al_vec([Umap, Amb, Amap, Iset, Uorig]));
        false ->
            F = al_car(Imps),
            Target = string:lowercase(al_str(al_car(al_cdr(F)))),
            case ((not (CurMod =:= nil orelse CurMod =:= [])) andalso (Target =:= CurMod)) of
                true -> al_cons(nil, ("Module error: circular import " ++ CurMod ++ " -> " ++ CurMod));
                false -> case (not maps:is_key(Target, Mods)) of
                    true -> al_cons(nil, ("Module error: unknown imported module '" ++ Target ++ "'"));
                    false -> xan_let_ok(
                        (ov(xan_mod_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil)))(),
                        [begin
                            Alias = al_at(ov, 0),
                            Onlys = al_at(ov, 1),
                            HasOnly = al_at(ov, 2),
                            Minfo = maps:get(Target, Mods, nil),
                            Exps = al_at(Minfo, 0),
                            Expset = al_at(Minfo, 5),
                            xan_let_ok(
                                (cr(
                                    case al_truthy(HasOnly) of
                                        true -> xan_mod_check_only_exported(Onlys, Expset, Target);
                                        false -> [true]
                                    end
                                ))(),
                                [begin
                                    OnlySet = case al_truthy(HasOnly) of
                                        true -> xan_mod_list_to_str_set(Onlys, #{});
                                        false -> #{}
                                    end,
                                    Amap1 = case (not (Alias =:= nil orelse Alias =:= [])) of
                                        true -> al_put(Amap, Alias, Target);
                                        false -> Amap
                                    end,
                                    Iset1 = al_put(Iset, Target, true),
                                    case (not (Alias =:= nil orelse Alias =:= [])) of
                                        true -> xan_mod_build_impenv(al_cdr(Imps), CurMod, Mods, Umap, Amb, Amap1, Iset1, Uorig);
                                        false ->
                                            Ur = xan_mod_add_unqual_exps(Exps, Target, OnlySet, HasOnly, Mods, Umap, Amb, Uorig),
                                            xan_mod_build_impenv(
                                                al_cdr(Imps),
                                                CurMod,
                                                Mods,
                                                al_at(Ur, 0),
                                                al_at(Ur, 1),
                                                Amap1,
                                                Iset1,
                                                al_at(Ur, 2)
                                            )
                                    end
                                end]
                            )
                        end]
                    )
                end
            end
    end.

%% DFS cycle detection across modules
xan_mod_cycle_dfs(Mname, Mods, Visiting, Visited) ->
    case maps:is_key(Mname, Visiting) of
        true -> xan_err_cat("Module error: circular import involving ", Mname);
        false -> case maps:is_key(Mname, Visited) of
            true -> al_cons(true, Visited);
            false -> Minfo = maps:get(Mname, Mods, nil),
            Imps = al_at(Minfo, 4),
            Vis1 = al_put(Visiting, Mname, true),
            xan_mod_cycle_imps(Imps, Mods, Vis1, Visited, Mname)
        end
    end.

%% Traverse a module's import edges during DFS import-cycle detection.
xan_mod_cycle_imps(Imps, Mods, Visiting, Visited, Cur) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> al_cons(true, al_put(Visited, Cur, true));
        false ->
            Target = string:lowercase(al_str(al_car(al_cdr(al_car(Imps))))),
            case (not maps:is_key(Target, Mods)) of
                true -> xan_err_cat("Module error: unknown module ", Target);
                false ->
                    xan_let_ok(
                        (r(xan_mod_cycle_dfs(Target, Mods, Visiting, Visited)))(),
                        [xan_mod_cycle_imps(al_cdr(Imps), Mods, Visiting, r, Cur)]
                    )
            end
    end.

%% Rewrite identifier in module/top-level scope
xan_mod_rewrite_sym(Sym, CurMod, LocalDefs, LocalTyps, Impenv, Mods, Bnd) ->
    case ((not is_atom(Sym)) orelse
        (Sym =:= nil orelse Sym =:= []) orelse
        (Sym =:= true) orelse
        maps:is_key(Sym, Bnd)) of
        true -> al_cons(true, Sym);
        false ->
            S = string:lowercase(al_str(Sym)),
            Sl = xan_last_slash_loop(S, 0, -1),
            case (Sl >= 0) of
                true -> Pfx = al_sub(S, 0, Sl),
                Nm = al_sub(S, al_wrap((Sl + 1)), al_len(S)),
                Amap = al_at(Impenv, 2),
                Iset = al_at(Impenv, 3),
                Target = case maps:is_key(Pfx, Amap) of
                    true -> maps:get(Pfx, Amap, nil);
                    false -> case maps:is_key(Pfx, Iset) of
                        true -> Pfx;
                        false -> nil
                    end
                end,
                case (Target =:= nil orelse Target =:= []) of
                    true -> al_cons(nil, ("Module error: unimported qualified reference '" ++ S ++ "'"));
                    false ->
                        Minfo = maps:get(Target, Mods, nil),
                        Expset = al_at(Minfo, 5),
                        case maps:is_key(Nm, Expset) of
                            true -> al_cons(true, xan_mod_qual_sym(Target, Nm));
                            false -> al_cons(nil, ("Module error: '" ++ Nm ++ "' is not exported by module " ++ Target))
                        end
                end;
                false -> case ((not (CurMod =:= nil orelse CurMod =:= [])) andalso
                    (maps:is_key(S, LocalDefs) orelse maps:is_key(S, LocalTyps))) of
                    true -> al_cons(true, xan_mod_qual_sym(CurMod, S));
                    false -> case ((CurMod =:= nil orelse CurMod =:= []) andalso
                        (maps:is_key(S, LocalDefs) orelse maps:is_key(S, LocalTyps))) of
                        true -> al_cons(true, Sym);
                        false -> case maps:is_key(S, al_at(Impenv, 1)) of
                            true -> al_cons(nil, ("Module error: ambiguous unqualified import '" ++ S ++ "'"));
                            false -> case maps:is_key(S, al_at(Impenv, 0)) of
                                true -> al_cons(true, maps:get(S, al_at(Impenv, 0), nil));
                                false -> al_cons(true, Sym)
                            end
                        end
                    end
                end
            end
    end.

%% Qualify user-defined type references inside a type expression during module flattening.
xan_mod_rw_type(Ty, CurMod, LocalTyps, Impenv, Mods, Tparams) ->
    case is_atom(Ty) of
        true -> case (maps:is_key(Ty, Tparams) orelse
            al_truthy(xan_sym_bang_p(Ty)) orelse
            al_truthy(xan_known_prim_type_p(Ty)) orelse
            al_truthy(begin
                S = string:lowercase(al_str(Ty)),
                ((S =:= "fn") orelse
                    (S =:= "function") orelse
                    (S =:= "values") orelse
                    (S =:= "struct") orelse
                    (S =:= "?") orelse
                    (S =:= "or") orelse
                    (S =:= "nil") orelse
                    (S =:= "tuple") orelse
                    (S =:= "future") orelse
                    (S =:= "dyn") orelse
                    (S =:= "="))
            end)) of
            true -> al_cons(true, Ty);
            false -> xan_mod_rewrite_sym(Ty, CurMod, #{}, LocalTyps, Impenv, Mods, Tparams)
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty))) of
            true -> case (is_atom(al_car(Ty)) andalso
                (string:lowercase(al_str(al_car(Ty))) =:= "fn") andalso
                ((xan_proper_list_len(Ty) =:= 3) orelse (xan_proper_list_len(Ty) =:= 4)) andalso
                al_truthy(xan_proper_list_p(al_car(al_cdr(Ty))))) of
                true ->
                    xan_let_ok(
                        (pr(xan_mod_rw_type_list(al_car(al_cdr(Ty)), CurMod, LocalTyps, Impenv, Mods, Tparams, nil)))(rr(xan_mod_rw_type(al_nth(2, Ty), CurMod, LocalTyps, Impenv, Mods, Tparams))),
                        [case (xan_proper_list_len(Ty) =:= 4) of
                            true -> [true | [al_car(Ty), pr, rr, al_nth(3, Ty)]];
                            false -> [true | [al_car(Ty), pr, rr]]
                        end]
                    );
                false -> xan_mod_rw_type_list(Ty, CurMod, LocalTyps, Impenv, Mods, Tparams, nil)
            end;
            false -> al_cons(true, Ty)
        end
    end.

%% Qualify a list of type argument expressions during module flattening.
xan_mod_rw_type_list(Xs, CurMod, LocalTyps, Impenv, Mods, Tparams, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (r(xan_mod_rw_type(al_car(Xs), CurMod, LocalTyps, Impenv, Mods, Tparams)))(),
                [xan_mod_rw_type_list(al_cdr(Xs), CurMod, LocalTyps, Impenv, Mods, Tparams, al_cons(r, Acc))]
            )
    end.

%% Rewrite symbol references across a list of expressions in module scope.
xan_mod_rw_expr_list(Xs, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (r(xan_mod_rw_expr(al_car(Xs), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd)))(),
                [xan_mod_rw_expr_list(al_cdr(Xs), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, al_cons(r, Acc))]
            )
    end.

%% Parse a let/let*/par-let binding LHS as either a bare symbol or a typed `(sym type)` pair, rejecting `&rest`.
xan_let_lhs_parts(Lhs) ->
    case (al_truthy(xan_name_sym_p(Lhs)) andalso (not al_truthy(xan_rest_kw_p(Lhs)))) of
        true -> [Lhs];
        false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
            (xan_proper_list_len(Lhs) =:= 2) andalso
            (not al_null(al_car(al_cdr(Lhs)))) andalso
            is_atom(al_car(Lhs)) andalso
            (not al_null(al_car(Lhs))) andalso
            (not (al_car(Lhs) =:= true)) andalso
            (not al_truthy(xan_rest_kw_p(al_car(Lhs))))) of
            true -> al_cons(al_car(Lhs), al_car(al_cdr(Lhs)));
            false -> nil
        end
    end.

%% Rewrite let/let*/par-let binding RHSes and optional type annotations, extending the local binder mask.
xan_mod_rw_let_binds(Binds, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, EvalBnd, BodyBnd, SeqP, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), BodyBnd)];
        false ->
            B = al_car(Binds),
            Lp = case ((is_list(B) andalso B =/= []) andalso (xan_proper_list_len(B) =:= 2)) of
                true -> xan_let_lhs_parts(al_car(B));
                false -> nil
            end,
            case (Lp =:= nil orelse Lp =:= []) of
                true -> al_cons(nil, "Module error: malformed let binding");
                false ->
                    xan_let_ok(
                        (nlhs(
                            case al_null(al_cdr(Lp)) of
                                true -> al_cons(true, al_car(Lp));
                                false ->
                                    xan_let_ok(
                                        (nty(xan_mod_rw_type(al_cdr(Lp), CurMod, Ltyps, Impenv, Mods, Tparams)))(),
                                        [[true | [al_car(Lp), nty]]]
                                    )
                            end
                        ))(vr(xan_mod_rw_expr(al_car(al_cdr(B)), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, EvalBnd))),
                        [begin
                            Nbnd = al_put(BodyBnd, al_car(Lp), true),
                            Neval = case al_truthy(SeqP) of
                                true -> Nbnd;
                                false -> EvalBnd
                            end,
                            xan_mod_rw_let_binds(
                                al_cdr(Binds),
                                CurMod,
                                Ldefs,
                                Ltyps,
                                Impenv,
                                Mods,
                                Tparams,
                                Neval,
                                Nbnd,
                                SeqP,
                                al_cons([nlhs, vr], Acc)
                            )
                        end]
                    )
            end
    end.

%% Rewrite mixed bare/typed binder lists (for bind/mv-let and lambda) in module scope.
xan_mod_rw_typed_specs(Pspecs, CurMod, Ltyps, Impenv, Mods, Tparams, Acc) ->
    case (Pspecs =:= nil orelse Pspecs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Sp = al_car(Pspecs),
            case al_truthy(al_at(Sp, 1)) of
                true ->
                    xan_let_ok(
                        (tr(xan_mod_rw_type(al_at(Sp, 2), CurMod, Ltyps, Impenv, Mods, Tparams)))(),
                        [xan_mod_rw_typed_specs(
                            al_cdr(Pspecs),
                            CurMod,
                            Ltyps,
                            Impenv,
                            Mods,
                            Tparams,
                            al_cons([al_at(Sp, 0), tr], Acc)
                        )]
                    );
                false ->
                    xan_mod_rw_typed_specs(
                        al_cdr(Pspecs),
                        CurMod,
                        Ltyps,
                        Impenv,
                        Mods,
                        Tparams,
                        al_cons(al_at(Sp, 0), Acc)
                    )
            end
    end.

%% Rewrite match patterns in module scope, distinguishing nullary ADT constructors from pattern variables (patterns are
%% pre-normalized by `xan-mnorm-eval`, so an `else` left here is an ordinary binder).
xan_mod_rw_pat(Pat, CurMod, Ldefs, Ltyps, Impenv, Mods, Bnd) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> [true | al_cons(Pat, Bnd)];
        false -> case is_atom(Pat) of
            true -> case (Pat =:= '_') of
                true -> [true | al_cons(Pat, Bnd)];
                false ->
                    S = string:lowercase(al_str(Pat)),
                    IsLocNull = case (not (CurMod =:= nil orelse CurMod =:= [])) of
                        true ->
                            case maps:is_key(S, Ldefs) of
                                true ->
                                    begin
                                        Minfo = maps:get(CurMod, Mods, nil),
                                        (maps:get(S, al_at(Minfo, 3), nil) =:= nullary)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    ImpOrig = al_map_get_or(al_at(Impenv, 4), S, nil),
                    case ((not al_truthy(IsLocNull)) andalso
                        (not ((not (CurMod =:= nil orelse CurMod =:= [])) andalso maps:is_key(S, Ldefs))) andalso
                        (ImpOrig =:= 'amb-null')) of
                        true -> al_cons(nil, ("Module error: ambiguous imported nullary ADT constructor '" ++ S ++ "' in match pattern"));
                        false -> case (al_truthy(IsLocNull) orelse
                            al_truthy(xan_mod_is_nullary_orig_p(ImpOrig, Mods)) orelse
                            al_truthy(xan_has_slash_p(S))) of
                            true -> xan_let_ok(
                                (rr(xan_mod_rewrite_sym(Pat, CurMod, Ldefs, Ltyps, Impenv, Mods, #{})))(),
                                [[true | al_cons(rr, Bnd)]]
                            );
                            false -> [true | al_cons(Pat, al_put(Bnd, Pat, true))]
                        end
                    end
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xan_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> Hd = al_car(Pat),
                case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                    true -> [true | al_cons(Pat, Bnd)];
                    false -> case ((Hd =:= cons) orelse (Hd =:= 'or')) of
                        true -> xan_let_ok(
                            (ar(xan_mod_rw_pat_list(al_cdr(Pat), CurMod, Ldefs, Ltyps, Impenv, Mods, Bnd, nil)))(),
                            [[true | al_cons(al_cons(Hd, al_car(ar)), al_cdr(ar))]]
                        );
                        false -> xan_let_ok(
                            (hr(xan_mod_rewrite_sym(Hd, CurMod, Ldefs, Ltyps, Impenv, Mods, #{})))(ar(xan_mod_rw_pat_list(al_cdr(Pat), CurMod, Ldefs, Ltyps, Impenv, Mods, Bnd, nil))),
                            [[true | al_cons(al_cons(hr, al_car(ar)), al_cdr(ar))]]
                        )
                    end
                end;
                false -> [true | al_cons(Pat, Bnd)]
            end
        end
    end.

%% Rewrite a list of nested match sub-patterns while threading newly bound pattern variables.
xan_mod_rw_pat_list(Ps, CurMod, Ldefs, Ltyps, Impenv, Mods, Bnd, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Bnd)];
        false ->
            xan_let_ok(
                (r(xan_mod_rw_pat(al_car(Ps), CurMod, Ldefs, Ltyps, Impenv, Mods, Bnd)))(),
                [xan_mod_rw_pat_list(
                    al_cdr(Ps),
                    CurMod,
                    Ldefs,
                    Ltyps,
                    Impenv,
                    Mods,
                    al_cdr(r),
                    al_cons(al_car(r), Acc)
                )]
            )
    end.

%% Rewrite match clause patterns, :when guards, and bodies in module scope.
xan_mod_rw_match_clauses(Cls, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sr, 0)) of
                true -> al_cons(nil, "Module error: malformed match clause");
                false ->
                    xan_let_ok(
                        (pr(xan_mod_rw_pat(al_at(Sr, 1), CurMod, Ldefs, Ltyps, Impenv, Mods, Bnd)))(g1(
                            case al_truthy(al_at(Sr, 2)) of
                                true -> xan_mod_rw_expr(al_at(Sr, 3), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, al_cdr(pr));
                                false -> [true]
                            end
                        ), b1(xan_mod_rw_expr_list(al_at(Sr, 4), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, al_cdr(pr), nil))),
                        [begin
                            Cl1 = case al_truthy(al_at(Sr, 2)) of
                                true -> [al_car(pr) | [':when' | al_cons(g1, b1)]];
                                false -> al_cons(al_car(pr), b1)
                            end,
                            xan_mod_rw_match_clauses(
                                al_cdr(Cls),
                                CurMod,
                                Ldefs,
                                Ltyps,
                                Impenv,
                                Mods,
                                Tparams,
                                Bnd,
                                al_cons(Cl1, Acc)
                            )
                        end]
                    )
            end
    end.

%% Rewrite all test and body expressions in cond clauses within module scope.
xan_mod_rw_cond_clauses(Cls, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl)))) of
                true -> al_cons(nil, "Module error: malformed cond clause");
                false ->
                    xan_let_ok(
                        (e1(xan_mod_rw_expr_list(Cl, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, nil)))(),
                        [xan_mod_rw_cond_clauses(
                            al_cdr(Cls),
                            CurMod,
                            Ldefs,
                            Ltyps,
                            Impenv,
                            Mods,
                            Tparams,
                            Bnd,
                            al_cons(e1, Acc)
                        )]
                    )
            end
    end.

%% Rewrite case branch bodies while keeping literal dispatch keys untouched.
xan_mod_rw_case_clauses(Cls, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xan_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl)))) of
                true -> al_cons(nil, "Module error: malformed case clause");
                false ->
                    xan_let_ok(
                        (e1(xan_mod_rw_expr_list(al_cdr(Cl), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, nil)))(),
                        [xan_mod_rw_case_clauses(
                            al_cdr(Cls),
                            CurMod,
                            Ldefs,
                            Ltyps,
                            Impenv,
                            Mods,
                            Tparams,
                            Bnd,
                            al_cons(al_cons(al_car(Cl), e1), Acc)
                        )]
                    )
            end
    end.

%% Rewrite an expression in module or top-level scope, resolving qualified/imported names and rejecting builtin shadowing.
xan_mod_rw_expr(Expr, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd) ->
    case is_atom(Expr) of
        true -> xan_mod_rewrite_sym(
            Expr,
            CurMod,
            Ldefs,
            case (CurMod =:= nil orelse CurMod =:= []) of
                true -> #{};
                false -> Ltyps
            end,
            Impenv,
            Mods,
            Bnd
        );
        false -> case (not (is_list(Expr) andalso Expr =/= [])) of
            true -> al_cons(true, Expr);
            false -> case (not al_truthy(xan_proper_list_p(Expr))) of
                true -> al_cons(true, Expr);
                false -> Hd = al_car(Expr),
                case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                    true -> al_cons(true, Expr);
                    false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) of
                        true -> case ((xan_proper_list_len(Expr) < 3) orelse
                            (not al_truthy(xan_proper_list_p(al_car(al_cdr(Expr)))))) of
                            true -> xan_err_cat("Module error: malformed ", al_str(Hd));
                            false ->
                                xan_let_ok(
                                    (br(
                                        xan_mod_rw_let_binds(
                                            al_car(al_cdr(Expr)),
                                            CurMod,
                                            Ldefs,
                                            Ltyps,
                                            Impenv,
                                            Mods,
                                            Tparams,
                                            Bnd,
                                            Bnd,
                                            (Hd =:= 'let*'),
                                            nil
                                        )
                                    ))(bd(
                                        xan_mod_rw_expr_list(
                                            al_cdr(al_cdr(Expr)),
                                            CurMod,
                                            Ldefs,
                                            Ltyps,
                                            Impenv,
                                            Mods,
                                            Tparams,
                                            al_cdr(br),
                                            nil
                                        )
                                    )),
                                    [[true | [Hd | al_cons(al_car(br), bd)]]]
                                )
                        end;
                        false -> case (((Hd =:= bind) orelse (Hd =:= 'mv-let')) andalso (not maps:is_key(Hd, Bnd))) of
                            true -> case (xan_proper_list_len(Expr) < 4) of
                                true -> xan_err_cat("Module error: malformed ", al_str(Hd));
                                false ->
                                    xan_let_ok(
                                        (bv(xan_parse_bind_specs(al_car(al_cdr(Expr)), ("module " ++ al_str(Hd)))))(bs1(xan_mod_rw_typed_specs(al_at(bv, 1), CurMod, Ltyps, Impenv, Mods, Tparams, nil)), p1(xan_mod_rw_expr(al_nth(2, Expr), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd)), bd(
                                            xan_mod_rw_expr_list(
                                                al_cdr(al_cdr(al_cdr(Expr))),
                                                CurMod,
                                                Ldefs,
                                                Ltyps,
                                                Impenv,
                                                Mods,
                                                Tparams,
                                                xan_mod_bind_syms(al_at(bv, 0), Bnd),
                                                nil
                                            )
                                        )),
                                        [[true | [Hd | [bs1 | al_cons(p1, bd)]]]]
                                    )
                            end;
                            false -> case ((Hd =:= lambda) andalso (not maps:is_key(Hd, Bnd))) of
                                true -> xan_let_ok(
                                    (lv(xan_split_lambda(Expr, "module lambda")))(ps1(xan_mod_rw_typed_specs(al_at(lv, 1), CurMod, Ltyps, Impenv, Mods, Tparams, nil)), rps(
                                        case al_truthy(al_at(lv, 6)) of
                                            true ->
                                                Rsp = al_at(lv, 7),
                                                case al_truthy(al_at(Rsp, 1)) of
                                                    true ->
                                                        xan_let_ok(
                                                            (rtr(xan_mod_rw_type(al_at(Rsp, 2), CurMod, Ltyps, Impenv, Mods, Tparams)))(),
                                                            [al_cons(true, (ps1 ++ ['&rest', [al_at(Rsp, 0), rtr]]))]
                                                        );
                                                    false -> al_cons(true, (ps1 ++ ['&rest', al_at(Rsp, 0)]))
                                                end;
                                            false -> al_cons(true, ps1)
                                        end
                                    ), rr(
                                        case al_truthy(al_at(lv, 3)) of
                                            true -> xan_mod_rw_type(al_at(lv, 4), CurMod, Ltyps, Impenv, Mods, Tparams);
                                            false -> [true]
                                        end
                                    ), bd(
                                        xan_mod_rw_expr_list(
                                            al_at(lv, 5),
                                            CurMod,
                                            Ldefs,
                                            Ltyps,
                                            Impenv,
                                            Mods,
                                            Tparams,
                                            xan_mod_bind_syms(al_at(lv, 0), Bnd),
                                            nil
                                        )
                                    )),
                                    [begin
                                        Tail = case al_truthy(al_at(lv, 3)) of
                                            true -> ['->' | al_cons(rr, bd)];
                                            false -> bd
                                        end,
                                        [true | [lambda | al_cons(rps, Tail)]]
                                    end]
                                );
                                false -> case (Hd =:= 'cond') of
                                    true -> xan_let_ok(
                                        (c1(xan_mod_rw_cond_clauses(al_cdr(Expr), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, nil)))(),
                                        [[true | al_cons('cond', c1)]]
                                    );
                                    false -> case (Hd =:= 'case') of
                                        true -> case (xan_proper_list_len(Expr) < 2) of
                                            true -> al_cons(nil, "Module error: malformed case");
                                            false ->
                                                xan_let_ok(
                                                    (s1(xan_mod_rw_expr(al_car(al_cdr(Expr)), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd)))(c1(xan_mod_rw_case_clauses(al_cdr(al_cdr(Expr)), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, nil))),
                                                    [[true | ['case' | al_cons(s1, c1)]]]
                                                )
                                        end;
                                        false -> case (Hd =:= match) of
                                            true -> case (xan_proper_list_len(Expr) < 2) of
                                                true -> al_cons(nil, "Module error: malformed match");
                                                false ->
                                                    xan_let_ok(
                                                        (s1(xan_mod_rw_expr(al_car(al_cdr(Expr)), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd)))(c1(
                                                            xan_mod_rw_match_clauses(
                                                                al_cdr(al_cdr(Expr)),
                                                                CurMod,
                                                                Ldefs,
                                                                Ltyps,
                                                                Impenv,
                                                                Mods,
                                                                Tparams,
                                                                Bnd,
                                                                nil
                                                            )
                                                        )),
                                                        [[true | [match | al_cons(s1, c1)]]]
                                                    )
                                            end;
                                            false -> case ((Hd =:= 'pack-dyn') andalso
                                                (not maps:is_key(Hd, Bnd)) andalso
                                                (xan_proper_list_len(Expr) =:= 3)) of
                                                true -> xan_let_ok(
                                                    (sp(xan_mod_rw_type(al_car(al_cdr(Expr)), CurMod, Ltyps, Impenv, Mods, Tparams)))(v1(xan_mod_rw_expr(al_nth(2, Expr), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd))),
                                                    [[true | ['pack-dyn', sp, v1]]]
                                                );
                                                false -> Hs = string:lowercase(al_str(Hd)),
                                                ShadowRes = case al_truthy(xan_reserved_op_p(Hd)) of
                                                    true ->
                                                        (((not (CurMod =:= nil orelse CurMod =:= [])) andalso maps:is_key(Hs, Ldefs)) orelse
                                                            maps:is_key(Hs, al_at(Impenv, 0)));
                                                    false -> nil
                                                end,
                                                case al_truthy(ShadowRes) of
                                                    true -> al_cons(nil, ("Module error: cannot shadow builtin/special op '" ++ Hs ++ "'"));
                                                    false ->
                                                        xan_let_ok(
                                                            (h1(
                                                                case al_truthy(xan_reserved_op_p(Hd)) of
                                                                    true -> al_cons(true, Hd);
                                                                    false ->
                                                                        xan_mod_rewrite_sym(
                                                                            Hd,
                                                                            CurMod,
                                                                            Ldefs,
                                                                            case (CurMod =:= nil orelse CurMod =:= []) of
                                                                                true -> #{};
                                                                                false -> Ltyps
                                                                            end,
                                                                            Impenv,
                                                                            Mods,
                                                                            Bnd
                                                                        )
                                                                end
                                                            ))(a1(xan_mod_rw_expr_list(al_cdr(Expr), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, nil))),
                                                            [[true | al_cons(h1, a1)]]
                                                        )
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

%% Insert a list of bound local variable symbols into a lexical binder set.
xan_mod_bind_syms(Syms, Bnd) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Bnd;
        false -> xan_mod_bind_syms(al_cdr(Syms), al_put(Bnd, al_car(Syms), true))
    end.

%% Rewrite function parameter types and inline refinement predicates in module scope, preserving trailing &rest syntax.
xan_mod_rw_params(Ps, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Bnd)];
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> al_cons(nil, "Module error: malformed parameter list");
            false -> P = al_car(Ps),
            case al_truthy(xan_rest_kw_p(P)) of
                true -> case (al_null(al_cdr(Ps)) orelse (not al_pairp(al_cdr(Ps))) orelse (not al_null(al_cdr(al_cdr(Ps))))) of
                    true -> al_cons(nil, "Module error: malformed &rest parameter");
                    false ->
                        Rp = al_car(al_cdr(Ps)),
                        case (al_truthy(xan_name_sym_p(Rp)) andalso (not al_truthy(xan_rest_kw_p(Rp)))) of
                            true -> [true | al_cons(lists:reverse([Rp | al_cons(P, Acc)]), al_put(Bnd, Rp, true))];
                            false -> case ((is_list(Rp) andalso Rp =/= []) andalso
                                (xan_proper_list_len(Rp) =:= 2) andalso
                                is_atom(al_car(Rp)) andalso
                                (not al_null(al_car(Rp))) andalso
                                (not (al_car(Rp) =:= true)) andalso
                                (not al_truthy(xan_rest_kw_p(al_car(Rp))))) of
                                true -> xan_let_ok(
                                    (tr(xan_mod_rw_type(al_car(al_cdr(Rp)), CurMod, Ltyps, Impenv, Mods, Tparams)))(),
                                    [[true | al_cons(lists:reverse([[al_car(Rp), tr] | al_cons(P, Acc)]), al_put(Bnd, al_car(Rp), true))]]
                                );
                                false -> case ((is_list(Rp) andalso Rp =/= []) andalso
                                    (xan_proper_list_len(Rp) =:= 3) andalso
                                    is_atom(al_car(Rp)) andalso
                                    (not al_null(al_car(Rp))) andalso
                                    (not (al_car(Rp) =:= true)) andalso
                                    (not al_truthy(xan_rest_kw_p(al_car(Rp))))) of
                                    true -> xan_let_ok(
                                        (tr(xan_mod_rw_type(al_car(al_cdr(Rp)), CurMod, Ltyps, Impenv, Mods, Tparams)))(),
                                        [begin
                                            Nbnd = al_put(Bnd, al_car(Rp), true),
                                            xan_let_ok(
                                                (pr(xan_mod_rw_expr(al_nth(2, Rp), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Nbnd)))(),
                                                [[true | al_cons(lists:reverse([[al_car(Rp), tr, pr] | al_cons(P, Acc)]), Nbnd)]]
                                            )
                                        end]
                                    );
                                    false -> al_cons(nil, "Module error: malformed &rest parameter")
                                end
                            end
                        end
                end;
                false -> case is_atom(P) of
                    true -> xan_mod_rw_params(
                        al_cdr(Ps),
                        CurMod,
                        Ldefs,
                        Ltyps,
                        Impenv,
                        Mods,
                        Tparams,
                        al_put(Bnd, P, true),
                        al_cons(P, Acc)
                    );
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        (xan_proper_list_len(P) =:= 2) andalso
                        is_atom(al_car(P))) of
                        true -> xan_let_ok(
                            (tr(xan_mod_rw_type(al_car(al_cdr(P)), CurMod, Ltyps, Impenv, Mods, Tparams)))(),
                            [xan_mod_rw_params(
                                al_cdr(Ps),
                                CurMod,
                                Ldefs,
                                Ltyps,
                                Impenv,
                                Mods,
                                Tparams,
                                al_put(Bnd, al_car(P), true),
                                al_cons([al_car(P), tr], Acc)
                            )]
                        );
                        false -> case ((is_list(P) andalso P =/= []) andalso
                            (xan_proper_list_len(P) =:= 3) andalso
                            is_atom(al_car(P))) of
                            true -> xan_let_ok(
                                (tr(xan_mod_rw_type(al_car(al_cdr(P)), CurMod, Ltyps, Impenv, Mods, Tparams)))(),
                                [begin
                                    Nbnd_1 = al_put(Bnd, al_car(P), true),
                                    xan_let_ok(
                                        (pr(xan_mod_rw_expr(al_nth(2, P), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Nbnd_1)))(),
                                        [xan_mod_rw_params(
                                            al_cdr(Ps),
                                            CurMod,
                                            Ldefs,
                                            Ltyps,
                                            Impenv,
                                            Mods,
                                            Tparams,
                                            Nbnd_1,
                                            al_cons([al_car(P), tr, pr], Acc)
                                        )]
                                    )
                                end]
                            );
                            false -> al_cons(nil, "Module error: malformed parameter")
                        end
                    end
                end
            end
        end
    end.

%% Rewrite field type expressions in a struct declaration during module flattening.
xan_mod_rw_struct_fields(Fs, CurMod, Ltyps, Impenv, Mods, Tparams, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Fs),
            case ((is_list(F) andalso F =/= []) andalso
                (xan_proper_list_len(F) =:= 2) andalso
                is_atom(al_car(F))) of
                true ->
                    xan_let_ok(
                        (tr(xan_mod_rw_type(al_car(al_cdr(F)), CurMod, Ltyps, Impenv, Mods, Tparams)))(),
                        [xan_mod_rw_struct_fields(
                            al_cdr(Fs),
                            CurMod,
                            Ltyps,
                            Impenv,
                            Mods,
                            Tparams,
                            al_cons([al_car(F), tr], Acc)
                        )]
                    );
                false -> xan_mod_rw_struct_fields(al_cdr(Fs), CurMod, Ltyps, Impenv, Mods, Tparams, al_cons(F, Acc))
            end
    end.

%% Qualify ADT variant names and rewrite variant field types during module flattening.
xan_mod_rw_data_vars(Vs, CurMod, Ltyps, Impenv, Mods, Tparams, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            V = al_car(Vs),
            case is_atom(V) of
                true -> Nv = case (CurMod =:= nil orelse CurMod =:= []) of
                    true -> V;
                    false -> xan_mod_qual_sym(CurMod, string:lowercase(al_str(V)))
                end,
                xan_mod_rw_data_vars(al_cdr(Vs), CurMod, Ltyps, Impenv, Mods, Tparams, al_cons(Nv, Acc));
                false -> case ((is_list(V) andalso V =/= []) andalso
                    al_truthy(xan_proper_list_p(V)) andalso
                    is_atom(al_car(V))) of
                    true -> Nv_1 = case (CurMod =:= nil orelse CurMod =:= []) of
                        true -> al_car(V);
                        false -> xan_mod_qual_sym(CurMod, string:lowercase(al_str(al_car(V))))
                    end,
                    xan_let_ok(
                        (fr(xan_mod_rw_struct_fields(al_cdr(V), CurMod, Ltyps, Impenv, Mods, Tparams, nil)))(),
                        [xan_mod_rw_data_vars(
                            al_cdr(Vs),
                            CurMod,
                            Ltyps,
                            Impenv,
                            Mods,
                            Tparams,
                            al_cons(al_cons(Nv_1, fr), Acc)
                        )]
                    );
                    false -> al_cons(nil, "Module error: malformed data variant")
                end
            end
    end.

%% Check whether a symbol is a type name or type constructor to disambiguate return refinements from parameterized types.
xan_mod_is_type_head_p(Sym, CurMod, Ltyps, Impenv, Mods) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Sym)),
            case xan_known_prim_type_p(Sym) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (S =:= "fn") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (S =:= "function") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (S =:= "values") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (S =:= "struct") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (S =:= "?") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (S =:= "tuple") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case (S =:= "future") of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case maps:is_key(S, Ltyps) of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    case case maps:is_key(S, al_at(Impenv, 4)) of
                                                                                        true ->
                                                                                            begin
                                                                                                Orig = maps:get(S, al_at(Impenv, 4), nil),
                                                                                                ((is_list(Orig) andalso Orig =/= []) andalso
                                                                                                    maps:is_key(al_cdr(Orig), al_at(maps:get(al_car(Orig), Mods, nil), 2)))
                                                                                            end;
                                                                                        false -> nil
                                                                                    end of
                                                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                        _ ->
                                                                                            begin
                                                                                                Sl = xan_last_slash_loop(S, 0, -1),
                                                                                                case (Sl >= 0) of
                                                                                                    true ->
                                                                                                        Pfx = al_sub(S, 0, Sl),
                                                                                                        Nm = al_sub(S, al_wrap((Sl + 1)), al_len(S)),
                                                                                                        Amap = al_at(Impenv, 2),
                                                                                                        Iset = al_at(Impenv, 3),
                                                                                                        Tgt = case maps:is_key(Pfx, Amap) of
                                                                                                            true -> maps:get(Pfx, Amap, nil);
                                                                                                            false -> case maps:is_key(Pfx, Iset) of
                                                                                                                true -> Pfx;
                                                                                                                false -> nil
                                                                                                            end
                                                                                                        end,
                                                                                                        ((not (Tgt =:= nil orelse Tgt =:= [])) andalso
                                                                                                            maps:is_key(Nm, al_at(maps:get(Tgt, Mods, nil), 2)));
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
                            end
                    end
            end
    end.

%% Explicit-stack walk checking whether an expression contains an unquoted value reference to 'result',
%% skipping declared type heads like (Result i64 str) so ADT/type names named Result are not confused with 'result'.
xan_ret_mentions_result_loop(Stk, CurMod, Ltyps, Impenv, Mods) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> case (string:lowercase(al_str(E)) =:= "result") of
                    true -> true;
                    false -> xan_ret_mentions_result_loop(Rem, CurMod, Ltyps, Impenv, Mods)
                end;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> Hd = al_car(E),
                    case (is_atom(Hd) andalso
                        ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float'))) of
                        true -> xan_ret_mentions_result_loop(Rem, CurMod, Ltyps, Impenv, Mods);
                        false -> case (is_atom(Hd) andalso al_truthy(xan_mod_is_type_head_p(Hd, CurMod, Ltyps, Impenv, Mods))) of
                            true -> xan_ret_mentions_result_loop(al_cons(al_cdr(E), Rem), CurMod, Ltyps, Impenv, Mods);
                            false -> xan_ret_mentions_result_loop([Hd | al_cons(al_cdr(E), Rem)], CurMod, Ltyps, Impenv, Mods)
                        end
                    end;
                    false -> xan_ret_mentions_result_loop(Rem, CurMod, Ltyps, Impenv, Mods)
                end
            end
    end.

%% Detect whether a return-annotation subform mentions 'result' as a value, distinguishing refinements from type args.
xan_ret_mentions_result_p(Expr, CurMod, Ltyps, Impenv, Mods) ->
    xan_ret_mentions_result_loop([Expr], CurMod, Ltyps, Impenv, Mods).

%% Check whether every member of an (or ...) subform looks like a type expression rather than a boolean predicate in module scope.
xan_mod_or_members_type_p(Xs, CurMod, Ltyps, Impenv, Mods, Tparams) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> M = al_car(Xs),
            case al_truthy(case (M =:= nil orelse M =:= []) of
                true -> true;
                false -> case is_atom(M) of
                    true -> case maps:is_key(M, Tparams) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xan_mod_is_type_head_p(M, CurMod, Ltyps, Impenv, Mods)
                    end;
                    false -> case ((is_list(M) andalso M =/= []) andalso
                        al_truthy(xan_proper_list_p(M)) andalso
                        is_atom(al_car(M))) of
                        true -> case (string:lowercase(al_str(al_car(M))) =:= "or") of
                            true -> xan_mod_or_type_p(M, CurMod, Ltyps, Impenv, Mods, Tparams);
                            false -> xan_mod_is_type_head_p(al_car(M), CurMod, Ltyps, Impenv, Mods)
                        end;
                        false -> nil
                    end
                end
            end) of
                true ->
                    xan_mod_or_members_type_p(al_cdr(Xs), CurMod, Ltyps, Impenv, Mods, Tparams);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Return true if expr is a type-shaped (or T1 T2 ...) union rather than a boolean predicate expression.
xan_mod_or_type_p(Expr, CurMod, Ltyps, Impenv, Mods, Tparams) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Expr)) of
                true ->
                    case (xan_proper_list_len(Expr) >= 3) of
                        true ->
                            case is_atom(al_car(Expr)) of
                                true ->
                                    case (string:lowercase(al_str(al_car(Expr))) =:= "or") of
                                        true ->
                                            xan_mod_or_members_type_p(al_cdr(Expr), CurMod, Ltyps, Impenv, Mods, Tparams);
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

%% Rewrite a return type or inline refined return spec (with 'result bound) during module flattening.
xan_mod_rw_ret_spec(Spec, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd) ->
    case ((is_list(Spec) andalso Spec =/= []) andalso
        (xan_proper_list_len(Spec) =:= 2) andalso
        al_pairp(al_car(al_cdr(Spec))) andalso
        (not (is_atom(al_car(Spec)) andalso
            al_truthy(begin
                S0 = string:lowercase(al_str(al_car(Spec))),
                ((S0 =:= "?") orelse
                    (S0 =:= "or") orelse
                    (S0 =:= "tuple") orelse
                    (S0 =:= "values") orelse
                    (S0 =:= "fn") orelse
                    (S0 =:= "struct"))
            end))) andalso
        (not (is_atom(al_car(Spec)) andalso
            al_truthy(begin
                S0_1 = string:lowercase(al_str(al_car(Spec))),
                case (S0_1 =:= "list") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (S0_1 =:= "vec") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case (S0_1 =:= "pvec") of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case (S0_1 =:= "!vec") of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case (S0_1 =:= "future") of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case (S0_1 =:= "pid") of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                case (not al_truthy(xan_known_prim_type_p(al_car(Spec)))) of
                                                                    true ->
                                                                        xan_mod_is_type_head_p(al_car(Spec), CurMod, Ltyps, Impenv, Mods);
                                                                    false -> nil
                                                                end
                                                        end
                                                end
                                        end
                                end
                        end
                end
            end) andalso
            al_truthy(xan_mod_or_type_p(al_car(al_cdr(Spec)), CurMod, Ltyps, Impenv, Mods, Tparams)) andalso
            (not al_truthy(xan_ret_mentions_result_p(al_car(al_cdr(Spec)), CurMod, Ltyps, Impenv, Mods))))) andalso
        (al_truthy(xan_ret_mentions_result_p(al_car(al_cdr(Spec)), CurMod, Ltyps, Impenv, Mods)) orelse
            (not al_truthy(xan_mod_is_type_head_p(al_car(al_car(al_cdr(Spec))), CurMod, Ltyps, Impenv, Mods))))) of
        true ->
            xan_let_ok(
                (tr(xan_mod_rw_type(al_car(Spec), CurMod, Ltyps, Impenv, Mods, Tparams)))(er(
                    xan_mod_rw_expr(
                        al_car(al_cdr(Spec)),
                        CurMod,
                        Ldefs,
                        Ltyps,
                        Impenv,
                        Mods,
                        Tparams,
                        al_put(Bnd, result, true)
                    )
                )),
                [[true | [tr, er]]]
            );
        false -> xan_mod_rw_type(Spec, CurMod, Ltyps, Impenv, Mods, Tparams)
    end.

%% Rewrite leading requires/ensures/decreases contract clauses and body expressions in module scope.
xan_mod_rw_clauses_and_body(Rest, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, Acc) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Rest),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                ((al_car(F) =:= requires) orelse (al_car(F) =:= ensures) orelse (al_car(F) =:= decreases))) of
                true ->
                    Ebnd = case (al_car(F) =:= ensures) of
                        true -> al_put(Bnd, result, true);
                        false -> Bnd
                    end,
                    xan_let_ok(
                        (er(xan_mod_rw_expr_list(al_cdr(F), CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Ebnd, nil)))(),
                        [xan_mod_rw_clauses_and_body(
                            al_cdr(Rest),
                            CurMod,
                            Ldefs,
                            Ltyps,
                            Impenv,
                            Mods,
                            Tparams,
                            Bnd,
                            al_cons(al_cons(al_car(F), er), Acc)
                        )]
                    );
                false ->
                    xan_let_ok(
                        (br(xan_mod_rw_expr_list(Rest, CurMod, Ldefs, Ltyps, Impenv, Mods, Tparams, Bnd, nil)))(),
                        [al_cons(true, xan_rev_append(Acc, br))]
                    )
            end
    end.

%% Base name of a possibly `mod/name` qualified source reference: everything after the last `/`.
xan_mod_base_name(S) ->
    Sl = xan_last_slash_loop(S, 0, -1),
    case (Sl < 0) of
        true -> S;
        false -> al_sub(S, al_wrap((Sl + 1)), al_len(S))
    end.

%% Module prefix a resolved trait name carries, found by stripping the trait's own base name off the
%% flattened symbol. An impl's methods take that same prefix, so an impl written in one module still defines
%% the methods of the trait another module declares, exactly as the shared naming contract requires.
xan_mod_trait_prefix(Resolved, Raw) ->
    R = string:lowercase(al_str(Resolved)),
    B = xan_mod_base_name(string:lowercase(al_str(Raw))),
    N = al_len(R),
    M = al_len(B),
    case ((N > M) andalso (al_sub(R, al_wrap((N - M)), N) =:= B)) of
        true -> al_sub(R, 0, al_wrap((N - M)));
        false -> ""
    end.

%% Qualify one list of trait names (a `:super` list or a header bound) through the module's local and
%% imported scopes, so a bound written inside a module names that module's own flattened trait.
xan_mod_rw_trait_names(Ts, CurMod, Ltyps, Impenv, Mods, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (r(xan_mod_rewrite_sym(al_car(Ts), CurMod, #{}, Ltyps, Impenv, Mods, #{})))(),
                [xan_mod_rw_trait_names(al_cdr(Ts), CurMod, Ltyps, Impenv, Mods, al_cons(r, Acc))]
            )
    end.

%% Qualify the trait names a constrained generic header binds, leaving plain type and effect parameters alone.
xan_mod_rw_hdr_params(Ps, CurMod, Ltyps, Impenv, Mods, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            P = al_car(Ps),
            case (not ((is_list(P) andalso P =/= []) andalso
                al_truthy(xan_proper_list_p(P)) andalso
                (xan_proper_list_len(P) >= 2) andalso
                is_atom(al_car(P)))) of
                true -> xan_mod_rw_hdr_params(al_cdr(Ps), CurMod, Ltyps, Impenv, Mods, al_cons(P, Acc));
                false ->
                    xan_let_ok(
                        (trs(xan_mod_rw_trait_names(al_cdr(P), CurMod, Ltyps, Impenv, Mods, nil)))(),
                        [xan_mod_rw_hdr_params(
                            al_cdr(Ps),
                            CurMod,
                            Ltyps,
                            Impenv,
                            Mods,
                            al_cons(al_cons(al_car(P), trs), Acc)
                        )]
                    )
            end
    end.

%% Qualify the supertrait list of a `:super` option, accepting both the single `(Eq a)` and the
%% `((Eq a) (Show a))` spellings so a supertrait declared in another module resolves through its import.
xan_mod_rw_supers(Sv, CurMod, Ltyps, Impenv, Mods) ->
    case (not ((is_list(Sv) andalso Sv =/= []) andalso al_truthy(xan_proper_list_p(Sv)))) of
        true -> al_cons(nil, "Module error: malformed :super list in trait");
        false -> case is_atom(al_car(Sv)) of
            true -> xan_let_ok(
                (hr(xan_mod_rewrite_sym(al_car(Sv), CurMod, #{}, Ltyps, Impenv, Mods, #{})))(),
                [[true | al_cons(hr, al_cdr(Sv))]]
            );
            false -> xan_mod_rw_supers_list(Sv, CurMod, Ltyps, Impenv, Mods, nil)
        end
    end.

%% Qualify each `(Trait tyvar)` entry of a multi-supertrait `:super` list.
xan_mod_rw_supers_list(Svs, CurMod, Ltyps, Impenv, Mods, Acc) ->
    case (Svs =:= nil orelse Svs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            E = al_car(Svs),
            case (not ((is_list(E) andalso E =/= []) andalso
                al_truthy(xan_proper_list_p(E)) andalso
                is_atom(al_car(E)))) of
                true -> al_cons(nil, "Module error: malformed :super entry in trait");
                false ->
                    xan_let_ok(
                        (hr(xan_mod_rewrite_sym(al_car(E), CurMod, #{}, Ltyps, Impenv, Mods, #{})))(),
                        [xan_mod_rw_supers_list(
                            al_cdr(Svs),
                            CurMod,
                            Ltyps,
                            Impenv,
                            Mods,
                            al_cons(al_cons(hr, al_cdr(E)), Acc)
                        )]
                    )
            end
    end.

%% Flatten one bodyless trait method spec `(m ((x a) ...) -> R contract...)`: qualify the method name and the
%% types it mentions, keeping the trait's own type variables unqualified, and rewrite its contract clauses.
xan_mod_rw_method_spec(M, CurMod, Ldefs, Ltyps, Impenv, Mods, Tps) ->
    case (not ((xan_proper_list_len(M) >= 4) andalso
        is_atom(al_car(M)) andalso
        al_truthy(xan_proper_list_p(al_car(al_cdr(M)))) andalso
        al_truthy(xan_arrow_sym_p(al_nth(2, M))))) of
        true -> al_cons(nil, "Module error: malformed trait method spec");
        false ->
            xan_let_ok(
                (nm(xan_mod_rewrite_sym(al_car(M), CurMod, Ldefs, #{}, Impenv, Mods, #{})))(pr(xan_mod_rw_params(al_car(al_cdr(M)), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, #{}, nil))),
                [begin
                    Bnd = al_cdr(pr),
                    Tail0 = al_cdr(al_cdr(al_cdr(al_cdr(M)))),
                    HasCap = case (is_list(Tail0) andalso Tail0 =/= []) of
                        true ->
                            xan_cap_form_p(al_car(Tail0));
                        false -> nil
                    end,
                    Tail1 = case al_truthy(HasCap) of
                        true -> al_cdr(Tail0);
                        false -> Tail0
                    end,
                    xan_let_ok(
                        (rr(xan_mod_rw_ret_spec(al_nth(3, M), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Bnd)))(cr(xan_mod_rw_clauses_and_body(Tail1, CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Bnd, nil))),
                        [begin
                            Tail2 = case al_truthy(HasCap) of
                                true -> al_cons(al_car(Tail0), cr);
                                false -> cr
                            end,
                            [true | [nm | [al_car(pr) | ['->' | al_cons(rr, Tail2)]]]]
                        end]
                    )
                end]
            )
    end.

%% Flatten one trait member carrying a body: a Wave-T11 default method `(def m ((x a) ...) -> R body...)`.
%% It is rewritten like an ordinary def except that the trait's type variables stay unqualified.
xan_mod_rw_trait_def(D, CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Nmfx) ->
    case (not ((xan_proper_list_len(D) >= 4) andalso
        is_atom(al_car(al_cdr(D))) andalso
        al_truthy(xan_proper_list_p(al_nth(2, D))))) of
        true -> al_cons(nil, "Module error: malformed default trait method");
        false ->
            xan_let_ok(
                (nm(
                    case al_truthy(xan_has_slash_p(al_str(al_car(al_cdr(D))))) of
                        true -> al_cons(nil, ("Module error: an impl or trait method name may not be qualified: " ++ al_str(al_car(al_cdr(D)))));
                        false -> case (not (Nmfx =:= nil orelse Nmfx =:= [])) of
                            true -> al_cons(true, al_sym((Nmfx ++ string:lowercase(al_str(al_car(al_cdr(D)))))));
                            false -> xan_mod_rewrite_sym(al_car(al_cdr(D)), CurMod, Ldefs, #{}, Impenv, Mods, #{})
                        end
                    end
                ))(pr(xan_mod_rw_params(al_nth(2, D), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, #{}, nil))),
                [begin
                    Bnd = al_cdr(pr),
                    Rest0 = al_cdr(al_cdr(al_cdr(D))),
                    HasRet = case (is_list(Rest0) andalso Rest0 =/= []) of
                        true ->
                            case al_truthy(xan_arrow_sym_p(al_car(Rest0))) of
                                true ->
                                    al_pairp(al_cdr(Rest0));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Rest1 = case al_truthy(HasRet) of
                        true -> al_cdr(al_cdr(Rest0));
                        false -> Rest0
                    end,
                    HasCap = case (is_list(Rest1) andalso Rest1 =/= []) of
                        true ->
                            case al_truthy(xan_cap_form_p(al_car(Rest1))) of
                                true ->
                                    al_pairp(al_cdr(Rest1));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Rest2 = case al_truthy(HasCap) of
                        true -> al_cdr(Rest1);
                        false -> Rest1
                    end,
                    xan_let_ok(
                        (rr(
                            case al_truthy(HasRet) of
                                true -> xan_mod_rw_ret_spec(al_car(al_cdr(Rest0)), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Bnd);
                                false -> [true]
                            end
                        ))(br(xan_mod_rw_clauses_and_body(Rest2, CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Bnd, nil))),
                        [begin
                            Br2 = case al_truthy(HasCap) of
                                true -> al_cons(al_car(Rest1), br);
                                false -> br
                            end,
                            [true | [al_car(D) | [nm | al_cons(al_car(pr), case al_truthy(HasRet) of
                            true -> ['->' | al_cons(rr, Br2)];
                            false -> Br2
                        end)]]]
                        end]
                    )
                end]
            )
    end.

%% Flatten every member of a trait declaration in order: `:super` options, bodyless method specs and
%% Wave-T11 default methods. An unreadable member fails the module closed rather than passing through.
xan_mod_rw_trait_items(Items, CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (is_atom(al_car(Items)) andalso
            (string:lowercase(al_str(al_car(Items))) =:= ":super") andalso
            al_pairp(al_cdr(Items))) of
            true -> xan_let_ok(
                (sr(xan_mod_rw_supers(al_car(al_cdr(Items)), CurMod, Ltyps, Impenv, Mods)))(),
                [xan_mod_rw_trait_items(
                    al_cdr(al_cdr(Items)),
                    CurMod,
                    Ldefs,
                    Ltyps,
                    Impenv,
                    Mods,
                    Tps,
                    [sr | al_cons(al_car(Items), Acc)]
                )]
            );
            false -> case (not (al_pairp(al_car(Items)) andalso
                al_truthy(xan_proper_list_p(al_car(Items))) andalso
                is_atom(al_car(al_car(Items))))) of
                true -> al_cons(nil, "Module error: malformed trait member");
                false -> case al_truthy(xan_mod_assoc_entry_p(al_car(Items))) of
                    true -> xan_let_ok(
                        (ar(xan_mod_rw_assoc_decl(al_car(Items), CurMod, Ltyps, Impenv, Mods)))(),
                        [xan_mod_rw_trait_items(al_cdr(Items), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, al_cons(ar, Acc))]
                    );
                    false -> case al_truthy(xan_def_head_p(al_car(al_car(Items)))) of
                        true -> xan_let_ok(
                            (dr(xan_mod_rw_trait_def(al_car(Items), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, nil)))(),
                            [xan_mod_rw_trait_items(al_cdr(Items), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, al_cons(dr, Acc))]
                        );
                        false -> xan_let_ok(
                            (sr(xan_mod_rw_method_spec(al_car(Items), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps)))(),
                            [xan_mod_rw_trait_items(al_cdr(Items), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, al_cons(sr, Acc))]
                        )
                    end
                end
            end
        end
    end.

%% Flatten a trait's `(:type Name Bound ...)` declaration: the name becomes the module member `m__name` (the
%% spelling every reference in the module's type scope resolves to) and each bound resolves as a trait name.
xan_mod_rw_assoc_decl(E, CurMod, Ltyps, Impenv, Mods) ->
    xan_let_ok(
        (an(
            xan_mod_assoc_name(
                E,
                case (CurMod =:= nil orelse CurMod =:= []) of
                    true -> "<top>";
                    false -> CurMod
                end
            )
        ))(bs(xan_mod_rw_trait_names(al_cdr(al_cdr(E)), CurMod, Ltyps, Impenv, Mods, nil))),
        [[true | [al_car(E) | al_cons(case (CurMod =:= nil orelse CurMod =:= []) of
            true -> al_car(al_cdr(E));
            false -> xan_mod_qual_sym(CurMod, an)
        end, bs)]]]
    ).

%% Flatten an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports to
%% the trait's own `m__name` member (an unresolvable name stays bare, so the trait pass refuses it) and `T` is
%% rewritten as a type with the impl's own type parameters kept.
xan_mod_rw_assoc_bind(E, CurMod, Ltyps, Impenv, Mods, Tps) ->
    case (not (al_truthy(xan_proper_list_p(E)) andalso
        (xan_proper_list_len(E) =:= 3) andalso
        is_atom(al_car(al_cdr(E))) andalso
        (not al_null(al_car(al_cdr(E)))))) of
        true -> al_cons(nil, "Module error: malformed associated type binding, expected (:type Name T)");
        false ->
            xan_let_ok(
                (nr(xan_mod_rewrite_sym(al_car(al_cdr(E)), CurMod, #{}, Ltyps, Impenv, Mods, Tps)))(tr(xan_mod_rw_type(al_nth(2, E), CurMod, Ltyps, Impenv, Mods, Tps))),
                [[true | [al_car(E), nr, tr]]]
            )
    end.

%% Flatten a module-scoped `(trait (Name tv ...) ...)` into a qualified top-level trait, so a trait declared in
%% module m becomes m's own trait with m's own method and associated type names and no two modules collide.
%% A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
xan_mod_rw_trait(F, CurMod, Ldefs, Ltyps, Impenv, Mods) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xan_proper_list_p(Hdr)) andalso
        (xan_proper_list_len(Hdr) >= 2) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))) andalso
        al_truthy(xan_mod_tyvar_list_p(al_cdr(Hdr))))) of
        true -> al_cons(nil, "Module error: malformed trait header, expected (trait (Name a ...) method ...)");
        false ->
            Tn = al_car(Hdr),
            Tvs = al_cdr(Hdr),
            Ntn = case (CurMod =:= nil orelse CurMod =:= []) of
                true -> Tn;
                false -> xan_mod_qual_sym(CurMod, string:lowercase(al_str(Tn)))
            end,
            Tps = xan_mod_bind_syms(Tvs, #{}),
            xan_let_ok(
                (mr(xan_mod_rw_trait_items(al_cdr(al_cdr(F)), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, nil)))(),
                [[true | [[trait | al_cons(al_cons(Ntn, Tvs), mr)]]]]
            )
    end.

%% Flatten every member of an impl block, qualifying each method name through the same scope the trait's own
%% declaration used, so an impl's lowered method is the one its trait declares; a Wave-T15 `(:type Name T)`
%% binding resolves its name in the type scope instead.
xan_mod_rw_impl_defs(Ds, CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Nmfx, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (dr(
                    case al_truthy(xan_mod_assoc_entry_p(al_car(Ds))) of
                        true -> xan_mod_rw_assoc_bind(al_car(Ds), CurMod, Ltyps, Impenv, Mods, Tps);
                        false -> xan_mod_rw_trait_def(al_car(Ds), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Nmfx)
                    end
                ))(),
                [xan_mod_rw_impl_defs(al_cdr(Ds), CurMod, Ldefs, Ltyps, Impenv, Mods, Tps, Nmfx, al_cons(dr, Acc))]
            )
    end.

%% Flatten a module-scoped `(impl (Trait T ...) def ...)`, including the parameterized
%% `(impl ((a Ord)) (Ord (list a)) def ...)` and bare `(impl (a b) (C a (list b)) ...)` shapes, into a qualified
%% top-level impl block. The parameterized shape is told apart by the trait pass's own rule (`xan-t15-pimpl-p`),
%% so flattening and trait lowering never disagree about a form, and an N-ary header rewrites every type.
xan_mod_rw_impl(F, CurMod, Ldefs, Ltyps, Impenv, Mods) ->
    Parm = xan_t15_pimpl_p(F),
    A1 = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    Hdr = case al_truthy(Parm) of
        true -> al_nth(2, F);
        false -> A1
    end,
    ConsPs = case al_truthy(Parm) of
        true -> A1;
        false -> nil
    end,
    Ds = case al_truthy(Parm) of
        true -> al_cdr(al_cdr(al_cdr(F)));
        false -> case al_pairp(al_cdr(F)) of
            true -> al_cdr(al_cdr(F));
            false -> nil
        end
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xan_proper_list_p(Hdr)) andalso
        (xan_proper_list_len(Hdr) >= 2) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))) andalso
        al_truthy(xan_proper_list_p(Ds)) andalso
        ((not al_truthy(Parm)) orelse al_truthy(xan_proper_list_p(ConsPs))))) of
        true -> al_cons(nil, "Module error: malformed impl header, expected (impl (Trait Type ...) def ...)");
        false ->
            Sw = xan_mod_where_split(ConsPs, nil),
            PrePs = al_car(Sw),
            Wtail = al_cdr(Sw),
            Tps = xan_mod_bind_syms(xan_mod_impl_tyvars(PrePs, nil), #{}),
            xan_let_ok(
                (trn(xan_mod_rewrite_sym(al_car(Hdr), CurMod, #{}, Ltyps, Impenv, Mods, #{})))(cps0(xan_mod_rw_hdr_params(PrePs, CurMod, Ltyps, Impenv, Mods, nil)), wcs(
                    case (Wtail =:= nil orelse Wtail =:= []) of
                        true -> [true];
                        false -> xan_mod_rw_where_cons(al_cdr(Wtail), CurMod, Ltyps, Impenv, Mods, Tps, nil)
                    end
                ), tyr(xan_mod_rw_type_list(al_cdr(Hdr), CurMod, Ltyps, Impenv, Mods, Tps, nil)), dr(
                    xan_mod_rw_impl_defs(
                        Ds,
                        CurMod,
                        Ldefs,
                        Ltyps,
                        Impenv,
                        Mods,
                        Tps,
                        xan_mod_trait_prefix(trn, al_car(Hdr)),
                        nil
                    )
                )),
                [begin
                    Cps = case (Wtail =:= nil orelse Wtail =:= []) of
                        true -> cps0;
                        false -> xan_append_fast(cps0, al_cons(al_car(Wtail), wcs))
                    end,
                    [true | [
                    al_cons(impl, case al_truthy(Parm) of
                        true -> [Cps | al_cons(al_cons(trn, tyr), dr)];
                        false -> al_cons(al_cons(trn, tyr), dr)
                    end)
                ]]
                end]
            )
    end.

%% Type variables a parameterized impl's constraint list binds, which its implemented type may mention.
xan_mod_impl_tyvars(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tv = xan_hdr_param_tv(al_car(Ps)),
            xan_mod_impl_tyvars(
                al_cdr(Ps),
                case (Tv =:= nil orelse Tv =:= []) of
                    true -> Acc;
                    false -> al_cons(Tv, Acc)
                end
            )
    end.

%% Qualify a type/struct/data header name into the current module, keeping its type parameters.
% local
xan_mod_qual_type_hdr(Tn, Tps, CurMod) ->
    Ntn = case (CurMod =:= nil orelse CurMod =:= []) of
        true -> Tn;
        false -> xan_mod_qual_sym(CurMod, string:lowercase(al_str(Tn)))
    end,
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Ntn;
        false -> al_cons(Ntn, Tps)
    end.

%% Qualify the constraints of a Wave-T15 `:where` tail in module scope, exactly as the compiler's module pass
%% does: each trait name resolves through the module's own declarations and imports, and every type argument
%% and both sides of an `(= (m/Elem c) T)` equality are rewritten as types with the header's parameters `tps` kept.
xan_mod_rw_where_cons(Cs, CurMod, Ltyps, Impenv, Mods, Tps, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Cs) andalso Cs =/= [])) of
            true -> al_cons(nil, "Module error: malformed :where constraint list");
            false -> C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso
                al_truthy(xan_proper_list_p(C)) andalso
                (al_car(C) =:= '=')) of
                true -> xan_let_ok(
                    (r(xan_mod_rw_type_list(al_cdr(C), CurMod, Ltyps, Impenv, Mods, Tps, nil)))(),
                    [xan_mod_rw_where_cons(
                        al_cdr(Cs),
                        CurMod,
                        Ltyps,
                        Impenv,
                        Mods,
                        Tps,
                        al_cons(al_cons(al_car(C), r), Acc)
                    )]
                );
                false -> case ((is_list(C) andalso C =/= []) andalso
                    al_truthy(xan_proper_list_p(C)) andalso
                    is_atom(al_car(C)) andalso
                    (not al_null(al_car(C)))) of
                    true -> xan_let_ok(
                        (tn(xan_mod_rewrite_sym(al_car(C), CurMod, #{}, Ltyps, Impenv, Mods, #{})))(r(xan_mod_rw_type_list(al_cdr(C), CurMod, Ltyps, Impenv, Mods, Tps, nil))),
                        [xan_mod_rw_where_cons(al_cdr(Cs), CurMod, Ltyps, Impenv, Mods, Tps, al_cons(al_cons(tn, r), Acc))]
                    );
                    false -> xan_mod_rw_where_cons(al_cdr(Cs), CurMod, Ltyps, Impenv, Mods, Tps, al_cons(C, Acc))
                end
            end
        end
    end.

%% Flatten one def/defun/def-/defun-local form into qualified top-level form: its name, its generic header (the
%% Wave-T9C constraint entries and a Wave-T15 `:where` tail alike), its parameters, return spec and body.
xan_mod_rw_def_form(F, CurMod, Ldefs, Ltyps, Impenv, Mods) ->
    Hd = al_car(F),
    Hw = case al_pairp(al_cdr(F)) of
        true -> xan_mod_parse_where_hdr(al_car(al_cdr(F)));
        false -> [nil]
    end,
    Hdr = al_car(Hw),
    Wtail = al_cdr(Hw),
    case ((xan_proper_list_len(F) < 4) orelse
        (Hdr =:= nil orelse Hdr =:= []) orelse
        (not al_truthy(xan_proper_list_p(al_nth(2, F))))) of
        true -> al_cons(nil, "Module error: malformed def/defun form");
        false ->
            Nm = al_car(Hdr),
            RawPs = al_cdr(Hdr),
            Nnm = case (CurMod =:= nil orelse CurMod =:= []) of
                true -> Nm;
                false -> xan_mod_qual_sym(CurMod, string:lowercase(al_str(Nm)))
            end,
            Ps = al_nth(2, F),
            xan_let_ok(
                (sp(xan_split_def_params(RawPs, ("def " ++ al_str(Nm)))))(rps(xan_mod_rw_hdr_params(RawPs, CurMod, Ltyps, Impenv, Mods, nil))),
                [begin
                    TpSet = xan_mod_bind_syms(al_car(sp), #{}),
                    xan_let_ok(
                        (wr(xan_mod_rw_where_cons(al_cdr(Wtail), CurMod, Ltyps, Impenv, Mods, TpSet, nil)))(),
                        [begin
                            Nhdr = case (not (Wtail =:= nil orelse Wtail =:= [])) of
                                true -> al_cons(Nnm, xan_append_fast(rps, al_cons(al_car(Wtail), wr)));
                                false -> case (RawPs =:= nil orelse RawPs =:= []) of
                                    true -> Nnm;
                                    false -> al_cons(Nnm, rps)
                                end
                            end,
                            xan_let_ok(
                                (pr(xan_mod_rw_params(Ps, CurMod, Ldefs, Ltyps, Impenv, Mods, TpSet, #{}, nil)))(),
                                [xan_mod_rw_def_tail(F, Hd, Nhdr, al_car(pr), al_cdr(pr), CurMod, Ldefs, Ltyps, Impenv, Mods, TpSet)]
                            )
                        end]
                    )
                end]
            )
    end.

%% Rewrite the `-> R [cap] contracts... body...` tail of a def being flattened and assemble the qualified form.
xan_mod_rw_def_tail(F, Hd, Nhdr, Ps1, Bnd, CurMod, Ldefs, Ltyps, Impenv, Mods, TpSet) ->
    Rest0 = al_cdr(al_cdr(al_cdr(F))),
    HasRet = case (is_list(Rest0) andalso Rest0 =/= []) of
        true ->
            case al_truthy(xan_arrow_sym_p(al_car(Rest0))) of
                true ->
                    al_pairp(al_cdr(Rest0));
                false -> nil
            end;
        false -> nil
    end,
    xan_let_ok(
        (rr(
            case al_truthy(HasRet) of
                true -> xan_mod_rw_ret_spec(al_car(al_cdr(Rest0)), CurMod, Ldefs, Ltyps, Impenv, Mods, TpSet, Bnd);
                false -> [true]
            end
        ))(),
        [begin
            Rest1 = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(Rest0));
                false -> Rest0
            end,
            HasCap = case (is_list(Rest1) andalso Rest1 =/= []) of
                true ->
                    case al_truthy(xan_cap_form_p(al_car(Rest1))) of
                        true ->
                            al_pairp(al_cdr(Rest1));
                        false -> nil
                    end;
                false -> nil
            end,
            CapTok = case al_truthy(HasCap) of
                true -> al_car(Rest1);
                false -> nil
            end,
            Rest2 = case al_truthy(HasCap) of
                true -> al_cdr(Rest1);
                false -> Rest1
            end,
            xan_let_ok(
                (br(xan_mod_rw_clauses_and_body(Rest2, CurMod, Ldefs, Ltyps, Impenv, Mods, TpSet, Bnd, nil)))(),
                [begin
                    Tail1 = case al_truthy(HasCap) of
                        true -> al_cons(CapTok, br);
                        false -> br
                    end,
                    Tail2 = case al_truthy(HasRet) of
                        true -> ['->' | al_cons(rr, Tail1)];
                        false -> Tail1
                    end,
                    [true | [[Hd | [Nhdr | al_cons(Ps1, Tail2)]]]]
                end]
            )
        end]
    ).

%% Flatten one top-level or module-body declaration (def, struct, data, law) into qualified top-level form.
xan_mod_rw_form(F, CurMod, Ldefs, Ltyps, Impenv, Mods) ->
    case ((not (is_list(F) andalso F =/= [])) orelse
        (not al_truthy(xan_proper_list_p(F))) orelse
        (not is_atom(al_car(F)))) of
        true -> [true | [F]];
        false ->
            Hd = al_car(F),
            case ((Hd =:= import) orelse (Hd =:= export)) of
                true -> [true];
                false -> case (Hd =:= trait) of
                    true -> xan_mod_rw_trait(F, CurMod, Ldefs, Ltyps, Impenv, Mods);
                    false -> case (Hd =:= impl) of
                        true -> xan_mod_rw_impl(F, CurMod, Ldefs, Ltyps, Impenv, Mods);
                        false -> case al_truthy(xan_def_head_p(Hd)) of
                            true -> xan_mod_rw_def_form(F, CurMod, Ldefs, Ltyps, Impenv, Mods);
                            false -> case (Hd =:= type) of
                                true -> Hdr = case (xan_proper_list_len(F) =:= 3) of
                                    true -> xan_parse_type_header(al_car(al_cdr(F)));
                                    false -> nil
                                end,
                                case (Hdr =:= nil orelse Hdr =:= []) of
                                    true -> al_cons(nil, "Module error: malformed type alias");
                                    false ->
                                        Tn = al_car(Hdr),
                                        Tps = al_cdr(Hdr),
                                        Nhdr = xan_mod_qual_type_hdr(Tn, Tps, CurMod),
                                        TpSet = xan_mod_bind_syms(Tps, #{}),
                                        xan_let_ok(
                                            (a__tchk(xan_validate_tparams(Tps, ("type " ++ al_str(Tn)))))(tr(xan_mod_rw_type(al_nth(2, F), CurMod, Ltyps, Impenv, Mods, TpSet))),
                                            [[true | [[type, Nhdr, tr]]]]
                                        )
                                end;
                                false -> case ((Hd =:= struct) orelse (Hd =:= defstruct)) of
                                    true -> Hdr_1 = case al_pairp(al_cdr(F)) of
                                        true -> xan_parse_type_header(al_car(al_cdr(F)));
                                        false -> nil
                                    end,
                                    case (Hdr_1 =:= nil orelse Hdr_1 =:= []) of
                                        true -> al_cons(nil, "Module error: malformed struct");
                                        false ->
                                            Tn_1 = al_car(Hdr_1),
                                            Tps_1 = al_cdr(Hdr_1),
                                            Nhdr_1 = xan_mod_qual_type_hdr(Tn_1, Tps_1, CurMod),
                                            TpSet_1 = xan_mod_bind_syms(Tps_1, #{}),
                                            xan_let_ok(
                                                (a__tchk(xan_validate_tparams(Tps_1, ("struct " ++ al_str(Tn_1)))))(fr(xan_mod_rw_struct_fields(al_cdr(al_cdr(F)), CurMod, Ltyps, Impenv, Mods, TpSet_1, nil))),
                                                [[true | [[Hd | al_cons(Nhdr_1, fr)]]]]
                                            )
                                    end;
                                    false -> case (Hd =:= data) of
                                        true -> Hdr_2 = case al_pairp(al_cdr(F)) of
                                            true -> xan_parse_type_header(al_car(al_cdr(F)));
                                            false -> nil
                                        end,
                                        case (Hdr_2 =:= nil orelse Hdr_2 =:= []) of
                                            true -> al_cons(nil, "Module error: malformed data");
                                            false ->
                                                Tn_2 = al_car(Hdr_2),
                                                Tps_2 = al_cdr(Hdr_2),
                                                Nhdr_2 = xan_mod_qual_type_hdr(Tn_2, Tps_2, CurMod),
                                                TpSet_2 = xan_mod_bind_syms(Tps_2, #{}),
                                                xan_let_ok(
                                                    (a__tchk(xan_validate_tparams(Tps_2, ("data " ++ al_str(Tn_2)))))(vr(xan_mod_rw_data_vars(al_cdr(al_cdr(F)), CurMod, Ltyps, Impenv, Mods, TpSet_2, nil))),
                                                    [[true | [[data | al_cons(Nhdr_2, vr)]]]]
                                                )
                                        end;
                                        false -> case ((Hd =:= law) orelse (Hd =:= 'bidi-law') orelse (Hd =:= 'verify-theorem')) of
                                            true -> case (not al_truthy(xan_law_form_valid_p(F))) of
                                                true -> al_cons(nil, "Module error: malformed law form");
                                                false ->
                                                    Lnm = al_car(al_cdr(F)),
                                                    Nlnm = case (CurMod =:= nil orelse CurMod =:= []) of
                                                        true -> Lnm;
                                                        false -> xan_mod_qual_sym(CurMod, string:lowercase(al_str(Lnm)))
                                                    end,
                                                    Lvars = al_nth(2, F),
                                                    xan_let_ok(
                                                        (a__vchk(xan_check_unique_syms(Lvars, #{}, ("law " ++ al_str(Nlnm)))))(),
                                                        [begin
                                                            Lbnd = xan_mod_bind_syms(Lvars, #{}),
                                                            xan_let_ok(
                                                                (lr(xan_mod_rw_expr(al_nth(3, F), CurMod, Ldefs, Ltyps, Impenv, Mods, #{}, Lbnd)))(rr(xan_mod_rw_expr(al_nth(4, F), CurMod, Ldefs, Ltyps, Impenv, Mods, #{}, Lbnd))),
                                                                [[true | [[Hd, Nlnm, Lvars, lr, rr]]]]
                                                            )
                                                        end]
                                                    )
                                            end;
                                            false -> xan_let_ok(
                                                (er(xan_mod_rw_expr(F, CurMod, Ldefs, Ltyps, Impenv, Mods, #{}, #{})))(),
                                                [[true | [er]]]
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Flatten a list of module or top-level forms into a single flat form stream.
xan_mod_rw_form_list(Fs, CurMod, Ldefs, Ltyps, Impenv, Mods, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (r(xan_mod_rw_form(al_car(Fs), CurMod, Ldefs, Ltyps, Impenv, Mods)))(),
                [xan_mod_rw_form_list(al_cdr(Fs), CurMod, Ldefs, Ltyps, Impenv, Mods, xan_rev_append(r, Acc))]
            )
    end.

%% Collect and scan all module declarations, top-level imports, and top-level forms before flattening.
xan_mod_collect_all(Forms, Mods, ModOrder, TopImps, TopForms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, al_vec([Mods, lists:reverse(ModOrder), lists:reverse(TopImps), lists:reverse(TopForms)]));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                (al_car(F) =:= module)) of
                true -> case ((xan_proper_list_len(F) < 2) orelse (not is_atom(al_car(al_cdr(F))))) of
                    true -> al_cons(nil, "Module error: malformed module declaration");
                    false ->
                        Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                        case (not al_truthy(xan_mod_valid_name_p(Mname))) of
                            true -> al_cons(nil, ("Module error: invalid module name '" ++ Mname ++ "'"));
                            false -> case maps:is_key(Mname, Mods) of
                                true -> al_cons(nil, ("Module error: duplicate module '" ++ Mname ++ "'"));
                                false -> xan_let_ok(
                                    (mv(xan_mod_scan_body(al_cdr(al_cdr(F)), Mname, nil, #{}, #{}, #{}, #{}, nil)))(vr(xan_mod_verify_exports(al_at(mv, 0), al_at(mv, 1), al_at(mv, 2), Mname))),
                                    [begin
                                        Exps1 = xan_mod_expand_trait_exports(
                                            al_cdr(al_cdr(F)),
                                            al_at(mv, 0),
                                            xan_mod_list_to_str_set(al_at(mv, 0), #{}),
                                            nil
                                        ),
                                        Expset = xan_mod_list_to_str_set(Exps1, #{}),
                                        Rec = al_vec([Exps1, al_at(mv, 1), al_at(mv, 2), al_at(mv, 3), al_at(mv, 4), Expset, al_cdr(al_cdr(F))]),
                                        xan_mod_collect_all(
                                            al_cdr(Forms),
                                            al_put(Mods, Mname, Rec),
                                            al_cons(Mname, ModOrder),
                                            TopImps,
                                            TopForms
                                        )
                                    end]
                                )
                            end
                        end
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    (al_car(F) =:= import)) of
                    true -> case (al_null(al_cdr(F)) orelse
                        (not is_atom(al_car(al_cdr(F)))) orelse
                        (not al_truthy(xan_mod_valid_name_p(string:lowercase(al_str(al_car(al_cdr(F)))))))) of
                        true -> al_cons(nil, "Module error: invalid top-level import");
                        false -> xan_mod_collect_all(al_cdr(Forms), Mods, ModOrder, al_cons(F, TopImps), TopForms)
                    end;
                    false -> xan_mod_collect_all(al_cdr(Forms), Mods, ModOrder, TopImps, al_cons(F, TopForms))
                end
            end
    end.

%% Member names one trait declaration introduces, in declaration order: its methods and, as in the compiler's
%% module pass, its associated types, so exporting a trait exports `m/Elem` with it.
xan_mod_trait_method_names(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Items)) andalso
            (string:lowercase(al_str(al_car(Items))) =:= ":super") andalso
            al_pairp(al_cdr(Items))) of
            true -> xan_mod_trait_method_names(al_cdr(al_cdr(Items)), Acc);
            false -> case (not (al_pairp(al_car(Items)) andalso
                al_truthy(xan_proper_list_p(al_car(Items))) andalso
                is_atom(al_car(al_car(Items))))) of
                true -> lists:reverse(Acc);
                false -> It = al_car(Items),
                Msym = case (al_truthy(xan_def_head_p(al_car(It))) orelse al_truthy(xan_mod_assoc_entry_p(It))) of
                    true ->
                        case al_pairp(al_cdr(It)) of
                            true -> al_car(al_cdr(It));
                            false -> nil
                        end;
                    false -> al_car(It)
                end,
                xan_mod_trait_method_names(
                    al_cdr(Items),
                    case is_atom(Msym) of
                        true -> al_cons(string:lowercase(al_str(Msym)), Acc);
                        false -> Acc
                    end
                )
            end
        end
    end.

%% Append the method names of every exported trait to a module's export list: exporting a trait exports the
%% methods it declares, so an importer can call them, exactly as the compiler's own trait pass does.
xan_mod_expand_trait_exports(Body, Exps, Seen, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> xan_append_fast(Exps, lists:reverse(Acc));
        false ->
            F = al_car(Body),
            case (not ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                (al_car(F) =:= trait) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                is_atom(al_car(al_car(al_cdr(F)))) andalso
                maps:is_key(string:lowercase(al_str(al_car(al_car(al_cdr(F))))), Seen))) of
                true -> xan_mod_expand_trait_exports(al_cdr(Body), Exps, Seen, Acc);
                false ->
                    xan_mod_expand_trait_exports(
                        al_cdr(Body),
                        Exps,
                        Seen,
                        xan_mod_add_new_exports(xan_mod_trait_method_names(al_cdr(al_cdr(F)), nil), Exps, Acc)
                    )
            end
    end.

%% Add the method names a trait contributes, skipping any the module already exports by name.
xan_mod_add_new_exports(Ms, Exps, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            xan_mod_add_new_exports(
                al_cdr(Ms),
                Exps,
                case (al_truthy(xan_type_member_p(al_car(Ms), Exps)) orelse
                    al_truthy(xan_type_member_p(al_car(Ms), Acc))) of
                    true -> Acc;
                    false -> al_cons(al_car(Ms), Acc)
                end
            )
    end.

%% Run DFS cycle detection across all declared modules to reject circular imports.
xan_mod_check_cycles(Morder, Mods, Visited) ->
    case (Morder =:= nil orelse Morder =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (r(xan_mod_cycle_dfs(al_car(Morder), Mods, #{}, Visited)))(),
                [xan_mod_check_cycles(al_cdr(Morder), Mods, r)]
            )
    end.

%% Flatten every module's body in declaration order using its resolved import environment.
xan_mod_flatten_mods(Morder, Mods, Acc) ->
    case (Morder =:= nil orelse Morder =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Mn = al_car(Morder),
            Minfo = maps:get(Mn, Mods, nil),
            xan_let_ok(
                (ier(xan_mod_build_impenv(al_at(Minfo, 4), Mn, Mods, #{}, #{}, #{}, #{}, #{})))(fr(xan_mod_rw_form_list(al_at(Minfo, 6), Mn, al_at(Minfo, 1), al_at(Minfo, 2), ier, Mods, nil))),
                [xan_mod_flatten_mods(al_cdr(Morder), Mods, xan_rev_append(fr, Acc))]
            )
    end.

%% Add the associated type names a top-level trait body declares to the top-level type scope.
xan_mod_top_assoc_typs(Items, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xan_mod_assoc_entry_p(al_car(Items))) andalso
            al_pairp(al_cdr(al_car(Items))) andalso
            is_atom(al_car(al_cdr(al_car(Items)))) andalso
            (not al_null(al_car(al_cdr(al_car(Items)))))) of
            true -> xan_mod_top_assoc_typs(
                al_cdr(Items),
                al_put(Acc, string:lowercase(al_str(al_car(al_cdr(al_car(Items))))), true)
            );
            false -> xan_mod_top_assoc_typs(al_cdr(Items), Acc)
        end
    end.

%% Collect top-level struct, data, type alias and associated type names so top-level signatures recognize local
%% type heads, and an unqualified import never captures a name the program itself declares.
xan_mod_collect_top_typs(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                (al_car(F) =:= trait)) of
                true -> xan_mod_collect_top_typs(al_cdr(Forms), xan_mod_top_assoc_typs(al_cdr(al_cdr(F)), Acc));
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_car(F)) andalso
                    ((al_car(F) =:= struct) orelse
                        (al_car(F) =:= defstruct) orelse
                        (al_car(F) =:= data) orelse
                        (al_car(F) =:= type))) of
                    true -> Hdr = xan_parse_type_header(al_car(al_cdr(F))),
                    case (Hdr =:= nil orelse Hdr =:= []) of
                        true -> xan_mod_collect_top_typs(al_cdr(Forms), Acc);
                        false -> xan_mod_collect_top_typs(al_cdr(Forms), al_put(Acc, string:lowercase(al_str(al_car(Hdr))), true))
                    end;
                    false -> xan_mod_collect_top_typs(al_cdr(Forms), Acc)
                end
            end
    end.

%% Collect top-level def/defun/def-/defun-local names so top-level value definitions are not hijacked by unqualified imports.
xan_mod_collect_top_defs(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(F)) andalso
                al_truthy(xan_def_head_p(al_car(F)))) of
                true ->
                    Hdr = al_car(xan_mod_parse_where_hdr(al_car(al_cdr(F)))),
                    case (Hdr =:= nil orelse Hdr =:= []) of
                        true -> xan_mod_collect_top_defs(al_cdr(Forms), Acc);
                        false -> xan_mod_collect_top_defs(al_cdr(Forms), al_put(Acc, string:lowercase(al_str(al_car(Hdr))), true))
                    end;
                false -> xan_mod_collect_top_defs(al_cdr(Forms), Acc)
            end
    end.

%% True when a lowercased symbol spells `<mod>__<name>` for one of the program's declared modules, which is
%% exactly the name module flattening gives that module's members. Source may not spell one: it would reach a
%% module's private definitions, traits and trait methods from outside, straight past its export list.
xan_mod_forged_name_p(S, Mnames) ->
    case (Mnames =:= nil orelse Mnames =:= []) of
        true -> nil;
        false -> case ((al_len(S) > al_wrap((al_len(al_car(Mnames)) + 2))) andalso
            al_truthy(string_eq_at(S, 0, (al_car(Mnames) ++ "__")))) of
            true -> true;
            false -> xan_mod_forged_name_p(S, al_cdr(Mnames))
        end
    end.

%% Scan every symbol of a program for a forged flattened module member name.
xan_mod_scan_forged(Stk, Mnames) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            case (is_list(E) andalso E =/= []) of
                true -> xan_mod_scan_forged([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))], Mnames);
                false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                    true -> xan_mod_scan_forged(xan_t9c_push_vec(E, al_wrap((al_len(E) - 1)), al_cdr(Stk)), Mnames);
                    false -> case (is_atom(E) andalso
                        (not (E =:= nil orelse E =:= [])) andalso
                        al_truthy(xan_mod_forged_name_p(string:lowercase(al_str(E)), Mnames))) of
                        true -> al_str(E);
                        false -> xan_mod_scan_forged(al_cdr(Stk), Mnames)
                    end
                end
            end
    end.

%% Validate exports, imports, and acyclic module dependencies and flatten all modules into top-level forms.
xan_flatten_modules(Forms) ->
    case (not al_truthy(xan_mod_has_forms_p(Forms))) of
        true -> al_cons(true, Forms);
        false ->
            xan_let_ok(
                (cv(xan_mod_collect_all(Forms, #{}, nil, nil, nil)))(),
                [begin
                    Mods = al_at(cv, 0),
                    Morder = al_at(cv, 1),
                    TopImps = al_at(cv, 2),
                    TopForms = al_at(cv, 3),
                    TopDefs = xan_mod_collect_top_defs(TopForms, #{}),
                    TopTyps = xan_mod_collect_top_typs(TopForms, #{}),
                    xan_let_ok(
                        (cycr(xan_mod_check_cycles(Morder, Mods, #{})))(a__fg(
                            begin
                                Bad = xan_mod_scan_forged([Forms], Morder),
                                case (Bad =:= nil orelse Bad =:= []) of
                                    true -> [true];
                                    false -> al_cons(nil, ("Module error: reserved flattened module name is not allowed in source: " ++ Bad))
                                end
                            end
                        )),
                        [xan_let_ok(
                            (mr(xan_mod_flatten_mods(Morder, Mods, nil)))(tier(xan_mod_build_impenv(TopImps, nil, Mods, #{}, #{}, #{}, #{}, #{})), tfr(xan_mod_rw_form_list(TopForms, nil, TopDefs, TopTyps, tier, Mods, nil))),
                            [al_cons(true, xan_append_fast(mr, tfr))]
                        )]
                    )
                end]
            )
    end.

%% Built-in ->> (thread-last) macro expansion (hygienic, runs after module flattening)
%% Reject special forms, keywords, and booleans as step heads inside ->> pipelines.
xan_thread_bad_head_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "__xan_float") orelse
        (Hn =:= "if") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "case") orelse
        (Hn =:= "match") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "if-some") orelse
        (Hn =:= "when-some") orelse
        (Hn =:= "if-match") orelse
        (Hn =:= "when-match") orelse
        (Hn =:= "pack-dyn") orelse
        (Hn =:= "let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "def") orelse
        (Hn =:= "defun") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "newtype") orelse
        (Hn =:= "data") orelse
        (Hn =:= "module") orelse
        (Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "setq") orelse
        (Hn =:= "defvar") orelse
        (Hn =:= "while") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "values") orelse
        (Hn =:= "future") orelse
        (Hn =:= "map") orelse
        (Hn =:= "->>") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "requires") orelse
        (Hn =:= "ensures") orelse
        (Hn =:= "decreases") orelse
        (Hn =:= "law") orelse
        (Hn =:= "bidi-law") orelse
        (Hn =:= "verify-theorem") orelse
        (Hn =:= "nil") orelse
        (Hn =:= "t")).

%% Fast-path scan checking whether any form in the AST mentions the ->> thread-last macro.
xan_has_thread_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (E =:= '->>') of
                true -> true;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xan_has_thread_loop([al_car(E) | al_cons(al_cdr(E), Rem)]);
                    false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                        true -> xan_has_thread_loop(al_cons(xan_vec_to_list(E), Rem));
                        false -> xan_has_thread_loop(Rem)
                    end
                end
            end
    end.

%% Collect all existing lowercase symbol names in the program so ->> generates collision-free __th_N binders.
xan_thread_used_loop(Stk, Used) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Used;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> xan_thread_used_loop(Rem, al_put(Used, string:lowercase(al_str(E)), true));
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xan_thread_used_loop([al_car(E) | al_cons(al_cdr(E), Rem)], Used);
                    false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                        true -> xan_thread_used_loop(al_cons(xan_vec_to_list(E), Rem), Used);
                        false -> xan_thread_used_loop(Rem, Used)
                    end
                end
            end
    end.

%% Allocate the next fresh hygienic __th_N temporary symbol not present in the source AST.
xan_thread_fresh(N, Used) ->
    Nm = ("__th_" ++ al_str(N)),
    case maps:is_key(Nm, Used) of
        true -> xan_thread_fresh(al_wrap((N + 1)), Used);
        false -> {values, al_sym(Nm), al_wrap((N + 1)), al_put(Used, Nm, true)}
    end.

%% Thread a temporary variable into the final argument position of one ->> pipeline step.
xan_thread_apply_step(St, Tsym) ->
    case is_atom(St) of
        true -> case ((St =:= nil orelse St =:= []) orelse
            (St =:= true) orelse
            al_truthy(xan_thread_bad_head_p(string:lowercase(al_str(St))))) of
            true -> xan_err_cat("Invalid ->> step: ", format_sexp(St));
            false -> [true | [St, Tsym]]
        end;
        false -> case ((is_list(St) andalso St =/= []) andalso al_truthy(xan_proper_list_p(St))) of
            true -> Shd = al_car(St),
            case (al_truthy(xan_name_sym_p(Shd)) andalso
                (not al_truthy(xan_thread_bad_head_p(string:lowercase(al_str(Shd)))))) of
                true -> al_cons(true, xan_append_fast(St, [Tsym]));
                false -> xan_err_cat("Invalid ->> step: ", format_sexp(St))
            end;
            false -> xan_err_cat("Invalid ->> step: ", format_sexp(St))
        end
    end.

%% Lower a multi-step ->> pipeline into a sequential let* binding chain.
xan_thread_build_letstar(Steps, PrevSym, N, Used, Acc) ->
    Ar = xan_thread_apply_step(al_car(Steps), PrevSym),
    case al_null(al_car(Ar)) of
        true -> {values, nil, al_cdr(Ar), N, Used};
        false -> case al_null(al_cdr(Steps)) of
            true -> {values, true, ['let*', lists:reverse(Acc), al_cdr(Ar)], N, Used};
            false -> {values, Nsym, N1, U1} = xan_thread_fresh(N, Used),
            xan_thread_build_letstar(al_cdr(Steps), Nsym, N1, U1, al_cons([Nsym, al_cdr(Ar)], Acc))
        end
    end.

%% Extend the lexical binder map across a list of match sub-patterns during ->> expansion.
xan_thread_pat_bind_list(Ps, Bnd) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Bnd;
        false -> xan_thread_pat_bind_list(al_cdr(Ps), xan_thread_pat_bind(al_car(Ps), Bnd))
    end.

%% Record variables bound by a match pattern so shadowed ->> calls are rejected as hygiene errors.
xan_thread_pat_bind(Pat, Bnd) ->
    case is_atom(Pat) of
        true -> case ((Pat =:= nil orelse Pat =:= []) orelse (Pat =:= true) orelse (Pat =:= '_')) of
            true -> Bnd;
            false -> al_put(Bnd, Pat, true)
        end;
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xan_proper_list_p(Pat))) of
            true -> Hd = al_car(Pat),
            case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                true -> Bnd;
                false -> xan_thread_pat_bind_list(al_cdr(Pat), Bnd)
            end;
            false -> Bnd
        end
    end.

%% Hygienically expand ->> pipelines across a list of expressions.
xan_thread_expand_list(Xs, N, Used, Bnd, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            {values, Ok, V, N1, U1} = xan_thread_expand_expr(al_car(Xs), N, Used, Bnd),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, V, N1, U1};
                false -> xan_thread_expand_list(al_cdr(Xs), N1, U1, Bnd, al_cons(V, Acc))
            end
    end.

%% Expand ->> in let/let*/par-let binding RHSes while tracking shadowed local binders.
xan_thread_expand_bnds(Bnds, N, Used, EvalBnd, BodyBnd, SeqP, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used, BodyBnd};
        false ->
            B = al_car(Bnds),
            Lp = case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xan_proper_list_p(B)) andalso
                (xan_proper_list_len(B) =:= 2)) of
                true -> xan_let_lhs_parts(al_car(B));
                false -> nil
            end,
            case (not (Lp =:= nil orelse Lp =:= [])) of
                true ->
                    {values, Ok, Rv, N1, U1} = xan_thread_expand_expr(al_car(al_cdr(B)), N, Used, EvalBnd),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Rv, N1, U1, BodyBnd};
                        false ->
                            Nbnd = al_put(BodyBnd, al_car(Lp), true),
                            Neval = case al_truthy(SeqP) of
                                true -> Nbnd;
                                false -> EvalBnd
                            end,
                            xan_thread_expand_bnds(al_cdr(Bnds), N1, U1, Neval, Nbnd, SeqP, al_cons([al_car(B), Rv], Acc))
                    end;
                false -> xan_thread_expand_bnds(al_cdr(Bnds), N, Used, EvalBnd, BodyBnd, SeqP, al_cons(B, Acc))
            end
    end.

%% Expand ->> pipelines inside cond clause tests and bodies.
xan_thread_expand_cond(Cls, N, Used, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl))) of
                true ->
                    {values, Ok, Cl2, N1, U1} = xan_thread_expand_list(Cl, N, Used, Bnd, nil),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Cl2, N1, U1};
                        false -> xan_thread_expand_cond(al_cdr(Cls), N1, U1, Bnd, al_cons(Cl2, Acc))
                    end;
                false -> xan_thread_expand_cond(al_cdr(Cls), N, Used, Bnd, al_cons(Cl, Acc))
            end
    end.

%% Expand ->> pipelines inside case branch bodies while keeping literal keys intact.
xan_thread_expand_case(Cls, N, Used, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl))) of
                true ->
                    {values, Ok, B2, N1, U1} = xan_thread_expand_list(al_cdr(Cl), N, Used, Bnd, nil),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, B2, N1, U1};
                        false -> xan_thread_expand_case(al_cdr(Cls), N1, U1, Bnd, al_cons(al_cons(al_car(Cl), B2), Acc))
                    end;
                false -> xan_thread_expand_case(al_cdr(Cls), N, Used, Bnd, al_cons(Cl, Acc))
            end
    end.

%% Expand ->> pipelines inside match :when guards and bodies with pattern variables shadowed.
xan_thread_expand_match(Cls, N, Used, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xan_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    Pat = al_car(Cl),
                    Rest = al_cdr(Cl),
                    Abnd = xan_thread_pat_bind(Pat, Bnd),
                    case (al_truthy(xan_when_kw_p(al_car(Rest))) andalso
                        al_pairp(al_cdr(Rest)) andalso
                        al_pairp(al_cdr(al_cdr(Rest)))) of
                        true ->
                            {values, Ok, G2, N1, U1} = xan_thread_expand_expr(al_car(al_cdr(Rest)), N, Used, Abnd),
                            case (Ok =:= nil orelse Ok =:= []) of
                                true -> {values, nil, G2, N1, U1};
                                false ->
                                    {values, Ok2, B2, N2, U2} = xan_thread_expand_list(al_cdr(al_cdr(Rest)), N1, U1, Abnd, nil),
                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                        true -> {values, nil, B2, N2, U2};
                                        false ->
                                            xan_thread_expand_match(
                                                al_cdr(Cls),
                                                N2,
                                                U2,
                                                Bnd,
                                                al_cons([Pat | [al_car(Rest) | al_cons(G2, B2)]], Acc)
                                            )
                                    end
                            end;
                        false ->
                            {values, Ok_1, B2_1, N1_1, U1_1} = xan_thread_expand_list(Rest, N, Used, Abnd, nil),
                            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                true -> {values, nil, B2_1, N1_1, U1_1};
                                false -> xan_thread_expand_match(al_cdr(Cls), N1_1, U1_1, Bnd, al_cons(al_cons(Pat, B2_1), Acc))
                            end
                    end;
                false -> xan_thread_expand_match(al_cdr(Cls), N, Used, Bnd, al_cons(Cl, Acc))
            end
    end.

%% Hygienically expand ->> pipelines within an expression, enforcing syntax and shadowing rules.
xan_thread_expand_expr(Expr, N, Used, Bnd) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> {values, true, Expr, N, Used};
        false -> case (not al_truthy(xan_proper_list_p(Expr))) of
            true -> case (is_atom(al_car(Expr)) andalso (al_car(Expr) =:= '->>')) of
                true -> {values, nil, "Malformed ->>: improper argument list", N, Used};
                false -> {values, true, Expr, N, Used}
            end;
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case (not is_atom(Hd)) of
                true -> xan_thread_expand_list(Expr, N, Used, Bnd, nil);
                false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                    true -> {values, true, Expr, N, Used};
                    false -> case (Hd =:= '->>') of
                        true -> case maps:is_key('->>', Bnd) of
                            true -> {values, nil, "Hygiene violation: cannot call local variable '->>' in call-head position", N, Used};
                            false -> case (Args =:= nil orelse Args =:= []) of
                                true -> {values, nil, "Syntax error: ->> requires at least 1 argument", N, Used};
                                false -> case al_null(al_cdr(Args)) of
                                    true -> xan_thread_expand_expr(al_car(Args), N, Used, Bnd);
                                    false -> {values, Tsym, N1, U1} = xan_thread_fresh(N, Used),
                                    {values, Ok, Built, N2, U2} = xan_thread_build_letstar(al_cdr(Args), Tsym, N1, U1, [[Tsym, al_car(Args)]]),
                                    case (Ok =:= nil orelse Ok =:= []) of
                                        true -> {values, nil, Built, N2, U2};
                                        false -> xan_thread_expand_expr(Built, N2, U2, Bnd)
                                    end
                                end
                            end
                        end;
                        false -> case (((Hd =:= 'let') orelse (Hd =:= 'let*') orelse (Hd =:= 'par-let')) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_truthy(xan_proper_list_p(al_car(Args)))) of
                            true -> {values, Ok_1, B2, N1_1, U1_1, Nbnd} = xan_thread_expand_bnds(al_car(Args), N, Used, Bnd, Bnd, (Hd =:= 'let*'), nil),
                            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                true -> {values, nil, B2, N1_1, U1_1};
                                false ->
                                    {values, Ok2, Bd2, N2_1, U2_1} = xan_thread_expand_list(al_cdr(Args), N1_1, U1_1, Nbnd, nil),
                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                        true -> {values, nil, Bd2, N2_1, U2_1};
                                        false -> {values, true, [Hd | al_cons(B2, Bd2)], N2_1, U2_1}
                                    end
                            end;
                            false -> case (((Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso
                                (not maps:is_key(Hd, Bnd)) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args))) of
                                true -> {values, Ok_2, P2, N1_2, U1_2} = xan_thread_expand_expr(al_car(al_cdr(Args)), N, Used, Bnd),
                                case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                                    true -> {values, nil, P2, N1_2, U1_2};
                                    false ->
                                        Nbnd_1 = case al_truthy(xan_proper_list_p(al_car(Args))) of
                                            true -> xan_mod_bind_syms(xan_extract_binder_names(al_car(Args), nil), Bnd);
                                            false -> Bnd
                                        end,
                                        {values, Ok2_1, Bd2_1, N2_2, U2_2} = xan_thread_expand_list(al_cdr(al_cdr(Args)), N1_2, U1_2, Nbnd_1, nil),
                                        case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                            true -> {values, nil, Bd2_1, N2_2, U2_2};
                                            false -> {values, true, [Hd | [al_car(Args) | al_cons(P2, Bd2_1)]], N2_2, U2_2}
                                        end
                                end;
                                false -> case ((Hd =:= lambda) andalso (not maps:is_key(Hd, Bnd)) andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> Nbnd_2 = case al_truthy(xan_proper_list_p(al_car(Args))) of
                                        true -> xan_mod_bind_syms(xan_extract_binder_names(al_car(Args), nil), Bnd);
                                        false -> Bnd
                                    end,
                                    Lrest = al_cdr(Args),
                                    case ((is_list(Lrest) andalso Lrest =/= []) andalso
                                        al_truthy(xan_arrow_sym_p(al_car(Lrest))) andalso
                                        al_pairp(al_cdr(Lrest)) andalso
                                        al_pairp(al_cdr(al_cdr(Lrest)))) of
                                        true ->
                                            {values, Ok_3, Bd2_2, N1_3, U1_3} = xan_thread_expand_list(al_cdr(al_cdr(Lrest)), N, Used, Nbnd_2, nil),
                                            case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                                                true -> {values, nil, Bd2_2, N1_3, U1_3};
                                                false -> {values, true, [Hd | [al_car(Args) | [al_car(Lrest) | al_cons(al_car(al_cdr(Lrest)), Bd2_2)]]], N1_3, U1_3}
                                            end;
                                        false ->
                                            {values, Ok_4, Bd2_3, N1_4, U1_4} = xan_thread_expand_list(Lrest, N, Used, Nbnd_2, nil),
                                            case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                                                true -> {values, nil, Bd2_3, N1_4, U1_4};
                                                false -> {values, true, [Hd | al_cons(al_car(Args), Bd2_3)], N1_4, U1_4}
                                            end
                                    end;
                                    false -> case (Hd =:= 'cond') of
                                        true -> {values, Ok_5, C2, N1_5, U1_5} = xan_thread_expand_cond(Args, N, Used, Bnd, nil),
                                        case (Ok_5 =:= nil orelse Ok_5 =:= []) of
                                            true -> {values, nil, C2, N1_5, U1_5};
                                            false -> {values, true, al_cons(Hd, C2), N1_5, U1_5}
                                        end;
                                        false -> case ((Hd =:= 'case') andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> {values, Ok_6, K2, N1_6, U1_6} = xan_thread_expand_expr(al_car(Args), N, Used, Bnd),
                                            case (Ok_6 =:= nil orelse Ok_6 =:= []) of
                                                true -> {values, nil, K2, N1_6, U1_6};
                                                false ->
                                                    {values, Ok2_2, C2_1, N2_3, U2_3} = xan_thread_expand_case(al_cdr(Args), N1_6, U1_6, Bnd, nil),
                                                    case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                                        true -> {values, nil, C2_1, N2_3, U2_3};
                                                        false -> {values, true, [Hd | al_cons(K2, C2_1)], N2_3, U2_3}
                                                    end
                                            end;
                                            false -> case ((Hd =:= match) andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> {values, Ok_7, S2, N1_7, U1_7} = xan_thread_expand_expr(al_car(Args), N, Used, Bnd),
                                                case (Ok_7 =:= nil orelse Ok_7 =:= []) of
                                                    true -> {values, nil, S2, N1_7, U1_7};
                                                    false ->
                                                        {values, Ok2_3, C2_2, N2_4, U2_4} = xan_thread_expand_match(al_cdr(Args), N1_7, U1_7, Bnd, nil),
                                                        case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                                                            true -> {values, nil, C2_2, N2_4, U2_4};
                                                            false -> {values, true, [Hd | al_cons(S2, C2_2)], N2_4, U2_4}
                                                        end
                                                end;
                                                false -> {values, Ok_8, A2, N1_8, U1_8} = xan_thread_expand_list(Args, N, Used, Bnd, nil),
                                                case (Ok_8 =:= nil orelse Ok_8 =:= []) of
                                                    true -> {values, nil, A2, N1_8, U1_8};
                                                    false -> {values, true, al_cons(Hd, A2), N1_8, U1_8}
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

%% Expand ->> pipelines inside inline parameter refinement predicates while binding parameter names.
xan_thread_expand_params(Ps, N, Used, Bnd, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used, Bnd};
        false ->
            P = al_car(Ps),
            case al_truthy(xan_rest_kw_p(P)) of
                true -> xan_thread_expand_params(al_cdr(Ps), N, Used, Bnd, al_cons(P, Acc));
                false -> case is_atom(P) of
                    true -> xan_thread_expand_params(al_cdr(Ps), N, Used, al_put(Bnd, P, true), al_cons(P, Acc));
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        al_truthy(xan_proper_list_p(P)) andalso
                        (xan_proper_list_len(P) =:= 2) andalso
                        is_atom(al_car(P))) of
                        true -> xan_thread_expand_params(al_cdr(Ps), N, Used, al_put(Bnd, al_car(P), true), al_cons(P, Acc));
                        false -> case ((is_list(P) andalso P =/= []) andalso
                            al_truthy(xan_proper_list_p(P)) andalso
                            (xan_proper_list_len(P) =:= 3) andalso
                            is_atom(al_car(P))) of
                            true -> Nbnd = al_put(Bnd, al_car(P), true),
                            {values, Ok, Pr2, N1, U1} = xan_thread_expand_expr(al_nth(2, P), N, Used, Nbnd),
                            case (Ok =:= nil orelse Ok =:= []) of
                                true -> {values, nil, Pr2, N1, U1, Nbnd};
                                false ->
                                    xan_thread_expand_params(
                                        al_cdr(Ps),
                                        N1,
                                        U1,
                                        Nbnd,
                                        al_cons([al_car(P), al_car(al_cdr(P)), Pr2], Acc)
                                    )
                            end;
                            false -> xan_thread_expand_params(al_cdr(Ps), N, Used, Bnd, al_cons(P, Acc))
                        end
                    end
                end
            end
    end.

%% Expand ->> pipelines in return refinements, contract clauses, and function body expressions.
xan_thread_expand_rest(Rest, N, Used, Bnd) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Rest))) andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))) of
        true -> Rt = al_car(al_cdr(Rest)),
        After = al_cdr(al_cdr(Rest)),
        {values, Ok, Rt2, N1, U1} = case ((is_list(Rt) andalso Rt =/= []) andalso
            al_truthy(xan_proper_list_p(Rt)) andalso
            (xan_proper_list_len(Rt) =:= 2) andalso
            al_pairp(al_car(al_cdr(Rt))) andalso
            (not (is_atom(al_car(Rt)) andalso
                al_truthy(begin
                    S0 = string:lowercase(al_str(al_car(Rt))),
                    ((S0 =:= "?") orelse
                        (S0 =:= "or") orelse
                        (S0 =:= "tuple") orelse
                        (S0 =:= "values") orelse
                        (S0 =:= "fn") orelse
                        (S0 =:= "struct"))
                end)))) of
            true ->
                {values, Okp, Pr2, Np, Up} = xan_thread_expand_expr(al_car(al_cdr(Rt)), N, Used, al_put(Bnd, result, true)),
                case (Okp =:= nil orelse Okp =:= []) of
                    true -> {values, nil, Pr2, Np, Up};
                    false -> {values, true, [al_car(Rt), Pr2], Np, Up}
                end;
            false -> {values, true, Rt, N, Used}
        end,
        case (Ok =:= nil orelse Ok =:= []) of
            true -> {values, nil, Rt2, N1, U1};
            false -> case ((is_list(After) andalso After =/= []) andalso
                al_truthy(xan_cap_form_p(al_car(After))) andalso
                al_pairp(al_cdr(After))) of
                true -> {values, Ok2, B2, N2, U2} = xan_thread_expand_list(al_cdr(After), N1, U1, Bnd, nil),
                case (Ok2 =:= nil orelse Ok2 =:= []) of
                    true -> {values, nil, B2, N2, U2};
                    false -> {values, true, [al_car(Rest) | [Rt2 | al_cons(al_car(After), B2)]], N2, U2}
                end;
                false -> {values, Ok2_1, B2_1, N2_1, U2_1} = xan_thread_expand_list(After, N1, U1, Bnd, nil),
                case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                    true -> {values, nil, B2_1, N2_1, U2_1};
                    false -> {values, true, [al_car(Rest) | al_cons(Rt2, B2_1)], N2_1, U2_1}
                end
            end
        end;
        false -> case ((is_list(Rest) andalso Rest =/= []) andalso
            al_truthy(xan_cap_form_p(al_car(Rest))) andalso
            al_pairp(al_cdr(Rest))) of
            true -> {values, Ok_1, B2_2, N1_1, U1_1} = xan_thread_expand_list(al_cdr(Rest), N, Used, Bnd, nil),
            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                true -> {values, nil, B2_2, N1_1, U1_1};
                false -> {values, true, al_cons(al_car(Rest), B2_2), N1_1, U1_1}
            end;
            false -> xan_thread_expand_list(Rest, N, Used, Bnd, nil)
        end
    end.

%% Expand ->> pipelines across all top-level definitions, laws, and expressions.
xan_thread_expand_top_loop(Forms, N, Used, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F))) of
                true -> Hd = al_car(F),
                case ((Hd =:= struct) orelse
                    (Hd =:= defstruct) orelse
                    (Hd =:= data) orelse
                    (Hd =:= type) orelse
                    (Hd =:= export) orelse
                    (Hd =:= 'extern-c') orelse
                    (Hd =:= 'export-c')) of
                    true -> xan_thread_expand_top_loop(al_cdr(Forms), N, Used, al_cons(F, Acc));
                    false -> case (al_truthy(xan_def_head_p(Hd)) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        al_truthy(xan_proper_list_p(al_nth(2, F)))) of
                        true -> {values, Ok, Ps2, N1, U1, Bnd} = xan_thread_expand_params(al_nth(2, F), N, Used, #{}, nil),
                        case (Ok =:= nil orelse Ok =:= []) of
                            true -> al_cons(nil, Ps2);
                            false ->
                                {values, Ok2, R2, N2, U2} = xan_thread_expand_rest(al_cdr(al_cdr(al_cdr(F))), N1, U1, Bnd),
                                case (Ok2 =:= nil orelse Ok2 =:= []) of
                                    true -> al_cons(nil, R2);
                                    false ->
                                        xan_thread_expand_top_loop(
                                            al_cdr(Forms),
                                            N2,
                                            U2,
                                            al_cons([Hd | [al_car(al_cdr(F)) | al_cons(Ps2, R2)]], Acc)
                                        )
                                end
                        end;
                        false -> case (((Hd =:= law) orelse (Hd =:= 'bidi-law') orelse (Hd =:= 'verify-theorem')) andalso
                            (xan_proper_list_len(F) >= 5) andalso
                            is_atom(al_car(al_cdr(F))) andalso
                            al_truthy(xan_proper_list_p(al_nth(2, F)))) of
                            true -> Lbnd = case al_truthy(xan_all_symbols_p(al_nth(2, F))) of
                                true -> xan_mod_bind_syms(al_nth(2, F), #{});
                                false -> #{}
                            end,
                            {values, Ok1, L2, N1_1, U1_1} = xan_thread_expand_expr(al_nth(3, F), N, Used, Lbnd),
                            case (Ok1 =:= nil orelse Ok1 =:= []) of
                                true -> al_cons(nil, L2);
                                false ->
                                    {values, Ok2_1, R2_1, N2_1, U2_1} = xan_thread_expand_expr(al_nth(4, F), N1_1, U1_1, Lbnd),
                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                        true -> al_cons(nil, R2_1);
                                        false ->
                                            xan_thread_expand_top_loop(
                                                al_cdr(Forms),
                                                N2_1,
                                                U2_1,
                                                al_cons([Hd | [al_car(al_cdr(F)) | [al_nth(2, F) | [L2 | al_cons(R2_1, al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))]]]], Acc)
                                            )
                                    end
                            end;
                            false -> {values, Ok_1, F2, N1_2, U1_2} = xan_thread_expand_expr(F, N, Used, #{}),
                            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                true -> al_cons(nil, F2);
                                false -> xan_thread_expand_top_loop(al_cdr(Forms), N1_2, U1_2, al_cons(F2, Acc))
                            end
                        end
                    end
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (al_car(F) =:= '->>')) of
                    true -> al_cons(nil, "Malformed ->>: improper argument list");
                    false -> xan_thread_expand_top_loop(al_cdr(Forms), N, Used, al_cons(F, Acc))
                end
            end
    end.

%% Hygienically desugar all ->> thread-last forms across a flattened program.
xan_expand_thread_forms(Forms) ->
    case (not al_truthy(xan_has_thread_loop([Forms]))) of
        true -> al_cons(true, Forms);
        false ->
            Used = xan_thread_used_loop([Forms], #{}),
            xan_thread_expand_top_loop(Forms, 1, Used, nil)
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

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

