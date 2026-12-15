% [Alien pure view (erlang) | 178 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_lit_nil/1, xar_lit_true/1, xar_lit_false/1, xar_render_int_lit/2, xar_bool_head_p/1, xar_static_bool_p/2, xar_truthy_call/2, xar_not_str/2, xar_cond_op/2, xar_render_cond_list/5, xar_cmp_head_p/1, xar_wrap_al_bool/2, xar_raw_bool_call_p/2, xar_py_num_eq_chain/2, xar_render_raw_bool_call/6, xar_render_cond/4, xar_atom_expr_p/1, xar_all_static_bool_p/2, xar_fmt_cond_expr/4, xar_render_andor/5, xar_fx_wrap/1, xar_fx_wrap_op_p/1, xar_helper_names/0, xar_helpers_used_loop/3, xar_prelude_py/1, xar_prelude_js/2, xar_prelude_rust/1, xar_drop_name/2, xar_render_prelude/2, xar_wrap_recv/1, xar_f64_lit/2, xar_num_lit/2, xar_finite_f64_p/1, xar_render_quote_list/3, xar_fold_cons_pair/2, xar_render_quote/2, xar_render_qq_list/7, xar_render_qq/5, xar_render_expr_list/5, xar_infix_op/2, xar_render_infix/5, xar_render_helper_fold/3, xar_render_infix_raw/5, xar_render_cond_expr_loop/4, xar_render_progn_expr/4, xar_py_bind_unique/4, xar_py_let_expr_prep/6, xar_py_fmt_iife_lambda/3, xar_py_let_expr/4, xar_py_letstar_expr/4, xar_py_mvlet_expr/5, xar_case_default_p/1, xar_case_keys/1, xar_py_case_key_cond/3, xar_py_case_key_checks/4, xar_py_case_expr_loop/4, xar_fmt_untyped_params/4, xar_fmt_ts_lambda_params/4, xar_fmt_rust_lambda_params/4, xar_render_lambda_expr/5, xar_render_compound_expr/4, xar_render_map_pairs/3, xar_render_map_expr/4, xar_wrap_rust_box_args/3, xar_special_head_p/1, xar_thread_bad_head_p/1, xar_thread_step_ok_p/1, xar_thread_used_loop/2, xar_thread_fresh/3, xar_thread_apply_step/2, xar_desugar_thread_steps/6, xar_desugar_thread/2, xar_py_float_vals/3, xar_render_builtin_expr/4, xar_varfn_fixed_k/3, xar_rust_pack_args_loop/3, xar_rust_pack_args/2, xar_varfn_call_k/4, xar_resolve_adt_var_bare/3, xar_adt_var_qual_p/4, xar_resolve_adt_var/3, xar_adt_ctor_head_p/3, xar_adt_zero_field_in_p/3, xar_stbl_resolve_key/3, xar_stbl_has_in_p/3, xar_stbl_get_fields_in/3, xar_stbl_get_field_tys_in/3, xar_render_expr/4, xar_pjtr_m_pat_struct_in/7, xar_pat_expr_cond_in/4, xar_pat_collect_binds_in/6, xar_pat_collect_list_binds_in/6, xar_pat_collect_vec_binds_in/7, xar_pat_collect_struct_binds_in/7, xar_pat_bind_vars_in/4, xar_pats_bind_vars_in/4, xar_map_same_keys_loop/2, xar_map_same_keys_p/2, xar_or_same_vars_loop/4, xar_or_same_vars_in_p/3, xar_shared_add_vars/3, xar_pat_has_or_binds_in_p/3, xar_pats_has_or_binds_in_p/3, xar_pat_cart_prepend_one/3, xar_pat_cart_prepend/3, xar_pat_expand_args/3, xar_pat_wrap_head/3, xar_pat_expand_or_list/4, xar_pat_expand_ors_in/3, xar_or_plain_clauses/3, xar_negate_cond_list/3, xar_prepend_prev_negs/3, xar_split_match_clause/1, xar_split_recv_clauses/2, xar_pat_is_adt_in_p/3, xar_pats_any_adt_in_p/3, xar_match_adt_in_p/3, xar_py_wrap_pat_guard/4, xar_py_match_expr_or_alts/9, xar_py_match_expr_loop/5, xar_py_recv_match_expr/3, xar_py_wrap_pat_binds/4, xar_py_pat_binds_prep/4, xar_py_pat_is_var_in_p/3, xar_py_cons_flatten/4, xar_py_pat_can_match_in_p/4, xar_py_pats_can_match_in_p/4, xar_py_pats_can_match_or_in_p/4, xar_py_pats_no_quote_p/1, xar_py_match_all_ok_loop/4, xar_py_match_all_ok_in_p/3, xar_py_fresh_temp/2, xar_str_list_has_p/2, xar_py_star_norm_lines/3, xar_py_star_guard_args/2, xar_py_compile_pat_in/7, xar_py_compile_pat_list_in/8, xar_py_compile_pat/5, xar_render_py_match_clauses/7, xar_rust_and_parts/1, xar_rust_keep_nontrivial/2, xar_emit_pat_binds/5, xar_collect_guard_bind_parts/5, xar_render_guard_with_binds/5, xar_if_pat_cond/6, xar_render_if_match_or_guarded/14, xar_fmt_if_hdr/4, xar_render_js_ret_match_clauses/8, xar_render_if_match_clauses/10, xar_rust_pat_ok_in_p/4, xar_rust_pats_ok_in_p/4, xar_rust_match_all_ok_in_p/3, xar_rust_compile_pat_in/4, xar_rust_struct_pat_items/7, xar_rust_compile_struct_pat/7, xar_rust_compile_pat_list_in/5, xar_rust_compile_pat/3, xar_render_rust_match_clauses/8]).

%% Return true when `x` equals any of the given string literals (evaluating `x` once).
% @macro
xar_pjtr_m_str_in(X, Strs) ->
    Go = fun(Self, V, Xs, Acc) -> case (Xs =:= nil orelse Xs =:= []) of
            true -> lists:reverse(Acc);
            false -> Self(Self, V, al_cdr(Xs), al_cons([equal, V, al_car(Xs)], Acc))
        end end,
    ['let', [['x#', X]], (['or'] ++ Go(Go, 'x#', Strs, nil))].

%% Dispatch string `x` against `((s1 s2 ...) body...)`, `(s body...)`, or `(else body...)` clauses.
% @macro
xar_pjtr_m_str_case(X, Clauses) ->
    MkTest = fun(Self, V, Ks, Acc) -> case (Ks =:= nil orelse Ks =:= []) of
            true ->
                Rs = lists:reverse(Acc),
                case al_null(al_cdr(Rs)) of
                    true -> al_car(Rs);
                    false -> (['or'] ++ Rs)
                end;
            false -> Self(Self, V, al_cdr(Ks), al_cons([equal, V, al_car(Ks)], Acc))
        end end,
    Go = fun(Self_1, V_1, Cls, Acc_1) -> case (Cls =:= nil orelse Cls =:= []) of
            true -> lists:reverse(Acc_1);
            false ->
                Cl = al_car(Cls),
                K = al_car(Cl),
                Body = al_cdr(Cl),
                Tst = case (K =:= 'else') of
                    true -> true;
                    false -> case (is_list(K) andalso K =/= []) of
                        true -> MkTest(MkTest, V_1, K, nil);
                        false -> [equal, V_1, K]
                    end
                end,
                Self_1(Self_1, V_1, al_cdr(Cls), al_cons(([Tst] ++ Body), Acc_1))
        end end,
    ['let', [['x#', X]], (['cond'] ++ Go(Go, 'x#', Clauses, nil))].

%% Concatenate prelude snippets for each `(key code-expr)` whose `key` is present in `used`.
% @macro
xar_pjtr_m_prelude(Used, Pairs) ->
    Go = fun(Self, U, Ps, Acc) -> case (Ps =:= nil orelse Ps =:= []) of
            true -> lists:reverse(Acc);
            false ->
                P = al_car(Ps),
                Self(Self, U, al_cdr(Ps), al_cons(['if', [has, U, al_car(P)], al_car(al_cdr(P)), ""], Acc))
        end end,
    ['let', [['u#', Used]], ([cat] ++ Go(Go, 'u#', Pairs, nil))].

%% Render Alien `nil` as `null` in JS/TS and `None` in Python/Rust.
xar_lit_nil(Lang) ->
    case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
        true -> "null";
        false -> "None"
    end.

%% Render Alien `t` as `True` in Python and `true` in JS/TS/Rust.
xar_lit_true(Lang) ->
    case (Lang =:= "py") of
        true -> "True";
        false -> "true"
    end.

%% Render boolean false as `False` in Python and `false` in JS/TS/Rust.
xar_lit_false(Lang) ->
    case (Lang =:= "py") of
        true -> "False";
        false -> "false"
    end.

%% Integer literal: exact in every target.  In JS/TS every Alien integer is a BigInt (`123n`) so arithmetic
%% never silently loses precision; in Rust a literal beyond i64 is an `i128` literal and one beyond i128 is a
%% `compile_error!`, so a too-wide literal never compiles to a wrong value.
xar_render_int_lit(Q, Lang) ->
    case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
        true -> (al_str(Q) ++ "n");
        false -> case (Lang =:= "rust") of
            true -> case ((Q > 170141183460469231731687303715884105727) orelse
                (Q < -170141183460469231731687303715884105728)) of
                true -> ("compile_error!(\"Alien integer literal " ++ al_str(Q) ++ " exceeds the Rust view's i128 range\")");
                false -> case ((Q > 9223372036854775807) orelse (Q < -9223372036854775808)) of
                    true -> (al_str(Q) ++ "i128");
                    false -> al_str(Q)
                end
            end;
            false -> al_str(Q)
        end
    end.

%% Identify Alien primitive heads guaranteed to yield booleans (`t`/`nil`) so `and`/`or` rendering can emit native boolean operators safely.
xar_bool_head_p(Hn) ->
    xar_pjtr_m_str_in(
        Hn,
        ["<", "<=", ">", ">=", "=", "fx<", "fx<=", "fx>", "fx>=", "fx=", "f64<", "f64>", "f64<=", "f64>=", "f64=", "f64p", "f64-vecp", "f32-vecp", "eq", "equal", "null", "not", "numberp", "pairp", "symbolp", "stringp", "vecp", "mapp", "map-has", "has", "i64-vecp", "i32-vecp", "u8-vecp"]
    ).

%% True when EXPR statically yields t/nil only (so host truthiness is faithful).
xar_static_bool_p(Expr, Env) ->
    case (Expr =:= true) of
        true -> al_null(maps:get("t", xar_env_rmap(Env), nil));
        false -> case (not (is_list(Expr) andalso Expr =/= [])) of
            true -> nil;
            false -> case (not is_atom(al_car(Expr))) of
                true -> nil;
                false -> Hn = al_str(al_car(Expr)),
                case (not al_null(maps:get(Hn, xar_env_rmap(Env), nil))) of
                    true -> nil;
                    false -> case al_truthy(xar_str_eq2(Hn, "and", "or")) of
                        true -> case al_truthy(xar_proper_list_p(al_cdr(Expr))) of
                            true ->
                                xar_all_static_bool_p(al_cdr(Expr), Env);
                            false -> nil
                        end;
                        false -> xar_bool_head_p(Hn)
                    end
                end
            end
        end
    end.

%% Wrap a rendered expression in `al_truthy(...)` to enforce Alien truthiness (only `nil` is false;
%% `0`, `""`, `[]` are truthy). Rust takes it by reference so the operand stays usable afterwards.
xar_truthy_call(S, Lang) ->
    case (Lang =:= "rust") of
        true -> ("al_truthy(&(" ++ S ++ "))");
        false -> ("al_truthy(" ++ S ++ ")")
    end.

%% Negate a rendered boolean condition using Python `not` or JS/TS/Rust `!`.
xar_not_str(S, Lang) ->
    case (Lang =:= "py") of
        true -> ("(not " ++ S ++ ")");
        false -> ("(!" ++ xar_wrap_recv(S) ++ ")")
    end.

%% Map logical `and`/`or` to `and`/`or` in Python and `&&`/`||` in JS/TS/Rust.
xar_cond_op(Hn, Lang) ->
    case (Hn =:= "and") of
        true -> case (Lang =:= "py") of
            true -> "and";
            false -> "&&"
        end;
        false -> case (Lang =:= "py") of
            true -> "or";
            false -> "||"
        end
    end.

%% Render a list of operand expressions as host boolean conditions for short-circuit `and`/`or`.
xar_render_cond_list(Xs, Env, Stbl, Lang, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_render_cond_list(
                al_cdr(Xs),
                Env,
                Stbl,
                Lang,
                al_cons(xar_render_cond(al_car(Xs), Env, Stbl, Lang), Acc)
            )
    end.

%% Return true when `hn` is a numeric/fixnum/f64 comparison operator.
xar_cmp_head_p(Hn) ->
    xar_pjtr_m_str_in(
        Hn,
        ["=", "fx=", "f64=", "<", "fx<", "f64<", "<=", "fx<=", "f64<=", ">", "fx>", "f64>", ">=", "fx>=", "f64>="]
    ).

%% Wrap a native boolean expression in `al_bool(...)` for Python/JS/TS so Alien predicates yield `True`/`None` or `true`/`null`.
xar_wrap_al_bool(S, Lang) ->
    case ((Lang =:= "py") orelse al_truthy(xar_str_eq2(Lang, "js", "ts"))) of
        true -> ("al_bool(" ++ S ++ ")");
        false -> S
    end.

%% Return true when `(hn ...)` with arity `n` renders directly as a host boolean expression.
xar_raw_bool_call_p(Hn, N) ->
    case case al_truthy(xar_str_eq2(Hn, "not", "null")) of true -> (N =:= 1); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case al_truthy(xar_str_eq2(Hn, "map-has", "has")) of true -> (N =:= 2); false -> nil end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case case al_truthy(xar_pjtr_m_str_in(Hn, ["i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"])) of
                        true ->
                            (N =:= 1);
                        false -> nil
                    end of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case al_truthy(xar_cmp_head_p(Hn)) of true -> (N >= 2); false -> nil end
                    end
            end
    end.

xar_py_num_eq_chain(Vals, Acc) ->
    case ((Vals =:= nil orelse Vals =:= []) orelse al_null(al_cdr(Vals))) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "True";
                false -> case al_null(al_cdr(Acc)) of
                    true -> al_car(Acc);
                    false -> ("(" ++ string_join(lists:reverse(Acc), " and ") ++ ")")
                end
            end;
        false ->
            xar_py_num_eq_chain(
                al_cdr(Vals),
                al_cons(("al_num_eq(" ++ al_car(Vals) ++ ", " ++ al_car(al_cdr(Vals)) ++ ")"), Acc)
            )
    end.

%% Render host-boolean primitive calls without al_bool(...) wrapper (returns nil if not such a call).
%% Used directly in condition position (xar-render-cond) and wrapped with al_bool(...) in value position
%% for py/js/ts so predicates return True/None (py) or true/null (js/ts) instead of False/false.
xar_render_raw_bool_call(Hn, Args, N, Env, Stbl, Lang) ->
    case ((Hn =:= "not") andalso (N =:= 1)) of
        true -> xar_not_str(xar_render_cond(al_car(Args), Env, Stbl, Lang), Lang);
        false -> case ((Hn =:= "null") andalso (N =:= 1)) of
            true -> A0 = xar_render_expr(al_car(Args), Env, Stbl, Lang),
            case (Lang =:= "py") of
                true -> ("(" ++ A0 ++ " is None)");
                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                    true -> ("(" ++ A0 ++ " === null)");
                    false -> (xar_wrap_recv(A0) ++ ".is_none()")
                end
            end;
            false -> case (al_truthy(xar_str_eq2(Hn, "map-has", "has")) andalso (N =:= 2)) of
                true -> M = xar_render_expr(al_car(Args), Env, Stbl, Lang),
                K = xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang),
                case (Lang =:= "py") of
                    true -> ("(" ++ K ++ " in " ++ M ++ ")");
                    false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                        true -> (xar_wrap_recv(M) ++ ".has(" ++ K ++ ")");
                        false -> (xar_wrap_recv(M) ++ ".contains_key(" ++ K ++ ")")
                    end
                end;
                false -> case (((Hn =:= "i64-vecp") orelse
                        (Hn =:= "f64-vecp") orelse
                        (Hn =:= "f32-vecp") orelse
                        (Hn =:= "i32-vecp") orelse
                        (Hn =:= "u8-vecp")) andalso
                    (N =:= 1)) of
                    true -> V = xar_render_expr(al_car(Args), Env, Stbl, Lang),
                    JsCtor = case (Hn =:= "f64-vecp") of
                        true -> "Float64Array";
                        false -> case (Hn =:= "f32-vecp") of
                            true -> "Float32Array";
                            false -> case (Hn =:= "i32-vecp") of
                                true -> "Int32Array";
                                false -> case (Hn =:= "u8-vecp") of
                                    true -> "Uint8Array";
                                    false -> nil
                                end
                            end
                        end
                    end,
                    case (Lang =:= "py") of
                        true -> ("isinstance(" ++ V ++ ", list)");
                        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                            true -> case (JsCtor =:= nil orelse JsCtor =:= []) of
                                true -> ("Array.isArray(" ++ V ++ ")");
                                false -> ("(" ++ V ++ " instanceof " ++ JsCtor ++ ")")
                            end;
                            false -> (xar_sanitize_ident(Hn, "rust", xar_env_kw(Env)) ++ "(" ++ V ++ ")")
                        end
                    end;
                    false -> case (((Hn =:= "=") orelse (Hn =:= "fx=") orelse (Hn =:= "f64=")) andalso
                        (N >= 2) andalso
                        (Lang =:= "py")) of
                        true -> xar_py_num_eq_chain(xar_render_expr_list(Args, Env, Stbl, Lang, nil), nil);
                        false -> case (al_truthy(xar_cmp_head_p(Hn)) andalso (N >= 2)) of
                            true -> xar_render_infix_raw(Hn, Args, Env, Stbl, Lang);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Render EXPR as a host-language boolean condition with Alien truthiness.
xar_render_cond(Expr, Env, Stbl, Lang) ->
    Hn = case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
        true -> al_str(al_car(Expr));
        false -> ""
    end,
    Local = (not al_null(maps:get(Hn, xar_env_rmap(Env), nil))),
    Args = case (is_list(Expr) andalso Expr =/= []) of
        true -> al_cdr(Expr);
        false -> nil
    end,
    N = xar_proper_list_len(Args),
    case al_truthy(xar_t18_predicate_p(Expr)) of
        true -> xar_t18_expr(Expr, Env, Stbl, Lang);
        false -> case ((not al_truthy(Local)) andalso (Hn =:= "not") andalso (N =:= 1)) of
            true -> xar_not_str(xar_render_cond(al_car(Args), Env, Stbl, Lang), Lang);
            false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N >= 2)) of
                true -> xar_fmt_bin_chain(
                    xar_render_cond_list(Args, Env, Stbl, Lang, nil),
                    xar_cond_op(Hn, Lang),
                    xar_lang_unit(Lang),
                    96
                );
                false -> Rb = case ((not al_truthy(Local)) andalso
                    (is_list(Expr) andalso Expr =/= []) andalso
                    is_atom(al_car(Expr))) of
                    true -> xar_render_raw_bool_call(Hn, Args, N, Env, Stbl, Lang);
                    false -> nil
                end,
                case (not (Rb =:= nil orelse Rb =:= [])) of
                    true -> Rb;
                    false ->
                        S = xar_render_expr(Expr, Env, Stbl, Lang),
                        case al_truthy(xar_static_bool_p(Expr, Env)) of
                            true -> S;
                            false -> xar_truthy_call(S, Lang)
                        end
                end
            end
        end
    end.

%% Return true for side-effect-free atomic expressions safe to duplicate in a conditional `or`
%% expression.
xar_atom_expr_p(E) ->
    (is_atom(E) orelse
        is_number(E) orelse
        is_float(E) orelse
        is_list(E) orelse
        (E =:= nil orelse E =:= []) orelse
        (E =:= true)).

%% Check whether every operand of an `and`/`or` chain statically produces only `t`/`nil`.
xar_all_static_bool_p(Xs, Env) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xar_static_bool_p(al_car(Xs), Env)) of
            true -> xar_all_static_bool_p(al_cdr(Xs), Env);
            false -> nil
        end
    end.

%% Format a single-branch conditional expression inline when short, or across indented lines when long or multi-line.
% -spec xar_fmt_cond_expr(string(), string(), string(), string()) -> string().
xar_fmt_cond_expr(Fc, Thn, Els, Lang) ->
    U = xar_lang_unit(Lang),
    Inline = xar_lang_case(
        Lang,
        ("(" ++ Thn ++ " if " ++ Fc ++ " else " ++ Els ++ ")"),
        ("(" ++ Fc ++ " ? " ++ Thn ++ " : " ++ Els ++ ")"),
        ("(if " ++ Fc ++ " { " ++ Thn ++ " } else { " ++ Els ++ " })")
    ),
    case ((al_len(Inline) =< 96) andalso (string_find(Inline, "\n", 0) < 0)) of
        true -> Inline;
        false ->
            xar_lang_case(
                Lang,
                ("(\n" ++ U ++ xar_indent_cont(Thn, U) ++ "\n" ++ U ++ "if " ++ xar_indent_cont(Fc, U) ++ "\n" ++ U ++ "else " ++ xar_indent_cont(Els, U) ++ "\n)"),
                ("(\n" ++ U ++ xar_indent_cont(Fc, U) ++ "\n" ++ U ++ U ++ "? " ++ xar_indent_cont(Thn, (U ++ U)) ++ "\n" ++ U ++ U ++ ": " ++ xar_indent_cont(Els, (U ++ U)) ++ "\n)"),
                ("if " ++ xar_indent_cont(Fc, U) ++ " {\n" ++ U ++ xar_indent_cont(Thn, U) ++ "\n} else {\n" ++ U ++ xar_indent_cont(Els, U) ++ "\n}")
            )
    end.

%% Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
% local
% -spec xar_andor_bool_tail_start(any(), any(), integer(), integer()) -> integer().
xar_andor_bool_tail_start(Xs, Env, Idx, LastNb) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_wrap((LastNb + 1));
        false ->
            Nxt = case al_truthy(xar_static_bool_p(al_car(Xs), Env)) of
                true -> LastNb;
                false -> Idx
            end,
            xar_andor_bool_tail_start(al_cdr(Xs), Env, al_wrap((Idx + 1)), Nxt)
    end.

%% Tail-recursively collect `and`/`or` wrapper frames left-to-right and assemble them in O(N).
% local
% -spec xar_render_andor_collect(any(), any(), any(), any(), any(), integer(), integer(), any()) -> string().
xar_render_andor_collect(Hn, Args, Env, Stbl, Lang, Idx, BtStart, Frames) ->
    First = al_car(Args),
    Rest = al_cdr(Args),
    case (not (is_list(Rest) andalso Rest =/= [])) of
        true -> xar_andor_chain(Frames, xar_render_expr(First, Env, Stbl, Lang), Lang);
        false ->
            FirstBool = xar_static_bool_p(First, Env),
            Fr = case (Idx >= BtStart) of
                true -> al_vec([bool, xar_render_expr(First, Env, Stbl, Lang), xar_cond_op(Hn, Lang)]);
                false -> case (al_truthy(FirstBool) andalso (Hn =:= "and")) of
                    true -> al_vec(['and', xar_render_cond(First, Env, Stbl, Lang), xar_lit_nil(Lang)]);
                    false -> case (al_truthy(FirstBool) andalso (Hn =:= "or")) of
                        true -> al_vec(['or-cond', xar_render_cond(First, Env, Stbl, Lang), xar_lit_true(Lang)]);
                        false -> case (Hn =:= "and") of
                            true -> al_vec(['and', xar_truthy_call(xar_render_expr(First, Env, Stbl, Lang), Lang), xar_lit_nil(Lang)]);
                            false -> case al_truthy(xar_atom_expr_p(First)) of
                                true -> Fs = xar_render_expr(First, Env, Stbl, Lang),
                                al_vec(['or-cond', xar_truthy_call(Fs, Lang), Fs]);
                                false -> al_vec([
                                    'or-fn',
                                    xar_render_expr(First, Env, Stbl, Lang),
                                    xar_lang_case(Lang, "lambda: ", "() => ", "|| ")
                                ])
                            end
                        end
                    end
                end
            end,
            xar_render_andor_collect(
                Hn,
                Rest,
                Env,
                Stbl,
                Lang,
                al_wrap((Idx + 1)),
                BtStart,
                al_cons(Fr, Frames)
            )
    end.

%% Render Alien `and`/`or` forms preserving short-circuiting and value-returning semantics for 0, 1, and multi-argument calls.
xar_render_andor(Hn, Args, Env, Stbl, Lang) ->
    Fargs = xar_flatten_andor_args(Hn, Args, Env),
    case (not (is_list(Fargs) andalso Fargs =/= [])) of
        true -> case (Hn =:= "and") of
            true -> xar_lit_true(Lang);
            false -> xar_lit_nil(Lang)
        end;
        false -> case (not al_pairp(al_cdr(Fargs))) of
            true -> xar_render_expr(al_car(Fargs), Env, Stbl, Lang);
            false -> xar_render_andor_collect(
                Hn,
                Fargs,
                Env,
                Stbl,
                Lang,
                0,
                xar_andor_bool_tail_start(Fargs, Env, 0, -1),
                nil
            )
        end
    end.

%% Wrap a rendered integer expression to the 61-bit fixnum range.
xar_fx_wrap(S) ->
    ("al_wrap(" ++ S ++ ")").

%% Identify fixnum arithmetic/shift ops (`fx+`, `fx-`, `fx*`, `fx/`, `fxshl`) whose result must wrap
%% to signed 61-bit range.
xar_fx_wrap_op_p(Hn) ->
    xar_pjtr_m_str_in(Hn, ["fx+", "fx-", "fx*", "fx/", "fxshl"]).

%% Master list of `al_*` semantics helpers and `sym` whose calls trigger conditional prelude emission
%% and identifier reservation.
xar_helper_names() ->
    [
        "al_truthy",
        "al_bool",
        "al_num_eq",
        "al_or",
        "al_eq",
        "al_equal",
        "al_at",
        "al_vec_ref",
        "al_map_get_or",
        "al_map_fold",
        "al_vec_get_or",
        "al_list_head_or",
        "al_f64_fma",
        "al_f32_fma",
        "al_f64_floor",
        "al_f64_ceil",
        "al_f64_trunc",
        "al_f16_widen",
        "al_f16_narrow",
        "al_soft_fma",
        "al_round_f32",
        "al_div",
        "al_mod",
        "al_wrap",
        "al_len",
        "al_sub",
        "al_bytes",
        "al_int",
        "al_idx",
        "al_str",
        "sym",
        "raise_err"
    ].

%% Scan rendered output for `<helper>(` occurrences to emit only the prelude helpers actually
%% referenced.
xar_helpers_used_loop(Hs, Body, Acc) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_helpers_used_loop(
                al_cdr(Hs),
                Body,
                case al_truthy(xar_str_contains_p(Body, (al_car(Hs) ++ "("))) of
                    true -> al_cons(al_car(Hs), Acc);
                    false -> Acc
                end
            )
    end.

%% Emit Python implementations of the referenced `al_*` and `sym` helpers preserving Alien truthiness,
%% byte strings, and 61-bit wrap.
xar_prelude_py(Used) ->
    xar_pjtr_m_prelude(
        Used,
        [("sym")(("class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)\n" ++ "    __slots__ = (\"name\",)\n" ++ "    def __init__(self, name): self.name = name\n" ++ "    def __repr__(self): return self.name\n" ++ "_al_syms = {}\n" ++ "def sym(s): return _al_syms.setdefault(s, _AlSym(s))\n")), ("raise_err")("class AlienError(RuntimeError): pass\ndef raise_err(message): raise AlienError(message)\n"), ("al_truthy")("def al_truthy(x): return x is not None and x is not False  # only nil is false (0, \"\", [] are true)\n"), ("al_bool")("def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)\n"), ("al_num_eq")("def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)\n"), ("al_or")("def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand\n"), ("al_eq")(("def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None\n" ++ "    if a is b: return True\n" ++ "    if (a is None or a is False) and (b is None or b is False): return True\n" ++ "    return True if (type(a) is int and type(b) is int and a == b) else None\n")), ("al_equal")(("def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None\n" ++ "    if (a is None or a is False) and (b is None or b is False): return True\n" ++ "    if type(a) is not type(b): return None\n" ++ "    if type(a) is float: return True if a == b else None\n" ++ "    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None\n" ++ "    if isinstance(a, dict):\n" ++ "        if len(a) != len(b): return None\n" ++ "        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}\n" ++ "        for k, v in a.items():\n" ++ "            hit = bm.get((type(k), k))\n" ++ "            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None\n" ++ "        return True\n" ++ "    if hasattr(a, \"__dataclass_fields__\"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None\n" ++ "    return True if (a is b or a == b) else None\n")), ("al_div")(("def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error\n" ++ "    if type(a) is int and type(b) is int: return a // b\n" ++ "    if type(a) is float and type(b) is float:\n" ++ "        if b == 0.0:\n" ++ "            if a == 0.0 or a != a: return float(\"nan\")\n" ++ "            return float(\"-inf\") if ((a < 0.0) != (str(b) == \"-0.0\")) else float(\"inf\")\n" ++ "        return a / b\n" ++ "    raise TypeError(\"Cannot mix integer and float operands\")\n")), ("al_int")(("def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n" ++ "    if type(x) is int: return x\n" ++ "    if type(x) is float:\n" ++ "        if x != x or x == float(\"inf\") or x == float(\"-inf\"): raise ValueError(\"int of a non-finite float\")\n" ++ "        return int(x)\n" ++ "    if type(x) is str:\n" ++ "        i, n = 0, len(x)\n" ++ "        while i < n and x[i] in \" \\t\\n\\r\": i += 1\n" ++ "        j = i + 1 if i < n and x[i] in \"+-\" else i\n" ++ "        k = j\n" ++ "        while k < n and \"0\" <= x[k] <= \"9\": k += 1\n" ++ "        return int(x[i:k]) if k > j else 0\n" ++ "    raise TypeError(\"int: unsupported operand\")\n")), ("al_at")(("def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n" ++ "    if v is None: return None\n" ++ "    return v.encode(\"utf-8\", \"surrogateescape\")[i] if isinstance(v, str) else v[i]\n")), ("al_len")(("def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count\n" ++ "    return 0 if v is None else (len(v.encode(\"utf-8\", \"surrogateescape\")) if isinstance(v, str) else len(v))\n")), ("al_sub")(("def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes\n" ++ "    if not isinstance(s, str): return s[i:j]\n" ++ "    return s.encode(\"utf-8\", \"surrogateescape\")[i:j].decode(\"utf-8\", \"surrogateescape\")\n")), ("al_vec_ref")("def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error\n"), ("al_map_get_or")(("def al_map_get_or(m, k, d):  # preserves nil values when key is present\n" ++ "    if not isinstance(m, dict): raise TypeError(\"map-get-or: expected map\")\n" ++ "    return m[k] if k in m else d\n")), ("al_map_fold")(("def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry\n" ++ "    if not callable(fn): raise TypeError(\"map-fold: expected function\")\n" ++ "    if not isinstance(m, dict): raise TypeError(\"map-fold: expected map\")\n" ++ "    acc = init\n" ++ "    for k, v in m.items(): acc = fn(acc, k, v)\n" ++ "    return acc\n")), ("al_vec_get_or")(("def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-get-or: expected vec\")\n" ++ "    if type(i) is not int: raise TypeError(\"index must be an integer\")\n" ++ "    k = i + len(v) if i < 0 else i\n" ++ "    return v[k] if 0 <= k < len(v) else d\n")), ("al_list_head_or")(("def al_list_head_or(xs, d):  # head of list or default when empty\n" ++ "    if xs is None: return d\n" ++ "    if not isinstance(xs, (list, tuple)): raise TypeError(\"list-head-or: expected list\")\n" ++ "    return d if len(xs) == 0 else xs[0]\n")), ("al_wrap")("def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits\n")]
    ).

%% Emit JS or TypeScript implementations of the referenced `al_*` and `sym` helpers (BigInt
%% arithmetic, UTF-8 byte strings, structural `equal`).
xar_prelude_js(Used, Ts) ->
    A = case al_truthy(Ts) of
        true -> ": any";
        false -> ""
    end,
    R = case al_truthy(Ts) of
        true -> ": any";
        false -> ""
    end,
    (case maps:is_key("sym", Used) of
    true ->
        ("const sym = (s" ++ case al_truthy(Ts) of
    true -> ": string";
    false -> ""
end ++ ")" ++ case al_truthy(Ts) of
    true -> ": symbol";
    false -> ""
end ++ " => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name\n");
    false -> ""
end ++ case maps:is_key("al_str", Used) of
    true ->
        ("const al_str = (x" ++ A ++ ")" ++ case al_truthy(Ts) of
    true -> ": string";
    false -> ""
end ++ " => (typeof x === \"symbol\" ? (Symbol.keyFor(x) ?? x.description ?? \"\") : (x === null ? \"nil\" : (x === true ? \"t\" : (x === false ? \"nil\" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n\n");
    false -> ""
end ++ case maps:is_key("al_truthy", Used) of
    true -> ("const al_truthy = (x" ++ A ++ ") => x !== null && x !== undefined && x !== false; // only nil is false (0, \"\", [] are true)\n");
    false -> ""
end ++ case maps:is_key("al_bool", Used) of
    true -> ("const al_bool = (x" ++ A ++ ")" ++ R ++ " => (x ? true : null); // Alien predicates return true or null (nil)\n");
    false -> ""
end ++ case maps:is_key("al_or", Used) of
    true -> ("const al_or = (a" ++ A ++ ", b" ++ A ++ ") => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand\n");
    false -> ""
end ++ case maps:is_key("al_eq", Used) of
    true -> ("const al_eq = (a" ++ A ++ ", b" ++ A ++ ")" ++ R ++ " => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)\n");
    false -> ""
end ++ case maps:is_key("al_equal", Used) of
    true -> ("function al_equal(a" ++ A ++ ", b" ++ A ++ ")" ++ R ++ " { // equal: structural (NaN != NaN even in shared containers); returns true or null\n" ++ "  if (a === null || typeof a !== \"object\") return a === b ? true : null;\n" ++ "  if (b === null || typeof b !== \"object\") return null;\n" ++ "  if (Array.isArray(a) !== Array.isArray(b)) return null;\n" ++ "  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;\n" ++ "  if (a.constructor !== b.constructor) return null;\n" ++ "  const ka = Object.keys(a), kb = Object.keys(b);\n" ++ "  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;\n" ++ "}\n");
    false -> ""
end ++ case (maps:is_key("al_at", Used) orelse
    maps:is_key("al_len", Used) orelse
    maps:is_key("al_sub", Used)) of
    true ->
        ("function al_bytes(s" ++ A ++ ")" ++ R ++ " { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF\n" ++ "  const out" ++ case al_truthy(Ts) of
    true -> ": number[]";
    false -> ""
end ++ " = [];\n" ++ "  for (const ch of s) {\n" ++ "    const c = ch.codePointAt(0)" ++ case al_truthy(Ts) of
    true -> "!";
    false -> ""
end ++ ";\n" ++ "    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);\n" ++ "    else for (const b of new TextEncoder().encode(ch)) out.push(b);\n" ++ "  }\n" ++ "  return Uint8Array.from(out);\n" ++ "}\n");
    false -> ""
end ++ case (maps:is_key("al_idx", Used) orelse
    maps:is_key("al_at", Used) orelse
    maps:is_key("al_sub", Used) orelse
    maps:is_key("al_vec_ref", Used) orelse
    maps:is_key("al_vec_get_or", Used)) of
    true ->
        ("function al_idx(i" ++ A ++ ")" ++ case al_truthy(Ts) of
    true -> ": number";
    false -> ""
end ++ " { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien\n" ++ "  if (typeof i !== \"bigint\") throw new TypeError(\"index must be an integer\");\n" ++ "  return Number(i);\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_at", Used) of
    true -> ("function al_at(v" ++ A ++ ", i" ++ A ++ ")" ++ R ++ " { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n" ++ "  if (v === null) return null;\n" ++ "  const b = typeof v === \"string\" ? al_bytes(v) : v; // strings are byte strings (UTF-8)\n" ++ "  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);\n" ++ "  if (k < 0 || k >= b.length) throw new Error(\"Index out of bounds\");\n" ++ "  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_len", Used) of
    true -> ("function al_len(v" ++ A ++ ")" ++ R ++ " { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)\n" ++ "  if (v === null) return 0n;\n" ++ "  return BigInt(typeof v === \"string\" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_sub", Used) of
    true -> ("function al_sub(s" ++ A ++ ", i" ++ A ++ ", j" ++ A ++ ")" ++ R ++ " { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)\n" ++ "  if (typeof s !== \"string\") return s.slice(al_idx(i), al_idx(j));\n" ++ "  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_vec_ref", Used) of
    true -> ("function al_vec_ref(v" ++ A ++ ", i" ++ A ++ ")" ++ R ++ " { // negative i counts from the end; out of range is an error\n" ++ "  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);\n" ++ "  if (k < 0 || k >= v.length) throw new Error(\"Index out of bounds\");\n" ++ "  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_map_get_or", Used) of
    true -> ("function al_map_get_or(m" ++ A ++ ", k" ++ A ++ ", d" ++ A ++ ")" ++ R ++ " { // preserves nil values when key is present\n" ++ "  if (!(m instanceof Map)) throw new TypeError(\"map-get-or: expected map\");\n" ++ "  return m.has(k) ? m.get(k) : d;\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_map_fold", Used) of
    true -> ("function al_map_fold(fn" ++ A ++ ", init" ++ A ++ ", m" ++ A ++ ")" ++ R ++ " { // unordered fold calling fn(acc, k, v) for each entry\n" ++ "  if (typeof fn !== \"function\") throw new TypeError(\"map-fold: expected function\");\n" ++ "  if (!(m instanceof Map)) throw new TypeError(\"map-fold: expected map\");\n" ++ "  let acc = init;\n" ++ "  for (const [k, v] of m.entries()) acc = fn(acc, k, v);\n" ++ "  return acc;\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_vec_get_or", Used) of
    true -> ("function al_vec_get_or(v" ++ A ++ ", i" ++ A ++ ", d" ++ A ++ ")" ++ R ++ " { // negative i counts from the end; out of range returns default\n" ++ "  if (!Array.isArray(v)) throw new TypeError(\"vec-get-or: expected vec\");\n" ++ "  const idx = al_idx(i);\n" ++ "  const k = idx < 0 ? v.length + idx : idx;\n" ++ "  return (k >= 0 && k < v.length) ? v[k] : d;\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_list_head_or", Used) of
    true -> ("function al_list_head_or(xs" ++ A ++ ", d" ++ A ++ ")" ++ R ++ " { // head of list or default\n" ++ "  if (xs === null || xs === undefined) return d;\n" ++ "  if (!Array.isArray(xs)) throw new TypeError(\"list-head-or: expected list\");\n" ++ "  return xs.length === 0 ? d : xs[0];\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_int", Used) of
    true -> ("function al_int(x" ++ A ++ ")" ++ R ++ " { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n" ++ "  if (typeof x === \"bigint\") return x;\n" ++ "  if (typeof x === \"number\") { if (!Number.isFinite(x)) throw new RangeError(\"int of a non-finite float\"); return BigInt(Math.trunc(x)); }\n" ++ "  if (typeof x === \"string\") { const m = /^[ \\t\\n\\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }\n" ++ "  throw new TypeError(\"int: unsupported operand\");\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_div", Used) of
    true -> ("function al_div(a" ++ A ++ ", b" ++ A ++ ")" ++ R ++ " { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error\n" ++ "  if (typeof a === \"bigint\" && typeof b === \"bigint\") {\n" ++ "    if (b === 0n) throw new Error(\"division by zero\");\n" ++ "    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;\n" ++ "  }\n" ++ "  if (typeof a === \"number\" && typeof b === \"number\") return a / b;\n" ++ "  throw new TypeError(\"Cannot mix integer and float operands\");\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_mod", Used) of
    true -> ("function al_mod(a" ++ A ++ ", b" ++ A ++ ")" ++ R ++ " { // integer floored modulo: result has the sign of b\n" ++ "  if (typeof a !== \"bigint\" || typeof b !== \"bigint\") throw new TypeError(\"mod expects integer operands\");\n" ++ "  if (b === 0n) throw new Error(\"division by zero\");\n" ++ "  const m = a % b;\n" ++ "  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;\n" ++ "}\n");
    false -> ""
end ++ case maps:is_key("al_wrap", Used) of
    true -> ("const al_wrap = (x" ++ A ++ ")" ++ R ++ " => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)\n");
    false -> ""
end).

%% Emit Rust semantics comments, the `AlienTruthy` truthiness rule behind `al_truthy`/`al_or`, and the
%% `al_div`/`al_mod`/`al_wrap` helpers for any `al_*` calls present in the view.
xar_prelude_rust(Used) ->
    (case (maps:is_key("al_truthy", Used) orelse
    maps:is_key("al_or", Used) orelse
    maps:is_key("al_eq", Used) orelse
    maps:is_key("al_equal", Used) orelse
    maps:is_key("al_at", Used) orelse
    maps:is_key("al_vec_ref", Used) orelse
    maps:is_key("al_map_get_or", Used) orelse
    maps:is_key("al_map_fold", Used) orelse
    maps:is_key("al_vec_get_or", Used) orelse
    maps:is_key("al_list_head_or", Used)) of
    true -> ("// al_truthy(v): false only for nil (0, \"\", empty vec are true); al_or(a, f): first non-nil\n" ++ "// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end\n" ++ "// al_vec_ref(v, i): negative i counts from the end, out of range is an error\n" ++ "// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default\n");
    false -> ""
end ++ case maps:is_key("al_truthy", Used) of
    true -> ("pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value\n" ++ "impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }\n" ++ "impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None\n" ++ "impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien\n" ++ "impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }\n" ++ "impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }\n" ++ "macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }\n" ++ "alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);\n" ++ "fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }\n");
    false -> ""
end ++ case maps:is_key("al_or", Used) of
    true -> "fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand\n";
    false -> ""
end ++ case maps:is_key("al_vec_ref", Used) of
    true -> "fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }\n";
    false -> ""
end ++ case maps:is_key("al_div", Used) of
    true -> "fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored\n";
    false -> ""
end ++ case maps:is_key("al_mod", Used) of
    true -> "fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored\n";
    false -> ""
end ++ case maps:is_key("al_wrap", Used) of
    true -> "fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits\n";
    false -> ""
end).

%% Definitions for exactly the al_* helpers that BODY calls (empty when none).
%% Remove a specific helper name from a used-helper list (used to omit `sym` from Rust preludes).
xar_drop_name(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= N) of
            true -> xar_drop_name(al_cdr(Xs), N);
            false -> al_cons(al_car(Xs), xar_drop_name(al_cdr(Xs), N))
        end
    end.

%% Emit the minimal prelude block defining every `al_*`/`sym` helper called in the rendered body,
%% including transitive dependencies.
xar_render_prelude(Body, Lang) ->
    Names0 = xar_helpers_used_loop(xar_helper_names(), Body, nil),
    Names1 = case ((Lang =:= "py") andalso al_truthy(xar_str_contains_p(Body, "_AlSym"))) of
        true -> al_cons("sym", Names0);
        false -> Names0
    end,
    Names = case (Lang =:= "rust") of
        true -> xar_drop_name(Names1, "sym");
        false -> Names1
    end,
    T15Pre = xar_t15_pjtr_prelude(Body, Lang),
    T21Pre = xar_t21_pjtr_prelude(Body, Lang),
    case (Names =:= nil orelse Names =:= []) of
        true -> (T15Pre ++ T21Pre);
        false ->
            Nset = xar_list_to_set(Names),
            Used0 = case maps:is_key("al_or", Nset) of
                true -> al_put(Nset, "al_truthy", true);
                false -> Nset
            end,
            Used = case (maps:is_key("al_at", Used0) orelse
                maps:is_key("al_sub", Used0) orelse
                maps:is_key("al_vec_ref", Used0) orelse
                maps:is_key("al_vec_get_or", Used0)) of
                true -> al_put(Used0, "al_idx", true);
                false -> Used0
            end,
            Cmt = case (Lang =:= "py") of
                true -> "# ";
                false -> "// "
            end,
            Code = case (Lang =:= "py") of
                true -> xar_prelude_py(Used);
                false -> case (Lang =:= "js") of
                    true -> xar_prelude_js(Used, nil);
                    false -> case (Lang =:= "ts") of
                        true -> xar_prelude_js(Used, true);
                        false -> xar_prelude_rust(Used)
                    end
                end
            end,
            (T15Pre ++ T21Pre ++ Cmt ++ "Alien semantics helpers used below\n" ++ Code ++ xar_pjtr_fpx_prelude(Used, Lang))
    end.

%% Parenthesize negative literals or unbracketed compound expressions before attaching method/indexing
%% suffixes.
xar_wrap_recv(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> "()";
        false ->
            C0 = al_at(S, 0),
            case ((C0 =:= 45) orelse
                (al_truthy(xar_str_contains_p(S, " ")) andalso
                    (not al_truthy(xar_balanced_wrap_p(S, 40, 41))) andalso
                    (not al_truthy(xar_balanced_wrap_p(S, 91, 93))))) of
                true -> ("(" ++ S ++ ")");
                false -> S
            end
    end.

%% Host literal for an f64: finite values print as their shortest round-trip text; +-inf (an overflowing literal such
%% as 1e999) and NaN have no bare-text form in any target language.
xar_f64_lit(X, Lang) ->
    T0 = al_str(X),
    case (not (X == X)) of
        true -> xar_lang_case(Lang, "float('nan')", "NaN", "f64::NAN");
        false -> case (T0 =:= "inf") of
            true -> xar_lang_case(Lang, "float('inf')", "Infinity", "f64::INFINITY");
            false -> case (T0 =:= "-inf") of
                true -> xar_lang_case(Lang, "(-float('inf'))", "(-Infinity)", "f64::NEG_INFINITY");
                false -> T0
            end
        end
    end.

%% Render an integer or f64 literal using BigInt `n` suffixes in JS/TS and finite/NaN/Inf host syntax
%% for floats.
xar_num_lit(X, Lang) ->
    case is_float(X) of
        true -> xar_f64_lit(X, Lang);
        false -> case ((Lang =:= "js") orelse (Lang =:= "ts")) of
            true -> xar_render_int_lit(X, Lang);
            false -> al_str(X)
        end
    end.

%% Return true only for finite `f64` values (excluding NaN, `inf`, and `-inf`) that are valid in
%% native match/case patterns.
xar_finite_f64_p(X) ->
    case is_float(X) of
        true ->
            case (X == X) of
                true ->
                    begin
                        S = al_str(X),
                        ((not (S =:= "inf")) andalso (not (S =:= "-inf")))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Render a quoted proper list as a host list/vec literal, or fold an improper dotted tail into nested
%% `cons(...)` calls.
xar_render_quote_list(Xs, Lang, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Items = lists:reverse(Acc),
        xar_fmt_delim(
            case (Lang =:= "rust") of
                true -> "vec![";
                false -> "["
            end,
            "]",
            Items,
            xar_lang_unit(Lang),
            nil,
            100
        );
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (not (is_atom(al_car(Xs)) andalso (al_car(Xs) =:= '__xa_vec_lit')))) of
            true -> xar_render_quote_list(al_cdr(Xs), Lang, al_cons(xar_render_quote(al_car(Xs), Lang), Acc));
            false -> Rhead = xar_render_quote(Xs, Lang),
            Rrev = Acc,
            xar_fold_cons_pair(Rrev, Rhead)
        end
    end.

%% Fold reversed leading elements of a dotted pair onto a rendered tail string via nested `cons(head,
%% tail)`.
xar_fold_cons_pair(Ritems, TailStr) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> TailStr;
        false -> xar_fold_cons_pair(al_cdr(Ritems), ("cons(" ++ al_car(Ritems) ++ ", " ++ TailStr ++ ")"))
    end.

%% Render a scalar quoted Alien datum into Py/JS/TS/Rust syntax.
% local
% -spec xar_render_quote_atom(any(), any()) -> string().
xar_render_quote_atom(Q, Lang) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> xar_lit_nil(Lang);
        false -> case (Q =:= true) of
            true -> xar_lit_true(Lang);
            false -> case is_number(Q) of
                true -> xar_render_int_lit(Q, Lang);
                false -> case is_float(Q) of
                    true -> xar_f64_lit(Q, Lang);
                    false -> case is_list(Q) of
                        true -> xar_escape_str(Q);
                        false -> case is_atom(Q) of
                            true -> ("sym(" ++ xar_escape_str(al_str(Q)) ++ ")");
                            false -> xar_escape_str(format_sexp(Q))
                        end
                    end
                end
            end
        end
    end.

%% Render any quoted Alien datum (nil, bool, int, float, string, interned `sym(...)`, vector, list, or
%% dotted pair) into host syntax iteratively without stack overflow or O(D^3) indentation blowup.
xar_render_quote(Q, Lang) ->
    Opn = case (Lang =:= "rust") of
        true -> "vec![";
        false -> "["
    end,
    U = xar_lang_unit(Lang),
    Cfg = al_vec([Opn, "]", Opn, "]", (Opn ++ "]"), cons, "cons(", ", ", ")"]),
    xar_render_quote_iter(
        Q,
        fun(A) -> xar_render_quote_atom(A, Lang) end,
        fun(Items, _IsVec) -> xar_fmt_delim(Opn, "]", Items, U, nil, 100) end,
        Cfg
    ).

%% Render a quasiquoted list into host list/vec syntax, expanding top-level splices as `*expr`/`...expr`
%% in Py/JS/TS or `unquote_splicing(expr)` in Rust and improper tails via `cons(...)`.
xar_render_qq_list(Xs, Env, Stbl, Lang, Depth, Proper, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Inner = string_join(lists:reverse(Acc), ", "),
        case (Lang =:= "rust") of
            true -> ("vec![" ++ Inner ++ "]");
            false -> ("[" ++ Inner ++ "]")
        end;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (not (is_atom(al_car(Xs)) andalso (al_car(Xs) =:= '__xa_vec_lit')))) of
            true -> It = al_car(Xs),
            El = case ((Depth =:= 1) andalso
                al_truthy(Proper) andalso
                (is_list(It) andalso It =/= []) andalso
                is_atom(al_car(It)) andalso
                (al_car(It) =:= 'unquote-splicing') andalso
                al_pairp(al_cdr(It))) of
                true ->
                    Es = xar_render_expr(al_car(al_cdr(It)), Env, Stbl, Lang),
                    case (Lang =:= "py") of
                        true -> ("*" ++ xar_wrap_recv(Es));
                        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                            true -> ("..." ++ xar_wrap_recv(Es));
                            false -> ("unquote_splicing(" ++ Es ++ ")")
                        end
                    end;
                false -> xar_render_qq(It, Env, Stbl, Lang, Depth)
            end,
            xar_render_qq_list(al_cdr(Xs), Env, Stbl, Lang, Depth, Proper, al_cons(El, Acc));
            false -> xar_fold_cons_pair(Acc, xar_render_qq(Xs, Env, Stbl, Lang, Depth))
        end
    end.

%% Render a quasiquoted template while tracking nesting depth so `unquote`/`unquote-splicing` evaluate
%% only at depth 1 and quoted data never gets misparsed as host code.
xar_render_qq(Q, Env, Stbl, Lang, Depth) ->
    case ((Q =:= nil orelse Q =:= []) orelse
        (Q =:= true) orelse
        is_number(Q) orelse
        is_float(Q) orelse
        is_list(Q) orelse
        is_atom(Q)) of
        true -> xar_render_quote(Q, Lang);
        false -> case (is_tuple(Q) andalso element(1, Q) =:= al_vec) of
            true -> xar_render_qq_list(xar_vec_to_list(Q), Env, Stbl, Lang, Depth, true, nil);
            false -> case (is_list(Q) andalso Q =/= []) of
                true -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= unquote) andalso al_pairp(al_cdr(Q))) of
                    true -> case (Depth =:= 1) of
                        true -> xar_render_expr(al_car(al_cdr(Q)), Env, Stbl, Lang);
                        false ->
                            Inner = xar_render_qq(al_car(al_cdr(Q)), Env, Stbl, Lang, al_wrap((Depth - 1))),
                            case (Lang =:= "rust") of
                                true -> ("vec![sym(\"unquote\"), " ++ Inner ++ "]");
                                false -> ("[sym(\"unquote\"), " ++ Inner ++ "]")
                            end
                    end;
                    false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= 'unquote-splicing') andalso al_pairp(al_cdr(Q))) of
                        true -> case (Depth =:= 1) of
                            true -> ("unquote_splicing(" ++ xar_render_expr(al_car(al_cdr(Q)), Env, Stbl, Lang) ++ ")");
                            false ->
                                Inner_1 = xar_render_qq(al_car(al_cdr(Q)), Env, Stbl, Lang, al_wrap((Depth - 1))),
                                case (Lang =:= "rust") of
                                    true -> ("vec![sym(\"unquote-splicing\"), " ++ Inner_1 ++ "]");
                                    false -> ("[sym(\"unquote-splicing\"), " ++ Inner_1 ++ "]")
                                end
                        end;
                        false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= quasiquote) andalso al_pairp(al_cdr(Q))) of
                            true -> Inner_2 = xar_render_qq(al_car(al_cdr(Q)), Env, Stbl, Lang, al_wrap((Depth + 1))),
                            case (Lang =:= "rust") of
                                true -> ("vec![sym(\"quasiquote\"), " ++ Inner_2 ++ "]");
                                false -> ("[sym(\"quasiquote\"), " ++ Inner_2 ++ "]")
                            end;
                            false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= '__xa_vec_lit')) of
                                true -> xar_render_qq_list(al_cdr(Q), Env, Stbl, Lang, Depth, xar_proper_list_p(al_cdr(Q)), nil);
                                false -> xar_render_qq_list(Q, Env, Stbl, Lang, Depth, xar_proper_list_p(Q), nil)
                            end
                        end
                    end
                end;
                false -> xar_escape_str(format_sexp(Q))
            end
        end
    end.

%% Render a list of argument expressions into host syntax strings in evaluation order.
xar_render_expr_list(Xs, Env, Stbl, Lang, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_render_expr_list(
                al_cdr(Xs),
                Env,
                Stbl,
                Lang,
                al_cons(xar_render_expr(al_car(Xs), Env, Stbl, Lang), Acc)
            );
            false -> lists:reverse(al_cons(xar_render_expr(Xs, Env, Stbl, Lang), Acc))
        end
    end.

%% Map arithmetic, bitwise, comparison, and boolean builtins to their target-language infix operator
%% token.
xar_infix_op(Hn, Lang) ->
    xar_pjtr_m_str_case(
        Hn,
        [(("+")("fx+", "f64+"))("+"), (("-")("fx-", "f64-"))("-"), (("*")("fx*", "f64*"))("*"), (("/")("fx/"))(case (Lang =:= "py") of
            true -> "//";
            false -> "/"
        end), ("f64/")("/"), (("mod")("fxmod"))("%"), ("fxand")("&"), ("fxor")("|"), ("fxxor")("^"), ("fxshl")("<<"), ("fxshr")(">>"), (("<")("fx<", "f64<"))("<"), (("<=")("fx<=", "f64<="))("<="), ((">")("fx>", "f64>"))(">"), ((">=")("fx>=", "f64>="))(">="), (("=")("fx=", "f64=", "eq", "equal"))(case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> "===";
            false -> "=="
        end), ("and")(case (Lang =:= "py") of
            true -> "and";
            false -> "&&"
        end), ("or")(case (Lang =:= "py") of
            true -> "or";
            false -> "||"
        end), else_(nil)]
    ).

%% Render an infix operator expression and apply 61-bit `al_wrap` when the head is a wrapping fixnum
%% op.
xar_render_infix(Hn, Args, Env, Stbl, Lang) ->
    S = xar_render_infix_raw(Hn, Args, Env, Stbl, Lang),
    case (al_truthy(xar_fx_wrap_op_p(Hn)) andalso (xar_proper_list_len(Args) >= 1)) of
        true -> xar_fx_wrap(S);
        false -> S
    end.

%% Left-fold a floored helper call: (/ a b c) -> al_div(al_div(a, b), c)
xar_render_helper_fold(Fn, Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> Acc;
        false -> xar_render_helper_fold(Fn, al_cdr(Vals), (Fn ++ "(" ++ Acc ++ ", " ++ al_car(Vals) ++ ")"))
    end.

%% Expand a 3+ operand comparison into pairwise `&&` conjunctions for JS/TS/Rust (Rust forbids chained `<`; JS/TS mis-evaluate them).
% local
% -spec xar_render_cmp_chain(string(), any(), any()) -> string().
xar_render_cmp_chain(Op, Vals, Acc) ->
    case ((Vals =:= nil orelse Vals =:= []) orelse al_null(al_cdr(Vals))) of
        true -> ("(" ++ string_join(lists:reverse(Acc), " && ") ++ ")");
        false ->
            xar_render_cmp_chain(
                Op,
                al_cdr(Vals),
                al_cons(("(" ++ al_car(Vals) ++ " " ++ Op ++ " " ++ al_car(al_cdr(Vals)) ++ ")"), Acc)
            )
    end.

%% Render 0-ary identity, unary negation/pass-through, or n-ary parenthesized infix chains for
%% operator builtins.
xar_render_infix_raw(Hn, Args, Env, Stbl, Lang) ->
    Op = xar_infix_op(Hn, Lang),
    N = xar_proper_list_len(Args),
    case (N =:= 0) of
        true -> xar_pjtr_m_str_case(
            Hn,
            [(("+")("fx+"))(xar_render_int_lit(0, Lang)), ("f64+")("0.0"), (("*")("fx*"))(xar_render_int_lit(1, Lang)), ("f64*")("1.0"), ("and")(xar_lit_true(Lang)), ("or")(xar_lit_nil(Lang)), else_((xar_sanitize_ident(Hn, Lang, xar_env_kw(Env)) ++ "()"))]
        );
        false -> case (N =:= 1) of
            true -> A0 = xar_render_expr(al_car(Args), Env, Stbl, Lang),
            case al_truthy(xar_pjtr_m_str_in(Hn, ["-", "fx-", "f64-"])) of
                true -> ("(-" ++ xar_wrap_recv(A0) ++ ")");
                false -> case al_truthy(xar_pjtr_m_str_in(Hn, ["+", "fx+", "f64+", "*", "fx*", "f64*", "and", "or"])) of
                    true -> A0;
                    false -> (xar_sanitize_ident(Hn, Lang, xar_env_kw(Env)) ++ "(" ++ A0 ++ ")")
                end
            end;
            false -> case (al_truthy(xar_str_eq2(Hn, "fxshl", "fxshr")) andalso (N =:= 2)) of
                true -> A0_1 = xar_render_expr(al_car(Args), Env, Stbl, Lang),
                A1Ast = al_car(al_cdr(Args)),
                A1 = xar_render_expr(A1Ast, Env, Stbl, Lang),
                Rhs = case (is_number(A1Ast) andalso (A1Ast >= 0) andalso (A1Ast =< 63)) of
                    true -> A1;
                    false -> ("(" ++ A1 ++ " & " ++ xar_render_int_lit(63, Lang) ++ ")")
                end,
                ("(" ++ A0_1 ++ " " ++ Op ++ " " ++ Rhs ++ ")");
                false -> case (al_truthy(xar_cmp_head_p(Hn)) andalso (N >= 3) andalso (not (Lang =:= "py"))) of
                    true -> xar_render_cmp_chain(Op, xar_render_expr_list(Args, Env, Stbl, Lang, nil), nil);
                    false -> ("(" ++ string_join(xar_render_expr_list(Args, Env, Stbl, Lang, nil), (" " ++ Op ++ " ")) ++ ")")
                end
            end
        end
    end.

%% Tail-recursively lower a value-position `(cond ...)` into O(N)-assembled host ternary/if-expressions.
% local
% -spec xar_render_cond_expr_tail(any(), any(), any(), any(), xar_strlist(), xar_strlist()) -> string().
xar_render_cond_expr_tail(Clauses, Env, Stbl, Lang, RevPfxs, Sfxs) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> bytes_concat(xar_chain_rev_append(RevPfxs, al_cons(xar_lit_nil(Lang), Sfxs)));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_cond_expr_tail(Rem, Env, Stbl, Lang, RevPfxs, Sfxs);
                false ->
                    Test = al_car(Cl),
                    Body = al_cdr(Cl),
                    Bexpr = case (Body =:= nil orelse Body =:= []) of
                        true -> xar_render_expr(Test, Env, Stbl, Lang);
                        false -> case al_null(al_cdr(Body)) of
                            true -> xar_render_expr(al_car(Body), Env, Stbl, Lang);
                            false -> xar_render_progn_expr(Body, Env, Stbl, Lang)
                        end
                    end,
                    case (((Test =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env), nil))) orelse
                        ((is_list(Test) andalso Test =/= []) andalso
                            (al_car(Test) =:= quote) andalso
                            (al_car(al_cdr(Test)) =:= true))) of
                        true -> bytes_concat(xar_chain_rev_append(RevPfxs, al_cons(Bexpr, Sfxs)));
                        false ->
                            Tc = xar_render_cond(Test, Env, Stbl, Lang),
                            Pfx = xar_lang_case(
                                Lang,
                                ("(" ++ Bexpr ++ " if " ++ Tc ++ " else "),
                                ("(" ++ Tc ++ " ? " ++ Bexpr ++ " : "),
                                ("(if " ++ Tc ++ " { " ++ Bexpr ++ " } else { ")
                            ),
                            Sfx = xar_lang_case(Lang, ")", ")", " })"),
                            xar_render_cond_expr_tail(Rem, Env, Stbl, Lang, al_cons(Pfx, RevPfxs), al_cons(Sfx, Sfxs))
                    end
            end
    end.

%% Lower a value-position `(cond ...)` into nested host ternary/if-expressions with Alien truthiness.
xar_render_cond_expr_loop(Clauses, Env, Stbl, Lang) ->
    xar_render_cond_expr_tail(Clauses, Env, Stbl, Lang, nil, nil).

%% Lower a value-position `(progn ...)` into a Python tuple-slice `(...)[-1]`, JS IIFE, or Rust block
%% expression.
xar_render_progn_expr(Exprs, Env, Stbl, Lang) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> xar_lit_nil(Lang);
        false -> case al_null(al_cdr(Exprs)) of
            true -> xar_render_expr(al_car(Exprs), Env, Stbl, Lang);
            false -> xar_lang_case(
                Lang,
                begin
                    Vals = xar_render_expr_list(Exprs, Env, Stbl, Lang, nil),
                    ("(" ++ string_join(Vals, ", ") ++ ")[-1]")
                end,
                begin
                    Bstr = xar_render_stmts(Exprs, "ret", 1, Env, Stbl, Lang, nil),
                    ("(() => {\n" ++ Bstr ++ "})()")
                end,
                begin
                    Bstr_1 = xar_render_stmts(Exprs, "ret", 1, Env, Stbl, Lang, nil),
                    ("{\n" ++ Bstr_1 ++ "}")
                end
            )
        end
    end.

%% Allocate unique Python lambda parameter names for `mv-let`/`bind` targets so duplicate binders stay
%% valid Python.
xar_py_bind_unique(Syms, Env, Lang, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Syms)),
            {values, Nm, Env2} = xar_env_alloc_wild(Sym, Env, Lang, true),
            xar_py_bind_unique(al_cdr(Syms), Env2, Lang, al_cons(Nm, Acc))
    end.

%% Evaluate `let` RHS expressions against the outer scope while allocating fresh Python lambda
%% parameters for parallel binding.
xar_py_let_expr_prep(Bnds, OuterEnv, Env, Stbl, AccPs, AccAs) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(AccPs), lists:reverse(AccAs), Env};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            Rstr = xar_render_expr(Rhs, OuterEnv, Stbl, "py"),
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(Lhs),
            {values, Nm, Env2} = xar_env_alloc_wild(Sym, Env, "py", true),
            xar_py_let_expr_prep(al_cdr(Bnds), OuterEnv, Env2, Stbl, al_cons(Nm, AccPs), al_cons(Rstr, AccAs))
    end.

%% Format an immediately invoked Python lambda inline when short, or across indented lines when long.
% -spec xar_py_fmt_iife_lambda(string(), string(), string()) -> string().
xar_py_fmt_iife_lambda(PsS, BodyS, ArgS) ->
    Inline = ("(lambda " ++ PsS ++ ": " ++ BodyS ++ ")(" ++ ArgS ++ ")"),
    case ((al_len(Inline) =< 96) andalso (string_find(Inline, "\n", 0) < 0)) of
        true -> Inline;
        false -> ("(\n    lambda " ++ PsS ++ ":\n        " ++ xar_indent_cont(BodyS, "        ") ++ "\n)(" ++ xar_indent_cont(ArgS, "    ") ++ ")")
    end.

%% Tail-recursively peel nested single-form Python expression `(let ...)`/`(let* ...)` chains into O(N) IIFE frames.
% local
% -spec xar_py_let_chain_body(any(), any(), any(), any()) -> string().
xar_py_let_chain_body(Body, Env, Stbl, Frames) ->
    case ((is_list(Body) andalso Body =/= []) andalso
        al_null(al_cdr(Body)) andalso
        al_pairp(al_car(Body)) andalso
        is_atom(caar(Body)) andalso
        al_pairp(cdar(Body)) andalso
        al_null(maps:get(al_str(caar(Body)), xar_env_rmap(Env), nil))) of
        true ->
            E = al_car(Body),
            Hn = al_str(al_car(E)),
            Args = al_cdr(E),
            Bnds = al_car(Args),
            Ebody = case al_null(al_cdr(Args)) of
                true -> [nil];
                false -> al_cdr(Args)
            end,
            case (Hn =:= "let") of
                true -> xar_py_let_expr_tail(Bnds, Ebody, Env, Stbl, Frames);
                false -> case (Hn =:= "let*") of
                    true -> xar_py_letstar_expr_tail(Bnds, Ebody, Env, Stbl, Frames);
                    false -> xar_py_iife_chain(Frames, xar_render_progn_expr(Body, Env, Stbl, "py"))
                end
            end;
        false -> xar_py_iife_chain(Frames, xar_render_progn_expr(Body, Env, Stbl, "py"))
    end.

%% Tail-recursively lower Python expression `(let ...)` onto accumulated IIFE frames.
% local
% -spec xar_py_let_expr_tail(any(), any(), any(), any(), any()) -> string().
xar_py_let_expr_tail(Bnds, Body, Env, Stbl, Frames) ->
    case ((not al_truthy(xar_proper_list_p(Bnds))) orelse (Bnds =:= nil orelse Bnds =:= [])) of
        true -> xar_py_let_chain_body(Body, Env, Stbl, Frames);
        false ->
            {values, Ps, As, Env2} = xar_py_let_expr_prep(Bnds, Env, Env, Stbl, nil, nil),
            xar_py_let_chain_body(
                Body,
                Env2,
                Stbl,
                al_cons(al_vec([string_join(Ps, ", "), string_join(As, ", ")]), Frames)
            )
    end.

%% Lower expression-position `(let ...)` in Python to an immediately invoked lambda preserving
%% parallel binding semantics.
xar_py_let_expr(Bnds, Body, Env, Stbl) ->
    xar_py_let_expr_tail(Bnds, Body, Env, Stbl, nil).

%% Tail-recursively lower Python expression `(let* ...)` bindings onto accumulated IIFE frames.
% local
% -spec xar_py_letstar_expr_tail(any(), any(), any(), any(), any()) -> string().
xar_py_letstar_expr_tail(Bnds, Body, Env, Stbl, Frames) ->
    case ((Bnds =:= nil orelse Bnds =:= []) orelse (not (is_list(Bnds) andalso Bnds =/= []))) of
        true -> xar_py_let_chain_body(Body, Env, Stbl, Frames);
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            Rstr = xar_render_expr(Rhs, Env, Stbl, "py"),
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(Lhs),
            {values, Nm, Env2} = xar_env_alloc_wild(Sym, Env, "py", true),
            xar_py_letstar_expr_tail(al_cdr(Bnds), Body, Env2, Stbl, al_cons(al_vec([Nm, Rstr]), Frames))
    end.

%% Lower expression-position `(let* ...)` in Python to nested immediately invoked lambdas preserving
%% sequential scoping.
xar_py_letstar_expr(Bnds, Body, Env, Stbl) ->
    xar_py_letstar_expr_tail(Bnds, Body, Env, Stbl, nil).

%% Lower expression-position `(mv-let ...)`/`(bind ...)` in Python via direct call for 1-var or starred tuple unpacking for multi-var.
xar_py_mvlet_expr(Vars, Prod, Body, Env, Stbl) ->
    Pstr = xar_render_expr(Prod, Env, Stbl, "py"),
    case ((Vars =:= nil orelse Vars =:= []) orelse (not al_truthy(xar_proper_list_p(Vars)))) of
        true -> ("(" ++ Pstr ++ ", " ++ xar_render_progn_expr(Body, Env, Stbl, "py") ++ ")[-1]");
        false ->
            {values, Ps, Env2} = xar_py_bind_unique(Vars, Env, "py", nil),
            Bstr = xar_render_progn_expr(Body, Env2, Stbl, "py"),
            case al_null(al_cdr(Ps)) of
                true -> xar_py_fmt_iife_lambda(al_car(Ps), Bstr, Pstr);
                false -> xar_py_fmt_iife_lambda(string_join(Ps, ", "), Bstr, ("*(" ++ Pstr ++ ")"))
            end
    end.

%% The default clause of `case` is keyed `else` or `t` (`otherwise` is an ordinary key in Alien).
xar_case_default_p(Kpat) ->
    ((Kpat =:= 'else') orelse (Kpat =:= true)).

%% A clause key of nil is an empty key list: it never matches (Alien `case`). Reject improper key
%% lists cleanly instead of crashing downstream iterators.
xar_case_keys(Kpat) ->
    case (Kpat =:= nil orelse Kpat =:= []) of
        true -> nil;
        false -> case (is_list(Kpat) andalso Kpat =/= []) of
            true -> case al_truthy(xar_proper_list_p(Kpat)) of
                true -> Kpat;
                false -> error("case clause key list must be a proper list")
            end;
            false -> [Kpat]
        end
    end.

%% Build a Python `or`-chain comparing a `case` key temporary against all keys in a clause (or `False`
%% for an empty key list).
xar_py_case_key_cond(Kvar, Keys, Env) ->
    case (not (is_list(Keys) andalso Keys =/= [])) of
        true -> "False";
        false ->
            Checks = xar_py_case_key_checks(Kvar, Keys, Env, nil),
            string_join(Checks, " or ")
    end.

%% Build individual `kvar == <quoted-key>` equality checks for a Python expression-mode `case` clause.
xar_py_case_key_checks(Kvar, Keys, Env, Acc) ->
    case (not (is_list(Keys) andalso Keys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Kstr = xar_render_quote(al_car(Keys), "py"),
            xar_py_case_key_checks(
                Kvar,
                al_cdr(Keys),
                Env,
                al_cons(("al_equal(" ++ Kvar ++ ", " ++ Kstr ++ ")"), Acc)
            )
    end.

%% Tail-recursively lower expression-position `(case ...)` in Python into O(N)-assembled ternary chains.
% local
% -spec xar_py_case_expr_tail(any(), any(), any(), any(), xar_strlist(), xar_strlist()) -> string().
xar_py_case_expr_tail(Kvar, Clauses, Env, Stbl, RevPfxs, Sfxs) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> bytes_concat(xar_chain_rev_append(RevPfxs, al_cons("None", Sfxs)));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_py_case_expr_tail(Kvar, Rem, Env, Stbl, RevPfxs, Sfxs);
                false ->
                    Kpat = al_car(Cl),
                    Body = al_cdr(Cl),
                    Bstr = xar_render_progn_expr(Body, Env, Stbl, "py"),
                    case al_truthy(xar_case_default_p(Kpat)) of
                        true -> bytes_concat(xar_chain_rev_append(RevPfxs, al_cons(Bstr, Sfxs)));
                        false ->
                            Keys = xar_case_keys(Kpat),
                            CondS = xar_py_case_key_cond(Kvar, Keys, Env),
                            xar_py_case_expr_tail(
                                Kvar,
                                Rem,
                                Env,
                                Stbl,
                                al_cons(("(" ++ Bstr ++ " if " ++ CondS ++ " else "), RevPfxs),
                                al_cons(")", Sfxs)
                            )
                    end
            end
    end.

%% Lower expression-position `(case ...)` in Python to nested ternary expressions respecting
%% `else`/`t` defaults.
xar_py_case_expr_loop(Kvar, Clauses, Env, Stbl) ->
    xar_py_case_expr_tail(Kvar, Clauses, Env, Stbl, nil, nil).

%% Format untyped lambda parameters with target-native variadic prefixes (`*xs` in Py, `...xs` in JS/TS).
xar_fmt_untyped_params(Ps, HasRest, Lang, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Ps),
            IsLast = al_null(al_cdr(Ps)),
            Entry = case (al_truthy(HasRest) andalso al_truthy(IsLast) andalso (Lang =:= "py")) of
                true -> ("*" ++ Nm);
                false -> case (al_truthy(HasRest) andalso al_truthy(IsLast) andalso al_truthy(xar_str_eq2(Lang, "js", "ts"))) of
                    true -> ("..." ++ Nm);
                    false -> Nm
                end
            end,
            xar_fmt_untyped_params(al_cdr(Ps), HasRest, Lang, al_cons(Entry, Acc))
    end.

%% Format TypeScript typed lambda parameters, defaulting untyped parameters to `any` and handling trailing `&rest`.
xar_fmt_ts_lambda_params(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            Et = case (Ty =:= nil orelse Ty =:= []) of
                true -> "any";
                false -> Ty
            end,
            IsRest = case al_truthy(HasRest) of true -> al_null(al_cdr(Pnames)); false -> nil end,
            Entry = case al_truthy(IsRest) of
                true ->
                    Arr = case (al_truthy(xar_str_contains_p(Et, "=>")) orelse
                        al_truthy(xar_str_contains_p(Et, " | ")) orelse
                        ((al_len(Et) >= 9) andalso (al_sub(Et, 0, 9) =:= "readonly "))) of
                        true -> ("readonly (" ++ Et ++ ")[]");
                        false -> ("readonly " ++ Et ++ "[]")
                    end,
                    ("..." ++ Nm ++ ": " ++ Arr);
                false -> (Nm ++ ": " ++ Et)
            end,
            xar_fmt_ts_lambda_params(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons(Entry, Acc))
    end.

%% Format Rust closure parameters with optional `: Type` annotations, leaving untyped parameters inferred.
xar_fmt_rust_lambda_params(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            IsRest = case al_truthy(HasRest) of true -> al_null(al_cdr(Pnames)); false -> nil end,
            Entry = case (Ty =:= nil orelse Ty =:= []) of
                true -> Nm;
                false -> case al_truthy(IsRest) of
                    true -> (Nm ++ ": Vec<" ++ Ty ++ ">");
                    false -> (Nm ++ ": " ++ Ty)
                end
            end,
            xar_fmt_rust_lambda_params(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons(Entry, Acc))
    end.

%% Render an anonymous `(lambda ((x T) y) [-> RetType] body...)` as a Python lambda, JS/TS arrow function, or Rust closure.
xar_render_lambda_expr(Params, Rest, Env, Stbl, Lang) ->
    {values, HasRet, RawRet, Body} = xar_split_defun_body(Rest),
    StblP = xar_stbl_rust_dyn(Stbl, Lang),
    {values, Ps, Ptys, HasRest, Env2} = xar_bind_typed_params_loop(Params, Env, StblP, Lang, nil, nil),
    {values, RetTyExpr, _Hrp, _Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, StblP, xar_eff_tpset(nil, StblP), xar_env_to_mod_ctx(Env));
        false -> {values, nil, nil, nil}
    end,
    case (Lang =:= "py") of
        true -> Pstr = xar_fmt_untyped_params(Ps, HasRest, Lang, nil),
        Bstr = xar_render_progn_expr(Body, Env2, Stbl, Lang),
        ("(lambda " ++ Pstr ++ ": " ++ Bstr ++ ")");
        false -> case (Lang =:= "js") of
            true -> Pstr_1 = xar_fmt_untyped_params(Ps, HasRest, Lang, nil),
            B1 = case (Body =:= nil orelse Body =:= []) of
                true -> [nil];
                false -> Body
            end,
            Bstr_1 = xar_render_stmts(B1, "ret", 1, Env2, Stbl, Lang, nil),
            ("((" ++ Pstr_1 ++ ") => {\n" ++ Bstr_1 ++ "})");
            false -> case (Lang =:= "ts") of
                true -> Typed = case HasRet of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_any_bounds_p(Ptys)
                end,
                Pstr_2 = case al_truthy(Typed) of
                    true -> xar_fmt_ts_lambda_params(Ps, Ptys, HasRest, nil);
                    false -> xar_fmt_untyped_params(Ps, HasRest, Lang, nil)
                end,
                Rstr = case al_truthy(HasRet) of
                    true -> (": " ++ xar_render_type_in(RetTyExpr, "ts", xar_env_kw(Env), Env2, Stbl));
                    false -> ""
                end,
                B1_1 = case (Body =:= nil orelse Body =:= []) of
                    true -> [nil];
                    false -> Body
                end,
                Bstr_2 = xar_render_stmts(B1_1, "ret", 1, Env2, xar_t15_pjtr_lambda_tys(Stbl, Params, "ts"), Lang, nil),
                ("((" ++ Pstr_2 ++ ")" ++ Rstr ++ " => {\n" ++ Bstr_2 ++ "})");
                false -> Typed_1 = case HasRet of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xar_any_bounds_p(Ptys)
                end,
                Pstr_3 = case al_truthy(Typed_1) of
                    true -> xar_fmt_rust_lambda_params(Ps, Ptys, HasRest, nil);
                    false -> xar_fmt_untyped_params(Ps, HasRest, Lang, nil)
                end,
                Rstr_1 = case al_truthy(HasRet) of
                    true -> (" -> " ++ xar_render_type_in(RetTyExpr, "rust", xar_env_kw(Env), Env2, StblP));
                    false -> ""
                end,
                StblB = xar_stbl_lambda_tys(Stbl, Params, "rust"),
                B1_2 = case (Body =:= nil orelse Body =:= []) of
                    true -> [nil];
                    false -> Body
                end,
                Bstr_3 = xar_render_stmts(B1_2, "ret", 1, Env2, StblB, Lang, nil),
                ("(|" ++ Pstr_3 ++ "|" ++ Rstr_1 ++ " {\n" ++ Bstr_3 ++ "})")
            end
        end
    end.

%% Lower compound special forms (`let`, `let*`, `mv-let`, `case`, `match`, `recv-match`, `progn`,
%% `cond`, `lambda`, `error`, `catch-return`) in expression position.
xar_render_compound_expr(Expr, Env, Stbl, Lang) ->
    Hd = al_car(Expr),
    Args = al_cdr(Expr),
    Hn = al_str(Hd),
    case (al_truthy(xar_pjtr_m_str_in(Hn, ["let", "par-let", "let*", "mv-let", "bind", "case", "match", "recv-match"])) orelse
        al_truthy(xar_monadic_form_p(Expr))) of
        true -> BadArity = case (not al_truthy(xar_monadic_form_p(Expr))) of
            true ->
                case al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) of
                    true -> (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))));
                    false -> (not (is_list(Args) andalso Args =/= []))
                end;
            false -> nil
        end,
        case al_truthy(BadArity) of
            true -> xar_lit_nil(Lang);
            false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                true -> Bstr = xar_render_stmts([Expr], "ret", 1, Env, Stbl, Lang, nil),
                ("(() => {\n" ++ Bstr ++ "})()");
                false -> case (Lang =:= "rust") of
                    true -> Bstr_1 = xar_render_stmts([Expr], "ret", 1, Env, Stbl, Lang, nil),
                    ("{\n" ++ Bstr_1 ++ "}");
                    false -> case al_truthy(xar_monadic_form_p(Expr)) of
                        true -> xar_py_monadic_expr(Expr, Env, Stbl);
                        false -> case al_truthy(xar_str_eq2(Hn, "let", "par-let")) of
                            true -> xar_py_let_expr(al_car(Args), al_cdr(Args), Env, Stbl);
                            false -> case (Hn =:= "let*") of
                                true -> xar_py_letstar_expr(al_car(Args), al_cdr(Args), Env, Stbl);
                                false -> case al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) of
                                    true -> xar_py_mvlet_expr(al_car(Args), al_car(al_cdr(Args)), al_cdr(al_cdr(Args)), Env, Stbl);
                                    false -> case (Hn =:= "case") of
                                        true -> {values, Kv, Env2} = xar_env_alloc('__xar_k', Env, "py", true),
                                        Kstr = xar_render_expr(al_car(Args), Env, Stbl, "py"),
                                        BodyS = xar_py_case_expr_loop(Kv, al_cdr(Args), Env2, Stbl),
                                        ("(lambda " ++ Kv ++ ": " ++ BodyS ++ ")(" ++ Kstr ++ ")");
                                        false -> case (Hn =:= "match") of
                                            true -> IsAdt = xar_match_adt_in_p(al_cdr(Args), Env, Stbl),
                                            {values, Mv, Env2_1} = xar_env_alloc('__xar_m', Env, "py", true),
                                            Mstr = xar_render_expr(al_car(Args), Env, Stbl, "py"),
                                            BodyS_1 = xar_py_match_expr_loop(Mv, al_cdr(Args), Env2_1, Stbl, IsAdt),
                                            ("(lambda " ++ Mv ++ ": " ++ BodyS_1 ++ ")(" ++ Mstr ++ ")");
                                            false -> xar_py_recv_match_expr(Args, Env, Stbl)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end;
        false -> case al_truthy(xar_str_eq2(Hn, "progn", "with-arena")) of
            true -> xar_render_progn_expr(Args, Env, Stbl, Lang);
            false -> case (Hn =:= "cond") of
                true -> xar_render_cond_expr_loop(Args, Env, Stbl, Lang);
                false -> case (Hn =:= "lambda") of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true -> xar_render_lambda_expr(al_car(Args), al_cdr(Args), Env, Stbl, Lang);
                        false -> xar_render_lambda_expr(nil, nil, Env, Stbl, Lang)
                    end;
                    false -> case (Hn =:= "error") of
                        true -> Vals = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                        ArgS = case (Vals =:= nil orelse Vals =:= []) of
                            true -> "\"error\"";
                            false -> string_join(Vals, ", ")
                        end,
                        case (Lang =:= "py") of
                            true -> ("raise_err(" ++ ArgS ++ ")");
                            false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                                true -> ("(() => { throw new Error(" ++ ArgS ++ "); })()");
                                false -> ("panic!(\"{}\", " ++ al_list_head_or(Vals, "\"error\"") ++ ")")
                            end
                        end;
                        false -> case (Hn =:= "catch-return") of
                            true -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                                true ->
                                    Bstr_2 = xar_render_stmts([Expr], "ret", 1, Env, Stbl, Lang, nil),
                                    ("(() => {\n" ++ Bstr_2 ++ "})()");
                                false ->
                                    Bstr_3 = xar_render_progn_expr(Args, Env, Stbl, Lang),
                                    case (Lang =:= "py") of
                                        true -> ("catch_return(lambda: " ++ Bstr_3 ++ ")");
                                        false -> ("catch_return(|| " ++ Bstr_3 ++ ")")
                                    end
                            end;
                            false -> case (Hn =:= "return-val") of
                                true -> Vstr = case (Args =:= nil orelse Args =:= []) of
                                    true -> xar_lit_nil(Lang);
                                    false -> xar_render_expr(al_car(Args), Env, Stbl, Lang)
                                end,
                                ("return_val(" ++ Vstr ++ ")");
                                false -> xar_lit_nil(Lang)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Group flat `(map k1 v1 k2 v2 ...)` arguments into Python `k: v`, JS `[k, v]`, or Rust `(k, v)` map
%% literal entries.
% -spec xar_render_map_pairs(xar_strlist(), string(), xar_strlist()) -> xar_strlist().
xar_render_map_pairs(Vals, Lang, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Vals),
            V = al_list_head_or(al_cdr(Vals), xar_lit_nil(Lang)),
            Rem = case al_pairp(al_cdr(Vals)) of
                true -> al_cdr(al_cdr(Vals));
                false -> nil
            end,
            PairS = xar_lang_case(
                Lang,
                (K ++ ": " ++ V),
                ("[" ++ K ++ ", " ++ V ++ "]"),
                ("(" ++ K ++ ", " ++ V ++ ")")
            ),
            xar_render_map_pairs(Rem, Lang, al_cons(PairS, Acc))
    end.

%% Render a `(map ...)` constructor as a Python dict, JS/TS `new Map(...)`, or Rust
%% `HashMap::from(...)`.
xar_render_map_expr(Args, Env, Stbl, Lang) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xar_lang_case(Lang, "{}", "new Map()", "HashMap::new()");
        false ->
            Vals = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
            Pairs = xar_render_map_pairs(Vals, Lang, nil),
            U = xar_lang_unit(Lang),
            xar_lang_case(
                Lang,
                xar_fmt_delim("{", "}", Pairs, U, nil, 96),
                xar_fmt_delim(
                    case (Lang =:= "ts") of
                        true -> "new Map<any, any>([";
                        false -> "new Map(["
                    end,
                    "])",
                    Pairs,
                    U,
                    nil,
                    96
                ),
                xar_fmt_delim("HashMap::from([", "])", Pairs, U, nil, 96)
            )
    end.

%% Wrap recursive ADT constructor arguments in `Box::new(...)` for Rust enum variants that
%% self-reference.
xar_wrap_rust_box_args(Vals, SelfFlags, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vals),
            IsSelf = case (is_list(SelfFlags) andalso SelfFlags =/= []) of
                true ->
                    al_car(SelfFlags);
                false -> nil
            end,
            Nv = case al_truthy(IsSelf) of
                true -> ("Box::new(" ++ V ++ ")");
                false -> V
            end,
            RemFlags = case (is_list(SelfFlags) andalso SelfFlags =/= []) of
                true -> al_cdr(SelfFlags);
                false -> nil
            end,
            xar_wrap_rust_box_args(al_cdr(Vals), RemFlags, al_cons(Nv, Acc))
    end.

%% Identify core special forms whose heads must never be intercepted as shadowed local calls.
xar_special_head_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "if") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "let") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "case") orelse
        (Hn =:= "match") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "setq") orelse
        (Hn =:= "while") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "future") orelse
        (Hn =:= "->>")).

%% Reject special forms and declarations as `->>` pipeline steps, matching the compiler's thread-last
%% expansion rules.
xar_thread_bad_head_p(Hn) ->
    case (Hn =:= "quote") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Hn =:= "__xa_vec_lit") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Hn =:= "if") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Hn =:= "cond") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Hn =:= "case") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Hn =:= "match") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Hn =:= "recv-match") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Hn =:= "let") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Hn =:= "let*") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Hn =:= "par-let") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Hn =:= "mv-let") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Hn =:= "bind") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Hn =:= "lambda") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Hn =:= "progn") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Hn =:= "and") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Hn =:= "or") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Hn =:= "def") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Hn =:= "defun") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Hn =:= "def-") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Hn =:= "defun-local") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Hn =:= "struct") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Hn =:= "defstruct") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Hn =:= "data") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Hn =:= "newtype") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (Hn =:= "module") of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (Hn =:= "import") of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (Hn =:= "export") of
                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (Hn =:= "setq") of
                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (Hn =:= "defvar") of
                                                                                                                                                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (Hn =:= "while") of
                                                                                                                                                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (Hn =:= "with-arena") of
                                                                                                                                                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (Hn =:= "catch-return") of
                                                                                                                                                                                                                                                                AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case (Hn =:= "return-val") of
                                                                                                                                                                                                                                                                        AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case (Hn =:= "values") of
                                                                                                                                                                                                                                                                                AlOr_34 when AlOr_34 =/= nil, AlOr_34 =/= false -> AlOr_34;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    case (Hn =:= "future") of
                                                                                                                                                                                                                                                                                        AlOr_35 when AlOr_35 =/= nil, AlOr_35 =/= false -> AlOr_35;
                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                            case (Hn =:= "map") of
                                                                                                                                                                                                                                                                                                AlOr_36 when AlOr_36 =/= nil, AlOr_36 =/= false -> AlOr_36;
                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                    case (Hn =:= "->>") of
                                                                                                                                                                                                                                                                                                        AlOr_37 when AlOr_37 =/= nil, AlOr_37 =/= false -> AlOr_37;
                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                            case (Hn =:= "quasiquote") of
                                                                                                                                                                                                                                                                                                                AlOr_38 when AlOr_38 =/= nil, AlOr_38 =/= false -> AlOr_38;
                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                    case (Hn =:= "unquote") of
                                                                                                                                                                                                                                                                                                                        AlOr_39 when AlOr_39 =/= nil, AlOr_39 =/= false -> AlOr_39;
                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                            case (Hn =:= "unquote-splicing") of
                                                                                                                                                                                                                                                                                                                                AlOr_40 when AlOr_40 =/= nil, AlOr_40 =/= false -> AlOr_40;
                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                    case (Hn =:= "defmacro") of
                                                                                                                                                                                                                                                                                                                                        AlOr_41 when AlOr_41 =/= nil, AlOr_41 =/= false -> AlOr_41;
                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                            case (Hn =:= "pack-dyn") of
                                                                                                                                                                                                                                                                                                                                                AlOr_42 when AlOr_42 =/= nil, AlOr_42 =/= false -> AlOr_42;
                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                    xar_t18_binding_p(al_sym(Hn))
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
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Validate that a `->>` step is a callable symbol or proper call list whose head is not a disallowed
%% special form.
xar_thread_step_ok_p(St) ->
    case is_atom(St) of
        true -> ((not (St =:= nil orelse St =:= [])) andalso
            (not (St =:= true)) andalso
            (not al_truthy(xar_thread_bad_head_p(string:lowercase(al_str(St))))));
        false -> case ((is_list(St) andalso St =/= []) andalso al_truthy(xar_proper_list_p(St))) of
            true -> Shd = al_car(St),
            ((is_list(Shd) andalso Shd =/= []) orelse
                (is_atom(Shd) andalso
                    (not (Shd =:= nil orelse Shd =:= [])) andalso
                    (not (Shd =:= true)) andalso
                    (not al_truthy(xar_thread_bad_head_p(string:lowercase(al_str(Shd)))))));
            false -> nil
        end
    end.

%% Collect all symbols occurring in a `->>` form so synthetic `__th_N` temporaries never capture user
%% variables.
xar_thread_used_loop(Stk, Used) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Used;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> xar_thread_used_loop(Rem, al_put(Used, string:lowercase(al_str(E)), true));
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xar_thread_used_loop([al_car(E) | al_cons(al_cdr(E), Rem)], Used);
                    false -> xar_thread_used_loop(Rem, Used)
                end
            end
    end.

%% Generate a hygienic `__th_N` temporary symbol unused by both the `->>` AST and the current scope
%% rename map.
xar_thread_fresh(N, Used, Env) ->
    Nm = ("__th_" ++ al_str(N)),
    case (maps:is_key(Nm, Used) orelse
        ((not (Env =:= nil orelse Env =:= [])) andalso
            (not al_null(maps:get(Nm, xar_env_rmap(Env), nil))))) of
        true -> xar_thread_fresh(al_wrap((N + 1)), Used, Env);
        false -> {values, al_sym(Nm), al_wrap((N + 1)), al_put(Used, Nm, true)}
    end.

%% Append the threaded temporary as the last argument of one `->>` step, raising on invalid step
%% syntax.
xar_thread_apply_step(St, Tsym) ->
    case (not al_truthy(xar_thread_step_ok_p(St))) of
        true -> error(("Invalid ->> step: " ++ format_sexp(St)));
        false -> case is_atom(St) of
            true -> [St, Tsym];
            false -> (St ++ [Tsym])
        end
    end.

%% Desugar `->>` steps into a sequential `let*` chain of hygienic `__th_N` bindings matching the
%% compiler.
xar_desugar_thread_steps(Steps, Prev, N, Used, Env, Acc) ->
    Applied = xar_thread_apply_step(al_car(Steps), Prev),
    case al_null(al_cdr(Steps)) of
        true -> ['let*', lists:reverse(Acc), Applied];
        false ->
            {values, Nsym, N1, U1} = xar_thread_fresh(N, Used, Env),
            xar_desugar_thread_steps(al_cdr(Steps), Nsym, N1, U1, Env, al_cons([Nsym, Applied], Acc))
    end.

%% Expand a thread-last `(->> init step ...)` pipeline into an equivalent `let*` form before
%% rendering.
xar_desugar_thread(Args, Env) ->
    case ((Args =:= nil orelse Args =:= []) orelse (not al_truthy(xar_proper_list_p(Args)))) of
        true -> error("Syntax error: ->> requires at least 1 argument");
        false -> case al_null(al_cdr(Args)) of
            true -> al_car(Args);
            false -> Used = xar_thread_used_loop([Args], #{}),
            {values, Tsym, N1, U1} = xar_thread_fresh(1, Used, Env),
            xar_desugar_thread_steps(al_cdr(Args), Tsym, N1, U1, Env, [[Tsym, al_car(Args)]])
        end
    end.

%% Wrap non-float-literal rendered operands in `float(...)` so Python `f64/` always takes the
%% IEEE-754 float division path inside `al_div` even on integer operands.
xar_py_float_vals(Args, Vals, Acc) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            V = al_car(Vals),
            xar_py_float_vals(
                al_cdr(Args),
                al_cdr(Vals),
                al_cons(case is_float(A) of
                    true -> V;
                    false -> ("float(" ++ V ++ ")")
                end, Acc)
            )
    end.

%% Render `fn(arg1, arg2, ...)` from an Alien argument list.
% local
% -spec xar_pjtr_m_call_list(string(), any(), any(), any(), any()) -> string().
xar_pjtr_m_call_list(Fn, Args, Env, Stbl, Lang) ->
    (Fn ++ "(" ++ string_join(xar_render_expr_list(Args, Env, Stbl, Lang, nil), ", ") ++ ")").

%% Render typed arrays, indexing, maps and scalar conversions for the shared targets.
% local
% -spec xar_render_primitive_call(any(), any(), string(), any(), integer(), any(), any(), string()) -> string().
xar_render_primitive_call(Expr, Hd, Hn, Args, N, Env, Stbl, Lang) ->
    case (al_truthy(xar_pjtr_m_str_in(
            Hn,
            ["vec-ref", "at", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"]
        )) andalso
        (N =:= 2)) of
        true -> V0 = xar_render_expr(al_car(Args), Env, Stbl, Lang),
        I = xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang),
        LitOk = case is_number(al_car(al_cdr(Args))) of
            true ->
                case (al_car(al_cdr(Args)) >= 0) of true -> xar_str_eq2(Lang, "py", "rust"); false -> nil end;
            false -> nil
        end,
        case (Hn =:= "at") of
            true -> ("al_at(" ++ V0 ++ ", " ++ I ++ ")");
            false -> case al_truthy(LitOk) of
                true -> (xar_wrap_recv(V0) ++ "[" ++ I ++ "]");
                false -> ("al_vec_ref(" ++ V0 ++ ", " ++ I ++ ")")
            end
        end;
        false -> case (al_truthy(xar_pjtr_m_str_in(
                Hn,
                ["vec-make", "i64-vec-make", "f64-vec-make", "f32-vec-make", "i32-vec-make", "u8-vec-make"]
            )) andalso
            (N =:= 2)) of
            true -> Cnt = xar_render_expr(al_car(Args), Env, Stbl, Lang),
            Fill = xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang),
            JsCtor = xar_pjtr_m_str_case(
                Hn,
                [("f64-vec-make")("Float64Array"), ("f32-vec-make")("Float32Array"), ("i32-vec-make")("Int32Array"), ("u8-vec-make")("Uint8Array"), else_(nil)]
            ),
            xar_lang_case(
                Lang,
                ("([" ++ case (Hn =:= "f64-vec-make") of
                    true -> ("float(" ++ Fill ++ ")");
                    false -> Fill
                end ++ "] * " ++ xar_wrap_recv(Cnt) ++ ")"),
                case (JsCtor =:= nil orelse JsCtor =:= []) of
                    true -> ("new Array(al_idx(" ++ Cnt ++ ")).fill(" ++ Fill ++ ")");
                    false ->
                        ("new " ++ JsCtor ++ "(al_idx(" ++ Cnt ++ ")).fill(" ++ case al_truthy(xar_pjtr_m_str_in(Hn, ["u8-vec-make", "i32-vec-make", "f64-vec-make"])) of
                    true -> ("Number(" ++ Fill ++ ")");
                    false -> Fill
                end ++ ")")
                end,
                ("vec![" ++ case (Hn =:= "f64-vec-make") of
                    true -> ("(" ++ Fill ++ ") as f64");
                    false -> Fill
                end ++ "; (" ++ Cnt ++ ") as usize]")
            );
            false -> case (al_truthy(xar_pjtr_m_str_in(
                    Hn,
                    ["i64-vec-from-list", "f64-vec-from-list", "f32-vec-from-list", "i32-vec-from-list", "u8-vec-from-list"]
                )) andalso
                (N =:= 1)) of
                true -> Xs = xar_render_expr(al_car(Args), Env, Stbl, Lang),
                JsCtor_1 = xar_pjtr_m_str_case(
                    Hn,
                    [("f64-vec-from-list")("Float64Array"), ("f32-vec-from-list")("Float32Array"), ("i32-vec-from-list")("Int32Array"), ("u8-vec-from-list")("Uint8Array"), else_(nil)]
                ),
                xar_lang_case(
                    Lang,
                    case (Hn =:= "f64-vec-from-list") of
                        true -> ("[float(_x) for _x in " ++ Xs ++ "]");
                        false -> ("list(" ++ Xs ++ ")")
                    end,
                    case (JsCtor_1 =:= nil orelse JsCtor_1 =:= []) of
                        true -> ("[..." ++ Xs ++ "]");
                        false -> case al_truthy(xar_pjtr_m_str_in(Hn, ["f64-vec-from-list", "u8-vec-from-list", "i32-vec-from-list"])) of
                            true -> (JsCtor_1 ++ ".from(" ++ Xs ++ ", Number)");
                            false -> ("new " ++ JsCtor_1 ++ "(" ++ Xs ++ ")")
                        end
                    end,
                    (xar_wrap_recv(Xs) ++ ".clone()")
                );
                false -> case (al_truthy(xar_pjtr_m_str_in(Hn, ["i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"])) andalso
                    (N =:= 1)) of
                    true -> V = xar_render_expr(al_car(Args), Env, Stbl, Lang),
                    xar_lang_case(
                        Lang,
                        ("sum(" ++ V ++ ")"),
                        case (Hn =:= "i64-vec-sum") of
                            true -> (xar_wrap_recv(V) ++ ".reduce((a, b) => a + b, 0n)");
                            false -> case al_truthy(xar_str_eq2(Hn, "i32-vec-sum", "u8-vec-sum")) of
                                true -> (xar_wrap_recv(V) ++ ".reduce((a, b) => a + BigInt(b), 0n)");
                                false -> (xar_wrap_recv(V) ++ ".reduce((a, b) => a + b, 0)")
                            end
                        end,
                        case (Hn =:= "i64-vec-sum") of
                            true -> (xar_wrap_recv(V) ++ ".iter().copied().sum::<i64>()");
                            false -> case (Hn =:= "f64-vec-sum") of
                                true -> (xar_wrap_recv(V) ++ ".iter().copied().sum::<f64>()");
                                false -> case (Hn =:= "f32-vec-sum") of
                                    true -> (xar_wrap_recv(V) ++ ".iter().copied().sum::<f32>()");
                                    false -> (xar_wrap_recv(V) ++ ".iter().map(|&x| x as i64).sum::<i64>()")
                                end
                            end
                        end
                    );
                    false -> case (al_truthy(xar_str_eq2(Hn, "map-get", "get")) andalso (N =:= 2)) of
                        true -> xar_t15_pjtr_render_get(Args, Env, Stbl, Lang);
                        false -> case (al_truthy(xar_str_eq2(Hn, "map-get-or", "get-or")) andalso (N =:= 3)) of
                            true -> xar_pjtr_m_call_list("al_map_get_or", Args, Env, Stbl, Lang);
                            false -> case ((Hn =:= "map-fold") andalso (N =:= 3)) of
                                true -> xar_pjtr_m_call_list("al_map_fold", Args, Env, Stbl, Lang);
                                false -> case (al_truthy(xar_str_eq2(Hn, "vec-get-or", "pvec-get-or")) andalso (N =:= 3)) of
                                    true -> xar_pjtr_m_call_list("al_vec_get_or", Args, Env, Stbl, Lang);
                                    false -> case ((Hn =:= "list-head-or") andalso (N =:= 2)) of
                                        true -> xar_pjtr_m_call_list("al_list_head_or", Args, Env, Stbl, Lang);
                                        false -> case (al_truthy(xar_str_eq2(Hn, "map-put", "put")) andalso (N =:= 3)) of
                                            true -> xar_pjtr_m_call_list(xar_env_lookup_str("map-put", Env, Lang), Args, Env, Stbl, Lang);
                                            false -> case (al_truthy(xar_str_eq2(Hn, "map-del", "del")) andalso (N =:= 2)) of
                                                true -> xar_pjtr_m_call_list(xar_env_lookup_str("map-del", Env, Lang), Args, Env, Stbl, Lang);
                                                false -> case (al_truthy(xar_pjtr_m_str_in(Hn, ["slice", "substring", "sub"])) andalso (N =:= 3)) of
                                                    true -> S = xar_wrap_recv(xar_render_expr(al_car(Args), Env, Stbl, Lang)),
                                                    I_1 = xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang),
                                                    J = xar_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl, Lang),
                                                    case (Lang =:= "rust") of
                                                        true -> ("(&" ++ S ++ "[" ++ I_1 ++ ".." ++ J ++ "] /* approximate: byte-string sub, panics off a UTF-8 boundary */)");
                                                        false -> ("al_sub(" ++ S ++ ", " ++ I_1 ++ ", " ++ J ++ ")")
                                                    end;
                                                    false -> case (al_truthy(xar_str_eq2(Hn, "char-code-at", "byte")) andalso (N =:= 2)) of
                                                        true -> ("al_at(" ++ xar_render_expr(al_car(Args), Env, Stbl, Lang) ++ ", " ++ xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang) ++ ")");
                                                        false -> case (al_truthy(xar_pjtr_m_str_in(
                                                                Hn,
                                                                ["string-length", "vec-len", "map-len", "length", "slice-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len"]
                                                            )) andalso
                                                            (N =:= 1)) of
                                                            true -> X = xar_render_expr(al_car(Args), Env, Stbl, Lang),
                                                            case (Lang =:= "rust") of
                                                                true -> (xar_wrap_recv(X) ++ ".len()");
                                                                false -> ("al_len(" ++ X ++ ")")
                                                            end;
                                                            false -> case al_truthy(xar_str_eq2(Hn, "string-append", "cat")) of
                                                                true -> Vals = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                                                case (Lang =:= "rust") of
                                                                    true -> ("concat(" ++ string_join(Vals, ", ") ++ ")");
                                                                    false -> case (Vals =:= nil orelse Vals =:= []) of
                                                                        true -> "\"\"";
                                                                        false -> case al_null(al_cdr(Vals)) of
                                                                            true -> al_car(Vals);
                                                                            false -> ("(" ++ string_join(Vals, " + ") ++ ")")
                                                                        end
                                                                    end
                                                                end;
                                                                false -> case ((Hn =:= "str") andalso (N =:= 1)) of
                                                                    true -> X_1 = xar_render_expr(al_car(Args), Env, Stbl, Lang),
                                                                    xar_lang_case(
                                                                        Lang,
                                                                        ("str(" ++ X_1 ++ ")"),
                                                                        ("al_str(" ++ X_1 ++ ")"),
                                                                        (xar_wrap_recv(X_1) ++ ".to_string()")
                                                                    );
                                                                    false -> case (al_truthy(xar_str_eq2(Hn, "string-to-symbol", "sym")) andalso (N =:= 1)) of
                                                                        true -> (xar_env_lookup_str("string-to-symbol", Env, Lang) ++ "(" ++ xar_render_expr(al_car(Args), Env, Stbl, Lang) ++ ")");
                                                                        false -> case ((Hn =:= "int") andalso (N =:= 1)) of
                                                                            true -> X_2 = xar_render_expr(al_car(Args), Env, Stbl, Lang),
                                                                            case (Lang =:= "rust") of
                                                                                true -> ("(" ++ xar_wrap_recv(X_2) ++ " as i64)");
                                                                                false -> ("al_int(" ++ X_2 ++ ")")
                                                                            end;
                                                                            false -> xar_render_compound_call(Expr, Hd, Hn, Args, N, Env, Stbl, Lang)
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

%% Render compound and constructor calls before falling back to the scoped function.
% local
% -spec xar_render_compound_call(any(), any(), string(), any(), integer(), any(), any(), string()) -> string().
xar_render_compound_call(Expr, Hd, Hn, Args, N, Env, Stbl, Lang) ->
    case (al_truthy(xar_str_eq2(Hn, "car", "cdr")) andalso (N =:= 1)) of
        true -> xar_t15_pjtr_render_carcdr(Hn, al_car(Args), Env, Stbl, Lang);
        false -> case ((Hn =:= "cadr") andalso (N =:= 1)) of
            true -> ("head(tail(" ++ xar_render_expr(al_car(Args), Env, Stbl, Lang) ++ "))");
            false -> case ((Hn =:= "cddr") andalso (N =:= 1)) of
                true -> ("tail(tail(" ++ xar_render_expr(al_car(Args), Env, Stbl, Lang) ++ "))");
                false -> case ((Hn =:= "list") andalso (N =:= 0)) of
                    true -> xar_lit_nil(Lang);
                    false -> case al_truthy(xar_str_eq2(Hn, "list", "vec")) of
                        true -> xar_fmt_delim(
                            case (Lang =:= "rust") of
                                true -> "vec![";
                                false -> "["
                            end,
                            "]",
                            xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                            xar_lang_unit(Lang),
                            nil,
                            100
                        );
                        false -> case ((Hn =:= "make-map") andalso (N =:= 0)) of
                            true -> xar_lang_case(Lang, "{}", "new Map()", "Map::new()");
                            false -> case (Hn =:= "map") of
                                true -> xar_render_map_expr(Args, Env, Stbl, Lang);
                                false -> case ((Hn =:= "funcall") andalso (N >= 1)) of
                                    true -> F = xar_wrap_recv(xar_render_expr(al_car(Args), Env, Stbl, Lang)),
                                    Vals0 = xar_render_expr_list(al_cdr(Args), Env, Stbl, Lang, nil),
                                    RestVals = case (Lang =:= "rust") of
                                        true -> xar_rust_pack_args(Vals0, xar_lamvar_call_k(al_car(Args), Stbl));
                                        false -> Vals0
                                    end,
                                    (F ++ "(" ++ string_join(RestVals, ", ") ++ ")");
                                    false -> case ((Hn =:= "apply") andalso (N =:= 2)) of
                                        true -> F_1 = xar_wrap_recv(xar_render_expr(al_car(Args), Env, Stbl, Lang)),
                                        A = xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang),
                                        xar_lang_case(
                                            Lang,
                                            (F_1 ++ "(*" ++ xar_wrap_recv(A) ++ ")"),
                                            (F_1 ++ "(..." ++ xar_wrap_recv(A) ++ ")"),
                                            ("apply(" ++ F_1 ++ ", " ++ A ++ ")")
                                        );
                                        false -> case (Hn =:= "values") of
                                            true -> Vals = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                            case (xar_proper_list_len(Vals) =:= 1) of
                                                true -> al_car(Vals);
                                                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                                                    true -> ("[" ++ string_join(Vals, ", ") ++ "]");
                                                    false -> ("(" ++ string_join(Vals, ", ") ++ ")")
                                                end
                                            end;
                                            false -> case (al_truthy(xar_pjtr_m_str_in(
                                                    Hn,
                                                    ["let", "par-let", "let*", "mv-let", "bind", "progn", "with-arena", "cond", "case", "match", "recv-match", "lambda", "error", "catch-return", "return-val"]
                                                )) orelse
                                                al_truthy(xar_monadic_form_p(Expr))) of
                                                true -> xar_render_compound_expr(Expr, Env, Stbl, Lang);
                                                false -> case al_truthy(xar_pjtr_m_str_in(
                                                    Hn,
                                                    ["mmap-file", "f64-vec-axpy", "f64-vec-set", "f32-vec-set", "f32-vec-dot", "f32-vec-add", "f32-vec-scale", "i32-vec-set", "i32-vec-add", "i32-vec-dot", "u8-vec-set", "u8-vec-find", "xa-jit-sandbox-stats", "xa-jit-sandbox-isolated", "unix-listen", "unix-accept", "unix-connect", "unix-read-line", "unix-write", "unix-close"]
                                                )) of
                                                    true -> xar_pjtr_m_call_list(xar_env_lookup_str(Hn, Env, Lang), Args, Env, Stbl, Lang);
                                                    false -> case al_truthy(xar_t21a_call_p(Hn, Env, Stbl)) of
                                                        true -> xar_t21a_pjtr_call(Hn, Args, Env, Stbl, Lang);
                                                        false -> case al_truthy(xar_adt_ctor_head_p(Hn, Env, Stbl)) of
                                                            true -> {values, AdtKey, BaseKey, Vmem, Tmod} = xar_resolve_adt_var(Hn, Env, Stbl),
                                                            Kw = xar_env_kw(Env),
                                                            Vname = xar_lookup_pascal_in(Hn, Env, Stbl, Kw, Lang),
                                                            EnumRaw = maps:get(AdtKey, Stbl, nil),
                                                            EnumKey = case (Tmod =:= nil orelse Tmod =:= []) of
                                                                true -> EnumRaw;
                                                                false -> (Tmod ++ "/" ++ EnumRaw)
                                                            end,
                                                            Ctor = case (Lang =:= "rust") of
                                                                true -> (xar_lookup_pascal_in(EnumKey, Env, Stbl, Kw, Lang) ++ "::" ++ Vname);
                                                                false -> Vname
                                                            end,
                                                            Vals0_1 = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                                            Vals_1 = case (Lang =:= "rust") of
                                                                true -> xar_wrap_rust_box_args(Vals0_1, maps:get(("__adt_self_" ++ BaseKey), Stbl, nil), nil);
                                                                false -> Vals0_1
                                                            end,
                                                            case ((Lang =:= "rust") andalso (Vals_1 =:= nil orelse Vals_1 =:= [])) of
                                                                true -> Ctor;
                                                                false -> xar_fmt_delim((Ctor ++ "("), ")", Vals_1, xar_lang_unit(Lang), nil, 100)
                                                            end;
                                                            false -> RawHd = al_str(Hd),
                                                            Btv = case (Lang =:= "rust") of
                                                                true -> xar_rust_call_bound_tv_in(RawHd, Args, Env, Stbl);
                                                                false -> nil
                                                            end,
                                                            Fn = case (not (Btv =:= nil orelse Btv =:= [])) of
                                                                true -> (Btv ++ "::" ++ xar_sanitize_ident(xar_key_base(RawHd), "rust", xar_env_kw(Env)));
                                                                false -> xar_env_lookup_in_opt(RawHd, Env, Stbl, Lang, nil)
                                                            end,
                                                            Vals0_2 = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                                            Vals1 = case (Lang =:= "rust") of
                                                                true ->
                                                                    Vp = xar_rust_pack_args(Vals0_2, xar_varfn_call_k(RawHd, Env, Stbl, Lang)),
                                                                    Bslots = xar_t21_rust_bor_slots(RawHd, Env, Stbl),
                                                                    case (Bslots =:= nil orelse Bslots =:= []) of
                                                                        true -> Vp;
                                                                        false -> xar_t21_rust_bor_call_args(Args, Vp, Bslots, Stbl, nil)
                                                                    end;
                                                                false -> Vals0_2
                                                            end,
                                                            Vals_2 = case (not (Btv =:= nil orelse Btv =:= [])) of
                                                                true -> xar_t18b_rust_bound_args(RawHd, xar_rust_clone_bound_args_typed(Args, Vals1, Stbl, nil), Env, Stbl);
                                                                false -> case ((Lang =:= "rust") andalso
                                                                    (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                                                                    al_null(maps:get(RawHd, xar_env_rmap(Env), nil)) andalso
                                                                    ((maps:is_key("__has_traits", Stbl) andalso
                                                                            al_truthy(begin
                                                                                {values, Tl, Mlow} = xar_method_trait_in(RawHd, Env, Stbl),
                                                                                case (not (Tl =:= nil orelse Tl =:= [])) of
                                                                                    true ->
                                                                                        xar_trait_owns_method_p(Tl, Mlow, Stbl);
                                                                                    false -> nil
                                                                                end
                                                                            end)) orelse
                                                                        al_truthy(xar_t15_pjtr_rust_where_fn_p(RawHd, Env, Stbl)))) of
                                                                    true -> xar_rust_coerce_trait_str_args(Args, Vals1, Stbl, nil);
                                                                    false -> Vals1
                                                                end
                                                            end,
                                                            xar_fmt_delim((Fn ++ "("), ")", Vals_2, xar_lang_unit(Lang), nil, 100)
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

%% Resolve local call shadowing, syntax and operators before dispatching other shared-backend calls.
xar_render_builtin_expr(Expr, Env, Stbl, Lang) ->
    Hd = al_car(Expr),
    Args = al_cdr(Expr),
    Hn = al_str(Hd),
    N = xar_proper_list_len(Args),
    case (Hn =:= "__xar_t15_call") of
        true -> xar_t15_pjtr_call(Args, Env, Stbl, Lang);
        false -> case ((Lang =:= "rust") andalso (Hn =:= "__xar_t15_clone")) of
            true -> (xar_render_expr(al_car(Args), Env, Stbl, Lang) ++ ".clone()");
            false -> case (Hn =:= "__xar_t15_generic") of
                true -> xar_t15_pjtr_generic(Args, Env, Stbl, Lang);
                false -> case (Hn =:= "__xar_t18b_dyn_pack") of
                    true -> xar_t18b_pjtr_dyn_pack(Args, Env, Stbl, Lang);
                    false -> case (Hn =:= "__xar_t18b_dyn_call") of
                        true -> xar_t18b_pjtr_dyn_call(Args, Env, Stbl, Lang);
                        false -> case (Hn =:= "__xar_t21_vecop") of
                            true -> xar_t21_render_pjtr(Args, Env, Stbl, Lang);
                            false -> case ((not al_truthy(xar_special_head_p(Hn))) andalso
                                (not al_null(maps:get(Hn, xar_env_rmap(Env), nil)))) of
                                true -> Vals0 = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                Vals1 = case (Lang =:= "rust") of
                                    true ->
                                        Vp = xar_rust_pack_args(Vals0, xar_varfn_call_k(Hn, Env, Stbl, Lang)),
                                        Bslots = xar_t21_rust_bor_slots(Hn, Env, Stbl),
                                        case (Bslots =:= nil orelse Bslots =:= []) of
                                            true -> Vp;
                                            false -> xar_t21_rust_bor_call_args(Args, Vp, Bslots, Stbl, nil)
                                        end;
                                    false -> Vals0
                                end,
                                Vals = case ((Lang =:= "rust") andalso al_truthy(xar_t15_pjtr_rust_where_fn_p(Hn, Env, Stbl))) of
                                    true -> xar_rust_coerce_trait_str_args(Args, Vals1, Stbl, nil);
                                    false -> Vals1
                                end,
                                Fn = xar_env_lookup_in_opt(Hn, Env, Stbl, Lang, nil),
                                (Fn ++ "(" ++ string_join(Vals, ", ") ++ ")");
                                false -> case al_truthy(xar_fpx_builtin_p(Hn)) of
                                    true -> xar_pjtr_m_call_list(xar_fpx_helper(Hn, N, Lang), Args, Env, Stbl, Lang);
                                    false -> case (Hn =:= "quote") of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true -> xar_render_quote(al_car(Args), Lang);
                                            false -> xar_lit_nil(Lang)
                                        end;
                                        false -> case (Hn =:= "quasiquote") of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true -> xar_render_qq(al_car(Args), Env, Stbl, Lang, 1);
                                                false -> xar_lit_nil(Lang)
                                            end;
                                            false -> case ((Hn =:= "unquote") andalso (N =:= 1)) of
                                                true -> ("unquote(" ++ xar_render_expr(al_car(Args), Env, Stbl, Lang) ++ ")");
                                                false -> case ((Hn =:= "unquote-splicing") andalso (N =:= 1)) of
                                                    true -> ("unquote_splicing(" ++ xar_render_expr(al_car(Args), Env, Stbl, Lang) ++ ")");
                                                    false -> case (Hn =:= "->>") of
                                                        true -> xar_render_expr(xar_desugar_thread(Args, Env), Env, Stbl, Lang);
                                                        false -> case (Hn =:= "__xa_vec_lit") of
                                                            true -> {values, Cnt, Inner} = xar_peel_singleton_vec(Expr, 0),
                                                            case (Cnt >= 2) of
                                                                true ->
                                                                    xar_repeat_wrap(
                                                                        case (Lang =:= "rust") of
                                                                            true -> "vec![";
                                                                            false -> "["
                                                                        end,
                                                                        "]",
                                                                        Cnt,
                                                                        xar_render_expr(Inner, Env, Stbl, Lang)
                                                                    );
                                                                false ->
                                                                    InnerS = string_join(xar_render_expr_list(Args, Env, Stbl, Lang, nil), ", "),
                                                                    case (Lang =:= "rust") of
                                                                        true -> ("vec![" ++ InnerS ++ "]");
                                                                        false -> ("[" ++ InnerS ++ "]")
                                                                    end
                                                            end;
                                                            false -> case ((Hn =:= "cons") andalso (N =:= 2) andalso al_null(maps:get("cons", xar_env_rmap(Env), nil))) of
                                                                true -> {values, Cnt_1, Hs, Tail} = xar_peel_cons_chain(Expr, Env, nil, 0),
                                                                case (Cnt_1 >= 16) of
                                                                    true ->
                                                                        xar_wrap_cons_chain(
                                                                            "cons(",
                                                                            ", ",
                                                                            ")",
                                                                            xar_render_expr_list(Hs, Env, Stbl, Lang, nil),
                                                                            xar_render_expr(Tail, Env, Stbl, Lang)
                                                                        );
                                                                    false -> xar_render_primitive_call(Expr, Hd, Hn, Args, N, Env, Stbl, Lang)
                                                                end;
                                                                false -> case al_truthy(xar_str_eq2(Hn, "and", "or")) of
                                                                    true -> xar_render_andor(Hn, Args, Env, Stbl, Lang);
                                                                    false -> case ((Hn =:= "eq") andalso (N =:= 2)) of
                                                                        true -> xar_pjtr_m_call_list("al_eq", Args, Env, Stbl, Lang);
                                                                        false -> case ((Hn =:= "equal") andalso
                                                                            (N =:= 2) andalso
                                                                            ((Lang =:= "py") orelse al_truthy(xar_str_eq2(Lang, "js", "ts")))) of
                                                                            true -> xar_pjtr_m_call_list("al_equal", Args, Env, Stbl, Lang);
                                                                            false -> case ((Hn =:= "f64/") andalso (Lang =:= "py") andalso (N >= 2)) of
                                                                                true -> Vals_1 = xar_py_float_vals(Args, xar_render_expr_list(Args, Env, Stbl, Lang, nil), nil),
                                                                                xar_render_helper_fold("al_div", al_cdr(Vals_1), al_car(Vals_1));
                                                                                false -> case ((Hn =:= "/") andalso (N >= 2)) of
                                                                                    true -> Vals_2 = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                                                                    xar_render_helper_fold("al_div", al_cdr(Vals_2), al_car(Vals_2));
                                                                                    false -> case ((Hn =:= "fx/") andalso (N >= 2) andalso (not (Lang =:= "py"))) of
                                                                                        true -> Vals_3 = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                                                                        xar_fx_wrap(xar_render_helper_fold("al_div", al_cdr(Vals_3), al_car(Vals_3)));
                                                                                        false -> case (al_truthy(xar_str_eq2(Hn, "mod", "fxmod")) andalso (N >= 2) andalso (not (Lang =:= "py"))) of
                                                                                            true -> Vals_4 = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                                                                            xar_render_helper_fold("al_mod", al_cdr(Vals_4), al_car(Vals_4));
                                                                                            false -> case al_truthy(xar_raw_bool_call_p(Hn, N)) of
                                                                                                true -> xar_wrap_al_bool(xar_render_raw_bool_call(Hn, Args, N, Env, Stbl, Lang), Lang);
                                                                                                false -> case al_truthy(xar_infix_op(Hn, Lang)) of
                                                                                                    true -> xar_render_infix(Hn, Args, Env, Stbl, Lang);
                                                                                                    false -> case ((Hn =:= "if") andalso (N >= 2)) of
                                                                                                        true -> xar_render_if_expr_chain(Args, Env, Stbl, Lang, nil);
                                                                                                        false -> xar_render_primitive_call(Expr, Hd, Hn, Args, N, Env, Stbl, Lang)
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

%% Tail-recursively peel an expression-position `if`-`else` chain into O(N)-assembled conditional frames.
% local
% -spec xar_render_if_expr_chain(any(), any(), any(), any(), any()) -> string().
xar_render_if_expr_chain(Args, Env, Stbl, Lang, Frames) ->
    Fc = xar_render_cond(al_car(Args), Env, Stbl, Lang),
    Thn = xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang),
    HasEls = al_pairp(al_cdr(al_cdr(Args))),
    ElsE = case al_truthy(HasEls) of
        true -> al_car(al_cdr(al_cdr(Args)));
        false -> nil
    end,
    Frames1 = al_cons(al_vec(['or-cond', Fc, Thn]), Frames),
    case (al_truthy(HasEls) andalso
        (is_list(ElsE) andalso ElsE =/= []) andalso
        is_atom(al_car(ElsE)) andalso
        (al_str(al_car(ElsE)) =:= "if") andalso
        al_null(maps:get("if", xar_env_rmap(Env), nil)) andalso
        (xar_proper_list_len(al_cdr(ElsE)) >= 2)) of
        true -> xar_render_if_expr_chain(al_cdr(ElsE), Env, Stbl, Lang, Frames1);
        false ->
            xar_andor_chain(
                Frames1,
                case al_truthy(HasEls) of
                    true -> xar_render_expr(ElsE, Env, Stbl, Lang);
                    false -> xar_lit_nil(Lang)
                end,
                Lang
            )
    end.

%% Resolve a call head to the fixed leading parameter count of a variadic `&rest` function in scope
%% (qualified, module-local, unqualified import, or top level), or -1 when the callee is not variadic.
xar_varfn_fixed_k(Hn, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (not is_list(Hn))) of
        true -> -1;
        false ->
            N = al_len(Hn),
            Sl = case ((Hn =:= "/") orelse (Hn =:= "fx/") orelse (Hn =:= "f64/")) of
                true -> -1;
                false -> xar_last_slash_loop(Hn, 0, N, -1)
            end,
            case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                true ->
                    Pfx = string:lowercase(al_sub(Hn, 0, Sl)),
                    Meml = string:lowercase(al_sub(Hn, al_wrap((Sl + 1)), N)),
                    Al = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_aliases(Env)
                    end,
                    Tm = case (Al =:= nil orelse Al =:= []) of
                        true -> Pfx;
                        false -> al_map_get_or(Al, Pfx, Pfx)
                    end,
                    Hit = maps:get(("__varfn_" ++ Tm ++ "/" ++ Meml), Stbl, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> -1;
                        false -> Hit
                    end;
                false ->
                    Low = string:lowercase(Hn),
                    Cm = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_curmod(Env)
                    end,
                    HitCm = case (Cm =:= nil orelse Cm =:= []) of
                        true -> nil;
                        false -> maps:get(("__varfn_" ++ Cm ++ "/" ++ Low), Stbl, nil)
                    end,
                    case (not (HitCm =:= nil orelse HitCm =:= [])) of
                        true -> HitCm;
                        false ->
                            Uq = case (Env =:= nil orelse Env =:= []) of
                                true -> nil;
                                false -> xar_env_unqual(Env)
                            end,
                            Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                                true -> nil;
                                false -> maps:get(Low, Uq, nil)
                            end,
                            HitUq = case (Tm_1 =:= nil orelse Tm_1 =:= []) of
                                true -> nil;
                                false -> maps:get(("__varfn_" ++ Tm_1 ++ "/" ++ Low), Stbl, nil)
                            end,
                            Hit_1 = case (HitUq =:= nil orelse HitUq =:= []) of
                                true -> maps:get(("__varfn_" ++ Low), Stbl, nil);
                                false -> HitUq
                            end,
                            case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                                true -> -1;
                                false -> Hit_1
                            end
                    end
            end
    end.

%% Split rendered Rust call arguments into `k` fixed leading arguments plus one `vec![...]` tail, so a
%% call to a variadic `&rest` function matches the `xs: Vec<T>` parameter Rust renders for it.
xar_rust_pack_args_loop(Vals, K, Acc) ->
    case (K =< 0) of
        true -> lists:reverse(al_cons(("vec![" ++ string_join(Vals, ", ") ++ "]"), Acc));
        false -> xar_rust_pack_args_loop(al_cdr(Vals), al_wrap((K - 1)), al_cons(al_car(Vals), Acc))
    end.

%% Pack a Rust call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
%% calls that supply fewer arguments than the callee's fixed parameters.
xar_rust_pack_args(Vals, K) ->
    case ((K < 0) orelse (xar_proper_list_len(Vals) < K)) of
        true -> Vals;
        false -> xar_rust_pack_args_loop(Vals, K, nil)
    end.

%% Fixed parameter count of a variadic callee for a Rust call site, or -1 when the target is not a
%% variadic function or when a lexical binding shadows it (a shadowing binder renders under a
%% deduplicated name, so an unchanged spelling proves the call still reaches the global function).
xar_varfn_call_k(Hn, Env, Stbl, Lang) ->
    K = xar_varfn_fixed_k(Hn, Env, Stbl),
    case ((K < 0) orelse
        ((not (Env =:= nil orelse Env =:= [])) andalso
            al_truthy(begin
                U = xar_env_used(Env),
                ((not (U =:= nil orelse U =:= [])) andalso maps:is_key(("__xar_loc_" ++ Hn), U))
            end))) of
        true -> -1;
        false -> K
    end.

%% Resolve a bare variant symbol against the enclosing module, unqualified imports, and top-level ADT
%% entries, returning nil keys when the symbol names no variant.
xar_resolve_adt_var_bare(Raw, Env, Stbl) ->
    Low = string:lowercase(Raw),
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    case ((not (Cm =:= nil orelse Cm =:= [])) andalso maps:is_key(("__adt_" ++ Cm ++ "/" ++ Low), Stbl)) of
        true ->
            Bk = (Cm ++ "/" ++ Low),
            {values, ("__adt_" ++ Bk), Bk, Raw, Cm};
        false ->
            Uq = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_unqual(Env)
            end,
            Tm = case (Uq =:= nil orelse Uq =:= []) of
                true -> nil;
                false -> maps:get(Low, Uq, nil)
            end,
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso maps:is_key(("__adt_" ++ Tm ++ "/" ++ Low), Stbl)) of
                true ->
                    Bk_1 = (Tm ++ "/" ++ Low),
                    {values, ("__adt_" ++ Bk_1), Bk_1, Raw, Tm};
                false ->
                    Ak = ("__adt_" ++ Low),
                    case maps:is_key(Ak, Stbl) of
                        true -> {values, Ak, Low, Raw, nil};
                        false -> {values, nil, nil, Raw, nil}
                    end
            end
    end.

%% Decide whether a slash-bearing variant symbol is a real `module/variant` reference, so a top-level
%% variant whose own name contains a slash (`|V/a|`) is never split at that slash.
xar_adt_var_qual_p(Raw, Tm, Meml, Stbl) ->
    case al_truthy(xar_mod_has_type_p(Tm, Meml, Stbl)) of
        true -> true;
        false -> (not al_truthy(xar_top_type_p(Raw, Stbl)))
    end.

%% Resolve a variant constructor symbol across qualified, module-local, imported, and top-level ADT
%% entries in the symbol table.
xar_resolve_adt_var(Raw, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse
        maps:is_key("__no_adt", Stbl) orelse
        (not is_list(Raw))) of
        true -> {values, nil, nil, Raw, nil};
        false ->
            N = al_len(Raw),
            Sl = case ((Raw =:= "/") orelse (Raw =:= "fx/") orelse (Raw =:= "f64/")) of
                true -> -1;
                false -> xar_last_slash_loop(Raw, 0, N, -1)
            end,
            case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                true ->
                    Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
                    Mem = al_sub(Raw, al_wrap((Sl + 1)), N),
                    Meml = string:lowercase(Mem),
                    Al = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_aliases(Env)
                    end,
                    Tm = case (Al =:= nil orelse Al =:= []) of
                        true -> Pfx;
                        false -> al_map_get_or(Al, Pfx, Pfx)
                    end,
                    Bk = (Tm ++ "/" ++ Meml),
                    Ak = ("__adt_" ++ Bk),
                    case (maps:is_key(Ak, Stbl) andalso al_truthy(xar_adt_var_qual_p(Raw, Tm, Meml, Stbl))) of
                        true -> {values, Ak, Bk, Mem, Tm};
                        false -> xar_resolve_adt_var_bare(Raw, Env, Stbl)
                    end;
                false -> xar_resolve_adt_var_bare(Raw, Env, Stbl)
            end
    end.

%% Test whether a call head resolves to a declared ADT variant constructor.
xar_adt_ctor_head_p(Hn, Env, Stbl) ->
    {values, Ak, _Bk, _M, _Tm} = xar_resolve_adt_var(Hn, Env, Stbl),
    (not (Ak =:= nil orelse Ak =:= [])).

%% Test whether a bare symbol resolves to a 0-field (unit) ADT variant in the active module scope.
xar_adt_zero_field_in_p(Pat, Env, Stbl) ->
    case (is_atom(Pat) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true ->
            {values, Ak, Bk, _M, _Tm} = xar_resolve_adt_var(al_str(Pat), Env, Stbl),
            ((not (Ak =:= nil orelse Ak =:= [])) andalso al_null(maps:get(Bk, Stbl, nil)));
        false -> nil
    end.

%% Resolve a struct or ADT variant name to its canonical symbol-table key across module aliases,
%% current module, and imports.
xar_stbl_resolve_key(Hn, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            N = al_len(Hn),
            Sl = case ((Hn =:= "/") orelse (Hn =:= "fx/") orelse (Hn =:= "f64/")) of
                true -> -1;
                false -> xar_last_slash_loop(Hn, 0, N, -1)
            end,
            case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                true ->
                    Pfx = string:lowercase(al_sub(Hn, 0, Sl)),
                    Meml = string:lowercase(al_sub(Hn, al_wrap((Sl + 1)), N)),
                    Al = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_aliases(Env)
                    end,
                    Tm = case (Al =:= nil orelse Al =:= []) of
                        true -> Pfx;
                        false -> al_map_get_or(Al, Pfx, Pfx)
                    end,
                    Qk = (Tm ++ "/" ++ Meml),
                    case maps:is_key(Qk, Stbl) of
                        true -> Qk;
                        false -> nil
                    end;
                false ->
                    Low = string:lowercase(Hn),
                    Cm = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_curmod(Env)
                    end,
                    case ((not (Cm =:= nil orelse Cm =:= [])) andalso maps:is_key((Cm ++ "/" ++ Low), Stbl)) of
                        true -> (Cm ++ "/" ++ Low);
                        false ->
                            Uq = case (Env =:= nil orelse Env =:= []) of
                                true -> nil;
                                false -> xar_env_unqual(Env)
                            end,
                            Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                                true -> nil;
                                false -> maps:get(Low, Uq, nil)
                            end,
                            case ((not (Tm_1 =:= nil orelse Tm_1 =:= [])) andalso maps:is_key((Tm_1 ++ "/" ++ Low), Stbl)) of
                                true -> (Tm_1 ++ "/" ++ Low);
                                false -> case maps:is_key(Hn, Stbl) of
                                    true -> Hn;
                                    false -> case maps:is_key(Low, Stbl) of
                                        true -> Low;
                                        false -> nil
                                    end
                                end
                            end
                    end
            end
    end.

%% Return true if a struct or variant name is registered in the symbol table within the current scope.
xar_stbl_has_in_p(Hn, Env, Stbl) ->
    (not al_null(xar_stbl_resolve_key(Hn, Env, Stbl))).

%% Fetch the ordered field-name list for a resolved struct or ADT variant from the symbol table.
xar_stbl_get_fields_in(Hn, Env, Stbl) ->
    K = xar_stbl_resolve_key(Hn, Env, Stbl),
    case (K =:= nil orelse K =:= []) of
        true -> nil;
        false -> maps:get(K, Stbl, nil)
    end.

%% Fetch the ordered raw field-type list (`nil` entries for untyped fields) for a resolved struct or ADT variant.
xar_stbl_get_field_tys_in(Hn, Env, Stbl) ->
    K = xar_stbl_resolve_key(Hn, Env, Stbl),
    case (K =:= nil orelse K =:= []) of
        true -> nil;
        false -> maps:get(("__ftys_" ++ string:lowercase(K)), Stbl, nil)
    end.

%% Top-level expression renderer handling literals, symbols, zero-field ADT constructors, vectors,
%% builtin forms, and indirect calls.
xar_render_expr(Expr, Env, Stbl, Lang) ->
    case al_truthy(xar_t18_marker_p(Expr)) of
        true -> xar_t18_expr(Expr, Env, Stbl, Lang);
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> xar_lit_nil(Lang);
            false -> case ((Expr =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env), nil))) of
                true -> xar_lit_true(Lang);
                false -> case is_number(Expr) of
                    true -> xar_render_int_lit(Expr, Lang);
                    false -> case is_float(Expr) of
                        true -> xar_f64_lit(Expr, Lang);
                        false -> case is_list(Expr) of
                            true -> xar_escape_str(Expr);
                            false -> case is_atom(Expr) of
                                true -> case (al_null(maps:get(al_str(Expr), xar_env_rmap(Env), nil)) andalso
                                    al_truthy(xar_adt_zero_field_in_p(Expr, Env, Stbl))) of
                                    true ->
                                        {values, Ak, _Bk, _M, Tmod} = xar_resolve_adt_var(al_str(Expr), Env, Stbl),
                                        Kw = xar_env_kw(Env),
                                        Vname = xar_lookup_pascal_in(al_str(Expr), Env, Stbl, Kw, Lang),
                                        case (Lang =:= "rust") of
                                            true ->
                                                EnumRaw = maps:get(Ak, Stbl, nil),
                                                EnumKey = case (Tmod =:= nil orelse Tmod =:= []) of
                                                    true -> EnumRaw;
                                                    false -> (Tmod ++ "/" ++ EnumRaw)
                                                end,
                                                (xar_lookup_pascal_in(EnumKey, Env, Stbl, Kw, Lang) ++ "::" ++ Vname);
                                            false -> (Vname ++ "()")
                                        end;
                                    false -> xar_env_lookup_in(al_str(Expr), Env, Stbl, Lang)
                                end;
                                false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                                    true -> {values, Cnt, Inner} = xar_peel_singleton_vec(Expr, 0),
                                    case (Cnt >= 2) of
                                        true ->
                                            xar_repeat_wrap(
                                                case (Lang =:= "rust") of
                                                    true -> "vec![";
                                                    false -> "["
                                                end,
                                                "]",
                                                Cnt,
                                                xar_render_expr(Inner, Env, Stbl, Lang)
                                            );
                                        false ->
                                            Vals = xar_render_expr_list(xar_vec_to_list(Expr), Env, Stbl, Lang, nil),
                                            xar_fmt_delim(
                                                case (Lang =:= "rust") of
                                                    true -> "vec![";
                                                    false -> "["
                                                end,
                                                "]",
                                                Vals,
                                                xar_lang_unit(Lang),
                                                nil,
                                                100
                                            )
                                    end;
                                    false -> case (is_list(Expr) andalso Expr =/= []) of
                                        true -> Hd = al_car(Expr),
                                        case is_atom(Hd) of
                                            true -> xar_render_builtin_expr(Expr, Env, Stbl, Lang);
                                            false ->
                                                Fn = xar_wrap_recv(xar_render_expr(Hd, Env, Stbl, Lang)),
                                                Vals_1 = xar_render_expr_list(al_cdr(Expr), Env, Stbl, Lang, nil),
                                                xar_fmt_delim((Fn ++ "("), ")", Vals_1, xar_lang_unit(Lang), nil, 100)
                                        end;
                                        false -> xar_lit_nil(Lang)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Expression-mode helper for (match ...) in Python
%% Compile an Alien match pattern into an inline Python boolean test expression for expression-mode
%% `(match ...)`.
%% Compile an Alien match pattern into a host boolean condition expression for Py, JS/TS, or Rust.
% local
xar_pjtr_m_pat_cond_in(Pat, Scrut, Env, Stbl, Lang) ->
    IsPy = (Lang =:= "py"),
    IsRs = (Lang =:= "rust"),
    TLit = case al_truthy(IsPy) of
        true -> "True";
        false -> "true"
    end,
    FLit = case al_truthy(IsPy) of
        true -> "False";
        false -> "false"
    end,
    EqOp = case (al_truthy(IsPy) orelse al_truthy(IsRs)) of
        true -> " == ";
        false -> " === "
    end,
    NilChk = case al_truthy(IsPy) of
        true -> ("(" ++ Scrut ++ " is None)");
        false -> case al_truthy(IsRs) of
            true -> (xar_wrap_recv(Scrut) ++ ".is_none()");
            false -> ("(" ++ Scrut ++ " === null)")
        end
    end,
    TrueChk = case al_truthy(IsPy) of
        true -> ("(" ++ Scrut ++ " is True)");
        false -> case al_truthy(IsRs) of
            true -> ("(" ++ Scrut ++ " == true)");
            false -> ("(" ++ Scrut ++ " === true)")
        end
    end,
    case (Pat =:= nil orelse Pat =:= []) of
        true -> NilChk;
        false -> case (Pat =:= true) of
            true -> TrueChk;
            false -> case (is_number(Pat) orelse is_float(Pat)) of
                true -> case al_truthy(IsPy) of
                    true -> ("al_equal(" ++ Scrut ++ ", " ++ xar_num_lit(Pat, "py") ++ ")");
                    false -> ("(" ++ Scrut ++ EqOp ++ xar_num_lit(Pat, Lang) ++ ")")
                end;
                false -> case is_list(Pat) of
                    true -> ("(" ++ Scrut ++ EqOp ++ xar_escape_str(Pat) ++ ")");
                    false -> case is_atom(Pat) of
                        true -> Nm = al_str(Pat),
                        case (Nm =:= "nil") of
                            true -> NilChk;
                            false -> case (Nm =:= "t") of
                                true -> TrueChk;
                                false -> case al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl)) of
                                    true -> xar_pjtr_m_pat_struct_in(Nm, nil, nil, Scrut, Env, Stbl, Lang);
                                    false -> TLit
                                end
                            end
                        end;
                        false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                            true -> TLit;
                            false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                                true -> Qv = al_car(al_cdr(Pat)),
                                case al_truthy(IsPy) of
                                    true -> ("al_equal(" ++ Scrut ++ ", " ++ xar_render_quote(Qv, "py") ++ ")");
                                    false -> case ((not al_truthy(IsRs)) andalso
                                        ((is_list(Qv) andalso Qv =/= []) orelse (is_tuple(Qv) andalso element(1, Qv) =:= al_vec))) of
                                        true -> ("(al_equal(" ++ Scrut ++ ", " ++ xar_render_quote(Qv, Lang) ++ ") === true)");
                                        false -> ("(" ++ Scrut ++ EqOp ++ xar_render_quote(Qv, Lang) ++ ")")
                                    end
                                end;
                                false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= '__xa_vec_lit')) of
                                    true -> case al_truthy(IsPy) of
                                        true -> ("al_equal(" ++ Scrut ++ ", " ++ xar_render_quote(Pat, "py") ++ ")");
                                        false -> case al_truthy(IsRs) of
                                            true -> ("(" ++ Scrut ++ " == " ++ xar_render_quote(Pat, "rust") ++ ")");
                                            false -> ("(al_equal(" ++ Scrut ++ ", " ++ xar_render_quote(Pat, Lang) ++ ") === true)")
                                        end
                                    end;
                                    false -> case is_atom(al_car(Pat)) of
                                        true -> Hn = al_str(al_car(Pat)),
                                        Args = al_cdr(Pat),
                                        case (Hn =:= "or") of
                                            true -> xar_pjtr_m_pat_or_in(Args, Scrut, Env, Stbl, Lang, nil);
                                            false -> case (Hn =:= "cons") of
                                                true -> case (xar_proper_list_len(Args) =:= 2) of
                                                    true ->
                                                        xar_pjtr_m_pat_pair_in(
                                                            Scrut,
                                                            xar_pjtr_m_pat_cond_in(al_car(Args), ("head(" ++ Scrut ++ ")"), Env, Stbl, Lang),
                                                            xar_pjtr_m_pat_cond_in(al_car(al_cdr(Args)), ("tail(" ++ Scrut ++ ")"), Env, Stbl, Lang),
                                                            Lang
                                                        );
                                                    false -> FLit
                                                end;
                                                false -> case (Hn =:= "list") of
                                                    true -> xar_pjtr_m_pat_list_in(Args, Scrut, Env, Stbl, Lang);
                                                    false -> case (Hn =:= "vec") of
                                                        true -> xar_pjtr_m_pat_vec_in(Args, 0, xar_proper_list_len(Args), Scrut, Env, Stbl, Lang, nil);
                                                        false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                                            true -> xar_pjtr_m_pat_struct_in(Hn, xar_stbl_get_fields_in(Hn, Env, Stbl), Args, Scrut, Env, Stbl, Lang);
                                                            false -> FLit
                                                        end
                                                    end
                                                end
                                            end
                                        end;
                                        false -> FLit
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Combine `is_pair`/`isPair` with head and tail sub-conditions for Py, JS/TS, or Rust.
% local
xar_pjtr_m_pat_pair_in(Scrut, C0, C1, Lang) ->
    xar_lang_case(
        Lang,
        ("(is_pair(" ++ Scrut ++ ") and " ++ C0 ++ " and " ++ C1 ++ ")"),
        ("(isPair(" ++ Scrut ++ ") && " ++ C0 ++ " && " ++ C1 ++ ")"),
        xar_rust_and_parts(xar_rust_keep_nontrivial([("is_pair(" ++ Scrut ++ ")"), C0, C1], nil))
    ).

%% Combine sub-pattern tests of an `(or ...)` pattern into a host disjunction.
% local
xar_pjtr_m_pat_or_in(Pats, Scrut, Env, Stbl, Lang, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true ->
                    case (Lang =:= "py") of
                        true -> "False";
                        false -> "false"
                    end;
                false ->
                    ("(" ++ string_join(
    lists:reverse(Acc),
    case (Lang =:= "py") of
        true -> " or ";
        false -> " || "
    end
) ++ ")")
            end;
        false ->
            xar_pjtr_m_pat_or_in(
                al_cdr(Pats),
                Scrut,
                Env,
                Stbl,
                Lang,
                al_cons(xar_pjtr_m_pat_cond_in(al_car(Pats), Scrut, Env, Stbl, Lang), Acc)
            )
    end.

%% Compile a `(list ...)` pattern into nested pair checks terminated by nil check.
% local
xar_pjtr_m_pat_list_in(Pats, Scrut, Env, Stbl, Lang) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true ->
            xar_lang_case(
                Lang,
                ("(" ++ Scrut ++ " is None)"),
                ("(" ++ Scrut ++ " === null)"),
                (xar_wrap_recv(Scrut) ++ ".is_none()")
            );
        false ->
            xar_pjtr_m_pat_pair_in(
                Scrut,
                xar_pjtr_m_pat_cond_in(al_car(Pats), ("head(" ++ Scrut ++ ")"), Env, Stbl, Lang),
                xar_pjtr_m_pat_list_in(al_cdr(Pats), ("tail(" ++ Scrut ++ ")"), Env, Stbl, Lang),
                Lang
            )
    end.

%% Compile a `(vec ...)` pattern into a host vector/array type + length + per-index conjunction.
% local
xar_pjtr_m_pat_vec_in(Pats, Idx, N, Scrut, Env, Stbl, Lang, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true ->
            Hdr = xar_lang_case(
                Lang,
                ("isinstance(" ++ Scrut ++ ", list) and len(" ++ Scrut ++ ") == " ++ al_str(N)),
                ("Array.isArray(" ++ Scrut ++ ") && " ++ Scrut ++ ".length === " ++ al_str(N)),
                ("is_vec(" ++ Scrut ++ ") && " ++ xar_wrap_recv(Scrut) ++ ".len() == " ++ al_str(N))
            ),
            Rev = lists:reverse(Acc),
            Subs = case (Lang =:= "rust") of
                true -> xar_rust_keep_nontrivial(Rev, nil);
                false -> Rev
            end,
            Sep = case (Lang =:= "py") of
                true -> " and ";
                false -> " && "
            end,
            ("(" ++ string_join(al_cons(Hdr, Subs), Sep) ++ ")");
        false ->
            xar_pjtr_m_pat_vec_in(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                N,
                Scrut,
                Env,
                Stbl,
                Lang,
                al_cons(xar_pjtr_m_pat_cond_in(al_car(Pats), (Scrut ++ "[" ++ al_str(Idx) ++ "]"), Env, Stbl, Lang), Acc)
            )
    end.

%% Build field-access sub-conditions for every non-trivial field pattern of a struct or ADT match.
% local
xar_pjtr_m_pat_struct_fields_in(Fields, Args, Scrut, Env, Stbl, Lang, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            F = xar_sanitize_ident(al_str(al_car(Fields)), Lang, xar_stbl_kw(Stbl, Lang)),
            Sub = xar_pjtr_m_pat_cond_in(al_car(Args), (Scrut ++ "." ++ F), Env, Stbl, Lang),
            TLit = case (Lang =:= "py") of
                true -> "True";
                false -> "true"
            end,
            xar_pjtr_m_pat_struct_fields_in(
                al_cdr(Fields),
                al_cdr(Args),
                Scrut,
                Env,
                Stbl,
                Lang,
                case (Sub =:= TLit) of
                    true -> Acc;
                    false -> al_cons(Sub, Acc)
                end
            )
    end.

%% Compile a struct or ADT variant test with all non-trivial field sub-conditions.
xar_pjtr_m_pat_struct_in(Hn, Fields, Args, Scrut, Env, Stbl, Lang) ->
    Kw = xar_stbl_kw(Stbl, Lang),
    Hdr = xar_lang_case(
        Lang,
        ("isinstance(" ++ Scrut ++ ", " ++ xar_lookup_pascal_in(Hn, Env, Stbl, Kw, "py") ++ ")"),
        begin
            {values, AdtKey, _Bk, Vmem, Tmod} = xar_resolve_adt_var(Hn, Env, Stbl),
            case (not (AdtKey =:= nil orelse AdtKey =:= [])) of
                true ->
                    Tlow = maps:get(AdtKey, Stbl, nil),
                    Dkey = case (Tmod =:= nil orelse Tmod =:= []) of
                        true -> Tlow;
                        false -> (Tmod ++ "/" ++ Tlow)
                    end,
                    Dt = maps:get(("__adt_dtag_" ++ Dkey), Stbl, nil),
                    Dtag = case (Dt =:= nil orelse Dt =:= []) of
                        true -> "tag";
                        false -> Dt
                    end,
                    TagS = case (Lang =:= "ts") of
                        true ->
                            Qlow = case (Tmod =:= nil orelse Tmod =:= []) of
                                true -> string:lowercase(Vmem);
                                false -> (Tmod ++ "/" ++ string:lowercase(Vmem))
                            end,
                            Hit = case (Stbl =:= nil orelse Stbl =:= []) of
                                true -> nil;
                                false -> maps:get(("__pascal_" ++ Qlow), Stbl, nil)
                            end,
                            Base = case (Hit =:= nil orelse Hit =:= []) of
                                true -> xar_pascal_loop(Vmem, 0, al_len(Vmem), true, nil);
                                false -> Hit
                            end,
                            xar_fix_ident_head(Base, Kw);
                        false -> xar_lookup_pascal_in(Hn, Env, Stbl, Kw, Lang)
                    end,
                    ("(" ++ Scrut ++ " !== null && typeof " ++ Scrut ++ " === \"object\" && " ++ Scrut ++ "." ++ Dtag ++ " === " ++ xar_escape_str(TagS) ++ ")");
                false -> ("isStruct(" ++ Scrut ++ ", " ++ xar_escape_str(xar_lookup_pascal_in(Hn, Env, Stbl, Kw, Lang)) ++ ")")
            end
        end,
        begin
            {values, AdtKey_1, _Bk_1, _M, Tmod_1} = xar_resolve_adt_var(Hn, Env, Stbl),
            case (not (AdtKey_1 =:= nil orelse AdtKey_1 =:= [])) of
                true ->
                    EnumRaw = maps:get(AdtKey_1, Stbl, nil),
                    EnumKey = case (Tmod_1 =:= nil orelse Tmod_1 =:= []) of
                        true -> EnumRaw;
                        false -> (Tmod_1 ++ "/" ++ EnumRaw)
                    end,
                    Vname = xar_lookup_pascal_in(Hn, Env, Stbl, Kw, "rust"),
                    Ename = xar_lookup_pascal_in(EnumKey, Env, Stbl, Kw, "rust"),
                    case (Fields =:= nil orelse Fields =:= []) of
                        true -> ("matches!(" ++ Scrut ++ ", " ++ Ename ++ "::" ++ Vname ++ ")");
                        false -> ("matches!(" ++ Scrut ++ ", " ++ Ename ++ "::" ++ Vname ++ "(..))")
                    end;
                false -> ("is_struct(" ++ Scrut ++ ", " ++ xar_escape_str(xar_lookup_pascal_in(Hn, Env, Stbl, Kw, "rust")) ++ ")")
            end
        end
    ),
    Subs = xar_pjtr_m_pat_struct_fields_in(Fields, Args, Scrut, Env, Stbl, Lang, nil),
    Sep = case (Lang =:= "py") of
        true -> " and ";
        false -> " && "
    end,
    case (Subs =:= nil orelse Subs =:= []) of
        true -> Hdr;
        false -> ("(" ++ string_join(al_cons(Hdr, Subs), Sep) ++ ")")
    end.

%% Compile an Alien match pattern into a Python boolean condition expression.
xar_pat_expr_cond_in(Pat, Scrut, Env, Stbl) ->
    xar_pjtr_m_pat_cond_in(Pat, Scrut, Env, Stbl, "py").

%% Extract `(var-sym . access-expr)` bindings from a pattern for expression-mode `match` or `if`-chain
%% lowering.
xar_pat_collect_binds_in(Pat, Access, Env, Stbl, Lang, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> Nm = al_str(Pat),
            case ((Nm =:= "_") orelse
                (Nm =:= "nil") orelse
                (Nm =:= "t") orelse
                al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))) of
                true -> Acc;
                false -> al_cons(al_cons(Pat, Access), Acc)
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Acc;
                false -> case (is_atom(al_car(Pat)) andalso
                    ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit') orelse (al_car(Pat) =:= 'or'))) of
                    true -> Acc;
                    false -> case is_atom(al_car(Pat)) of
                        true -> Hn = al_str(al_car(Pat)),
                        Args = al_cdr(Pat),
                        case ((Hn =:= "cons") andalso (xar_proper_list_len(Args) =:= 2)) of
                            true -> Hacc = ("head(" ++ Access ++ ")"),
                            Tacc = ("tail(" ++ Access ++ ")"),
                            xar_pat_collect_binds_in(
                                al_car(al_cdr(Args)),
                                Tacc,
                                Env,
                                Stbl,
                                Lang,
                                xar_pat_collect_binds_in(al_car(Args), Hacc, Env, Stbl, Lang, Acc)
                            );
                            false -> case (Hn =:= "list") of
                                true -> xar_pat_collect_list_binds_in(Args, Access, Env, Stbl, Lang, Acc);
                                false -> case (Hn =:= "vec") of
                                    true -> xar_pat_collect_vec_binds_in(Args, 0, Access, Env, Stbl, Lang, Acc);
                                    false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                        true -> xar_pat_collect_struct_binds_in(
                                            xar_stbl_get_fields_in(Hn, Env, Stbl),
                                            Args,
                                            Access,
                                            Env,
                                            Stbl,
                                            Lang,
                                            Acc
                                        );
                                        false -> Acc
                                    end
                                end
                            end
                        end;
                        false -> Acc
                    end
                end
            end
        end
    end.

%% Recursively collect variable bindings from each element of a `(list ...)` pattern via `head`/`tail`
%% chains.
xar_pat_collect_list_binds_in(Pats, Access, Env, Stbl, Lang, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> Acc;
        false ->
            xar_pat_collect_list_binds_in(
                al_cdr(Pats),
                ("tail(" ++ Access ++ ")"),
                Env,
                Stbl,
                Lang,
                xar_pat_collect_binds_in(al_car(Pats), ("head(" ++ Access ++ ")"), Env, Stbl, Lang, Acc)
            )
    end.

%% Recursively collect variable bindings from each indexed slot of a `(vec ...)` pattern.
xar_pat_collect_vec_binds_in(Pats, Idx, Access, Env, Stbl, Lang, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> Acc;
        false ->
            xar_pat_collect_vec_binds_in(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                Access,
                Env,
                Stbl,
                Lang,
                xar_pat_collect_binds_in(al_car(Pats), (Access ++ "[" ++ al_str(Idx) ++ "]"), Env, Stbl, Lang, Acc)
            )
    end.

%% Recursively collect variable bindings from each named field of a struct/variant pattern.
xar_pat_collect_struct_binds_in(Fields, Args, Access, Env, Stbl, Lang, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Acc;
        false ->
            F = xar_sanitize_ident(al_str(al_car(Fields)), Lang, xar_stbl_kw(Stbl, Lang)),
            Facc = (Access ++ "." ++ F),
            xar_pat_collect_struct_binds_in(
                al_cdr(Fields),
                al_cdr(Args),
                Access,
                Env,
                Stbl,
                Lang,
                xar_pat_collect_binds_in(al_car(Args), Facc, Env, Stbl, Lang, Acc)
            )
    end.

%% Pattern variable set helpers (for `or`-pattern shared bindings & expansion)
xar_pat_bind_vars_in(Pat, Env, Stbl, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> Nm = al_str(Pat),
            case ((Nm =:= "_") orelse
                (Nm =:= "nil") orelse
                (Nm =:= "t") orelse
                al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))) of
                true -> Acc;
                false -> al_put(Acc, Nm, true)
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Acc;
                false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit'))) of
                    true -> Acc;
                    false -> case is_atom(al_car(Pat)) of
                        true -> xar_pats_bind_vars_in(al_cdr(Pat), Env, Stbl, Acc);
                        false -> Acc
                    end
                end
            end
        end
    end.

xar_pats_bind_vars_in(Ps, Env, Stbl, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> xar_pats_bind_vars_in(al_cdr(Ps), Env, Stbl, xar_pat_bind_vars_in(al_car(Ps), Env, Stbl, Acc))
    end.

xar_map_same_keys_loop(Ks, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Ks), B)) of
            true -> nil;
            false -> xar_map_same_keys_loop(al_cdr(Ks), B)
        end
    end.

xar_map_same_keys_p(A, B) ->
    case (al_len(A) =:= al_len(B)) of
        true ->
            xar_map_same_keys_loop(maps:keys(A), B);
        false -> nil
    end.

xar_or_same_vars_loop(Ps, V0, Env, Stbl) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> (Ps =:= nil orelse Ps =:= []);
        false -> case (not al_truthy(xar_map_same_keys_p(V0, xar_pat_bind_vars_in(al_car(Ps), Env, Stbl, #{})))) of
            true -> nil;
            false -> xar_or_same_vars_loop(al_cdr(Ps), V0, Env, Stbl)
        end
    end.

xar_or_same_vars_in_p(Ps, Env, Stbl) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false ->
            V0 = xar_pat_bind_vars_in(al_car(Ps), Env, Stbl, #{}),
            xar_or_same_vars_loop(al_cdr(Ps), V0, Env, Stbl)
    end.

xar_shared_add_vars(Ks, Rmap, Shared) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Shared;
        false ->
            K = al_car(Ks),
            V = maps:get(K, Rmap, nil),
            xar_shared_add_vars(
                al_cdr(Ks),
                Rmap,
                case (V =:= nil orelse V =:= []) of
                    true -> Shared;
                    false -> al_put(Shared, K, V)
                end
            )
    end.

xar_pat_has_or_binds_in_p(Pat, Env, Stbl) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not is_atom(al_car(Pat)))) of
        true -> nil;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> nil;
            false -> case (al_str(al_car(Pat)) =:= "or") of
                true -> (al_len(xar_pats_bind_vars_in(al_cdr(Pat), Env, Stbl, #{})) > 0);
                false -> xar_pats_has_or_binds_in_p(al_cdr(Pat), Env, Stbl)
            end
        end
    end.

xar_pats_has_or_binds_in_p(Ps, Env, Stbl) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_pat_has_or_binds_in_p(al_car(Ps), Env, Stbl)) of
            true -> true;
            false -> xar_pats_has_or_binds_in_p(al_cdr(Ps), Env, Stbl)
        end
    end.

xar_pat_cart_prepend_one(H, Tails, Acc) ->
    case (Tails =:= nil orelse Tails =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_pat_cart_prepend_one(H, al_cdr(Tails), al_cons(al_cons(H, al_car(Tails)), Acc))
    end.

xar_pat_cart_prepend(Heads, Tails, Acc) ->
    case (Heads =:= nil orelse Heads =:= []) of
        true -> Acc;
        false ->
            xar_pat_cart_prepend(
                al_cdr(Heads),
                Tails,
                xar_append_fast(Acc, xar_pat_cart_prepend_one(al_car(Heads), Tails, nil))
            )
    end.

xar_pat_expand_args(Args, Env, Stbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> [nil];
        false ->
            HAlts = xar_pat_expand_ors_in(al_car(Args), Env, Stbl),
            TAlts = xar_pat_expand_args(al_cdr(Args), Env, Stbl),
            xar_pat_cart_prepend(HAlts, TAlts, nil)
    end.

xar_pat_wrap_head(Hd, Combos, Acc) ->
    case (Combos =:= nil orelse Combos =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_pat_wrap_head(Hd, al_cdr(Combos), al_cons(al_cons(Hd, al_car(Combos)), Acc))
    end.

xar_pat_expand_or_list(Ps, Env, Stbl, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            xar_pat_expand_or_list(
                al_cdr(Ps),
                Env,
                Stbl,
                xar_append_fast(Acc, xar_pat_expand_ors_in(al_car(Ps), Env, Stbl))
            )
    end.

xar_pat_expand_ors_in(Pat, Env, Stbl) ->
    case (not al_truthy(xar_pat_has_or_binds_in_p(Pat, Env, Stbl))) of
        true -> [Pat];
        false -> case (al_str(al_car(Pat)) =:= "or") of
            true -> xar_pat_expand_or_list(al_cdr(Pat), Env, Stbl, nil);
            false -> xar_pat_wrap_head(al_car(Pat), xar_pat_expand_args(al_cdr(Pat), Env, Stbl), nil)
        end
    end.

xar_or_plain_clauses(Alts, Body, Rem) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Rem;
        false -> al_cons(al_cons(al_car(Alts), Body), xar_or_plain_clauses(al_cdr(Alts), Body, Rem))
    end.

xar_negate_cond_list(Conds, Lang, Acc) ->
    case (Conds =:= nil orelse Conds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Conds),
            Nc = case (Lang =:= "py") of
                true -> ("(not " ++ C ++ ")");
                false -> ("(!" ++ xar_wrap_recv(C) ++ ")")
            end,
            xar_negate_cond_list(al_cdr(Conds), Lang, al_cons(Nc, Acc))
    end.

xar_prepend_prev_negs(PrevConds, CondS, Lang) ->
    case (PrevConds =:= nil orelse PrevConds =:= []) of
        true -> CondS;
        false ->
            Negs = xar_negate_cond_list(lists:reverse(PrevConds), Lang, nil),
            Sep = case (Lang =:= "py") of
                true -> " and ";
                false -> " && "
            end,
            ("(" ++ string_join(xar_append_fast(Negs, [CondS]), Sep) ++ ")")
    end.

%% Split a `match` clause into `(values pattern has-guard guard-expr body-forms)`, handling optional
%% `:when` guards.
xar_split_match_clause(Cl) ->
    case ((is_list(Cl) andalso Cl =/= []) andalso
        al_pairp(al_cdr(Cl)) andalso
        al_pairp(al_cdr(al_cdr(Cl))) andalso
        is_atom(al_car(al_cdr(Cl))) andalso
        (string:lowercase(al_str(al_car(al_cdr(Cl)))) =:= ":when") andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Cl))))) of
        true -> {values, al_car(Cl), true, al_car(al_cdr(al_cdr(Cl))), al_cdr(al_cdr(al_cdr(Cl)))};
        false ->
            {values, case (is_list(Cl) andalso Cl =/= []) of
    true -> al_car(Cl);
    false -> '_'
end, nil, nil, case (is_list(Cl) andalso Cl =/= []) of
    true -> al_cdr(Cl);
    false -> [nil]
end}
    end.

%% Separate a `recv-match` clause list into pattern clauses plus an optional `(:after timeout ...)`
%% fallback.
xar_split_recv_clauses(Clauses, AccP) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> {values, lists:reverse(AccP), nil, nil, nil};
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_pairp(al_car(Cl)) andalso
                is_atom(al_car(al_car(Cl))) andalso
                (string:lowercase(al_str(al_car(al_car(Cl)))) =:= ":after")) of
                true ->
                    A0 = al_car(Cl),
                    ToE = case al_pairp(al_cdr(A0)) of
                        true -> al_car(al_cdr(A0));
                        false -> 0
                    end,
                    Abody = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    {values, lists:reverse(AccP), true, ToE, Abody};
                false -> xar_split_recv_clauses(al_cdr(Clauses), al_cons(Cl, AccP))
            end
    end.

xar_pat_is_adt_in_p(Pat, Env, Stbl) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso
        is_atom(al_car(Pat)) andalso
        (al_str(al_car(Pat)) =:= "or")) of
        true -> xar_pats_any_adt_in_p(al_cdr(Pat), Env, Stbl);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            al_truthy(xar_adt_ctor_head_p(al_str(al_car(Pat)), Env, Stbl))) of
            true -> true;
            false -> case (is_atom(Pat) andalso
                al_truthy(begin
                    Sn = string:lowercase(al_str(Pat)),
                    case (not (Sn =:= "_")) of
                        true ->
                            case (not (Sn =:= "else")) of
                                true ->
                                    case (not (Sn =:= "t")) of
                                        true ->
                                            case (not (Sn =:= "nil")) of
                                                true ->
                                                    xar_adt_ctor_head_p(al_str(Pat), Env, Stbl);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> true;
                false -> nil
            end
        end
    end.

xar_pats_any_adt_in_p(Ps, Env, Stbl) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_pat_is_adt_in_p(al_car(Ps), Env, Stbl)) of
            true -> true;
            false -> xar_pats_any_adt_in_p(al_cdr(Ps), Env, Stbl)
        end
    end.

%% Detect whether any clause in a `match` discriminates on an ADT variant (so bare `t` acts as a
%% wildcard fallback rather than boolean true).
xar_match_adt_in_p(Clauses, Env, Stbl) ->
    case ((not (is_list(Clauses) andalso Clauses =/= [])) orelse (Stbl =:= nil orelse Stbl =:= [])) of
        true -> nil;
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_match_adt_in_p(al_cdr(Clauses), Env, Stbl);
                false -> case al_truthy(xar_pat_is_adt_in_p(al_car(Cl), Env, Stbl)) of
                    true -> true;
                    false -> xar_match_adt_in_p(al_cdr(Clauses), Env, Stbl)
                end
            end
    end.

xar_py_wrap_pat_guard(Bnds, Guard, Env, Stbl) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xar_render_cond(Guard, Env, Stbl, "py");
        false ->
            {values, Ps, As, Env2} = xar_py_pat_binds_prep(Bnds, Env, nil, nil),
            Gstr = xar_render_cond(Guard, Env2, Stbl, "py"),
            ("(lambda " ++ string_join(Ps, ", ") ++ ": " ++ Gstr ++ ")(" ++ string_join(As, ", ") ++ ")")
    end.

xar_py_match_expr_or_alts(Mv, Alts, Guard, Body, Rem, Env, Stbl, IsAdt, PrevConds) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> xar_py_match_expr_loop(Mv, Rem, Env, Stbl, IsAdt);
        false ->
            Pat = al_car(Alts),
            IsWild = case (Pat =:= '_') of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
            end,
            CondS = case al_truthy(IsWild) of
                true -> "True";
                false -> xar_pat_expr_cond_in(Pat, Mv, Env, Stbl)
            end,
            Bnds = case al_truthy(IsWild) of
                true -> nil;
                false -> lists:reverse(xar_pat_collect_binds_in(Pat, Mv, Env, Stbl, "py", nil))
            end,
            BExpr = xar_py_wrap_pat_binds(Bnds, Body, Env, Stbl),
            GExpr = xar_py_wrap_pat_guard(Bnds, Guard, Env, Stbl),
            C1 = case (CondS =:= "True") of
                true -> GExpr;
                false -> ("(" ++ CondS ++ " and " ++ GExpr ++ ")")
            end,
            FullCond = xar_prepend_prev_negs(PrevConds, C1, "py"),
            ("(" ++ BExpr ++ " if " ++ FullCond ++ " else " ++ xar_py_match_expr_or_alts(
    Mv,
    al_cdr(Alts),
    Guard,
    Body,
    Rem,
    Env,
    Stbl,
    IsAdt,
    al_cons(CondS, PrevConds)
) ++ ")")
    end.

%% Tail-recursively lower expression-position `(match ...)` in Python into O(N)-assembled conditional frames.
% local
% -spec xar_py_match_expr_tail(any(), any(), any(), any(), any(), any()) -> string().
xar_py_match_expr_tail(Mv, Clauses, Env, Stbl, IsAdt, Frames) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> xar_andor_chain(Frames, "None", "py");
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_py_match_expr_tail(Mv, Rem, Env, Stbl, IsAdt, Frames);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    case al_truthy(xar_pat_has_or_binds_in_p(Pat, Env, Stbl)) of
                        true ->
                            Alts = xar_pat_expand_ors_in(Pat, Env, Stbl),
                            case al_truthy(HasG) of
                                true ->
                                    xar_andor_chain(
                                        Frames,
                                        xar_py_match_expr_or_alts(Mv, Alts, Guard, Body, Rem, Env, Stbl, IsAdt, nil),
                                        "py"
                                    );
                                false -> xar_py_match_expr_tail(Mv, xar_or_plain_clauses(Alts, Body, Rem), Env, Stbl, IsAdt, Frames)
                            end;
                        false ->
                            IsWild = case (Pat =:= '_') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                            end,
                            CondS = case al_truthy(IsWild) of
                                true -> "True";
                                false -> xar_pat_expr_cond_in(Pat, Mv, Env, Stbl)
                            end,
                            Bnds = case al_truthy(IsWild) of
                                true -> nil;
                                false -> lists:reverse(xar_pat_collect_binds_in(Pat, Mv, Env, Stbl, "py", nil))
                            end,
                            BExpr = xar_py_wrap_pat_binds(Bnds, Body, Env, Stbl),
                            GExpr = case al_truthy(HasG) of
                                true -> xar_py_wrap_pat_guard(Bnds, Guard, Env, Stbl);
                                false -> nil
                            end,
                            FullCond = case (not al_truthy(HasG)) of
                                true -> CondS;
                                false -> case (CondS =:= "True") of
                                    true -> GExpr;
                                    false -> ("(" ++ CondS ++ " and " ++ GExpr ++ ")")
                                end
                            end,
                            case ((not al_truthy(HasG)) andalso (CondS =:= "True")) of
                                true -> xar_andor_chain(Frames, BExpr, "py");
                                false ->
                                    xar_py_match_expr_tail(
                                        Mv,
                                        Rem,
                                        Env,
                                        Stbl,
                                        IsAdt,
                                        al_cons(al_vec(['or-cond', FullCond, BExpr]), Frames)
                                    )
                            end
                    end
            end
    end.

%% Lower expression-position `(match ...)` in Python into nested ternary expressions with optional
%% `:when` guards and pattern bindings.
xar_py_match_expr_loop(Mv, Clauses, Env, Stbl, IsAdt) ->
    xar_py_match_expr_tail(Mv, Clauses, Env, Stbl, IsAdt, nil).

%% Lower expression-position `(recv-match ...)` in Python using `recv()` or `recv_timeout(...)` with
%% an `:after` timeout branch.
xar_py_recv_match_expr(Args, Env, Stbl) ->
    {values, Pcls, HasAfter, ToE, Abody} = xar_split_recv_clauses(Args, nil),
    IsAdt = xar_match_adt_in_p(Pcls, Env, Stbl),
    case (not al_truthy(HasAfter)) of
        true ->
            {values, Mv, Env2} = xar_env_alloc('__xar_m', Env, "py", true),
            BodyS = xar_py_match_expr_loop(Mv, Pcls, Env2, Stbl, IsAdt),
            xar_py_fmt_iife_lambda(Mv, BodyS, "recv()");
        false ->
            {values, Msgv, Env1} = xar_env_alloc('__xar_msg', Env, "py", true),
            {values, Mv_1, Env2_1} = xar_env_alloc('__xar_m', Env1, "py", true),
            Tstr = xar_render_expr(ToE, Env, Stbl, "py"),
            AExpr = xar_render_progn_expr(Abody, Env1, Stbl, "py"),
            MExpr = case (Pcls =:= nil orelse Pcls =:= []) of
                true -> "None";
                false -> xar_py_match_expr_loop(Mv_1, Pcls, Env2_1, Stbl, IsAdt)
            end,
            ValExpr = case (Pcls =:= nil orelse Pcls =:= []) of
                true -> "None";
                false -> xar_py_fmt_iife_lambda(Mv_1, MExpr, (Msgv ++ "[1]"))
            end,
            CondBody = xar_fmt_cond_expr(("(" ++ Msgv ++ " is None)"), AExpr, ValExpr, "py"),
            xar_py_fmt_iife_lambda(Msgv, CondBody, ("recv_timeout(" ++ Tstr ++ ")"))
    end.

%% Wrap a Python expression-mode match body or guard in an immediately invoked lambda binding
%% extracted pattern variables.
xar_py_wrap_pat_binds(Bnds, Body, Env, Stbl) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xar_render_progn_expr(Body, Env, Stbl, "py");
        false ->
            {values, Ps, As, Env2} = xar_py_pat_binds_prep(Bnds, Env, nil, nil),
            Bstr = xar_render_progn_expr(Body, Env2, Stbl, "py"),
            ("(lambda " ++ string_join(Ps, ", ") ++ ": " ++ Bstr ++ ")(" ++ string_join(As, ", ") ++ ")")
    end.

%% Allocate fresh Python parameter names for extracted `(sym . access-expr)` pattern bindings.
xar_py_pat_binds_prep(Bnds, Env, AccPs, AccAs) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(AccPs), lists:reverse(AccAs), Env};
        false ->
            Sym = al_car(al_car(Bnds)),
            Aexpr = al_cdr(al_car(Bnds)),
            {values, Nm, Env2} = xar_env_alloc(Sym, Env, "py", true),
            xar_py_pat_binds_prep(al_cdr(Bnds), Env2, al_cons(Nm, AccPs), al_cons(Aexpr, AccAs))
    end.

%% Python 3.10+ native `match` statement pattern compiler
%% Test whether a pattern symbol is a variable binder rather than `_`, `nil`, `t`, or a 0-field ADT variant (a
%% top-level `else` head was already normalized to `_`).
xar_py_pat_is_var_in_p(Pat, Env, Stbl) ->
    case is_atom(Pat) of
        true ->
            begin
                Nm = al_str(Pat),
                ((not (Nm =:= "_")) andalso
                    (not (Nm =:= "nil")) andalso
                    (not (Nm =:= "t")) andalso
                    (not al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))))
            end;
        false -> nil
    end.

%% Flatten nested (cons p1 (cons p2 ... tail)) for Python PEP 634 sequence patterns.
%% Returns (values heads-list tail-pat ok-p). Valid PEP 634 tails: nil, 'nil, (list ...), _, else, or bare var.
xar_py_cons_flatten(Pat, Env, Stbl, Acc) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso
        is_atom(al_car(Pat)) andalso
        (al_str(al_car(Pat)) =:= "cons") andalso
        (xar_proper_list_len(al_cdr(Pat)) =:= 2)) of
        true -> xar_py_cons_flatten(al_car(al_cdr(al_cdr(Pat))), Env, Stbl, al_cons(al_car(al_cdr(Pat)), Acc));
        false -> case ((Pat =:= nil orelse Pat =:= []) orelse
            (is_atom(Pat) andalso (al_str(Pat) =:= "nil")) orelse
            ((is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                (al_car(Pat) =:= quote) andalso
                al_null(al_car(al_cdr(Pat))))) of
            true -> {values, lists:reverse(Acc), nil, true};
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                (al_str(al_car(Pat)) =:= "list") andalso
                al_truthy(xar_proper_list_p(al_cdr(Pat)))) of
                true -> {values, xar_append_fast(lists:reverse(Acc), al_cdr(Pat)), nil, true};
                false -> case (is_atom(Pat) andalso (al_str(Pat) =:= "_")) of
                    true -> {values, lists:reverse(Acc), '_', true};
                    false -> case al_truthy(xar_py_pat_is_var_in_p(Pat, Env, Stbl)) of
                        true -> {values, lists:reverse(Acc), Pat, true};
                        false -> {values, nil, nil, nil}
                    end
                end
            end
        end
    end.

%% Python PEP 634 `case 0:` / `case 1:` / `case 1.0:` uses `==`, conflating bool/int/float.
%% Reject bare and quoted numeric literals here so Python falls back to the `al_equal` if-chain!
%% Check whether a pattern can be compiled directly to a Python 3.10+ `match`/`case` pattern without
%% losing semantics or PEP 634 irrefutability rules (`_` and `else` are only valid when `is-last`).
xar_py_pat_can_match_in_p(Pat, Env, Stbl, IsLast) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse (Pat =:= true) orelse is_list(Pat)) of
        true -> true;
        false -> case (is_number(Pat) orelse is_float(Pat)) of
            true -> nil;
            false -> case is_atom(Pat) of
                true -> Nm = al_str(Pat),
                case (Nm =:= "nil") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (Nm =:= "t") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case xar_adt_zero_field_in_p(Pat, Env, Stbl) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        IsLast
                                end
                        end
                end;
                false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                    true -> nil;
                    false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                        true -> (is_atom(al_car(al_cdr(Pat))) orelse
                            al_null(al_car(al_cdr(Pat))) orelse
                            (al_car(al_cdr(Pat)) =:= true) orelse
                            is_list(al_car(al_cdr(Pat))));
                        false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= '__xa_vec_lit')) of
                            true -> nil;
                            false -> case is_atom(al_car(Pat)) of
                                true -> Hn = al_str(al_car(Pat)),
                                Args = al_cdr(Pat),
                                case (Hn =:= "or") of
                                    true -> case al_truthy(xar_or_same_vars_in_p(Args, Env, Stbl)) of
                                        true ->
                                            case al_truthy(xar_py_pats_no_quote_p(Args)) of
                                                true ->
                                                    xar_py_pats_can_match_or_in_p(Args, Env, Stbl, IsLast);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> case (Hn =:= "cons") of
                                        true -> case (xar_proper_list_len(Args) =:= 2) of
                                            true ->
                                                {values, Heads, _Tail, OkF} = xar_py_cons_flatten(Pat, Env, Stbl, nil),
                                                case al_truthy(OkF) of
                                                    true ->
                                                        xar_py_pats_can_match_in_p(Heads, Env, Stbl, true);
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                        false -> case al_truthy(xar_str_eq2(Hn, "list", "vec")) of
                                            true -> xar_py_pats_can_match_in_p(Args, Env, Stbl, true);
                                            false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                                true -> case (xar_proper_list_len(Args) =:= xar_proper_list_len(xar_stbl_get_fields_in(Hn, Env, Stbl))) of
                                                    true ->
                                                        xar_py_pats_can_match_in_p(Args, Env, Stbl, true);
                                                    false -> nil
                                                end;
                                                false -> nil
                                            end
                                        end
                                    end
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Verify that every sub-pattern in a list is eligible for Python native `match`/`case` compilation.
xar_py_pats_can_match_in_p(Ps, Env, Stbl, IsLast) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_truthy(xar_py_pat_can_match_in_p(al_car(Ps), Env, Stbl, IsLast)) of
                true -> xar_py_pats_can_match_in_p(al_cdr(Ps), Env, Stbl, IsLast);
                false -> nil
            end
        end
    end.

%% Verify `or` sub-patterns under PEP 634: irrefutable patterns are only allowed in the final alternative
%% when the `or` itself is in final/guarded position.
xar_py_pats_can_match_or_in_p(Ps, Env, Stbl, IsLast) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_null(al_cdr(Ps)) of
                true -> xar_py_pat_can_match_in_p(al_car(Ps), Env, Stbl, IsLast);
                false -> case al_truthy(xar_py_pat_can_match_in_p(al_car(Ps), Env, Stbl, nil)) of
                    true -> xar_py_pats_can_match_or_in_p(al_cdr(Ps), Env, Stbl, IsLast);
                    false -> nil
                end
            end
        end
    end.

%% Reject quoted symbols inside Python `or` patterns since they require guard temporaries unsupported
%% across `|` alternatives.
xar_py_pats_no_quote_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> (Ps =:= nil orelse Ps =:= []);
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (al_car(P) =:= quote) andalso
                al_pairp(al_cdr(P)) andalso
                is_atom(al_car(al_cdr(P)))) of
                true -> nil;
                false -> case (is_list(P) andalso P =/= []) of
                    true -> case al_truthy(xar_py_pats_no_quote_p(P)) of
                        true ->
                            xar_py_pats_no_quote_p(al_cdr(Ps));
                        false -> nil
                    end;
                    false -> xar_py_pats_no_quote_p(al_cdr(Ps))
                end
            end
    end.

%% Check every clause of a `(match ...)` for Python native `match`/`case` eligibility, rejecting
%% non-final unguarded wildcards (including ADT `t` catch-alls).
xar_py_match_all_ok_loop(Clauses, Env, Stbl, IsAdt) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    {values, Pat, HasG, _G, _B} = xar_split_match_clause(Cl),
                    AllowWild = case (Rem =:= nil orelse Rem =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            HasG
                    end,
                    case (al_truthy(IsAdt) andalso (Pat =:= true) andalso (not al_truthy(AllowWild))) of
                        true -> nil;
                        false -> case al_truthy(xar_py_pat_can_match_in_p(Pat, Env, Stbl, AllowWild)) of
                            true -> xar_py_match_all_ok_loop(Rem, Env, Stbl, IsAdt);
                            false -> nil
                        end
                    end
            end
        end
    end.

%% Determine whether an entire `(match ...)` can use Python 3.10+ native `match`/`case`, falling back
%% to `if`/`elif` otherwise.
xar_py_match_all_ok_in_p(Clauses, Env, Stbl) ->
    xar_py_match_all_ok_loop(Clauses, Env, Stbl, xar_match_adt_in_p(Clauses, Env, Stbl)).

%% Allocate an unused `_xa_mN` temporary identifier for guarding quoted-symbol patterns in Python
%% `match`.
xar_py_fresh_temp(Gid, Env) ->
    Used = xar_env_used(Env),
    Cand = ("_xa_m" ++ al_str(Gid)),
    case maps:is_key(Cand, Used) of
        true -> xar_py_fresh_temp(al_wrap((Gid + 1)), Env);
        false ->
            Nenv = al_vec([
                xar_env_rmap(Env),
                al_put(Used, Cand, true),
                xar_env_kw(Env),
                xar_env_curmod(Env),
                xar_env_aliases(Env),
                xar_env_unqual(Env)
            ]),
            {values, Cand, Nenv, al_wrap((Gid + 1))}
    end.

xar_str_list_has_p(Xs, S) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= S) of
            true -> true;
            false -> xar_str_list_has_p(al_cdr(Xs), S)
        end
    end.

xar_py_star_norm_lines(Svs, Lvl, Acc) ->
    case (Svs =:= nil orelse Svs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            V = al_car(Svs),
            xar_py_star_norm_lines(
                al_cdr(Svs),
                Lvl,
                al_cons((xar_indent(Lvl) ++ V ++ " = " ++ V ++ " or None\n"), Acc)
            )
    end.

xar_py_star_guard_args(Svs, Acc) ->
    case (Svs =:= nil orelse Svs =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_py_star_guard_args(al_cdr(Svs), al_cons(("(" ++ al_car(Svs) ++ " or None)"), Acc))
    end.

%% Compile Python `match` pattern -> (values pat-str guards-rev star-vars-rev env gid)
%% `shared` maps bound symbol names from earlier `or` alternatives to their already-allocated rendered names.
%% `stars` collects capture variable names bound via `*rest` so empty `[]` is normalized to `None` (Alien `nil`).
xar_py_compile_pat_in(Pat, Env, Stbl, Guards, Stars, Gid, Shared) ->
    case (Pat =:= nil orelse Pat =:= []) of
        true -> {values, "None", Guards, Stars, Env, Gid};
        false -> case (Pat =:= true) of
            true -> {values, "True", Guards, Stars, Env, Gid};
            false -> case (is_number(Pat) orelse is_float(Pat)) of
                true -> {values, xar_num_lit(Pat, "py"), Guards, Stars, Env, Gid};
                false -> case is_list(Pat) of
                    true -> {values, xar_escape_str(Pat), Guards, Stars, Env, Gid};
                    false -> case is_atom(Pat) of
                        true -> Nm = al_str(Pat),
                        case (Nm =:= "_") of
                            true -> {values, "_", Guards, Stars, Env, Gid};
                            false -> case (Nm =:= "nil") of
                                true -> {values, "None", Guards, Stars, Env, Gid};
                                false -> case (Nm =:= "t") of
                                    true -> {values, "True", Guards, Stars, Env, Gid};
                                    false -> case al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl)) of
                                        true -> {values, (xar_lookup_pascal_in(Nm, Env, Stbl, xar_stbl_kw(Stbl, "py"), "py") ++ "()"), Guards, Stars, Env, Gid};
                                        false -> case ((not (Shared =:= nil orelse Shared =:= [])) andalso maps:is_key(Nm, Shared)) of
                                            true -> {values, maps:get(Nm, Shared, nil), Guards, Stars, Env, Gid};
                                            false -> {values, Vn, Env2} = xar_env_alloc(Pat, Env, "py", true),
                                            {values, Vn, Guards, Stars, Env2, Gid}
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                            true -> Qv = al_car(al_cdr(Pat)),
                            case (Qv =:= nil orelse Qv =:= []) of
                                true -> {values, "None", Guards, Stars, Env, Gid};
                                false -> case (Qv =:= true) of
                                    true -> {values, "True", Guards, Stars, Env, Gid};
                                    false -> case (is_number(Qv) orelse is_float(Qv)) of
                                        true -> {values, xar_num_lit(Qv, "py"), Guards, Stars, Env, Gid};
                                        false -> case is_list(Qv) of
                                            true -> {values, xar_escape_str(Qv), Guards, Stars, Env, Gid};
                                            false -> {values, Gv, Env2_1, Gid2} = xar_py_fresh_temp(Gid, Env),
                                            Gcond = (Gv ++ " == " ++ xar_render_quote(Qv, "py")),
                                            {values, Gv, al_cons(Gcond, Guards), Stars, Env2_1, Gid2}
                                        end
                                    end
                                end
                            end;
                            false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                                true -> Hn = al_str(al_car(Pat)),
                                Args = al_cdr(Pat),
                                case (Hn =:= "or") of
                                    true -> case (Args =:= nil orelse Args =:= []) of
                                        true -> {values, "_", Guards, Stars, Env, Gid};
                                        false ->
                                            {values, P0, G1, S1, Env1, Gid1} = xar_py_compile_pat_in(al_car(Args), Env, Stbl, Guards, Stars, Gid, Shared),
                                            V0 = xar_pat_bind_vars_in(al_car(Args), Env, Stbl, #{}),
                                            OrSh = xar_shared_add_vars(
                                                maps:keys(V0),
                                                xar_env_rmap(Env1),
                                                case (Shared =:= nil orelse Shared =:= []) of
                                                    true -> #{};
                                                    false -> Shared
                                                end
                                            ),
                                            {values, Ps, G2, S2, Env2_2, Gid2_1} = xar_py_compile_pat_list_in(al_cdr(Args), Env1, Stbl, G1, S1, Gid1, OrSh, [P0]),
                                            {values, string_join(Ps, " | "), G2, S2, Env2_2, Gid2_1}
                                    end;
                                    false -> case (Hn =:= "cons") of
                                        true -> {values, Heads, TailPat, _Ok} = xar_py_cons_flatten(Pat, Env, Stbl, nil),
                                        {values, Ps_1, G1_1, S1_1, Env1_1, Gid1_1} = xar_py_compile_pat_list_in(Heads, Env, Stbl, Guards, Stars, Gid, Shared, nil),
                                        case (TailPat =:= nil orelse TailPat =:= []) of
                                            true -> {values, ("[" ++ string_join(Ps_1, ", ") ++ "]"), G1_1, S1_1, Env1_1, Gid1_1};
                                            false ->
                                                {values, Tstr, G2_1, S2_1, Env2_3, Gid2_2} = xar_py_compile_pat_in(TailPat, Env1_1, Stbl, G1_1, S1_1, Gid1_1, Shared),
                                                IsW = (Tstr =:= "_"),
                                                RestP = case al_truthy(IsW) of
                                                    true -> "*_";
                                                    false -> ("*" ++ Tstr)
                                                end,
                                                S3 = case (al_truthy(IsW) orelse al_truthy(xar_str_list_has_p(S2_1, Tstr))) of
                                                    true -> S2_1;
                                                    false -> al_cons(Tstr, S2_1)
                                                end,
                                                {values, ("[" ++ string_join(xar_append_fast(Ps_1, [RestP]), ", ") ++ "]"), G2_1, S3, Env2_3, Gid2_2}
                                        end;
                                        false -> case (Hn =:= "list") of
                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                true -> {values, "None", Guards, Stars, Env, Gid};
                                                false ->
                                                    {values, Ps_2, G2_2, S2_2, Env2_4, Gid2_3} = xar_py_compile_pat_list_in(Args, Env, Stbl, Guards, Stars, Gid, Shared, nil),
                                                    {values, ("[" ++ string_join(Ps_2, ", ") ++ "]"), G2_2, S2_2, Env2_4, Gid2_3}
                                            end;
                                            false -> case (Hn =:= "vec") of
                                                true -> {values, Ps_3, G2_3, S2_3, Env2_5, Gid2_4} = xar_py_compile_pat_list_in(Args, Env, Stbl, Guards, Stars, Gid, Shared, nil),
                                                {values, ("[" ++ string_join(Ps_3, ", ") ++ "]"), G2_3, S2_3, Env2_5, Gid2_4};
                                                false -> Sname = xar_lookup_pascal_in(Hn, Env, Stbl, xar_stbl_kw(Stbl, "py"), "py"),
                                                {values, Ps_4, G2_4, S2_4, Env2_6, Gid2_5} = xar_py_compile_pat_list_in(Args, Env, Stbl, Guards, Stars, Gid, Shared, nil),
                                                {values, (Sname ++ "(" ++ string_join(Ps_4, ", ") ++ ")"), G2_4, S2_4, Env2_6, Gid2_5}
                                            end
                                        end
                                    end
                                end;
                                false -> {values, "_", Guards, Stars, Env, Gid}
                            end
                        end
                    end
                end
            end
        end
    end.

%% Compile a list of sub-patterns for Python native `match`, threading guard expressions, lexical env,
%% and temp IDs.
xar_py_compile_pat_list_in(Pats, Env, Stbl, Guards, Stars, Gid, Shared, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> {values, lists:reverse(Acc), Guards, Stars, Env, Gid};
        false ->
            {values, Ps, G2, S2, Env2, Gid2} = xar_py_compile_pat_in(al_car(Pats), Env, Stbl, Guards, Stars, Gid, Shared),
            xar_py_compile_pat_list_in(al_cdr(Pats), Env2, Stbl, G2, S2, Gid2, Shared, al_cons(Ps, Acc))
    end.

xar_py_compile_pat(Pat, Env, Stbl, Guards, Gid) ->
    xar_py_compile_pat_in(Pat, Env, Stbl, Guards, nil, Gid, nil).

%% Emit Python 3.10+ `case <pat> [if <guards>]:` blocks for every clause of a native `match`
%% statement.
xar_render_py_match_clauses(Clauses, Mode, Lvl, Env, Stbl, IsAdt, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_py_match_clauses(Rem, Mode, Lvl, Env, Stbl, IsAdt, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    IsWild = case (Pat =:= '_') of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                    end,
                    {values, Pstr, Guards0, Stars0, Env2, _Gid} = case al_truthy(IsWild) of
                        true -> {values, "_", nil, nil, Env, 0};
                        false -> xar_py_compile_pat(Pat, Env, Stbl, nil, 0)
                    end,
                    Svs = lists:reverse(Stars0),
                    G0 = case al_truthy(HasG) of
                        true -> xar_render_cond(Guard, Env2, Stbl, "py");
                        false -> nil
                    end,
                    G1 = case (al_truthy(HasG) andalso (not (Svs =:= nil orelse Svs =:= []))) of
                        true -> ("(lambda " ++ string_join(Svs, ", ") ++ ": " ++ G0 ++ ")(" ++ string_join(xar_py_star_guard_args(Svs, nil), ", ") ++ ")");
                        false -> G0
                    end,
                    Guards = case al_truthy(HasG) of
                        true -> al_cons(G1, Guards0);
                        false -> Guards0
                    end,
                    Pad = xar_indent(Lvl),
                    Graw = case (Guards =:= nil orelse Guards =:= []) of
                        true -> "";
                        false ->
                            Gs = lists:reverse(Guards),
                            case al_null(al_cdr(Gs)) of
                                true -> al_car(Gs);
                                false -> xar_fmt_bin_chain(Gs, "and", "    ", 96)
                            end
                    end,
                    Gstr = case (Guards =:= nil orelse Guards =:= []) of
                        true -> "";
                        false -> (" if " ++ xar_indent_cont(xar_wrap_py_cond(Graw), Pad))
                    end,
                    Hdr = (Pad ++ "case " ++ Pstr ++ Gstr ++ ":\n"),
                    NormS = xar_py_star_norm_lines(Svs, al_wrap((Lvl + 1)), nil),
                    B1 = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    Bstr = (NormS ++ xar_render_stmts(B1, Mode, al_wrap((Lvl + 1)), Env2, Stbl, "py", nil)),
                    xar_render_py_match_clauses(Rem, Mode, Lvl, Env, Stbl, IsAdt, [Bstr | al_cons(Hdr, Acc)])
            end
    end.

%% JS/TS/Py-fallback `match` via clean if/else if/else chain
%% Join non-empty Rust boolean conjunction parts with ` && ` (or `"true"` when empty).
xar_rust_and_parts(Parts) ->
    case (Parts =:= nil orelse Parts =:= []) of
        true -> "true";
        false -> case al_null(al_cdr(Parts)) of
            true -> al_car(Parts);
            false -> ("(" ++ string_join(Parts, " && ") ++ ")")
        end
    end.

%% Filter out trivial `"true"` conditions from a Rust conjunction list.
xar_rust_keep_nontrivial(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_rust_keep_nontrivial(
                al_cdr(Xs),
                case (al_car(Xs) =:= "true") of
                    true -> Acc;
                    false -> al_cons(al_car(Xs), Acc)
                end
            )
    end.

%% Emit local variable binding statements (`nm = expr` / `const nm = expr` / `let nm = expr`) for a
%% matched branch's extracted fields.
xar_emit_pat_binds(Bnds, Lvl, Env, Lang, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, bytes_concat(lists:reverse(Acc))};
        false ->
            Sym = al_car(al_car(Bnds)),
            Aexpr = al_cdr(al_car(Bnds)),
            Pad = xar_lang_indent(Lang, Lvl),
            {values, Nm, Env2} = xar_env_alloc(Sym, Env, Lang, true),
            Line = case (Lang =:= "py") of
                true -> (Pad ++ Nm ++ " = " ++ Aexpr ++ "\n");
                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                    true -> (Pad ++ "const " ++ Nm ++ " = " ++ Aexpr ++ ";\n");
                    false -> (Pad ++ "let " ++ Nm ++ " = " ++ Aexpr ++ ";\n")
                end
            end,
            xar_emit_pat_binds(al_cdr(Bnds), Lvl, Env2, Lang, al_cons(Line, Acc))
    end.

%% Pair bound guard parameter names with their scrutinee access expressions for inline guard
%% evaluation.
xar_collect_guard_bind_parts(Bnds, Env2, Lang, AccP, AccA) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(AccP), lists:reverse(AccA)};
        false ->
            B = al_car(Bnds),
            Nm = xar_env_lookup(al_car(B), Env2, Lang),
            Ax = al_cdr(B),
            xar_collect_guard_bind_parts(al_cdr(Bnds), Env2, Lang, al_cons(Nm, AccP), al_cons(Ax, AccA))
    end.

%% Render a `:when` guard expression, wrapping it in an immediately invoked lambda/closure when the
%% guard references pattern binders.
xar_render_guard_with_binds(Guard, Bnds, Env2, Stbl, Lang) ->
    Gstr = xar_render_cond(Guard, Env2, Stbl, Lang),
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Gstr;
        false ->
            {values, Pnames, Accs} = xar_collect_guard_bind_parts(Bnds, Env2, Lang, nil, nil),
            case (Lang =:= "py") of
                true -> ("(lambda " ++ string_join(Pnames, ", ") ++ ": " ++ Gstr ++ ")(" ++ string_join(Accs, ", ") ++ ")");
                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                    true -> ("((" ++ string_join(Pnames, ", ") ++ ") => " ++ Gstr ++ ")(" ++ string_join(Accs, ", ") ++ ")");
                    false -> ("(|" ++ string_join(Pnames, ", ") ++ "| " ++ Gstr ++ ")(" ++ string_join(Accs, ", ") ++ ")")
                end
            end
    end.

%% Compile an `if`-chain pattern condition for any target language (returning true literal on wildcards).
xar_if_pat_cond(Pat, Scrut, Env, Stbl, Lang, IsWild) ->
    case al_truthy(IsWild) of
        true ->
            case (Lang =:= "py") of
                true -> "True";
                false -> "true"
            end;
        false -> xar_pjtr_m_pat_cond_in(Pat, Scrut, Env, Stbl, Lang)
    end.

xar_render_if_match_or_guarded(Scrut, Alts, Guard, Body, Rem, Mode, Lvl, Env, Stbl, Lang, First, IsAdt, PrevConds, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> xar_render_if_match_clauses(Scrut, Rem, Mode, Lvl, Env, Stbl, Lang, First, IsAdt, Acc);
        false ->
            Pat = al_car(Alts),
            IsWild = case (Pat =:= '_') of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
            end,
            CondBase = xar_if_pat_cond(Pat, Scrut, Env, Stbl, Lang, IsWild),
            BaseTrue = xar_str_eq2(CondBase, "True", "true"),
            Pad = xar_lang_indent(Lang, Lvl),
            Bnds = case al_truthy(IsWild) of
                true -> nil;
                false -> lists:reverse(xar_pat_collect_binds_in(Pat, Scrut, Env, Stbl, Lang, nil))
            end,
            {values, Env2, BndS} = xar_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, Lang, nil),
            Stbl2 = case al_truthy(IsWild) of
                true -> xar_stbl_clear_match_scrut(Stbl);
                false -> xar_stbl_pat_tys(Stbl, Pat, Env, Lang)
            end,
            Gstr = xar_render_guard_with_binds(Guard, Bnds, Env2, Stbl2, Lang),
            C1 = case al_truthy(BaseTrue) of
                true -> Gstr;
                false -> case (Lang =:= "py") of
                    true -> (CondBase ++ " and " ++ Gstr);
                    false -> (CondBase ++ " && " ++ Gstr)
                end
            end,
            CondS = xar_prepend_prev_negs(PrevConds, C1, Lang),
            Bstr = xar_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl2, Lang, nil),
            Hdr = xar_fmt_if_hdr(
                Pad,
                case al_truthy(First) of
                    true -> "if";
                    false -> case (Lang =:= "py") of
                        true -> "elif";
                        false -> "} else if"
                    end
                end,
                CondS,
                Lang
            ),
            xar_render_if_match_or_guarded(
                Scrut,
                al_cdr(Alts),
                Guard,
                Body,
                Rem,
                Mode,
                Lvl,
                Env,
                Stbl,
                Lang,
                nil,
                IsAdt,
                al_cons(CondBase, PrevConds),
                [Bstr | [BndS | al_cons(Hdr, Acc)]]
            )
    end.

%% Format a JS/TS/Python/Rust `if` or `else if` header line, indenting multi-line conditions cleanly.
% -spec xar_fmt_if_hdr(string(), string(), string(), string()) -> string().
xar_fmt_if_hdr(Pad, Kw, Cstr, Lang) ->
    case (Lang =:= "py") of
        true -> Wc = xar_indent_cont(xar_wrap_py_cond(Cstr), Pad),
        (Pad ++ Kw ++ " " ++ Wc ++ ":\n");
        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> (Pad ++ Kw ++ " (" ++ xar_indent_cont(Cstr, Pad) ++ ") {\n");
            false -> (Pad ++ Kw ++ " " ++ xar_indent_cont(Cstr, Pad) ++ " {\n")
        end
    end.

%% Emit sequential return-mode `if` blocks for JS/TS `match` clauses so `:when` guards use bound
%% local `const` declarations instead of giant inline arrow-function IIFEs.
xar_render_js_ret_match_clauses(Scrut, Clauses, Lvl, Env, Stbl, Lang, IsAdt, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> bytes_concat(lists:reverse(al_cons((xar_lang_indent(Lang, Lvl) ++ "return null;\n"), Acc)));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_js_ret_match_clauses(Scrut, Rem, Lvl, Env, Stbl, Lang, IsAdt, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    case al_truthy(xar_pat_has_or_binds_in_p(Pat, Env, Stbl)) of
                        true ->
                            Alts = xar_pat_expand_ors_in(Pat, Env, Stbl),
                            case al_truthy(HasG) of
                                true ->
                                    xar_render_if_match_or_guarded(
                                        Scrut,
                                        Alts,
                                        Guard,
                                        Body,
                                        Rem,
                                        "ret",
                                        Lvl,
                                        Env,
                                        Stbl,
                                        Lang,
                                        true,
                                        IsAdt,
                                        nil,
                                        Acc
                                    );
                                false ->
                                    xar_render_js_ret_match_clauses(
                                        Scrut,
                                        xar_or_plain_clauses(Alts, Body, Rem),
                                        Lvl,
                                        Env,
                                        Stbl,
                                        Lang,
                                        IsAdt,
                                        Acc
                                    )
                            end;
                        false ->
                            IsWild = case (Pat =:= '_') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                            end,
                            CondBase = xar_if_pat_cond(Pat, Scrut, Env, Stbl, Lang, IsWild),
                            BaseTrue = (CondBase =:= "true"),
                            IsElse = case (not al_truthy(HasG)) of true -> BaseTrue; false -> nil end,
                            Pad = xar_lang_indent(Lang, Lvl),
                            Pad1 = xar_lang_indent(Lang, al_wrap((Lvl + 1))),
                            Bnds = case al_truthy(IsWild) of
                                true -> nil;
                                false -> lists:reverse(xar_pat_collect_binds_in(Pat, Scrut, Env, Stbl, Lang, nil))
                            end,
                            case al_truthy(IsElse) of
                                true -> {values, Env2, Bs0} = xar_emit_pat_binds(Bnds, Lvl, Env, Lang, nil),
                                B0 = xar_render_stmts(Body, "ret", Lvl, Env2, Stbl, Lang, nil),
                                bytes_concat(lists:reverse([B0 | al_cons(Bs0, Acc)]));
                                false -> case (al_truthy(BaseTrue) andalso al_truthy(HasG)) of
                                    true -> case (Bnds =:= nil orelse Bnds =:= []) of
                                        true ->
                                            Gstr = xar_render_cond(Guard, Env, Stbl, Lang),
                                            Hdr = xar_fmt_if_hdr(Pad, "if", Gstr, Lang),
                                            Bstr = xar_render_stmts(Body, "ret", al_wrap((Lvl + 1)), Env, Stbl, Lang, nil),
                                            Blk = (Hdr ++ Bstr ++ Pad ++ "}\n"),
                                            xar_render_js_ret_match_clauses(Scrut, Rem, Lvl, Env, Stbl, Lang, IsAdt, al_cons(Blk, Acc));
                                        false ->
                                            {values, Env2_1, BndS} = xar_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, Lang, nil),
                                            Gstr_1 = xar_render_cond(Guard, Env2_1, Stbl, Lang),
                                            Ghdr = xar_fmt_if_hdr(Pad1, "if", Gstr_1, Lang),
                                            Bstr_1 = xar_render_stmts(Body, "ret", al_wrap((Lvl + 2)), Env2_1, Stbl, Lang, nil),
                                            Blk_1 = (Pad ++ "{\n" ++ BndS ++ Ghdr ++ Bstr_1 ++ Pad1 ++ "}\n" ++ Pad ++ "}\n"),
                                            xar_render_js_ret_match_clauses(Scrut, Rem, Lvl, Env, Stbl, Lang, IsAdt, al_cons(Blk_1, Acc))
                                    end;
                                    false -> {values, Env2_2, BndS_1} = xar_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, Lang, nil),
                                    Hdr_1 = xar_fmt_if_hdr(Pad, "if", CondBase, Lang),
                                    Inner = case al_truthy(HasG) of
                                        true ->
                                            Gstr_2 = xar_render_cond(Guard, Env2_2, Stbl, Lang),
                                            Ghdr_1 = xar_fmt_if_hdr(Pad1, "if", Gstr_2, Lang),
                                            Bstr_2 = xar_render_stmts(Body, "ret", al_wrap((Lvl + 2)), Env2_2, Stbl, Lang, nil),
                                            (BndS_1 ++ Ghdr_1 ++ Bstr_2 ++ Pad1 ++ "}\n");
                                        false -> (BndS_1 ++ xar_render_stmts(Body, "ret", al_wrap((Lvl + 1)), Env2_2, Stbl, Lang, nil))
                                    end,
                                    Blk_2 = (Hdr_1 ++ Inner ++ Pad ++ "}\n"),
                                    xar_render_js_ret_match_clauses(Scrut, Rem, Lvl, Env, Stbl, Lang, IsAdt, al_cons(Blk_2, Acc))
                                end
                            end
                    end
            end
    end.

%% Lower a `match` into an `if`/`elif`/`else` (or `if`/`else if`/`else`) statement chain across Python
%% fallback, JS/TS, and Rust fallback.
xar_render_if_match_clauses(Scrut, Clauses, Mode, Lvl, Env, Stbl, Lang, First, IsAdt, Acc) ->
    case (al_truthy(First) andalso
        (Acc =:= nil orelse Acc =:= []) andalso
        al_truthy(xar_str_eq2(Lang, "js", "ts")) andalso
        (Mode =:= "ret")) of
        true -> xar_render_js_ret_match_clauses(Scrut, Clauses, Lvl, Env, Stbl, Lang, IsAdt, nil);
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> case (not (Mode =:= "void")) of
                true ->
                    Pad = xar_lang_indent(Lang, Lvl),
                    RetNil = case (Lang =:= "py") of
                        true -> case al_truthy(First) of
                            true -> xar_emit_ret_str("None", Mode, Lvl, Lang);
                            false -> (Pad ++ "else:\n" ++ xar_emit_ret_str("None", Mode, al_wrap((Lvl + 1)), Lang))
                        end;
                        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                            true -> case al_truthy(First) of
                                true -> (Pad ++ "return null;\n");
                                false -> (Pad ++ "} else {\n" ++ xar_lang_indent(Lang, al_wrap((Lvl + 1))) ++ "return null;\n" ++ Pad ++ "}\n")
                            end;
                            false -> case al_truthy(First) of
                                true -> (Pad ++ "None\n");
                                false -> (Pad ++ "} else {\n" ++ xar_lang_indent(Lang, al_wrap((Lvl + 1))) ++ "None\n" ++ Pad ++ "}\n")
                            end
                        end
                    end,
                    bytes_concat(lists:reverse(al_cons(RetNil, Acc)));
                false ->
                    Cls = case ((not al_truthy(First)) andalso (not (Lang =:= "py"))) of
                        true -> al_cons((xar_lang_indent(Lang, Lvl) ++ "}\n"), Acc);
                        false -> Acc
                    end,
                    bytes_concat(lists:reverse(Cls))
            end;
            false -> Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_if_match_clauses(Scrut, Rem, Mode, Lvl, Env, Stbl, Lang, First, IsAdt, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    case al_truthy(xar_pat_has_or_binds_in_p(Pat, Env, Stbl)) of
                        true ->
                            Alts = xar_pat_expand_ors_in(Pat, Env, Stbl),
                            case al_truthy(HasG) of
                                true ->
                                    xar_render_if_match_or_guarded(
                                        Scrut,
                                        Alts,
                                        Guard,
                                        Body,
                                        Rem,
                                        Mode,
                                        Lvl,
                                        Env,
                                        Stbl,
                                        Lang,
                                        First,
                                        IsAdt,
                                        nil,
                                        Acc
                                    );
                                false ->
                                    xar_render_if_match_clauses(
                                        Scrut,
                                        xar_or_plain_clauses(Alts, Body, Rem),
                                        Mode,
                                        Lvl,
                                        Env,
                                        Stbl,
                                        Lang,
                                        First,
                                        IsAdt,
                                        Acc
                                    )
                            end;
                        false ->
                            IsWild = case (Pat =:= '_') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                            end,
                            CondBase = xar_if_pat_cond(Pat, Scrut, Env, Stbl, Lang, IsWild),
                            BaseTrue = xar_str_eq2(CondBase, "True", "true"),
                            IsElse = case (not al_truthy(HasG)) of true -> BaseTrue; false -> nil end,
                            Pad_1 = xar_lang_indent(Lang, Lvl),
                            Bnds = case al_truthy(IsWild) of
                                true -> nil;
                                false -> lists:reverse(xar_pat_collect_binds_in(Pat, Scrut, Env, Stbl, Lang, nil))
                            end,
                            {values, Env2, BndS} = xar_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, Lang, nil),
                            Stbl2 = case al_truthy(IsWild) of
                                true -> xar_stbl_clear_match_scrut(Stbl);
                                false -> xar_stbl_pat_tys(Stbl, Pat, Env, Lang)
                            end,
                            Gstr = case al_truthy(HasG) of
                                true -> xar_render_guard_with_binds(Guard, Bnds, Env2, Stbl2, Lang);
                                false -> nil
                            end,
                            CondS = case (not al_truthy(HasG)) of
                                true -> CondBase;
                                false -> case al_truthy(BaseTrue) of
                                    true -> Gstr;
                                    false -> case (Lang =:= "py") of
                                        true -> xar_fmt_bin_chain([CondBase, Gstr], "and", "    ", 96);
                                        false -> xar_fmt_bin_chain([CondBase, Gstr], "&&", xar_lang_unit(Lang), 96)
                                    end
                                end
                            end,
                            Bstr = xar_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl2, Lang, nil),
                            case (Lang =:= "py") of
                                true -> Hdr = case (al_truthy(First) andalso al_truthy(IsElse)) of
                                    true -> nil;
                                    false -> case al_truthy(First) of
                                        true -> xar_fmt_if_hdr(Pad_1, "if", CondS, "py");
                                        false -> case al_truthy(IsElse) of
                                            true -> (Pad_1 ++ "else:\n");
                                            false -> xar_fmt_if_hdr(Pad_1, "elif", CondS, "py")
                                        end
                                    end
                                end,
                                case (Hdr =:= nil orelse Hdr =:= []) of
                                    true -> B0 = xar_render_stmts(Body, Mode, Lvl, Env2, Stbl2, Lang, nil),
                                    {values, _E, Bs0} = xar_emit_pat_binds(Bnds, Lvl, Env, Lang, nil),
                                    bytes_concat(lists:reverse([B0 | al_cons(Bs0, Acc)]));
                                    false -> case al_truthy(IsElse) of
                                        true -> bytes_concat(lists:reverse([Bstr | [BndS | al_cons(Hdr, Acc)]]));
                                        false -> xar_render_if_match_clauses(
                                            Scrut,
                                            Rem,
                                            Mode,
                                            Lvl,
                                            Env,
                                            Stbl,
                                            Lang,
                                            nil,
                                            IsAdt,
                                            [Bstr | [BndS | al_cons(Hdr, Acc)]]
                                        )
                                    end
                                end;
                                false -> case (al_truthy(First) andalso al_truthy(IsElse)) of
                                    true -> {values, _E_1, Bs0_1} = xar_emit_pat_binds(Bnds, Lvl, Env, Lang, nil),
                                    B0_1 = xar_render_stmts(Body, Mode, Lvl, Env2, Stbl2, Lang, nil),
                                    bytes_concat(lists:reverse([B0_1 | al_cons(Bs0_1, Acc)]));
                                    false -> Hdr_1 = case al_truthy(First) of
                                        true -> xar_fmt_if_hdr(Pad_1, "if", CondS, Lang);
                                        false -> case al_truthy(IsElse) of
                                            true -> (Pad_1 ++ "} else {\n");
                                            false -> xar_fmt_if_hdr(Pad_1, "} else if", CondS, Lang)
                                        end
                                    end,
                                    case al_truthy(IsElse) of
                                        true ->
                                            Endb = (Pad_1 ++ "}\n"),
                                            bytes_concat(lists:reverse([Endb | [Bstr | [BndS | al_cons(Hdr_1, Acc)]]]));
                                        false ->
                                            xar_render_if_match_clauses(
                                                Scrut,
                                                Rem,
                                                Mode,
                                                Lvl,
                                                Env,
                                                Stbl,
                                                Lang,
                                                nil,
                                                IsAdt,
                                                [Bstr | [BndS | al_cons(Hdr_1, Acc)]]
                                            )
                                    end
                                end
                            end
                    end
            end
        end
    end.

%% Rust native `match` pattern check & compiler
%% Check whether a pattern can be lowered to a native Rust `match` arm (literals, wildcards, `or`,
%% structs/ADT variants).
xar_rust_pat_ok_in_p(Pat, Env, Stbl, IsLast) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        al_truthy(xar_finite_f64_p(Pat)) orelse
        is_list(Pat)) of
        true -> true;
        false -> case is_atom(Pat) of
            true -> Nm = al_str(Pat),
            case (Nm =:= "_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Nm =:= "nil") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Nm =:= "t") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xar_adt_zero_field_in_p(Pat, Env, Stbl) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            IsLast
                                    end
                            end
                    end
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> nil;
                false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit'))) of
                    true -> nil;
                    false -> case is_atom(al_car(Pat)) of
                        true -> Hn = al_str(al_car(Pat)),
                        Args = al_cdr(Pat),
                        case (Hn =:= "or") of
                            true -> case al_truthy(xar_or_same_vars_in_p(Args, Env, Stbl)) of
                                true ->
                                    xar_rust_pats_ok_in_p(Args, Env, Stbl, IsLast);
                                false -> nil
                            end;
                            false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                true -> case (xar_proper_list_len(Args) =:= xar_proper_list_len(xar_stbl_get_fields_in(Hn, Env, Stbl))) of
                                    true ->
                                        xar_rust_pats_ok_in_p(Args, Env, Stbl, true);
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Verify that every sub-pattern in a list is eligible for native Rust `match` compilation.
xar_rust_pats_ok_in_p(Ps, Env, Stbl, IsLast) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_truthy(xar_rust_pat_ok_in_p(al_car(Ps), Env, Stbl, IsLast)) of
                true -> xar_rust_pats_ok_in_p(al_cdr(Ps), Env, Stbl, IsLast);
                false -> nil
            end
        end
    end.

%% Determine whether all clauses of a `match` can use native Rust `match` syntax rather than an
%% `if`/`else if` fallback.
xar_rust_match_all_ok_in_p(Clauses, Env, Stbl) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    {values, Pat, HasG, _G, _B} = xar_split_match_clause(Cl),
                    case al_truthy(xar_rust_pat_ok_in_p(
                        Pat,
                        Env,
                        Stbl,
                        case (Rem =:= nil orelse Rem =:= []) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                HasG
                        end
                    )) of
                        true -> xar_rust_match_all_ok_in_p(Rem, Env, Stbl);
                        false -> nil
                    end
            end
        end
    end.

%% Compile a pattern into native Rust `match` pattern syntax, qualifying ADT variants with
%% `Enum::Variant`.
xar_rust_compile_pat_in(Pat, Env, Stbl, Shared) ->
    case (Pat =:= nil orelse Pat =:= []) of
        true -> {values, "None", Env};
        false -> case (Pat =:= true) of
            true -> {values, "true", Env};
            false -> case (is_number(Pat) orelse is_float(Pat)) of
                true -> {values, xar_num_lit(Pat, "rust"), Env};
                false -> case is_list(Pat) of
                    true -> {values, xar_escape_str(Pat), Env};
                    false -> case is_atom(Pat) of
                        true -> Nm = al_str(Pat),
                        case (Nm =:= "_") of
                            true -> {values, "_", Env};
                            false -> case (Nm =:= "nil") of
                                true -> {values, "None", Env};
                                false -> case (Nm =:= "t") of
                                    true -> {values, "true", Env};
                                    false -> case al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl)) of
                                        true -> {values, Ak, _Bk, _M, Tmod} = xar_resolve_adt_var(Nm, Env, Stbl),
                                        Kw = xar_stbl_kw(Stbl, "rust"),
                                        Sname = xar_lookup_pascal_in(Nm, Env, Stbl, Kw, "rust"),
                                        EnumRaw = maps:get(Ak, Stbl, nil),
                                        EnumKey = case (Tmod =:= nil orelse Tmod =:= []) of
                                            true -> EnumRaw;
                                            false -> (Tmod ++ "/" ++ EnumRaw)
                                        end,
                                        {values, (xar_lookup_pascal_in(EnumKey, Env, Stbl, Kw, "rust") ++ "::" ++ Sname), Env};
                                        false -> case ((not (Shared =:= nil orelse Shared =:= [])) andalso maps:is_key(Nm, Shared)) of
                                            true -> {values, maps:get(Nm, Shared, nil), Env};
                                            false -> {values, Vn, Env2} = xar_env_alloc(Pat, Env, "rust", true),
                                            {values, Vn, Env2}
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                            true -> Hn = al_str(al_car(Pat)),
                            Args = al_cdr(Pat),
                            case (Hn =:= "or") of
                                true ->
                                    case (Args =:= nil orelse Args =:= []) of
                                        true -> {values, "_", Env};
                                        false ->
                                            {values, P0, Env1} = xar_rust_compile_pat_in(al_car(Args), Env, Stbl, Shared),
                                            V0 = xar_pat_bind_vars_in(al_car(Args), Env, Stbl, #{}),
                                            OrSh = xar_shared_add_vars(
                                                maps:keys(V0),
                                                xar_env_rmap(Env1),
                                                case (Shared =:= nil orelse Shared =:= []) of
                                                    true -> #{};
                                                    false -> Shared
                                                end
                                            ),
                                            {values, Ps, Env2_1} = xar_rust_compile_pat_list_in(al_cdr(Args), Env1, Stbl, OrSh, [P0]),
                                            {values, string_join(Ps, " | "), Env2_1}
                                    end;
                                false ->
                                    {values, Ak_1, _Bk_1, _M_1, Tmod_1} = xar_resolve_adt_var(Hn, Env, Stbl),
                                    Kw_1 = xar_stbl_kw(Stbl, "rust"),
                                    Sname_1 = xar_lookup_pascal_in(Hn, Env, Stbl, Kw_1, "rust"),
                                    Ctor = case (not (Ak_1 =:= nil orelse Ak_1 =:= [])) of
                                        true ->
                                            EnumRaw_1 = maps:get(Ak_1, Stbl, nil),
                                            EnumKey_1 = case (Tmod_1 =:= nil orelse Tmod_1 =:= []) of
                                                true -> EnumRaw_1;
                                                false -> (Tmod_1 ++ "/" ++ EnumRaw_1)
                                            end,
                                            (xar_lookup_pascal_in(EnumKey_1, Env, Stbl, Kw_1, "rust") ++ "::" ++ Sname_1);
                                        false -> Sname_1
                                    end,
                                    case ((Ak_1 =:= nil orelse Ak_1 =:= []) andalso al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl))) of
                                        true ->
                                            xar_rust_compile_struct_pat(
                                                Sname_1,
                                                xar_stbl_get_fields_in(Hn, Env, Stbl),
                                                Args,
                                                Env,
                                                Stbl,
                                                Shared,
                                                Kw_1
                                            );
                                        false ->
                                            {values, Ps_1, Env2_2} = xar_rust_compile_pat_list_in(Args, Env, Stbl, Shared, nil),
                                            case ((not (Ak_1 =:= nil orelse Ak_1 =:= [])) andalso (Ps_1 =:= nil orelse Ps_1 =:= [])) of
                                                true -> {values, Ctor, Env2_2};
                                                false -> {values, (Ctor ++ "(" ++ string_join(Ps_1, ", ") ++ ")"), Env2_2}
                                            end
                                    end
                            end;
                            false -> {values, "_", Env}
                        end
                    end
                end
            end
        end
    end.

%% Compile the `field: subpattern` items of a Rust braced struct pattern, threading lexical variable
%% allocations across sub-patterns.
xar_rust_struct_pat_items(Fields, Args, Env, Stbl, Shared, Kw, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            {values, Ps, Env2} = xar_rust_compile_pat_in(al_car(Args), Env, Stbl, Shared),
            Fnm = xar_sanitize_ident(al_str(al_car(Fields)), "rust", Kw),
            Item = case (Fnm =:= Ps) of
                true -> Fnm;
                false -> (Fnm ++ ": " ++ Ps)
            end,
            xar_rust_struct_pat_items(al_cdr(Fields), al_cdr(Args), Env2, Stbl, Shared, Kw, al_cons(Item, Acc))
    end.

%% Render a declared struct as a Rust braced `Name { field: pat, .. }` pattern, since rendered Alien
%% structs are named-field structs and never tuple structs.
xar_rust_compile_struct_pat(Sname, Fields, Args, Env, Stbl, Shared, Kw) ->
    {values, Items, Env2} = xar_rust_struct_pat_items(Fields, Args, Env, Stbl, Shared, Kw, nil),
    Partial = (xar_proper_list_len(Args) < xar_proper_list_len(Fields)),
    All = case al_truthy(Partial) of
        true -> (Items ++ [".."]);
        false -> Items
    end,
    case (All =:= nil orelse All =:= []) of
        true -> {values, (Sname ++ " {}"), Env2};
        false -> {values, (Sname ++ " { " ++ string_join(All, ", ") ++ " }"), Env2}
    end.

%% Compile a list of sub-patterns for Rust `match`, threading lexical variable allocations.
xar_rust_compile_pat_list_in(Pats, Env, Stbl, Shared, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            {values, Ps, Env2} = xar_rust_compile_pat_in(al_car(Pats), Env, Stbl, Shared),
            xar_rust_compile_pat_list_in(al_cdr(Pats), Env2, Stbl, Shared, al_cons(Ps, Acc))
    end.

xar_rust_compile_pat(Pat, Env, Stbl) ->
    xar_rust_compile_pat_in(Pat, Env, Stbl, nil).

%% Emit Rust `match` arms with optional `if` guards and an exhaustive `_ => ...` fallback when the
%% last arm is guarded.
xar_render_rust_match_clauses(Clauses, Mode, Lvl, Env, Stbl, IsAdt, LastGuarded, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Acc2 = case al_truthy(LastGuarded) of
                true ->
                    al_cons((xar_indent(Lvl) ++ "_ => " ++ case (Mode =:= "void") of
    true -> "{}\n";
    false -> "None\n"
end), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_rust_match_clauses(Rem, Mode, Lvl, Env, Stbl, IsAdt, LastGuarded, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    IsWild = case (Pat =:= '_') of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                    end,
                    {values, Pstr, Env2} = case al_truthy(IsWild) of
                        true -> {values, "_", Env};
                        false -> xar_rust_compile_pat(Pat, Env, Stbl)
                    end,
                    Stbl2 = case al_truthy(IsWild) of
                        true -> xar_stbl_clear_match_scrut(Stbl);
                        false -> xar_stbl_pat_tys(Stbl, Pat, Env, "rust")
                    end,
                    Pad = xar_indent(Lvl),
                    Gpart = case al_truthy(HasG) of
                        true -> (" if " ++ xar_render_cond(Guard, Env2, Stbl2, "rust"));
                        false -> ""
                    end,
                    Hdr = (Pad ++ Pstr ++ Gpart ++ " => {\n"),
                    B1 = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    Bstr = xar_render_stmts(B1, Mode, al_wrap((Lvl + 1)), Env2, Stbl2, "rust", nil),
                    Endb = (Pad ++ "}\n"),
                    xar_render_rust_match_clauses(
                        Rem,
                        Mode,
                        Lvl,
                        Env,
                        Stbl,
                        IsAdt,
                        HasG,
                        [Endb | [Bstr | al_cons(Hdr, Acc)]]
                    )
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

al_equal(A, B) -> A =:= B.

al_eq(A, B) -> A =:= B.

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

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

