% [Alien pure view (erlang) | 120 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_vlin_p/1, xa_vlin_key/1, xa_vlin_parts/1, xa_vlin_in_bound_p/2, xa_vlin_insert/5, xa_vlin_insert_all/2, xa_vlin_coeffs_in_bound_p/2, xa_vlin_collapse/2, xa_vlin_pack/2, xa_vlin_scale_terms/3, xa_vlin_work_add/2, xa_vlin_work_scale/2, xa_vlin_work_slot/1, xa_vlin_add/2, xa_vlin_sub/2, xa_vlin_scale/2, xa_vlin_budget_error/1, xa_vlin_negative_error/1, xa_vlin_scan/5, xa_vlin_push_nodes/3, xa_vlin_parse_work/3, xa_vlin_parse_sum/4, xa_vlin_parse_op/3, xa_vlin_parse_data/2, xa_vlin_parse/1, xa_vlin_name/1, xa_vlin_sum_tail/3, xa_vlin_sum_tree/1, xa_vlin_print_terms/3, xa_vlin_user_tree/1, xa_vlin_fmt_user/1, xa_vlin_desc_suffix/1, xa_vlin_desc_suffix_p/1, xa_vlin_desc_parse/1, xa_vlin_work_nonneg_p/1, xa_vlin_terms_nonneg_p/1, xa_vlin_nonneg_syn_p/1, xa_vlin_nonneg_facts/2, xa_vlin_nonneg_p/2, xa_vlin_check_record_fields/1, xa_vlin_check_names/6, xa_vlin_norm_len/6, xa_vlin_role_items/2, xa_vlin_raw_name/4, xa_vlin_raw_terms/5, xa_vlin_raw_len/4, xa_vlin_ptype_lin/1, xa_vlin_ptype_union_p/1, xa_vlin_union_slots/2, xa_vlin_ptype_slots/1, xa_vlin_union_occs/3, xa_vlin_chk_anchored/3, xa_vlin_chk_anchor_names/3, xa_vlin_chk_param_anchors/3, xa_vlin_check_signature/5, xa_vlin_direct_p/2, xa_vlin_atomic_anchors/3, xa_vlin_mentioned_p/2, xa_vlin_self_anchor/3, xa_vlin_anchor_atoms/3, xa_vlin_anchor_selves/3, xa_vlin_anchor_map/3, xa_vlin_anchor_value/3, xa_vlin_guard_terms/4, xa_vlin_guard_sum/2, xa_vlin_guard_expr/2, xa_vlin_self_guard/2, xa_vlin_param_relation/2, xa_vlin_return_pre/2, xa_vlin_param_guards/4, xa_vlin_wrap_check/2, xa_vlin_params_p/1, xa_vlin_union_guards/6, xa_vlin_union_guard/5, xa_vlin_union_param_guards/5, xa_vlin_return_pres/3, xa_vlin_wrap_param_guards/5, xa_vlin_union_captures/5, xa_vlin_wrap_ret_union/5, xa_vlin_ret_expected/3, xa_vlin_wrap_ret_expected/3, xa_vlin_sv_kind_subtag/1, xa_vlin_sv_subtag_kind/1, xa_vlin_sv_subtag_stride/1, xa_vlin_sv_max_len/1, xa_vlin_sv_make_subtag/1, xa_vlin_sv_set_subtag/1, xa_vlin_sv_km/1, xa_vlin_sv_notc_p/1, xa_vlin_sv_vs_key/1, xa_vlin_sv_ci_key/1, xa_vlin_sv_put_km/3, xa_vlin_sv_find_vs_loop/2, xa_vlin_sv_get_vs/2, xa_vlin_sv_put_vs_dom/5, xa_vlin_sv_put_vs/4, xa_vlin_sv_put_ci/3, xa_vlin_sv_get_ci/2, xa_vlin_sv_copy_vs/3, xa_vlin_sv_mark_notc_defs/2, xa_vlin_sv_strip_defs/2, xa_vlin_sv_cw_dropped_vs/4, xa_vlin_sv_pred_head_subtag/3, xa_vlin_sv_len_call_p/5, xa_vlin_sv_len_eq_n/5, xa_vlin_sv_if_guard/4, xa_vlin_sv_apply_if_guard/3, xa_vlin_sv_note_retguard/3, xa_vlin_sv_note_rt_res/4, xa_vlin_sv_load_val_elems/5, xa_vlin_sv_emit_boxed_segs/4, xa_vlin_sv_copy_bytes/6, xa_vlin_sv_copy_segs/4, xa_vlin_sv_emit_packed_segs/4, xa_vlin_sv_try_slice/6, xa_vlin_sv_try_call_rt/3, xa_vlin_sv_cw_frame/3, xa_vlin_sv_cw_vec_shape/1, xa_vlin_sv_cw_mk_kind/2, xa_vlin_sv_cw_step/3]).

%% Identifies the compound slot; atomic counts and type parameter terms are unchanged.
xa_vlin_p(X) ->
    ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= "lin")).

%% Gives every variable an identity independent of its diagnostic spelling.
xa_vlin_key(V) ->
    case al_truthy(xa_vecn_len_var_p(V)) of
        true -> K = xa_gtyp_uv_key(al_nth(1, V)),
        (case is_number(K) of
    true -> "un:";
    false -> "us:"
end ++ al_str(K));
        false -> case al_truthy(xa_vecn_len_rigid_p(V)) of
            true -> ("r:" ++ xa_std_format_sexp(al_nth(1, V)));
            false -> ("s:" ++ V)
        end
    end.

%% Expands a valid slot into its constant and coefficient list for bounded arithmetic.
xa_vlin_parts(X) ->
    case al_truthy(xa_vlin_p(X)) of
        true -> al_cdr(X);
        false -> case al_truthy(xa_vecn_int_lit_p(X)) of
            true -> [X, nil];
            false -> case (is_list(X) orelse al_truthy(xa_vecn_len_var_p(X)) orelse al_truthy(xa_vecn_len_rigid_p(X))) of
                true -> [0, [al_cons(X, 1)]];
                false -> nil
            end
        end
    end.

%% Checks signed bounds without negating an arbitrary input first.
xa_vlin_in_bound_p(X, Lim) ->
    case al_truthy(xa_vecn_int_lit_p(X)) of
        true ->
            ((X >= (0 - Lim)) andalso (X =< Lim));
        false -> nil
    end.

%% Adds signed coefficients by identity and drops zero terms immediately; `vk` is `v`'s identity key, computed once
%% per insertion by the caller rather than on every step of the sorted walk.
xa_vlin_insert(V, Vk, C, Ts, Acc) ->
    case (C =:= 0) of
        true -> al_cons(true, xa_append_fast(lists:reverse(Acc), Ts));
        false -> case (Ts =:= nil orelse Ts =:= []) of
            true -> al_cons(true, lists:reverse(al_cons(al_cons(V, C), Acc)));
            false -> E = al_car(Ts),
            Ek = xa_vlin_key(al_car(E)),
            case al_truthy(xa_rec_str_lt(Vk, Ek)) of
                true -> al_cons(true, xa_append_fast(lists:reverse(al_cons(al_cons(V, C), Acc)), Ts));
                false -> case al_truthy(xa_rec_str_lt(Ek, Vk)) of
                    true -> xa_vlin_insert(V, Vk, C, al_cdr(Ts), al_cons(E, Acc));
                    false -> N = (C + al_cdr(E)),
                    case al_null(xa_vlin_in_bound_p(N, 1073741824)) of
                        true -> nil;
                        false -> case (N =:= 0) of
                            true -> al_cons(true, xa_append_fast(lists:reverse(Acc), al_cdr(Ts)));
                            false -> al_cons(true, xa_append_fast(lists:reverse(al_cons(al_cons(V, N), Acc)), al_cdr(Ts)))
                        end
                    end
                end
            end
        end
    end.

%% Merges a bounded list of terms; a tagged result distinguishes cancellation from overflow.
xa_vlin_insert_all(Xs, Ts) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, Ts);
        false ->
            V = al_car(al_car(Xs)),
            C = al_cdr(al_car(Xs)),
            R = case al_truthy(xa_vlin_in_bound_p(C, 1073741824)) of
                true -> xa_vlin_insert(V, xa_vlin_key(V), C, Ts, nil);
                false -> nil
            end,
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_vlin_insert_all(al_cdr(Xs), al_cdr(R))
            end
    end.

%% Checks the canonical coefficient budget after cancellations have been folded.
xa_vlin_coeffs_in_bound_p(Ts, Lim) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case al_truthy(xa_vlin_in_bound_p(al_cdr(al_car(Ts)), Lim)) of
            true -> xa_vlin_coeffs_in_bound_p(al_cdr(Ts), Lim);
            false -> nil
        end
    end.

%% Collapses a canonical coefficient list to an atomic slot whenever possible.
xa_vlin_collapse(C, Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> C;
        false -> case ((C =:= 0) andalso al_null(al_cdr(Ts)) andalso (al_cdr(al_car(Ts)) =:= 1)) of
            true -> al_car(al_car(Ts));
            false -> ["lin", C, Ts]
        end
    end.

%% Canonicalizes a sum, widening rather than returning an over-budget inferred slot.
xa_vlin_pack(C, Terms) ->
    case (al_truthy(xa_vlin_in_bound_p(C, 1048576)) andalso (xa_list_len(Terms) =< 16)) of
        true ->
            R = xa_vlin_insert_all(Terms, nil),
            case (al_truthy(R) andalso al_truthy(xa_vlin_coeffs_in_bound_p(al_cdr(R), 1048576))) of
                true -> xa_vlin_collapse(C, al_cdr(R));
                false -> nil
            end;
        false -> nil
    end.

%% Scales already bounded work terms; no unchecked wide multiplication can reach the compiler.
xa_vlin_scale_terms(Ts, K, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> N = (K * al_cdr(al_car(Ts))),
        case al_truthy(xa_vlin_in_bound_p(N, 1073741824)) of
            true ->
                xa_vlin_scale_terms(
                    al_cdr(Ts),
                    K,
                    case (N =:= 0) of
                        true -> Acc;
                        false -> al_cons(al_cons(al_car(al_car(Ts)), N), Acc)
                    end
                );
            false -> nil
        end
    end.

%% Combines work forms before imposing the final canonical scale limit.
xa_vlin_work_add(A, B) ->
    case (al_truthy(A) andalso al_truthy(B)) of
        true ->
            C = (al_car(A) + al_car(B)),
            R = xa_vlin_insert_all(al_nth(1, B), al_nth(1, A)),
            case (al_truthy(R) andalso
                al_truthy(xa_vlin_in_bound_p(C, 1073741824)) andalso
                (xa_list_len(al_cdr(R)) =< 16)) of
                true -> [C, al_cdr(R)];
                false -> nil
            end;
        false -> nil
    end.

%% Scales a work form within the intermediate limit, not the final declaration limit.
xa_vlin_work_scale(A, K) ->
    case (al_truthy(A) andalso al_truthy(xa_vlin_in_bound_p(K, 1073741824))) of
        true ->
            C = (al_car(A) * K),
            R = xa_vlin_scale_terms(al_nth(1, A), K, nil),
            case (al_truthy(R) andalso al_truthy(xa_vlin_in_bound_p(C, 1073741824))) of
                true -> [C, al_cdr(R)];
                false -> nil
            end;
        false -> nil
    end.

%% Reifies a work result only when it is small enough to remain a static slot.
xa_vlin_work_slot(W) ->
    case (al_truthy(W) andalso
        al_truthy(xa_vlin_in_bound_p(al_car(W), 1048576)) andalso
        al_truthy(xa_vlin_coeffs_in_bound_p(al_nth(1, W), 1048576))) of
        true -> xa_vlin_collapse(al_car(W), al_nth(1, W));
        false -> nil
    end.

%% Computes a bounded affine sum for length inference.
xa_vlin_add(A, B) ->
    xa_vlin_work_slot(xa_vlin_work_add(xa_vlin_parts(A), xa_vlin_parts(B))).

%% Computes a bounded affine difference for inference and entailment.
xa_vlin_sub(A, B) ->
    xa_vlin_work_slot(xa_vlin_work_add(xa_vlin_parts(A), xa_vlin_work_scale(xa_vlin_parts(B), -1))).

%% Computes a bounded affine multiple for length inference.
xa_vlin_scale(A, K) ->
    xa_vlin_work_slot(xa_vlin_work_scale(xa_vlin_parts(A), K)).

%% C7 keeps budget failures identical across the parser and canonicalizer.
xa_vlin_budget_error(Expr) ->
    error(("Type error: length " ++ (xa_std_format_sexp(Expr) ++ " exceeds the length budget"))).

%% Names a negative literal or folded constant in a C1 diagnostic.
xa_vlin_negative_error(N) ->
    error(("Type error: length " ++ (al_str(N) ++ " is negative"))).

%% Scans operand nodes and source variable names, even variables that later cancel.
xa_vlin_scan(Pending, Count, Names, Expr, Signed) ->
    case (Pending =:= nil orelse Pending =:= []) of
        true -> Ks = xa_avl_keys_stk([Names], nil),
        case (xa_list_len(Ks) > 8) of
            true -> xa_vlin_budget_error(Expr);
            false -> Ks
        end;
        false -> case ((Count >= 32) orelse (al_cdr(al_car(Pending)) > 8)) of
            true -> xa_vlin_budget_error(Expr);
            false -> Node = al_car(al_car(Pending)),
            Depth = al_cdr(al_car(Pending)),
            R = al_cdr(Pending),
            Nm = xa_vecn_len_sym_name(Node),
            case ((is_list(Node) andalso Node =/= []) andalso al_truthy(xa_proper_list_p(Node))) of
                true -> xa_vlin_scan(xa_vlin_push_nodes(al_cdr(Node), (Depth + 1), R), (Count + 1), Names, Expr, Signed);
                false -> case (al_truthy(xa_vecn_int_lit_p(Node)) andalso (not al_truthy(Signed)) andalso (Node < 0)) of
                    true -> xa_vlin_negative_error(Node);
                    false -> xa_vlin_scan(
                        R,
                        (Count + 1),
                        case al_truthy(Nm) of
                            true -> xa_avl_put(Nm, true, Names);
                            false -> Names
                        end,
                        Expr,
                        Signed
                    )
                end
            end
        end
    end.

%% Adds the operands of one application to the bounded parser worklist.
xa_vlin_push_nodes(Xs, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_vlin_push_nodes(al_cdr(Xs), Depth, al_cons(al_cons(al_car(Xs), Depth), Acc))
    end.

%% Normalizes a subexpression while preserving the larger intermediate limit.
xa_vlin_parse_work(X, Expr, Signed) ->
    Nm = xa_vecn_len_sym_name(X),
    case al_truthy(xa_vlin_in_bound_p(X, 1048576)) of
        true -> [X, nil];
        false -> case al_truthy(xa_vecn_int_lit_p(X)) of
            true -> xa_vlin_budget_error(Expr);
            false -> case al_truthy(Nm) of
                true -> [0, [al_cons(Nm, 1)]];
                false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xa_proper_list_p(X))) of
                    true -> xa_vlin_parse_op(X, Expr, Signed);
                    false -> error(("Type error: " ++ (xa_std_format_sexp(X) ++ " is not a length operator; lengths use +, - and * by an integer literal")))
                end
            end
        end
    end.

%% Reduces a variadic sum after syntactic arity has been checked.
xa_vlin_parse_sum(Xs, W, Expr, Signed) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (W =:= nil orelse W =:= [])) of
        true -> W;
        false ->
            xa_vlin_parse_sum(
                al_cdr(Xs),
                xa_vlin_work_add(W, xa_vlin_parse_work(al_car(Xs), Expr, Signed)),
                Expr,
                Signed
            )
    end.

%% Enforces the only three operations permitted in a vector length expression.
xa_vlin_parse_op(X, Expr, Signed) ->
    Op = al_str(al_car(X)),
    Xs = al_cdr(X),
    N = xa_list_len(Xs),
    case (Op =:= "+") of
        true -> case ((N >= 2) andalso (N =< 8)) of
            true -> xa_vlin_parse_sum(Xs, [0, nil], Expr, Signed);
            false -> xa_vlin_budget_error(Expr)
        end;
        false -> case (Op =:= "-") of
            true -> case (N =:= 2) of
                true ->
                    xa_vlin_work_add(
                        xa_vlin_parse_work(al_car(Xs), Expr, Signed),
                        xa_vlin_work_scale(xa_vlin_parse_work(al_nth(1, Xs), Expr, Signed), -1)
                    );
                false -> xa_vlin_budget_error(Expr)
            end;
            false -> case (Op =:= "*") of
                true -> case (not (N =:= 2)) of
                    true -> xa_vlin_budget_error(Expr);
                    false -> case al_truthy(xa_vlin_in_bound_p(al_car(Xs), 1048576)) of
                        true -> xa_vlin_work_scale(xa_vlin_parse_work(al_nth(1, Xs), Expr, Signed), al_car(Xs));
                        false -> case al_truthy(xa_vlin_in_bound_p(al_nth(1, Xs), 1048576)) of
                            true -> xa_vlin_work_scale(xa_vlin_parse_work(al_car(Xs), Expr, Signed), al_nth(1, Xs));
                            false -> case (al_truthy(xa_vecn_int_lit_p(al_car(Xs))) orelse al_truthy(xa_vecn_int_lit_p(al_nth(1, Xs)))) of
                                true -> xa_vlin_budget_error(Expr);
                                false -> error(("Type error: nonlinear length " ++ (xa_std_format_sexp(X) ++ ": a length may multiply a variable only by a non-negative integer literal")))
                            end
                        end
                    end
                end;
                false -> error(("Type error: " ++ (Op ++ " is not a length operator; lengths use +, - and * by an integer literal")))
            end
        end
    end.

%% Parses a declaration and retains its original variables for declaration and role checks.
xa_vlin_parse_data(Expr, Signed) ->
    Names = xa_vlin_scan([al_cons(Expr, 1)], 0, nil, Expr, Signed),
    Slot = xa_vlin_work_slot(xa_vlin_parse_work(Expr, Expr, Signed)),
    case (Slot =:= nil orelse Slot =:= []) of
        true -> xa_vlin_budget_error(Expr);
        false -> case ((not al_truthy(Signed)) andalso is_number(Slot) andalso (Slot < 0)) of
            true -> xa_vlin_negative_error(Slot);
            false -> [Slot, Names]
        end
    end.

%% Normalizes a surface length with the declaration grammar and work budget.
xa_vlin_parse(Expr) ->
    al_car(xa_vlin_parse_data(Expr, nil)).

%% Prints the stable name of a term; flexible ids without a source name stay anonymous.
xa_vlin_name(V) ->
    case is_list(V) of
        true -> V;
        false -> case (al_truthy(xa_vecn_len_rigid_p(V)) andalso is_list(al_nth(1, V))) of
            true -> al_nth(1, V);
            false -> "_"
        end
    end.

%% Builds a sum of at most eight operands per node via right-associated chunks of seven.
xa_vlin_sum_tail(Xs, N, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (N =:= 0) of
            true -> lists:reverse(al_cons(xa_vlin_sum_tree(Xs), Acc));
            false -> xa_vlin_sum_tail(al_cdr(Xs), (N - 1), al_cons(al_car(Xs), Acc))
        end
    end.

%% Gives zero and singleton sums their atomic spelling.
xa_vlin_sum_tree(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> 0;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> case (xa_list_len(Xs) =< 8) of
                true -> al_cons('+', Xs);
                false -> al_cons('+', xa_vlin_sum_tail(Xs, 7, nil))
            end
        end
    end.

%% Generates one of the signed, positive or negated-negative term lists.
xa_vlin_print_terms(Ts, Sign, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Ts),
            C = al_cdr(It),
            V = al_sym(xa_vlin_name(al_car(It))),
            K = case (Sign =:= -1) of
                true -> (0 - C);
                false -> C
            end,
            xa_vlin_print_terms(
                al_cdr(Ts),
                Sign,
                case ((Sign =:= 0) orelse (K > 0)) of
                    true ->
                        al_cons(case (K =:= 1) of
                    true -> V;
                    false -> ['*', K, V]
                end, Acc);
                    false -> Acc
                end
            )
    end.

%% Separates negative terms so all surface literals and multipliers stay non-negative.
xa_vlin_user_tree(X) ->
    W = xa_vlin_parts(X),
    C = al_car(W),
    Ts = al_nth(1, W),
    Ps = xa_vlin_print_terms(
        Ts,
        1,
        case (C > 0) of
            true -> [C];
            false -> nil
        end
    ),
    Ns = xa_vlin_print_terms(
        Ts,
        -1,
        case (C < 0) of
            true -> [(0 - C)];
            false -> nil
        end
    ),
    case (Ns =:= nil orelse Ns =:= []) of
        true -> xa_vlin_sum_tree(Ps);
        false -> ['-', xa_vlin_sum_tree(Ps), xa_vlin_sum_tree(Ns)]
    end.

%% Produces parser-valid diagnostic and XIF text without exposing the descriptor format.
xa_vlin_fmt_user(X) ->
    xa_std_format_sexp(xa_vlin_user_tree(X)).

%% Encodes a canonical slot using the uppercase prefix unreachable by lowercase names.
xa_vlin_desc_suffix(X) ->
    C = al_nth(1, X),
    Ts = al_nth(2, X),
    Xs = xa_vlin_print_terms(
        Ts,
        0,
        case (C =:= 0) of
            true -> nil;
            false -> [C]
        end
    ),
    ("#L:" ++ xa_std_format_sexp(xa_vlin_sum_tree(Xs))).

%% Detects the compound encoding without confusing it with a bar-quoted length name.
xa_vlin_desc_suffix_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 3) of true -> string_eq_at(S, 0, "#L:"); false -> nil end;
        false -> nil
    end.

%% Reads only a compound descriptor's suffix, never source text supplied by a user.
xa_vlin_desc_parse(S) ->
    case al_truthy(xa_vlin_desc_suffix_p(S)) of
        true -> al_car(xa_vlin_parse_data(al_car(xa_std_parse_lisp(al_sub(S, 3, al_len(S)))), true));
        false -> nil
    end.

%% Recognizes a sum whose constant and every coefficient are non-negative.
xa_vlin_work_nonneg_p(W) ->
    case al_truthy(W) of
        true ->
            case (al_car(W) >= 0) of true -> xa_vlin_terms_nonneg_p(al_nth(1, W)); false -> nil end;
        false -> nil
    end.

%% Tests positivity over length variables, all of which denote non-negative integers.
xa_vlin_terms_nonneg_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (al_cdr(al_car(Ts)) > 0) of
            true -> xa_vlin_terms_nonneg_p(al_cdr(Ts));
            false -> nil
        end
    end.

%% Tests a length for non-negativity without any other signature hypothesis.
xa_vlin_nonneg_syn_p(X) ->
    xa_vlin_work_nonneg_p(xa_vlin_parts(X)).

%% Uses one signature fact at a time, avoiding optimistic combinations of inequalities.
xa_vlin_nonneg_facts(W, Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_vlin_work_nonneg_p(xa_vlin_work_add(W, xa_vlin_work_scale(xa_vlin_parts(al_car(Fs)), -1)))) of
            true -> true;
            false -> xa_vlin_nonneg_facts(W, al_cdr(Fs))
        end
    end.

%% Entails non-negativity from the orthant or one already established signature fact.
xa_vlin_nonneg_p(X, Facts) ->
    W = xa_vlin_parts(X),
    case xa_vlin_work_nonneg_p(W) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_vlin_nonneg_facts(W, Facts)
    end.

%% Rejects a compound length anywhere inside a record field before record metadata is normalized.
xa_vlin_check_record_fields(Pending) ->
    case (Pending =:= nil orelse Pending =:= []) of
        true -> true;
        false ->
            X = al_car(Pending),
            R = al_cdr(Pending),
            P = xa_vecn_parse(X),
            case (al_truthy(P) andalso al_pairp(al_nth(2, P))) of
                true -> error(("Type error: record field length " ++ (xa_std_format_sexp(al_nth(2, P)) ++ " must be a length variable or a literal")));
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_vlin_check_record_fields([al_car(X) | al_cons(al_cdr(X), R)]);
                    false -> xa_vlin_check_record_fields(R)
                end
            end
    end.

%% Validates every source variable, including one cancelled by canonicalization.
xa_vlin_check_names(Ns, Typ, Stbl, Isstypes, Tpset, AllowAlltp) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_vecn_len_declared_p(al_car(Ns), Stbl, Isstypes, Tpset, AllowAlltp)) of
            true -> xa_vlin_check_names(al_cdr(Ns), Typ, Stbl, Isstypes, Tpset, AllowAlltp);
            false -> error(("Type error: undeclared length parameter " ++ (al_car(Ns) ++ (" in " ++ xa_std_format_sexp(Typ)))))
        end
    end.

%% Encodes the normalized surface length with the old encodings for atomic results.
xa_vlin_norm_len(Expr, Typ, Stbl, Isstypes, Tpset, AllowAlltp) ->
    Parsed = xa_vlin_parse_data(Expr, nil),
    X = al_car(Parsed),
    _ = xa_vlin_check_names(al_nth(1, Parsed), Typ, Stbl, Isstypes, Tpset, AllowAlltp),
    case al_truthy(xa_vlin_p(X)) of
        true -> xa_vlin_desc_suffix(X);
        false -> case is_list(X) of
            true -> xa_vecn_sym_suffix(X);
            false -> X
        end
    end.

%% Pushes all names of a compound length into the existing type-parameter role scan.
xa_vlin_role_items(Names, Rem) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Rem;
        false -> xa_vlin_role_items(al_cdr(Names), al_cons(al_cons(al_sym(al_car(Names)), true), Rem))
    end.

%% Converts a canonical surface name to the enclosing unifier's rigid or flexible identity.
xa_vlin_raw_name(Nm, Rawt, Tmap, St0) ->
    Hit = xa_gtyp_lr_get(Nm, Tmap),
    case al_truthy(Hit) of
        true -> al_cdr(Hit);
        false -> case al_truthy(xa_sb_has_p(Nm, xa_sb_get_val(" ?all_tparams", St0))) of
            true -> ["tp", Nm];
            false -> error(("Type error: undeclared length parameter " ++ (Nm ++ (" in " ++ xa_std_format_sexp(Rawt)))))
        end
    end.

%% Maps each declared coefficient onto a unifier term before sorting by identity again.
xa_vlin_raw_terms(Ts, Rawt, Tmap, St0, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            It = al_car(Ts),
            xa_vlin_raw_terms(
                al_cdr(Ts),
                Rawt,
                Tmap,
                St0,
                al_cons(al_cons(xa_vlin_raw_name(al_car(It), Rawt, Tmap, St0), al_cdr(It)), Acc)
            )
    end.

%% Normalizes a raw length in the generic checker and looks up all its source names.
xa_vlin_raw_len(Expr, Rawt, Tmap, St0) ->
    Parsed = xa_vlin_parse_data(Expr, nil),
    X = al_car(Parsed),
    case al_truthy(xa_vlin_p(X)) of
        true -> xa_vlin_pack(al_nth(1, X), xa_vlin_raw_terms(al_nth(2, X), Rawt, Tmap, St0, nil));
        false -> case is_list(X) of
            true -> xa_vlin_raw_name(X, Rawt, Tmap, St0);
            false -> X
        end
    end.

%% Recovers a compound slot from a normalized vector kind, looking through nullability.
xa_vlin_ptype_lin(Pt) ->
    xa_vlin_desc_parse(
        xa_vecn_desc_suffix(
            case al_truthy(xa_vecn_ptype_opt_p(Pt)) of
                true -> al_sub(Pt, 4, al_len(Pt));
                false -> Pt
            end
        )
    ).

%% Recognizes normalized unions, including nullable unions represented as a pair.
xa_vlin_ptype_union_p(Pt) ->
    case xa_air_l_ty_or_p(Pt) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_l_ty_opt_p(Pt)
    end.

%% Collects normalized compound members from a type with runtime union dispatch.
xa_vlin_union_slots(Members, Acc) ->
    case (Members =:= nil orelse Members =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = xa_vlin_ptype_lin(al_car(Members)),
            xa_vlin_union_slots(
                al_cdr(Members),
                case al_truthy(X) of
                    true -> al_cons(X, Acc);
                    false -> Acc
                end
            )
    end.

%% Lists all vector lengths directly guarded by a normalized parameter or return type.
xa_vlin_ptype_slots(Pt) ->
    X = xa_vlin_ptype_lin(Pt),
    case al_truthy(X) of
        true -> [X];
        false -> case al_truthy(xa_vlin_ptype_union_p(Pt)) of
            true -> xa_vlin_union_slots(al_cdr(xa_air_l_ty_flatten(Pt)), nil);
            false -> nil
        end
    end.

%% Marks union occurrences as conditional so they cannot anchor an unrelated comparison.
xa_vlin_union_occs(Slots, P, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> Acc;
        false -> xa_vlin_union_occs(al_cdr(Slots), P, al_cons([P, al_car(Slots), true, union], Acc))
    end.

%% Validates all variables before dead function elimination, with the declared type in diagnostics.
xa_vlin_chk_anchored(Slots, Tbl, Raw) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> true;
        false ->
            _ = xa_vlin_chk_anchor_names(al_nth(2, al_car(Slots)), Tbl, Raw),
            xa_vlin_chk_anchored(al_cdr(Slots), Tbl, Raw)
    end.

%% Verifies each variable in one signature length has a guaranteed-present anchor.
xa_vlin_chk_anchor_names(Terms, Tbl, Raw) ->
    case (Terms =:= nil orelse Terms =:= []) of
        true -> true;
        false ->
            V = al_car(al_car(Terms)),
            case al_truthy(xa_avl_get(V, Tbl)) of
                true -> xa_vlin_chk_anchor_names(al_cdr(Terms), Tbl, Raw);
                false -> error(("Type error: length parameter " ++ (V ++ (" in " ++ (xa_std_format_sexp(Raw) ++ (" has no guaranteed-present anchor; give some non-nullable parameter the length " ++ V))))))
            end
    end.

%% Walks the parameter list with raw syntax for any missing-anchor diagnostic.
xa_vlin_chk_param_anchors(Pts, Rawpts, Tbl) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> true;
        false ->
            _ = xa_vlin_chk_anchored(
                xa_vlin_ptype_slots(al_car(Pts)),
                Tbl,
                case al_truthy(Rawpts) of
                    true -> al_car(Rawpts);
                    false -> al_car(Pts)
                end
            ),
            xa_vlin_chk_param_anchors(
                al_cdr(Pts),
                case al_truthy(Rawpts) of
                    true -> al_cdr(Rawpts);
                    false -> nil
                end,
                Tbl
            )
    end.

%% Checks the complete declared signature even if a private function is never called.
xa_vlin_check_signature(Params, Pts, Rtype, Rawpts, Rawret) ->
    Rl = xa_vlin_ptype_slots(Rtype),
    case (al_truthy(Rl) orelse al_truthy(xa_vlin_params_p(Pts))) of
        true ->
            Rp = xa_air_l_cmod_rev_param_types(Params, Pts, nil, nil),
            Tbl = xa_vlin_anchor_map(Params, Pts, xa_vecn_prefix_occs(al_car(Rp), al_cdr(Rp), nil)),
            _ = xa_vlin_chk_param_anchors(Pts, Rawpts, Tbl),
            Rn = xa_vecn_ptype_sym(Rtype),
            case al_truthy(Rn) of
                true -> xa_vlin_chk_anchor_names([al_cons(Rn, 1)], Tbl, Rawret);
                false -> xa_vlin_chk_anchored(Rl, Tbl, Rawret)
            end;
        false -> true
    end.

%% Distinguishes direct record fields from nested reads that cannot introduce an anchor.
xa_vlin_direct_p(Exp, Param) ->
    ((Exp =:= Param) orelse
        ((is_list(Exp) andalso Exp =/= []) andalso
            (al_car(Exp) =:= '__xa_b_map-get') andalso
            (al_nth(1, Exp) =:= Param))).

%% Collects the leftmost guaranteed atomic anchor for each name.
xa_vlin_atomic_anchors(Occs, P, Tbl) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> Tbl;
        false ->
            O = al_car(Occs),
            V = al_nth(1, O),
            E = al_nth(0, O),
            xa_vlin_atomic_anchors(
                al_cdr(Occs),
                P,
                case (is_list(V) andalso
                    al_null(al_nth(2, O)) andalso
                    al_truthy(xa_vlin_direct_p(E, P)) andalso
                    al_null(xa_avl_get(V, Tbl))) of
                    true -> xa_avl_put(V, [['__xa_b_len', E], nil, nil], Tbl);
                    false -> Tbl
                end
            )
    end.

%% Counts occurrences in the other parameters, excluding the potential self-anchor.
xa_vlin_mentioned_p(V, Occs) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> nil;
        false ->
            X = al_nth(1, al_car(Occs)),
            case (V =:= X) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case al_truthy(xa_vlin_p(X)) of true -> assoc(V, al_nth(2, X)); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_vlin_mentioned_p(V, al_cdr(Occs))
                    end
            end
    end.

%% Installs a self-anchor only for a sole positive multiple of a single name.
xa_vlin_self_anchor(O, Os, Tbl) ->
    X = al_nth(1, O),
    Ts = case al_truthy(xa_vlin_p(X)) of
        true -> al_nth(2, X);
        false -> nil
    end,
    case ((is_list(Ts) andalso Ts =/= []) andalso
        al_null(al_cdr(Ts)) andalso
        al_null(al_nth(2, O)) andalso
        (al_cdr(al_car(Ts)) > 0) andalso
        al_null(xa_avl_get(al_car(al_car(Ts)), Tbl)) andalso
        al_null(xa_vlin_mentioned_p(al_car(al_car(Ts)), Os))) of
        true ->
            V = al_car(al_car(Ts)),
            K = al_cdr(al_car(Ts)),
            C = al_nth(1, X),
            P = al_nth(0, O),
            N = ['__xa_b_len', P],
            D = ['__xa_b_fx-', N, C],
            G = ['__xa_b_fx>=', N, C],
            Test = case (K =:= 1) of
                true -> G;
                false -> ['and', G, ['__xa_b_fx=', ['__xa_b_fxmod', D, K], 0]]
            end,
            Value = case (K =:= 1) of
                true -> D;
                false -> ['__xa_b_fx/', D, K]
            end,
            xa_avl_put(V, [Value, P, Test], Tbl);
        false -> Tbl
    end.

%% Scans the full signature for required atomic anchors before considering self-anchors.
xa_vlin_anchor_atoms(Params, Pts, Tbl) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Pts =:= nil orelse Pts =:= [])) of
        true -> Tbl;
        false ->
            xa_vlin_anchor_atoms(
                al_cdr(Params),
                al_cdr(Pts),
                xa_vlin_atomic_anchors(xa_vecn_occs_of(al_car(Params), al_car(Pts)), al_car(Params), Tbl)
            )
    end.

%% Looks for self-anchors in source order and excludes every other signature occurrence.
xa_vlin_anchor_selves(Os, Before, Tbl) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> Tbl;
        false ->
            O = al_car(Os),
            Tbl1 = case al_truthy(xa_vlin_p(al_nth(1, O))) of
                true -> xa_vlin_self_anchor(O, xa_append_fast(Before, al_cdr(Os)), Tbl);
                false -> Tbl
            end,
            xa_vlin_anchor_selves(al_cdr(Os), al_cons(O, Before), Tbl1)
    end.

%% Maps each established length name to (value, self-anchor parameter, prerequisite guard).
xa_vlin_anchor_map(Params, Pts, Os) ->
    xa_vlin_anchor_selves(Os, nil, xa_vlin_anchor_atoms(Params, Pts, nil)).

%% Reports C3 rather than letting any nullable or missing parameter fabricate a length.
xa_vlin_anchor_value(V, Tbl, X) ->
    Entry = xa_avl_get(V, Tbl),
    case al_truthy(Entry) of
        true -> al_nth(1, Entry);
        false -> error(("Type error: length parameter " ++ (V ++ (" in " ++ (xa_vlin_fmt_user(X) ++ (" has no guaranteed-present anchor; give some non-nullable parameter the length " ++ V))))))
    end.

%% Expands each product with exact integer arithmetic, never wrapping fixnum multiplication.
xa_vlin_guard_terms(Ts, Tbl, X, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Ts),
            V = xa_vlin_anchor_value(al_car(It), Tbl, X),
            K = al_cdr(It),
            xa_vlin_guard_terms(
                al_cdr(Ts),
                Tbl,
                X,
                al_cons(case (K =:= 1) of
                    true -> V;
                    false -> ['__xa_b_*', K, V]
                end, Acc)
            )
    end.

%% Builds binary exact addition so the lowering can recognize every runtime relation.
xa_vlin_guard_sum(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xa_vlin_guard_sum(
                al_cdr(Xs),
                case (Acc =:= 0) of
                    true -> al_car(Xs);
                    false -> ['__xa_b_+', Acc, al_car(Xs)]
                end
            )
    end.

%% Substitutes the established anchors into a canonical runtime length relation.
xa_vlin_guard_expr(X, Tbl) ->
    W = xa_vlin_parts(X),
    xa_vlin_guard_sum(xa_vlin_guard_terms(al_nth(1, W), Tbl, X, nil), al_car(W)).

%% Finds the prerequisite of a self-anchor, if this occurrence introduced one.
xa_vlin_self_guard(O, Tbl) ->
    X = al_nth(1, O),
    Ts = case al_truthy(xa_vlin_p(X)) of
        true -> al_nth(2, X);
        false -> nil
    end,
    Ent = case (al_truthy(Ts) andalso al_null(al_cdr(Ts))) of
        true -> xa_avl_get(al_car(al_car(Ts)), Tbl);
        false -> nil
    end,
    case (al_truthy(Ent) andalso (al_nth(2, Ent) =:= al_nth(0, O))) of
        true -> al_nth(3, Ent);
        false -> nil
    end.

%% Keeps bounds comparisons behind their vector kind and any nullable presence check.
xa_vlin_param_relation(O, Tbl) ->
    P = al_nth(0, O),
    X = al_nth(1, O),
    E = xa_vlin_guard_expr(X, Tbl),
    Eqg = ['__xa_b_=', ['__xa_b_len', P], E],
    G = case al_truthy(al_nth(2, O)) of
        true -> ['or', ['__xa_b_null', P], Eqg];
        false -> Eqg
    end,
    case al_truthy(xa_vlin_nonneg_syn_p(X)) of
        true -> G;
        false -> ['and', ['__xa_b_>=', E, 0], G]
    end.

%% Adds return-only non-negativity after validating that all its variables are anchored.
xa_vlin_return_pre(X, Tbl) ->
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false ->
            E = xa_vlin_guard_expr(X, Tbl),
            case al_truthy(xa_vlin_nonneg_syn_p(X)) of
                true -> nil;
                false -> ['__xa_b_>=', E, 0]
            end
    end.

%% Accumulates the two phases separately so source parameter order cannot affect anchors.
xa_vlin_param_guards(Os, Tbl, As, Rs) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> al_cons(lists:reverse(As), lists:reverse(Rs));
        false ->
            O = al_car(Os),
            X = al_nth(1, O),
            S = xa_vlin_self_guard(O, Tbl),
            case al_truthy(S) of
                true -> xa_vlin_param_guards(al_cdr(Os), Tbl, al_cons(S, As), Rs);
                false -> case (xa_nth_safe(3, O) =:= union) of
                    true -> xa_vlin_param_guards(al_cdr(Os), Tbl, As, Rs);
                    false -> case al_truthy(xa_vlin_p(X)) of
                        true -> xa_vlin_param_guards(al_cdr(Os), Tbl, As, al_cons(xa_vlin_param_relation(O, Tbl), Rs));
                        false -> xa_vlin_param_guards(al_cdr(Os), Tbl, As, Rs)
                    end
                end
            end
    end.

%% Wraps a phase's checks around the body without evaluating it on failure.
xa_vlin_wrap_check(Gs, Body) ->
    G = xa_vecn_conj_list(Gs),
    case (G =:= nil orelse G =:= []) of
        true -> Body;
        false -> [['if', G, xa_air_l_cmod_body_expr(Body), ['__xa_b_error', "Runtime type error\n"]]]
    end.

%% Tests whether any normalized parameter type carries a compound length.
xa_vlin_params_p(Pts) ->
    case al_truthy(Pts) of
        true ->
            case xa_vlin_ptype_slots(al_car(Pts)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_vlin_params_p(al_cdr(Pts))
            end;
        false -> nil
    end.

%% Guards a union alternative's kind before reading a vector length for that alternative.
xa_vlin_union_guards(P, Ms, Tbl, Captures, Cmod, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Ms),
            X = xa_vlin_ptype_lin(M),
            G = xa_air_l_cmod_member_guard_expr(P, M, Cmod),
            case (G =:= nil orelse G =:= []) of
                true -> [true];
                false ->
                    E = case (X =:= nil orelse X =:= []) of
                        true -> nil;
                        false -> case al_truthy(Captures) of
                            true -> al_cdr(xa_avl_get(xa_vlin_desc_suffix(X), Captures));
                            false -> xa_vlin_guard_expr(X, Tbl)
                        end
                    end,
                    H = case (E =:= nil orelse E =:= []) of
                        true -> G;
                        false -> ['and', G, ['__xa_b_=', ['__xa_b_len', P], E]]
                    end,
                    xa_vlin_union_guards(P, al_cdr(Ms), Tbl, Captures, Cmod, al_cons(H, Acc))
            end
    end.

%% Retains nullable short-circuiting and the normal union member order.
xa_vlin_union_guard(P, Pt, Tbl, Captures, Cmod) ->
    Fl = xa_air_l_ty_flatten(Pt),
    Gs = xa_vlin_union_guards(P, al_cdr(Fl), Tbl, Captures, Cmod, nil),
    al_cons('or', case al_truthy(al_car(Fl)) of
    true -> al_cons(['__xa_b_null', P], Gs);
    false -> Gs
end).

%% Builds the entry checks for compound lengths nested in guarded union alternatives.
xa_vlin_union_param_guards(Ps, Pts, Tbl, Cmod, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Pts =:= nil orelse Pts =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            Pt = al_car(Pts),
            Xs = case al_truthy(xa_vlin_ptype_union_p(Pt)) of
                true -> xa_vlin_ptype_slots(Pt);
                false -> nil
            end,
            xa_vlin_union_param_guards(
                al_cdr(Ps),
                al_cdr(Pts),
                Tbl,
                Cmod,
                case al_truthy(Xs) of
                    true -> al_cons(xa_vlin_union_guard(al_car(Ps), Pt, Tbl, nil, Cmod), xa_append_fast(lists:reverse(xa_vlin_return_pres(Xs, Tbl, nil)), Acc));
                    false -> Acc
                end
            )
    end.

%% Builds a non-negative precondition for each required return length.
xa_vlin_return_pres(Xs, Tbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            G = xa_vlin_return_pre(al_car(Xs), Tbl),
            xa_vlin_return_pres(
                al_cdr(Xs),
                Tbl,
                case al_truthy(G) of
                    true -> al_cons(G, Acc);
                    false -> Acc
                end
            )
    end.

%% Wraps a whole mixed signature in kind, anchor and relational checks, in that order.
xa_vlin_wrap_param_guards(Rparams, Rptypes, Body, Cmod, Rtype) ->
    Rl = xa_vlin_ptype_slots(Rtype),
    case (not (al_truthy(Rl) orelse al_truthy(xa_vlin_params_p(Rptypes)))) of
        true -> xa_air_l_cmod_wrap_param_guards_rev(Rparams, Rptypes, Body, Cmod);
        false ->
            Ps = lists:reverse(Rparams),
            Pts = lists:reverse(Rptypes),
            Os = xa_vecn_prefix_occs(Rparams, Rptypes, nil),
            Tbl = xa_vlin_anchor_map(Ps, Pts, Os),
            Phases = xa_vlin_param_guards(Os, Tbl, nil, nil),
            Unions = xa_vlin_union_param_guards(Ps, Pts, Tbl, Cmod, nil),
            Relations = xa_append_fast(al_cdr(Phases), xa_append_fast(Unions, xa_vlin_return_pres(Rl, Tbl, nil))),
            xa_air_l_cmod_wrap_param_guards_rev(
                Rparams,
                Rptypes,
                xa_vlin_wrap_check(al_car(Phases), xa_vlin_wrap_check(Relations, Body)),
                Cmod
            )
    end.

%% Snapshots the expected lengths once before any union-returning body can rebind its arguments.
xa_vlin_union_captures(Xs, Tbl, Gid, Bindings, Captures) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Bindings), Captures);
        false ->
            X = al_car(Xs),
            Key = xa_vlin_desc_suffix(X),
            Sym = al_sym(("__xa_vlin_expected_" ++ al_str(Gid))),
            xa_vlin_union_captures(
                al_cdr(Xs),
                Tbl,
                (Gid + 1),
                al_cons([Sym, xa_vlin_guard_expr(X, Tbl)], Bindings),
                xa_avl_put(Key, Sym, Captures)
            )
    end.

%% Enforces a compound length on the chosen return alternative, keeping the value single-evaluated.
xa_vlin_wrap_ret_union(Body, Rtype, Params, Pts, Cmod) ->
    Xs = case al_truthy(xa_vlin_ptype_union_p(Rtype)) of
        true -> xa_vlin_ptype_slots(Rtype);
        false -> nil
    end,
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Body;
        false ->
            Rp = xa_air_l_cmod_rev_param_types(Params, Pts, nil, nil),
            Tbl = xa_vlin_anchor_map(Params, Pts, xa_vecn_prefix_occs(al_car(Rp), al_cdr(Rp), nil)),
            Lns = xa_vlin_union_captures(Xs, Tbl, 0, nil, nil),
            Guard = xa_vlin_union_guard('__air_ret', Rtype, Tbl, al_cdr(Lns), Cmod),
            [
                [
                    'let',
                    al_car(Lns),
                    [
                        'let',
                        [['__air_ret', xa_air_l_cmod_body_expr(Body)]],
                        ['if', Guard, '__air_ret', ['__xa_b_error', "Runtime type error\n"]]
                    ]
                ]
            ]
    end.

%% Finds the expected return length even when its atomic name was introduced by a self-anchor.
xa_vlin_ret_expected(Rtype, Params, Pts) ->
    Rl = xa_vlin_ptype_lin(Rtype),
    Rn = xa_vecn_ptype_sym(Rtype),
    case (al_truthy(Rl) orelse (al_truthy(Rn) andalso al_truthy(xa_vlin_params_p(Pts)))) of
        true ->
            Rp = xa_air_l_cmod_rev_param_types(Params, Pts, nil, nil),
            Tbl = xa_vlin_anchor_map(Params, Pts, xa_vecn_prefix_occs(al_car(Rp), al_cdr(Rp), nil)),
            Ent = case al_truthy(Rn) of
                true -> xa_avl_get(Rn, Tbl);
                false -> nil
            end,
            case al_truthy(Rl) of
                true -> xa_vlin_guard_expr(Rl, Tbl);
                false -> case al_truthy(Ent) of
                    true -> al_nth(1, Ent);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Captures the expected return length before the body could rebind an input parameter.
xa_vlin_wrap_ret_expected(Body, Rtype, Expected) ->
    Pt = case al_truthy(xa_vecn_ptype_opt_p(Rtype)) of
        true -> al_sub(Rtype, 4, al_len(Rtype));
        false -> Rtype
    end,
    Kind = xa_typ_vecn_kind(Pt),
    Kguard = case (Kind =:= "vec") of
        true -> ['__xa_plain_vec_p', '__air_ret'];
        false -> [al_sym(("__xa_b_" ++ (Kind ++ "p"))), '__air_ret']
    end,
    G0 = ['and', Kguard, ['__xa_b_=', ['__xa_b_len', '__air_ret'], '__xa_vlin_expected']],
    G = case al_truthy(xa_vecn_ptype_opt_p(Rtype)) of
        true -> ['or', ['__xa_b_null', '__air_ret'], G0];
        false -> G0
    end,
    [
        [
            'let',
            [['__xa_vlin_expected', Expected]],
            [
                'let',
                [['__air_ret', xa_air_l_cmod_body_expr(Body)]],
                ['if', G, '__air_ret', ['__xa_b_error', "Runtime type error\n"]]
            ]
        ]
    ].

%% Maps a vector family name to its heap header subtag, or nil for non-vector kinds.
xa_vlin_sv_kind_subtag(K) ->
    case (K =:= "f64-vec") of
        true -> 56;
        false -> case (K =:= "i64-vec") of
            true -> 136;
            false -> case (K =:= "f32-vec") of
                true -> 88;
                false -> case (K =:= "i32-vec") of
                    true -> 184;
                    false -> case (K =:= "u8-vec") of
                        true -> 248;
                        false -> case (K =:= "vec") of
                            true -> 104;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Maps a vector family header subtag back to its AIR kind name, or nil.
xa_vlin_sv_subtag_kind(Sub) ->
    case (Sub =:= 56) of
        true -> "f64-vec";
        false -> case (Sub =:= 136) of
            true -> "i64-vec";
            false -> case (Sub =:= 88) of
                true -> "f32-vec";
                false -> case (Sub =:= 184) of
                    true -> "i32-vec";
                    false -> case (Sub =:= 248) of
                        true -> "u8-vec";
                        false -> case (Sub =:= 104) of
                            true -> "vec";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Returns the byte stride per lane for a vector family header subtag.
xa_vlin_sv_subtag_stride(Sub) ->
    case ((Sub =:= 56) orelse (Sub =:= 136) orelse (Sub =:= 104)) of
        true -> 8;
        false -> case ((Sub =:= 88) orelse (Sub =:= 184)) of
            true -> 4;
            false -> 1
        end
    end.

%% Returns the runtime maximum element count enforced by vec-append/vec-sub for subtag `sub`.
xa_vlin_sv_max_len(Sub) ->
    case ((Sub =:= 56) orelse (Sub =:= 136) orelse (Sub =:= 104)) of
        true -> 33554432;
        false -> case ((Sub =:= 88) orelse (Sub =:= 184)) of
            true -> 134217724;
            false -> 268435456
        end
    end.

%% Maps a `rt_b_*_vec_make` constructor routine to its vector family subtag, or nil.
xa_vlin_sv_make_subtag(Rtn) ->
    case (Rtn =:= "rt_b_f64_vec_make") of
        true -> 56;
        false -> case (Rtn =:= "rt_b_i64_vec_make") of
            true -> 136;
            false -> case (Rtn =:= "rt_b_f32_vec_make") of
                true -> 88;
                false -> case (Rtn =:= "rt_b_i32_vec_make") of
                    true -> 184;
                    false -> case (Rtn =:= "rt_b_u8_vec_make") of
                        true -> 248;
                        false -> case (Rtn =:= "rt_b_vec_make") of
                            true -> 104;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Maps a `rt_{b,fbip}_*_vec_set` updater routine to its vector family subtag, or nil.
xa_vlin_sv_set_subtag(Rtn) ->
    case ((Rtn =:= "rt_b_f64_vec_set") orelse (Rtn =:= "rt_fbip_f64_vec_set")) of
        true -> 56;
        false -> case ((Rtn =:= "rt_b_i64_vec_set") orelse
            (Rtn =:= "rt_fbip_i64_vec_set") orelse
            (Rtn =:= "rt_b_i64_vec_jpeg_fdct8x8") orelse
            (Rtn =:= "rt_fbip_i64_vec_jpeg_fdct8x8")) of
            true -> 136;
            false -> case ((Rtn =:= "rt_b_f32_vec_set") orelse (Rtn =:= "rt_fbip_f32_vec_set")) of
                true -> 88;
                false -> case ((Rtn =:= "rt_b_i32_vec_set") orelse
                    (Rtn =:= "rt_fbip_i32_vec_set") orelse
                    (Rtn =:= "rt_b_u8_vec_resample_h") orelse
                    (Rtn =:= "rt_fbip_u8_vec_resample_h") orelse
                    (Rtn =:= "rt_b_i32_vec_argon2_fill_block") orelse
                    (Rtn =:= "rt_fbip_i32_vec_argon2_fill_block") orelse
                    (Rtn =:= "rt_b_i32_vec_vp8l_xform") orelse
                    (Rtn =:= "rt_fbip_i32_vec_vp8l_xform") orelse
                    (Rtn =:= "rt_b_i32_vec_jpeg_idct8x8") orelse
                    (Rtn =:= "rt_fbip_i32_vec_jpeg_idct8x8")) of
                    true -> 184;
                    false -> case ((Rtn =:= "rt_b_u8_vec_set") orelse
                        (Rtn =:= "rt_fbip_u8_vec_set") orelse
                        (Rtn =:= "rt_b_u8_vec_set_u16") orelse
                        (Rtn =:= "rt_fbip_u8_vec_set_u16") orelse
                        (Rtn =:= "rt_b_u8_vec_set_u32") orelse
                        (Rtn =:= "rt_fbip_u8_vec_set_u32") orelse
                        (Rtn =:= "rt_b_u8_vec_set_u56") orelse
                        (Rtn =:= "rt_fbip_u8_vec_set_u56") orelse
                        (Rtn =:= "rt_b_u8_vec_copy") orelse
                        (Rtn =:= "rt_fbip_u8_vec_copy") orelse
                        (Rtn =:= "rt_b_u8_vec_fill") orelse
                        (Rtn =:= "rt_fbip_u8_vec_fill") orelse
                        (Rtn =:= "rt_b_secret_slot_aead_seal_into") orelse
                        (Rtn =:= "rt_fbip_secret_slot_aead_seal_into") orelse
                        (Rtn =:= "rt_b_u8_vec_lut256") orelse
                        (Rtn =:= "rt_fbip_u8_vec_lut256") orelse
                        (Rtn =:= "rt_b_u8_vec_swizzle4") orelse
                        (Rtn =:= "rt_fbip_u8_vec_swizzle4") orelse
                        (Rtn =:= "rt_b_u8_vec_deinterleave") orelse
                        (Rtn =:= "rt_fbip_u8_vec_deinterleave") orelse
                        (Rtn =:= "rt_b_u8_vec_interleave") orelse
                        (Rtn =:= "rt_fbip_u8_vec_interleave") orelse
                        (Rtn =:= "rt_b_u8_vec_macc_u8") orelse
                        (Rtn =:= "rt_fbip_u8_vec_macc_u8") orelse
                        (Rtn =:= "rt_b_u8_vec_resample_v16") orelse
                        (Rtn =:= "rt_fbip_u8_vec_resample_v16") orelse
                        (Rtn =:= "rt_b_u8_vec_png_unfilter_row") orelse
                        (Rtn =:= "rt_fbip_u8_vec_png_unfilter_row") orelse
                        (is_list(Rtn) andalso
                            (al_truthy(string_eq_at(Rtn, 0, "rt_b_r5_")) orelse
                                al_truthy(string_eq_at(Rtn, 0, "rt_fbip_r5_")))) orelse
                        (Rtn =:= "rt_b_u8_vec_vp8_lpf") orelse
                        (Rtn =:= "rt_fbip_u8_vec_vp8_lpf")) of
                        true -> 248;
                        false -> case ((Rtn =:= "rt_b_vec_set") orelse (Rtn =:= "rt_fbip_vec_set")) of
                            true -> 104;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Returns the lowering state's known-shape map (FBIP slot 2), or nil when absent.
xa_vlin_sv_km(St) ->
    xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 2).

%% True when lowering runs under `--no-typecheck`, disabling the small-vector fast path completely.
xa_vlin_sv_notc_p(St) ->
    Km = xa_vlin_sv_km(St),
    case (not (Km =:= nil orelse Km =:= [])) of true -> xa_sb_has_p(" ?notc", Km); false -> nil end.

%% Builds the known-shape map key storing an SSA value's proven `(subtag . len)` pair.
xa_vlin_sv_vs_key(V) ->
    (V ++ " vs").

%% Builds the known-shape map key storing an SSA value's proven constant fixnum value.
xa_vlin_sv_ci_key(V) ->
    (V ++ " ci").

%% Stores a key-value entry into the lowering state's known-shape map (FBIP slot 2).
xa_vlin_sv_put_km(K, Val, St) ->
    Km = xa_vlin_sv_km(St),
    xa_air_l_st_set_fbip_at(
        St,
        2,
        xa_sb_put(
            K,
            Val,
            case (Km =:= nil orelse Km =:= []) of
                true -> #{};
                false -> Km
            end
        )
    ).

%% Looks up the first dominating `(subtag . len)` proof of SSA value `v` in `ps`, returning `(pair-or-nil . st)`.
xa_vlin_sv_find_vs_loop(Ps, St) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(nil, St);
        false ->
            P = al_car(Ps),
            Dom = al_nth(2, P),
            case (Dom =:= nil orelse Dom =:= []) of
                true -> al_cons(al_cons(al_nth(0, P), al_nth(1, P)), St);
                false ->
                    Dr = xa_air_opt_kb_sp_dom_p(nil, Dom, St),
                    case al_truthy(al_car(Dr)) of
                        true -> al_cons(al_cons(al_nth(0, P), al_nth(1, P)), al_cdr(Dr));
                        false -> xa_vlin_sv_find_vs_loop(al_cdr(Ps), al_cdr(Dr))
                    end
            end
    end.

%% Looks up the proven `(subtag . len)` pair of SSA value `v`, or nil under `--no-typecheck` or when unproven.
xa_vlin_sv_get_vs(V, St) ->
    case ((not is_list(V)) orelse al_truthy(xa_vlin_sv_notc_p(St))) of
        true -> nil;
        false ->
            Km = xa_vlin_sv_km(St),
            Hit = case (Km =:= nil orelse Km =:= []) of
                true -> nil;
                false -> xa_sb_get_val(xa_vlin_sv_vs_key(V), Km)
            end,
            case (not (is_list(Hit) andalso Hit =/= [])) of
                true -> nil;
                false -> case is_number(al_car(Hit)) of
                    true -> case is_number(al_cdr(Hit)) of
                        true -> Hit;
                        false -> nil
                    end;
                    false -> al_car(xa_vlin_sv_find_vs_loop(Hit, St))
                end
            end
    end.

%% Records a proven `(subtag . len)` pair for SSA value `v` (globally when `dom` is nil, else dominated by block `dom`).
xa_vlin_sv_put_vs_dom(V, Sub, N, Dom, St) ->
    case ((not is_list(V)) orelse
        (not is_number(Sub)) orelse
        (not is_number(N)) orelse
        is_float(N) orelse
        (N < 0) orelse
        (N > xa_vlin_sv_max_len(Sub)) orelse
        al_truthy(xa_vlin_sv_notc_p(St))) of
        true -> St;
        false -> case (Dom =:= nil orelse Dom =:= []) of
            true -> xa_vlin_sv_put_km(xa_vlin_sv_vs_key(V), al_cons(Sub, N), St);
            false -> Km = xa_vlin_sv_km(St),
            K = xa_vlin_sv_vs_key(V),
            Old = case (Km =:= nil orelse Km =:= []) of
                true -> nil;
                false -> xa_sb_get_val(K, Km)
            end,
            Ent = [Sub, N, Dom],
            case ((is_list(Old) andalso Old =/= []) andalso is_number(al_car(Old))) of
                true -> St;
                false -> xa_vlin_sv_put_km(K, al_cons(Ent, xa_air_opt_kb_sp_take(Old, 7, nil)), St)
            end
        end
    end.

%% Records a globally proven `(subtag . len)` pair for SSA value `v` when typechecking is active.
xa_vlin_sv_put_vs(V, Sub, N, St) ->
    xa_vlin_sv_put_vs_dom(V, Sub, N, nil, St).

%% Records a constant fixnum value for SSA value `v` when typechecking is active.
xa_vlin_sv_put_ci(V, N, St) ->
    case ((not is_list(V)) orelse
        (not is_number(N)) orelse
        is_float(N) orelse
        al_truthy(xa_vlin_sv_notc_p(St))) of
        true -> St;
        false -> xa_vlin_sv_put_km(xa_vlin_sv_ci_key(V), N, St)
    end.

%% Looks up the constant fixnum value recorded for SSA value `v`, or nil when unknown or under `--no-typecheck`.
xa_vlin_sv_get_ci(V, St) ->
    case ((not is_list(V)) orelse al_truthy(xa_vlin_sv_notc_p(St))) of
        true -> nil;
        false ->
            Km = xa_vlin_sv_km(St),
            Hit = case (Km =:= nil orelse Km =:= []) of
                true -> nil;
                false -> xa_sb_get_val(xa_vlin_sv_ci_key(V), Km)
            end,
            case (is_number(Hit) andalso (not is_float(Hit))) of
                true -> Hit;
                false -> nil
            end
    end.

%% Copies any globally proven `(sub . N)` vector-shape fact from SSA value `v` to its refinement `nv`.
xa_vlin_sv_copy_vs(V, Nv, St) ->
    Km = xa_vlin_sv_km(St),
    case ((Km =:= nil orelse Km =:= []) orelse (not is_list(V)) orelse (not is_list(Nv))) of
        true -> St;
        false ->
            Vs = xa_sb_get_val(xa_vlin_sv_vs_key(V), Km),
            case ((is_list(Vs) andalso Vs =/= []) andalso is_number(al_car(Vs))) of
                true -> xa_air_l_st_set_fbip_at(St, 2, xa_sb_put(xa_vlin_sv_vs_key(Nv), Vs, Km));
                false -> St
            end
    end.

%% Marks every definition in `defs` with a `'notc` kst sentinel so `--no-typecheck` propagates into every worker.
xa_vlin_sv_mark_notc_defs(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            D12 = xa_air_l_cw_first_n(D, 12, nil),
            Nd = xa_append_fast(
                xa_air_l_cw_first_n(D12, 10, nil),
                xa_air_l_cw_append_kst(xa_air_l_def_tail(D12, 10), [[" ?notc", notc, true]])
            ),
            xa_vlin_sv_mark_notc_defs(al_cdr(Defs), al_cons(xa_dws_def_keep(D, Nd), Acc))
    end.

%% Strips closed-world metadata from `defs` and attaches the `'notc` sentinel when `--no-typecheck` is set.
xa_vlin_sv_strip_defs(Defs, Cmod) ->
    Ds = xa_air_l_cw_strip_defs(Defs, nil),
    case al_truthy(xa_cmod_no_typecheck_p(Cmod)) of
        true -> xa_vlin_sv_mark_notc_defs(Ds, nil);
        false -> Ds
    end.

%% Adds a `'vs` kst entry for a CW-dropped length-indexed typed vector parameter `(S tvec kind N)`.
xa_vlin_sv_cw_dropped_vs(Pn, G, Ok, Acc) ->
    case (al_truthy(Ok) andalso
        is_list(Pn) andalso
        al_truthy(xa_air_l_cw_st_p(G)) andalso
        (al_car(G) =:= s) andalso
        (al_nth(1, G) =:= tvec) andalso
        is_number(al_nth(3, G))) of
        true ->
            Sub = xa_vlin_sv_kind_subtag(al_nth(2, G)),
            case is_number(Sub) of
                true -> al_cons([Pn, vs, al_cons(Sub, al_nth(3, G))], Acc);
                false -> Acc
            end;
        false -> Acc
    end.

%% Resolves a predicate head symbol to the exact vector subtag it enforces (never `vecp`, which accepts raw structs).
xa_vlin_sv_pred_head_subtag(Hd, Env, FnSigs) ->
    case (not is_atom(Hd)) of
        true -> nil;
        false ->
            Raw = al_str(Hd),
            IsAlias = xa_bi_alias_p(Raw),
            Bn = case al_truthy(IsAlias) of
                true -> xa_bi_name(Raw);
                false -> Raw
            end,
            case (Raw =:= "__xa_plain_vec_p") of
                true -> 104;
                false -> case ((not al_truthy(IsAlias)) andalso (not al_truthy(xa_air_l_kw_free_p(Raw, Env, FnSigs)))) of
                    true -> nil;
                    false -> case (Bn =:= "f64-vecp") of
                        true -> 56;
                        false -> case (Bn =:= "i64-vecp") of
                            true -> 136;
                            false -> case (Bn =:= "f32-vecp") of
                                true -> 88;
                                false -> case (Bn =:= "i32-vecp") of
                                    true -> 184;
                                    false -> case (Bn =:= "u8-vecp") of
                                        true -> 248;
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when `e` is a call reading the exact element count of symbol `p` for vector family `sub`.
xa_vlin_sv_len_call_p(E, P, Sub, Env, FnSigs) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case al_truthy(xa_air_proper_list_p(E)) of
                true ->
                    case (xa_list_len(E) =:= 2) of
                        true ->
                            case is_atom(al_car(E)) of
                                true ->
                                    case (al_nth(1, E) =:= P) of
                                        true ->
                                            begin
                                                Raw = al_str(al_car(E)),
                                                IsAlias = xa_bi_alias_p(Raw),
                                                Bn = case al_truthy(IsAlias) of
                                                    true -> xa_bi_name(Raw);
                                                    false -> Raw
                                                end,
                                                Ks = xa_vlin_sv_subtag_kind(Sub),
                                                case (al_truthy(IsAlias) orelse al_truthy(xa_air_l_kw_free_p(Raw, Env, FnSigs))) of
                                                    true ->
                                                        ((Bn =:= "len") orelse (is_list(Ks) andalso (Bn =:= (Ks ++ "-len"))));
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
    end.

%% Extracts constant non-negative length `N` from `(fx= (len p) N)` or `(= (len p) N)` (either operand order).
xa_vlin_sv_len_eq_n(E, P, Sub, Env, FnSigs) ->
    case (not ((is_list(E) andalso E =/= []) andalso
        al_truthy(xa_air_proper_list_p(E)) andalso
        (xa_list_len(E) =:= 3) andalso
        is_atom(al_car(E)))) of
        true -> nil;
        false ->
            Raw = al_str(al_car(E)),
            IsAlias = xa_bi_alias_p(Raw),
            Bn = case al_truthy(IsAlias) of
                true -> xa_bi_name(Raw);
                false -> Raw
            end,
            A1 = al_nth(1, E),
            A2 = al_nth(2, E),
            case ((al_truthy(IsAlias) orelse al_truthy(xa_air_l_kw_free_p(Raw, Env, FnSigs))) andalso
                ((Bn =:= "fx=") orelse (Bn =:= "="))) of
                true ->
                    case (al_truthy(xa_vlin_sv_len_call_p(A1, P, Sub, Env, FnSigs)) andalso
                        is_number(A2) andalso
                        (not is_float(A2)) andalso
                        (A2 >= 0) andalso
                        (A2 =< xa_vlin_sv_max_len(Sub))) of
                        true -> A2;
                        false -> case (al_truthy(xa_vlin_sv_len_call_p(A2, P, Sub, Env, FnSigs)) andalso
                            is_number(A1) andalso
                            (not is_float(A1)) andalso
                            (A1 >= 0) andalso
                            (A1 =< xa_vlin_sv_max_len(Sub))) of
                            true -> A1;
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% Recognizes an `if` test `(and (PRED p) (fx= (len p) N))` on an immutable local `p`, returning `(pname sub N)` or nil.
xa_vlin_sv_if_guard(Tst, Env, FnSigs, St) ->
    case (al_truthy(xa_vlin_sv_notc_p(St)) orelse
        (not ((is_list(Tst) andalso Tst =/= []) andalso
            al_truthy(xa_air_proper_list_p(Tst)) andalso
            (xa_list_len(Tst) =:= 3) andalso
            is_atom(al_car(Tst)) andalso
            (al_str(al_car(Tst)) =:= "and") andalso
            al_truthy(xa_air_l_kw_free_p("and", Env, FnSigs))))) of
        true -> nil;
        false ->
            G1 = al_nth(1, Tst),
            G2 = al_nth(2, Tst),
            case (not ((is_list(G1) andalso G1 =/= []) andalso
                al_truthy(xa_air_proper_list_p(G1)) andalso
                (xa_list_len(G1) =:= 2) andalso
                is_atom(al_nth(1, G1)) andalso
                (not al_null(al_nth(1, G1))) andalso
                (not (al_nth(1, G1) =:= true)))) of
                true -> nil;
                false ->
                    P = al_nth(1, G1),
                    Pn = al_str(P),
                    Vh = xa_sb_get_val(Pn, Env),
                    Sub = case is_list(Vh) of
                        true -> xa_vlin_sv_pred_head_subtag(al_car(G1), Env, FnSigs);
                        false -> nil
                    end,
                    N = case is_number(Sub) of
                        true -> xa_vlin_sv_len_eq_n(G2, P, Sub, Env, FnSigs);
                        false -> nil
                    end,
                    case is_number(N) of
                        true -> [Pn, Sub, N];
                        false -> nil
                    end
            end
    end.

%% Installs a block-dominated `(sub . N)` proof at the entry of an `if` true branch without emitting extra IR.
xa_vlin_sv_apply_if_guard(Vg, Env, St) ->
    B = xa_air_l_st_bname(St),
    case ((Vg =:= nil orelse Vg =:= []) orelse (not is_list(B)) orelse al_truthy(xa_vlin_sv_notc_p(St))) of
        true -> al_cons(Env, St);
        false ->
            CurV = xa_sb_get_val(al_nth(0, Vg), Env),
            case (not is_list(CurV)) of
                true -> al_cons(Env, St);
                false -> al_cons(Env, xa_vlin_sv_put_vs_dom(CurV, al_nth(1, Vg), al_nth(2, Vg), B, St))
            end
    end.

%% Notes a proven vector shape from a direct callee's single return-guard descriptor `(tvec kind N)` or `(tup N)`.
xa_vlin_sv_note_retguard(V, Rg0, St) ->
    case ((not is_list(V)) orelse
        (not (is_list(Rg0) andalso Rg0 =/= [])) orelse
        al_truthy(xa_vlin_sv_notc_p(St))) of
        true -> St;
        false -> case ((al_car(Rg0) =:= tvec) andalso is_number(al_nth(2, Rg0))) of
            true -> xa_vlin_sv_put_vs(V, xa_vlin_sv_kind_subtag(al_nth(1, Rg0)), al_nth(2, Rg0), St);
            false -> case ((al_car(Rg0) =:= tup) andalso is_number(al_nth(1, Rg0))) of
                true -> xa_vlin_sv_put_vs(V, 104, al_nth(1, Rg0), St);
                false -> St
            end
        end
    end.

%% Notes proven vector shapes produced by `rt_b_*_vec_make` (constant length) and `rt_{b,fbip}_*_vec_set` (preserved).
xa_vlin_sv_note_rt_res(RtName, Vnames, ResV, St) ->
    Rlen = case is_list(RtName) of
        true -> al_len(RtName);
        false -> 0
    end,
    case ((Rlen < 12) orelse
        (not is_list(ResV)) orelse
        al_truthy(xa_vlin_sv_notc_p(St)) orelse
        (Vnames =:= nil orelse Vnames =:= []) orelse
        (not (al_truthy(string_eq_at(RtName, al_wrap((Rlen - 9)), "_vec_make")) orelse
            al_truthy(string_eq_at(RtName, al_wrap((Rlen - 8)), "_vec_set"))))) of
        true -> St;
        false ->
            Msub = xa_vlin_sv_make_subtag(RtName),
            case is_number(Msub) of
                true ->
                    N = xa_vlin_sv_get_ci(al_car(Vnames), St),
                    case (is_number(N) andalso (N >= 0) andalso (N =< xa_vlin_sv_max_len(Msub))) of
                        true -> xa_vlin_sv_put_vs(ResV, Msub, N, St);
                        false -> St
                    end;
                false ->
                    Ssub = xa_vlin_sv_set_subtag(RtName),
                    case is_number(Ssub) of
                        true ->
                            Sv = xa_vlin_sv_get_vs(al_car(Vnames), St),
                            case ((is_list(Sv) andalso Sv =/= []) andalso (al_car(Sv) =:= Ssub)) of
                                true -> xa_vlin_sv_put_vs(ResV, Ssub, al_cdr(Sv), St);
                                false -> St
                            end;
                        false -> St
                    end
            end
    end.

%% Loads boxed `val` elements `[idx, end)` from plain vector SSA `src`, prepending them in reverse onto `acc`.
xa_vlin_sv_load_val_elems(Src, Idx, End, Acc, St) ->
    case (Idx >= End) of
        true -> al_cons(Acc, St);
        false ->
            R = xa_air_l_emit1(
                "ve",
                "val",
                "l.load",
                [['imm-type', "val"], [var, Src], ['imm-i', al_wrap((11 + al_wrap((8 * Idx))))]],
                St
            ),
            xa_vlin_sv_load_val_elems(Src, al_wrap((Idx + 1)), End, al_cons([var, al_car(R)], Acc), al_cdr(R))
    end.

%% Loads boxed `val` elements across `(src lo hi)` segments and constructs a fresh plain vector via `h.vec.new`.
xa_vlin_sv_emit_boxed_segs(Out, Segs, Acc, St) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true ->
            R = xa_air_l_emit1("vn", "val", "h.vec.new", lists:reverse(Acc), St),
            al_cons(al_car(R), xa_vlin_sv_put_vs(al_car(R), 104, Out, al_cdr(R)));
        false ->
            Seg = al_car(Segs),
            Lr = xa_vlin_sv_load_val_elems(al_nth(0, Seg), al_nth(1, Seg), al_nth(2, Seg), Acc, St),
            xa_vlin_sv_emit_boxed_segs(Out, al_cdr(Segs), al_car(Lr), al_cdr(Lr))
    end.

%% Copies `nbytes` from tagged vector `src` at `src-off` to untagged alloc `p` at `dst-off` using 8/4/1-byte moves.
xa_vlin_sv_copy_bytes(P, DstOff, Src, SrcOff, Nbytes, St) ->
    case (Nbytes =< 0) of
        true -> St;
        false -> case (Nbytes >= 8) of
            true -> Lr = xa_air_l_emit1("vw", "i64", "l.load", [['imm-type', "i64"], [var, Src], ['imm-i', SrcOff]], St),
            St1 = xa_air_l_emit_0(
                "l.store",
                [['imm-type', "i64"], [var, P], ['imm-i', DstOff], [var, al_car(Lr)]],
                al_cdr(Lr)
            ),
            xa_vlin_sv_copy_bytes(
                P,
                al_wrap((DstOff + 8)),
                Src,
                al_wrap((SrcOff + 8)),
                al_wrap((Nbytes - 8)),
                St1
            );
            false -> case (Nbytes >= 4) of
                true -> Lr_1 = xa_air_l_emit1("vd", "i32", "l.load", [['imm-type', "i32"], [var, Src], ['imm-i', SrcOff]], St),
                St1_1 = xa_air_l_emit_0(
                    "l.store",
                    [['imm-type', "i32"], [var, P], ['imm-i', DstOff], [var, al_car(Lr_1)]],
                    al_cdr(Lr_1)
                ),
                xa_vlin_sv_copy_bytes(
                    P,
                    al_wrap((DstOff + 4)),
                    Src,
                    al_wrap((SrcOff + 4)),
                    al_wrap((Nbytes - 4)),
                    St1_1
                );
                false -> Lr_2 = xa_air_l_emit1("vb", "i8", "l.load", [['imm-type', "i8"], [var, Src], ['imm-i', SrcOff]], St),
                St1_2 = xa_air_l_emit_0(
                    "l.store",
                    [['imm-type', "i8"], [var, P], ['imm-i', DstOff], [var, al_car(Lr_2)]],
                    al_cdr(Lr_2)
                ),
                xa_vlin_sv_copy_bytes(
                    P,
                    al_wrap((DstOff + 1)),
                    Src,
                    al_wrap((SrcOff + 1)),
                    al_wrap((Nbytes - 1)),
                    St1_2
                )
            end
        end
    end.

%% Copies packed `(src byte-off nbytes)` segments sequentially into untagged alloc `p` starting at `dst-off`.
xa_vlin_sv_copy_segs(P, DstOff, Segs, St) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> St;
        false ->
            Seg = al_car(Segs),
            Nb = al_nth(2, Seg),
            St1 = xa_vlin_sv_copy_bytes(P, DstOff, al_nth(0, Seg), al_nth(1, Seg), Nb, St),
            xa_vlin_sv_copy_segs(P, al_wrap((DstOff + Nb)), al_cdr(Segs), St1)
    end.

%% Allocates a packed vector of `(sub . out)`, zeros any trailing padding word, copies `segs`, and tags with `(kind K)`.
xa_vlin_sv_emit_packed_segs(Sub, Out, Segs, St) ->
    Stride = xa_vlin_sv_subtag_stride(Sub),
    KindStr = xa_vlin_sv_subtag_kind(Sub),
    Rawb = al_wrap((16 + al_wrap((Out * Stride)))),
    Totb = (al_wrap((Rawb + 7)) band -8),
    Hdr = al_wrap((al_wrap((Totb * 256)) + Sub)),
    Pr = xa_air_l_emit1("vp", "ptr", "l.alloc", [['imm-i', Totb], ['imm-i', Hdr]], St),
    P = al_car(Pr),
    St1 = xa_air_l_emit_0(
        "l.store",
        [['imm-type', "i64"], [var, P], ['imm-i', 8], ['imm-i', Out]],
        al_cdr(Pr)
    ),
    St2 = case (Rawb < Totb) of
        true ->
            xa_air_l_emit_0(
                "l.store",
                [['imm-type', "i64"], [var, P], ['imm-i', al_wrap((Totb - 8))], ['imm-i', 0]],
                St1
            );
        false -> St1
    end,
    St3 = xa_vlin_sv_copy_segs(P, 16, Segs, St2),
    Tr = xa_air_l_emit1_facts("vr", "val", "l.tag", [[var, P], ['imm-i', 5]], [["kind", KindStr]], St3),
    al_cons(al_car(Tr), xa_vlin_sv_put_vs(al_car(Tr), Sub, Out, al_cdr(Tr))).

%% Emits a small constant-length slice `[lo, hi)` of proven vector `(v, sub, n)` when within the inline cap, else nil.
xa_vlin_sv_try_slice(V, Sub, N, Lo, Hi, St) ->
    Out = case (is_number(Lo) andalso is_number(Hi)) of
        true -> (Hi - Lo);
        false -> -1
    end,
    Cap = case (Sub =:= 104) of
        true -> 12;
        false -> 16
    end,
    case (is_number(Lo) andalso
        is_number(Hi) andalso
        (Lo >= 0) andalso
        (Lo =< Hi) andalso
        (Hi =< N) andalso
        (Out >= 0) andalso
        (Out =< Cap)) of
        true ->
            case (Sub =:= 104) of
                true -> xa_vlin_sv_emit_boxed_segs(Out, [[V, Lo, Hi]], nil, St);
                false ->
                    Stride = xa_vlin_sv_subtag_stride(Sub),
                    xa_vlin_sv_emit_packed_segs(
                        Sub,
                        Out,
                        [[V, al_wrap((11 + al_wrap((Lo * Stride)))), al_wrap((Out * Stride))]],
                        St
                    )
            end;
        false -> nil
    end.

%% Attempts inline AIR-H lowering for small constant-length `vec-append`, `vec-sub`, `vec-take`, `vec-drop`, `vec-tail`.
xa_vlin_sv_try_call_rt(RtName, Vnames, St) ->
    case (al_truthy(xa_vlin_sv_notc_p(St)) orelse (Vnames =:= nil orelse Vnames =:= [])) of
        true -> nil;
        false -> case ((RtName =:= "rt_b_vecx_append") andalso (xa_list_len(Vnames) =:= 2)) of
            true -> Va = al_nth(0, Vnames),
            Vb = al_nth(1, Vnames),
            Sa = xa_vlin_sv_get_vs(Va, St),
            Sb = xa_vlin_sv_get_vs(Vb, St),
            case ((is_list(Sa) andalso Sa =/= []) andalso
                (is_list(Sb) andalso Sb =/= []) andalso
                (al_car(Sa) =:= al_car(Sb)) andalso
                (al_wrap((al_cdr(Sa) + al_cdr(Sb))) =< 12)) of
                true ->
                    Sub = al_car(Sa),
                    M = al_cdr(Sa),
                    N = al_cdr(Sb),
                    Out = al_wrap((M + N)),
                    case (Sub =:= 104) of
                        true -> xa_vlin_sv_emit_boxed_segs(Out, [[Va, 0, M], [Vb, 0, N]], nil, St);
                        false ->
                            Stride = xa_vlin_sv_subtag_stride(Sub),
                            xa_vlin_sv_emit_packed_segs(
                                Sub,
                                Out,
                                [[Va, 11, al_wrap((M * Stride))], [Vb, 11, al_wrap((N * Stride))]],
                                St
                            )
                    end;
                false -> nil
            end;
            false -> case ((RtName =:= "rt_b_vecx_sub") andalso (xa_list_len(Vnames) =:= 3)) of
                true -> Sv = xa_vlin_sv_get_vs(al_nth(0, Vnames), St),
                case (is_list(Sv) andalso Sv =/= []) of
                    true ->
                        xa_vlin_sv_try_slice(
                            al_nth(0, Vnames),
                            al_car(Sv),
                            al_cdr(Sv),
                            xa_vlin_sv_get_ci(al_nth(1, Vnames), St),
                            xa_vlin_sv_get_ci(al_nth(2, Vnames), St),
                            St
                        );
                    false -> nil
                end;
                false -> case ((RtName =:= "rt_b_vecx_take") andalso (xa_list_len(Vnames) =:= 2)) of
                    true -> Sv_1 = xa_vlin_sv_get_vs(al_nth(0, Vnames), St),
                    case (is_list(Sv_1) andalso Sv_1 =/= []) of
                        true ->
                            xa_vlin_sv_try_slice(
                                al_nth(0, Vnames),
                                al_car(Sv_1),
                                al_cdr(Sv_1),
                                0,
                                xa_vlin_sv_get_ci(al_nth(1, Vnames), St),
                                St
                            );
                        false -> nil
                    end;
                    false -> case ((RtName =:= "rt_b_vecx_drop") andalso (xa_list_len(Vnames) =:= 2)) of
                        true -> Sv_2 = xa_vlin_sv_get_vs(al_nth(0, Vnames), St),
                        case (is_list(Sv_2) andalso Sv_2 =/= []) of
                            true ->
                                xa_vlin_sv_try_slice(
                                    al_nth(0, Vnames),
                                    al_car(Sv_2),
                                    al_cdr(Sv_2),
                                    xa_vlin_sv_get_ci(al_nth(1, Vnames), St),
                                    al_cdr(Sv_2),
                                    St
                                );
                            false -> nil
                        end;
                        false -> case ((RtName =:= "rt_b_vecx_tail") andalso (xa_list_len(Vnames) =:= 1)) of
                            true -> Sv_3 = xa_vlin_sv_get_vs(al_nth(0, Vnames), St),
                            case (is_list(Sv_3) andalso Sv_3 =/= []) of
                                true -> xa_vlin_sv_try_slice(al_nth(0, Vnames), al_car(Sv_3), al_cdr(Sv_3), 1, al_cdr(Sv_3), St);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Builds a closed-world frame `'vop` for constant-length vector append/slice builtins, or nil for other builtins.
xa_vlin_sv_cw_frame(Bn, Args, Argc) ->
    case ((Bn =:= "vec-append") andalso (Argc =:= 2)) of
        true -> [vop, append, 0, 0, 2];
        false -> case ((Bn =:= "vec-tail") andalso (Argc =:= 1)) of
            true -> [vop, tail, 1, 0, 1];
            false -> case ((Bn =:= "vec-sub") andalso
                (Argc =:= 3) andalso
                is_number(al_nth(1, Args)) andalso
                (not is_float(al_nth(1, Args))) andalso
                is_number(al_nth(2, Args)) andalso
                (not is_float(al_nth(2, Args)))) of
                true -> [vop, sub, al_nth(1, Args), al_nth(2, Args), 3];
                false -> case ((Bn =:= "vec-take") andalso
                    (Argc =:= 2) andalso
                    is_number(al_nth(1, Args)) andalso
                    (not is_float(al_nth(1, Args)))) of
                    true -> [vop, take, 0, al_nth(1, Args), 2];
                    false -> case ((Bn =:= "vec-drop") andalso
                        (Argc =:= 2) andalso
                        is_number(al_nth(1, Args)) andalso
                        (not is_float(al_nth(1, Args)))) of
                        true -> [vop, drop, al_nth(1, Args), 0, 2];
                        false -> nil
                    end
                end
            end
        end
    end.

%% Extracts `(air-kind . N)` from a closed-world fixed-length vector kind `(S tvec k N)` or plain-vec kind, else nil.
xa_vlin_sv_cw_vec_shape(K) ->
    case (al_truthy(xa_air_l_cw_st_p(K)) andalso
        (al_car(K) =:= s) andalso
        (al_nth(1, K) =:= tvec) andalso
        is_number(al_nth(3, K))) of
        true -> al_cons(al_nth(2, K), al_nth(3, K));
        false -> Pl = xa_air_l_cw_st_plain_len(K),
        case is_number(Pl) of
            true -> al_cons("vec", Pl);
            false -> nil
        end
    end.

%% Builds a closed-world fixed-length vector kind `(S tvec k N)` or `(S tup N)` for valid length `n`, else `'none`.
xa_vlin_sv_cw_mk_kind(K, N) ->
    Sub = xa_vlin_sv_kind_subtag(K),
    case ((Sub =:= nil orelse Sub =:= []) orelse (N < 0) orelse (N > xa_vlin_sv_max_len(Sub))) of
        true -> none;
        false -> case (K =:= "vec") of
            true -> [s, tup, N];
            false -> [s, tvec, K, N]
        end
    end.

%% Evaluates a `'vop` closed-world frame over kind stack `vs`, preserving exact `(S tvec k N)`/`(S tup N)` shapes.
xa_vlin_sv_cw_step(Fr, Vs, Ctx) ->
    Op = al_nth(1, Fr),
    A = al_nth(2, Fr),
    B = al_nth(3, Fr),
    Pr = xa_air_l_cw_take(Vs, al_nth(4, Fr), nil),
    Ks = xa_air_l_cw_k1_all(al_car(Pr), nil),
    K0 = al_car(Ks),
    S0 = xa_vlin_sv_cw_vec_shape(K0),
    Res = case (K0 =:= bot) of
        true -> bot;
        false -> case (S0 =:= nil orelse S0 =:= []) of
            true -> none;
            false -> case (Op =:= append) of
                true -> S1 = xa_vlin_sv_cw_vec_shape(al_nth(1, Ks)),
                case ((is_list(S1) andalso S1 =/= []) andalso (al_car(S0) =:= al_car(S1))) of
                    true -> xa_vlin_sv_cw_mk_kind(al_car(S0), (al_cdr(S0) + al_cdr(S1)));
                    false -> none
                end;
                false -> case (Op =:= sub) of
                    true -> case ((A >= 0) andalso (A =< B) andalso (B =< al_cdr(S0))) of
                        true -> xa_vlin_sv_cw_mk_kind(al_car(S0), (B - A));
                        false -> none
                    end;
                    false -> case (Op =:= take) of
                        true -> case ((B >= 0) andalso (B =< al_cdr(S0))) of
                            true -> xa_vlin_sv_cw_mk_kind(al_car(S0), B);
                            false -> none
                        end;
                        false -> case ((Op =:= drop) orelse (Op =:= tail)) of
                            true -> case ((A >= 0) andalso (A =< al_cdr(S0))) of
                                true -> xa_vlin_sv_cw_mk_kind(al_car(S0), (al_cdr(S0) - A));
                                false -> none
                            end;
                            false -> none
                        end
                    end
                end
            end
        end
    end,
    al_cons(al_cons(Res, al_cdr(Pr)), Ctx).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

