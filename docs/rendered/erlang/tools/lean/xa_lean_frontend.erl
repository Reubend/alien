% [Alien pure view (erlang) | 203 fns, 0 structs | 7 effectful]
-module(alien_mod).
-export([xal_fail_cons/1, xal_fail_vec3/1, xal_write_stdout/1, xal_write_stderr/1, xal_err_code/2, xal_err/1, xal_min2/2, xal_rev_append/2, xal_append_fast/2, xal_list_all_p/2, xal_list_map_rev/3, xal_list_map/2, xal_proper_list_len_loop/2, xal_proper_list_len/1, xal_proper_list_p/1, xal_all_symbols_p/1, xal_law_form_valid_p/1, xal_malformed_law/1, xal_ms_since/1, xal_format_ms/1, xal_regular_file_p/1, xal_executable_p/1, xal_trim_ws_right/2, xal_trim_right/1, xal_count_lines_loop/4, xal_count_lines/1, xal_str_contains_p/2, xal_str_starts_with_p/2, xal_join/2, xal_vec_to_list_loop/3, xal_vec_to_list/1, xal_all_digits/3, xal_is_int_str/1, xal_has_f64_p/1, xal_utf8_cont_p/1, xal_utf8_valid_p/3, xal_has_non_utf8_p/1, xal_non_utf8_msg/0, xal_parse_lisp/1, xal_parse_lisp_guarded/1, xal_push_bind_vals/2, xal_push_cond_clauses/2, xal_when_kw_p/1, xal_split_match_clause/1, xal_push_case_clauses/2, xal_push_match_clauses/2, xal_impure_op_p/1, xal_pure_special_p/1, xal_builtin_arity_range/1, xal_arity_error_text/3, xal_builtin_arity_problem/2, xal_pure_builtin_p/1, xal_rest_sym_p/1, xal_let_lhs_parts/1, xal_let_lhs_sym/1, xal_let_binds_no_dup_p/2, xal_aval_guard_supported_p/1, xal_opt_types_aval_guard_supported_p/1, xal_valid_let_binds_eff_p/3, xal_valid_let_binds_p/2, xal_mv_binder_syms/2, xal_valid_mv_binders_p/4, xal_parse_lambda_params_loop/4, xal_parse_lambda_form/1, xal_valid_clauses_p/1, xal_pure_add_sym/2, xal_pure_add_syms/2, xal_pure_add_pat_vars_list/3, xal_pure_add_pat_vars/3, xal_pure_push/3, xal_key_parts_size/3, xal_key_size/3, xal_map_literal_keys_ok/2, xal_verified_keys_p/2, xal_key_refine_then/2, xal_pure_push_let_loop/5, xal_pure_push_let/5, xal_pure_push_cond_clauses_rev/3, xal_pure_push_case_clauses_rev/3, xal_pure_push_match_clauses_rev/4, xal_check_expr_pure_loop/7, xal_bang_base_p/1, xal_unbang_type_str/1, xal_known_type_sym_p/1, xal_i64_type_p/1, xal_int_exact_type_p/1, xal_num_type_p/1, xal_f64_type_p/1, xal_all_i64_types_p/1, xal_struct_raw_i64_p/1, xal_struct_raw_f64_p/1, xal_struct_guard_pred/2, xal_unwrap_opt_type/2, xal_unwrap_struct_type/2, xal_fn_i64_guard/3, xal_field_conds/5, xal_data_ctor_wrap/4, xal_data_ctor_names/3, xal_data_ctor_lets/2, xal_parse_param_list_loop/6, xal_parse_param_list_with/2, xal_parse_param_list/1, xal_arrow_sym_p/1, xal_sym_bang_p/1, xal_cap_name_valid_p/1, xal_eff_var_sym_p/1, xal_eff_has_concrete_cap_p/1, xal_type_has_future_p/1, xal_type_has_impure_fn_p/1, xal_type_pure_ok_p/1, xal_opt_types_pure_ok_p/1, xal_variants_types_pure_ok_p/1, xal_fn_eff_list_valid_p/3, xal_fn_eff_spec_valid_with_p/3, xal_fn_eff_spec_valid_p/2, xal_fn_eff_spec_shape_p/1, xal_cap_form_p/1, xal_parse_one_cap_with/2, xal_parse_one_cap/1, xal_parse_cap_list_loop_with/5, xal_parse_fn_cap_spec_with/2, xal_parse_fn_cap_spec/1, xal_type_expr_list_eff_p/4, xal_type_expr_list_p/3, xal_or_member_list_eff_p/5, xal_type_expr_p_with_eff/5, xal_rest_list_type_p/3, xal_type_expr_p_with/4, xal_type_expr_p/2, xal_type_expr_head_p/2, xal_ret_mentions_result_loop/1, xal_ret_mentions_result_p/1, xal_ret_pred_head_p/1, xal_tparams_has_name_p/2, xal_split_ret_refinement_in/4, xal_split_ret_refinement_with/2, xal_split_contracts_loop/4, xal_reserved_type_name_p/1, xal_decl_reserved_type_name_p/1, xal_tparam_sym_valid_p/1, xal_parse_tparams_checked/4, xal_parse_defun_tparams_checked/6, xal_parse_defun_header_checked/1, xal_parse_type_alias_header_checked/1, xal_parse_defun_form_with/2, xal_parse_defun_form/1, xal_check_tparams_loop/2, xal_type_decl_name_valid_p/1, xal_parse_type_header/1, xal_collect_type_names_loop/2, xal_defstruct_raw_fields_with/3, xal_parse_defstruct_form_with/2, xal_parse_defstruct_form/1, xal_parse_data_variant/1, xal_parse_data_variants_loop/2, xal_parse_data_form/1, xal_last_slash_loop/3, xal_mod_split_prefix/1, xal_sym_perm/1, xal_struct_op_sym_make/1, xal_struct_op_sym_pred/1, xal_struct_op_sym_get/2, xal_struct_op_sym_set/2, xal_allow_struct_fields/3, xal_allow_data_variants/2, xal_collect_allowed_ops_loop/5, xal_collect_vmap_from_parsed/2, xal_tmap_with_tparams/2, xal_check_opt_types_valid_eff_p/5, xal_check_opt_types_valid_with_p/3, xal_check_opt_types_valid_p/2, xal_check_variants_types_valid_eff_p/3, xal_check_variants_types_valid_p/2, xal_collect_all_tparams_tmap/2, xal_ta_id_subst/2, xal_ta_bind_subst/3, xal_ta_charge_size/2, xal_ta_expand_type_list_budget/7, xal_ta_make_opt/1, xal_canon_prim_sym/1, xal_canon_prim_type_list/2, xal_canon_prim_type_expr/1, xal_type_member_p/2, xal_type_is_unique_p/1, xal_ta_flatten_or/3]).
-export_type([xal_strlist/0, xal_symlist/0, xal_strmap/0, xal_strset/0, xal_symset/0, xal_symuset/0, xal_symintumap/0, xal_symanyumap/0, xal_symlistumap/0, xal_strpair/0, xal_respair/0, xal_res/1, xal_pred/1]).

%% Type aliases for common Alien-to-Lean extractor container, result, and predicate shapes.
-type xal_strlist() :: list(string()).

-type xal_symlist() :: list(atom()).

-type xal_strmap() :: #{string() => string()}.

-type xal_strset() :: #{string() => boolean()}.

-type xal_symset() :: #{atom() => boolean()}.

-type xal_symuset() :: #{atom() => boolean()}.

-type xal_symintumap() :: #{atom() => integer()}.

-type xal_symanyumap() :: #{atom() => any()}.

-type xal_symlistumap() :: #{atom() => list(atom())}.

-type xal_strpair() :: {string(), string()}.

-type xal_respair() :: {boolean(), any()}.

-type xal_res(A) :: {boolean(), A}.

-type xal_pred(A) :: fun((A) -> boolean()).

%% Hygienic Result short-circuiting binders for (cons t val) / (cons nil err)
% @macro
xal_let_ok(Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ([progn] ++ Body)
            end;
        false ->
            B = al_car(Bnds),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], 'res#', ['let', [[al_car(B), [cdr, 'res#']]], (['xal-let-ok'] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Short-circuiting Result binder that maps the first error through err-fn before aborting.
% @macro
xal_let_ok_or(ErrFn, Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ([progn] ++ Body)
            end;
        false ->
            B = al_car(Bnds),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], [ErrFn, [cdr, 'res#']], ['let', [[al_car(B), [cdr, 'res#']]], (['xal-let-ok-or'] ++ [ErrFn] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Short-circuiting Result binder that collapses any error pair into nil for optional parsers.
% @macro
xal_let_ok_nil(Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ([progn] ++ Body)
            end;
        false ->
            B = al_car(Bnds),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], nil, ['let', [[al_car(B), [cdr, 'res#']]], (['xal-let-ok-nil'] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Discovered pure macros (via alien-fmt --discover-macros)
%% Checks whether an AST/IR node pair starts with the given tag symbol.
% @macro
xaln_tag_p(Node, Tag) ->
    [eq, [car, Node], Tag].

%% Emits a typed Lean binary-operator application when both operands match expected scalar types.
% @macro
xaln_emit_binop(E0, E1, T0, T1, RetTy, Pfx) ->
    ['let*', [['v0#', E0], ['v1#', E1]], ['if', ['and', ['not', [null, 'v0#']], ['not', [null, 'v1#']], ['xaln-tag-p', 'v0#', T0], ['xaln-tag-p', 'v1#', T1]], [cons, RetTy, [cat, Pfx, [cdr, 'v0#'], " ", [cdr, 'v1#'], ")"]], nil]].

%% Discards an error message and returns the empty failure sentinel (nil . nil).
% -spec xal_fail_cons(any()) -> {boolean(), any()}.
xal_fail_cons(_Msg) ->
    [nil].

%% Packs an extraction failure message into a 3-slot result vector for callers expecting a triple.
% -spec xal_fail_vec3(string()) -> list(any()).
xal_fail_vec3(Msg) ->
    al_vec([nil, Msg, nil]).

%% Writes a string to stdout, stripping a trailing newline because Alien's print appends one.
% !caps: !io
% -spec xal_write_stdout(string()) -> any().
xal_write_stdout(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(S, -1) =:= 10) of
            true -> print(al_sub(S, 0, al_wrap((N - 1))));
            false -> print(S)
        end
    end.

%% Writes diagnostics to stderr when /dev/stderr exists, falling back to stdout otherwise.
% !caps: (!io !fs)
% -spec xal_write_stderr(string()) -> any().
xal_write_stderr(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (not al_null(sys_stat("/dev/stderr"))) of
            true -> case (al_at(S, -1) =:= 10) of
                true -> print_err(al_sub(S, 0, al_wrap((N - 1))));
                false -> print_err(S)
            end;
            false -> xal_write_stdout(S)
        end
    end.

%% Prints a prefixed alien-lean error diagnostic to stderr and returns the specified exit status.
% !caps: (!io !fs)
% -spec xal_err_code(string(), integer()) -> integer().
xal_err_code(Msg, Code) ->
    xal_write_stderr(("alien-lean: error: " ++ Msg ++ "\n")),
    Code.

%% Prints a prefixed alien-lean error diagnostic to stderr and returns exit code 1.
% !caps: (!io !fs)
% -spec xal_err(string()) -> integer().
xal_err(Msg) ->
    xal_err_code(Msg, 1).

%% Returns the smaller of two fixnums.
% -spec xal_min2(integer(), integer()) -> integer().
xal_min2(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

%% Tail-recursively prepends a reversed list onto a tail list without stack growth.
% -spec xal_rev_append(list(A), list(A)) -> list(A).
xal_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xal_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Concatenates two lists in linear time using tail-recursive reversal.
% -spec xal_append_fast(list(A), list(A)) -> list(A).
xal_append_fast(Xs, Ys) ->
    xal_rev_append(lists:reverse(Xs), Ys).

%% Tail-recursively checks that every element of a list satisfies a predicate function.
% -spec xal_list_all_p(xal_pred(A), list(A)) -> boolean().
xal_list_all_p(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> xal_list_all_p(Pred, al_cdr(Xs));
            false -> nil
        end
    end.

%% Tail-recursively maps a function over a list into a reversed accumulator.
% -spec xal_list_map_rev(fun((A) -> B), list(A), list(B)) -> list(B).
xal_list_map_rev(F, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_list_map_rev(F, al_cdr(Xs), al_cons(F(al_car(Xs)), Acc))
    end.

%% Maps a pure function over a list in linear time preserving element order.
% -spec xal_list_map(fun((A) -> B), list(A)) -> list(B).
xal_list_map(F, Xs) ->
    xal_list_map_rev(F, Xs, nil).

%% Tail-recursively counts elements of a proper list, returning -1 if an improper tail is encountered.
% -spec xal_proper_list_len_loop(any(), integer()) -> integer().
xal_proper_list_len_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xal_proper_list_len_loop(al_cdr(Xs), al_wrap((Acc + 1)));
            false -> -1
        end
    end.

%% Returns the length of a proper list, or -1 for dotted/non-list values.
% -spec xal_proper_list_len(any()) -> integer().
xal_proper_list_len(Xs) ->
    xal_proper_list_len_loop(Xs, 0).

%% Tests whether a value is a nil-terminated proper list.
% -spec xal_proper_list_p(any()) -> boolean().
xal_proper_list_p(Xs) ->
    (xal_proper_list_len(Xs) >= 0).

%% Validates that a value is a proper list whose elements are all symbols (e.g. law binder lists).
% -spec xal_all_symbols_p(any()) -> boolean().
xal_all_symbols_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_atom(al_car(Xs))) of
            true -> xal_all_symbols_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Checks the 5-element syntactic shape of law/bidi-law/verify-theorem forms before purity checking.
xal_law_form_valid_p(F) ->
    case (xal_proper_list_len(F) =:= 5) of
        true ->
            case is_atom(al_car(al_cdr(F))) of
                true ->
                    case (not al_null(al_car(al_cdr(F)))) of
                        true ->
                            case (not (al_car(al_cdr(F)) =:= true)) of
                                true ->
                                    xal_all_symbols_p(al_nth(2, F));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Builds a uniform error result for syntactically invalid law or verify-theorem declarations.
xal_malformed_law(F) ->
    al_cons(nil, ("Malformed " ++ al_str(al_car(F)) ++ ": expected (name (vars...) lhs rhs)")).

%% Computes non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
% !caps: !io
xal_ms_since(T0) ->
    Dt = (sys_time_ns() - T0),
    case (Dt < 0) of
        true -> 0;
        false -> al_div(Dt, 1000000)
    end.

%% Formats a nanosecond duration as rounded milliseconds with one decimal digit for CLI timing logs.
xal_format_ms(DtNs) ->
    SafeDt = case (DtNs < 0) of
        true -> 0;
        false -> DtNs
    end,
    Tenths = al_div((SafeDt + 50000), 100000),
    Whole = al_div(Tenths, 10),
    Frac = al_mod(Tenths, 10),
    (al_str(Whole) ++ "." ++ al_str(Frac)).

%% Checks via guarded sys-stat that a path exists and is a regular file (S_IFREG), failing closed on EACCES/ELOOP/FIFO.
% !caps: (!fs-ro !try)
% -spec xal_regular_file_p(string()) -> boolean().
xal_regular_file_p(Path) ->
    Sr = al_try(fun() -> sys_stat(Path) end),
    St = case ((is_tuple(Sr) andalso element(1, Sr) =:= al_vec) andalso (al_at(Sr, 0) =:= ok)) of
        true -> al_at(Sr, 1);
        false -> nil
    end,
    ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 32768)).

%% Checks via guarded sys-stat that a path is a regular file (S_IFREG) with any POSIX execute permission bit (0o111) set.
% !caps: (!fs-ro !try)
% -spec xal_executable_p(string()) -> boolean().
xal_executable_p(Path) ->
    Sr = al_try(fun() -> sys_stat(Path) end),
    St = case ((is_tuple(Sr) andalso element(1, Sr) =:= al_vec) andalso (al_at(Sr, 0) =:= ok)) of
        true -> al_at(Sr, 1);
        false -> nil
    end,
    ((not (St =:= nil orelse St =:= [])) andalso
        ((al_nth(2, St) band 61440) =:= 32768) andalso
        (not ((al_nth(2, St) band 73) =:= 0))).

%% Scans backwards to strip trailing ASCII space, tab, CR, and LF bytes from a string.
% -spec xal_trim_ws_right(string(), integer()) -> string().
xal_trim_ws_right(S, I) ->
    case (I =< 0) of
        true -> "";
        false ->
            C = al_at(S, al_wrap((I - 1))),
            case ((C =:= 32) orelse (C =:= 10) orelse (C =:= 13) orelse (C =:= 9)) of
                true -> xal_trim_ws_right(S, al_wrap((I - 1)));
                false -> al_sub(S, 0, I)
            end
    end.

%% Trims trailing ASCII whitespace from a string.
% -spec xal_trim_right(string()) -> string().
xal_trim_right(S) ->
    xal_trim_ws_right(S, al_len(S)).

%% Tail-recursively counts newline bytes in a string using fast byte-search scans.
% -spec xal_count_lines_loop(string(), integer(), integer(), integer()) -> integer().
xal_count_lines_loop(S, I, N, Acc) ->
    Hit = bytes_find_byte(S, I, 10),
    case (Hit < 0) of
        true -> Acc;
        false -> xal_count_lines_loop(S, al_wrap((Hit + 1)), N, al_wrap((Acc + 1)))
    end.

%% Counts display lines in emitted Lean source, counting a non-newline-terminated final line.
% -spec xal_count_lines(string()) -> integer().
xal_count_lines(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> 0;
        false ->
            Nls = xal_count_lines_loop(S, 0, N, 0),
            case (al_at(S, al_wrap((N - 1))) =:= 10) of
                true -> Nls;
                false -> al_wrap((Nls + 1))
            end
    end.

%% Reports whether a string contains a literal byte substring.
% -spec xal_str_contains_p(string(), string()) -> boolean().
xal_str_contains_p(Hay, Needle) ->
    (string_find(Hay, Needle, 0) >= 0).

%% Reports whether a string starts with a given literal byte prefix.
% -spec xal_str_starts_with_p(string(), string()) -> boolean().
xal_str_starts_with_p(S, Pfx) ->
    string_eq_at(S, 0, Pfx).

%% Joins Lean source fragments in one allocation without building an interleaved list.
% -spec xal_join(xal_strlist(), string()) -> string().
xal_join(Items, Sep) ->
    string_join(Items, Sep).

%% Walks a vector backwards to construct its element list in original order.
% -spec xal_vec_to_list_loop(list(A), integer(), list(A)) -> list(A).
xal_vec_to_list_loop(V, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xal_vec_to_list_loop(V, al_wrap((I - 1)), al_cons(al_at(V, I), Acc))
    end.

%% Converts a vector into a proper list for uniform AST traversal.
% -spec xal_vec_to_list(list(A)) -> list(A).
xal_vec_to_list(V) ->
    xal_vec_to_list_loop(V, al_wrap((al_len(V) - 1)), nil).

%% Source reader.  The extractor MUST read a program exactly as the compiler does, so it uses the builtin `parse-lisp`
%% (the compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, dotted tails,
%% ASCII case folding of symbols) instead of a private re-implementation; a re-implementation drifted (it did not know
%% `|"|`, so `(quote |"|)` read as two atoms and a one-argument `eq` was extracted).  Guarded parsing uses pure `try-parse-lisp`.
%% f64 values have no faithful Lean model (a Lean Float is not the runtime's IEEE double under every operation and the
%% printed form is only opaque), so a float literal anywhere in a program -- code or quoted data -- is rejected here
%% rather than modelled as exact.  (`|1.5|` is a symbol, not a float literal, and is accepted.)
%% Checks that every byte in a string slice is an ASCII decimal digit.
% -spec xal_all_digits(string(), integer(), integer()) -> boolean().
xal_all_digits(S, Idx, N) ->
    case (Idx >= N) of
        true -> true;
        false ->
            Cc = al_at(S, Idx),
            case ((Cc < 48) orelse (Cc > 57)) of
                true -> nil;
                false -> xal_all_digits(S, al_wrap((Idx + 1)), N)
            end
    end.

%% Recognizes signed or unsigned base-10 integer spellings to distinguish exact ints from floats.
% -spec xal_is_int_str(string()) -> boolean().
xal_is_int_str(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false ->
            C0 = al_at(S, 0),
            case ((C0 =:= 45) andalso (N > 1)) of
                true -> xal_all_digits(S, 1, N);
                false -> xal_all_digits(S, 0, N)
            end
    end.

%% Iteratively walks parsed S-expressions and vectors to detect any unmodelled f64 literal.
% -spec xal_has_f64_p(list(any())) -> boolean().
xal_has_f64_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case is_float(X) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xal_has_f64_p([al_car(X) | al_cons(al_cdr(X), Rest)]);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xal_has_f64_p(xal_rev_append(lists:reverse(xal_vec_to_list(X)), Rest));
                        false -> xal_has_f64_p(Rest)
                    end
                end
            end
    end.

%% Tests whether a byte is a UTF-8 continuation byte (0x80..0xBF).
% -spec xal_utf8_cont_p(integer()) -> boolean().
xal_utf8_cont_p(B) ->
    ((B >= 128) andalso (B =< 191)).

%% Lean reads its source as UTF-8 and silently turns every invalid byte sequence into U+FFFD, so a literal is
%% modelled faithfully only when bytes [i, n) are strict RFC 3629 UTF-8 (no overlongs, surrogates or > U+10FFFF).
% -spec xal_utf8_valid_p(string(), integer(), integer()) -> boolean().
xal_utf8_valid_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            B0 = al_at(S, I),
            case (B0 < 128) of
                true -> xal_utf8_valid_p(S, al_wrap((I + 1)), N);
                false -> case ((B0 >= 194) andalso (B0 =< 223)) of
                    true -> case ((al_wrap((I + 1)) < N) andalso al_truthy(xal_utf8_cont_p(al_at(S, al_wrap((I + 1)))))) of
                        true -> xal_utf8_valid_p(S, al_wrap((I + 2)), N);
                        false -> nil
                    end;
                    false -> case ((B0 >= 224) andalso (B0 =< 239)) of
                        true -> case ((al_wrap((I + 2)) < N) andalso
                            al_truthy(begin
                                B1 = al_at(S, al_wrap((I + 1))),
                                case (B0 =:= 224) of
                                    true -> ((B1 >= 160) andalso (B1 =< 191));
                                    false -> case (B0 =:= 237) of
                                        true -> ((B1 >= 128) andalso (B1 =< 159));
                                        false -> xal_utf8_cont_p(B1)
                                    end
                                end
                            end) andalso
                            al_truthy(xal_utf8_cont_p(al_at(S, al_wrap((I + 2)))))) of
                            true -> xal_utf8_valid_p(S, al_wrap((I + 3)), N);
                            false -> nil
                        end;
                        false -> case ((B0 >= 240) andalso (B0 =< 244)) of
                            true -> case ((al_wrap((I + 3)) < N) andalso
                                al_truthy(begin
                                    B1_1 = al_at(S, al_wrap((I + 1))),
                                    case (B0 =:= 240) of
                                        true -> ((B1_1 >= 144) andalso (B1_1 =< 191));
                                        false -> case (B0 =:= 244) of
                                            true -> ((B1_1 >= 128) andalso (B1_1 =< 143));
                                            false -> xal_utf8_cont_p(B1_1)
                                        end
                                    end
                                end) andalso
                                al_truthy(xal_utf8_cont_p(al_at(S, al_wrap((I + 2))))) andalso
                                al_truthy(xal_utf8_cont_p(al_at(S, al_wrap((I + 3)))))) of
                                true -> xal_utf8_valid_p(S, al_wrap((I + 4)), N);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Iteratively walks parsed S-expressions and vectors for any string or symbol name whose bytes are not valid UTF-8
%% (a runtime byte string that no Lean `String` can represent); returns t when one is found.
% -spec xal_has_non_utf8_p(list(any())) -> boolean().
xal_has_non_utf8_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case is_list(X) of
                true -> case al_truthy(xal_utf8_valid_p(X, 0, al_len(X))) of
                    true -> xal_has_non_utf8_p(Rest);
                    false -> true
                end;
                false -> case is_atom(X) of
                    true -> Nm = al_str(X),
                    case al_truthy(xal_utf8_valid_p(Nm, 0, al_len(Nm))) of
                        true -> xal_has_non_utf8_p(Rest);
                        false -> true
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xal_has_non_utf8_p([al_car(X) | al_cons(al_cdr(X), Rest)]);
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> xal_has_non_utf8_p(xal_rev_append(lists:reverse(xal_vec_to_list(X)), Rest));
                            false -> xal_has_non_utf8_p(Rest)
                        end
                    end
                end
            end
    end.

%% Fail-closed message for a string or symbol whose bytes Lean would read back as a different (U+FFFD) value.
% -spec xal_non_utf8_msg() -> string().
xal_non_utf8_msg() ->
    "string literal or symbol name is not valid UTF-8 (Lean would decode it as a different string; extraction fails closed)".

%% Parses Alien source via the compiler's own parse-lisp reader and fails closed on any f64 or non-UTF-8 literal.
% -spec xal_parse_lisp(string()) -> xal_respair().
xal_parse_lisp(Src) ->
    Forms = parse_lisp(Src),
    case al_truthy(xal_has_f64_p([Forms])) of
        true -> al_cons(nil, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)");
        false -> case al_truthy(xal_has_non_utf8_p([Forms])) of
            true -> al_cons(nil, xal_non_utf8_msg());
            false -> al_cons(true, Forms)
        end
    end.

%% Parses Alien source with pure `try-parse-lisp`, returning `(t . forms)` or `(nil . msg)` without `!try`.
% -spec xal_parse_lisp_guarded(string()) -> xal_respair().
xal_parse_lisp_guarded(Src) ->
    R = al_try_parse_lisp(Src),
    case (not (al_at(R, 0) =:= ok)) of
        true -> al_cons(nil, ("parse error: " ++ al_str(al_at(R, 1))));
        false -> case al_truthy(xal_has_f64_p([al_at(R, 1)])) of
            true -> al_cons(nil, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)");
            false -> case al_truthy(xal_has_non_utf8_p([al_at(R, 1)])) of
                true -> al_cons(nil, xal_non_utf8_msg());
                false -> al_cons(true, al_at(R, 1))
            end
        end
    end.

%% Pushes right-hand-side expressions of let-style bindings onto a traversal worklist.
xal_push_bind_vals(Binds, Stk) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> Stk;
        false ->
            B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> xal_push_bind_vals(al_cdr(Binds), al_cons(al_car(al_cdr(B)), Stk));
                false -> xal_push_bind_vals(al_cdr(Binds), Stk)
            end
    end.

%% Pushes all test and body expressions from cond clauses onto a traversal worklist.
xal_push_cond_clauses(Clauses, Stk) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Clauses),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xal_push_cond_clauses(al_cdr(Clauses), xal_rev_append(Cl, Stk));
                false -> xal_push_cond_clauses(al_cdr(Clauses), Stk)
            end
    end.

%% Recognizes the case-insensitive :when guard keyword inside match clauses.
xal_when_kw_p(X) ->
    (is_atom(X) andalso (string:lowercase(al_str(X)) =:= ":when")).

%% Returns (vec ok pat has-guard guard body-list)
xal_split_match_clause(Cl) ->
    case ((not (is_list(Cl) andalso Cl =/= [])) orelse (not al_truthy(xal_proper_list_p(Cl)))) of
        true -> al_vec([nil, nil, nil, nil, nil]);
        false ->
            Pat = al_car(Cl),
            Rest = al_cdr(Cl),
            case ((is_list(Rest) andalso Rest =/= []) andalso al_truthy(xal_when_kw_p(al_car(Rest)))) of
                true ->
                    case (al_pairp(al_cdr(Rest)) andalso al_pairp(al_cdr(al_cdr(Rest)))) of
                        true -> al_vec([true, Pat, true, al_nth(1, Rest), al_cdr(al_cdr(Rest))]);
                        false -> al_vec([nil, nil, nil, nil, nil])
                    end;
                false -> al_vec([true, Pat, nil, true, Rest])
            end
    end.

%% Pushes body expressions of case clauses (skipping datum key lists) onto a traversal worklist.
xal_push_case_clauses(Clauses, Stk) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                true -> xal_push_case_clauses(al_cdr(Clauses), xal_rev_append(al_cdr(Cl), Stk));
                false -> xal_push_case_clauses(al_cdr(Clauses), Stk)
            end
    end.

%% Validates match clause structure and pushes each arm's optional :when guard and body onto the stack.
xal_push_match_clauses(Clauses, Stk) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Sr = xal_split_match_clause(al_car(Clauses)),
            case al_null(al_at(Sr, 0)) of
                true -> [nil];
                false ->
                    Hasg = al_at(Sr, 2),
                    Guard = al_at(Sr, 3),
                    Body = al_at(Sr, 4),
                    _Th1 = case al_truthy(Hasg) of
                        true -> al_cons(Guard, Stk);
                        false -> Stk
                    end,
                    _Th2 = xal_rev_append(Body, _Th1),
                    xal_push_match_clauses(al_cdr(Clauses), _Th2)
            end
    end.

%% Identifies stateful, I/O, actor, FFI, JIT, or unmodelled float-vector primitives forbidden in pure code.
xal_impure_op_p(Sym) ->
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
                (S =:= "future") orelse
                (S =:= "force") orelse
                (S =:= "futurep") orelse
                (S =:= "self") orelse
                (S =:= "send") orelse
                (S =:= "recv") orelse
                (S =:= "recv-timeout") orelse
                (S =:= "monitor") orelse
                (S =:= "make-pid") orelse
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
                (S =:= "ffi-alloc-buf") orelse
                (S =:= "ffi-free-buf") orelse
                (S =:= "ffi-state-get") orelse
                (S =:= "ffi-state-set") orelse
                (S =:= "ffi-secret-alloc") orelse
                (S =:= "ffi-zeroize!") orelse
                (S =:= "sys-fd-read-ptr") orelse
                (S =:= "sys-fd-read-exact-ptr") orelse
                (S =:= "sys-fd-write-ptr") orelse
                (S =:= "sys-fd-read-bytes") orelse
                (S =:= "sys-fd-write-bytes"))
    end.

%% Recognizes pure core special forms accepted by the Lean extractor.
xal_pure_special_p(Op) ->
    case Op of
        quote -> true;
        'if' -> true;
        'let' -> true;
        'par-let' -> true;
        'let*' -> true;
        'mv-let' -> true;
        bind -> true;
        lambda -> true;
        values -> true;
        progn -> true;
        'with-arena' -> true;
        'and' -> true;
        'or' -> true;
        'cond' -> true;
        'case' -> true;
        match -> true;
        _ -> nil
    end.

%% Builtin argument-count ranges, mirrored from the compiler (xa-builtin-info / xa-builtin-arity-range in
%% src/xa_comp_mac.aln): (min . max), max -1 = unbounded; nil = not checked here (+ * list append vec cat
%% string-append and map accept any count).
xal_builtin_arity_range(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= '/'; AlCase_1 =:= mod; AlCase_1 =:= 'fx+'; AlCase_1 =:= 'fx*'; AlCase_1 =:= 'fx/'; AlCase_1 =:= fxmod; AlCase_1 =:= fxand; AlCase_1 =:= fxor; AlCase_1 =:= fxxor; AlCase_1 =:= fxshl; AlCase_1 =:= fxshr; AlCase_1 =:= fxmulhi; AlCase_1 =:= '<'; AlCase_1 =:= '>'; AlCase_1 =:= '<='; AlCase_1 =:= '>='; AlCase_1 =:= '='; AlCase_1 =:= 'fx<'; AlCase_1 =:= 'fx>'; AlCase_1 =:= 'fx<='; AlCase_1 =:= 'fx>='; AlCase_1 =:= 'fx='; AlCase_1 =:= eq; AlCase_1 =:= equal; AlCase_1 =:= cons; AlCase_1 =:= nth; AlCase_1 =:= assoc; AlCase_1 =:= member; AlCase_1 =:= 'vec-ref'; AlCase_1 =:= 'vec-append'; AlCase_1 =:= 'vec-push'; AlCase_1 =:= 'vec-take'; AlCase_1 =:= 'vec-drop'; AlCase_1 =:= 'i64-vec-make'; AlCase_1 =:= 'i64-vec-ref'; AlCase_1 =:= 'f32-vec-make'; AlCase_1 =:= 'f32-vec-ref'; AlCase_1 =:= 'f32-vec-add'; AlCase_1 =:= 'f32-vec-scale'; AlCase_1 =:= 'i32-vec-make'; AlCase_1 =:= 'i32-vec-ref'; AlCase_1 =:= 'i32-vec-add'; AlCase_1 =:= 'i32-vec-dot'; AlCase_1 =:= 'u8-vec-make'; AlCase_1 =:= 'u8-vec-ref'; AlCase_1 =:= 'map-get'; AlCase_1 =:= 'map-has'; AlCase_1 =:= 'map-del'; AlCase_1 =:= get; AlCase_1 =:= has; AlCase_1 =:= del; AlCase_1 =:= 'char-code-at'; AlCase_1 =:= byte; AlCase_1 =:= at; AlCase_1 =:= 'list-head-or' -> al_cons(2, 2);
        AlCase_2 when AlCase_2 =:= car; AlCase_2 =:= cdr; AlCase_2 =:= cadr; AlCase_2 =:= cddr; AlCase_2 =:= caar; AlCase_2 =:= cdar; AlCase_2 =:= reverse; AlCase_2 =:= length; AlCase_2 =:= null; AlCase_2 =:= 'not'; AlCase_2 =:= pairp; AlCase_2 =:= numberp; AlCase_2 =:= fixnump; AlCase_2 =:= symbolp; AlCase_2 =:= stringp; AlCase_2 =:= vecp; AlCase_2 =:= mapp; AlCase_2 =:= pidp; AlCase_2 =:= 'i64-vecp'; AlCase_2 =:= 'f64-vecp'; AlCase_2 =:= 'f32-vecp'; AlCase_2 =:= 'i32-vecp'; AlCase_2 =:= 'u8-vecp'; AlCase_2 =:= 'vec-len'; AlCase_2 =:= 'vec-tail'; AlCase_2 =:= 'i64-vec-from-list'; AlCase_2 =:= 'i64-vec-len'; AlCase_2 =:= 'i64-vec-sum'; AlCase_2 =:= 'i64-popcnt'; AlCase_2 =:= 'i64-ctz'; AlCase_2 =:= 'i64-clz'; AlCase_2 =:= 'f32-vec-from-list'; AlCase_2 =:= 'f32-vec-len'; AlCase_2 =:= 'i32-vec-from-list'; AlCase_2 =:= 'i32-vec-len'; AlCase_2 =:= 'i32-vec-sum'; AlCase_2 =:= 'u8-vec-from-list'; AlCase_2 =:= 'u8-vec-len'; AlCase_2 =:= 'u8-vec-sum'; AlCase_2 =:= 'map-len'; AlCase_2 =:= 'string-length'; AlCase_2 =:= 'symbol-to-string'; AlCase_2 =:= 'string-to-symbol'; AlCase_2 =:= sym; AlCase_2 =:= 'number-to-string'; AlCase_2 =:= str; AlCase_2 =:= 'string-to-number'; AlCase_2 =:= int; AlCase_2 =:= len -> al_cons(1, 1);
        AlCase_3 when AlCase_3 =:= 'vec-set'; AlCase_3 =:= 'vec-sub'; AlCase_3 =:= 'i64-vec-set'; AlCase_3 =:= 'f32-vec-set'; AlCase_3 =:= 'i32-vec-set'; AlCase_3 =:= 'u8-vec-set'; AlCase_3 =:= 'u8-vec-find'; AlCase_3 =:= 'map-put'; AlCase_3 =:= put; AlCase_3 =:= substring; AlCase_3 =:= sub; AlCase_3 =:= 'map-get-or'; AlCase_3 =:= 'get-or'; AlCase_3 =:= 'vec-get-or' -> al_cons(3, 3);
        'make-map' -> al_cons(0, 0);
        '-' -> al_cons(1, -1);
        'fx-' -> al_cons(1, 2);
        _ -> xal_bytes_builtin_arity(Op)
    end.

%% Formats a compiler-compatible arity mismatch diagnostic from a builtin's (min . max) range.
% -spec xal_arity_error_text(string(), {integer(), integer()}, integer()) -> string().
xal_arity_error_text(Name, Rng, Argc) ->
    ("Arity mismatch: " ++ Name ++ " expects " ++ case (al_car(Rng) =:= al_cdr(Rng)) of
    true -> (al_str(al_car(Rng)) ++ case (al_car(Rng) =:= 1) of
    true -> " argument";
    false -> " arguments"
end);
    false -> case (al_cdr(Rng) < 0) of
        true -> ("at least " ++ al_str(al_car(Rng)) ++ case (al_car(Rng) =:= 1) of
    true -> " argument";
    false -> " arguments"
end);
        false -> (al_str(al_car(Rng)) ++ " to " ++ al_str(al_cdr(Rng)) ++ " arguments")
    end
end ++ ", got " ++ al_str(Argc)).

%% nil when the call is fine (or not a checked builtin), else the compiler's error text
xal_builtin_arity_problem(Hd, Args) ->
    Rng = xal_builtin_arity_range(Hd),
    case (Rng =:= nil orelse Rng =:= []) of
        true -> nil;
        false ->
            N = xal_proper_list_len(Args),
            case ((N >= al_car(Rng)) andalso ((al_cdr(Rng) < 0) orelse (N =< al_cdr(Rng)))) of
                true -> nil;
                false -> xal_arity_error_text(al_str(Hd), Rng, N)
            end
    end.

%% Reserve native byte and word primitives without admitting them to the Lean model: the float loads and appends,
%% ASCII case maps, range hashes, back-references, the boxed vec-make fill and the IEEE-754 bit casts have no AVal
%% definition yet (the integer word loads and appends are modelled byte-exactly in xa_lean_prelude_bytes.aln).
% local
% -spec xal_unmodeled_bytes_p(atom()) -> boolean().
xal_unmodeled_bytes_p(Op) ->
    case (Op =:= 'bytes-find-non-ascii') of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= 'u8-vec-copy-str') of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= 'strbuf-push-backref!') of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case Op of
                                AlCase_1 when AlCase_1 =:= 'u8-vec-copy-str-2d'; AlCase_1 =:= 'u8-vec-blit-2d'; AlCase_1 =:= 'bytes-find-html-special'; AlCase_1 =:= 'bytes-f64-at'; AlCase_1 =:= 'bytes-f32-at'; AlCase_1 =:= 'bytes-f64be-at'; AlCase_1 =:= 'bytes-ascii-upcase'; AlCase_1 =:= 'bytes-ascii-downcase'; AlCase_1 =:= 'bytes-xxh32'; AlCase_1 =:= 'bytes-xxh64'; AlCase_1 =:= 'bytes-xxh64-low'; AlCase_1 =:= 'strbuf-push-f64!'; AlCase_1 =:= 'strbuf-push-f32!'; AlCase_1 =:= 'vec-make'; AlCase_1 =:= 'f64->bits'; AlCase_1 =:= 'bits->f64'; AlCase_1 =:= 'f64-fma'; AlCase_1 =:= 'f32-fma'; AlCase_1 =:= 'f64-floor'; AlCase_1 =:= 'f64-ceil'; AlCase_1 =:= 'f64-trunc'; AlCase_1 =:= 'f16-bits->f32'; AlCase_1 =:= 'f32->f16-bits'; AlCase_1 =:= 'i64-popcnt'; AlCase_1 =:= 'i64-ctz'; AlCase_1 =:= 'i64-clz' -> true;
                                _ -> nil
                            end
                    end
            end
    end.

%% Whitelists every pure Alien builtin that has a faithful definition in the Lean AVal prelude.
xal_pure_builtin_p(Op) ->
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
        fxmulhi -> true;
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
        'list-head-or' -> true;
        null -> true;
        'not' -> true;
        pairp -> true;
        numberp -> true;
        fixnump -> true;
        symbolp -> true;
        stringp -> true;
        vecp -> true;
        mapp -> true;
        pidp -> true;
        'i64-vecp' -> true;
        'f64-vecp' -> true;
        'f32-vecp' -> true;
        'i32-vecp' -> true;
        'u8-vecp' -> true;
        vec -> true;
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
        len -> true;
        at -> true;
        _ -> xal_bytes_builtin_p(Op)
    end.

%% Recognizes the variadic `&rest` parameter delimiter symbol (case-insensitively).
xal_rest_sym_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (not (X =:= true)) andalso
        (string:lowercase(al_str(X)) =:= "&rest")).

%% Parses a let/bind/lambda target into `(vec sym has-ty ty)` (or nil on nil/t/&rest rebinding or bad shape).
xal_let_lhs_parts(Lhs) ->
    case (is_atom(Lhs) andalso
        (not (Lhs =:= nil orelse Lhs =:= [])) andalso
        (not (Lhs =:= true)) andalso
        (not al_truthy(xal_rest_sym_p(Lhs)))) of
        true -> al_vec([Lhs, nil, nil]);
        false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
            (xal_proper_list_len(Lhs) =:= 2) andalso
            is_atom(al_car(Lhs)) andalso
            (not al_null(al_car(Lhs))) andalso
            (not al_truthy(xaln_tag_p(Lhs, true))) andalso
            (not al_truthy(xal_rest_sym_p(al_car(Lhs))))) of
            true -> al_vec([al_car(Lhs), true, al_car(al_cdr(Lhs))]);
            false -> nil
        end
    end.

%% Extracts the bound variable symbol from a possibly type-annotated let binding target.
xal_let_lhs_sym(Lhs) ->
    Lp = xal_let_lhs_parts(Lhs),
    case (Lp =:= nil orelse Lp =:= []) of
        true -> nil;
        false -> al_at(Lp, 0)
    end.

%% Rejects duplicate binding names (case-insensitively) within parallel let/par-let headers.
xal_let_binds_no_dup_p(Binds, Seen) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> true;
        false ->
            B = al_car(Binds),
            Vs = case ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2)) of
                true -> xal_let_lhs_sym(al_car(B));
                false -> nil
            end,
            case (Vs =:= nil orelse Vs =:= []) of
                true -> nil;
                false ->
                    Key = string:lowercase(al_str(Vs)),
                    case maps:is_key(Key, Seen) of
                        true -> nil;
                        false -> xal_let_binds_no_dup_p(al_cdr(Binds), al_put(Seen, Key, true))
                    end
            end
    end.

%% Checks whether an Alien type expression has a faithful `AVal` runtime type guard (failing closed on unmodeled types).
xal_aval_guard_supported_p(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> true;
        false -> case is_atom(Ty) of
            true -> S = xal_unbang_type_str(Ty),
            (not ((S =:= "fn") orelse (S =:= "function") orelse (S =:= "slice") orelse (S =:= "future")));
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xal_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty))) of
                true -> S_1 = xal_unbang_type_str(al_car(Ty)),
                Args = al_cdr(Ty),
                case ((S_1 =:= "fn") orelse (S_1 =:= "function") orelse (S_1 =:= "values") orelse (S_1 =:= "future")) of
                    true -> nil;
                    false -> case (S_1 =:= "?") of
                        true -> case (is_list(Args) andalso Args =/= []) of
                            true ->
                                xal_aval_guard_supported_p(al_car(Args));
                            false -> nil
                        end;
                        false -> case (S_1 =:= "pid") of
                            true -> case (is_list(Args) andalso Args =/= []) of
                                true ->
                                    case al_null(al_cdr(Args)) of true -> xal_aval_guard_supported_p(al_car(Args)); false -> nil end;
                                false -> nil
                            end;
                            false -> case (S_1 =:= "or") of
                                true -> case (xal_proper_list_len(Args) >= 2) of
                                    true ->
                                        xal_opt_types_aval_guard_supported_p(Args);
                                    false -> nil
                                end;
                                false -> case (S_1 =:= "tuple") of
                                    true -> true;
                                    false -> case (S_1 =:= "struct") of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                xal_aval_guard_supported_p(al_car(Args));
                                            false -> nil
                                        end;
                                        false -> true
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Checks `AVal` runtime type-guard coverage across a list of optional type expressions.
xal_opt_types_aval_guard_supported_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (al_null(al_car(Tys)) orelse al_truthy(xal_aval_guard_supported_p(al_car(Tys)))) of
            true -> xal_opt_types_aval_guard_supported_p(al_cdr(Tys));
            false -> nil
        end
    end.

%% Validates the shape, type annotations (including effect vars), and purity of all bindings in a let/let*/par-let form.
xal_valid_let_binds_eff_p(Binds, Tmap, Epset) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> true;
        false -> case (not (is_list(Binds) andalso Binds =/= [])) of
            true -> nil;
            false -> B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2)) of
                true ->
                    Lp = xal_let_lhs_parts(al_car(B)),
                    case ((not (Lp =:= nil orelse Lp =:= [])) andalso
                        (al_null(al_at(Lp, 1)) orelse
                            (al_truthy(xal_type_expr_p_with_eff(al_at(Lp, 2), Tmap, Epset, true, true)) andalso
                                al_truthy(xal_type_pure_ok_p(al_at(Lp, 2))) andalso
                                (not al_truthy(xal_t21c_type_has_lin_p(al_at(Lp, 2))))))) of
                        true -> xal_valid_let_binds_eff_p(al_cdr(Binds), Tmap, Epset);
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Validates the shape and optional type annotations of all bindings in a let/let*/par-let form.
xal_valid_let_binds_p(Binds, Tmap) ->
    xal_valid_let_binds_eff_p(Binds, Tmap, nil).

%% Extracts bound variable symbols in order from a bind/mv-let binder list supporting bare sym and typed (sym T).
xal_mv_binder_syms(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vs = xal_let_lhs_sym(al_car(Bnds)),
            xal_mv_binder_syms(
                al_cdr(Bnds),
                case (Vs =:= nil orelse Vs =:= []) of
                    true -> Acc;
                    false -> al_cons(Vs, Acc)
                end
            )
    end.

%% Validates every binder in a bind/mv-let header, rejecting duplicates, `!` unique types, and invalid/nil annotations.
xal_valid_mv_binders_p(Bnds, Tmap, Epset, Seen) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case (not (is_list(Bnds) andalso Bnds =/= [])) of
            true -> nil;
            false -> Lp = xal_let_lhs_parts(al_car(Bnds)),
            case (Lp =:= nil orelse Lp =:= []) of
                true -> nil;
                false ->
                    Key = string:lowercase(al_str(al_at(Lp, 0))),
                    case ((not maps:is_key(Key, Seen)) andalso
                        (al_null(al_at(Lp, 1)) orelse
                            (al_truthy(xal_type_expr_p_with_eff(al_at(Lp, 2), Tmap, Epset, nil, true)) andalso
                                al_truthy(xal_type_pure_ok_p(al_at(Lp, 2))) andalso
                                (not al_truthy(xal_t21c_type_has_lin_p(al_at(Lp, 2))))))) of
                        true -> xal_valid_mv_binders_p(al_cdr(Bnds), Tmap, Epset, al_put(Seen, Key, true));
                        false -> nil
                    end
            end
        end
    end.

%% Parses a lambda parameter list of bare or typed (sym T) binders plus optional trailing `&rest` param, rejecting duplicates and invalid types.
xal_parse_lambda_params_loop(Ps, Seen, Names, Types) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Names), lists:reverse(Types), nil, nil, nil]));
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> [nil];
            false -> case al_truthy(xal_rest_sym_p(al_car(Ps))) of
                true -> case (al_pairp(al_cdr(Ps)) andalso al_null(al_cdr(al_cdr(Ps)))) of
                    true ->
                        Lp = xal_let_lhs_parts(al_car(al_cdr(Ps))),
                        case ((Lp =:= nil orelse Lp =:= []) orelse
                            (al_truthy(al_at(Lp, 1)) andalso
                                (al_null(al_at(Lp, 2)) orelse (al_at(Lp, 2) =:= true) orelse (al_at(Lp, 2) =:= '_')))) of
                            true -> [nil];
                            false ->
                                Key = string:lowercase(al_str(al_at(Lp, 0))),
                                case maps:is_key(Key, Seen) of
                                    true -> [nil];
                                    false ->
                                        al_cons(true, al_vec([
    lists:reverse(Names),
    lists:reverse(Types),
    true,
    al_at(Lp, 0),
    case al_truthy(al_at(Lp, 1)) of
        true -> al_at(Lp, 2);
        false -> nil
    end
]))
                                end
                        end;
                    false -> [nil]
                end;
                false -> Lp_1 = xal_let_lhs_parts(al_car(Ps)),
                case ((Lp_1 =:= nil orelse Lp_1 =:= []) orelse
                    (al_truthy(al_at(Lp_1, 1)) andalso
                        (al_null(al_at(Lp_1, 2)) orelse (al_at(Lp_1, 2) =:= true) orelse (al_at(Lp_1, 2) =:= '_')))) of
                    true -> [nil];
                    false ->
                        Key_1 = string:lowercase(al_str(al_at(Lp_1, 0))),
                        case maps:is_key(Key_1, Seen) of
                            true -> [nil];
                            false ->
                                xal_parse_lambda_params_loop(
                                    al_cdr(Ps),
                                    al_put(Seen, Key_1, true),
                                    al_cons(al_at(Lp_1, 0), Names),
                                    al_cons(case al_truthy(al_at(Lp_1, 1)) of
                                        true -> al_at(Lp_1, 2);
                                        false -> nil
                                    end, Types)
                                )
                        end
                end
            end
        end
    end.

%% Parses `(lambda ((x T1) y [&rest (xs (list T))]) [-> RetType] body...)` into an 8-slot vector or nil on bad syntax.
xal_parse_lambda_form(Expr) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        al_truthy(xal_proper_list_p(Expr)) andalso
        (al_car(Expr) =:= lambda) andalso
        (xal_proper_list_len(Expr) >= 3) andalso
        al_truthy(xal_proper_list_p(al_car(al_cdr(Expr))))) of
        true ->
            Pr = xal_parse_lambda_params_loop(al_car(al_cdr(Expr)), #{}, nil, nil),
            case al_null(al_car(Pr)) of
                true -> nil;
                false ->
                    Pi = al_cdr(Pr),
                    Params = al_at(Pi, 0),
                    Ptypes = al_at(Pi, 1),
                    HasRest = al_at(Pi, 2),
                    Rname = al_at(Pi, 3),
                    Rty = al_at(Pi, 4),
                    Rest = al_cdr(al_cdr(Expr)),
                    case ((is_list(Rest) andalso Rest =/= []) andalso al_truthy(xal_arrow_sym_p(al_car(Rest)))) of
                        true -> case (al_pairp(al_cdr(Rest)) andalso al_pairp(al_cdr(al_cdr(Rest)))) of
                            true -> al_vec([Params, Ptypes, true, al_car(al_cdr(Rest)), al_cdr(al_cdr(Rest)), HasRest, Rname, Rty]);
                            false -> nil
                        end;
                        false -> case (is_list(Rest) andalso Rest =/= []) of
                            true -> al_vec([Params, Ptypes, nil, nil, Rest, HasRest, Rname, Rty]);
                            false -> nil
                        end
                    end
            end;
        false -> nil
    end.

%% Ensures every clause in a cond form is a non-empty proper list.
xal_valid_clauses_p(Clauses) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl))) of
                true -> xal_valid_clauses_p(al_cdr(Clauses));
                false -> nil
            end
        end
    end.

%% Records a bindable symbol in the lexical-scope map while ignoring nil and t constants.
% -spec xal_pure_add_sym(any(), xal_symset()) -> xal_symset().
xal_pure_add_sym(S, Bnd) ->
    case (is_atom(S) andalso (not (S =:= nil orelse S =:= [])) andalso (not (S =:= true))) of
        true -> al_put(Bnd, S, true);
        false -> Bnd
    end.

%% Inserts a list of parameter or binder symbols into the purity checker's lexical environment.
% -spec xal_pure_add_syms(list(any()), xal_symset()) -> xal_symset().
xal_pure_add_syms(Syms, Bnd) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Bnd;
        false -> xal_pure_add_syms(al_cdr(Syms), xal_pure_add_sym(al_car(Syms), Bnd))
    end.

%% Extends the lexical environment with pattern variables from a list of match sub-patterns.
xal_pure_add_pat_vars_list(Pats, Bnd, Vmap) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Bnd;
        false -> xal_pure_add_pat_vars_list(al_cdr(Pats), xal_pure_add_pat_vars(al_car(Pats), Bnd, Vmap), Vmap)
    end.

%% Adds variables bound by a match pattern (excluding wildcards, quotes, and nullary data ctors) to scope; patterns
%% are pre-normalized by `xal-mnorm-pat`, so any `else` left in a pattern is an ordinary binder.
xal_pure_add_pat_vars(Pat, Bnd, Vmap) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> Bnd;
        false -> case is_atom(Pat) of
            true -> case ((Pat =:= '_') orelse
                ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                    maps:is_key(Pat, Vmap) andalso
                    al_null(al_at(maps:get(Pat, Vmap, nil), 2)))) of
                true -> Bnd;
                false -> al_put(Bnd, Pat, true)
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> case (al_truthy(xaln_tag_p(Pat, quote)) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
                    true -> Bnd;
                    false -> xal_pure_add_pat_vars_list(al_cdr(Pat), Bnd, Vmap)
                end;
                false -> Bnd
            end
        end
    end.

%% Pushes a list of expressions paired with a shared lexical environment onto the purity worklist.
xal_pure_push(Exprs, Bnd, Stk) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Stk;
        false -> xal_pure_push(al_cdr(Exprs), Bnd, al_cons(al_cons(al_car(Exprs), Bnd), Stk))
    end.

%% The native comparator first checks object identity and raises on deep trees.
%% A bounded query with only exact scalar leaves is independent of either case.
%% Store a size bound in lexical bindings. Ordinary bindings carry the symbol t.
%% Sums bounded structural sizes across compound key constructor arguments, aborting if budget runs out.
xal_key_parts_size(Args, Bnd, Budget) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> 0;
        false -> case ((Budget =< 0) orelse (not (is_list(Args) andalso Args =/= []))) of
            true -> nil;
            false -> N = xal_key_size(al_car(Args), Bnd, Budget),
            case (N =:= nil orelse N =:= []) of
                true -> nil;
                false ->
                    Rest = xal_key_parts_size(al_cdr(Args), Bnd, al_wrap((Budget - N))),
                    case (Rest =:= nil orelse Rest =:= []) of
                        true -> nil;
                        false -> al_wrap((N + Rest))
                    end
            end
        end
    end.

%% Bounds the structural size of a map/member/assoc key expression to guarantee identity-independent equality.
xal_key_size(Expr, Bnd, Budget) ->
    case (Budget =< 0) of
        true -> nil;
        false -> case ((Expr =:= nil orelse Expr =:= []) orelse (Expr =:= true) orelse is_list(Expr)) of
            true -> 1;
            false -> case is_number(Expr) of
                true -> case al_truthy(xal_is_int_str(al_str(Expr))) of
                    true -> 1;
                    false -> nil
                end;
                false -> case is_atom(Expr) of
                    true -> N = maps:get(Expr, Bnd, nil),
                    case (is_number(N) andalso (N =< Budget)) of
                        true -> N;
                        false -> nil
                    end;
                    false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                        true -> nil;
                        false -> case (al_truthy(xaln_tag_p(Expr, quote)) andalso
                            (xal_proper_list_len(Expr) =:= 2) andalso
                            (is_atom(al_car(al_cdr(Expr))) orelse
                                is_list(al_car(al_cdr(Expr))) orelse
                                al_null(al_car(al_cdr(Expr))))) of
                            true -> 1;
                            false -> case ((not maps:is_key(al_car(Expr), Bnd)) andalso
                                al_truthy(member(al_car(Expr), [map, vec, list, cons]))) of
                                true -> N_1 = xal_key_parts_size(al_cdr(Expr), Bnd, al_wrap((Budget - 1))),
                                case (N_1 =:= nil orelse N_1 =:= []) of
                                    true -> nil;
                                    false -> al_wrap((N_1 + 1))
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Verifies that every key position in a (map k v ...) literal satisfies the bounded scalar-leaf key check.
xal_map_literal_keys_ok(Args, Bnd) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_pairp(al_cdr(Args)) of
                        true ->
                            case al_truthy(xal_key_size(al_car(Args), Bnd, 64)) of
                                true ->
                                    xal_map_literal_keys_ok(al_cdr(al_cdr(Args)), Bnd);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Enforces bounded, identity-independent keys on map, member, and assoc calls so Lean and runtime agree.
xal_verified_keys_p(Expr, Bnd) ->
    Hd = al_car(Expr),
    case (Hd =:= map) of
        true -> xal_map_literal_keys_ok(al_cdr(Expr), Bnd);
        false -> case al_truthy(member(Hd, [get, 'map-get', 'get-or', 'map-get-or', put, 'map-put', has, 'map-has', del, 'map-del'])) of
            true -> case al_pairp(al_cdr(al_cdr(Expr))) of
                true ->
                    xal_key_size(al_nth(2, Expr), Bnd, 64);
                false -> nil
            end;
            false -> case al_truthy(member(Hd, [member, assoc])) of
                true -> case al_pairp(al_cdr(Expr)) of
                    true ->
                        xal_key_size(al_car(al_cdr(Expr)), Bnd, 64);
                    false -> nil
                end;
                false -> true
            end
        end
    end.

%% Refines a lexical variable's key size to 1 in the then-branch of (symbolp x) or (stringp x) guards.
xal_key_refine_then(Test, Bnd) ->
    case ((is_list(Test) andalso Test =/= []) andalso
        (xal_proper_list_len(Test) =:= 2) andalso
        al_truthy(member(al_car(Test), [symbolp, stringp])) andalso
        (not maps:is_key(al_car(Test), Bnd)) andalso
        is_atom(al_car(al_cdr(Test))) andalso
        maps:is_key(al_car(al_cdr(Test)), Bnd)) of
        true -> al_put(Bnd, al_car(al_cdr(Test)), 1);
        false -> Bnd
    end.

%% Queues let/let* initializer expressions and propagates bounded key sizes into the body scope.
xal_pure_push_let_loop(Binds, EvalBnd, BodyBnd, SeqP, Rvals) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> al_cons(Rvals, BodyBnd);
        false ->
            B = al_car(Binds),
            Vsym = xal_let_lhs_sym(al_car(B)),
            Rvals1 = al_cons(al_cons(al_car(al_cdr(B)), EvalBnd), Rvals),
            Size = xal_key_size(al_car(al_cdr(B)), EvalBnd, 64),
            BodyBnd1 = case (is_atom(Vsym) andalso (not (Vsym =:= nil orelse Vsym =:= [])) andalso (not (Vsym =:= true))) of
                true -> al_put(BodyBnd, Vsym, case Size of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> true end);
                false -> BodyBnd
            end,
            xal_pure_push_let_loop(
                al_cdr(Binds),
                case al_truthy(SeqP) of
                    true -> BodyBnd1;
                    false -> EvalBnd
                end,
                BodyBnd1,
                SeqP,
                Rvals1
            )
    end.

%% Schedules let/let*/par-let initializers and body forms in evaluation order for the purity verifier.
xal_pure_push_let(Binds, Body, Bnd, SeqP, Rem) ->
    Lr = xal_pure_push_let_loop(Binds, Bnd, Bnd, SeqP, nil),
    Rvals = al_car(Lr),
    BodyBnd = al_cdr(Lr),
    Stk1 = xal_pure_push(lists:reverse(Body), BodyBnd, Rem),
    xal_rev_append(Rvals, Stk1).

%% Pushes reversed cond clauses onto the purity stack so clauses are checked left-to-right.
xal_pure_push_cond_clauses_rev(Rclauses, Bnd, Stk) ->
    case (Rclauses =:= nil orelse Rclauses =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Rclauses),
            xal_pure_push_cond_clauses_rev(
                al_cdr(Rclauses),
                Bnd,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xal_pure_push(lists:reverse(Cl), Bnd, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes reversed case clause bodies onto the purity stack without treating key datums as expressions.
xal_pure_push_case_clauses_rev(Rclauses, Bnd, Stk) ->
    case (Rclauses =:= nil orelse Rclauses =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Rclauses),
            xal_pure_push_case_clauses_rev(
                al_cdr(Rclauses),
                Bnd,
                case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                    true -> xal_pure_push(lists:reverse(al_cdr(Cl)), Bnd, Stk);
                    false -> Stk
                end
            )
    end.

%% Validates reversed match arms and queues each arm's :when guard and body under its pattern bindings.
xal_pure_push_match_clauses_rev(Rclauses, Bnd, Vmap, Stk) ->
    case (Rclauses =:= nil orelse Rclauses =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Sr = xal_split_match_clause(al_car(Rclauses)),
            case al_null(al_at(Sr, 0)) of
                true -> [nil];
                false ->
                    ArmBnd = xal_pure_add_pat_vars(al_at(Sr, 1), Bnd, Vmap),
                    Stk1 = xal_pure_push(lists:reverse(al_at(Sr, 4)), ArmBnd, Stk),
                    Stk2 = case al_truthy(al_at(Sr, 2)) of
                        true -> al_cons(al_cons(al_at(Sr, 3), ArmBnd), Stk1);
                        false -> Stk1
                    end,
                    xal_pure_push_match_clauses_rev(al_cdr(Rclauses), Bnd, Vmap, Stk2)
            end
    end.

%% Check lambda applications and special call heads before inspecting the argument worklist.
% local
xal_check_pure_call_head(Hd, Expr, Bnd, Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset) ->
    case ((is_list(Hd) andalso Hd =/= []) andalso (al_car(Hd) =:= lambda)) of
        true -> Li = xal_parse_lambda_form(Hd),
        case (Li =:= nil orelse Li =:= []) of
            true -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed or invalid lambda application"));
            false -> case al_truthy(al_at(Li, 5)) of
                true -> case ((not al_null(al_at(Li, 7))) andalso
                    (not al_truthy(xal_rest_list_type_p(al_at(Li, 7), Tmap, Epset)))) of
                    true -> al_cons(nil, ("Type error: invalid &rest parameter type in lambda in " ++ Ctx));
                    false -> al_cons(nil, ("Lean verify error: variadic &rest parameter in lambda in " ++ Ctx ++ " is unsupported in pure Lean extraction"))
                end;
                false -> case (al_truthy(xal_proper_list_p(al_cdr(Expr))) andalso
                    (xal_proper_list_len(al_cdr(Expr)) =:= xal_proper_list_len(al_at(Li, 0))) andalso
                    al_truthy(xal_check_opt_types_valid_eff_p(al_at(Li, 1), Tmap, Epset, nil, true)) andalso
                    al_truthy(xal_opt_types_pure_ok_p(al_at(Li, 1))) andalso
                    al_truthy(xal_opt_types_aval_guard_supported_p(al_at(Li, 1))) andalso
                    (al_null(al_at(Li, 2)) orelse
                        (al_truthy(xal_type_expr_p_with_eff(al_at(Li, 3), Tmap, Epset, nil, true)) andalso
                            al_truthy(xal_type_pure_ok_p(al_at(Li, 3))) andalso
                            al_truthy(xal_aval_guard_supported_p(al_at(Li, 3)))))) of
                    true -> BodyBnd = xal_pure_add_syms(al_at(Li, 0), Bnd),
                    Stk1 = xal_pure_push(lists:reverse(al_at(Li, 4)), BodyBnd, Rem),
                    Stk2 = xal_pure_push(lists:reverse(al_cdr(Expr)), Bnd, Stk1),
                    xal_check_expr_pure_loop(Stk2, Ctx, Allowed, Effects, Vmap, Tmap, Epset);
                    false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed or invalid lambda application"))
                end
            end
        end;
        false -> case (not is_atom(Hd)) of
            true -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": non-symbol call head"));
            false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                true -> xal_check_expr_pure_loop(Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset);
                false -> case al_truthy(xal_impure_op_p(Hd)) of
                    true -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": forbidden impure form (" ++ al_str(Hd) ++ " ...)"));
                    false -> case (Hd =:= lambda) of
                        true -> Li_1 = xal_parse_lambda_form(Expr),
                        case (Li_1 =:= nil orelse Li_1 =:= []) of
                            true -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed or invalid lambda form"));
                            false -> case al_truthy(al_at(Li_1, 5)) of
                                true -> case ((not al_null(al_at(Li_1, 7))) andalso
                                    (not al_truthy(xal_rest_list_type_p(al_at(Li_1, 7), Tmap, Epset)))) of
                                    true -> al_cons(nil, ("Type error: invalid &rest parameter type in lambda in " ++ Ctx));
                                    false -> al_cons(nil, ("Lean verify error: variadic &rest parameter in lambda in " ++ Ctx ++ " is unsupported in pure Lean extraction"))
                                end;
                                false -> case (al_truthy(xal_check_opt_types_valid_eff_p(al_at(Li_1, 1), Tmap, Epset, nil, true)) andalso
                                    al_truthy(xal_opt_types_pure_ok_p(al_at(Li_1, 1))) andalso
                                    al_truthy(xal_opt_types_aval_guard_supported_p(al_at(Li_1, 1))) andalso
                                    (al_null(al_at(Li_1, 2)) orelse
                                        (al_truthy(xal_type_expr_p_with_eff(al_at(Li_1, 3), Tmap, Epset, nil, true)) andalso
                                            al_truthy(xal_type_pure_ok_p(al_at(Li_1, 3))) andalso
                                            al_truthy(xal_aval_guard_supported_p(al_at(Li_1, 3)))))) of
                                    true -> BodyBnd_1 = xal_pure_add_syms(al_at(Li_1, 0), Bnd),
                                    Stk1_1 = xal_pure_push(lists:reverse(al_at(Li_1, 4)), BodyBnd_1, Rem),
                                    xal_check_expr_pure_loop(Stk1_1, Ctx, Allowed, Effects, Vmap, Tmap, Epset);
                                    false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed or invalid lambda form"))
                                end
                            end
                        end;
                        false -> xal_check_pure_call_forms(Hd, Expr, Bnd, Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset)
                    end
                end
            end
        end
    end.

%% Validate structured forms and extend the worklist with their scoped subexpressions.
% local
xal_check_pure_call_forms(Hd, Expr, Bnd, Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset) ->
    case ((Hd =:= 'if') andalso (xal_proper_list_len(Expr) =:= 4)) of
        true -> Test = al_car(al_cdr(Expr)),
        xal_check_expr_pure_loop(
            [al_cons(Test, Bnd) | [al_cons(al_nth(2, Expr), xal_key_refine_then(Test, Bnd)) | al_cons(al_cons(al_nth(3, Expr), Bnd), Rem)]],
            Ctx,
            Allowed,
            Effects,
            Vmap,
            Tmap,
            Epset
        );
        false -> case ((Hd =:= map) andalso
            (maps:is_key('make-map', Bnd) orelse
                maps:is_key('map-put', Bnd) orelse
                ((not (Effects =:= nil orelse Effects =:= [])) andalso maps:is_key('make-map', Effects)) orelse
                ((not (Effects =:= nil orelse Effects =:= [])) andalso maps:is_key('map-put', Effects)))) of
            true -> al_cons(nil, ("Lean verify error: shadowed map constructor in " ++ Ctx));
            false -> case (not al_truthy(xal_verified_keys_p(Expr, Bnd))) of
                true -> al_cons(nil, ("Lean verify error: unbounded or identity-sensitive key in " ++ Ctx ++ " (" ++ al_str(Hd) ++ ")"));
                false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) of
                    true -> case (al_truthy(xal_proper_list_p(Expr)) andalso
                        (xal_proper_list_len(Expr) >= 3) andalso
                        al_truthy(xal_valid_let_binds_eff_p(al_car(al_cdr(Expr)), Tmap, Epset)) andalso
                        ((Hd =:= 'let*') orelse al_truthy(xal_let_binds_no_dup_p(al_car(al_cdr(Expr)), #{})))) of
                        true ->
                            xal_check_expr_pure_loop(
                                xal_pure_push_let(al_car(al_cdr(Expr)), al_cdr(al_cdr(Expr)), Bnd, (Hd =:= 'let*'), Rem),
                                Ctx,
                                Allowed,
                                Effects,
                                Vmap,
                                Tmap,
                                Epset
                            );
                        false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed or duplicate " ++ al_str(Hd) ++ " bindings"))
                    end;
                    false -> case ((Hd =:= 'mv-let') orelse (Hd =:= bind)) of
                        true -> case (al_truthy(xal_proper_list_p(Expr)) andalso
                            (xal_proper_list_len(Expr) >= 4) andalso
                            al_truthy(xal_proper_list_p(al_car(al_cdr(Expr)))) andalso
                            al_truthy(xal_valid_mv_binders_p(al_car(al_cdr(Expr)), Tmap, Epset, #{}))) of
                            true ->
                                Prod = al_nth(2, Expr),
                                BodyBnd = xal_pure_add_syms(xal_mv_binder_syms(al_car(al_cdr(Expr)), nil), Bnd),
                                Stk1 = xal_pure_push(lists:reverse(al_cdr(al_cdr(al_cdr(Expr)))), BodyBnd, Rem),
                                Stk2 = case ((is_list(Prod) andalso Prod =/= []) andalso
                                    al_truthy(xaln_tag_p(Prod, values)) andalso
                                    al_truthy(xal_proper_list_p(Prod))) of
                                    true -> xal_pure_push(lists:reverse(al_cdr(Prod)), Bnd, Stk1);
                                    false -> al_cons(al_cons(Prod, Bnd), Stk1)
                                end,
                                xal_check_expr_pure_loop(Stk2, Ctx, Allowed, Effects, Vmap, Tmap, Epset);
                            false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed " ++ al_str(Hd) ++ " form"))
                        end;
                        false -> case ((Hd =:= values) andalso (not (xal_proper_list_len(al_cdr(Expr)) =:= 1))) of
                            true -> al_cons(nil, ("unsupported in verified model in " ++ Ctx ++ ": (values ...) with " ++ al_str(xal_proper_list_len(al_cdr(Expr))) ++ " value(s) is only modelled as the direct producer of bind/mv-let (the runtime returns only the first value in every other context)"));
                            false -> case (Hd =:= 'cond') of
                                true -> case (al_truthy(xal_proper_list_p(Expr)) andalso al_truthy(xal_valid_clauses_p(al_cdr(Expr)))) of
                                    true ->
                                        xal_check_expr_pure_loop(
                                            xal_pure_push_cond_clauses_rev(lists:reverse(al_cdr(Expr)), Bnd, Rem),
                                            Ctx,
                                            Allowed,
                                            Effects,
                                            Vmap,
                                            Tmap,
                                            Epset
                                        );
                                    false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed cond clauses"))
                                end;
                                false -> case ((Hd =:= 'case') andalso
                                    al_truthy(xal_proper_list_p(Expr)) andalso
                                    al_truthy(xal_case_bare_vec_key_p(al_cdr(Expr)))) of
                                    true -> al_cons(nil, ("Lean verify error: bare vector case key in " ++ Ctx ++ " (the compiler reads #(a ...) as the key list (__xa_vec_lit a ...), so it matches each element" ++ " and the symbol __xa_vec_lit, never the vector; write ((#(a ...)) ...) to match the vector)"));
                                    false -> case (Hd =:= 'case') of
                                        true -> case (al_truthy(xal_proper_list_p(Expr)) andalso
                                            (xal_proper_list_len(Expr) >= 2) andalso
                                            al_truthy(xal_valid_case_clauses_p(al_cdr(al_cdr(Expr)), nil))) of
                                            true ->
                                                Scrut = al_car(al_cdr(Expr)),
                                                Stk1_1 = xal_pure_push_case_clauses_rev(lists:reverse(al_cdr(al_cdr(Expr))), Bnd, Rem),
                                                xal_check_expr_pure_loop(
                                                    al_cons(al_cons(Scrut, Bnd), Stk1_1),
                                                    Ctx,
                                                    Allowed,
                                                    Effects,
                                                    Vmap,
                                                    Tmap,
                                                    Epset
                                                );
                                            false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed case form"))
                                        end;
                                        false -> case (Hd =:= match) of
                                            true -> case (al_truthy(xal_proper_list_p(Expr)) andalso
                                                (xal_proper_list_len(Expr) >= 2) andalso
                                                al_truthy(xal_proper_list_p(al_cdr(al_cdr(Expr))))) of
                                                true ->
                                                    Scrut_1 = al_car(al_cdr(Expr)),
                                                    Mr = xal_pure_push_match_clauses_rev(lists:reverse(al_cdr(al_cdr(Expr))), Bnd, Vmap, Rem),
                                                    case al_null(al_car(Mr)) of
                                                        true -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed match clause (check :when guard and body)"));
                                                        false ->
                                                            xal_check_expr_pure_loop(
                                                                al_cons(al_cons(Scrut_1, Bnd), al_cdr(Mr)),
                                                                Ctx,
                                                                Allowed,
                                                                Effects,
                                                                Vmap,
                                                                Tmap,
                                                                Epset
                                                            )
                                                    end;
                                                false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": malformed match form"))
                                            end;
                                            false -> xal_check_pure_regular_call(Hd, Expr, Bnd, Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset)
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

%% Reject unmodelled or effectful calls and enqueue arguments of recognized calls.
% local
xal_check_pure_regular_call(Hd, Expr, Bnd, Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset) ->
    case ((not (Effects =:= nil orelse Effects =:= [])) andalso maps:is_key(Hd, Effects)) of
        true -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": pure code cannot call effectful function " ++ al_str(Hd) ++ " (" ++ maps:get(Hd, Effects, nil) ++ ")"));
        false -> case (al_truthy(xal_unmodeled_bytes_p(Hd)) andalso (not maps:is_key(Hd, Bnd))) of
            true -> al_cons(nil, ("No Lean model for native primitive " ++ al_str(Hd) ++ " in " ++ Ctx));
            false -> case ((Hd =:= 'ffi-callback') andalso (not maps:is_key(Hd, Bnd))) of
                true -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": ffi-callback is an opaque !ffi effect (static C callback address) with no Lean 4 model; annotate the function !ffi"));
                false -> case (al_truthy(xal_proper_list_p(al_cdr(Expr))) andalso
                    al_truthy(xal_pure_builtin_p(Hd)) andalso
                    (not maps:is_key(Hd, Bnd)) andalso
                    (not ((not (Allowed =:= nil orelse Allowed =:= [])) andalso maps:is_key(Hd, Allowed))) andalso
                    al_truthy(xal_builtin_arity_problem(Hd, al_cdr(Expr)))) of
                    true -> al_cons(nil, xal_builtin_arity_problem(Hd, al_cdr(Expr)));
                    false -> case (al_truthy(xal_pure_special_p(Hd)) orelse
                        al_truthy(xal_pure_builtin_p(Hd)) orelse
                        al_truthy(xal_t18_contract_head_p(Hd)) orelse
                        al_truthy(xal_t18a_expr_head_p(Hd)) orelse
                        ((not (Allowed =:= nil orelse Allowed =:= [])) andalso maps:is_key(Hd, Allowed))) of
                        true -> case al_truthy(xal_proper_list_p(al_cdr(Expr))) of
                            true ->
                                xal_check_expr_pure_loop(
                                    xal_pure_push(lists:reverse(al_cdr(Expr)), Bnd, Rem),
                                    Ctx,
                                    Allowed,
                                    Effects,
                                    Vmap,
                                    Tmap,
                                    Epset
                                );
                            false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": improper call form (" ++ al_str(Hd) ++ " ...)"))
                        end;
                        false -> al_cons(nil, ("purity violation in " ++ Ctx ++ ": disallowed or unmodeled op (" ++ al_str(Hd) ++ " ...)"))
                    end
                end
            end
        end
    end.

%% Tail-recursive static purity, arity, key-safety, and model-coverage verifier over an expression worklist.
xal_check_expr_pure_loop(Stk, Ctx, Allowed, Effects, Vmap, Tmap, Epset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [true];
        false ->
            Item = al_car(Stk),
            Expr = al_car(Item),
            Bnd = al_cdr(Item),
            Rem = al_cdr(Stk),
            case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                true -> xal_check_expr_pure_loop(Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset);
                false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                    true -> case ((not is_atom(Expr)) orelse
                        (Expr =:= nil orelse Expr =:= []) orelse
                        (Expr =:= true) orelse
                        maps:is_key(Expr, Bnd)) of
                        true -> xal_check_expr_pure_loop(Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset);
                        false -> case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                            maps:is_key(Expr, Vmap) andalso
                            al_null(al_at(maps:get(Expr, Vmap, nil), 2))) of
                            true -> al_cons(nil, ("Lean verify error: bare nullary constructor " ++ al_str(Expr) ++ " is a function value at runtime (write (" ++ al_str(Expr) ++ ") to construct it)"));
                            false -> case (al_truthy(xal_impure_op_p(Expr)) orelse
                                ((not (Effects =:= nil orelse Effects =:= [])) andalso maps:is_key(Expr, Effects))) of
                                true -> al_cons(nil, ("Lean verify error: effectful op/function cannot be used as value: " ++ al_str(Expr)));
                                false -> case al_truthy(xal_pure_special_p(Expr)) of
                                    true -> al_cons(nil, ("Lean verify error: special form cannot be used as value: " ++ al_str(Expr)));
                                    false -> case al_truthy(xal_unmodeled_bytes_p(Expr)) of
                                        true -> al_cons(nil, ("No Lean model for native primitive " ++ al_str(Expr) ++ " in " ++ Ctx));
                                        false -> case ((((not (Allowed =:= nil orelse Allowed =:= [])) andalso maps:is_key(Expr, Allowed)) orelse
                                                al_truthy(xal_pure_builtin_p(Expr))) andalso
                                            (not ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                                                maps:is_key(Expr, Vmap) andalso
                                                al_null(al_at(maps:get(Expr, Vmap, nil), 2))))) of
                                            true -> al_cons(nil, ("Lean verify error: first-class function value is unsupported: " ++ al_str(Expr)));
                                            false -> case al_truthy(xal_known_type_sym_p(Expr)) of
                                                true -> al_cons(nil, ("Lean verify error: unbound variable " ++ al_str(Expr) ++ " in " ++ Ctx ++ " (a type name used as a value, e.g. a return type written after the parameter list; the compiler rejects it with Unbound variable)"));
                                                false -> xal_check_expr_pure_loop(Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> Hd = al_car(Expr),
                    xal_check_pure_call_head(Hd, Expr, Bnd, Rem, Ctx, Allowed, Effects, Vmap, Tmap, Epset)
                end
            end
    end.

%% Lists collection type names that permit Alien's linear-ownership '!' prefix (e.g. !map, !vec).
xal_bang_base_p(S) ->
    ((S =:= "vec") orelse
        (S =:= "map") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec") orelse
        (S =:= "strbuf")).

%% Recognizes packed numeric vector base type names supporting length-indexed `(T N)` syntax.
% local
% -spec xal_packed_vec_base_p(string()) -> boolean().
xal_packed_vec_base_p(S) ->
    ((S =:= "i64-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec") orelse
        (S =:= "f64-vec") orelse
        (S =:= "f32-vec")).

%% Validates a length-indexed vector bound: exact non-negative integer literal <= 1048576.
% local
% -spec xal_vec_len_lit_p(any()) -> boolean().
xal_vec_len_lit_p(N) ->
    case is_number(N) of
        true ->
            case (not is_float(N)) of
                true ->
                    case al_truthy(xal_is_int_str(al_str(N))) of
                        true ->
                            ((N >= 0) andalso (N =< 1048576));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Returns the exact length literal of a length-indexed packed numeric vector type, or nil otherwise.
% local
xal_packed_vec_type_len(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xal_proper_list_p(Ty)) andalso
        (xal_proper_list_len(Ty) =:= 2) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))) andalso
        (not (al_car(Ty) =:= true)) andalso
        al_truthy(xal_packed_vec_base_p(xal_unbang_type_str(al_car(Ty)))) andalso
        al_truthy(xal_vec_len_lit_p(al_car(al_cdr(Ty))))) of
        true -> al_car(al_cdr(Ty));
        false -> nil
    end.

%% Returns the exact length literal of any length-indexed vector type (`(vec T N)` or packed), or nil otherwise.
% local
xal_vec_type_len(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xal_proper_list_p(Ty)) andalso
        (xal_proper_list_len(Ty) =:= 3) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))) andalso
        (not (al_car(Ty) =:= true)) andalso
        (xal_unbang_type_str(al_car(Ty)) =:= "vec") andalso
        al_truthy(xal_vec_len_lit_p(al_nth(2, Ty)))) of
        true -> al_nth(2, Ty);
        false -> xal_packed_vec_type_len(Ty)
    end.

%% Lowercases a type name and strips a valid leading linear-ownership '!' sigil.
xal_unbang_type_str(Sym) ->
    S = string:lowercase(case is_atom(Sym) of
    true -> al_str(Sym);
    false -> Sym
end),
    case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
        true ->
            Base = al_sub(S, 1, al_len(S)),
            case al_truthy(xal_bang_base_p(Base)) of
                true -> Base;
                false -> S
            end;
        false -> S
    end.

%% Recognizes built-in Alien type keywords (scalars, vectors, maps, lists, pairs, pids, futures).
xal_known_type_sym_p(Sym) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            S = xal_unbang_type_str(Sym),
            case (S =:= "i64") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (S =:= "int") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (S =:= "integer") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (S =:= "fixnum") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (S =:= "num") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (S =:= "number") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (S =:= "f64") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case (S =:= "float") of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case (S =:= "bool") of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    case (S =:= "boolean") of
                                                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                        _ ->
                                                                                            case (S =:= "str") of
                                                                                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                                _ ->
                                                                                                    case (S =:= "string") of
                                                                                                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                        _ ->
                                                                                                            case (S =:= "sym") of
                                                                                                                AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                                _ ->
                                                                                                                    case (S =:= "symbol") of
                                                                                                                        AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                        _ ->
                                                                                                                            case (S =:= "slice") of
                                                                                                                                AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                                _ ->
                                                                                                                                    case (S =:= "f64-vec") of
                                                                                                                                        AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                        _ ->
                                                                                                                                            case (S =:= "i64-vec") of
                                                                                                                                                AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                                _ ->
                                                                                                                                                    case (S =:= "f32-vec") of
                                                                                                                                                        AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                        _ ->
                                                                                                                                                            case (S =:= "i32-vec") of
                                                                                                                                                                AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (S =:= "u8-vec") of
                                                                                                                                                                        AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (S =:= "vec") of
                                                                                                                                                                                AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (S =:= "vector") of
                                                                                                                                                                                        AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (S =:= "pvec") of
                                                                                                                                                                                                AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (S =:= "map") of
                                                                                                                                                                                                        AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (S =:= "pid") of
                                                                                                                                                                                                                AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (S =:= "any") of
                                                                                                                                                                                                                        AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (S =:= "val") of
                                                                                                                                                                                                                                AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (S =:= "strbuf") of
                                                                                                                                                                                                                                        AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (S =:= "list") of
                                                                                                                                                                                                                                                AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (S =:= "pair") of
                                                                                                                                                                                                                                                        AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (S =:= "fn") of
                                                                                                                                                                                                                                                                AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case (S =:= "function") of
                                                                                                                                                                                                                                                                        AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case (S =:= "future") of
                                                                                                                                                                                                                                                                                AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    xal_t15_rec_sym_ok_p(S)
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

%% Typed runtime guards of the AVal model (see the SOUNDNESS POLICY): AOT enforces runtime parameter, return,
%% and struct/data constructor field guards across i64 (61-bit fixnum, 64-bit for raw all-i64 structs), nullable
%% `(? T)`, length-only `(tuple ...)`, `pvec`, primitives, structs, and ADTs.
%% Tests whether a type annotation denotes a 61-bit fixnum-checked integer (Wave-T11: `i64`/`fixnum` only, never
%% the exact arbitrary-precision `int`, which carries no fix61 range).
xal_i64_type_p(Ty) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (not is_atom(Ty))) of
        true -> nil;
        false ->
            S = xal_unbang_type_str(Ty),
            ((S =:= "i64") orelse (S =:= "fixnum"))
    end.

%% Tests whether a type annotation denotes the exact arbitrary-precision integer type `int` (alias `integer`).
xal_int_exact_type_p(Ty) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (not is_atom(Ty))) of
        true -> nil;
        false ->
            S = xal_unbang_type_str(Ty),
            ((S =:= "int") orelse (S =:= "integer"))
    end.

%% Tests whether a type annotation denotes the numeric union `num` (alias `number`), which widens i64, int and f64.
xal_num_type_p(Ty) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (not is_atom(Ty))) of
        true -> nil;
        false ->
            S = xal_unbang_type_str(Ty),
            ((S =:= "num") orelse (S =:= "number"))
    end.

%% Tests whether a type annotation denotes an IEEE-754 float (f64 or float).
xal_f64_type_p(Ty) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (not is_atom(Ty))) of
        true -> nil;
        false ->
            S = xal_unbang_type_str(Ty),
            ((S =:= "f64") orelse (S =:= "float"))
    end.

%% Detects all-i64 field type lists used for raw-i64 struct detection.
% -spec xal_all_i64_types_p(list(any())) -> boolean().
xal_all_i64_types_p(Ftypes) ->
    xal_list_all_p(fun(Ty) -> xal_i64_type_p(Ty) end, Ftypes).

%% Detects whether a struct declaration qualifies for AOT's unboxed raw-i64 layout (non-generic, 1..6 i64 fields).
xal_struct_raw_i64_p(Srec) ->
    Ftypes = al_at(Srec, 2),
    HasT = al_at(Srec, 3),
    Tparams = al_at(Srec, 4),
    Eparams = case (al_len(Srec) >= 6) of
        true -> al_at(Srec, 5);
        false -> nil
    end,
    case al_truthy(HasT) of
        true ->
            case (Tparams =:= nil orelse Tparams =:= []) of
                true ->
                    case (Eparams =:= nil orelse Eparams =:= []) of
                        true ->
                            case (is_list(Ftypes) andalso Ftypes =/= []) of
                                true ->
                                    case (xal_proper_list_len(Ftypes) =< 6) of true -> xal_all_i64_types_p(Ftypes); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Detects whether a struct declaration qualifies for AOT's unboxed raw-f64 layout (non-generic, 1..6 f64 fields).
xal_struct_raw_f64_p(Srec) ->
    Ftypes = al_at(Srec, 2),
    HasT = al_at(Srec, 3),
    Tparams = al_at(Srec, 4),
    Eparams = case (al_len(Srec) >= 6) of
        true -> al_at(Srec, 5);
        false -> nil
    end,
    case al_truthy(HasT) of
        true ->
            case (Tparams =:= nil orelse Tparams =:= []) of
                true ->
                    case (Eparams =:= nil orelse Eparams =:= []) of
                        true ->
                            case (is_list(Ftypes) andalso Ftypes =/= []) of
                                true ->
                                    case (xal_proper_list_len(Ftypes) =< 6) of
                                        true ->
                                            xal_list_all_p(fun(Ty) -> xal_f64_type_p(Ty) end, Ftypes);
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

%% Emits the Lean `AVal -> Bool` runtime type-guard predicate matching AOT's subtag check for struct `sn` (152/120/104).
xal_struct_guard_pred(Sn, Srec) ->
    case al_truthy(xal_t21a_nt_srec_p(Srec)) of
        true -> xal_t21a_nt_guard_pred(Srec);
        false ->
            Tag = xal_lean_str(("__struct_" ++ al_str(Sn))),
            Nf = al_str(xal_proper_list_len(al_at(Srec, 1))),
            case al_truthy(xal_struct_raw_i64_p(Srec)) of
                true -> ("(aIsRawStruct 0 " ++ Tag ++ " " ++ Nf ++ ")");
                false -> case al_truthy(xal_struct_raw_f64_p(Srec)) of
                    true -> ("(aIsRawStruct 1 " ++ Tag ++ " " ++ Nf ++ ")");
                    false -> ("(aIsBoxedStruct " ++ Tag ++ " " ++ Nf ++ ")")
                end
            end
    end.

%% Strips one or more leading `(? ...)` nullable wrappers, returning `(cons is-opt inner-type)`.
xal_unwrap_opt_type(Ty, IsOpt) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xal_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (xal_unbang_type_str(al_car(Ty)) =:= "?") andalso
        al_pairp(al_cdr(Ty)) andalso
        al_null(al_cdr(al_cdr(Ty)))) of
        true -> xal_unwrap_opt_type(al_car(al_cdr(Ty)), true);
        false -> al_cons(IsOpt, Ty)
    end.

%% Unwraps `(struct Name)` to `Name` only when `Name` is a declared struct or ADT in `tenv`.
xal_unwrap_struct_type(Ty, Tenv) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xal_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (xal_unbang_type_str(al_car(Ty)) =:= "struct") andalso
        al_pairp(al_cdr(Ty)) andalso
        al_null(al_cdr(al_cdr(Ty))) andalso
        is_atom(al_car(al_cdr(Ty))) andalso
        al_truthy(begin
            Nm = al_car(al_cdr(Ty)),
            Smap = xal_tenv_smap(Tenv),
            Dmap = xal_tenv_dmap(Tenv),
            (((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Nm, Smap)) orelse
                ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Nm, Dmap)))
        end)) of
        true -> al_car(al_cdr(Ty));
        false -> Ty
    end.

%% Wraps an emitted AVal function body with AOT-faithful parameter and return runtime type guards.
xal_fn_i64_guard(D, Bstr, Tenv) ->
    Pnames = xal_list_map(fun(P) -> xal_lean_var(P) end, al_at(D, 1)),
    Rbody = xal_aval_wrap_ret_guard_def(al_at(D, 4), Bstr, Tenv),
    xal_aval_wrap_params_guards(Pnames, al_at(D, 3), Rbody, Tenv, nil).

%% Wraps a constructor or struct body expression with AOT-faithful runtime field type guards.
xal_field_conds(Ftypes, Names, Body, Tenv, AllowBig) ->
    xal_aval_wrap_params_guards(Names, Ftypes, Body, Tenv, AllowBig).

%% data-constructor application: bind the already-emitted arguments so the guard and the value share one evaluation.
% -spec xal_data_ctor_wrap(string(), list(any()), xal_strlist(), any()) -> string().
xal_data_ctor_wrap(Tag, Ftypes, Es, Tenv) ->
    Names = xal_data_ctor_names(xal_proper_list_len(Es), 1, nil),
    Elems = al_cons(("AVal.err " ++ xal_lean_str(Tag)), Names),
    Vecs = ("(AVal.vec [" ++ xal_join(Elems, ", ") ++ "])"),
    Inner = xal_field_conds(Ftypes, Names, Vecs, Tenv, nil),
    ("(" ++ xal_data_ctor_lets(Names, Es) ++ Inner ++ ")").

%% Generates temporary Lean let-binder names (__xg1, __xg2, ...) to evaluate constructor args once.
% -spec xal_data_ctor_names(integer(), integer(), xal_strlist()) -> xal_strlist().
xal_data_ctor_names(N, I, Acc) ->
    case (I > N) of
        true -> lists:reverse(Acc);
        false -> xal_data_ctor_names(N, al_wrap((I + 1)), al_cons(("__xg" ++ al_str(I)), Acc))
    end.

%% Formats chained Lean `let __xgN := expr;` bindings preceding a guarded data constructor vector.
% -spec xal_data_ctor_lets(xal_strlist(), xal_strlist()) -> string().
xal_data_ctor_lets(Names, Es) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> "";
        false -> ("let " ++ al_car(Names) ++ " := " ++ al_car(Es) ++ "; " ++ xal_data_ctor_lets(al_cdr(Names), al_cdr(Es)))
    end.

%% Tail-recursively parses bare, typed (x ty), refined (x ty pred), and optional trailing `&rest` parameter declarations.
xal_parse_param_list_loop(Ps, AllowRest, Names, Types, HasT, Preqs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Names), lists:reverse(Types), HasT, lists:reverse(Preqs), nil, nil, nil]));
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> [nil];
            false -> P = al_car(Ps),
            case al_truthy(xal_rest_sym_p(P)) of
                true -> case (al_truthy(AllowRest) andalso al_pairp(al_cdr(Ps)) andalso al_null(al_cdr(al_cdr(Ps)))) of
                    true ->
                        Rp = al_car(al_cdr(Ps)),
                        case (is_atom(Rp) andalso
                            (not (Rp =:= nil orelse Rp =:= [])) andalso
                            (not (Rp =:= true)) andalso
                            (not al_truthy(xal_rest_sym_p(Rp)))) of
                            true -> al_cons(true, al_vec([lists:reverse(Names), lists:reverse(Types), HasT, lists:reverse(Preqs), true, Rp, nil]));
                            false -> case ((is_list(Rp) andalso Rp =/= []) andalso
                                al_truthy(xal_proper_list_p(Rp)) andalso
                                (xal_proper_list_len(Rp) =:= 2) andalso
                                is_atom(al_car(Rp)) andalso
                                (not al_null(al_car(Rp))) andalso
                                (not (al_car(Rp) =:= true)) andalso
                                (not al_truthy(xal_rest_sym_p(al_car(Rp)))) andalso
                                (not al_null(al_car(al_cdr(Rp)))) andalso
                                (not (al_car(al_cdr(Rp)) =:= true)) andalso
                                (not (al_car(al_cdr(Rp)) =:= '_'))) of
                                true -> al_cons(true, al_vec([
    lists:reverse(Names),
    lists:reverse(Types),
    true,
    lists:reverse(Preqs),
    true,
    al_car(Rp),
    al_car(al_cdr(Rp))
]));
                                false -> [nil]
                            end
                        end;
                    false -> [nil]
                end;
                false -> case is_atom(P) of
                    true -> xal_parse_param_list_loop(
                        al_cdr(Ps),
                        AllowRest,
                        al_cons(P, Names),
                        al_cons(nil, Types),
                        HasT,
                        Preqs
                    );
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        (xal_proper_list_len(P) =:= 2) andalso
                        is_atom(al_car(P)) andalso
                        (not al_null(al_car(P))) andalso
                        (not al_truthy(xal_rest_sym_p(al_car(P))))) of
                        true -> xal_parse_param_list_loop(
                            al_cdr(Ps),
                            AllowRest,
                            al_cons(al_car(P), Names),
                            al_cons(al_car(al_cdr(P)), Types),
                            true,
                            Preqs
                        );
                        false -> case ((is_list(P) andalso P =/= []) andalso
                            (xal_proper_list_len(P) =:= 3) andalso
                            is_atom(al_car(P)) andalso
                            (not al_null(al_car(P))) andalso
                            (not al_truthy(xal_rest_sym_p(al_car(P))))) of
                            true -> xal_parse_param_list_loop(
                                al_cdr(Ps),
                                AllowRest,
                                al_cons(al_car(P), Names),
                                al_cons(al_car(al_cdr(P)), Types),
                                true,
                                al_cons(al_nth(2, P), Preqs)
                            );
                            false -> [nil]
                        end
                    end
                end
            end
        end
    end.

%% Parses a parameter list with explicit control over whether a trailing `&rest` parameter is permitted.
xal_parse_param_list_with(Ps, AllowRest) ->
    xal_parse_param_list_loop(Ps, AllowRest, nil, nil, nil, nil).

%% Parses a struct/variant field list (disallowing `&rest`) into names, type annotations, typed-flag, and preconditions.
xal_parse_param_list(Ps) ->
    xal_parse_param_list_with(Ps, nil).

%% Recognizes the `->` return-type delimiter symbol in function headers.
xal_arrow_sym_p(X) ->
    (is_atom(X) andalso (al_str(X) =:= "->")).

%% Checks whether a form is a symbol starting with `!`, identifying capability annotations.
xal_sym_bang_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Validates a normalized capability name against Alien's supported effect capabilities.
xal_cap_name_valid_p(Low) ->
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

%% Tests whether a symbol is a valid effect variable (`!e` where `e` is not a builtin cap, `pure`, or unique base).
xal_eff_var_sym_p(Sym) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            Raw = al_str(Sym),
            case ((al_len(Raw) < 2) orelse (not (al_at(Raw, 0) =:= 33))) of
                true -> nil;
                false ->
                    Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                    ((xal_last_slash_loop(Low, 0, -1) < 0) andalso
                        (not (Low =:= "pure")) andalso
                        (not al_truthy(xal_cap_name_valid_p(Low))) andalso
                        (not al_truthy(xal_bang_base_p(Low))))
            end
    end.

%% Tests whether an effect specifier contains any concrete impure capability (`!io`, `!fs`, ..., `!dyn`).
xal_eff_has_concrete_cap_p(Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> nil;
        false -> case is_atom(Eff) of
            true -> Raw = al_str(Eff),
            case (al_len(Raw) >= 2) of
                true ->
                    case (al_at(Raw, 0) =:= 33) of
                        true ->
                            xal_cap_name_valid_p(string:lowercase(al_sub(Raw, 1, al_len(Raw))));
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (is_list(Eff) andalso Eff =/= []) of
                true -> case xal_eff_has_concrete_cap_p(al_car(Eff)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xal_eff_has_concrete_cap_p(al_cdr(Eff))
                end;
                false -> nil
            end
        end
    end.

%% Detects whether a type expression mentions `future` or `(future T)` anywhere (impure concurrency).
xal_type_has_future_p(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> (xal_unbang_type_str(Ty) =:= "future");
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> case xal_type_has_future_p(al_car(Ty)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xal_type_has_future_p(al_cdr(Ty))
                end;
                false -> nil
            end
        end
    end.

%% Detects whether a type expression contains any 3-arg `(fn (...) R eff)` with a concrete impure capability.
xal_type_has_impure_fn_p(Ty) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (not (is_list(Ty) andalso Ty =/= []))) of
        true -> nil;
        false -> case (al_truthy(xal_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty)) andalso
            al_truthy(begin
                S = xal_unbang_type_str(al_car(Ty)),
                ((S =:= "fn") orelse (S =:= "function"))
            end) andalso
            (xal_proper_list_len(al_cdr(Ty)) =:= 3)) of
            true -> case xal_eff_has_concrete_cap_p(al_nth(3, Ty)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xal_type_has_impure_fn_p(al_nth(1, Ty)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xal_type_has_impure_fn_p(al_nth(2, Ty))
                    end
            end;
            false -> case xal_type_has_impure_fn_p(al_car(Ty)) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    xal_type_has_impure_fn_p(al_cdr(Ty))
            end
        end
    end.

%% Checks that a type expression is admissible in pure Lean extraction (no `future`, concrete impure `fn` caps, or impure effect instantiations).
xal_type_pure_ok_p(Ty) ->
    ((not al_truthy(xal_type_has_future_p(Ty))) andalso
        (not al_truthy(xal_type_has_impure_fn_p(Ty))) andalso
        (not al_truthy(xal_eff_has_concrete_cap_p(Ty)))).

%% Verifies pure-type admissibility across a list of optional type expressions (nil entries are untyped).
xal_opt_types_pure_ok_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (al_null(al_car(Tys)) orelse al_truthy(xal_type_pure_ok_p(al_car(Tys)))) of
            true -> xal_opt_types_pure_ok_p(al_cdr(Tys));
            false -> nil
        end
    end.

%% Verifies pure-type admissibility across all variant field types of a `data` declaration.
xal_variants_types_pure_ok_p(Vs) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case al_truthy(xal_opt_types_pure_ok_p(al_at(al_car(Vs), 2))) of
            true -> xal_variants_types_pure_ok_p(al_cdr(Vs));
            false -> nil
        end
    end.

%% Validates each capability or effect variable inside a parenthesized `(fn (...) R (!c1 !e))` effect list.
xal_fn_eff_list_valid_p(Xs, Epset, AllowAnyEff) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> El = al_car(Xs),
            case (not is_atom(El)) of
                true -> nil;
                false ->
                    Raw = al_str(El),
                    case ((al_len(Raw) < 2) orelse (not (al_at(Raw, 0) =:= 33))) of
                        true -> nil;
                        false ->
                            Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                            case (al_truthy(xal_cap_name_valid_p(Low)) orelse
                                (al_truthy(xal_eff_var_sym_p(El)) andalso
                                    (al_truthy(AllowAnyEff) orelse
                                        ((not (Epset =:= nil orelse Epset =:= [])) andalso maps:is_key(string:lowercase(Raw), Epset))))) of
                                true -> xal_fn_eff_list_valid_p(al_cdr(Xs), Epset, AllowAnyEff);
                                false -> nil
                            end
                    end
            end
        end
    end.

%% Validates the 3rd effect argument of `(fn (A ...) R eff)`: `()`, `!pure`, `!cap`, declared `!e`, or `(!c1 !e)`.
xal_fn_eff_spec_valid_with_p(Eff, Epset, AllowAnyEff) ->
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
                            case xal_cap_name_valid_p(Low) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(xal_eff_var_sym_p(Eff)) of
                                        true ->
                                            case AllowAnyEff of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    ((not (Epset =:= nil orelse Epset =:= [])) andalso maps:is_key(string:lowercase(Raw), Epset))
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end;
            false -> case ((is_list(Eff) andalso Eff =/= []) andalso al_truthy(xal_proper_list_p(Eff))) of
                true -> xal_fn_eff_list_valid_p(Eff, Epset, AllowAnyEff);
                false -> nil
            end
        end
    end.

%% Validates a `(fn (...) R eff)` effect argument against the function's declared effect-variable set.
xal_fn_eff_spec_valid_p(Eff, Epset) ->
    xal_fn_eff_spec_valid_with_p(Eff, Epset, nil).

%% Checks syntactic validity of a `(fn (...) R eff)` effect argument before per-definition effect-scope binding.
xal_fn_eff_spec_shape_p(Eff) ->
    xal_fn_eff_spec_valid_with_p(Eff, nil, true).

%% Tests whether a header token is a single `!cap` symbol or a `(!cap1 !cap2 ...)` capability list.
xal_cap_form_p(C0) ->
    case xal_sym_bang_p(C0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(C0) andalso C0 =/= []) of true -> xal_sym_bang_p(al_car(C0)); false -> nil end
    end.

%% Parses one `!cap` or declared `!e` annotation on a `def` header, rejecting `!pure` and undeclared effect vars.
xal_parse_one_cap_with(Sym, Epset) ->
    case (not is_atom(Sym)) of
        true -> al_cons(nil, ("Unknown capability annotation: " ++ al_str(Sym)));
        false ->
            Raw = al_str(Sym),
            case ((al_len(Raw) < 2) orelse (not (al_at(Raw, 0) =:= 33))) of
                true -> al_cons(nil, ("Unknown capability annotation: " ++ Raw));
                false ->
                    Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                    FullLow = string:lowercase(Raw),
                    case (Low =:= "pure") of
                        true -> al_cons(nil, "Capability error: functions are pure by default; !pure is removed");
                        false -> case al_truthy(xal_cap_name_valid_p(Low)) of
                            true -> [true | al_cons(concrete, Low)];
                            false -> case (al_truthy(xal_eff_var_sym_p(Sym)) andalso
                                (not (Epset =:= nil orelse Epset =:= [])) andalso
                                maps:is_key(FullLow, Epset)) of
                                true -> [true | al_cons(evar, FullLow)];
                                false -> case al_truthy(xal_eff_var_sym_p(Sym)) of
                                    true -> al_cons(nil, ("Capability error: undeclared effect variable " ++ Raw));
                                    false -> al_cons(nil, ("Unknown capability annotation: " ++ Raw))
                                end
                            end
                        end
                    end
            end
    end.

%% Parses and validates one `!cap` annotation without declared effect variables.
xal_parse_one_cap(Sym) ->
    xal_parse_one_cap_with(Sym, nil).

%% Validates every capability or effect variable in a parenthesized cap list, marking `'effect` if any concrete cap appears.
xal_parse_cap_list_loop_with(Xs, Epset, Hasother, HasConcrete, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Hasother =:= nil orelse Hasother =:= []) of
            true -> al_cons(nil, "Unknown capability annotation: empty capability list");
            false ->
                al_cons(true, al_vec([
    case al_truthy(HasConcrete) of
        true -> effect;
        false -> pure
    end,
    nil,
    bytes_concat(lists:reverse(al_cons(")", Acc)))
]))
        end;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(nil, "Unknown capability annotation: invalid capability list");
            false -> xal_let_ok(
                (pr(xal_parse_one_cap_with(al_car(Xs), Epset)))(),
                [begin
                    Sep = case al_null(al_cdr(Acc)) of
                        true -> "";
                        false -> " "
                    end,
                    Nacc = [al_str(al_car(Xs)) | al_cons(Sep, Acc)],
                    Nc = case HasConcrete of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (al_car(pr) =:= concrete)
                    end,
                    xal_parse_cap_list_loop_with(al_cdr(Xs), Epset, true, Nc, Nacc)
                end]
            )
        end
    end.

%% Parses a `def` capability spec with declared effect variables, returning `(vec cap-mode cap-err cap-spec)`.
xal_parse_fn_cap_spec_with(C0, Epset) ->
    case is_atom(C0) of
        true -> Pr = xal_parse_one_cap_with(C0, Epset),
        case al_null(al_car(Pr)) of
            true -> al_vec([effect, al_cdr(Pr), al_str(C0)]);
            false ->
                al_vec([
                    case (al_car(al_cdr(Pr)) =:= concrete) of
                        true -> effect;
                        false -> pure
                    end,
                    nil,
                    al_str(C0)
                ])
        end;
        false -> case ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xal_proper_list_p(C0))) of
            true -> Res = xal_parse_cap_list_loop_with(C0, Epset, nil, nil, ["("]),
            case al_null(al_car(Res)) of
                true -> al_vec([effect, al_cdr(Res), ""]);
                false -> al_cdr(Res)
            end;
            false -> al_vec([effect, "Unknown capability annotation: invalid capability spec", ""])
        end
    end.

%% Returns `(vec cap-mode cap-err cap-spec)` for a `def` capability spec with no effect variables in scope.
xal_parse_fn_cap_spec(C0) ->
    xal_parse_fn_cap_spec_with(C0, nil).

%% Validates that every element of a type-argument list is a well-formed Alien type expression under `epset`.
xal_type_expr_list_eff_p(Xs, Tmap, Epset, AllowBang) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_truthy(xal_type_expr_p_with_eff(al_car(Xs), Tmap, Epset, AllowBang, true))) of
            true -> xal_type_expr_list_eff_p(al_cdr(Xs), Tmap, Epset, AllowBang);
            false -> nil
        end
    end.

%% Validates that every element of a type-argument list is a well-formed Alien type expression.
xal_type_expr_list_p(Xs, Tmap, AllowBang) ->
    xal_type_expr_list_eff_p(Xs, Tmap, nil, AllowBang).

%% Validates union `(or T1 T2 ...)` members: forbids `!unique`, rejects all-nil unions, allows `nil` beside non-nil types.
xal_or_member_list_eff_p(Xs, Tmap, Epset, HasNonNil, InArg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> HasNonNil;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_null(al_car(Xs)) of
                true -> xal_or_member_list_eff_p(al_cdr(Xs), Tmap, Epset, HasNonNil, InArg);
                false -> case (not al_null(xal_t12_symlit_name(al_car(Xs)))) of
                    true -> case (InArg =:= nil orelse InArg =:= []) of
                        true ->
                            xal_or_member_list_eff_p(al_cdr(Xs), Tmap, Epset, true, InArg);
                        false -> nil
                    end;
                    false -> case al_truthy(xal_type_expr_p_with_eff(al_car(Xs), Tmap, Epset, nil, true)) of
                        true -> xal_or_member_list_eff_p(al_cdr(Xs), Tmap, Epset, true, InArg);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Converts a header's ordered parameter list into a `tmap` entry (`0` for arity-0, else `'type`/`'eff` kind list).
% local
xal_tmap_entry_from_params_loop(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_tmap_entry_from_params_loop(
                al_cdr(Ps),
                al_cons(case al_truthy(xal_eff_var_sym_p(al_car(Ps))) of
                    true -> eff;
                    false -> type
                end, Acc)
            )
    end.

%% Encodes a type declaration's header parameter list as `0` or an ordered `'type`/`'eff` kind list.
% local
xal_tmap_entry_from_params(AllParams) ->
    case (AllParams =:= nil orelse AllParams =:= []) of
        true -> 0;
        false -> xal_tmap_entry_from_params_loop(AllParams, nil)
    end.

%% Tests whether a `tmap` entry denotes an arity-0 type or bound type parameter.
% local
xal_tmap_entry_is_zero_p(Ent) ->
    (is_number(Ent) andalso (Ent =:= 0)).

%% Returns the total parameter arity of a `tmap` entry (`0` for arity-0, list length for generic, `-1` if absent).
% local
xal_tmap_entry_arity(Ent) ->
    case is_number(Ent) of
        true -> Ent;
        false -> case (is_list(Ent) andalso Ent =/= []) of
            true -> xal_proper_list_len(Ent);
            false -> -1
        end
    end.

%% Validates positional type and effect arguments against a generic declaration's `'type`/`'eff` kind list.
% local
xal_check_type_app_args_eff_p(Args, Kinds, Tmap, Epset) ->
    case ((Args =:= nil orelse Args =:= []) andalso (Kinds =:= nil orelse Kinds =:= [])) of
        true -> true;
        false -> case ((Args =:= nil orelse Args =:= []) orelse
            (Kinds =:= nil orelse Kinds =:= []) orelse
            (not (is_list(Args) andalso Args =/= [])) orelse
            (not (is_list(Kinds) andalso Kinds =/= []))) of
            true -> nil;
            false -> case (al_car(Kinds) =:= eff) of
                true -> case al_truthy(xal_fn_eff_spec_valid_p(al_car(Args), Epset)) of
                    true -> xal_check_type_app_args_eff_p(al_cdr(Args), al_cdr(Kinds), Tmap, Epset);
                    false -> nil
                end;
                false -> case al_truthy(xal_type_expr_p_with_eff(al_car(Args), Tmap, Epset, nil, true)) of
                    true -> xal_check_type_app_args_eff_p(al_cdr(Args), al_cdr(Kinds), Tmap, Epset);
                    false -> nil
                end
            end
        end
    end.

%% Filters only value-type arguments from a use-site argument list matching a declaration's ordered header params.
% local
xal_filter_type_args(Targs, AllParams, Acc) ->
    case ((Targs =:= nil orelse Targs =:= []) orelse (AllParams =:= nil orelse AllParams =:= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xal_eff_var_sym_p(al_car(AllParams))) of
            true -> xal_filter_type_args(al_cdr(Targs), al_cdr(AllParams), Acc);
            false -> xal_filter_type_args(al_cdr(Targs), al_cdr(AllParams), al_cons(al_car(Targs), Acc))
        end
    end.

%% Verifies that no effect-position argument in a generic type application contains a concrete impure capability.
% local
xal_eff_args_pure_p(Targs, AllParams) ->
    case ((Targs =:= nil orelse Targs =:= []) orelse (AllParams =:= nil orelse AllParams =:= [])) of
        true -> true;
        false -> case al_truthy(xal_eff_var_sym_p(al_car(AllParams))) of
            true -> case al_truthy(xal_eff_has_concrete_cap_p(al_car(Targs))) of
                true -> nil;
                false -> xal_eff_args_pure_p(al_cdr(Targs), al_cdr(AllParams))
            end;
            false -> xal_eff_args_pure_p(al_cdr(Targs), al_cdr(AllParams))
        end
    end.

%% Recognizes valid built-in, nullable, union, parameterized pid, length-indexed vec, tuple, future, effect-annotated fn, and user Alien type expressions.
xal_type_expr_p_with_eff(Expr, Tmap, Epset, AllowBang, InArg) ->
    case al_truthy(xal_t14_ref_type_p(Expr)) of
        true -> xal_type_expr_p_with_eff(al_car(al_cdr(Expr)), Tmap, Epset, nil, nil);
        false -> case al_truthy(xal_t18_ctr_type_p(Expr)) of
            true -> true;
            false -> case (Expr =:= nil orelse Expr =:= []) of
                true -> (InArg =:= nil orelse InArg =:= []);
                false -> case is_atom(Expr) of
                    true -> case ((Expr =:= true) orelse (Expr =:= '_')) of
                        true -> (InArg =:= nil orelse InArg =:= []);
                        false -> case al_truthy(xal_sym_bang_p(Expr)) of
                            true -> case al_truthy(AllowBang) of true -> xal_known_type_sym_p(Expr); false -> nil end;
                            false -> case xal_known_type_sym_p(Expr) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (not (Tmap =:= nil orelse Tmap =:= [])) of
                                        true ->
                                            case maps:is_key(Expr, Tmap) of
                                                true ->
                                                    xal_tmap_entry_is_zero_p(maps:get(Expr, Tmap, nil));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                        end
                    end;
                    false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                        al_truthy(xal_proper_list_p(Expr)) andalso
                        is_atom(al_car(Expr)) andalso
                        (not al_null(al_car(Expr))) andalso
                        (not al_truthy(xaln_tag_p(Expr, true)))) of
                        true -> Hd = al_car(Expr),
                        Args = al_cdr(Expr),
                        HasBang = xal_sym_bang_p(Hd),
                        S = xal_unbang_type_str(Hd),
                        N = xal_proper_list_len(Args),
                        case (Hd =:= quote) of
                            true -> ((InArg =:= nil orelse InArg =:= []) andalso (not al_null(xal_t12_symlit_name(Expr))));
                            false -> case al_truthy(HasBang) of
                                true -> case al_truthy(AllowBang) of
                                    true ->
                                        case (S =:= "vec") of
                                            true -> case (N =:= 1) of
                                                true -> xal_type_expr_p_with_eff(al_car(Args), Tmap, Epset, nil, true);
                                                false -> case (N =:= 2) of
                                                    true -> case al_truthy(xal_type_expr_p_with_eff(al_car(Args), Tmap, Epset, nil, true)) of
                                                        true ->
                                                            xal_t12_vlen_slot_ok_p(al_car(al_cdr(Args)), Tmap);
                                                        false -> nil
                                                    end;
                                                    false -> nil
                                                end
                                            end;
                                            false -> case al_truthy(xal_packed_vec_base_p(S)) of
                                                true -> case (N =:= 1) of true -> xal_t12_vlen_slot_ok_p(al_car(Args), Tmap); false -> nil end;
                                                false -> case (S =:= "map") of
                                                    true -> case (N =:= 2) of true -> xal_type_expr_list_eff_p(Args, Tmap, Epset, nil); false -> nil end;
                                                    false -> nil
                                                end
                                            end
                                        end;
                                    false -> nil
                                end;
                                false -> case (S =:= "vec") of
                                    true -> case (N =:= 1) of
                                        true -> xal_type_expr_p_with_eff(al_car(Args), Tmap, Epset, nil, true);
                                        false -> case (N =:= 2) of
                                            true -> case al_truthy(xal_type_expr_p_with_eff(al_car(Args), Tmap, Epset, nil, true)) of
                                                true ->
                                                    xal_t12_vlen_slot_ok_p(al_car(al_cdr(Args)), Tmap);
                                                false -> nil
                                            end;
                                            false -> nil
                                        end
                                    end;
                                    false -> case al_truthy(xal_packed_vec_base_p(S)) of
                                        true -> case (N =:= 1) of true -> xal_t12_vlen_slot_ok_p(al_car(Args), Tmap); false -> nil end;
                                        false -> case ((S =:= "list") orelse
                                            (S =:= "pvec") orelse
                                            (S =:= "?") orelse
                                            (S =:= "future") orelse
                                            (S =:= "pid")) of
                                            true -> case (N =:= 1) of
                                                true ->
                                                    xal_type_expr_p_with_eff(al_car(Args), Tmap, Epset, nil, true);
                                                false -> nil
                                            end;
                                            false -> case (S =:= "or") of
                                                true -> case (N >= 2) of
                                                    true ->
                                                        xal_or_member_list_eff_p(Args, Tmap, Epset, nil, InArg);
                                                    false -> nil
                                                end;
                                                false -> case ((S =:= "map") orelse (S =:= "pair")) of
                                                    true -> case (N =:= 2) of true -> xal_type_expr_list_eff_p(Args, Tmap, Epset, nil); false -> nil end;
                                                    false -> case (S =:= "tuple") of
                                                        true -> case (N >= 1) of true -> xal_type_expr_list_eff_p(Args, Tmap, Epset, nil); false -> nil end;
                                                        false -> case (S =:= "values") of
                                                            true -> case (InArg =:= nil orelse InArg =:= []) of
                                                                true ->
                                                                    case (N >= 1) of true -> xal_type_expr_list_eff_p(Args, Tmap, Epset, nil); false -> nil end;
                                                                false -> nil
                                                            end;
                                                            false -> case (S =:= "struct") of
                                                                true -> case (N =:= 1) of
                                                                    true ->
                                                                        case is_atom(al_car(Args)) of
                                                                            true ->
                                                                                case (not al_null(al_car(Args))) of
                                                                                    true ->
                                                                                        case (not (al_car(Args) =:= true)) of
                                                                                            true ->
                                                                                                case (not al_truthy(xal_known_type_sym_p(al_car(Args)))) of
                                                                                                    true ->
                                                                                                        case (not (Tmap =:= nil orelse Tmap =:= [])) of
                                                                                                            true ->
                                                                                                                case maps:is_key(al_car(Args), Tmap) of
                                                                                                                    true ->
                                                                                                                        xal_tmap_entry_is_zero_p(maps:get(al_car(Args), Tmap, nil));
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
                                                                false -> case ((S =:= "fn") orelse (S =:= "function")) of
                                                                    true -> case ((N =:= 2) orelse (N =:= 3)) of
                                                                        true ->
                                                                            case al_truthy(xal_proper_list_p(al_car(Args))) of
                                                                                true ->
                                                                                    case al_truthy(xal_type_expr_list_eff_p(al_car(Args), Tmap, Epset, nil)) of
                                                                                        true ->
                                                                                            case al_truthy(xal_type_expr_p_with_eff(al_car(al_cdr(Args)), Tmap, Epset, nil, true)) of
                                                                                                true ->
                                                                                                    case (N =:= 2) of
                                                                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                                        _ ->
                                                                                                            xal_fn_eff_spec_valid_p(al_nth(2, Args), Epset)
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                    false -> Ent = case (Tmap =:= nil orelse Tmap =:= []) of
                                                                        true -> nil;
                                                                        false -> maps:get(Hd, Tmap, nil)
                                                                    end,
                                                                    case (is_list(Ent) andalso Ent =/= []) of
                                                                        true ->
                                                                            case (N =:= xal_proper_list_len(Ent)) of
                                                                                true ->
                                                                                    xal_check_type_app_args_eff_p(Args, Ent, Tmap, Epset);
                                                                                false -> nil
                                                                            end;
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
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Validates that a `&rest` parameter's expanded type annotation is `list` or `(list T)` with a valid non-unique element type.
xal_rest_list_type_p(Ty, Tmap, Epset) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        (not (Ty =:= true)) andalso
        (not al_truthy(xal_sym_bang_p(Ty)))) of
        true -> (string:lowercase(al_str(Ty)) =:= "list");
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xal_proper_list_p(Ty)) andalso
            (xal_proper_list_len(Ty) =:= 2) andalso
            is_atom(al_car(Ty)) andalso
            (not al_null(al_car(Ty))) andalso
            (not al_truthy(xal_sym_bang_p(al_car(Ty)))) andalso
            (string:lowercase(al_str(al_car(Ty))) =:= "list")) of
            true -> xal_type_expr_p_with_eff(al_car(al_cdr(Ty)), Tmap, Epset, nil, true);
            false -> nil
        end
    end.

%% Recognizes valid Alien type expressions without declared effect variables in scope.
xal_type_expr_p_with(Expr, Tmap, AllowBang, InArg) ->
    xal_type_expr_p_with_eff(Expr, Tmap, nil, AllowBang, InArg).

%% Recognizes valid top-level Alien type expressions (allowing top-level `!` uniqueness annotations).
xal_type_expr_p(Expr, Tmap) ->
    xal_type_expr_p_with(Expr, Tmap, true, nil).

%% Alias delegating type-expression recognition during signature parsing.
xal_type_expr_head_p(Expr, Tmap) ->
    xal_type_expr_p(Expr, Tmap).

%% Tail-recursive worklist mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` occur
%% anywhere in a return-refinement candidate, call heads included (V-03: the compiler splits on any mention)?
xal_ret_mentions_result_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(Expr) of
                true -> case (string:lowercase(al_str(Expr)) =:= "result") of
                    true -> true;
                    false -> xal_ret_mentions_result_loop(Rem)
                end;
                false -> case (is_list(Expr) andalso Expr =/= []) of
                    true -> Hd = al_car(Expr),
                    case (is_atom(Hd) andalso
                        ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                        true -> xal_ret_mentions_result_loop(Rem);
                        false -> xal_ret_mentions_result_loop([Hd | al_cons(al_cdr(Expr), Rem)])
                    end;
                    false -> xal_ret_mentions_result_loop(Rem)
                end
            end
    end.

%% Detects whether a candidate return refinement mentions `result` (skipping quoted datums).
xal_ret_mentions_result_p(Expr) ->
    xal_ret_mentions_result_loop([Expr]).

%% Checks whether a 2-element return spec's second item starts with a known refinement predicate head.
xal_ret_pred_head_p(P0) ->
    case (is_list(P0) andalso P0 =/= []) of
        true ->
            case is_atom(al_car(P0)) of
                true ->
                    begin
                        S = string:lowercase(al_str(al_car(P0))),
                        ((S =:= "=") orelse
                            (S =:= "<") orelse
                            (S =:= ">") orelse
                            (S =:= "<=") orelse
                            (S =:= ">=") orelse
                            (S =:= "fx=") orelse
                            (S =:= "fx<") orelse
                            (S =:= "fx>") orelse
                            (S =:= "fx<=") orelse
                            (S =:= "fx>=") orelse
                            (S =:= "f64=") orelse
                            (S =:= "f64<") orelse
                            (S =:= "f64>") orelse
                            (S =:= "f64<=") orelse
                            (S =:= "f64>=") orelse
                            (S =:= "and") orelse
                            (S =:= "or") orelse
                            (S =:= "not") orelse
                            (S =:= "eq") orelse
                            (S =:= "equal") orelse
                            (S =:= "null") orelse
                            (S =:= "pairp") orelse
                            (S =:= "vecp") orelse
                            (S =:= "pvecp") orelse
                            (S =:= "mapp") orelse
                            (S =:= "pidp") orelse
                            (S =:= "numberp") orelse
                            (S =:= "stringp") orelse
                            (S =:= "symbolp"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Checks whether a list of type-parameter symbols contains a given lowercased name (e.g. `"result"`).
xal_tparams_has_name_p(Tps, Name) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> nil;
        false -> case (string:lowercase(al_str(al_car(Tps))) =:= Name) of
            true -> true;
            false -> xal_tparams_has_name_p(al_cdr(Tps), Name)
        end
    end.

%% Splits a return type `(ty pred)` into base type and postcondition exactly like the compiler's return splitter
%% (xa-split-ret-refinement-tp), so a refinement the compiler checks at runtime is never read as a type (V-03).
xal_split_ret_refinement_in(Rawret, Tmap, Epset, ResIsTp) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso (xal_proper_list_len(Rawret) =:= 2)) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_nth(1, Rawret),
            Mres = case (not al_truthy(ResIsTp)) of true -> xal_ret_mentions_result_p(P0); false -> nil end,
            case (not (is_list(P0) andalso P0 =/= [])) of
                true -> [Rawret];
                false -> case (not is_atom(T0)) of
                    true -> al_cons(T0, P0);
                    false -> Ts = string:lowercase(al_str(T0)),
                    Ent = case ((Tmap =:= nil orelse Tmap =:= []) orelse (not maps:is_key(T0, Tmap))) of
                        true -> nil;
                        false -> maps:get(T0, Tmap, nil)
                    end,
                    Nt = xal_tmap_entry_arity(Ent),
                    case ((Ts =:= "values") orelse
                        (Ts =:= "fn") orelse
                        (Ts =:= "function") orelse
                        (Ts =:= "struct") orelse
                        (Ts =:= "?") orelse
                        (Ts =:= "tuple") orelse
                        (Ts =:= "or")) of
                        true -> [Rawret];
                        false -> case (Nt > 0) of
                            true -> case ((Nt =:= 1) andalso
                                (not al_truthy(Mres)) andalso
                                (is_list(Ent) andalso Ent =/= []) andalso
                                al_truthy(case (al_car(Ent) =:= eff) of
                                    true -> xal_fn_eff_spec_valid_p(P0, Epset);
                                    false -> xal_type_expr_p_with_eff(P0, Tmap, Epset, nil, true)
                                end)) of
                                true -> [Rawret];
                                false -> case al_truthy(Mres) of
                                    true -> al_cons(T0, P0);
                                    false -> [Rawret]
                                end
                            end;
                            false -> case ((Ts =:= "list") orelse
                                (Ts =:= "vec") orelse
                                (Ts =:= "pvec") orelse
                                (Ts =:= "!vec") orelse
                                (Ts =:= "future") orelse
                                (Ts =:= "pid")) of
                                true -> case ((not al_truthy(Mres)) andalso
                                    is_atom(al_car(P0)) andalso
                                    (string:lowercase(al_str(al_car(P0))) =:= "or") andalso
                                    al_truthy(xal_type_expr_p_with_eff(P0, Tmap, Epset, nil, true))) of
                                    true -> [Rawret];
                                    false -> case (al_truthy(Mres) orelse al_truthy(xal_ret_pred_head_p(P0))) of
                                        true -> al_cons(T0, P0);
                                        false -> [Rawret]
                                    end
                                end;
                                false -> case al_truthy(xal_packed_vec_base_p(xal_unbang_type_str(T0))) of
                                    true -> case (al_truthy(Mres) orelse al_truthy(xal_ret_pred_head_p(P0))) of
                                        true -> al_cons(T0, P0);
                                        false -> [Rawret]
                                    end;
                                    false -> al_cons(T0, P0)
                                end
                            end
                        end
                    end
                end
            end;
        false -> [Rawret]
    end.

%% Splits a return type `(ty pred)` when `result` is not shadowed by a generic type parameter.
xal_split_ret_refinement_with(Rawret, Tmap) ->
    xal_split_ret_refinement_in(Rawret, Tmap, nil, nil).

%% Strips leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` clauses from a function body.
xal_split_contracts_loop(Forms, ReqsRev, EnsRev, DecsRev) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso
        al_pairp(al_cdr(Forms)) andalso
        al_pairp(al_car(Forms)) andalso
        is_atom(al_car(al_car(Forms)))) of
        true ->
            Hd = string:lowercase(al_str(al_car(al_car(Forms)))),
            Tail = al_cdr(al_car(Forms)),
            case ((Hd =:= "requires") andalso al_truthy(xal_proper_list_p(Tail))) of
                true -> xal_split_contracts_loop(al_cdr(Forms), xal_rev_append(Tail, ReqsRev), EnsRev, DecsRev);
                false -> case ((Hd =:= "ensures") andalso al_truthy(xal_proper_list_p(Tail))) of
                    true -> xal_split_contracts_loop(al_cdr(Forms), ReqsRev, xal_rev_append(Tail, EnsRev), DecsRev);
                    false -> case ((Hd =:= "decreases") andalso al_truthy(xal_proper_list_p(Tail))) of
                        true -> xal_split_contracts_loop(al_cdr(Forms), ReqsRev, EnsRev, xal_rev_append(Tail, DecsRev));
                        false -> al_vec([lists:reverse(ReqsRev), lists:reverse(EnsRev), lists:reverse(DecsRev), Forms])
                    end
                end
            end;
        false -> al_vec([lists:reverse(ReqsRev), lists:reverse(EnsRev), lists:reverse(DecsRev), Forms])
    end.

%% Recognizes reserved type/declaration names forbidden as generic type parameters or type alias names.
xal_reserved_type_name_p(Sym) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            S = xal_unbang_type_str(Sym),
            case xal_known_type_sym_p(Sym) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((S =:= "?") orelse
                        (S =:= "tuple") orelse
                        (S =:= "future") orelse
                        (S =:= "or") orelse
                        (S =:= "&rest") orelse
                        (S =:= "values") orelse
                        (S =:= "struct") orelse
                        (S =:= "data") orelse
                        (S =:= "type") orelse
                        (S =:= "module") orelse
                        (S =:= "import"))
            end
    end.

%% Reserved names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not among
%% them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
%% shadows the builtin cleanly, exactly as the compiler, `alien-eval`, `alien-verify` and
%% `lib/semver.aln` expect. Generic type PARAMETER positions keep using `xal-reserved-type-name-p`
%% and so keep rejecting both names outright.
xal_decl_reserved_type_name_p(Sym) ->
    case al_truthy(xal_reserved_type_name_p(Sym)) of
        true ->
            begin
                S = xal_unbang_type_str(Sym),
                (not ((S =:= "num") orelse (S =:= "number")))
            end;
        false -> nil
    end.

%% Validates a generic type parameter symbol, rejecting constants, wildcards, capabilities, slashes, and builtin types.
xal_tparam_sym_valid_p(Tp) ->
    case is_atom(Tp) of
        true ->
            case (not (Tp =:= nil orelse Tp =:= [])) of
                true ->
                    case (not (Tp =:= true)) of
                        true ->
                            case (not (Tp =:= '_')) of
                                true ->
                                    begin
                                        S = string:lowercase(al_str(Tp)),
                                        ((al_len(S) > 0) andalso
                                            (not (al_at(S, 0) =:= 33)) andalso
                                            (xal_last_slash_loop(S, 0, -1) < 0) andalso
                                            (not al_truthy(xal_reserved_type_name_p(Tp))))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates a list of generic type parameters, returning `(t . tps)` or `(nil . "Type error: ...")`.
xal_parse_tparams_checked(Tps, Nstr, Seen, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Tps) andalso Tps =/= [])) of
            true -> al_cons(nil, ("Type error: malformed type parameter list in " ++ Nstr));
            false -> Tp = al_car(Tps),
            case (not al_truthy(xal_tparam_sym_valid_p(Tp))) of
                true -> al_cons(nil, ("Type error: invalid type parameter " ++ al_str(Tp) ++ " in " ++ Nstr));
                false ->
                    Low = string:lowercase(al_str(Tp)),
                    case maps:is_key(Low, Seen) of
                        true -> al_cons(nil, ("Type error: duplicate type parameter " ++ Low ++ " in " ++ Nstr));
                        false -> xal_parse_tparams_checked(al_cdr(Tps), Nstr, al_put(Seen, Low, true), al_cons(Tp, Acc))
                    end
            end
        end
    end.

%% Validates a generic function header parameter list, partitioning value type params from `!e` effect params.
xal_parse_defun_tparams_checked(Tps, Nstr, SeenTp, SeenEp, Tacc, Eacc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> [true | al_cons(lists:reverse(Tacc), lists:reverse(Eacc))];
        false -> case (not (is_list(Tps) andalso Tps =/= [])) of
            true -> al_cons(nil, ("Type error: malformed type parameter list in " ++ Nstr));
            false -> Tp = al_car(Tps),
            case al_truthy(xal_tparam_sym_valid_p(Tp)) of
                true -> Low = string:lowercase(al_str(Tp)),
                case maps:is_key(Low, SeenTp) of
                    true -> al_cons(nil, ("Type error: duplicate type parameter " ++ Low ++ " in " ++ Nstr));
                    false ->
                        xal_parse_defun_tparams_checked(
                            al_cdr(Tps),
                            Nstr,
                            al_put(SeenTp, Low, true),
                            SeenEp,
                            al_cons(Tp, Tacc),
                            Eacc
                        )
                end;
                false -> case al_truthy(xal_eff_var_sym_p(Tp)) of
                    true -> Low_1 = string:lowercase(al_str(Tp)),
                    case maps:is_key(Low_1, SeenEp) of
                        true -> al_cons(nil, ("Type error: duplicate effect parameter " ++ Low_1 ++ " in " ++ Nstr));
                        false ->
                            xal_parse_defun_tparams_checked(
                                al_cdr(Tps),
                                Nstr,
                                SeenTp,
                                al_put(SeenEp, Low_1, true),
                                Tacc,
                                al_cons(Tp, Eacc)
                            )
                    end;
                    false -> al_cons(nil, ("Type error: invalid type parameter " ++ al_str(Tp) ++ " in " ++ Nstr))
                end
            end
        end
    end.

%% Parses a plain `name` or generic `(name a !e ...)` function header into `(t . (vec name tparams eparams))` or `(nil . "Type error: ...")`.
xal_parse_defun_header_checked(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= [])) andalso (not (Hdr =:= true))) of
        true -> al_cons(true, al_vec([Hdr, nil, nil]));
        false -> case (is_list(Hdr) andalso Hdr =/= []) of
            true -> case (not al_truthy(xal_proper_list_p(Hdr))) of
                true -> al_cons(nil, ("Type error: malformed function header " ++ format_sexp(Hdr)));
                false ->
                    Fn = al_car(Hdr),
                    case ((not is_atom(Fn)) orelse (Fn =:= nil orelse Fn =:= []) orelse (Fn =:= true)) of
                        true -> al_cons(nil, ("Type error: invalid function name in header " ++ format_sexp(Hdr)));
                        false -> case al_null(al_cdr(Hdr)) of
                            true -> al_cons(nil, ("Type error: generic function " ++ al_str(Fn) ++ " expects at least 1 type parameter"));
                            false -> xal_let_ok(
                                (te(xal_parse_defun_tparams_checked(al_cdr(Hdr), al_str(Fn), #{}, #{}, nil, nil)))(),
                                [al_cons(true, al_vec([Fn, al_car(te), al_cdr(te)]))]
                            )
                        end
                    end
            end;
            false -> al_cons(nil, ("Type error: invalid function name " ++ format_sexp(Hdr)))
        end
    end.

%% Parses a plain `Alias` or generic `(Alias tp1 !e ...)` type alias header, returning `(t . (vec name all-params tparams eparams))`.
xal_parse_type_alias_header_checked(Hdr) ->
    case (is_atom(Hdr) andalso
        (not (Hdr =:= nil orelse Hdr =:= [])) andalso
        (not (Hdr =:= true)) andalso
        (not (Hdr =:= '_'))) of
        true -> S = string:lowercase(al_str(Hdr)),
        case ((al_len(S) =:= 0) orelse
            (al_at(S, 0) =:= 33) orelse
            al_truthy(xal_decl_reserved_type_name_p(Hdr))) of
            true -> al_cons(nil, ("Type error: invalid type alias name " ++ al_str(Hdr)));
            false -> al_cons(true, al_vec([Hdr, nil, nil, nil]))
        end;
        false -> case (is_list(Hdr) andalso Hdr =/= []) of
            true -> case (not al_truthy(xal_proper_list_p(Hdr))) of
                true -> al_cons(nil, ("Type error: malformed type alias header " ++ format_sexp(Hdr)));
                false ->
                    Nm = al_car(Hdr),
                    case ((not is_atom(Nm)) orelse
                        (Nm =:= nil orelse Nm =:= []) orelse
                        (Nm =:= true) orelse
                        (Nm =:= '_') orelse
                        al_truthy(begin
                            S_1 = string:lowercase(al_str(Nm)),
                            case (al_len(S_1) =:= 0) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (al_at(S_1, 0) =:= 33) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xal_decl_reserved_type_name_p(Nm)
                                    end
                            end
                        end)) of
                        true -> al_cons(nil, ("Type error: invalid type alias name " ++ format_sexp(Nm)));
                        false -> case al_null(al_cdr(Hdr)) of
                            true -> al_cons(nil, ("Type error: generic type alias " ++ al_str(Nm) ++ " expects at least 1 type parameter"));
                            false -> xal_let_ok(
                                (te(xal_parse_defun_tparams_checked(al_cdr(Hdr), al_str(Nm), #{}, #{}, nil, nil)))(),
                                [al_cons(true, al_vec([Nm, al_cdr(Hdr), al_car(te), al_cdr(te)]))]
                            )
                        end
                    end
            end;
            false -> al_cons(nil, ("Type error: invalid type alias header " ++ format_sexp(Hdr)))
        end
    end.

%% Returns nil or (vec nm params body ptypes ret-ty has-t reqs ens decs cap-mode cap-err cap-spec tparams eparams has-rest rest-name rest-ty)
xal_parse_defun_form_with(F, Tmap) ->
    case ((is_list(F) andalso F =/= []) andalso
        (al_truthy(xaln_tag_p(F, defun)) orelse
            al_truthy(xaln_tag_p(F, 'defun-local')) orelse
            al_truthy(xaln_tag_p(F, def)) orelse
            al_truthy(xaln_tag_p(F, 'def-'))) andalso
        (xal_proper_list_len(F) >= 4)) of
        true ->
            xal_let_ok_nil(
                (hdr(xal_parse_defun_header_checked(al_car(al_cdr(F)))))(info(xal_parse_param_list_with(al_nth(2, F), true))),
                [begin
                    Fnm = al_at(hdr, 0),
                    Tparams = al_at(hdr, 1),
                    Eparams = al_at(hdr, 2),
                    Epset = case (Eparams =:= nil orelse Eparams =:= []) of
                        true -> nil;
                        false -> xal_mod_str_list_to_map(Eparams, #{})
                    end,
                    Tmap2 = case (Tparams =:= nil orelse Tparams =:= []) of
                        true -> Tmap;
                        false ->
                            xal_tmap_with_tparams(
                                case (Tmap =:= nil orelse Tmap =:= []) of
                                    true -> #{};
                                    false -> Tmap
                                end,
                                Tparams
                            )
                    end,
                    Params = al_at(info, 0),
                    Ptypes = al_at(info, 1),
                    HasPt = al_at(info, 2),
                    Preqs = al_at(info, 3),
                    HasRest = al_at(info, 4),
                    RestName = al_at(info, 5),
                    RestTy = al_at(info, 6),
                    After = al_cdr(al_cdr(al_cdr(F))),
                    case ((is_list(After) andalso After =/= []) andalso al_truthy(xal_arrow_sym_p(al_car(After)))) of
                        true ->
                            case (xal_proper_list_len(After) >= 3) of
                                true ->
                                    Rr = xal_split_ret_refinement_in(
                                        al_car(al_cdr(After)),
                                        Tmap2,
                                        Epset,
                                        xal_tparams_has_name_p(Tparams, "result")
                                    ),
                                    RetTy = al_car(Rr),
                                    RetPred = al_cdr(Rr),
                                    Rest1 = al_cdr(al_cdr(After)),
                                    Hascap = case (is_list(Rest1) andalso Rest1 =/= []) of
                                        true ->
                                            xal_cap_form_p(al_car(Rest1));
                                        false -> nil
                                    end,
                                    case (al_truthy(Hascap) andalso al_null(al_cdr(Rest1))) of
                                        true -> nil;
                                        false ->
                                            Cvec = case al_truthy(Hascap) of
                                                true -> xal_parse_fn_cap_spec_with(al_car(Rest1), Epset);
                                                false -> al_vec([pure, nil, ""])
                                            end,
                                            Bforms = case al_truthy(Hascap) of
                                                true -> al_cdr(Rest1);
                                                false -> Rest1
                                            end,
                                            Cinfo = xal_split_contracts_loop(Bforms, nil, nil, nil),
                                            Reqs = xal_append_fast(Preqs, al_at(Cinfo, 0)),
                                            Ens = case (RetPred =:= nil orelse RetPred =:= []) of
                                                true -> al_at(Cinfo, 1);
                                                false -> al_cons(RetPred, al_at(Cinfo, 1))
                                            end,
                                            al_vec([
                                                Fnm,
                                                Params,
                                                al_at(Cinfo, 3),
                                                Ptypes,
                                                RetTy,
                                                true,
                                                Reqs,
                                                Ens,
                                                al_at(Cinfo, 2),
                                                al_at(Cvec, 0),
                                                al_at(Cvec, 1),
                                                al_at(Cvec, 2),
                                                Tparams,
                                                Eparams,
                                                HasRest,
                                                RestName,
                                                RestTy
                                            ])
                                    end;
                                false -> nil
                            end;
                        false ->
                            Hascap_1 = case (is_list(After) andalso After =/= []) of
                                true ->
                                    xal_cap_form_p(al_car(After));
                                false -> nil
                            end,
                            case (al_truthy(Hascap_1) andalso al_null(al_cdr(After))) of
                                true -> nil;
                                false ->
                                    Cvec_1 = case al_truthy(Hascap_1) of
                                        true -> xal_parse_fn_cap_spec_with(al_car(After), Epset);
                                        false -> al_vec([pure, nil, ""])
                                    end,
                                    Bforms_1 = case al_truthy(Hascap_1) of
                                        true -> al_cdr(After);
                                        false -> After
                                    end,
                                    Cinfo_1 = xal_split_contracts_loop(Bforms_1, nil, nil, nil),
                                    Reqs_1 = xal_append_fast(Preqs, al_at(Cinfo_1, 0)),
                                    al_vec([
                                        Fnm,
                                        Params,
                                        al_at(Cinfo_1, 3),
                                        Ptypes,
                                        nil,
                                        HasPt,
                                        Reqs_1,
                                        al_at(Cinfo_1, 1),
                                        al_at(Cinfo_1, 2),
                                        al_at(Cvec_1, 0),
                                        al_at(Cvec_1, 1),
                                        al_at(Cvec_1, 2),
                                        Tparams,
                                        Eparams,
                                        HasRest,
                                        RestName,
                                        RestTy
                                    ])
                            end
                    end
                end]
            );
        false -> nil
    end.

%% Parses a def/defun form without a user-defined type map (builtin types only).
xal_parse_defun_form(F) ->
    xal_parse_defun_form_with(F, nil).

%% Ensures all generic type parameters on a struct/data declaration are valid and pairwise distinct.
xal_check_tparams_loop(Tps, Seen) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false ->
            Tp = al_car(Tps),
            case al_truthy(xal_tparam_sym_valid_p(Tp)) of
                true ->
                    Low = string:lowercase(al_str(Tp)),
                    case (not maps:is_key(Low, Seen)) of
                        true -> xal_check_tparams_loop(al_cdr(Tps), al_put(Seen, Low, true));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Validates a struct or data declaration name, rejecting nil, t, `_`, empty symbols, `!`-prefixed names, and reserved type names.
xal_type_decl_name_valid_p(Nm) ->
    case is_atom(Nm) of
        true ->
            case (not (Nm =:= nil orelse Nm =:= [])) of
                true ->
                    case (not (Nm =:= true)) of
                        true ->
                            case (not (Nm =:= '_')) of
                                true ->
                                    begin
                                        S = string:lowercase(al_str(Nm)),
                                        ((al_len(S) > 0) andalso
                                            (not (al_at(S, 0) =:= 33)) andalso
                                            (not al_truthy(xal_decl_reserved_type_name_p(Nm))))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Parses a struct or data header (`Name` or `(Name T1 !e ...)`) into `(vec name all-params tparams eparams)` or nil.
xal_parse_type_header(Hdr) ->
    case al_truthy(xal_type_decl_name_valid_p(Hdr)) of
        true -> al_vec([Hdr, nil, nil, nil]);
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xal_proper_list_p(Hdr)) andalso
            (xal_proper_list_len(Hdr) >= 2) andalso
            al_truthy(xal_type_decl_name_valid_p(al_car(Hdr)))) of
            true -> Te = xal_parse_defun_tparams_checked(al_cdr(Hdr), al_str(al_car(Hdr)), #{}, #{}, nil, nil),
            case al_truthy(al_car(Te)) of
                true -> al_vec([al_car(Hdr), al_cdr(Hdr), al_car(al_cdr(Te)), al_cdr(al_cdr(Te))]);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Pre-scans top-level struct/data forms to map each user type name to its generic param-kind entry.
% -spec xal_collect_type_names_loop(list(any()), xal_symanyumap()) -> xal_symanyumap().
xal_collect_type_names_loop(Forms, Tmap) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Tmap;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_truthy(xaln_tag_p(F, defstruct)) orelse
                    al_truthy(xaln_tag_p(F, struct)) orelse
                    al_truthy(xaln_tag_p(F, data))) andalso
                (xal_proper_list_len(F) >= 2)) of
                true ->
                    Hdr = xal_parse_type_header(al_car(al_cdr(F))),
                    case (not (Hdr =:= nil orelse Hdr =:= [])) of
                        true ->
                            xal_collect_type_names_loop(
                                al_cdr(Forms),
                                al_put(Tmap, al_at(Hdr, 0), xal_tmap_entry_from_params(al_at(Hdr, 1)))
                            );
                        false -> xal_collect_type_names_loop(al_cdr(Forms), Tmap)
                    end;
                false -> xal_collect_type_names_loop(al_cdr(Forms), Tmap)
            end
    end.

%% Normalizes both parenthesized `((x i64) (y i64))` and flat `(x i64) (y i64)` defstruct field lists.
xal_defstruct_raw_fields_with(R2, Tmap, Tparams) ->
    case (R2 =:= nil orelse R2 =:= []) of
        true -> nil;
        false -> case (al_null(al_cdr(R2)) andalso (al_null(al_car(R2)) orelse al_pairp(al_car(R2)))) of
            true -> F0 = al_car(R2),
            case (F0 =:= nil orelse F0 =:= []) of
                true -> nil;
                false -> case (is_atom(al_car(F0)) andalso
                    al_pairp(al_cdr(F0)) andalso
                    al_null(al_cdr(al_cdr(F0))) andalso
                    (al_truthy(xal_known_type_sym_p(al_car(al_cdr(F0)))) orelse
                        al_truthy(xal_sym_bang_p(al_car(al_cdr(F0)))) orelse
                        al_truthy(xal_reserved_type_name_p(al_car(al_cdr(F0)))) orelse
                        al_pairp(al_car(al_cdr(F0))) orelse
                        (is_atom(al_car(al_cdr(F0))) andalso
                            (xal_last_slash_loop(al_str(al_car(al_cdr(F0))), 0, -1) >= 0)) orelse
                        ((not (Tparams =:= nil orelse Tparams =:= [])) andalso
                            (not al_null(member(al_car(al_cdr(F0)), Tparams)))) orelse
                        ((not (Tmap =:= nil orelse Tmap =:= [])) andalso maps:is_key(al_car(al_cdr(F0)), Tmap)))) of
                    true -> [F0];
                    false -> F0
                end
            end;
            false -> R2
        end
    end.

%% Returns nil or (vec sname fields ftypes has-t tparams eparams all-params)
xal_parse_defstruct_form_with(F, Tmap) ->
    case ((is_list(F) andalso F =/= []) andalso
        (al_truthy(xaln_tag_p(F, defstruct)) orelse al_truthy(xaln_tag_p(F, struct))) andalso
        (xal_proper_list_len(F) >= 2)) of
        true ->
            Hdr = xal_parse_type_header(al_car(al_cdr(F))),
            case (Hdr =:= nil orelse Hdr =:= []) of
                true -> nil;
                false ->
                    Sn = al_at(Hdr, 0),
                    AllParams = al_at(Hdr, 1),
                    Tparams = al_at(Hdr, 2),
                    Eparams = al_at(Hdr, 3),
                    R2 = al_cdr(al_cdr(F)),
                    Raw = xal_defstruct_raw_fields_with(R2, Tmap, Tparams),
                    NtSr = xal_t21a_parse_nt_struct(Sn, Raw, Tparams, Eparams, AllParams),
                    case (not (NtSr =:= nil orelse NtSr =:= [])) of
                        true -> NtSr;
                        false ->
                            Pres = xal_parse_param_list(Raw),
                            case (al_null(al_car(Pres)) orelse (not al_null(al_at(al_cdr(Pres), 3)))) of
                                true -> nil;
                                false ->
                                    Info = al_cdr(Pres),
                                    HasT = case al_at(Info, 2) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            (not (AllParams =:= nil orelse AllParams =:= []))
                                    end,
                                    al_vec([Sn, al_at(Info, 0), al_at(Info, 1), HasT, Tparams, Eparams, AllParams])
                            end
                    end
            end;
        false -> nil
    end.

%% Parses a defstruct/struct declaration without an external user-type map.
xal_parse_defstruct_form(F) ->
    xal_parse_defstruct_form_with(F, nil).

%% Returns nil or (vec vname fields ftypes)
xal_parse_data_variant(V) ->
    case (is_atom(V) andalso (not (V =:= true))) of
        true -> al_vec([V, nil, nil]);
        false -> case ((is_list(V) andalso V =/= []) andalso
            al_truthy(xal_proper_list_p(V)) andalso
            is_atom(al_car(V))) of
            true -> Pres = xal_parse_param_list(al_cdr(V)),
            case (al_null(al_car(Pres)) orelse (not al_null(al_at(al_cdr(Pres), 3)))) of
                true -> nil;
                false ->
                    Info = al_cdr(Pres),
                    al_vec([al_car(V), al_at(Info, 0), al_at(Info, 1)])
            end;
            false -> nil
        end
    end.

%% Parses all variant clauses of a `data` ADT declaration into variant descriptor vectors.
xal_parse_data_variants_loop(Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Vr = xal_parse_data_variant(al_car(Vs)),
            case (Vr =:= nil orelse Vr =:= []) of
                true -> [nil];
                false -> xal_parse_data_variants_loop(al_cdr(Vs), al_cons(Vr, Acc))
            end
    end.

%% Returns nil or (vec tname variants tparams eparams all-params) where each variant is (vec vname fields ftypes)
xal_parse_data_form(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        al_truthy(xaln_tag_p(F, data)) andalso
        (xal_proper_list_len(F) >= 2)) of
        true ->
            Hdr = xal_parse_type_header(al_car(al_cdr(F))),
            case (Hdr =:= nil orelse Hdr =:= []) of
                true -> nil;
                false ->
                    xal_let_ok_nil(
                        (vres(xal_parse_data_variants_loop(al_cdr(al_cdr(F)), nil)))(),
                        [al_vec([al_at(Hdr, 0), vres, al_at(Hdr, 2), al_at(Hdr, 3), al_at(Hdr, 1)])]
                    )
            end;
        false -> nil
    end.

%% Finds the index of the final `/` byte in a module-qualified identifier string.
% -spec xal_last_slash_loop(string(), integer(), integer()) -> integer().
xal_last_slash_loop(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false ->
            xal_last_slash_loop(
                S,
                al_wrap((I + 1)),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Splits 'mod/name -> (cons "mod/" "name"), 'name -> (cons "" "name")
% -spec xal_mod_split_prefix(any()) -> xal_strpair().
xal_mod_split_prefix(Sym) ->
    S = al_str(Sym),
    Sl = xal_last_slash_loop(S, 0, -1),
    case (Sl < 0) of
        true -> al_cons("", S);
        false -> al_cons(al_sub(S, 0, al_wrap((Sl + 1))), al_sub(S, al_wrap((Sl + 1)), al_len(S)))
    end.

%% Interns a freshly sliced copy of a string as a permanent symbol safe across arena lifetimes.
% -spec xal_sym_perm(string()) -> atom().
xal_sym_perm(S) ->
    al_sym(al_sub(S, 0, al_len(S))).

%% Synthesizes the module-preserving constructor symbol `mod/make-Name` for a struct.
xal_struct_op_sym_make(Sn) ->
    Sp = xal_mod_split_prefix(Sn),
    xal_sym_perm((al_car(Sp) ++ "make-" ++ al_cdr(Sp))).

%% Synthesizes the module-preserving predicate symbol `mod/Name-p` for a struct.
xal_struct_op_sym_pred(Sn) ->
    Sp = xal_mod_split_prefix(Sn),
    xal_sym_perm((al_car(Sp) ++ al_cdr(Sp) ++ "-p")).

%% Synthesizes the module-preserving field accessor symbol `mod/Name-field` for a struct.
xal_struct_op_sym_get(Sn, Fn) ->
    Sp = xal_mod_split_prefix(Sn),
    xal_sym_perm((al_car(Sp) ++ al_cdr(Sp) ++ "-" ++ al_str(Fn))).

%% Synthesizes the module-preserving functional updater symbol `mod/Name-with-field` for a struct.
xal_struct_op_sym_set(Sn, Fn) ->
    Sp = xal_mod_split_prefix(Sn),
    xal_sym_perm((al_car(Sp) ++ al_cdr(Sp) ++ "-with-" ++ al_str(Fn))).

%% Registers all generated field getter and `-with-` setter symbols of a struct as allowed pure ops.
xal_allow_struct_fields(Sn, Fields, Allowed) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Allowed;
        false ->
            Fn = al_car(Fields),
            M1 = al_put(Allowed, xal_struct_op_sym_get(Sn, Fn), true),
            M2 = al_put(M1, xal_struct_op_sym_set(Sn, Fn), true),
            xal_allow_struct_fields(Sn, al_cdr(Fields), M2)
    end.

%% Registers all constructor symbols of a `data` declaration as allowed pure ops.
xal_allow_data_variants(Vs, Allowed) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Allowed;
        false -> xal_allow_data_variants(al_cdr(Vs), al_put(Allowed, al_at(al_car(Vs), 0), true))
    end.

%% Partitions top-level declarations into pure callable symbols (functions/structs/variants) and effectful fns.
xal_collect_allowed_ops_loop(Forms, Tmap, Allowed, Effects, Parsed) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([Allowed, Effects, lists:reverse(Parsed)]);
        false ->
            F = al_car(Forms),
            Drec = xal_parse_defun_form_with(F, Tmap),
            Srec = case (Drec =:= nil orelse Drec =:= []) of
                true -> xal_parse_defstruct_form_with(F, Tmap);
                false -> nil
            end,
            Darec = case ((Drec =:= nil orelse Drec =:= []) andalso (Srec =:= nil orelse Srec =:= [])) of
                true -> xal_parse_data_form(F);
                false -> nil
            end,
            case (not (Drec =:= nil orelse Drec =:= [])) of
                true -> Pitem = al_vec([defun, F, Drec]),
                case (al_at(Drec, 9) =:= effect) of
                    true ->
                        xal_collect_allowed_ops_loop(
                            al_cdr(Forms),
                            Tmap,
                            Allowed,
                            al_put(Effects, al_at(Drec, 0), al_at(Drec, 11)),
                            al_cons(Pitem, Parsed)
                        );
                    false ->
                        xal_collect_allowed_ops_loop(
                            al_cdr(Forms),
                            Tmap,
                            al_put(Allowed, al_at(Drec, 0), true),
                            Effects,
                            al_cons(Pitem, Parsed)
                        )
                end;
                false -> case (not (Srec =:= nil orelse Srec =:= [])) of
                    true -> Sn = al_at(Srec, 0),
                    M1 = al_put(Allowed, xal_struct_op_sym_make(Sn), true),
                    M2 = al_put(M1, xal_struct_op_sym_pred(Sn), true),
                    M3 = xal_allow_struct_fields(Sn, al_at(Srec, 1), M2),
                    xal_collect_allowed_ops_loop(
                        al_cdr(Forms),
                        Tmap,
                        M3,
                        Effects,
                        al_cons(al_vec([struct, F, Srec]), Parsed)
                    );
                    false -> case (not (Darec =:= nil orelse Darec =:= [])) of
                        true -> xal_collect_allowed_ops_loop(
                            al_cdr(Forms),
                            Tmap,
                            xal_allow_data_variants(al_at(Darec, 1), Allowed),
                            Effects,
                            al_cons(al_vec([data, F, Darec]), Parsed)
                        );
                        false -> case ((is_list(F) andalso F =/= []) andalso
                            al_truthy(xaln_tag_p(F, 'extern-c')) andalso
                            al_pairp(al_cdr(F)) andalso
                            is_atom(al_car(al_cdr(F)))) of
                            true -> xal_collect_allowed_ops_loop(
                                al_cdr(Forms),
                                Tmap,
                                Allowed,
                                al_put(Effects, al_car(al_cdr(F)), "!ffi"),
                                al_cons(al_vec([other, F, nil]), Parsed)
                            );
                            false -> xal_collect_allowed_ops_loop(
                                al_cdr(Forms),
                                Tmap,
                                Allowed,
                                Effects,
                                al_cons(al_vec([other, F, nil]), Parsed)
                            )
                        end
                    end
                end
            end
    end.

%% Populate the ADT variant-constructor map from already-parsed `'data` entries so purity checks recognize constructors without re-parsing.
% -spec xal_collect_vmap_from_parsed(list(any()), xal_symanyumap()) -> xal_symanyumap().
xal_collect_vmap_from_parsed(Parsed, Acc) ->
    case (Parsed =:= nil orelse Parsed =:= []) of
        true -> Acc;
        false ->
            It = al_car(Parsed),
            case (al_at(It, 0) =:= data) of
                true ->
                    Darec = al_at(It, 2),
                    xal_collect_vmap_from_parsed(
                        al_cdr(Parsed),
                        xal_reg_variants_loop(al_at(Darec, 0), al_at(Darec, 1), al_at(Darec, 2), Acc)
                    );
                false -> xal_collect_vmap_from_parsed(al_cdr(Parsed), Acc)
            end
    end.

%% Extends a type-arity map with generic type parameter symbols bound at arity 0.
xal_tmap_with_tparams(Tmap, Tps) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Tmap;
        false -> xal_tmap_with_tparams(al_put(Tmap, al_car(Tps), 0), al_cdr(Tps))
    end.

%% Validates a list of optional type expressions under declared effect vars with explicit `!` and `in-arg` control.
xal_check_opt_types_valid_eff_p(Tys, Tmap, Epset, AllowBang, InArg) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (al_null(al_car(Tys)) orelse
            al_truthy(xal_type_expr_p_with_eff(al_car(Tys), Tmap, Epset, AllowBang, InArg))) of
            true -> xal_check_opt_types_valid_eff_p(al_cdr(Tys), Tmap, Epset, AllowBang, InArg);
            false -> nil
        end
    end.

%% Validates a list of optional type expressions with explicit control over top-level `!` uniqueness annotations.
xal_check_opt_types_valid_with_p(Tys, Tmap, AllowBang) ->
    xal_check_opt_types_valid_eff_p(Tys, Tmap, nil, AllowBang, nil).

%% Validates a list of optional type expressions (nil entries are untyped and accepted; top-level `!` allowed).
xal_check_opt_types_valid_p(Tys, Tmap) ->
    xal_check_opt_types_valid_with_p(Tys, Tmap, true).

%% Validates all field type annotations across every variant of a parsed data declaration under declared effect vars (rejecting `!` fields).
xal_check_variants_types_valid_eff_p(Vs, Tmap, Epset) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case al_truthy(xal_check_opt_types_valid_eff_p(al_at(al_car(Vs), 2), Tmap, Epset, nil, nil)) of
            true -> xal_check_variants_types_valid_eff_p(al_cdr(Vs), Tmap, Epset);
            false -> nil
        end
    end.

%% Validates all field type annotations across every variant of a parsed data declaration (rejecting `!` fields).
xal_check_variants_types_valid_p(Vs, Tmap) ->
    xal_check_variants_types_valid_eff_p(Vs, Tmap, nil).

%% Collects all type parameters declared by generic structs and data types into tmap for defun signature validation.
xal_collect_all_tparams_tmap(Parsed, Tmap) ->
    case (Parsed =:= nil orelse Parsed =:= []) of
        true -> Tmap;
        false ->
            It = al_car(Parsed),
            Tag = al_at(It, 0),
            case (Tag =:= struct) of
                true -> xal_collect_all_tparams_tmap(al_cdr(Parsed), xal_tmap_with_tparams(Tmap, al_at(al_at(It, 2), 4)));
                false -> case (Tag =:= data) of
                    true -> xal_collect_all_tparams_tmap(al_cdr(Parsed), xal_tmap_with_tparams(Tmap, al_at(al_at(It, 2), 2)));
                    false -> xal_collect_all_tparams_tmap(al_cdr(Parsed), Tmap)
                end
            end
    end.

%% Builds an identity substitution map `{tp -> tp, "!e" -> !e}` so active generic type and effect parameters shadow globals.
xal_ta_id_subst(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false ->
            P = al_car(Tps),
            case al_truthy(xal_eff_var_sym_p(P)) of
                true -> xal_ta_id_subst(al_cdr(Tps), al_put(Acc, string:lowercase(al_str(P)), P));
                false -> xal_ta_id_subst(al_cdr(Tps), al_put(Acc, P, P))
            end
    end.

%% Zips alias type and effect parameters with expanded argument values into a substitution map.
xal_ta_bind_subst(Tps, Args, Acc) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Acc;
        false ->
            P = al_car(Tps),
            case al_truthy(xal_eff_var_sym_p(P)) of
                true -> xal_ta_bind_subst(al_cdr(Tps), al_cdr(Args), al_put(Acc, string:lowercase(al_str(P)), al_car(Args)));
                false -> xal_ta_bind_subst(al_cdr(Tps), al_cdr(Args), al_put(Acc, P, al_car(Args)))
            end
    end.

%% Substitutes effect variables across elements of a parenthesized effect list, flattening nested lists and dropping pure identities.
% local
xal_ta_subst_eff_list(Xs, Subst, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> lists:reverse(Acc)
            end;
        false ->
            Sv = xal_ta_subst_eff(al_car(Xs), Subst),
            case ((Sv =:= nil orelse Sv =:= []) orelse
                (is_atom(Sv) andalso (string:lowercase(al_str(Sv)) =:= "!pure"))) of
                true -> xal_ta_subst_eff_list(al_cdr(Xs), Subst, Acc);
                false -> case ((is_list(Sv) andalso Sv =/= []) andalso al_truthy(xal_proper_list_p(Sv))) of
                    true -> xal_ta_subst_eff_list(al_cdr(Xs), Subst, xal_rev_append(lists:reverse(Sv), Acc));
                    false -> xal_ta_subst_eff_list(al_cdr(Xs), Subst, al_cons(Sv, Acc))
                end
            end
    end.

%% Substitutes bound effect variables inside an effect specifier (`()`, `!pure`, `!cap`, `!e`, or `(!c1 !e ...)`).
% local
xal_ta_subst_eff(Eff, Subst) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> nil;
        false -> case is_atom(Eff) of
            true -> Low = string:lowercase(al_str(Eff)),
            case ((not (Subst =:= nil orelse Subst =:= [])) andalso maps:is_key(Low, Subst)) of
                true -> maps:get(Low, Subst, nil);
                false -> Eff
            end;
            false -> case ((is_list(Eff) andalso Eff =/= []) andalso al_truthy(xal_proper_list_p(Eff))) of
                true -> xal_ta_subst_eff_list(Eff, Subst, nil);
                false -> Eff
            end
        end
    end.

%% Charges the node count of a substituted type tree against the expansion budget, returning -1 on exhaustion.
xal_ta_charge_size(Stk, Budget) ->
    case (Budget < 0) of
        true -> -1;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Budget;
            false -> X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xal_ta_charge_size([al_car(X) | al_cons(al_cdr(X), Rem)], al_wrap((Budget - 1)));
                false -> xal_ta_charge_size(Rem, al_wrap((Budget - 1)))
            end
        end
    end.

%% Expands positional type and effect arguments according to a declaration's `'type`/`'eff` kind list under a shared budget.
% local
xal_ta_expand_app_args_budget(Args, Kinds, Taenv, Subst, Active, Depth, Budget, Acc) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Kinds =:= nil orelse Kinds =:= [])) of
        true -> [true | al_cons(lists:reverse(Acc), Budget)];
        false -> case (al_car(Kinds) =:= eff) of
            true -> Raw = al_car(Args),
            case (not al_truthy(xal_fn_eff_spec_shape_p(Raw))) of
                true -> al_cons(nil, ("Type error: invalid effect argument " ++ format_sexp(Raw)));
                false ->
                    Se = xal_ta_subst_eff(Raw, Subst),
                    B2 = xal_ta_charge_size([Se], Budget),
                    case (B2 < 0) of
                        true -> al_cons(nil, "Type error: type alias expansion limit exceeded");
                        false ->
                            xal_ta_expand_app_args_budget(
                                al_cdr(Args),
                                al_cdr(Kinds),
                                Taenv,
                                Subst,
                                Active,
                                Depth,
                                B2,
                                al_cons(Se, Acc)
                            )
                    end
            end;
            false -> xal_let_ok(
                (er(xal_ta_expand_type_budget(al_car(Args), Taenv, Subst, Active, Depth, Budget)))(),
                [xal_ta_expand_app_args_budget(
                    al_cdr(Args),
                    al_cdr(Kinds),
                    Taenv,
                    Subst,
                    Active,
                    Depth,
                    al_cdr(er),
                    al_cons(al_car(er), Acc)
                )]
            )
        end
    end.

%% Expands type aliases across a list of type expressions while threading the remaining expansion budget.
xal_ta_expand_type_list_budget(Xs, Amap, Subst, Active, Depth, Budget, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Budget)];
        false ->
            xal_let_ok(
                (er(xal_ta_expand_type_budget(al_car(Xs), Amap, Subst, Active, Depth, Budget)))(),
                [xal_ta_expand_type_list_budget(
                    al_cdr(Xs),
                    Amap,
                    Subst,
                    Active,
                    Depth,
                    al_cdr(er),
                    al_cons(al_car(er), Acc)
                )]
            )
    end.

%% Wraps a type in `(? ...)` while collapsing idempotent `(? (? T))` to `(? T)`.
xal_ta_make_opt(Inner) ->
    case ((is_list(Inner) andalso Inner =/= []) andalso
        al_truthy(xal_proper_list_p(Inner)) andalso
        is_atom(al_car(Inner)) andalso
        (string:lowercase(al_str(al_car(Inner))) =:= "?") andalso
        (xal_proper_list_len(al_cdr(Inner)) =:= 1)) of
        true -> Inner;
        false -> ['?', Inner]
    end.

%% Canonicalizes built-in primitive type synonym symbols (int/fixnum -> i64, string -> str, etc.) for union deduplication.
xal_canon_prim_sym(S) ->
    Low = string:lowercase(al_str(S)),
    case ((Low =:= "i64") orelse (Low =:= "fixnum")) of
        true -> i64;
        false -> case ((Low =:= "int") orelse (Low =:= "integer")) of
            true -> int;
            false -> case ((Low =:= "num") orelse (Low =:= "number")) of
                true -> num;
                false -> case ((Low =:= "f64") orelse (Low =:= "float")) of
                    true -> f64;
                    false -> case ((Low =:= "bool") orelse (Low =:= "boolean")) of
                        true -> bool;
                        false -> case ((Low =:= "str") orelse (Low =:= "string")) of
                            true -> str;
                            false -> case ((Low =:= "sym") orelse (Low =:= "symbol")) of
                                true -> sym;
                                false -> case ((Low =:= "vec") orelse (Low =:= "vector")) of
                                    true -> vec;
                                    false -> case ((Low =:= "fn") orelse (Low =:= "function")) of
                                        true -> fn;
                                        false -> case ((Low =:= "any") orelse (Low =:= "val")) of
                                            true -> any;
                                            false -> case (Low =:= "list") of
                                                true -> list;
                                                false -> case (Low =:= "pair") of
                                                    true -> pair;
                                                    false -> case (Low =:= "map") of
                                                        true -> map;
                                                        false -> case (Low =:= "pvec") of
                                                            true -> pvec;
                                                            false -> case (Low =:= "pid") of
                                                                true -> pid;
                                                                false -> case (Low =:= "tuple") of
                                                                    true -> tuple;
                                                                    false -> case (Low =:= "or") of
                                                                        true -> 'or';
                                                                        false -> case (Low =:= "?") of
                                                                            true -> '?';
                                                                            false -> case (Low =:= "i64-vec") of
                                                                                true -> 'i64-vec';
                                                                                false -> case (Low =:= "f64-vec") of
                                                                                    true -> 'f64-vec';
                                                                                    false -> case (Low =:= "f32-vec") of
                                                                                        true -> 'f32-vec';
                                                                                        false -> case (Low =:= "i32-vec") of
                                                                                            true -> 'i32-vec';
                                                                                            false -> case (Low =:= "u8-vec") of
                                                                                                true -> 'u8-vec';
                                                                                                false -> S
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

%% Recursively canonicalizes built-in primitive type synonyms across a list of type expressions.
xal_canon_prim_type_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_canon_prim_type_list(al_cdr(Xs), al_cons(xal_canon_prim_type_expr(al_car(Xs)), Acc))
    end.

%% Recursively canonicalizes primitive type synonyms inside a type expression for union member deduplication.
xal_canon_prim_type_expr(Ty) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (Ty =:= true)) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> xal_canon_prim_sym(Ty);
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xal_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty)))) of
                true -> Hd = al_car(Ty),
                Hs = string:lowercase(al_str(Hd)),
                N = xal_proper_list_len(Ty),
                case (Hs =:= "struct") of
                    true -> Ty;
                    false -> case (((Hs =:= "fn") orelse (Hs =:= "function")) andalso
                        ((N =:= 3) orelse (N =:= 4)) andalso
                        al_truthy(xal_proper_list_p(al_car(al_cdr(Ty))))) of
                        true -> Ps = xal_canon_prim_type_list(al_car(al_cdr(Ty)), nil),
                        Rt = xal_canon_prim_type_expr(al_nth(2, Ty)),
                        case (N =:= 4) of
                            true -> [fn, Ps, Rt, al_nth(3, Ty)];
                            false -> [fn, Ps, Rt]
                        end;
                        false -> al_cons(xal_canon_prim_sym(Hd), xal_canon_prim_type_list(al_cdr(Ty), nil))
                    end
                end;
                false -> Ty
            end
        end
    end.

%% Checks structural membership of a canonicalized type expression in a list.
xal_type_member_p(Ty, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (Ty =:= al_car(Xs)) of
            true -> true;
            false -> xal_type_member_p(Ty, al_cdr(Xs))
        end
    end.

%% Detects top-level `!unique` type forms (bare `!vec` or compound `(!vec T)` / `(!map K V)`) forbidden in unions.
xal_type_is_unique_p(Ty) ->
    case is_atom(Ty) of
        true -> case (not (Ty =:= nil orelse Ty =:= [])) of
            true ->
                case (not (Ty =:= true)) of true -> xal_sym_bang_p(Ty); false -> nil end;
            false -> nil
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
            true -> xal_sym_bang_p(al_car(Ty));
            false -> nil
        end
    end.

%% Flattens nested `(or ...)` and `(? T)`, rejects `!unique`/`t`/`_`/`(values ...)`, canonicalizes synonyms, and deduplicates members.
xal_ta_flatten_or(Xs, NonNilRev, HasNil) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true | al_cons(HasNil, lists:reverse(NonNilRev))];
        false ->
            M = al_car(Xs),
            case (M =:= nil orelse M =:= []) of
                true -> xal_ta_flatten_or(al_cdr(Xs), NonNilRev, true);
                false -> case ((M =:= true) orelse (M =:= '_')) of
                    true -> al_cons(nil, ("Type error: invalid member " ++ al_str(M) ++ " in union type or"));
                    false -> case al_truthy(xal_type_is_unique_p(M)) of
                        true -> al_cons(nil, ("Type error: unique '!' type is not allowed inside (or ...) union: " ++ format_sexp(M)));
                        false -> case ((is_list(M) andalso M =/= []) andalso
                            al_truthy(xal_proper_list_p(M)) andalso
                            is_atom(al_car(M)) andalso
                            (not al_null(al_car(M))) andalso
                            (not al_truthy(xal_sym_bang_p(al_car(M)))) andalso
                            (string:lowercase(al_str(al_car(M))) =:= "values")) of
                            true -> al_cons(nil, "Type error: (values ...) is not allowed inside (or ...) union");
                            false -> case ((is_list(M) andalso M =/= []) andalso
                                al_truthy(xal_proper_list_p(M)) andalso
                                is_atom(al_car(M)) andalso
                                (not al_null(al_car(M))) andalso
                                (not al_truthy(xal_sym_bang_p(al_car(M)))) andalso
                                (string:lowercase(al_str(al_car(M))) =:= "or")) of
                                true -> xal_ta_flatten_or(xal_append_fast(al_cdr(M), al_cdr(Xs)), NonNilRev, HasNil);
                                false -> case ((is_list(M) andalso M =/= []) andalso
                                    al_truthy(xal_proper_list_p(M)) andalso
                                    (xal_proper_list_len(M) =:= 2) andalso
                                    is_atom(al_car(M)) andalso
                                    (not al_null(al_car(M))) andalso
                                    (not al_truthy(xal_sym_bang_p(al_car(M)))) andalso
                                    (string:lowercase(al_str(al_car(M))) =:= "?")) of
                                    true -> xal_ta_flatten_or(al_cons(al_car(al_cdr(M)), al_cdr(Xs)), NonNilRev, true);
                                    false -> Cm = xal_canon_prim_type_expr(M),
                                    case al_truthy(xal_type_member_p(Cm, NonNilRev)) of
                                        true -> xal_ta_flatten_or(al_cdr(Xs), NonNilRev, HasNil);
                                        false -> xal_ta_flatten_or(al_cdr(Xs), al_cons(Cm, NonNilRev), HasNil)
                                    end
                                end
                            end
                        end
                    end
                end
            end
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

