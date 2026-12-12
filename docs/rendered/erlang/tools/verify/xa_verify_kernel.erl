% [Alien pure view (erlang) | 170 fns, 0 structs | 0 effectful]
% effects: pmap=2
-module(alien_mod).
-export([xan_lin_const/1, xan_lin_var/1, xan_lin_var_c/2, xan_lin_scale_coeffs/3, xan_lin_scale/2, xan_lin_merge_coeffs/3, xan_lin_add/2, xan_lin_neg_coeffs/2, xan_lin_neg/1, xan_lin_sub/2, xan_lin_diff/2, xan_lin_lt/2, xan_lin_is_contra_p/1, xan_lin_is_taut_p/1, xan_lin_coeff/2, xan_lin_coeffs_gcd/2, xan_lin_all_div_p/2, xan_lin_div_coeffs/3, xan_lin_cg_div/2, xan_term_kind/2, xan_term_is_int_p/2, xan_lin_valid_coeffs_p/3, xan_lin_valid_p/2, xan_mono_cmp/2, xan_mono_mul/3, xan_poly_const/1, xan_poly_var/1, xan_poly_add/3, xan_poly_scale/3, xan_poly_neg/1, xan_poly_sub/2, xan_poly_mul_term/4, xan_poly_mul_loop/3, xan_poly_mul/2, xan_k_poly_valid_binder_p/1, xan_k_poly_of_ast/2, xan_k_poly_fold_add/3, xan_k_poly_fold_mul/3, xan_k_poly_fold_sub/3, xan_k_poly_eval_par_binds/4, xan_k_poly_eval_seq_binds/2, xan_k_poly_progn/2, xan_k_make_poly_env/3, xan_k_check_poly_law/3, xan_k_poly_of_lin_rhs/4, xan_k_poly_lin_loop/4, xan_k_poly_replay_defs/5, xan_k_check_poly_def_eq/6, xan_pair_mem_sym_p/3, xan_exact_int_vec_kind_p/1, xan_terms_disjoint_p/3, xan_k_check_teq_list/7, xan_k_check_teq/7, xan_k_load_bank/3, xan_k_eval_comb/4, xan_k_extract_unit_bound/2, xan_k_cg_mccormick/4, xan_k_cg_mul_const/4, xan_k_cg_mul_sq/2, xan_k_cg_fdiv_c/2, xan_k_cg_fmod_c/2, xan_k_cg_fdiv_var/4, xan_k_cg_eq_step/8, xan_k_cg_step/7, xan_k_replay_cg/7, xan_k_check_refutation/6, xan_s_adj_add_one/4, xan_s_adj_add/4, xan_s_cc_init_hyps/2, xan_s_cc_bfs_step/8, xan_s_cc_find_proof/3, xan_s_cc_add_struct_projs/3, xan_s_cc_group_apps_loop/4, xan_s_cc_multi_buckets/3, xan_s_cc_build_buckets/2, xan_s_cc_args_proofs/4, xan_s_cc_inj_fields/8, xan_s_cc_pair_step/6, xan_s_cc_round_bucket/4, xan_s_cc_round_buckets/4, xan_s_cc_saturate_buckets/4, xan_s_cc_check_tne/2, xan_s_cc_check_disjoint_inner/4, xan_s_cc_check_disjoint_list/3, xan_s_cc_check_disjoint/3, xan_s_cc_collect_int_eqs_inner/5, xan_s_cc_collect_int_eqs_list/4, xan_s_cc_collect_int_eqs/4, xan_s_emit_step/3, xan_s_inject_cc_eqs/2, xan_s_find_fdiv_c_pair/4, xan_s_inject_static_nl/4, xan_s_gcd_norm_loop/6, xan_s_dedup_active/2, xan_s_norm_and_dedup/2, xan_s_collect_bounds/3, xan_s_emit_one_mccormick/9, xan_s_find_fmod_and_mul/5, xan_s_find_fmod_and_mul_loop/7, xan_s_enrich_nl/7, xan_s_build_poly_defs/6, xan_s_find_undef_unit_var/2, xan_s_find_undef_unit_loop/3, xan_s_poly_def_pass_eqs/4, xan_s_poly_def_pass_muls/5, xan_s_try_poly_contra/4, xan_s_scan_poly_strict/4, xan_s_collect_nl_vars/3, xan_s_find_unit_eq/2, xan_s_pick_unit_var/3, xan_s_subst_var_loop/10, xan_s_elim_unit_eqs/4, xan_s_count_signs_fused/5, xan_s_pick_best_var/5, xan_s_part_by_var/5, xan_s_fm_cross_inner/9, xan_s_fm_cross/8, xan_s_fm_loop/2, xan_rat_le_p/2, xan_rat_max/2, xan_rat_min/2, xan_eval_other_vars/4, xan_trace_upper/4, xan_trace_lower/4, xan_s_backsub_int/2, xan_s_classify_nl_loop/6, xan_s_classify_nl/2, xan_s_try_bound_comb/7, xan_s_prop_one_ineq_vars/7, xan_s_prop_bounds_pass/5, xan_s_prop_bounds_rounds/5, xan_s_refute_lia_ex/7, xan_s_prove_lia_only_ex/5, xan_s_find_vlen_id/3, xan_s_cc_add_vec_axioms/7, xan_s_add_int_args/3, xan_s_add_bucket_int_args/3, xan_s_add_buckets_int_args/3, xan_s_add_tne_ints/3, xan_s_add_adj_ints/3, xan_s_cc_relevant_ints/4, xan_s_cc_add_lia_eqs_inner/9, xan_s_cc_add_lia_eqs_loop/8, xan_prove_refutation_core/5, xan_prove_refutation/5]).

%% Construct a constant linear inequality k <= 0 with empty variable terms.
xan_lin_const(K) ->
    [K].

%% Construct the unit linear expression 1 * x_v <= 0.
xan_lin_var(V) ->
    [0 | [al_cons(V, 1)]].

%% Construct the single-term linear expression c * x_v <= 0 (or 0 <= 0 when c = 0).
xan_lin_var_c(V, C) ->
    case (C == 0) of
        true -> [0];
        false -> [0 | [al_cons(V, C)]]
    end.

%% Scale every sparse (var . coeff) term by an exact BigInt weight, dropping zeroed terms.
xan_lin_scale_coeffs(Cs, W, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Cs),
            Nc = (al_cdr(P) * W),
            case (Nc == 0) of
                true -> xan_lin_scale_coeffs(al_cdr(Cs), W, Acc);
                false -> xan_lin_scale_coeffs(al_cdr(Cs), W, al_cons(al_cons(al_car(P), Nc), Acc))
            end
    end.

%% Multiply a canonical linear inequality by an exact BigInt scalar, sharing it for unit weight.
xan_lin_scale(Lin, W) ->
    case (W == 0) of
        true -> [0];
        false -> case (W =:= 1) of
            true -> Lin;
            false -> al_cons((al_car(Lin) * W), xan_lin_scale_coeffs(al_cdr(Lin), W, nil))
        end
    end.

%% Merge two ascending sparse variable-coefficient lists by exact BigInt addition, cancelling zeroes.
xan_lin_merge_coeffs(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xan_rev_append(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xan_rev_append(Acc, A);
            false -> Pa = al_car(A),
            Pb = al_car(B),
            Va = al_car(Pa),
            Vb = al_car(Pb),
            case (Va < Vb) of
                true -> xan_lin_merge_coeffs(al_cdr(A), B, al_cons(Pa, Acc));
                false -> case (Va > Vb) of
                    true -> xan_lin_merge_coeffs(A, al_cdr(B), al_cons(Pb, Acc));
                    false -> Sc = (al_cdr(Pa) + al_cdr(Pb)),
                    case (Sc == 0) of
                        true -> xan_lin_merge_coeffs(al_cdr(A), al_cdr(B), Acc);
                        false -> xan_lin_merge_coeffs(al_cdr(A), al_cdr(B), al_cons(al_cons(Va, Sc), Acc))
                    end
                end
            end
        end
    end.

%% Add two canonical linear inequalities using exact BigInt arithmetic.
xan_lin_add(L1, L2) ->
    al_cons((al_car(L1) + al_car(L2)), xan_lin_merge_coeffs(al_cdr(L1), al_cdr(L2), nil)).

%% Negate ordered exact nonzero coefficients, sharing the last result cell with the final list.
xan_lin_neg_coeffs(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Cs),
            Neg = al_cons(al_car(P), (0 - al_cdr(P))),
            Rem = al_cdr(Cs),
            case (Rem =:= nil orelse Rem =:= []) of
                true -> xan_rev_append(Acc, [Neg]);
                false -> xan_lin_neg_coeffs(Rem, al_cons(Neg, Acc))
            end
    end.

%% Negate a canonical linear form directly: exact negation cannot introduce zero coefficients.
xan_lin_neg(L) ->
    al_cons((0 - al_car(L)), xan_lin_neg_coeffs(al_cdr(L), nil)).

%% Subtract two canonical linear forms (l1 - l2) in exact BigInt arithmetic.
xan_lin_sub(L1, L2) ->
    xan_lin_add(L1, xan_lin_neg(L2)).

%% Linear form v1 - v2 over two term variables (v1 <= v2 when asserted as <= 0).
xan_lin_diff(V1, V2) ->
    xan_lin_sub(xan_lin_var(V1), xan_lin_var(V2)).

%% Linear form v1 - v2 + 1 over two term variables (strict v1 < v2 when asserted as <= 0).
xan_lin_lt(V1, V2) ->
    xan_lin_add(xan_lin_diff(V1, V2), xan_lin_const(1)).

%% Return true if a canonical linear inequality is a constant contradiction (c0 <= 0 with c0 > 0).
xan_lin_is_contra_p(L) ->
    (al_null(al_cdr(L)) andalso (al_car(L) > 0)).

%% Return true if a canonical linear inequality is a trivial tautology (c0 <= 0 with c0 <= 0).
xan_lin_is_taut_p(L) ->
    (al_null(al_cdr(L)) andalso (al_car(L) =< 0)).

%% Look up the exact BigInt coefficient of a variable in an ascending sparse coefficient list.
xan_lin_coeff(Cs, V) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> 0;
        false ->
            P = al_car(Cs),
            case (al_car(P) == V) of
                true -> al_cdr(P);
                false -> case (al_car(P) > V) of
                    true -> 0;
                    false -> xan_lin_coeff(al_cdr(Cs), V)
                end
            end
    end.

%% Return the gcd across sparse coefficients, stopping at a unit coefficient.
xan_lin_coeffs_gcd(Cs, G) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> G;
        false ->
            C = al_cdr(al_car(Cs)),
            case ((C =:= 1) orelse (C =:= -1)) of
                true -> 1;
                false ->
                    Ng = xan_gcd(G, C),
                    case (Ng == 1) of
                        true -> 1;
                        false -> xan_lin_coeffs_gcd(al_cdr(Cs), Ng)
                    end
            end
    end.

%% Verify that a positive divisor d evenly divides every variable coefficient of a linear form.
xan_lin_all_div_p(Cs, D) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case (al_mod(al_cdr(al_car(Cs)), D) == 0) of
            true -> xan_lin_all_div_p(al_cdr(Cs), D);
            false -> nil
        end
    end.

%% Divide every variable coefficient by an exact common divisor d.
xan_lin_div_coeffs(Cs, D, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Cs),
            xan_lin_div_coeffs(al_cdr(Cs), D, al_cons(al_cons(al_car(P), al_div(al_cdr(P), D)), Acc))
    end.

%% Exact CG integer division cut: requires d > 0 and d | c_i for all i
xan_lin_cg_div(L, D) ->
    case ((D =< 0) orelse (not al_truthy(xan_lin_all_div_p(al_cdr(L), D)))) of
        true -> nil;
        false -> al_cons(xan_ceil_div(al_car(L), D), xan_lin_div_coeffs(al_cdr(L), D, nil))
    end.

%% Check structural validity of linear form against terms table (all vars must be int terms)
%% Look up the semantic kind of a term ID in the terms table (mul/fdiv/fmod are always 'int).
xan_term_kind(V, Terms) ->
    case ((not is_number(V)) orelse (not maps:is_key(V, Terms))) of
        true -> nil;
        false ->
            D = maps:get(V, Terms, nil),
            Tag = al_at(D, 0),
            case ((Tag =:= mul) orelse
                (Tag =:= 'fdiv-c') orelse
                (Tag =:= 'fmod-c') orelse
                (Tag =:= fdiv) orelse
                (Tag =:= fmod)) of
                true -> int;
                false -> case (Tag =:= var) of
                    true -> al_at(D, 2);
                    false -> case (Tag =:= app) of
                        true -> al_at(D, 3);
                        false -> nil
                    end
                end
            end
    end.

%% Return true if a term ID denotes an integer-typed symbolic term.
xan_term_is_int_p(V, Terms) ->
    xan_int_k_p(xan_term_kind(V, Terms)).

%% Kernel check verifying sparse coefficients are strictly ascending, non-zero, and reference int terms.
xan_lin_valid_coeffs_p(Cs, Prev, Terms) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case (not (is_list(Cs) andalso Cs =/= [])) of
            true -> nil;
            false -> P = al_car(Cs),
            case (not ((is_list(P) andalso P =/= []) andalso
                is_number(al_car(P)) andalso
                is_number(al_cdr(P)) andalso
                (not (al_cdr(P) == 0)) andalso
                ((Prev =:= nil orelse Prev =:= []) orelse (Prev < al_car(P))) andalso
                al_truthy(xan_term_is_int_p(al_car(P), Terms)))) of
                true -> nil;
                false -> xan_lin_valid_coeffs_p(al_cdr(Cs), al_car(P), Terms)
            end
        end
    end.

%% Kernel check verifying a linear inequality is canonically well-formed over integer terms.
xan_lin_valid_p(L, Terms) ->
    case (is_list(L) andalso L =/= []) of
        true ->
            case is_number(al_car(L)) of
                true ->
                    xan_lin_valid_coeffs_p(al_cdr(L), nil, Terms);
                false -> nil
            end;
        false -> nil
    end.

%% Pure lexicographic order on sparse monomials (guarantees multiplicative monotonicity over Z[x]).
xan_mono_cmp(M1, M2) ->
    case ((M1 =:= nil orelse M1 =:= []) andalso (M2 =:= nil orelse M2 =:= [])) of
        true -> 0;
        false -> case (M1 =:= nil orelse M1 =:= []) of
            true -> -1;
            false -> case (M2 =:= nil orelse M2 =:= []) of
                true -> 1;
                false -> P1 = al_car(M1),
                P2 = al_car(M2),
                V1 = al_car(P1),
                V2 = al_car(P2),
                E1 = al_cdr(P1),
                E2 = al_cdr(P2),
                case (V1 < V2) of
                    true -> 1;
                    false -> case (V1 > V2) of
                        true -> -1;
                        false -> case (E1 < E2) of
                            true -> -1;
                            false -> case (E1 > E2) of
                                true -> 1;
                                false -> xan_mono_cmp(al_cdr(M1), al_cdr(M2))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Multiply two canonical sparse monomials by adding exponents of shared variables.
xan_mono_mul(M1, M2, Acc) ->
    case (M1 =:= nil orelse M1 =:= []) of
        true -> xan_rev_append(Acc, M2);
        false -> case (M2 =:= nil orelse M2 =:= []) of
            true -> xan_rev_append(Acc, M1);
            false -> P1 = al_car(M1),
            P2 = al_car(M2),
            V1 = al_car(P1),
            V2 = al_car(P2),
            case (V1 < V2) of
                true -> xan_mono_mul(al_cdr(M1), M2, al_cons(P1, Acc));
                false -> case (V1 > V2) of
                    true -> xan_mono_mul(M1, al_cdr(M2), al_cons(P2, Acc));
                    false -> xan_mono_mul(al_cdr(M1), al_cdr(M2), al_cons(al_cons(V1, (al_cdr(P1) + al_cdr(P2))), Acc))
                end
            end
        end
    end.

%% Construct a constant multivariate integer polynomial (nil for 0).
xan_poly_const(K) ->
    case (K == 0) of
        true -> nil;
        false -> [al_cons(nil, K)]
    end.

%% Construct a single-variable linear polynomial x_v over Z.
xan_poly_var(V) ->
    [al_cons([al_cons(V, 1)], 1)].

%% Add two canonical lex-sorted multivariate polynomials over Z, cancelling zero terms.
xan_poly_add(P1, P2, Acc) ->
    case (P1 =:= nil orelse P1 =:= []) of
        true -> xan_rev_append(Acc, P2);
        false -> case (P2 =:= nil orelse P2 =:= []) of
            true -> xan_rev_append(Acc, P1);
            false -> T1 = al_car(P1),
            T2 = al_car(P2),
            C = xan_mono_cmp(al_car(T1), al_car(T2)),
            case (C < 0) of
                true -> xan_poly_add(al_cdr(P1), P2, al_cons(T1, Acc));
                false -> case (C > 0) of
                    true -> xan_poly_add(P1, al_cdr(P2), al_cons(T2, Acc));
                    false -> Sc = (al_cdr(T1) + al_cdr(T2)),
                    case (Sc == 0) of
                        true -> xan_poly_add(al_cdr(P1), al_cdr(P2), Acc);
                        false -> xan_poly_add(al_cdr(P1), al_cdr(P2), al_cons(al_cons(al_car(T1), Sc), Acc))
                    end
                end
            end
        end
    end.

%% Multiply every term of a multivariate polynomial by an exact BigInt scalar.
xan_poly_scale(P, K, Acc) ->
    case ((K == 0) orelse (P =:= nil orelse P =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            T0 = al_car(P),
            xan_poly_scale(al_cdr(P), K, al_cons(al_cons(al_car(T0), (al_cdr(T0) * K)), Acc))
    end.

%% Negate a multivariate integer polynomial.
xan_poly_neg(P) ->
    xan_poly_scale(P, -1, nil).

%% Subtract two multivariate integer polynomials (p1 - p2).
xan_poly_sub(P1, P2) ->
    xan_poly_add(P1, xan_poly_neg(P2), nil).

%% Multiply a polynomial by a single (monomial, coefficient) term while preserving lex order.
xan_poly_mul_term(M, K, P, Acc) ->
    case (P =:= nil orelse P =:= []) of
        true -> lists:reverse(Acc);
        false ->
            T0 = al_car(P),
            xan_poly_mul_term(
                M,
                K,
                al_cdr(P),
                al_cons(al_cons(xan_mono_mul(M, al_car(T0), nil), (K * al_cdr(T0))), Acc)
            )
    end.

%% Accumulate partial term products for multivariate polynomial multiplication.
xan_poly_mul_loop(P1, P2, Acc) ->
    case (P1 =:= nil orelse P1 =:= []) of
        true -> Acc;
        false ->
            T0 = al_car(P1),
            Prod = xan_poly_mul_term(al_car(T0), al_cdr(T0), P2, nil),
            xan_poly_mul_loop(al_cdr(P1), P2, xan_poly_add(Acc, Prod, nil))
    end.

%% Multiply two canonical multivariate integer polynomials over Z.
xan_poly_mul(P1, P2) ->
    case ((P1 =:= nil orelse P1 =:= []) orelse (P2 =:= nil orelse P2 =:= [])) of
        true -> nil;
        false -> xan_poly_mul_loop(P1, P2, nil)
    end.

%% Standalone Kernel Check for Pure Ring Polynomial Laws (law / bidi-law / verify-theorem)
%% Kernel check ensuring a polynomial law variable or let binder is a non-reserved symbol.
xan_k_poly_valid_binder_p(S) ->
    case al_truthy(xan_name_sym_p(S)) of
        true ->
            (not al_truthy(xan_reserved_op_p(S)));
        false -> nil
    end.

%% Kernel ring evaluator compiling a pure (+, -, *, let, let*, progn) AST into a canonical polynomial over Z.
xan_k_poly_of_ast(Expr, Env) ->
    case is_number(Expr) of
        true -> al_cons(true, xan_poly_const(Expr));
        false -> case is_atom(Expr) of
            true -> case ((not (Expr =:= nil orelse Expr =:= [])) andalso
                (not (Expr =:= true)) andalso
                maps:is_key(Expr, Env)) of
                true -> al_cons(true, maps:get(Expr, Env, nil));
                false -> al_cons(nil, "unbound variable in polynomial law")
            end;
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                al_truthy(xan_proper_list_p(Expr)) andalso
                is_atom(al_car(Expr))) of
                true -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                N = xan_proper_list_len(Args),
                case maps:is_key(Hd, Env) of
                    true -> xan_err_cat("local variable cannot be called in polynomial law: ", al_str(Hd));
                    false -> case (Hd =:= '+') of
                        true -> case (N < 2) of
                            true -> al_cons(nil, "bad + arity");
                            false -> xan_k_poly_fold_add(Args, Env, nil)
                        end;
                        false -> case (Hd =:= '*') of
                            true -> case (N < 2) of
                                true -> al_cons(nil, "bad * arity");
                                false -> xan_k_poly_fold_mul(Args, Env, xan_poly_const(1))
                            end;
                            false -> case (Hd =:= '-') of
                                true -> case (N =:= 1) of
                                    true -> xan_let_ok((r(xan_k_poly_of_ast(al_car(Args), Env)))(), al_cons(true, xan_poly_neg(r)));
                                    false -> case (N >= 2) of
                                        true -> xan_let_ok((r0(xan_k_poly_of_ast(al_car(Args), Env)))(), xan_k_poly_fold_sub(al_cdr(Args), Env, r0));
                                        false -> al_cons(nil, "bad - arity")
                                    end
                                end;
                                false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let')) of
                                    true -> case ((N < 2) orelse (not al_truthy(xan_proper_list_p(al_car(Args))))) of
                                        true -> al_cons(nil, "malformed let in law");
                                        false ->
                                            xan_let_ok(
                                                (br(xan_k_poly_eval_par_binds(al_car(Args), Env, Env, #{})))(),
                                                xan_k_poly_progn(al_cdr(Args), br)
                                            )
                                    end;
                                    false -> case (Hd =:= 'let*') of
                                        true -> case ((N < 2) orelse (not al_truthy(xan_proper_list_p(al_car(Args))))) of
                                            true -> al_cons(nil, "malformed let* in law");
                                            false -> xan_let_ok((br(xan_k_poly_eval_seq_binds(al_car(Args), Env)))(), xan_k_poly_progn(al_cdr(Args), br))
                                        end;
                                        false -> case ((Hd =:= progn) orelse (Hd =:= 'with-arena')) of
                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                true -> al_cons(nil, "empty progn");
                                                false -> xan_k_poly_progn(Args, Env)
                                            end;
                                            false -> xan_err_cat("non-polynomial op in law: ", al_str(Hd))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> al_cons(nil, "non-polynomial expr in law")
            end
        end
    end.

%% Fold n-ary addition into a canonical polynomial in the kernel ring checker.
xan_k_poly_fold_add(Args, Env, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Acc);
        false ->
            xan_let_ok(
                (r(xan_k_poly_of_ast(al_car(Args), Env)))(),
                xan_k_poly_fold_add(al_cdr(Args), Env, xan_poly_add(Acc, r, nil))
            )
    end.

%% Fold n-ary multiplication into a canonical polynomial in the kernel ring checker.
xan_k_poly_fold_mul(Args, Env, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Acc);
        false ->
            xan_let_ok(
                (r(xan_k_poly_of_ast(al_car(Args), Env)))(),
                xan_k_poly_fold_mul(al_cdr(Args), Env, xan_poly_mul(Acc, r))
            )
    end.

%% Fold left-associative subtraction into a canonical polynomial in the kernel ring checker.
xan_k_poly_fold_sub(Args, Env, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Acc);
        false ->
            xan_let_ok(
                (r(xan_k_poly_of_ast(al_car(Args), Env)))(),
                xan_k_poly_fold_sub(al_cdr(Args), Env, xan_poly_sub(Acc, r))
            )
    end.

%% Evaluate parallel let/par-let bindings in the kernel ring evaluator while rejecting duplicate binders.
xan_k_poly_eval_par_binds(Bs, EvalEnv, OutEnv, Seen) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(true, OutEnv);
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso
                (xan_proper_list_len(B) =:= 2) andalso
                al_truthy(xan_k_poly_valid_binder_p(al_car(B))))) of
                true -> al_cons(nil, "bad let binding");
                false -> case maps:is_key(al_car(B), Seen) of
                    true -> al_cons(nil, "duplicate let binder");
                    false -> xan_let_ok(
                        (vr(xan_k_poly_of_ast(al_car(al_cdr(B)), EvalEnv)))(),
                        xan_k_poly_eval_par_binds(
                            al_cdr(Bs),
                            EvalEnv,
                            al_put(OutEnv, al_car(B), vr),
                            al_put(Seen, al_car(B), true)
                        )
                    )
                end
            end
    end.

%% Evaluate sequential let* bindings in the kernel ring evaluator.
xan_k_poly_eval_seq_binds(Bs, Env) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(true, Env);
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso
                (xan_proper_list_len(B) =:= 2) andalso
                al_truthy(xan_k_poly_valid_binder_p(al_car(B))))) of
                true -> al_cons(nil, "bad let* binding");
                false ->
                    xan_let_ok(
                        (vr(xan_k_poly_of_ast(al_car(al_cdr(B)), Env)))(),
                        xan_k_poly_eval_seq_binds(al_cdr(Bs), al_put(Env, al_car(B), vr))
                    )
            end
    end.

%% Evaluate a progn/with-arena sequence in the kernel ring evaluator, checking every expression.
xan_k_poly_progn(Xs, Env) ->
    case al_null(al_cdr(Xs)) of
        true -> xan_k_poly_of_ast(al_car(Xs), Env);
        false -> xan_let_ok((r(xan_k_poly_of_ast(al_car(Xs), Env)))(), xan_k_poly_progn(al_cdr(Xs), Env))
    end.

%% Map distinct law variables to fresh polynomial indeterminate IDs for kernel ring checking.
xan_k_make_poly_env(Vars, Idx, Env) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(true, Env);
        false -> case (not (is_list(Vars) andalso Vars =/= [])) of
            true -> [nil];
            false -> V = al_car(Vars),
            case ((not al_truthy(xan_k_poly_valid_binder_p(V))) orelse maps:is_key(V, Env)) of
                true -> [nil];
                false -> xan_k_make_poly_env(al_cdr(Vars), al_wrap((Idx + 1)), al_put(Env, V, xan_poly_var(Idx)))
            end
        end
    end.

%% Zero-trust kernel check certifying a ring identity (law/bidi-law/verify-theorem) by canonical polynomial equality.
xan_k_check_poly_law(Vars, Lhs, Rhs) ->
    Er = xan_k_make_poly_env(Vars, 0, #{}),
    case al_null(al_car(Er)) of
        true -> nil;
        false ->
            Env = al_cdr(Er),
            Pl = xan_k_poly_of_ast(Lhs, Env),
            Pr = xan_k_poly_of_ast(Rhs, Env),
            case al_truthy(al_car(Pl)) of
                true ->
                    case al_truthy(al_car(Pr)) of true -> (al_cdr(Pl) =:= al_cdr(Pr)); false -> nil end;
                false -> nil
            end
    end.

%% Kernel check for polynomial identity over bank + terms definitions
xan_k_poly_of_lin_rhs(V, C0, Cs, Pmap) ->
    xan_k_poly_lin_loop(V, Cs, Pmap, xan_poly_const((0 - C0))).

%% Substitute existing polynomial definitions into the remaining terms of a linear equality RHS.
xan_k_poly_lin_loop(V, Cs, Pmap, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Cs),
            U = al_car(P),
            C = al_cdr(P),
            case (U == V) of
                true -> xan_k_poly_lin_loop(V, al_cdr(Cs), Pmap, Acc);
                false ->
                    Pu = al_map_get_or(Pmap, U, xan_poly_var(U)),
                    Term = xan_poly_scale(Pu, (0 - C), nil),
                    xan_k_poly_lin_loop(V, al_cdr(Cs), Pmap, xan_poly_add(Acc, Term, nil))
            end
    end.

%% Zero-trust kernel replayer verifying acyclic lin-def and mul-def polynomial substitutions against the CG bank.
xan_k_poly_replay_defs(Steps, Bank, BankN, Terms, Pmap) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> al_cons(true, Pmap);
        false ->
            St = al_car(Steps),
            Tag = case (is_list(St) andalso St =/= []) of
                true -> al_car(St);
                false -> nil
            end,
            case ((Tag =:= 'lin-def') andalso (xan_proper_list_len(St) =:= 4)) of
                true -> V = al_nth(1, St),
                I1 = al_nth(2, St),
                I2 = al_nth(3, St),
                case ((not is_number(V)) orelse
                    maps:is_key(V, Pmap) orelse
                    (not al_truthy(xan_term_is_int_p(V, Terms))) orelse
                    (not is_number(I1)) orelse
                    (not is_number(I2)) orelse
                    (I1 < 0) orelse
                    (I1 >= BankN) orelse
                    (I2 < 0) orelse
                    (I2 >= BankN)) of
                    true -> [nil];
                    false ->
                        L1 = maps:get(I1, Bank, nil),
                        L2 = maps:get(I2, Bank, nil),
                        S = xan_lin_add(L1, L2),
                        case ((al_car(S) == 0) andalso al_null(al_cdr(S)) andalso (xan_lin_coeff(al_cdr(L1), V) == 1)) of
                            true ->
                                Pv = xan_k_poly_of_lin_rhs(V, al_car(L1), al_cdr(L1), Pmap),
                                xan_k_poly_replay_defs(al_cdr(Steps), Bank, BankN, Terms, al_put(Pmap, V, Pv));
                            false -> [nil]
                        end
                end;
                false -> case ((Tag =:= 'mul-def') andalso (xan_proper_list_len(St) =:= 2)) of
                    true -> V_1 = al_nth(1, St),
                    case ((not is_number(V_1)) orelse maps:is_key(V_1, Pmap) orelse (not maps:is_key(V_1, Terms))) of
                        true -> [nil];
                        false ->
                            Td = maps:get(V_1, Terms, nil),
                            case (not (al_at(Td, 0) =:= mul)) of
                                true -> [nil];
                                false ->
                                    Va = al_at(Td, 1),
                                    Vb = al_at(Td, 2),
                                    case ((Va == V_1) orelse
                                        (Vb == V_1) orelse
                                        (not al_truthy(xan_term_is_int_p(Va, Terms))) orelse
                                        (not al_truthy(xan_term_is_int_p(Vb, Terms)))) of
                                        true -> [nil];
                                        false ->
                                            Pa = al_map_get_or(Pmap, Va, xan_poly_var(Va)),
                                            Pb = al_map_get_or(Pmap, Vb, xan_poly_var(Vb)),
                                            Pv_1 = xan_poly_mul(Pa, Pb),
                                            xan_k_poly_replay_defs(al_cdr(Steps), Bank, BankN, Terms, al_put(Pmap, V_1, Pv_1))
                                    end
                            end
                    end;
                    false -> [nil]
                end
            end
    end.

%% Zero-trust kernel check proving v1 = v2 via replayed linear and multiplicative polynomial definitions.
xan_k_check_poly_def_eq(Bank, BankN, Terms, V1, V2, DefSteps) ->
    case ((not al_truthy(xan_term_is_int_p(V1, Terms))) orelse
        (not al_truthy(xan_term_is_int_p(V2, Terms))) orelse
        (not al_truthy(xan_proper_list_p(DefSteps)))) of
        true -> nil;
        false ->
            R = xan_k_poly_replay_defs(DefSteps, Bank, BankN, Terms, #{}),
            case al_null(al_car(R)) of
                true -> nil;
                false ->
                    Pmap = al_cdr(R),
                    P1 = al_map_get_or(Pmap, V1, xan_poly_var(V1)),
                    P2 = al_map_get_or(Pmap, V2, xan_poly_var(V2)),
                    (P1 =:= P2)
            end
    end.

%% Helper: check if pair (t1 . t2) or (t2 . t1) is in list of pairs (exact BigInt =)
xan_pair_mem_sym_p(Xs, A, B) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            P = al_car(Xs),
            case (((al_car(P) == A) andalso (al_cdr(P) == B)) orelse ((al_car(P) == B) andalso (al_cdr(P) == A))) of
                true -> true;
                false -> xan_pair_mem_sym_p(al_cdr(Xs), A, B)
            end
    end.

%% Return true for exact integer vector kinds (i64vec, i32vec, u8vec), excluding quantizing f32vec.
xan_exact_int_vec_kind_p(Vt) ->
    ((Vt =:= i64vec) orelse (Vt =:= i32vec) orelse (Vt =:= u8vec)).

%% Kernel check proving two terms are semantically disjoint (distinct ADT ctors, bool lits, or exact str/sym lits).
xan_terms_disjoint_p(T1, T2, Terms) ->
    case ((not is_number(T1)) orelse
        (not is_number(T2)) orelse
        (not maps:is_key(T1, Terms)) orelse
        (not maps:is_key(T2, Terms))) of
        true -> nil;
        false ->
            D1 = maps:get(T1, Terms, nil),
            D2 = maps:get(T2, Terms, nil),
            case ((al_at(D1, 0) =:= app) andalso (al_at(D2, 0) =:= app)) of
                true ->
                    Op1 = al_at(D1, 1),
                    Op2 = al_at(D2, 1),
                    case ((is_list(Op1) andalso Op1 =/= []) andalso
                        (al_car(Op1) =:= ctor) andalso
                        (is_list(Op2) andalso Op2 =/= []) andalso
                        (al_car(Op2) =:= ctor)) of
                        true -> (not (al_cdr(Op1) =:= al_cdr(Op2)));
                        false -> case ((is_list(Op1) andalso Op1 =/= []) andalso
                            (al_car(Op1) =:= 'bool-lit') andalso
                            (is_list(Op2) andalso Op2 =/= []) andalso
                            (al_car(Op2) =:= 'bool-lit')) of
                            true -> (not (al_cdr(Op1) =:= al_cdr(Op2)));
                            false -> case ((is_list(Op1) andalso Op1 =/= []) andalso
                                (al_car(Op1) =:= lit) andalso
                                (is_list(Op2) andalso Op2 =/= []) andalso
                                (al_car(Op2) =:= lit)) of
                                true -> K1 = al_at(D1, 3),
                                K2 = al_at(D2, 3),
                                (((K1 =:= str) orelse (K1 =:= sym)) andalso
                                    (K1 =:= K2) andalso
                                    (not (al_cdr(Op1) =:= al_cdr(Op2))));
                                false -> nil
                            end
                        end
                    end;
                false -> nil
            end
    end.

%% Kernel Term-Equality Checker (xan-k-check-teq) -- enforces matching term kinds + exact int checks
%% Kernel helper verifying pointwise term-equality proofs across argument lists for congruence.
xan_k_check_teq_list(HypsLe, HypsTeq, Terms, Pfs, A1, A2, Depth) ->
    case ((Pfs =:= nil orelse Pfs =:= []) andalso
        (A1 =:= nil orelse A1 =:= []) andalso
        (A2 =:= nil orelse A2 =:= [])) of
        true -> true;
        false -> case ((not (is_list(Pfs) andalso Pfs =/= [])) orelse
            (not (is_list(A1) andalso A1 =/= [])) orelse
            (not (is_list(A2) andalso A2 =/= []))) of
            true -> nil;
            false -> case al_truthy(xan_k_check_teq(HypsLe, HypsTeq, Terms, al_car(Pfs), al_car(A1), al_car(A2), al_wrap((Depth + 1)))) of
                true ->
                    xan_k_check_teq_list(HypsLe, HypsTeq, Terms, al_cdr(Pfs), al_cdr(A1), al_cdr(A2), Depth);
                false -> nil
            end
        end
    end.

%% Zero-trust kernel checker for term-equality proofs (refl, hyp, sym, trans, congr, lia-eq, struct-proj, vec axioms, ctor-inj).
xan_k_check_teq(HypsLe, HypsTeq, Terms, Pf, T1, T2, Depth) ->
    case ((Depth > 64) orelse
        (not (is_list(Pf) andalso Pf =/= [])) orelse
        (not al_truthy(xan_proper_list_p(Pf))) orelse
        (not is_number(T1)) orelse
        (not is_number(T2)) orelse
        (not maps:is_key(T1, Terms)) orelse
        (not maps:is_key(T2, Terms)) orelse
        al_truthy(begin
            K1 = xan_term_kind(T1, Terms),
            K2 = xan_term_kind(T2, Terms),
            (not ((K1 =:= K2) orelse (al_truthy(xan_int_k_p(K1)) andalso al_truthy(xan_int_k_p(K2)))))
        end)) of
        true -> nil;
        false ->
            Tag = al_car(Pf),
            case (Tag =:= refl) of
                true -> (T1 == T2);
                false -> case (Tag =:= hyp) of
                    true -> xan_pair_mem_sym_p(HypsTeq, T1, T2);
                    false -> case ((Tag =:= sym) andalso (xan_proper_list_len(Pf) =:= 2)) of
                        true -> xan_k_check_teq(HypsLe, HypsTeq, Terms, al_car(al_cdr(Pf)), T2, T1, al_wrap((Depth + 1)));
                        false -> case ((Tag =:= trans) andalso (xan_proper_list_len(Pf) =:= 4)) of
                            true -> Mid = al_nth(1, Pf),
                            case is_number(Mid) of
                                true ->
                                    case maps:is_key(Mid, Terms) of
                                        true ->
                                            case al_truthy(xan_k_check_teq(HypsLe, HypsTeq, Terms, al_nth(2, Pf), T1, Mid, al_wrap((Depth + 1)))) of
                                                true ->
                                                    xan_k_check_teq(HypsLe, HypsTeq, Terms, al_nth(3, Pf), Mid, T2, al_wrap((Depth + 1)));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case ((Tag =:= congr) andalso (xan_proper_list_len(Pf) =:= 2)) of
                                true -> D1 = maps:get(T1, Terms, nil),
                                D2 = maps:get(T2, Terms, nil),
                                case (al_at(D1, 0) =:= app) of
                                    true ->
                                        case (al_at(D2, 0) =:= app) of
                                            true ->
                                                case (al_at(D1, 1) =:= al_at(D2, 1)) of
                                                    true ->
                                                        case al_truthy(xan_proper_list_p(al_car(al_cdr(Pf)))) of
                                                            true ->
                                                                xan_k_check_teq_list(HypsLe, HypsTeq, Terms, al_car(al_cdr(Pf)), al_at(D1, 2), al_at(D2, 2), Depth);
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case ((Tag =:= 'lia-eq') andalso (xan_proper_list_len(Pf) =:= 3)) of
                                    true -> case (not (al_truthy(xan_term_is_int_p(T1, Terms)) andalso al_truthy(xan_term_is_int_p(T2, Terms)))) of
                                        true -> nil;
                                        false ->
                                            LtIneq = xan_lin_lt(T1, T2),
                                            GtIneq = xan_lin_lt(T2, T1),
                                            case al_truthy(xan_k_check_refutation(
                                                al_cons(LtIneq, HypsLe),
                                                HypsTeq,
                                                nil,
                                                Terms,
                                                al_nth(1, Pf),
                                                al_wrap((Depth + 1))
                                            )) of
                                                true ->
                                                    xan_k_check_refutation(
                                                        al_cons(GtIneq, HypsLe),
                                                        HypsTeq,
                                                        nil,
                                                        Terms,
                                                        al_nth(2, Pf),
                                                        al_wrap((Depth + 1))
                                                    );
                                                false -> nil
                                            end
                                    end;
                                    false -> case ((Tag =:= 'struct-proj') andalso (xan_proper_list_len(Pf) =:= 2)) of
                                        true -> Idx = al_car(al_cdr(Pf)),
                                        D1_1 = maps:get(T1, Terms, nil),
                                        case (not (is_number(Idx) andalso
                                            (Idx >= 0) andalso
                                            (al_at(D1_1, 0) =:= app) andalso
                                            al_pairp(al_at(D1_1, 1)) andalso
                                            (al_car(al_at(D1_1, 1)) =:= sget) andalso
                                            (xan_proper_list_len(al_at(D1_1, 2)) =:= 1))) of
                                            true -> nil;
                                            false ->
                                                Op1 = al_cdr(al_at(D1_1, 1)),
                                                Sn1 = al_car(Op1),
                                                Fi1 = al_cdr(Op1),
                                                Arg = al_car(al_at(D1_1, 2)),
                                                case (not ((Fi1 == Idx) andalso maps:is_key(Arg, Terms))) of
                                                    true -> nil;
                                                    false ->
                                                        Da = maps:get(Arg, Terms, nil),
                                                        ((al_at(Da, 0) =:= app) andalso
                                                            al_pairp(al_at(Da, 1)) andalso
                                                            (al_car(al_at(Da, 1)) =:= smake) andalso
                                                            (al_cdr(al_at(Da, 1)) =:= Sn1) andalso
                                                            (Idx < xan_proper_list_len(al_at(Da, 2))) andalso
                                                            (al_nth(Idx, al_at(Da, 2)) == T2))
                                                end
                                        end;
                                        false -> case ((Tag =:= 'vec-ref-set-same') andalso (xan_proper_list_len(Pf) =:= 5)) of
                                            true -> EqIj = al_nth(1, Pf),
                                            VlenId = al_nth(2, Pf),
                                            CertGe0 = al_nth(3, Pf),
                                            CertLt = al_nth(4, Pf),
                                            D1_2 = maps:get(T1, Terms, nil),
                                            case (not ((al_at(D1_2, 0) =:= app) andalso
                                                al_pairp(al_at(D1_2, 1)) andalso
                                                (al_car(al_at(D1_2, 1)) =:= vref) andalso
                                                al_truthy(xan_exact_int_vec_kind_p(al_cdr(al_at(D1_2, 1)))) andalso
                                                (xan_proper_list_len(al_at(D1_2, 2)) =:= 2))) of
                                                true -> nil;
                                                false ->
                                                    Vt = al_cdr(al_at(D1_2, 1)),
                                                    Vs = al_nth(0, al_at(D1_2, 2)),
                                                    J = al_nth(1, al_at(D1_2, 2)),
                                                    case (not (maps:is_key(Vs, Terms) andalso
                                                        maps:is_key(VlenId, Terms) andalso
                                                        al_truthy(xan_term_is_int_p(J, Terms)) andalso
                                                        al_truthy(xan_term_is_int_p(VlenId, Terms)))) of
                                                        true -> nil;
                                                        false ->
                                                            Ds = maps:get(Vs, Terms, nil),
                                                            Dl = maps:get(VlenId, Terms, nil),
                                                            case (not ((al_at(Ds, 0) =:= app) andalso
                                                                al_pairp(al_at(Ds, 1)) andalso
                                                                (al_car(al_at(Ds, 1)) =:= vset) andalso
                                                                (al_cdr(al_at(Ds, 1)) =:= Vt) andalso
                                                                (xan_proper_list_len(al_at(Ds, 2)) =:= 3) andalso
                                                                (al_at(Dl, 0) =:= app) andalso
                                                                (al_at(Dl, 1) =:= vlen) andalso
                                                                (xan_proper_list_len(al_at(Dl, 2)) =:= 1) andalso
                                                                (al_car(al_at(Dl, 2)) == al_nth(0, al_at(Ds, 2))))) of
                                                                true -> nil;
                                                                false ->
                                                                    I = al_nth(1, al_at(Ds, 2)),
                                                                    X = al_nth(2, al_at(Ds, 2)),
                                                                    case (X == T2) of
                                                                        true ->
                                                                            case al_truthy(xan_term_is_int_p(I, Terms)) of
                                                                                true ->
                                                                                    case al_truthy(xan_term_is_int_p(X, Terms)) of
                                                                                        true ->
                                                                                            case al_truthy(xan_k_check_teq(HypsLe, HypsTeq, Terms, EqIj, I, J, al_wrap((Depth + 1)))) of
                                                                                                true ->
                                                                                                    case al_truthy(xan_k_check_refutation(
                                                                                                        al_cons(xan_lin_add(xan_lin_var(I), xan_lin_const(1)), HypsLe),
                                                                                                        HypsTeq,
                                                                                                        nil,
                                                                                                        Terms,
                                                                                                        CertGe0,
                                                                                                        al_wrap((Depth + 1))
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            xan_k_check_refutation(
                                                                                                                al_cons(xan_lin_diff(VlenId, I), HypsLe),
                                                                                                                HypsTeq,
                                                                                                                nil,
                                                                                                                Terms,
                                                                                                                CertLt,
                                                                                                                al_wrap((Depth + 1))
                                                                                                            );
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
                                            end;
                                            false -> case ((Tag =:= 'vec-ref-make') andalso (xan_proper_list_len(Pf) =:= 3)) of
                                                true -> CertGe0_1 = al_nth(1, Pf),
                                                CertLt_1 = al_nth(2, Pf),
                                                D1_3 = maps:get(T1, Terms, nil),
                                                case (not ((al_at(D1_3, 0) =:= app) andalso
                                                    al_pairp(al_at(D1_3, 1)) andalso
                                                    (al_car(al_at(D1_3, 1)) =:= vref) andalso
                                                    al_truthy(xan_exact_int_vec_kind_p(al_cdr(al_at(D1_3, 1)))) andalso
                                                    (xan_proper_list_len(al_at(D1_3, 2)) =:= 2))) of
                                                    true -> nil;
                                                    false ->
                                                        Vt_1 = al_cdr(al_at(D1_3, 1)),
                                                        Vm = al_nth(0, al_at(D1_3, 2)),
                                                        J_1 = al_nth(1, al_at(D1_3, 2)),
                                                        case (not (maps:is_key(Vm, Terms) andalso al_truthy(xan_term_is_int_p(J_1, Terms)))) of
                                                            true -> nil;
                                                            false ->
                                                                Dm = maps:get(Vm, Terms, nil),
                                                                case (not ((al_at(Dm, 0) =:= app) andalso
                                                                    al_pairp(al_at(Dm, 1)) andalso
                                                                    (al_car(al_at(Dm, 1)) =:= vmake) andalso
                                                                    (al_cdr(al_at(Dm, 1)) =:= Vt_1) andalso
                                                                    (xan_proper_list_len(al_at(Dm, 2)) =:= 2))) of
                                                                    true -> nil;
                                                                    false ->
                                                                        N = al_nth(0, al_at(Dm, 2)),
                                                                        X_1 = al_nth(1, al_at(Dm, 2)),
                                                                        case (X_1 == T2) of
                                                                            true ->
                                                                                case al_truthy(xan_term_is_int_p(N, Terms)) of
                                                                                    true ->
                                                                                        case al_truthy(xan_term_is_int_p(X_1, Terms)) of
                                                                                            true ->
                                                                                                case al_truthy(xan_k_check_refutation(
                                                                                                    al_cons(xan_lin_add(xan_lin_var(J_1), xan_lin_const(1)), HypsLe),
                                                                                                    HypsTeq,
                                                                                                    nil,
                                                                                                    Terms,
                                                                                                    CertGe0_1,
                                                                                                    al_wrap((Depth + 1))
                                                                                                )) of
                                                                                                    true ->
                                                                                                        xan_k_check_refutation(
                                                                                                            al_cons(xan_lin_diff(N, J_1), HypsLe),
                                                                                                            HypsTeq,
                                                                                                            nil,
                                                                                                            Terms,
                                                                                                            CertLt_1,
                                                                                                            al_wrap((Depth + 1))
                                                                                                        );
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
                                                end;
                                                false -> case ((Tag =:= 'ctor-inj') andalso (xan_proper_list_len(Pf) =:= 5)) of
                                                    true -> C1 = al_nth(1, Pf),
                                                    C2 = al_nth(2, Pf),
                                                    Idx_1 = al_nth(3, Pf),
                                                    EqC = al_nth(4, Pf),
                                                    case (not (is_number(C1) andalso
                                                        is_number(C2) andalso
                                                        maps:is_key(C1, Terms) andalso
                                                        maps:is_key(C2, Terms) andalso
                                                        is_number(Idx_1) andalso
                                                        (Idx_1 >= 0))) of
                                                        true -> nil;
                                                        false ->
                                                            D1_4 = maps:get(C1, Terms, nil),
                                                            D2_1 = maps:get(C2, Terms, nil),
                                                            case (al_at(D1_4, 0) =:= app) of
                                                                true ->
                                                                    case (al_at(D2_1, 0) =:= app) of
                                                                        true ->
                                                                            case al_pairp(al_at(D1_4, 1)) of
                                                                                true ->
                                                                                    case (al_car(al_at(D1_4, 1)) =:= ctor) of
                                                                                        true ->
                                                                                            case (al_at(D1_4, 1) =:= al_at(D2_1, 1)) of
                                                                                                true ->
                                                                                                    case (Idx_1 < xan_proper_list_len(al_at(D1_4, 2))) of
                                                                                                        true ->
                                                                                                            case (Idx_1 < xan_proper_list_len(al_at(D2_1, 2))) of
                                                                                                                true ->
                                                                                                                    case (al_nth(Idx_1, al_at(D1_4, 2)) == T1) of
                                                                                                                        true ->
                                                                                                                            case (al_nth(Idx_1, al_at(D2_1, 2)) == T2) of
                                                                                                                                true ->
                                                                                                                                    xan_k_check_teq(HypsLe, HypsTeq, Terms, EqC, C1, C2, al_wrap((Depth + 1)));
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
                                                            end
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
    end.

%% Kernel CG Bank Loader & Step Replayer
%% Load initial linear inequality hypotheses into the kernel's 0-indexed CG proof bank.
xan_k_load_bank(Hyps, Idx, Bank) ->
    case (Hyps =:= nil orelse Hyps =:= []) of
        true -> al_cons(Idx, Bank);
        false -> xan_k_load_bank(al_cdr(Hyps), al_wrap((Idx + 1)), al_put(Bank, Idx, al_car(Hyps)))
    end.

%% Kernel check computing a strictly positive-weight Farkas linear combination of existing bank inequalities.
xan_k_eval_comb(Wlist, Bank, BankN, Acc) ->
    case (Wlist =:= nil orelse Wlist =:= []) of
        true -> al_cons(true, Acc);
        false -> case (not (is_list(Wlist) andalso Wlist =/= [])) of
            true -> [nil];
            false -> P = al_car(Wlist),
            case (not ((is_list(P) andalso P =/= []) andalso
                is_number(al_car(P)) andalso
                is_number(al_cdr(P)) andalso
                (al_car(P) >= 0) andalso
                (al_car(P) < BankN) andalso
                (al_cdr(P) > 0))) of
                true -> [nil];
                false ->
                    Scaled = xan_lin_scale(maps:get(al_car(P), Bank, nil), al_cdr(P)),
                    xan_k_eval_comb(al_cdr(Wlist), Bank, BankN, xan_lin_add(Acc, Scaled))
            end
        end
    end.

%% Check if inequality is strictly single-variable s*x_v + k <= 0 with s in {1, -1}
xan_k_extract_unit_bound(Lin, ExpectedV) ->
    Cs = al_cdr(Lin),
    case ((is_list(Cs) andalso Cs =/= []) andalso
        al_null(al_cdr(Cs)) andalso
        (al_car(al_car(Cs)) == ExpectedV)) of
        true ->
            S = al_cdr(al_car(Cs)),
            case ((S == 1) orelse (S == -1)) of
                true -> al_cons(S, al_car(Lin));
                false -> nil
            end;
        false -> nil
    end.

%% Kernel McCormick step: re-derive the bilinear envelope for mv = va*vb from two unit bounds in the bank (nil rejects).
xan_k_cg_mccormick(St, Bank, BankN, Terms) ->
    Mv = al_nth(1, St),
    I1 = al_nth(2, St),
    I2 = al_nth(3, St),
    case (not (is_number(Mv) andalso
        maps:is_key(Mv, Terms) andalso
        is_number(I1) andalso
        is_number(I2) andalso
        (I1 >= 0) andalso
        (I1 < BankN) andalso
        (I2 >= 0) andalso
        (I2 < BankN))) of
        true -> nil;
        false ->
            Td = maps:get(Mv, Terms, nil),
            case (not (al_at(Td, 0) =:= mul)) of
                true -> nil;
                false ->
                    Va = al_at(Td, 1),
                    Vb = al_at(Td, 2),
                    case (not (al_truthy(xan_term_is_int_p(Va, Terms)) andalso al_truthy(xan_term_is_int_p(Vb, Terms)))) of
                        true -> nil;
                        false ->
                            B1 = xan_k_extract_unit_bound(maps:get(I1, Bank, nil), Va),
                            B2 = xan_k_extract_unit_bound(maps:get(I2, Bank, nil), Vb),
                            case ((B1 =:= nil orelse B1 =:= []) orelse (B2 =:= nil orelse B2 =:= [])) of
                                true -> nil;
                                false ->
                                    S1 = al_car(B1),
                                    K1 = al_cdr(B1),
                                    S2 = al_car(B2),
                                    K2 = al_cdr(B2),
                                    L0 = xan_lin_const((0 - (K1 * K2))),
                                    L1 = xan_lin_add(L0, xan_lin_var_c(Mv, (0 - (S1 * S2)))),
                                    L2 = xan_lin_add(L1, xan_lin_var_c(Va, (0 - (S1 * K2)))),
                                    xan_lin_add(L2, xan_lin_var_c(Vb, (0 - (S2 * K1))))
                            end
                    end
            end
    end.

%% Kernel mul-const step: (mul-const mvar which-arg idx-le idx-ge side) pins one factor to c by two opposite unit bounds.
xan_k_cg_mul_const(St, Bank, BankN, Terms) ->
    Mv = al_nth(1, St),
    Wa = al_nth(2, St),
    I1 = al_nth(3, St),
    I2 = al_nth(4, St),
    Side = al_nth(5, St),
    case (not (is_number(Mv) andalso
        maps:is_key(Mv, Terms) andalso
        is_number(Wa) andalso
        ((Wa == 0) orelse (Wa == 1)) andalso
        is_number(Side) andalso
        ((Side == 1) orelse (Side == -1)) andalso
        is_number(I1) andalso
        is_number(I2) andalso
        (I1 >= 0) andalso
        (I1 < BankN) andalso
        (I2 >= 0) andalso
        (I2 < BankN))) of
        true -> nil;
        false ->
            Td = maps:get(Mv, Terms, nil),
            case (not (al_at(Td, 0) =:= mul)) of
                true -> nil;
                false ->
                    Va = al_at(Td, 1),
                    Vb = al_at(Td, 2),
                    case (not (al_truthy(xan_term_is_int_p(Va, Terms)) andalso al_truthy(xan_term_is_int_p(Vb, Terms)))) of
                        true -> nil;
                        false ->
                            Vc = case (Wa == 0) of
                                true -> Va;
                                false -> Vb
                            end,
                            Vo = case (Wa == 0) of
                                true -> Vb;
                                false -> Va
                            end,
                            B1 = xan_k_extract_unit_bound(maps:get(I1, Bank, nil), Vc),
                            B2 = xan_k_extract_unit_bound(maps:get(I2, Bank, nil), Vc),
                            case ((not (B1 =:= nil orelse B1 =:= [])) andalso
                                (not (B2 =:= nil orelse B2 =:= [])) andalso
                                (al_car(B1) == 1) andalso
                                (al_car(B2) == -1) andalso
                                ((al_cdr(B1) + al_cdr(B2)) == 0)) of
                                true ->
                                    C = al_cdr(B2),
                                    EqLin = xan_lin_sub(xan_lin_var(Mv), xan_lin_var_c(Vo, C)),
                                    case (Side == 1) of
                                        true -> EqLin;
                                        false -> xan_lin_neg(EqLin)
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% Kernel mul-sq step: a square term x*x of an integer x yields -mv <= 0 (nil rejects).
xan_k_cg_mul_sq(St, Terms) ->
    Mv = al_nth(1, St),
    case (not (is_number(Mv) andalso maps:is_key(Mv, Terms))) of
        true -> nil;
        false ->
            Td = maps:get(Mv, Terms, nil),
            case ((al_at(Td, 0) =:= mul) andalso
                (al_at(Td, 1) == al_at(Td, 2)) andalso
                al_truthy(xan_term_is_int_p(al_at(Td, 1), Terms))) of
                true -> xan_lin_var_c(Mv, -1);
                false -> nil
            end
    end.

%% Kernel fdiv-c step: one side (w = 1 or 2) of the floor-division-by-constant bracket for qv = floor(va / d).
xan_k_cg_fdiv_c(St, Terms) ->
    Qv = al_nth(1, St),
    W = al_nth(2, St),
    case (not (is_number(Qv) andalso
        maps:is_key(Qv, Terms) andalso
        is_number(W) andalso
        ((W == 1) orelse (W == 2)))) of
        true -> nil;
        false ->
            Td = maps:get(Qv, Terms, nil),
            case (not (al_at(Td, 0) =:= 'fdiv-c')) of
                true -> nil;
                false ->
                    Va = al_at(Td, 1),
                    D = al_at(Td, 2),
                    case ((not al_truthy(xan_term_is_int_p(Va, Terms))) orelse (not is_number(D)) orelse (D == 0)) of
                        true -> nil;
                        false -> case (D > 0) of
                            true -> case (W == 1) of
                                true -> xan_lin_sub(xan_lin_var_c(Qv, D), xan_lin_var(Va));
                                false -> xan_lin_add(xan_lin_sub(xan_lin_var(Va), xan_lin_var_c(Qv, D)), xan_lin_const((1 - D)))
                            end;
                            false -> case (W == 1) of
                                true -> xan_lin_sub(xan_lin_var(Va), xan_lin_var_c(Qv, D));
                                false -> xan_lin_add(xan_lin_sub(xan_lin_var_c(Qv, D), xan_lin_var(Va)), xan_lin_const((D + 1)))
                            end
                        end
                    end
            end
    end.

%% Kernel fmod-c step: one of the four (w = 1..4) floor-mod-by-constant facts linking rv, qv = floor(va / d) and va.
xan_k_cg_fmod_c(St, Terms) ->
    Rv = al_nth(1, St),
    Qv = al_nth(2, St),
    W = al_nth(3, St),
    case (not (is_number(Rv) andalso
        is_number(Qv) andalso
        maps:is_key(Rv, Terms) andalso
        maps:is_key(Qv, Terms) andalso
        is_number(W) andalso
        (W >= 1) andalso
        (W =< 4))) of
        true -> nil;
        false ->
            Tr = maps:get(Rv, Terms, nil),
            Tq = maps:get(Qv, Terms, nil),
            case (not ((al_at(Tr, 0) =:= 'fmod-c') andalso
                (al_at(Tq, 0) =:= 'fdiv-c') andalso
                (al_at(Tr, 1) == al_at(Tq, 1)) andalso
                al_truthy(xan_term_is_int_p(al_at(Tr, 1), Terms)) andalso
                is_number(al_at(Tr, 2)) andalso
                is_number(al_at(Tq, 2)) andalso
                (al_at(Tr, 2) == al_at(Tq, 2)) andalso
                (not (al_at(Tr, 2) == 0)))) of
                true -> nil;
                false ->
                    Va = al_at(Tr, 1),
                    D = al_at(Tr, 2),
                    case (W == 1) of
                        true -> xan_lin_add(xan_lin_diff(Rv, Va), xan_lin_var_c(Qv, D));
                        false -> case (W == 2) of
                            true -> xan_lin_sub(xan_lin_diff(Va, Rv), xan_lin_var_c(Qv, D));
                            false -> case (W == 3) of
                                true -> case (D > 0) of
                                    true -> xan_lin_var_c(Rv, -1);
                                    false -> xan_lin_var(Rv)
                                end;
                                false -> case (D > 0) of
                                    true -> xan_lin_add(xan_lin_var(Rv), xan_lin_const((1 - D)));
                                    false -> xan_lin_add(xan_lin_var_c(Rv, -1), xan_lin_const((D + 1)))
                                end
                            end
                        end
                    end
            end
    end.

%% Kernel fdiv-var step: (fdiv-var qv rv pv idx-sign which) floor division by a sign-bounded variable divisor.
xan_k_cg_fdiv_var(St, Bank, BankN, Terms) ->
    Qv = al_nth(1, St),
    Rv = al_nth(2, St),
    Pv = al_nth(3, St),
    Isign = al_nth(4, St),
    W = al_nth(5, St),
    case (not (is_number(Qv) andalso
        is_number(Rv) andalso
        is_number(Pv) andalso
        maps:is_key(Qv, Terms) andalso
        maps:is_key(Rv, Terms) andalso
        maps:is_key(Pv, Terms) andalso
        is_number(Isign) andalso
        (Isign >= 0) andalso
        (Isign < BankN) andalso
        is_number(W) andalso
        (W >= 1) andalso
        (W =< 4))) of
        true -> nil;
        false ->
            Tq = maps:get(Qv, Terms, nil),
            Tr = maps:get(Rv, Terms, nil),
            Tp = maps:get(Pv, Terms, nil),
            case (not ((al_at(Tq, 0) =:= fdiv) andalso
                (al_at(Tr, 0) =:= fmod) andalso
                (al_at(Tp, 0) =:= mul) andalso
                (al_at(Tq, 1) == al_at(Tr, 1)) andalso
                (al_at(Tq, 2) == al_at(Tr, 2)) andalso
                (al_at(Tp, 1) == Qv) andalso
                (al_at(Tp, 2) == al_at(Tq, 2)) andalso
                al_truthy(xan_term_is_int_p(al_at(Tq, 1), Terms)) andalso
                al_truthy(xan_term_is_int_p(al_at(Tq, 2), Terms)))) of
                true -> nil;
                false ->
                    Va = al_at(Tq, 1),
                    Vd = al_at(Tq, 2),
                    Sb = xan_k_extract_unit_bound(maps:get(Isign, Bank, nil), Vd),
                    IsPos = ((not (Sb =:= nil orelse Sb =:= [])) andalso (al_car(Sb) == -1) andalso (al_cdr(Sb) >= 1)),
                    IsNeg = ((not (Sb =:= nil orelse Sb =:= [])) andalso (al_car(Sb) == 1) andalso (al_cdr(Sb) >= 1)),
                    case (not (al_truthy(IsPos) orelse al_truthy(IsNeg))) of
                        true -> nil;
                        false -> case (W == 1) of
                            true -> xan_lin_sub(xan_lin_add(xan_lin_var(Pv), xan_lin_var(Rv)), xan_lin_var(Va));
                            false -> case (W == 2) of
                                true -> xan_lin_sub(xan_lin_var(Va), xan_lin_add(xan_lin_var(Pv), xan_lin_var(Rv)));
                                false -> case (W == 3) of
                                    true -> case al_truthy(IsPos) of
                                        true -> xan_lin_var_c(Rv, -1);
                                        false -> xan_lin_var(Rv)
                                    end;
                                    false -> case al_truthy(IsPos) of
                                        true -> xan_lin_lt(Rv, Vd);
                                        false -> xan_lin_lt(Vd, Rv)
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Kernel poly-eq / teq-le steps: an equality v1 = v2 justified by polynomial definitions or a term-equality proof.
xan_k_cg_eq_step(St, Tag, Bank, BankN, HypsLe, HypsTeq, Terms, Depth) ->
    V1 = al_nth(1, St),
    V2 = al_nth(2, St),
    Pf = al_nth(3, St),
    Side = al_nth(4, St),
    case (is_number(Side) andalso
        ((Side == 1) orelse (Side == -1)) andalso
        al_truthy(case (Tag =:= 'poly-eq') of
            true ->
                case al_truthy(xan_proper_list_p(Pf)) of
                    true ->
                        xan_k_check_poly_def_eq(Bank, BankN, Terms, V1, V2, Pf);
                    false -> nil
                end;
            false ->
                case al_truthy(xan_term_is_int_p(V1, Terms)) of
                    true ->
                        case al_truthy(xan_term_is_int_p(V2, Terms)) of
                            true ->
                                xan_k_check_teq(HypsLe, HypsTeq, Terms, Pf, V1, V2, al_wrap((Depth + 1)));
                            false -> nil
                        end;
                    false -> nil
                end
        end)) of
        true ->
            case (Side == 1) of
                true -> xan_lin_diff(V1, V2);
                false -> xan_lin_diff(V2, V1)
            end;
        false -> nil
    end.

%% Derive the linear fact of one certificate step against the current bank, or nil when the kernel rejects it.
xan_k_cg_step(St, Bank, BankN, HypsLe, HypsTeq, Terms, Depth) ->
    Tag = case ((is_list(St) andalso St =/= []) andalso al_truthy(xan_proper_list_p(St))) of
        true -> al_car(St);
        false -> nil
    end,
    N = case ((is_list(St) andalso St =/= []) andalso al_truthy(xan_proper_list_p(St))) of
        true -> xan_proper_list_len(St);
        false -> 0
    end,
    case ((Tag =:= comb) andalso
        (N =:= 2) andalso
        al_pairp(al_car(al_cdr(St))) andalso
        al_truthy(xan_proper_list_p(al_car(al_cdr(St))))) of
        true -> Cr = xan_k_eval_comb(al_car(al_cdr(St)), Bank, BankN, xan_lin_const(0)),
        case al_null(al_car(Cr)) of
            true -> nil;
            false -> al_cdr(Cr)
        end;
        false -> case ((Tag =:= 'div') andalso (N =:= 3)) of
            true -> Idx = al_nth(1, St),
            D = al_nth(2, St),
            case (not (is_number(Idx) andalso is_number(D) andalso (Idx >= 0) andalso (Idx < BankN) andalso (D > 0))) of
                true -> nil;
                false -> xan_lin_cg_div(maps:get(Idx, Bank, nil), D)
            end;
            false -> case ((Tag =:= mccormick) andalso (N =:= 4)) of
                true -> xan_k_cg_mccormick(St, Bank, BankN, Terms);
                false -> case ((Tag =:= 'mul-const') andalso (N =:= 6)) of
                    true -> xan_k_cg_mul_const(St, Bank, BankN, Terms);
                    false -> case ((Tag =:= 'mul-sq') andalso (N =:= 2)) of
                        true -> xan_k_cg_mul_sq(St, Terms);
                        false -> case ((Tag =:= 'fdiv-c') andalso (N =:= 3)) of
                            true -> xan_k_cg_fdiv_c(St, Terms);
                            false -> case ((Tag =:= 'fmod-c') andalso (N =:= 4)) of
                                true -> xan_k_cg_fmod_c(St, Terms);
                                false -> case ((Tag =:= 'fdiv-var') andalso (N =:= 6)) of
                                    true -> xan_k_cg_fdiv_var(St, Bank, BankN, Terms);
                                    false -> case (((Tag =:= 'poly-eq') orelse (Tag =:= 'teq-le')) andalso (N =:= 5)) of
                                        true -> xan_k_cg_eq_step(St, Tag, Bank, BankN, HypsLe, HypsTeq, Terms, Depth);
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Zero-trust kernel step replayer verifying comb, div, mccormick, mul-const, mul-sq, fdiv/fmod, poly-eq, and teq-le deductions.
xan_k_replay_cg(Steps, Bank, BankN, HypsLe, HypsTeq, Terms, Depth) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> [true | al_cons(BankN, Bank)];
        false -> case (not (is_list(Steps) andalso Steps =/= [])) of
            true -> [nil];
            false -> Res = xan_k_cg_step(al_car(Steps), Bank, BankN, HypsLe, HypsTeq, Terms, Depth),
            case (Res =:= nil orelse Res =:= []) of
                true -> [nil];
                false ->
                    xan_k_replay_cg(
                        al_cdr(Steps),
                        al_put(Bank, BankN, Res),
                        al_wrap((BankN + 1)),
                        HypsLe,
                        HypsTeq,
                        Terms,
                        Depth
                    )
            end
        end
    end.

%% Index the immutable hypothesis list directly for the sparse, no-derivation proof path.
% local
% -spec xan_k_hyp_at(list(any()), integer()) -> any().
xan_k_hyp_at(Hyps, Idx) ->
    case (Hyps =:= nil orelse Hyps =:= []) of
        true -> nil;
        false -> case (Idx =:= 0) of
            true -> al_car(Hyps);
            false -> xan_k_hyp_at(al_cdr(Hyps), al_wrap((Idx - 1)))
        end
    end.

%% Replay a single combination using the same positive integral weights and exact linear arithmetic as the bank.
% local
% -spec xan_k_comb_hyps(list(any()), list(any()), integer(), any()) -> {boolean(), any()}.
xan_k_comb_hyps(Weights, Hyps, N, Acc) ->
    case (Weights =:= nil orelse Weights =:= []) of
        true -> al_cons(true, Acc);
        false ->
            P = al_car(Weights),
            case (not ((is_list(P) andalso P =/= []) andalso
                is_number(al_car(P)) andalso
                is_number(al_cdr(P)) andalso
                (al_car(P) >= 0) andalso
                (al_car(P) < N) andalso
                (al_cdr(P) > 0))) of
                true -> [nil];
                false ->
                    Scaled = xan_lin_scale(xan_k_hyp_at(Hyps, al_car(P)), al_cdr(P)),
                    xan_k_comb_hyps(al_cdr(Weights), Hyps, N, xan_lin_add(Acc, Scaled))
            end
    end.

%% Main Zero-Trust Proof Kernel Entrypoint
xan_k_check_refutation(HypsLe, HypsTeq, HypsTne, Terms, Cert, Depth) ->
    case ((Depth > 64) orelse
        (not (is_list(Cert) andalso Cert =/= [])) orelse
        (not al_truthy(xan_proper_list_p(Cert)))) of
        true -> nil;
        false ->
            Tag = al_car(Cert),
            case ((Tag =:= cg) andalso (xan_proper_list_len(Cert) =:= 3)) of
                true -> Steps = al_nth(1, Cert),
                Cidx = al_nth(2, Cert),
                case (not (is_number(Cidx) andalso (Cidx >= 0) andalso al_truthy(xan_proper_list_p(Steps)))) of
                    true -> nil;
                    false -> case (Steps =:= nil orelse Steps =:= []) of
                        true -> case (Cidx < xan_proper_list_len(HypsLe)) of
                            true ->
                                xan_lin_is_contra_p(xan_k_hyp_at(HypsLe, Cidx));
                            false -> nil
                        end;
                        false -> case (al_null(al_cdr(Steps)) andalso
                            al_pairp(al_car(Steps)) andalso
                            (caar(Steps) =:= comb) andalso
                            (xan_proper_list_len(al_car(Steps)) =:= 2) andalso
                            (Cidx == xan_proper_list_len(HypsLe))) of
                            true -> Weights = al_car(al_cdr(al_car(Steps))),
                            case (is_list(Weights) andalso Weights =/= []) of
                                true ->
                                    case al_truthy(xan_proper_list_p(Weights)) of
                                        true ->
                                            begin
                                                R = xan_k_comb_hyps(Weights, HypsLe, Cidx, xan_lin_const(0)),
                                                case al_truthy(al_car(R)) of true -> xan_lin_is_contra_p(al_cdr(R)); false -> nil end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> Loaded = xan_k_load_bank(HypsLe, 0, #{}),
                            Rr = xan_k_replay_cg(Steps, al_cdr(Loaded), al_car(Loaded), HypsLe, HypsTeq, Terms, Depth),
                            case al_truthy(al_car(Rr)) of
                                true ->
                                    case (Cidx < al_car(al_cdr(Rr))) of
                                        true ->
                                            xan_lin_is_contra_p(maps:get(Cidx, al_cdr(al_cdr(Rr)), nil));
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end
                    end
                end;
                false -> case ((Tag =:= split) andalso (xan_proper_list_len(Cert) =:= 5)) of
                    true -> Lexpr = al_nth(1, Cert),
                    K = al_nth(2, Cert),
                    Lcert = al_nth(3, Cert),
                    Rcert = al_nth(4, Cert),
                    case (not (al_truthy(xan_lin_valid_p(Lexpr, Terms)) andalso is_number(K))) of
                        true -> nil;
                        false ->
                            LeftLe = xan_lin_add(Lexpr, xan_lin_const((0 - K))),
                            RightLe = xan_lin_add(xan_lin_neg(Lexpr), xan_lin_const((K + 1))),
                            case al_truthy(xan_k_check_refutation(
                                al_cons(LeftLe, HypsLe),
                                HypsTeq,
                                HypsTne,
                                Terms,
                                Lcert,
                                al_wrap((Depth + 1))
                            )) of
                                true ->
                                    xan_k_check_refutation(
                                        al_cons(RightLe, HypsLe),
                                        HypsTeq,
                                        HypsTne,
                                        Terms,
                                        Rcert,
                                        al_wrap((Depth + 1))
                                    );
                                false -> nil
                            end
                    end;
                    false -> case ((Tag =:= 'teq-contra') andalso (xan_proper_list_len(Cert) =:= 4)) of
                        true -> T1 = al_nth(1, Cert),
                        T2 = al_nth(2, Cert),
                        Epf = al_nth(3, Cert),
                        case is_number(T1) of
                            true ->
                                case is_number(T2) of
                                    true ->
                                        case al_truthy(xan_pair_mem_sym_p(HypsTne, T1, T2)) of
                                            true ->
                                                xan_k_check_teq(HypsLe, HypsTeq, Terms, Epf, T1, T2, al_wrap((Depth + 1)));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case ((Tag =:= 'ctor-disjoint') andalso (xan_proper_list_len(Cert) =:= 4)) of
                            true -> T1_1 = al_nth(1, Cert),
                            T2_1 = al_nth(2, Cert),
                            Epf_1 = al_nth(3, Cert),
                            case is_number(T1_1) of
                                true ->
                                    case is_number(T2_1) of
                                        true ->
                                            case al_truthy(xan_terms_disjoint_p(T1_1, T2_1, Terms)) of
                                                true ->
                                                    xan_k_check_teq(HypsLe, HypsTeq, Terms, Epf_1, T1_1, T2_1, al_wrap((Depth + 1)));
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
            end
    end.

%% Append a directed equality-proof edge to one node's adjacency list in the CC proof graph.
xan_s_adj_add_one(Adj, A, B, Pf) ->
    al_put(Adj, A, al_cons(al_cons(B, Pf), maps:get(A, Adj, nil))).

%% Insert a bidirectional equality proof edge (forward and sym) into the CC proof graph.
xan_s_adj_add(Adj, A, B, Pf) ->
    case (A =:= B) of
        true -> Adj;
        false -> xan_s_adj_add_one(xan_s_adj_add_one(Adj, A, B, Pf), B, A, [sym, Pf])
    end.

%% Seed the congruence-closure proof graph with all path term-equality hypotheses.
xan_s_cc_init_hyps(HypsTeq, Adj) ->
    case (HypsTeq =:= nil orelse HypsTeq =:= []) of
        true -> Adj;
        false ->
            P = al_car(HypsTeq),
            xan_s_cc_init_hyps(al_cdr(HypsTeq), xan_s_adj_add(Adj, al_car(P), al_cdr(P), [hyp]))
    end.

%% O(1) amortized two-stack BFS shortest path from src to dst in adj -> proof or nil
% -spec xan_s_cc_bfs_step(any(), integer(), any(), any(), any(), integer(), any(), xan_intuset()) -> any().
xan_s_cc_bfs_step(Edges, Cur, Pf, Qfront, Qback, Dst, Adj, Visited) ->
    case (not (Edges =:= nil orelse Edges =:= [])) of
        true -> E = al_car(Edges),
        Nxt = al_car(E),
        Epf = al_cdr(E),
        case maps:is_key(Nxt, Visited) of
            true -> xan_s_cc_bfs_step(al_cdr(Edges), Cur, Pf, Qfront, Qback, Dst, Adj, Visited);
            false ->
                Npf = case (al_car(Pf) =:= refl) of
                    true -> Epf;
                    false -> [trans, Cur, Pf, Epf]
                end,
                case (Nxt =:= Dst) of
                    true -> Npf;
                    false ->
                        xan_s_cc_bfs_step(
                            al_cdr(Edges),
                            Cur,
                            Pf,
                            Qfront,
                            al_cons(al_cons(Nxt, Npf), Qback),
                            Dst,
                            Adj,
                            al_put(Visited, Nxt, true)
                        )
                end
        end;
        false -> case (not (Qfront =:= nil orelse Qfront =:= [])) of
            true -> Item = al_car(Qfront),
            Ncur = al_car(Item),
            Npf_1 = al_cdr(Item),
            case (Ncur =:= Dst) of
                true -> Npf_1;
                false -> xan_s_cc_bfs_step(maps:get(Ncur, Adj, nil), Ncur, Npf_1, al_cdr(Qfront), Qback, Dst, Adj, Visited)
            end;
            false -> case (not (Qback =:= nil orelse Qback =:= [])) of
                true -> Nf = lists:reverse(Qback),
                Item_1 = al_car(Nf),
                Ncur_1 = al_car(Item_1),
                Npf_2 = al_cdr(Item_1),
                case (Ncur_1 =:= Dst) of
                    true -> Npf_2;
                    false -> xan_s_cc_bfs_step(maps:get(Ncur_1, Adj, nil), Ncur_1, Npf_2, al_cdr(Nf), nil, Dst, Adj, Visited)
                end;
                false -> nil
            end
        end
    end.

%% Query the CC proof graph for a shortest certified term-equality proof between two term IDs.
xan_s_cc_find_proof(Adj, Src, Dst) ->
    case (Src =:= Dst) of
        true -> [refl, Src];
        false -> case ((al_len(Adj) =:= 0) orelse
            al_null(maps:get(Src, Adj, nil)) orelse
            al_null(maps:get(Dst, Adj, nil))) of
            true -> nil;
            false -> V0 = al_put(#{}, Src, true),
            xan_s_cc_bfs_step(maps:get(Src, Adj, nil), Src, [refl, Src], nil, nil, Dst, Adj, V0)
        end
    end.

%% Add struct-proj edges directly from terms table
xan_s_cc_add_struct_projs(Tids, Terms, Adj) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> Adj;
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            case ((al_at(Td, 0) =:= app) andalso
                al_pairp(al_at(Td, 1)) andalso
                (al_car(al_at(Td, 1)) =:= sget) andalso
                (xan_proper_list_len(al_at(Td, 2)) =:= 1)) of
                true ->
                    Op = al_cdr(al_at(Td, 1)),
                    Sn = al_car(Op),
                    Fi = al_cdr(Op),
                    Arg = al_car(al_at(Td, 2)),
                    case maps:is_key(Arg, Terms) of
                        true ->
                            Da = maps:get(Arg, Terms, nil),
                            case ((al_at(Da, 0) =:= app) andalso
                                al_pairp(al_at(Da, 1)) andalso
                                (al_car(al_at(Da, 1)) =:= smake) andalso
                                (al_cdr(al_at(Da, 1)) =:= Sn) andalso
                                (Fi < xan_proper_list_len(al_at(Da, 2)))) of
                                true ->
                                    xan_s_cc_add_struct_projs(
                                        al_cdr(Tids),
                                        Terms,
                                        xan_s_adj_add(Adj, Tid, al_nth(Fi, al_at(Da, 2)), ['struct-proj', Fi])
                                    );
                                false -> xan_s_cc_add_struct_projs(al_cdr(Tids), Terms, Adj)
                            end;
                        false -> xan_s_cc_add_struct_projs(al_cdr(Tids), Terms, Adj)
                    end;
                false -> xan_s_cc_add_struct_projs(al_cdr(Tids), Terms, Adj)
            end
    end.

%% Group app terms by (op . kind), preserving deterministic first-seen tid order (never merging distinct kinds).
xan_s_cc_group_apps_loop(Tids, Terms, Acc, OpOrder) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> al_cons(Acc, OpOrder);
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            case (al_at(Td, 0) =:= app) of
                true ->
                    Key = al_cons(al_at(Td, 1), al_at(Td, 3)),
                    Old = maps:get(Key, Acc, nil),
                    Ord1 = case (Old =:= nil orelse Old =:= []) of
                        true -> al_cons(Key, OpOrder);
                        false -> OpOrder
                    end,
                    xan_s_cc_group_apps_loop(al_cdr(Tids), Terms, al_put(Acc, Key, al_cons(Tid, Old)), Ord1);
                false -> xan_s_cc_group_apps_loop(al_cdr(Tids), Terms, Acc, OpOrder)
            end
    end.

%% Keep only operator buckets with at least two application terms since singleton buckets can never form a congruence pair.
xan_s_cc_multi_buckets(Ks, Opmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            B = maps:get(al_car(Ks), Opmap, nil),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> xan_s_cc_multi_buckets(al_cdr(Ks), Opmap, al_cons(lists:reverse(B), Acc));
                false -> xan_s_cc_multi_buckets(al_cdr(Ks), Opmap, Acc)
            end
    end.

%% Group application term IDs by operator symbol and discard singletons to accelerate congruence-closure pair scanning.
xan_s_cc_build_buckets(Tids, Terms) ->
    Gr = xan_s_cc_group_apps_loop(Tids, Terms, #{}, nil),
    xan_s_cc_multi_buckets(al_cdr(Gr), al_car(Gr), nil).

%% Congruence closure step over app terms
%% Collect CC equality proofs for every corresponding pair of arguments to derive a 'congr edge.
xan_s_cc_args_proofs(A1, A2, Adj, Acc) ->
    case ((A1 =:= nil orelse A1 =:= []) andalso (A2 =:= nil orelse A2 =:= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case ((A1 =:= nil orelse A1 =:= []) orelse (A2 =:= nil orelse A2 =:= [])) of
            true -> [nil];
            false -> P = xan_s_cc_find_proof(Adj, al_car(A1), al_car(A2)),
            case (P =:= nil orelse P =:= []) of
                true -> [nil];
                false -> xan_s_cc_args_proofs(al_cdr(A1), al_cdr(A2), Adj, al_cons(P, Acc))
            end
        end
    end.

%% Propagate ADT constructor injectivity by adding 'ctor-inj proof edges between fields of equal constructor terms.
xan_s_cc_inj_fields(C1, C2, A1, A2, Idx, EqC, Adj, Changed) ->
    case ((A1 =:= nil orelse A1 =:= []) orelse (A2 =:= nil orelse A2 =:= [])) of
        true -> al_cons(Adj, Changed);
        false ->
            U1 = al_car(A1),
            U2 = al_car(A2),
            case al_null(xan_s_cc_find_proof(Adj, U1, U2)) of
                true ->
                    xan_s_cc_inj_fields(
                        C1,
                        C2,
                        al_cdr(A1),
                        al_cdr(A2),
                        al_wrap((Idx + 1)),
                        EqC,
                        xan_s_adj_add(Adj, U1, U2, ['ctor-inj', C1, C2, Idx, EqC]),
                        true
                    );
                false -> xan_s_cc_inj_fields(C1, C2, al_cdr(A1), al_cdr(A2), al_wrap((Idx + 1)), EqC, Adj, Changed)
            end
    end.

%% Check one pair of matching-operator app terms for constructor injectivity or congruence closure.
xan_s_cc_pair_step(Id1, D1, Rest, Terms, Adj, Changed) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(Adj, Changed);
        false ->
            Id2 = al_car(Rest),
            D2 = maps:get(Id2, Terms, nil),
            Existing = xan_s_cc_find_proof(Adj, Id1, Id2),
            case (not (Existing =:= nil orelse Existing =:= [])) of
                true ->
                    case (al_pairp(al_at(D1, 1)) andalso (al_car(al_at(D1, 1)) =:= ctor)) of
                        true ->
                            Ir = xan_s_cc_inj_fields(Id1, Id2, al_at(D1, 2), al_at(D2, 2), 0, Existing, Adj, Changed),
                            xan_s_cc_pair_step(Id1, D1, al_cdr(Rest), Terms, al_car(Ir), al_cdr(Ir));
                        false -> xan_s_cc_pair_step(Id1, D1, al_cdr(Rest), Terms, Adj, Changed)
                    end;
                false ->
                    Ar = xan_s_cc_args_proofs(al_at(D1, 2), al_at(D2, 2), Adj, nil),
                    case al_truthy(al_car(Ar)) of
                        true ->
                            xan_s_cc_pair_step(
                                Id1,
                                D1,
                                al_cdr(Rest),
                                Terms,
                                xan_s_adj_add(Adj, Id1, Id2, [congr, al_cdr(Ar)]),
                                true
                            );
                        false -> xan_s_cc_pair_step(Id1, D1, al_cdr(Rest), Terms, Adj, Changed)
                    end
            end
    end.

%% Run one pairwise congruence-discovery pass over a single operator bucket, adding newly justified equality edges to `adj`.
xan_s_cc_round_bucket(Tids, Terms, Adj, Changed) ->
    case ((Tids =:= nil orelse Tids =:= []) orelse al_null(al_cdr(Tids))) of
        true -> al_cons(Adj, Changed);
        false ->
            Id1 = al_car(Tids),
            D1 = maps:get(Id1, Terms, nil),
            Pr = xan_s_cc_pair_step(Id1, D1, al_cdr(Tids), Terms, Adj, Changed),
            xan_s_cc_round_bucket(al_cdr(Tids), Terms, al_car(Pr), al_cdr(Pr))
    end.

%% Execute one congruence-closure round across all multi-term operator buckets and report whether any equality was added.
xan_s_cc_round_buckets(Buckets, Terms, Adj, Changed) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> al_cons(Adj, Changed);
        false ->
            Br = xan_s_cc_round_bucket(al_car(Buckets), Terms, Adj, Changed),
            xan_s_cc_round_buckets(al_cdr(Buckets), Terms, al_car(Br), al_cdr(Br))
    end.

%% Repeat bucketed congruence-closure rounds up to `rounds` iterations until a fixed point is reached.
xan_s_cc_saturate_buckets(Buckets, Terms, Adj, Rounds) ->
    case ((Buckets =:= nil orelse Buckets =:= []) orelse (Rounds =< 0)) of
        true -> Adj;
        false ->
            R = xan_s_cc_round_buckets(Buckets, Terms, Adj, nil),
            case al_null(al_cdr(R)) of
                true -> al_car(R);
                false -> xan_s_cc_saturate_buckets(Buckets, Terms, al_car(R), al_wrap((Rounds - 1)))
            end
    end.

%% Scan disequality hypotheses for any pair proved equal in CC, emitting a 'teq-contra certificate.
xan_s_cc_check_tne(HypsTne, Adj) ->
    case (HypsTne =:= nil orelse HypsTne =:= []) of
        true -> nil;
        false ->
            P = al_car(HypsTne),
            Pf = xan_s_cc_find_proof(Adj, al_car(P), al_cdr(P)),
            case (not (Pf =:= nil orelse Pf =:= [])) of
                true -> ['teq-contra', al_car(P), al_cdr(P), Pf];
                false -> xan_s_cc_check_tne(al_cdr(HypsTne), Adj)
            end
    end.

%% Search for a CC equality proof between one term and any later semantically disjoint term.
xan_s_cc_check_disjoint_inner(Id1, Rest, Terms, Adj) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> nil;
        false ->
            Id2 = al_car(Rest),
            case al_truthy(xan_terms_disjoint_p(Id1, Id2, Terms)) of
                true ->
                    Pf = xan_s_cc_find_proof(Adj, Id1, Id2),
                    case (not (Pf =:= nil orelse Pf =:= [])) of
                        true -> ['ctor-disjoint', Id1, Id2, Pf];
                        false -> xan_s_cc_check_disjoint_inner(Id1, al_cdr(Rest), Terms, Adj)
                    end;
                false -> xan_s_cc_check_disjoint_inner(Id1, al_cdr(Rest), Terms, Adj)
            end
    end.

%% Check all pairs in a term list for disjoint-constructor/constant conflicts connected in the congruence graph.
xan_s_cc_check_disjoint_list(Tids, Terms, Adj) ->
    case ((Tids =:= nil orelse Tids =:= []) orelse al_null(al_cdr(Tids))) of
        true -> nil;
        false ->
            R = xan_s_cc_check_disjoint_inner(al_car(Tids), al_cdr(Tids), Terms, Adj),
            case (not (R =:= nil orelse R =:= [])) of
                true -> R;
                false -> xan_s_cc_check_disjoint_list(al_cdr(Tids), Terms, Adj)
            end
    end.

%% Scan all term pairs for a CC equality between distinct constructors/literals, emitting 'ctor-disjoint.
xan_s_cc_check_disjoint(Tids, Terms, Adj) ->
    case (al_len(Adj) =:= 0) of
        true -> nil;
        false -> xan_s_cc_check_disjoint_list(maps:keys(Adj), Terms, Adj)
    end.

%% Collect connected int pairs from CC to bridge into LIA
xan_s_cc_collect_int_eqs_inner(Id1, Rest, Terms, Adj, Acc) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> Acc;
        false ->
            Id2 = al_car(Rest),
            case al_truthy(xan_term_is_int_p(Id2, Terms)) of
                true ->
                    Pf = xan_s_cc_find_proof(Adj, Id1, Id2),
                    case (not (Pf =:= nil orelse Pf =:= [])) of
                        true -> xan_s_cc_collect_int_eqs_inner(Id1, al_cdr(Rest), Terms, Adj, al_cons(al_vec([Id1, Id2, Pf]), Acc));
                        false -> xan_s_cc_collect_int_eqs_inner(Id1, al_cdr(Rest), Terms, Adj, Acc)
                    end;
                false -> xan_s_cc_collect_int_eqs_inner(Id1, al_cdr(Rest), Terms, Adj, Acc)
            end
    end.

%% Collect integer-typed term pairs made equal by congruence closure for Nelson-Oppen propagation into the LIA solver.
xan_s_cc_collect_int_eqs_list(Tids, Terms, Adj, Acc) ->
    case ((Tids =:= nil orelse Tids =:= []) orelse al_null(al_cdr(Tids))) of
        true -> Acc;
        false ->
            Id1 = al_car(Tids),
            case al_truthy(xan_term_is_int_p(Id1, Terms)) of
                true ->
                    xan_s_cc_collect_int_eqs_list(
                        al_cdr(Tids),
                        Terms,
                        Adj,
                        xan_s_cc_collect_int_eqs_inner(Id1, al_cdr(Tids), Terms, Adj, Acc)
                    );
                false -> xan_s_cc_collect_int_eqs_list(al_cdr(Tids), Terms, Adj, Acc)
            end
    end.

%% Harvest all CC-proved equalities between integer-typed terms to bridge into the LIA solver.
xan_s_cc_collect_int_eqs(Tids, Terms, Adj, Acc) ->
    case (al_len(Adj) =:= 0) of
        true -> Acc;
        false -> xan_s_cc_collect_int_eqs_list(maps:keys(Adj), Terms, Adj, Acc)
    end.

%% Solver state: (vec mixes bank-n steps-rev active step-limit)
%% The solver never reads bank rows back (live rows travel in `active` as (idx . lin), and the kernel rebuilds its
%% own bank from the hypotheses and steps), so only bank-n, the index the next derived row takes, is tracked. Slot 0
%% holds the read-only per-refutation term weight table of xan-s-make-mixes.
%% Append a derived linear inequality and its kernel-checkable proof step at the next CG bank index.
xan_s_emit_step(St, Step, Lin) ->
    Mixes = al_at(St, 0),
    Bn = al_at(St, 1),
    Srev = al_at(St, 2),
    Act = al_at(St, 3),
    Lim = al_at(St, 4),
    al_vec([Mixes, al_wrap((Bn + 1)), al_cons(Step, Srev), al_cons(al_cons(Bn, Lin), Act), Lim]).

%% Load inequalities in bank order, or return the first constant contradiction without building its suffix.
% local
% -spec xan_s_load_hyps(list(any()), integer(), list(integer()), list(any())) -> any().
xan_s_load_hyps(Hyps, Idx, Mixes, ActRev) ->
    case (Hyps =:= nil orelse Hyps =:= []) of
        true -> al_cons(nil, al_vec([Mixes, Idx, nil, lists:reverse(ActRev), 6000]));
        false ->
            H = al_car(Hyps),
            case al_truthy(xan_lin_is_contra_p(H)) of
                true -> [Idx];
                false -> xan_s_load_hyps(al_cdr(Hyps), al_wrap((Idx + 1)), Mixes, al_cons(al_cons(Idx, H), ActRev))
            end
    end.

%% Inject CC int equalities into CG bank
xan_s_inject_cc_eqs(Eqs, St) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> St;
        false ->
            E = al_car(Eqs),
            V1 = al_at(E, 0),
            V2 = al_at(E, 1),
            Pf = al_at(E, 2),
            St1 = xan_s_emit_step(St, ['teq-le', V1, V2, Pf, 1], xan_lin_diff(V1, V2)),
            St2 = xan_s_emit_step(St1, ['teq-le', V1, V2, Pf, -1], xan_lin_diff(V2, V1)),
            xan_s_inject_cc_eqs(al_cdr(Eqs), St2)
    end.

%% Inject fdiv-c, fmod-c, mul-sq axioms for terms in terms table
%% Find the matching constant-divisor 'fdiv-c term ID paired with an 'fmod-c remainder term.
xan_s_find_fdiv_c_pair(Tids, Terms, Va, D) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> nil;
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            case ((al_at(Td, 0) =:= 'fdiv-c') andalso (al_at(Td, 1) =:= Va) andalso (al_at(Td, 2) == D)) of
                true -> Tid;
                false -> xan_s_find_fdiv_c_pair(al_cdr(Tids), Terms, Va, D)
            end
    end.

%% Emit kernel-checkable mul-sq, fdiv-c, and fmod-c defining inequalities for static nonlinear terms.
xan_s_inject_static_nl(Tids, AllTids, Terms, St) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> St;
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            Tag = al_at(Td, 0),
            case ((Tag =:= mul) andalso (al_at(Td, 1) =:= al_at(Td, 2))) of
                true -> xan_s_inject_static_nl(
                    al_cdr(Tids),
                    AllTids,
                    Terms,
                    xan_s_emit_step(St, ['mul-sq', Tid], xan_lin_var_c(Tid, -1))
                );
                false -> case (Tag =:= 'fdiv-c') of
                    true -> Va = al_at(Td, 1),
                    D = al_at(Td, 2),
                    case (D == 0) of
                        true -> xan_s_inject_static_nl(al_cdr(Tids), AllTids, Terms, St);
                        false ->
                            L1 = case (D > 0) of
                                true -> xan_lin_sub(xan_lin_var_c(Tid, D), xan_lin_var(Va));
                                false -> xan_lin_sub(xan_lin_var(Va), xan_lin_var_c(Tid, D))
                            end,
                            L2 = case (D > 0) of
                                true -> xan_lin_add(xan_lin_sub(xan_lin_var(Va), xan_lin_var_c(Tid, D)), xan_lin_const((1 - D)));
                                false -> xan_lin_add(xan_lin_sub(xan_lin_var_c(Tid, D), xan_lin_var(Va)), xan_lin_const((D + 1)))
                            end,
                            St1 = xan_s_emit_step(St, ['fdiv-c', Tid, 1], L1),
                            St2 = xan_s_emit_step(St1, ['fdiv-c', Tid, 2], L2),
                            xan_s_inject_static_nl(al_cdr(Tids), AllTids, Terms, St2)
                    end;
                    false -> case (Tag =:= 'fmod-c') of
                        true -> Va_1 = al_at(Td, 1),
                        D_1 = al_at(Td, 2),
                        Qv = case (D_1 == 0) of
                            true -> nil;
                            false -> xan_s_find_fdiv_c_pair(AllTids, Terms, Va_1, D_1)
                        end,
                        case (Qv =:= nil orelse Qv =:= []) of
                            true -> xan_s_inject_static_nl(al_cdr(Tids), AllTids, Terms, St);
                            false ->
                                L1_1 = xan_lin_add(xan_lin_diff(Tid, Va_1), xan_lin_var_c(Qv, D_1)),
                                L2_1 = xan_lin_sub(xan_lin_diff(Va_1, Tid), xan_lin_var_c(Qv, D_1)),
                                L3 = case (D_1 > 0) of
                                    true -> xan_lin_var_c(Tid, -1);
                                    false -> xan_lin_var(Tid)
                                end,
                                L4 = case (D_1 > 0) of
                                    true -> xan_lin_add(xan_lin_var(Tid), xan_lin_const((1 - D_1)));
                                    false -> xan_lin_add(xan_lin_var_c(Tid, -1), xan_lin_const((D_1 + 1)))
                                end,
                                St1_1 = xan_s_emit_step(St, ['fmod-c', Tid, Qv, 1], L1_1),
                                St2_1 = xan_s_emit_step(St1_1, ['fmod-c', Tid, Qv, 2], L2_1),
                                St3 = xan_s_emit_step(St2_1, ['fmod-c', Tid, Qv, 3], L3),
                                St4 = xan_s_emit_step(St3, ['fmod-c', Tid, Qv, 4], L4),
                                xan_s_inject_static_nl(al_cdr(Tids), AllTids, Terms, St4)
                        end;
                        false -> xan_s_inject_static_nl(al_cdr(Tids), AllTids, Terms, St)
                    end
                end
            end
    end.

%% GCD normalize active list & deduplicate/subsume identical coeff vectors (keep max c0)
%% Rows below the watermark `wm` already passed this loop (gcd 1, neither contradiction nor tautology) and rows are
%% immutable, so they are kept as is without recomputing the gcd; every row at or above `wm` is new since that pass.
% -spec xan_s_gcd_norm_loop(any(), any(), any(), any(), any(), integer()) -> any().
xan_s_gcd_norm_loop(Act, Mixes, Bn, Srev, OutAct, Wm) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> al_vec([nil, Mixes, Bn, Srev, lists:reverse(OutAct)]);
        false ->
            Item = al_car(Act),
            Idx = al_car(Item),
            Lin = al_cdr(Item),
            case (Idx < Wm) of
                true -> xan_s_gcd_norm_loop(al_cdr(Act), Mixes, Bn, Srev, al_cons(Item, OutAct), Wm);
                false -> case al_null(al_cdr(Lin)) of
                    true -> case (al_car(Lin) > 0) of
                        true -> al_vec([Idx, Mixes, Bn, Srev, OutAct]);
                        false -> xan_s_gcd_norm_loop(al_cdr(Act), Mixes, Bn, Srev, OutAct, Wm)
                    end;
                    false -> G = xan_s_coeffs_gcd(al_cdr(Lin), 0),
                    case (G > 1) of
                        true ->
                            Nlin = al_cons(xan_ceil_div(al_car(Lin), G), xan_lin_div_coeffs(al_cdr(Lin), G, nil)),
                            case (not al_null(al_cdr(Nlin))) of
                                true -> xan_s_gcd_norm_loop(
                                    al_cdr(Act),
                                    Mixes,
                                    al_wrap((Bn + 1)),
                                    al_cons(['div', Idx, G], Srev),
                                    al_cons(al_cons(Bn, Nlin), OutAct),
                                    Wm
                                );
                                false -> case (al_car(Nlin) > 0) of
                                    true -> al_vec([Bn, Mixes, al_wrap((Bn + 1)), al_cons(['div', Idx, G], Srev), OutAct]);
                                    false -> xan_s_gcd_norm_loop(al_cdr(Act), Mixes, Bn, Srev, OutAct, Wm)
                                end
                            end;
                        false -> xan_s_gcd_norm_loop(al_cdr(Act), Mixes, Bn, Srev, al_cons(Item, OutAct), Wm)
                    end
                end
            end
    end.

%% The exact gcd of a nonempty coefficient list (as xan-lin-coeffs-gcd), stopping at the first unit coefficient or
%% unit partial gcd; g is the gcd so far (0 to start).
% local
% -spec xan_s_coeffs_gcd(list(any()), any()) -> any().
xan_s_coeffs_gcd(Cs, G) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> G;
        false ->
            C = al_cdr(al_car(Cs)),
            case ((C =:= 1) orelse (C =:= -1)) of
                true -> 1;
                false ->
                    Ac = case (C < 0) of
                        true -> (0 - C);
                        false -> C
                    end,
                    Ng = case (G == 0) of
                        true -> Ac;
                        false -> case (Ac == 0) of
                            true -> G;
                            false -> xan_gcd_loop(G, Ac)
                        end
                    end,
                    case (Ng == 1) of
                        true -> 1;
                        false -> xan_s_coeffs_gcd(al_cdr(Cs), Ng)
                    end
            end
    end.

%% Pseudo-random direction-hash weight of a small term ID (xorshift-multiply mix).
% local
% -spec xan_s_var_mix(integer()) -> integer().
xan_s_var_mix(V) ->
    X1 = al_wrap((al_wrap((V + 40503)) * 1024819115206086677)),
    X2 = (X1 bxor (X1 bsr 29)),
    X3 = al_wrap((X2 * 945431628472861957)),
    (X3 bxor (X3 bsr 31)).

%% Fill slots v..n-1 of a weight table with xan-s-var-mix.
% local
% !unique: Tb: !i64-vec, -> !i64-vec
% -spec xan_s_fill_mixes(list(integer()), integer(), integer()) -> list(integer()).
xan_s_fill_mixes(Tb, V, N) ->
    case (V >= N) of
        true -> Tb;
        false -> xan_s_fill_mixes(al_put(Tb, V, xan_s_var_mix(V)), al_wrap((V + 1)), N)
    end.

%% Per-refutation table of the direction-hash weight of every term ID below n (at least one slot). It rides in solver
%% state slot 0, and its length also bounds the term IDs counted in a vector by xan-s-count-signs-fused.
% local
% -spec xan_s_make_mixes(integer()) -> list(integer()).
xan_s_make_mixes(N) ->
    M = case (N > 0) of
        true -> N;
        false -> 1
    end,
    xan_s_fill_mixes(al_vec(lists:duplicate(M, 0)), 0, M).

%% Linear direction hash sum(c_i * mix(v_i)) of a coefficient vector in wrapping fixnum arithmetic (mix read from the
%% table for IDs it covers), so the opposite vector hashes to the exact negation. Returns nil unless every term ID and
%% coefficient is an exact integer strictly inside (-2^40, 2^40) (other vectors take the structural path).
% local
% -spec xan_s_cs_hash(list(any()), list(integer()), integer()) -> any().
xan_s_cs_hash(Cs, Mixes, H) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> H;
        false ->
            P = al_car(Cs),
            V = al_car(P),
            C = al_cdr(P),
            case (is_number(V) andalso
                is_number(C) andalso
                (V > -1099511627776) andalso
                (V < 1099511627776) andalso
                (C > -1099511627776) andalso
                (C < 1099511627776)) of
                true ->
                    xan_s_cs_hash(
                        al_cdr(Cs),
                        Mixes,
                        al_wrap((H + al_wrap((C * case ((V >= 0) andalso (V < al_len(Mixes))) of
                            true -> al_at(Mixes, V);
                            false -> xan_s_var_mix(V)
                        end))))
                    );
                false -> nil
            end
    end.

%% True when two small-valued coefficient vectors are identical term by term (exact `equal` on hashed vectors).
% local
% -spec xan_s_cs_eq_p(list(any()), list(any())) -> boolean().
xan_s_cs_eq_p(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> (B =:= nil orelse B =:= []);
        false -> case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> Pa = al_car(A),
            Pb = al_car(B),
            case ((al_car(Pa) =:= al_car(Pb)) andalso (al_cdr(Pa) =:= al_cdr(Pb))) of
                true -> xan_s_cs_eq_p(al_cdr(A), al_cdr(B));
                false -> nil
            end
        end
    end.

%% True when small-valued vector b is exactly the negation of a (same term IDs, opposite coefficients).
% local
% -spec xan_s_cs_neg_p(list(any()), list(any())) -> boolean().
xan_s_cs_neg_p(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> (B =:= nil orelse B =:= []);
        false -> case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> Pa = al_car(A),
            Pb = al_car(B),
            case ((al_car(Pa) =:= al_car(Pb)) andalso (al_wrap((al_cdr(Pa) + al_cdr(Pb))) =:= 0)) of
                true -> xan_s_cs_neg_p(al_cdr(A), al_cdr(B));
                false -> nil
            end
        end
    end.

%% Table slot where probing for a vector with direction hash h starts: a final xorshift-multiply avalanche (the linear
%% hash keeps the low-bit patterns of its coefficients) masked to the table size.
% local
% -spec xan_s_slot(integer(), integer()) -> integer().
xan_s_slot(H, Mask) ->
    X = al_wrap(((H bxor (H bsr 31)) * 945431628472861957)),
    ((X bxor (X bsr 29)) band Mask).

%% Smallest power of two m >= 2n (from the given start): an open-addressing table that is at most half full.
% local
% -spec xan_s_table_size(integer(), integer()) -> integer().
xan_s_table_size(N, M) ->
    case (M >= al_wrap((2 * N))) of
        true -> M;
        false -> xan_s_table_size(N, al_wrap((M * 2)))
    end.

%% One open-addressing pass of the direction dedup. Small vectors live in `tbl` (2^k slots, linear probing), each slot
%% holding 1 + the position in `rows` of the current best row of one exact coefficient vector (0 = empty slot); any
%% other vector keeps its exact structural key in `slow`. A vector and its negation always take the same path. Modes:
%% 0 starts row p, 1 probes from slot s for the opposite vector, 2 probes from slot s for the same vector (s2 is where
%% the same-vector probe starts). `key-order` collects the slot (or structural key) of every distinct vector, newest
%% first.
% local
% !unique: Tbl: !i64-vec
% -spec xan_s_dedup_tbl_loop(list(any()), list(integer()), integer(), list(integer()), list(any()), integer(), xan_anyumap(), list(any()), integer(), integer(), integer()) -> any().
xan_s_dedup_tbl_loop(Act, Mixes, P, Tbl, Rows, Mask, Slow, KeyOrder, Mode, S, S2) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> al_cons(nil, xan_s_dedup_collect(KeyOrder, Tbl, Rows, Slow, nil));
        false -> case (Mode =:= 0) of
            true -> Item = al_car(Act),
            Lin = al_cdr(Item),
            Cs = al_cdr(Lin),
            Hh = xan_s_cs_hash(Cs, Mixes, 0),
            case (Hh =:= nil orelse Hh =:= []) of
                true ->
                    Opp = maps:get(xan_lin_neg_coeffs(Cs, nil), Slow, nil),
                    case ((not (Opp =:= nil orelse Opp =:= [])) andalso ((al_car(Lin) + al_car(al_cdr(Opp))) > 0)) of
                        true -> [al_cons(Item, Opp)];
                        false ->
                            Prev = maps:get(Cs, Slow, nil),
                            case (Prev =:= nil orelse Prev =:= []) of
                                true -> xan_s_dedup_tbl_loop(
                                    al_cdr(Act),
                                    Mixes,
                                    al_wrap((P + 1)),
                                    Tbl,
                                    Rows,
                                    Mask,
                                    al_put(Slow, Cs, Item),
                                    al_cons(Cs, KeyOrder),
                                    0,
                                    0,
                                    0
                                );
                                false -> case (al_car(Lin) > al_car(al_cdr(Prev))) of
                                    true -> xan_s_dedup_tbl_loop(
                                        al_cdr(Act),
                                        Mixes,
                                        al_wrap((P + 1)),
                                        Tbl,
                                        Rows,
                                        Mask,
                                        al_put(Slow, Cs, Item),
                                        KeyOrder,
                                        0,
                                        0,
                                        0
                                    );
                                    false -> xan_s_dedup_tbl_loop(al_cdr(Act), Mixes, al_wrap((P + 1)), Tbl, Rows, Mask, Slow, KeyOrder, 0, 0, 0)
                                end
                            end
                    end;
                false ->
                    xan_s_dedup_tbl_loop(
                        Act,
                        Mixes,
                        P,
                        Tbl,
                        Rows,
                        Mask,
                        Slow,
                        KeyOrder,
                        1,
                        xan_s_slot(al_wrap((0 - Hh)), Mask),
                        xan_s_slot(Hh, Mask)
                    )
            end;
            false -> case (Mode =:= 1) of
                true -> V = al_at(Tbl, S),
                case (V =:= 0) of
                    true -> xan_s_dedup_tbl_loop(Act, Mixes, P, Tbl, Rows, Mask, Slow, KeyOrder, 2, S2, S2);
                    false ->
                        R = al_at(Rows, al_wrap((V - 1))),
                        Item_1 = al_car(Act),
                        case (not al_truthy(xan_s_cs_neg_p(al_cdr(al_cdr(R)), al_cdr(al_cdr(Item_1))))) of
                            true -> xan_s_dedup_tbl_loop(
                                Act,
                                Mixes,
                                P,
                                Tbl,
                                Rows,
                                Mask,
                                Slow,
                                KeyOrder,
                                1,
                                (al_wrap((S + 1)) band Mask),
                                S2
                            );
                            false -> case ((al_car(al_cdr(Item_1)) + al_car(al_cdr(R))) > 0) of
                                true -> [al_cons(Item_1, R)];
                                false -> xan_s_dedup_tbl_loop(Act, Mixes, P, Tbl, Rows, Mask, Slow, KeyOrder, 2, S2, S2)
                            end
                        end
                end;
                false -> V_1 = al_at(Tbl, S),
                case (V_1 =:= 0) of
                    true ->
                        xan_s_dedup_tbl_loop(
                            al_cdr(Act),
                            Mixes,
                            al_wrap((P + 1)),
                            al_put(Tbl, S, al_wrap((P + 1))),
                            Rows,
                            Mask,
                            Slow,
                            al_cons(S, KeyOrder),
                            0,
                            0,
                            0
                        );
                    false ->
                        R_1 = al_at(Rows, al_wrap((V_1 - 1))),
                        Item_2 = al_car(Act),
                        case (not al_truthy(xan_s_cs_eq_p(al_cdr(al_cdr(R_1)), al_cdr(al_cdr(Item_2))))) of
                            true -> xan_s_dedup_tbl_loop(
                                Act,
                                Mixes,
                                P,
                                Tbl,
                                Rows,
                                Mask,
                                Slow,
                                KeyOrder,
                                2,
                                (al_wrap((S + 1)) band Mask),
                                S2
                            );
                            false -> case (al_car(al_cdr(Item_2)) > al_car(al_cdr(R_1))) of
                                true -> xan_s_dedup_tbl_loop(
                                    al_cdr(Act),
                                    Mixes,
                                    al_wrap((P + 1)),
                                    al_put(Tbl, S, al_wrap((P + 1))),
                                    Rows,
                                    Mask,
                                    Slow,
                                    KeyOrder,
                                    0,
                                    0,
                                    0
                                );
                                false -> xan_s_dedup_tbl_loop(al_cdr(Act), Mixes, al_wrap((P + 1)), Tbl, Rows, Mask, Slow, KeyOrder, 0, 0, 0)
                            end
                        end
                end
            end
        end
    end.

%% Materialize the deduplicated active inequality list (final best row per vector) in first-occurrence order.
% local
% !unique: Tbl: !i64-vec
% -spec xan_s_dedup_collect(list(any()), list(integer()), list(any()), xan_anyumap(), list(any())) -> list(any()).
xan_s_dedup_collect(Keys, Tbl, Rows, Slow, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            Row = case is_number(K) of
                true -> al_at(Rows, al_wrap((al_at(Tbl, K) - 1)));
                false -> maps:get(K, Slow, nil)
            end,
            xan_s_dedup_collect(al_cdr(Keys), Tbl, Rows, Slow, al_cons(Row, Acc))
    end.

%% Deduplicate active inequalities sharing the same coefficient vector, keeping only the tightest constant term (the
%% first row on ties) at the vector's first position. Returns (cons nil rows), or (cons (cons row opp) nil) for the
%% first row whose opposite vector's current best makes the constant sum positive.
% -spec xan_s_dedup_active(list(any()), list(integer())) -> any().
xan_s_dedup_active(Act, Mixes) ->
    N = xan_proper_list_len(Act),
    case (N =:= 0) of
        true -> [nil];
        false ->
            M = xan_s_table_size(N, 8),
            xan_s_dedup_tbl_loop(
                Act,
                Mixes,
                0,
                al_vec(lists:duplicate(M, 0)),
                al_apply(vec, Act),
                al_wrap((M - 1)),
                #{},
                nil,
                0,
                0,
                0
            )
    end.

%% Returns (cons contra-idx-or-nil updated-st); rows of st with bank index below wm are already normalized.
% -spec xan_s_norm_and_dedup(any(), integer()) -> any().
xan_s_norm_and_dedup(St, Wm) ->
    Nr = xan_s_gcd_norm_loop(al_at(St, 3), al_at(St, 0), al_at(St, 1), al_at(St, 2), nil, Wm),
    case (not al_null(al_at(Nr, 0))) of
        true -> al_cons(al_at(Nr, 0), al_vec([al_at(Nr, 1), al_at(Nr, 2), al_at(Nr, 3), nil, al_at(St, 4)]));
        false ->
            Dr = xan_s_dedup_active(al_at(Nr, 4), al_at(St, 0)),
            case (not al_null(al_car(Dr))) of
                true ->
                    Pair = al_car(Dr),
                    It1 = al_car(Pair),
                    It2 = al_cdr(Pair),
                    Bn = al_at(Nr, 2),
                    Step = [comb, [al_cons(al_car(It1), 1), al_cons(al_car(It2), 1)]],
                    al_cons(Bn, al_vec([al_at(Nr, 1), al_wrap((Bn + 1)), al_cons(Step, al_at(Nr, 3)), nil, al_at(St, 4)]));
                false -> al_cons(nil, al_vec([al_at(Nr, 1), al_at(Nr, 2), al_at(Nr, 3), al_cdr(Dr), al_at(St, 4)]))
            end
    end.

%% Collect tightest unit single-var bounds from active:
%% lo-map: v -> (cons k idx) meaning -v + k <= 0 (v >= k)
%% hi-map: v -> (cons k idx) meaning  v + k <= 0 (v <= -k)
% -spec xan_s_collect_bounds(list(any()), xan_intanyumap(), xan_intanyumap()) -> any().
xan_s_collect_bounds(Act, Lom, Him) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> al_cons(Lom, Him);
        false ->
            Item = al_car(Act),
            Idx = al_car(Item),
            Lin = al_cdr(Item),
            Cs = al_cdr(Lin),
            case ((is_list(Cs) andalso Cs =/= []) andalso al_null(al_cdr(Cs))) of
                true ->
                    V = al_car(al_car(Cs)),
                    S = al_cdr(al_car(Cs)),
                    K = al_car(Lin),
                    case (S == -1) of
                        true -> Old = maps:get(V, Lom, nil),
                        case ((Old =:= nil orelse Old =:= []) orelse (K > al_car(Old))) of
                            true -> xan_s_collect_bounds(al_cdr(Act), al_put(Lom, V, al_cons(K, Idx)), Him);
                            false -> xan_s_collect_bounds(al_cdr(Act), Lom, Him)
                        end;
                        false -> case (S == 1) of
                            true -> Old_1 = maps:get(V, Him, nil),
                            case ((Old_1 =:= nil orelse Old_1 =:= []) orelse (K > al_car(Old_1))) of
                                true -> xan_s_collect_bounds(al_cdr(Act), Lom, al_put(Him, V, al_cons(K, Idx)));
                                false -> xan_s_collect_bounds(al_cdr(Act), Lom, Him)
                            end;
                            false -> xan_s_collect_bounds(al_cdr(Act), Lom, Him)
                        end
                    end;
                false -> xan_s_collect_bounds(al_cdr(Act), Lom, Him)
            end
    end.

%% Emit McCormick + mul-const + fdiv-var steps using discovered bounds
%% Emit one McCormick bilinear envelope inequality for a 'mul term from a pair of unit bounds on its factors.
xan_s_emit_one_mccormick(Mv, Va, Vb, B1, S1, B2, S2, St, Done) ->
    case ((B1 =:= nil orelse B1 =:= []) orelse (B2 =:= nil orelse B2 =:= [])) of
        true -> al_cons(St, Done);
        false ->
            I1 = al_cdr(B1),
            K1 = al_car(B1),
            I2 = al_cdr(B2),
            K2 = al_car(B2),
            Dk = ("mc:" ++ al_str(Mv) ++ ":" ++ al_str(I1) ++ ":" ++ al_str(I2)),
            case maps:is_key(Dk, Done) of
                true -> al_cons(St, Done);
                false ->
                    L0 = xan_lin_const((0 - (K1 * K2))),
                    L1 = xan_lin_add(L0, xan_lin_var_c(Mv, (0 - (S1 * S2)))),
                    L2 = xan_lin_add(L1, xan_lin_var_c(Va, (0 - (S1 * K2)))),
                    L3 = xan_lin_add(L2, xan_lin_var_c(Vb, (0 - (S2 * K1)))),
                    St1 = xan_s_emit_step(St, [mccormick, Mv, I1, I2], L3),
                    al_cons(St1, al_put(Done, Dk, true))
            end
    end.

%% Locate the paired 'fmod remainder and 'mul quotient*divisor terms for a variable-divisor 'fdiv term.
xan_s_find_fmod_and_mul(Tids, Terms, Va, Vd, Qv) ->
    xan_s_find_fmod_and_mul_loop(Tids, Terms, Va, Vd, Qv, nil, nil).

%% Scan term descriptors to match 'fmod(a, d) and 'mul(q, d) for a variable floor-division term.
xan_s_find_fmod_and_mul_loop(Tids, Terms, Va, Vd, Qv, Rv, Pv) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> al_cons(Rv, Pv);
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            Tag = al_at(Td, 0),
            Nrv = case ((Rv =:= nil orelse Rv =:= []) andalso
                (Tag =:= fmod) andalso
                (al_at(Td, 1) =:= Va) andalso
                (al_at(Td, 2) =:= Vd)) of
                true -> Tid;
                false -> Rv
            end,
            Npv = case ((Pv =:= nil orelse Pv =:= []) andalso
                (Tag =:= mul) andalso
                (al_at(Td, 1) =:= Qv) andalso
                (al_at(Td, 2) =:= Vd)) of
                true -> Tid;
                false -> Pv
            end,
            xan_s_find_fmod_and_mul_loop(al_cdr(Tids), Terms, Va, Vd, Qv, Nrv, Npv)
    end.

%% Emit mul-const, McCormick bilinear envelopes, and variable-divisor fdiv-var axioms using discovered unit bounds.
xan_s_enrich_nl(Tids, AllTids, Terms, Lom, Him, St, Done) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> al_cons(St, Done);
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            Tag = al_at(Td, 0),
            case (Tag =:= mul) of
                true -> Va = al_at(Td, 1),
                Vb = al_at(Td, 2),
                Loa = maps:get(Va, Lom, nil),
                Hia = maps:get(Va, Him, nil),
                Lob = maps:get(Vb, Lom, nil),
                Hib = maps:get(Vb, Him, nil),
                R0 = case ((not (Loa =:= nil orelse Loa =:= [])) andalso
                    (not (Hia =:= nil orelse Hia =:= [])) andalso
                    ((al_car(Loa) + al_car(Hia)) == 0) andalso
                    (not maps:is_key(("mc0:" ++ al_str(Tid)), Done))) of
                    true ->
                        C = al_car(Loa),
                        EqLin = xan_lin_sub(xan_lin_var(Tid), xan_lin_var_c(Vb, C)),
                        S1 = xan_s_emit_step(St, ['mul-const', Tid, 0, al_cdr(Hia), al_cdr(Loa), 1], EqLin),
                        S2 = xan_s_emit_step(S1, ['mul-const', Tid, 0, al_cdr(Hia), al_cdr(Loa), -1], xan_lin_neg(EqLin)),
                        al_cons(S2, al_put(Done, ("mc0:" ++ al_str(Tid)), true));
                    false -> al_cons(St, Done)
                end,
                R1 = case ((not (Lob =:= nil orelse Lob =:= [])) andalso
                    (not (Hib =:= nil orelse Hib =:= [])) andalso
                    ((al_car(Lob) + al_car(Hib)) == 0) andalso
                    (not maps:is_key(("mc1:" ++ al_str(Tid)), al_cdr(R0)))) of
                    true ->
                        C_1 = al_car(Lob),
                        EqLin_1 = xan_lin_sub(xan_lin_var(Tid), xan_lin_var_c(Va, C_1)),
                        S1_1 = xan_s_emit_step(al_car(R0), ['mul-const', Tid, 1, al_cdr(Hib), al_cdr(Lob), 1], EqLin_1),
                        S2_1 = xan_s_emit_step(S1_1, ['mul-const', Tid, 1, al_cdr(Hib), al_cdr(Lob), -1], xan_lin_neg(EqLin_1)),
                        al_cons(S2_1, al_put(al_cdr(R0), ("mc1:" ++ al_str(Tid)), true));
                    false -> R0
                end,
                R2 = xan_s_emit_one_mccormick(Tid, Va, Vb, Loa, -1, Lob, -1, al_car(R1), al_cdr(R1)),
                R3 = xan_s_emit_one_mccormick(Tid, Va, Vb, Hia, 1, Hib, 1, al_car(R2), al_cdr(R2)),
                R4 = xan_s_emit_one_mccormick(Tid, Va, Vb, Loa, -1, Hib, 1, al_car(R3), al_cdr(R3)),
                R5 = xan_s_emit_one_mccormick(Tid, Va, Vb, Hia, 1, Lob, -1, al_car(R4), al_cdr(R4)),
                xan_s_enrich_nl(al_cdr(Tids), AllTids, Terms, Lom, Him, al_car(R5), al_cdr(R5));
                false -> case (Tag =:= fdiv) of
                    true -> Va_1 = al_at(Td, 1),
                    Vd = al_at(Td, 2),
                    Lod = maps:get(Vd, Lom, nil),
                    Hid = maps:get(Vd, Him, nil),
                    IsPos = ((not (Lod =:= nil orelse Lod =:= [])) andalso (al_car(Lod) >= 1)),
                    IsNeg = ((not (Hid =:= nil orelse Hid =:= [])) andalso (al_car(Hid) >= 1)),
                    Dk = ("fdv:" ++ al_str(Tid)),
                    case ((al_truthy(IsPos) orelse al_truthy(IsNeg)) andalso (not maps:is_key(Dk, Done))) of
                        true ->
                            Rp = xan_s_find_fmod_and_mul(AllTids, Terms, Va_1, Vd, Tid),
                            Rv = al_car(Rp),
                            Pv = al_cdr(Rp),
                            case ((Rv =:= nil orelse Rv =:= []) orelse (Pv =:= nil orelse Pv =:= [])) of
                                true -> xan_s_enrich_nl(al_cdr(Tids), AllTids, Terms, Lom, Him, St, Done);
                                false ->
                                    Isign = case al_truthy(IsPos) of
                                        true -> al_cdr(Lod);
                                        false -> al_cdr(Hid)
                                    end,
                                    L1 = xan_lin_sub(xan_lin_add(xan_lin_var(Pv), xan_lin_var(Rv)), xan_lin_var(Va_1)),
                                    L2 = xan_lin_sub(xan_lin_var(Va_1), xan_lin_add(xan_lin_var(Pv), xan_lin_var(Rv))),
                                    L3 = case al_truthy(IsPos) of
                                        true -> xan_lin_var_c(Rv, -1);
                                        false -> xan_lin_var(Rv)
                                    end,
                                    L4 = case al_truthy(IsPos) of
                                        true -> xan_lin_lt(Rv, Vd);
                                        false -> xan_lin_lt(Vd, Rv)
                                    end,
                                    S1_2 = xan_s_emit_step(St, ['fdiv-var', Tid, Rv, Pv, Isign, 1], L1),
                                    S2_2 = xan_s_emit_step(S1_2, ['fdiv-var', Tid, Rv, Pv, Isign, 2], L2),
                                    S3 = xan_s_emit_step(S2_2, ['fdiv-var', Tid, Rv, Pv, Isign, 3], L3),
                                    S4 = xan_s_emit_step(S3, ['fdiv-var', Tid, Rv, Pv, Isign, 4], L4),
                                    xan_s_enrich_nl(al_cdr(Tids), AllTids, Terms, Lom, Him, S4, al_put(Done, Dk, true))
                            end;
                        false -> xan_s_enrich_nl(al_cdr(Tids), AllTids, Terms, Lom, Him, St, Done)
                    end;
                    false -> xan_s_enrich_nl(al_cdr(Tids), AllTids, Terms, Lom, Him, St, Done)
                end
            end
    end.

%% One open-addressing pass of the equality-pair search, keyed exactly like `xan-s-dedup-tbl-loop` (same modes): a row
%% whose opposite vector is stored with the negated constant pairs with it (and is not stored); any other row is stored
%% under its vector, replacing an earlier row with the same vector.
% local
% !unique: Tbl: !i64-vec
% -spec xan_s_eq_tbl_loop(list(any()), list(integer()), integer(), list(integer()), list(any()), integer(), xan_anyumap(), list(any()), integer(), integer(), integer()) -> list(any()).
xan_s_eq_tbl_loop(Act, Mixes, P, Tbl, Rows, Mask, Slow, Eqs, Mode, S, S2) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> Eqs;
        false -> case (Mode =:= 0) of
            true -> It = al_car(Act),
            Lin = al_cdr(It),
            Cs = al_cdr(Lin),
            Hh = xan_s_cs_hash(Cs, Mixes, 0),
            case (Hh =:= nil orelse Hh =:= []) of
                true ->
                    Hit = maps:get(xan_lin_neg_coeffs(Cs, nil), Slow, nil),
                    case ((not (Hit =:= nil orelse Hit =:= [])) andalso ((al_car(Lin) + al_car(al_cdr(Hit))) == 0)) of
                        true ->
                            xan_s_eq_tbl_loop(
                                al_cdr(Act),
                                Mixes,
                                al_wrap((P + 1)),
                                Tbl,
                                Rows,
                                Mask,
                                Slow,
                                al_cons(al_cons(It, Hit), Eqs),
                                0,
                                0,
                                0
                            );
                        false ->
                            xan_s_eq_tbl_loop(
                                al_cdr(Act),
                                Mixes,
                                al_wrap((P + 1)),
                                Tbl,
                                Rows,
                                Mask,
                                al_put(Slow, Cs, It),
                                Eqs,
                                0,
                                0,
                                0
                            )
                    end;
                false ->
                    xan_s_eq_tbl_loop(
                        Act,
                        Mixes,
                        P,
                        Tbl,
                        Rows,
                        Mask,
                        Slow,
                        Eqs,
                        1,
                        xan_s_slot(al_wrap((0 - Hh)), Mask),
                        xan_s_slot(Hh, Mask)
                    )
            end;
            false -> case (Mode =:= 1) of
                true -> V = al_at(Tbl, S),
                case (V =:= 0) of
                    true -> xan_s_eq_tbl_loop(Act, Mixes, P, Tbl, Rows, Mask, Slow, Eqs, 2, S2, S2);
                    false ->
                        R = al_at(Rows, al_wrap((V - 1))),
                        It_1 = al_car(Act),
                        case (not al_truthy(xan_s_cs_neg_p(al_cdr(al_cdr(R)), al_cdr(al_cdr(It_1))))) of
                            true -> xan_s_eq_tbl_loop(Act, Mixes, P, Tbl, Rows, Mask, Slow, Eqs, 1, (al_wrap((S + 1)) band Mask), S2);
                            false -> case ((al_car(al_cdr(It_1)) + al_car(al_cdr(R))) == 0) of
                                true -> xan_s_eq_tbl_loop(
                                    al_cdr(Act),
                                    Mixes,
                                    al_wrap((P + 1)),
                                    Tbl,
                                    Rows,
                                    Mask,
                                    Slow,
                                    al_cons(al_cons(It_1, R), Eqs),
                                    0,
                                    0,
                                    0
                                );
                                false -> xan_s_eq_tbl_loop(Act, Mixes, P, Tbl, Rows, Mask, Slow, Eqs, 2, S2, S2)
                            end
                        end
                end;
                false -> V_1 = al_at(Tbl, S),
                case ((V_1 =:= 0) orelse
                    al_truthy(xan_s_cs_eq_p(al_cdr(al_cdr(al_at(Rows, al_wrap((V_1 - 1))))), al_cdr(al_cdr(al_car(Act)))))) of
                    true ->
                        xan_s_eq_tbl_loop(
                            al_cdr(Act),
                            Mixes,
                            al_wrap((P + 1)),
                            al_put(Tbl, S, al_wrap((P + 1))),
                            Rows,
                            Mask,
                            Slow,
                            Eqs,
                            0,
                            0,
                            0
                        );
                    false -> xan_s_eq_tbl_loop(Act, Mixes, P, Tbl, Rows, Mask, Slow, Eqs, 2, (al_wrap((S + 1)) band Mask), S2)
                end
            end
        end
    end.

%% Match normalized inequalities by coefficient direction. Dedup leaves at most one row per direction,
%% so the constant need not be part of the key, but must be compared exactly before returning a pair.
% local
% -spec xan_s_find_eq_pairs(list(any()), list(integer())) -> list(any()).
xan_s_find_eq_pairs(Act, Mixes) ->
    N = xan_proper_list_len(Act),
    case (N =:= 0) of
        true -> nil;
        false ->
            M = xan_s_table_size(N, 8),
            xan_s_eq_tbl_loop(
                Act,
                Mixes,
                0,
                al_vec(lists:duplicate(M, 0)),
                al_apply(vec, Act),
                al_wrap((M - 1)),
                #{},
                nil,
                0,
                0,
                0
            )
    end.

%% Iteratively extract acyclic lin-def and mul-def polynomial definitions for the polynomial contradiction shortcut.
xan_s_build_poly_defs(EqPairs, MulTids, Terms, Pmap, DstepsRev, Rounds) ->
    case (Rounds =< 0) of
        true -> al_cons(Pmap, lists:reverse(DstepsRev));
        false ->
            R1 = xan_s_poly_def_pass_eqs(EqPairs, Pmap, DstepsRev, nil),
            R2 = xan_s_poly_def_pass_muls(MulTids, Terms, al_at(R1, 0), al_at(R1, 1), al_at(R1, 2)),
            case al_null(al_at(R2, 2)) of
                true -> al_cons(al_at(R2, 0), lists:reverse(al_at(R2, 1)));
                false -> xan_s_build_poly_defs(EqPairs, MulTids, Terms, al_at(R2, 0), al_at(R2, 1), al_wrap((Rounds - 1)))
            end
    end.

%% Choose an undefined variable with coefficient +1 or -1 in a linear equality to turn into a lin-def.
xan_s_find_undef_unit_var(Cs, Pmap) ->
    xan_s_find_undef_unit_loop(Cs, Pmap, nil).

%% Pick the largest-ID undefined unit-coefficient variable in a linear equality.
xan_s_find_undef_unit_loop(Cs, Pmap, Best) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Best;
        false ->
            P = al_car(Cs),
            V = al_car(P),
            C = al_cdr(P),
            case (((C == 1) orelse (C == -1)) andalso (not maps:is_key(V, Pmap))) of
                true ->
                    case ((Best =:= nil orelse Best =:= []) orelse (V > al_car(Best))) of
                        true -> xan_s_find_undef_unit_loop(al_cdr(Cs), Pmap, P);
                        false -> xan_s_find_undef_unit_loop(al_cdr(Cs), Pmap, Best)
                    end;
                false -> xan_s_find_undef_unit_loop(al_cdr(Cs), Pmap, Best)
            end
    end.

%% Run one pass recording 'lin-def polynomial definitions from discovered linear equalities.
xan_s_poly_def_pass_eqs(Eqs, Pmap, DstepsRev, Changed) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> al_vec([Pmap, DstepsRev, Changed]);
        false ->
            Ep = al_car(Eqs),
            It1 = al_car(Ep),
            It2 = al_cdr(Ep),
            L1 = al_cdr(It1),
            Uv = xan_s_find_undef_unit_var(al_cdr(L1), Pmap),
            case (Uv =:= nil orelse Uv =:= []) of
                true -> xan_s_poly_def_pass_eqs(al_cdr(Eqs), Pmap, DstepsRev, Changed);
                false ->
                    V = al_car(Uv),
                    C = al_cdr(Uv),
                    PosIt = case (C == 1) of
                        true -> It1;
                        false -> It2
                    end,
                    NegIt = case (C == 1) of
                        true -> It2;
                        false -> It1
                    end,
                    Pl = al_cdr(PosIt),
                    Pv = xan_k_poly_of_lin_rhs(V, al_car(Pl), al_cdr(Pl), Pmap),
                    xan_s_poly_def_pass_eqs(
                        al_cdr(Eqs),
                        al_put(Pmap, V, Pv),
                        al_cons(['lin-def', V, al_car(PosIt), al_car(NegIt)], DstepsRev),
                        true
                    )
            end
    end.

%% Run one pass recording 'mul-def polynomial definitions for 'mul terms.
xan_s_poly_def_pass_muls(Tids, Terms, Pmap, DstepsRev, Changed) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> al_vec([Pmap, DstepsRev, Changed]);
        false ->
            V = al_car(Tids),
            Td = maps:get(V, Terms, nil),
            case ((al_at(Td, 0) =:= mul) andalso (not maps:is_key(V, Pmap))) of
                true ->
                    Va = al_at(Td, 1),
                    Vb = al_at(Td, 2),
                    Pa = al_map_get_or(Pmap, Va, xan_poly_var(Va)),
                    Pb = al_map_get_or(Pmap, Vb, xan_poly_var(Vb)),
                    Pv = xan_poly_mul(Pa, Pb),
                    xan_s_poly_def_pass_muls(
                        al_cdr(Tids),
                        Terms,
                        al_put(Pmap, V, Pv),
                        al_cons(['mul-def', V], DstepsRev),
                        true
                    );
                false -> xan_s_poly_def_pass_muls(al_cdr(Tids), Terms, Pmap, DstepsRev, Changed)
            end
    end.

%% Attempt to refute the active set by finding a strict inequality v1 < v2 whose polynomial normal forms are equal.
xan_s_try_poly_contra(Act, AllTids, Terms, St) ->
    Eqs = xan_s_find_eq_pairs(Act, al_at(St, 0)),
    Pr = xan_s_build_poly_defs(Eqs, AllTids, Terms, #{}, nil, 12),
    Pmap = al_car(Pr),
    Dsteps = al_cdr(Pr),
    xan_s_scan_poly_strict(Act, Pmap, Dsteps, St).

%% Scan active strict difference inequalities (v1 - v2 + k <= 0, k > 0) for matching polynomials and emit 'poly-eq.
xan_s_scan_poly_strict(Act, Pmap, Dsteps, St) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> nil;
        false ->
            It = al_car(Act),
            Idx = al_car(It),
            Lin = al_cdr(It),
            Cs = al_cdr(Lin),
            case ((al_car(Lin) > 0) andalso
                (is_list(Cs) andalso Cs =/= []) andalso
                al_pairp(al_cdr(Cs)) andalso
                al_null(al_cdr(al_cdr(Cs)))) of
                true ->
                    P1 = al_car(Cs),
                    P2 = al_car(al_cdr(Cs)),
                    V1 = al_car(P1),
                    C1 = al_cdr(P1),
                    V2 = al_car(P2),
                    C2 = al_cdr(P2),
                    case (((C1 + C2) == 0) andalso ((C1 == 1) orelse (C1 == -1))) of
                        true ->
                            Pv1 = al_map_get_or(Pmap, V1, xan_poly_var(V1)),
                            Pv2 = al_map_get_or(Pmap, V2, xan_poly_var(V2)),
                            case (Pv1 =:= Pv2) of
                                true ->
                                    Side = case (C1 == 1) of
                                        true -> -1;
                                        false -> 1
                                    end,
                                    PeqLin = case (C1 == 1) of
                                        true -> xan_lin_diff(V2, V1);
                                        false -> xan_lin_diff(V1, V2)
                                    end,
                                    St1 = xan_s_emit_step(St, ['poly-eq', V1, V2, Dsteps, Side], PeqLin),
                                    PeqIdx = al_wrap((al_at(St1, 1) - 1)),
                                    CLin = xan_lin_add(Lin, PeqLin),
                                    St2 = xan_s_emit_step(St1, [comb, [al_cons(Idx, 1), al_cons(PeqIdx, 1)]], CLin),
                                    CIdx = al_wrap((al_at(St2, 1) - 1)),
                                    [cg, lists:reverse(al_at(St2, 2)), CIdx];
                                false -> xan_s_scan_poly_strict(al_cdr(Act), Pmap, Dsteps, St)
                            end;
                        false -> xan_s_scan_poly_strict(al_cdr(Act), Pmap, Dsteps, St)
                    end;
                false -> xan_s_scan_poly_strict(al_cdr(Act), Pmap, Dsteps, St)
            end
    end.

%% Collect variables used as operands OR results of mul/fdiv/fmod so unit-eq elim preserves NL structure
xan_s_collect_nl_vars(Tids, Terms, M) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> M;
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            Tag = al_at(Td, 0),
            case ((Tag =:= mul) orelse (Tag =:= fdiv) orelse (Tag =:= fmod)) of
                true -> xan_s_collect_nl_vars(
                    al_cdr(Tids),
                    Terms,
                    al_put(al_put(al_put(M, Tid, true), al_at(Td, 1), true), al_at(Td, 2), true)
                );
                false -> xan_s_collect_nl_vars(al_cdr(Tids), Terms, M)
            end
    end.

%% Unit-coefficient equality substitution pass (prefers largest non-NL unit var)
xan_s_find_unit_eq(Eqs, NlVars) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> nil;
        false ->
            Ep = al_car(Eqs),
            It1 = al_car(Ep),
            It2 = al_cdr(Ep),
            L1 = al_cdr(It1),
            Uv = xan_s_pick_unit_var(al_cdr(L1), NlVars, nil),
            case (not (Uv =:= nil orelse Uv =:= [])) of
                true -> al_vec([al_car(Uv), al_cdr(Uv), It1, It2]);
                false -> xan_s_find_unit_eq(al_cdr(Eqs), NlVars)
            end
    end.

%% Select the largest-ID non-NL variable with coefficient +/-1 for Gaussian unit-equality elimination.
xan_s_pick_unit_var(Cs, NlVars, Best) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Best;
        false ->
            P = al_car(Cs),
            case (((al_cdr(P) == 1) orelse (al_cdr(P) == -1)) andalso (not maps:is_key(al_car(P), NlVars))) of
                true ->
                    case ((Best =:= nil orelse Best =:= []) orelse (al_car(P) > al_car(Best))) of
                        true -> xan_s_pick_unit_var(al_cdr(Cs), NlVars, P);
                        false -> xan_s_pick_unit_var(al_cdr(Cs), NlVars, Best)
                    end;
                false -> xan_s_pick_unit_var(al_cdr(Cs), NlVars, Best)
            end
    end.

%% Substitute a unit equality across all other active inequalities using certified positive-weight 'comb steps.
xan_s_subst_var_loop(Act, V, PosIdx, PosLin, NegIdx, NegLin, Mixes, Bn, Srev, OutAct) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> al_vec([nil, Mixes, Bn, Srev, lists:reverse(OutAct)]);
        false ->
            It = al_car(Act),
            Idx = al_car(It),
            Lin = al_cdr(It),
            case ((Idx =:= PosIdx) orelse (Idx =:= NegIdx)) of
                true -> xan_s_subst_var_loop(al_cdr(Act), V, PosIdx, PosLin, NegIdx, NegLin, Mixes, Bn, Srev, OutAct);
                false ->
                    C = xan_lin_coeff(al_cdr(Lin), V),
                    case (C == 0) of
                        true ->
                            xan_s_subst_var_loop(
                                al_cdr(Act),
                                V,
                                PosIdx,
                                PosLin,
                                NegIdx,
                                NegLin,
                                Mixes,
                                Bn,
                                Srev,
                                al_cons(It, OutAct)
                            );
                        false ->
                            UseIdx = case (C > 0) of
                                true -> NegIdx;
                                false -> PosIdx
                            end,
                            UseLin = case (C > 0) of
                                true -> NegLin;
                                false -> PosLin
                            end,
                            W = xan_abs(C),
                            Nlin = xan_s_lin_comb2(Lin, 1, UseLin, W),
                            Step = [comb, [al_cons(Idx, 1), al_cons(UseIdx, W)]],
                            case al_truthy(xan_lin_is_contra_p(Nlin)) of
                                true -> al_vec([Bn, Mixes, al_wrap((Bn + 1)), al_cons(Step, Srev), OutAct]);
                                false -> case al_truthy(xan_lin_is_taut_p(Nlin)) of
                                    true -> xan_s_subst_var_loop(al_cdr(Act), V, PosIdx, PosLin, NegIdx, NegLin, Mixes, Bn, Srev, OutAct);
                                    false -> xan_s_subst_var_loop(
                                        al_cdr(Act),
                                        V,
                                        PosIdx,
                                        PosLin,
                                        NegIdx,
                                        NegLin,
                                        Mixes,
                                        al_wrap((Bn + 1)),
                                        al_cons(Step, Srev),
                                        al_cons(al_cons(Bn, Nlin), OutAct)
                                    )
                                end
                            end
                    end
            end
    end.

%% Returns (vec contra-idx-or-nil st eq-trace)
xan_s_elim_unit_eqs(St, NlVars, EqTrace, MaxIters) ->
    case (MaxIters =< 0) of
        true -> al_vec([nil, St, EqTrace]);
        false ->
            Eqs = xan_s_find_eq_pairs(al_at(St, 3), al_at(St, 0)),
            U = xan_s_find_unit_eq(Eqs, NlVars),
            case (U =:= nil orelse U =:= []) of
                true -> al_vec([nil, St, EqTrace]);
                false ->
                    V = al_at(U, 0),
                    C = al_at(U, 1),
                    It1 = al_at(U, 2),
                    It2 = al_at(U, 3),
                    PosIt = case (C == 1) of
                        true -> It1;
                        false -> It2
                    end,
                    NegIt = case (C == 1) of
                        true -> It2;
                        false -> It1
                    end,
                    Sr = xan_s_subst_var_loop(
                        al_at(St, 3),
                        V,
                        al_car(PosIt),
                        al_cdr(PosIt),
                        al_car(NegIt),
                        al_cdr(NegIt),
                        al_at(St, 0),
                        al_at(St, 1),
                        al_at(St, 2),
                        nil
                    ),
                    case (not al_null(al_at(Sr, 0))) of
                        true ->
                            al_vec([
                                al_at(Sr, 0),
                                al_vec([al_at(Sr, 1), al_at(Sr, 2), al_at(Sr, 3), nil, al_at(St, 4)]),
                                EqTrace
                            ]);
                        false ->
                            St1 = al_vec([al_at(Sr, 1), al_at(Sr, 2), al_at(Sr, 3), al_at(Sr, 4), al_at(St, 4)]),
                            Nr = xan_s_norm_and_dedup(St1, al_at(St, 1)),
                            case (not al_null(al_car(Nr))) of
                                true -> al_vec([al_car(Nr), al_cdr(Nr), EqTrace]);
                                false ->
                                    xan_s_elim_unit_eqs(
                                        al_cdr(Nr),
                                        NlVars,
                                        al_cons(al_vec([V, [PosIt], [NegIt]]), EqTrace),
                                        al_wrap((MaxIters - 1))
                                    )
                            end
                    end
            end
    end.

%% Packed sign counter of one variable: positive count in bits 33 and up, negative count in bits 1..32 (both are
%% below the row count) and a seen bit 0, updated for one coefficient c (a zero coefficient only marks it seen).
% local
% -spec xan_s_bump_signs(integer(), any()) -> integer().
xan_s_bump_signs(E, C) ->
    (case (C > 0) of
    true -> al_wrap((E + 8589934592));
    false -> case (C < 0) of
        true -> al_wrap((E + 2));
        false -> E
    end
end bor 1).

%% Fourier-Motzkin variable selection (minimum fill-in |pos|*|neg|) with one packed counter per variable, in the
%% !i64-vec `cnt` for term IDs below its length and in the linear !map `big` otherwise; the first sighting of a variable
%% conses it onto vlist.
% !unique: Cnt: !i64-vec
% -spec xan_s_count_signs_fused(list(any()), list(any()), list(integer()), xan_intcntumap(), xan_intlist()) -> any().
xan_s_count_signs_fused(Act, Cs, Cnt, Big, Vlist) ->
    case (not (Cs =:= nil orelse Cs =:= [])) of
        true -> P = al_car(Cs),
        V = al_car(P),
        C = al_cdr(P),
        case ((V >= 0) andalso (V < al_len(Cnt))) of
            true ->
                E = al_at(Cnt, V),
                xan_s_count_signs_fused(
                    Act,
                    al_cdr(Cs),
                    al_put(Cnt, V, xan_s_bump_signs(E, C)),
                    Big,
                    case (E =:= 0) of
                        true -> al_cons(V, Vlist);
                        false -> Vlist
                    end
                );
            false ->
                E_1 = al_map_get_or(Big, V, 0),
                xan_s_count_signs_fused(
                    Act,
                    al_cdr(Cs),
                    Cnt,
                    al_put(Big, V, xan_s_bump_signs(E_1, C)),
                    case (E_1 =:= 0) of
                        true -> al_cons(V, Vlist);
                        false -> Vlist
                    end
                )
        end;
        false -> case (not (Act =:= nil orelse Act =:= [])) of
            true -> xan_s_count_signs_fused(al_cdr(Act), al_cdr(al_cdr(al_car(Act))), Cnt, Big, Vlist);
            false -> xan_s_pick_best_var(Vlist, Cnt, Big, nil, 0)
        end
    end.

%% Select the next Fourier-Motzkin elimination variable minimizing |pos| * |neg| fill-in (first minimum in vlist).
% -spec xan_s_pick_best_var(xan_intlist(), list(integer()), #{integer() => integer()}, any(), any()) -> any().
xan_s_pick_best_var(Vlist, Cnt, Big, BestV, BestScore) ->
    case (Vlist =:= nil orelse Vlist =:= []) of
        true -> BestV;
        false ->
            V = al_car(Vlist),
            E = case ((V >= 0) andalso (V < al_len(Cnt))) of
                true -> al_at(Cnt, V);
                false -> al_map_get_or(Big, V, 0)
            end,
            Sc = ((E bsr 33) * ((E bsr 1) band 4294967295)),
            case ((BestV =:= nil orelse BestV =:= []) orelse (Sc < BestScore)) of
                true -> xan_s_pick_best_var(al_cdr(Vlist), Cnt, Big, V, Sc);
                false -> xan_s_pick_best_var(al_cdr(Vlist), Cnt, Big, BestV, BestScore)
            end
    end.

%% Partition active inequalities into positive-, negative-, and zero-coefficient buckets for a chosen variable.
xan_s_part_by_var(Act, V, Pos, Neg, Zero) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> al_vec([lists:reverse(Pos), lists:reverse(Neg), lists:reverse(Zero)]);
        false ->
            It = al_car(Act),
            C = xan_lin_coeff(al_cdr(al_cdr(It)), V),
            case (C > 0) of
                true -> xan_s_part_by_var(al_cdr(Act), V, al_cons(It, Pos), Neg, Zero);
                false -> case (C < 0) of
                    true -> xan_s_part_by_var(al_cdr(Act), V, Pos, al_cons(It, Neg), Zero);
                    false -> xan_s_part_by_var(al_cdr(Act), V, Pos, Neg, al_cons(It, Zero))
                end
            end
    end.

%% Exact product of a coefficient and a combination weight, keeping the value itself for a unit weight.
% local
xan_s_mulw(C, W) ->
    case (W =:= 1) of
        true -> C;
        false -> (C * W)
    end.

%% Scale the untouched tail of one side of a fused combination exactly like xan-lin-scale: a unit weight shares the
%% tail, any other weight copies it with scaled coefficients, dropping zero products.
% local
% -spec xan_s_scale_tail(list(any()), any()) -> list(any()).
xan_s_scale_tail(Cs, W) ->
    case (W =:= 1) of
        true -> Cs;
        false -> xan_lin_scale_coeffs(Cs, W, nil)
    end.

%% Merge two ascending sparse coefficient lists scaled by wa and wb in one pass, cancelling zero sums; the result is
%% the list xan-lin-add returns for the two scaled forms, without building either scaled list.
% local
% -spec xan_s_merge_scaled(list(any()), any(), list(any()), any(), list(any())) -> list(any()).
xan_s_merge_scaled(A, Wa, B, Wb, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xan_rev_append(Acc, xan_s_scale_tail(B, Wb));
        false -> case (B =:= nil orelse B =:= []) of
            true -> xan_rev_append(Acc, xan_s_scale_tail(A, Wa));
            false -> Pa = al_car(A),
            Pb = al_car(B),
            Va = al_car(Pa),
            Vb = al_car(Pb),
            case (Va < Vb) of
                true -> case (Wa =:= 1) of
                    true -> xan_s_merge_scaled(al_cdr(A), Wa, B, Wb, al_cons(Pa, Acc));
                    false ->
                        X = (al_cdr(Pa) * Wa),
                        xan_s_merge_scaled(
                            al_cdr(A),
                            Wa,
                            B,
                            Wb,
                            case (X == 0) of
                                true -> Acc;
                                false -> al_cons(al_cons(Va, X), Acc)
                            end
                        )
                end;
                false -> case (Va > Vb) of
                    true -> case (Wb =:= 1) of
                        true -> xan_s_merge_scaled(A, Wa, al_cdr(B), Wb, al_cons(Pb, Acc));
                        false ->
                            X_1 = (al_cdr(Pb) * Wb),
                            xan_s_merge_scaled(
                                A,
                                Wa,
                                al_cdr(B),
                                Wb,
                                case (X_1 == 0) of
                                    true -> Acc;
                                    false -> al_cons(al_cons(Vb, X_1), Acc)
                                end
                            )
                    end;
                    false -> Sc = (case (Wa =:= 1) of
    true -> al_cdr(Pa);
    false -> (al_cdr(Pa) * Wa)
end + case (Wb =:= 1) of
    true -> al_cdr(Pb);
    false -> (al_cdr(Pb) * Wb)
end),
                    xan_s_merge_scaled(
                        al_cdr(A),
                        Wa,
                        al_cdr(B),
                        Wb,
                        case (Sc == 0) of
                            true -> Acc;
                            false -> al_cons(al_cons(Va, Sc), Acc)
                        end
                    )
                end
            end
        end
    end.

%% Fused exact combination l1*w1 + l2*w2 of two canonical forms (w1, w2 >= 1), equal to
%% (xan-lin-add (xan-lin-scale l1 w1) (xan-lin-scale l2 w2)).
% local
xan_s_lin_comb2(L1, W1, L2, W2) ->
    al_cons((xan_s_mulw(al_car(L1), W1) + xan_s_mulw(al_car(L2), W2)), xan_s_merge_scaled(al_cdr(L1), W1, al_cdr(L2), W2, nil)).

%% Pair every negative row with b, the negated (positive) coefficient of the eliminated variable v, once per step.
% local
% -spec xan_s_neg_weights(list(any()), any(), list(any())) -> list(any()).
xan_s_neg_weights(Negs, V, Acc) ->
    case (Negs =:= nil orelse Negs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_s_neg_weights(
                al_cdr(Negs),
                V,
                al_cons(al_cons((0 - xan_lin_coeff(al_cdr(al_cdr(al_car(Negs))), V)), al_car(Negs)), Acc)
            )
    end.

%% Eliminate one variable between a single positive inequality (coefficient a > 0) and all negative inequalities
%% (pre-paired with their b > 0 by xan-s-neg-weights) via GCD-scaled 'comb steps.
xan_s_fm_cross_inner(Ip, Lp, A, Bnegs, Mixes, Bn, Srev, OutAct, Lim) ->
    case (Bnegs =:= nil orelse Bnegs =:= []) of
        true -> al_vec([nil, Mixes, Bn, Srev, OutAct]);
        false -> case (Bn >= Lim) of
            true -> al_vec([budget, Mixes, Bn, Srev, OutAct]);
            false -> Bnit = al_car(Bnegs),
            B = al_car(Bnit),
            Nit = al_cdr(Bnit),
            In = al_car(Nit),
            Ln = al_cdr(Nit),
            G = xan_gcd_loop(A, B),
            Wp = al_div(B, G),
            Wq = al_div(A, G),
            Nlin = xan_s_lin_comb2(Lp, Wp, Ln, Wq),
            Step = [comb, [al_cons(Ip, Wp), al_cons(In, Wq)]],
            case (not al_null(al_cdr(Nlin))) of
                true -> xan_s_fm_cross_inner(
                    Ip,
                    Lp,
                    A,
                    al_cdr(Bnegs),
                    Mixes,
                    al_wrap((Bn + 1)),
                    al_cons(Step, Srev),
                    al_cons(al_cons(Bn, Nlin), OutAct),
                    Lim
                );
                false -> case (al_car(Nlin) > 0) of
                    true -> al_vec([Bn, Mixes, al_wrap((Bn + 1)), al_cons(Step, Srev), OutAct]);
                    false -> xan_s_fm_cross_inner(Ip, Lp, A, al_cdr(Bnegs), Mixes, Bn, Srev, OutAct, Lim)
                end
            end
        end
    end.

%% Compute all pairwise Fourier-Motzkin cross-combinations for one variable elimination step within the budget.
xan_s_fm_cross(Pos, Bnegs, V, Mixes, Bn, Srev, OutAct, Lim) ->
    case (Pos =:= nil orelse Pos =:= []) of
        true -> al_vec([nil, Mixes, Bn, Srev, OutAct]);
        false ->
            Pit = al_car(Pos),
            Ip = al_car(Pit),
            Lp = al_cdr(Pit),
            A = xan_lin_coeff(al_cdr(Lp), V),
            Ir = xan_s_fm_cross_inner(Ip, Lp, A, Bnegs, Mixes, Bn, Srev, OutAct, Lim),
            case (not al_null(al_at(Ir, 0))) of
                true -> Ir;
                false -> xan_s_fm_cross(al_cdr(Pos), Bnegs, V, al_at(Ir, 1), al_at(Ir, 2), al_at(Ir, 3), al_at(Ir, 4), Lim)
            end
    end.

%% FM loop -> (vec status contra-idx-or-nil st trace) where status in 'contra | 'sat | 'budget
xan_s_fm_loop(St, Trace) ->
    Act = al_at(St, 3),
    case (Act =:= nil orelse Act =:= []) of
        true -> al_vec([sat, nil, St, Trace]);
        false -> case (al_at(St, 1) >= al_at(St, 4)) of
            true -> al_vec([budget, nil, St, Trace]);
            false -> V = xan_s_count_signs_fused(Act, nil, al_vec(lists:duplicate(al_len(al_at(St, 0)), 0)), #{}, nil),
            case (V =:= nil orelse V =:= []) of
                true -> al_vec([sat, nil, St, Trace]);
                false ->
                    Pv = xan_s_part_by_var(Act, V, nil, nil, nil),
                    Pos = al_at(Pv, 0),
                    Neg = al_at(Pv, 1),
                    Zero = al_at(Pv, 2),
                    Ntrace = al_cons(al_vec([V, Pos, Neg]), Trace),
                    case ((Pos =:= nil orelse Pos =:= []) orelse (Neg =:= nil orelse Neg =:= [])) of
                        true -> xan_s_fm_loop(al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), Zero, al_at(St, 4)]), Ntrace);
                        false -> case (xan_proper_list_len(Zero) > 350) of
                            true -> al_vec([budget, nil, St, Trace]);
                            false -> Cr = xan_s_fm_cross(
                                Pos,
                                xan_s_neg_weights(Neg, V, nil),
                                V,
                                al_at(St, 0),
                                al_at(St, 1),
                                al_at(St, 2),
                                Zero,
                                al_at(St, 4)
                            ),
                            case (al_at(Cr, 0) =:= budget) of
                                true -> al_vec([budget, nil, St, Trace]);
                                false -> case (not al_null(al_at(Cr, 0))) of
                                    true -> al_vec([
                                        contra,
                                        al_at(Cr, 0),
                                        al_vec([al_at(Cr, 1), al_at(Cr, 2), al_at(Cr, 3), nil, al_at(St, 4)]),
                                        Ntrace
                                    ]);
                                    false -> St1 = al_vec([al_at(Cr, 1), al_at(Cr, 2), al_at(Cr, 3), al_at(Cr, 4), al_at(St, 4)]),
                                    Nr = xan_s_norm_and_dedup(St1, al_at(St, 1)),
                                    case (not al_null(al_car(Nr))) of
                                        true -> al_vec([contra, al_car(Nr), al_cdr(Nr), Ntrace]);
                                        false -> xan_s_fm_loop(al_cdr(Nr), Ntrace)
                                    end
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Exact Rational Witness Back-Substitution to Detect Integer Gaps for Branch-and-Bound
%% Rational: (cons num den) with den > 0
xan_rat_le_p(R1, R2) ->
    ((al_car(R1) * al_cdr(R2)) =< (al_car(R2) * al_cdr(R1))).

%% Return the larger of two exact rational numbers (treating nil as -infinity).
xan_rat_max(R1, R2) ->
    case (R1 =:= nil orelse R1 =:= []) of
        true -> R2;
        false -> case (R2 =:= nil orelse R2 =:= []) of
            true -> R1;
            false -> case al_truthy(xan_rat_le_p(R1, R2)) of
                true -> R2;
                false -> R1
            end
        end
    end.

%% Return the smaller of two exact rational numbers (treating nil as +infinity).
xan_rat_min(R1, R2) ->
    case (R1 =:= nil orelse R1 =:= []) of
        true -> R2;
        false -> case (R2 =:= nil orelse R2 =:= []) of
            true -> R1;
            false -> case al_truthy(xan_rat_le_p(R1, R2)) of
                true -> R1;
                false -> R2
            end
        end
    end.

%% Evaluate all already-assigned variables in a linear form during exact rational back-substitution.
xan_eval_other_vars(Cs, SkipV, Asgn, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Cs),
            U = al_car(P),
            C = al_cdr(P),
            case (U =:= SkipV) of
                true -> xan_eval_other_vars(al_cdr(Cs), SkipV, Asgn, Acc);
                false ->
                    Val = al_map_get_or(Asgn, U, 0),
                    xan_eval_other_vars(al_cdr(Cs), SkipV, Asgn, (Acc + (C * Val)))
            end
    end.

%% For c*v + rest <= 0 with c > 0 => v <= (-rest)/c
xan_trace_upper(Pos, V, Asgn, Best) ->
    case (Pos =:= nil orelse Pos =:= []) of
        true -> Best;
        false ->
            Lin = al_cdr(al_car(Pos)),
            C = xan_lin_coeff(al_cdr(Lin), V),
            Rest = (al_car(Lin) + xan_eval_other_vars(al_cdr(Lin), V, Asgn, 0)),
            Cand = al_cons((0 - Rest), C),
            xan_trace_upper(al_cdr(Pos), V, Asgn, xan_rat_min(Best, Cand))
    end.

%% For (-b)*v + rest <= 0 with b > 0 => v >= rest/b
xan_trace_lower(Neg, V, Asgn, Best) ->
    case (Neg =:= nil orelse Neg =:= []) of
        true -> Best;
        false ->
            Lin = al_cdr(al_car(Neg)),
            B = (0 - xan_lin_coeff(al_cdr(Lin), V)),
            Rest = (al_car(Lin) + xan_eval_other_vars(al_cdr(Lin), V, Asgn, 0)),
            Cand = al_cons(Rest, B),
            xan_trace_lower(al_cdr(Neg), V, Asgn, xan_rat_max(Best, Cand))
    end.

%% Returns (cons 'int-sat asgn) or (cons 'gap (cons v k)) where v has fractional gap at floor(hi)=k
xan_s_backsub_int(Trace, Asgn) ->
    case (Trace =:= nil orelse Trace =:= []) of
        true -> al_cons('int-sat', Asgn);
        false ->
            Fr = al_car(Trace),
            V = al_at(Fr, 0),
            Lo = xan_trace_lower(al_at(Fr, 2), V, Asgn, nil),
            Hi = xan_trace_upper(al_at(Fr, 1), V, Asgn, nil),
            case ((Lo =:= nil orelse Lo =:= []) andalso (Hi =:= nil orelse Hi =:= [])) of
                true -> xan_s_backsub_int(al_cdr(Trace), al_put(Asgn, V, 0));
                false -> case (Lo =:= nil orelse Lo =:= []) of
                    true -> K = al_div(al_car(Hi), al_cdr(Hi)),
                    xan_s_backsub_int(al_cdr(Trace), al_put(Asgn, V, K));
                    false -> case (Hi =:= nil orelse Hi =:= []) of
                        true -> K_1 = xan_ceil_div(al_car(Lo), al_cdr(Lo)),
                        xan_s_backsub_int(al_cdr(Trace), al_put(Asgn, V, K_1));
                        false -> Ilo = xan_ceil_div(al_car(Lo), al_cdr(Lo)),
                        Ihi = al_div(al_car(Hi), al_cdr(Hi)),
                        case (Ilo =< Ihi) of
                            true -> xan_s_backsub_int(al_cdr(Trace), al_put(Asgn, V, Ilo));
                            false -> [gap | al_cons(V, Ihi)]
                        end
                    end
                end
            end
    end.

%% Single-pass classification of nonlinear terms:
%% (vec static-nl-tids dyn-nl-tids has-mul nl-vars)
% -spec xan_s_classify_nl_loop(xan_intlist(), #{integer() => any()}, xan_intlist(), xan_intlist(), boolean(), xan_intuset()) -> list(any()).
xan_s_classify_nl_loop(Tids, Terms, Snl, Dnl, HasMul, Nlv) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> al_vec([lists:reverse(Snl), lists:reverse(Dnl), HasMul, Nlv]);
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            Tag = al_at(Td, 0),
            case (Tag =:= mul) of
                true -> A = al_at(Td, 1),
                B = al_at(Td, 2),
                Snl1 = case (A =:= B) of
                    true -> al_cons(Tid, Snl);
                    false -> Snl
                end,
                M1 = al_put(Nlv, Tid, true),
                M2 = al_put(M1, A, true),
                M3 = al_put(M2, B, true),
                xan_s_classify_nl_loop(al_cdr(Tids), Terms, Snl1, al_cons(Tid, Dnl), true, M3);
                false -> case (Tag =:= fdiv) of
                    true -> M1_1 = al_put(Nlv, Tid, true),
                    M2_1 = al_put(M1_1, al_at(Td, 1), true),
                    M3_1 = al_put(M2_1, al_at(Td, 2), true),
                    xan_s_classify_nl_loop(al_cdr(Tids), Terms, Snl, al_cons(Tid, Dnl), HasMul, M3_1);
                    false -> case (Tag =:= fmod) of
                        true -> M1_2 = al_put(Nlv, Tid, true),
                        M2_2 = al_put(M1_2, al_at(Td, 1), true),
                        M3_2 = al_put(M2_2, al_at(Td, 2), true),
                        xan_s_classify_nl_loop(al_cdr(Tids), Terms, Snl, Dnl, HasMul, M3_2);
                        false -> case ((Tag =:= 'fdiv-c') orelse (Tag =:= 'fmod-c')) of
                            true -> xan_s_classify_nl_loop(al_cdr(Tids), Terms, al_cons(Tid, Snl), Dnl, HasMul, Nlv);
                            false -> xan_s_classify_nl_loop(al_cdr(Tids), Terms, Snl, Dnl, HasMul, Nlv)
                        end
                    end
                end
            end
    end.

%% Scan all term IDs to classify nonlinear subterms (squares, products, divisions) for nonlinear bound-tightening lemmas.
xan_s_classify_nl(AllTids, Terms) ->
    xan_s_classify_nl_loop(AllTids, Terms, nil, nil, nil, #{}).

%% Certifying single-pass interval bound propagation for nonlinear terms:
%% Given active inequalities and current single-var bounds (lom/him), derive tighter
%% single-var bounds for variables (e.g. from y+z=w or q+r<=K) using exact CG comb/div steps.
%% Each bound row scaled by |cu| cancels exactly the u term it is combined with, so the sum of the inequality and
%% all scaled bounds is c0 + sum(|cu| * k_u) on the target term alone (pair `tp`, shared from the input row): build it
%% directly, without the intermediate forms. Returns (cons weights combined-row), or nil when a bound is missing.
xan_s_try_bound_comb(Cs, TargetV, Lom, Him, AccW, C0, Tp) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> [AccW | [C0 | [Tp]]];
        false ->
            P = al_car(Cs),
            U = al_car(P),
            Cu = al_cdr(P),
            case (U =:= TargetV) of
                true -> xan_s_try_bound_comb(al_cdr(Cs), TargetV, Lom, Him, AccW, C0, P);
                false ->
                    B = case (Cu > 0) of
                        true -> maps:get(U, Lom, nil);
                        false -> maps:get(U, Him, nil)
                    end,
                    case (B =:= nil orelse B =:= []) of
                        true -> nil;
                        false ->
                            W = xan_abs(Cu),
                            xan_s_try_bound_comb(
                                al_cdr(Cs),
                                TargetV,
                                Lom,
                                Him,
                                al_cons(al_cons(al_cdr(B), W), AccW),
                                (C0 + xan_s_mulw(al_car(B), W)),
                                Tp
                            )
                    end
            end
    end.

%% Try tightening each variable's lower or upper bound from one linear inequality by combining it with current bounds on the other variables and emitting proof steps.
xan_s_prop_one_ineq_vars(CsRem, Idx, Lin, Lom, Him, St, Chg) ->
    case ((CsRem =:= nil orelse CsRem =:= []) orelse (al_at(St, 1) >= al_at(St, 4))) of
        true -> al_vec([Lom, Him, St, Chg]);
        false ->
            P = al_car(CsRem),
            V = al_car(P),
            Cv = al_cdr(P),
            Res = xan_s_try_bound_comb(al_cdr(Lin), V, Lom, Him, [al_cons(Idx, 1)], al_car(Lin), nil),
            case (Res =:= nil orelse Res =:= []) of
                true -> xan_s_prop_one_ineq_vars(al_cdr(CsRem), Idx, Lin, Lom, Him, St, Chg);
                false ->
                    Wlist = al_car(Res),
                    RawLin = al_cdr(Res),
                    AbsCv = xan_abs(Cv),
                    KFinal = case (AbsCv > 1) of
                        true -> xan_ceil_div(al_car(RawLin), AbsCv);
                        false -> al_car(RawLin)
                    end,
                    IsLo = (Cv < 0),
                    OldB = case al_truthy(IsLo) of
                        true -> maps:get(V, Lom, nil);
                        false -> maps:get(V, Him, nil)
                    end,
                    case ((not (OldB =:= nil orelse OldB =:= [])) andalso (KFinal =< al_car(OldB))) of
                        true -> xan_s_prop_one_ineq_vars(al_cdr(CsRem), Idx, Lin, Lom, Him, St, Chg);
                        false ->
                            St1 = xan_s_emit_step(St, [comb, Wlist], RawLin),
                            Idx1 = al_wrap((al_at(St1, 1) - 1)),
                            St2 = case (AbsCv > 1) of
                                true ->
                                    xan_s_emit_step(
                                        St1,
                                        ['div', Idx1, AbsCv],
                                        [KFinal | [
                                            al_cons(V, case al_truthy(IsLo) of
                                                true -> -1;
                                                false -> 1
                                            end)
                                        ]]
                                    );
                                false -> St1
                            end,
                            BIdx = al_wrap((al_at(St2, 1) - 1)),
                            Lom1 = case al_truthy(IsLo) of
                                true -> al_put(Lom, V, al_cons(KFinal, BIdx));
                                false -> Lom
                            end,
                            Him1 = case al_truthy(IsLo) of
                                true -> Him;
                                false -> al_put(Him, V, al_cons(KFinal, BIdx))
                            end,
                            xan_s_prop_one_ineq_vars(al_cdr(CsRem), Idx, Lin, Lom1, Him1, St2, true)
                    end
            end
    end.

%% Sweep one bound-propagation pass over active multi-variable inequalities (skipping unit and >32-variable rows) within the step budget.
xan_s_prop_bounds_pass(Act, Lom, Him, St, Chg) ->
    case ((Act =:= nil orelse Act =:= []) orelse (al_at(St, 1) >= al_at(St, 4))) of
        true -> al_vec([Lom, Him, St, Chg]);
        false ->
            It = al_car(Act),
            Idx = al_car(It),
            Lin = al_cdr(It),
            Cs = al_cdr(Lin),
            case ((Cs =:= nil orelse Cs =:= []) orelse al_null(al_cdr(Cs)) orelse (xan_proper_list_len(Cs) > 32)) of
                true -> xan_s_prop_bounds_pass(al_cdr(Act), Lom, Him, St, Chg);
                false ->
                    R = xan_s_prop_one_ineq_vars(Cs, Idx, Lin, Lom, Him, St, Chg),
                    xan_s_prop_bounds_pass(al_cdr(Act), al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3))
            end
    end.

%% Iterate alternating-direction linear bound-propagation passes up to `rounds` times until no bound tightens.
xan_s_prop_bounds_rounds(Act, Lom, Him, St, Rounds) ->
    case (Rounds =< 0) of
        true -> al_vec([Lom, Him, St]);
        false ->
            R = xan_s_prop_bounds_pass(Act, Lom, Him, St, nil),
            case al_null(al_at(R, 3)) of
                true -> al_vec([al_at(R, 0), al_at(R, 1), al_at(R, 2)]);
                false ->
                    xan_s_prop_bounds_rounds(
                        lists:reverse(Act),
                        al_at(R, 0),
                        al_at(R, 1),
                        al_at(R, 2),
                        al_wrap((Rounds - 1))
                    )
            end
    end.

%% Top-level certifying refutation search (with B&B split depth limit & preclassified NL info)
xan_s_refute_lia_ex(HypsLe, HypsTeq, AllTids, Terms, CcEqs, NlInfo, BbDepth) ->
    Initial = xan_s_load_hyps(HypsLe, 0, xan_s_make_mixes(xan_proper_list_len(AllTids)), nil),
    C0 = al_car(Initial),
    case (not (C0 =:= nil orelse C0 =:= [])) of
        true -> [cg, nil, C0];
        false ->
            St0 = al_cdr(Initial),
            StaticNl = al_at(NlInfo, 0),
            DynNl = al_at(NlInfo, 1),
            HasMul = al_at(NlInfo, 2),
            NlVars = al_at(NlInfo, 3),
            St1 = case (CcEqs =:= nil orelse CcEqs =:= []) of
                true -> St0;
                false -> xan_s_inject_cc_eqs(CcEqs, St0)
            end,
            St2 = case (StaticNl =:= nil orelse StaticNl =:= []) of
                true -> St1;
                false -> xan_s_inject_static_nl(StaticNl, AllTids, Terms, St1)
            end,
            Nr0 = xan_s_norm_and_dedup(St2, 0),
            case (not al_null(al_car(Nr0))) of
                true -> [cg, lists:reverse(al_at(al_cdr(Nr0), 2)), al_car(Nr0)];
                false ->
                    St3 = al_cdr(Nr0),
                    Er0 = case (DynNl =:= nil orelse DynNl =:= []) of
                        true -> al_cons(St3, #{});
                        false ->
                            Bs0 = xan_s_collect_bounds(al_at(St3, 3), #{}, #{}),
                            Pb0 = xan_s_prop_bounds_rounds(al_at(St3, 3), al_car(Bs0), al_cdr(Bs0), St3, 6),
                            xan_s_enrich_nl(DynNl, AllTids, Terms, al_at(Pb0, 0), al_at(Pb0, 1), al_at(Pb0, 2), #{})
                    end,
                    Nr1 = case (al_at(al_car(Er0), 1) =:= al_at(St3, 1)) of
                        true -> al_cons(nil, al_car(Er0));
                        false -> xan_s_norm_and_dedup(al_car(Er0), al_at(St3, 1))
                    end,
                    case (not al_null(al_car(Nr1))) of
                        true -> [cg, lists:reverse(al_at(al_cdr(Nr1), 2)), al_car(Nr1)];
                        false ->
                            PolyHit = case (HasMul =:= nil orelse HasMul =:= []) of
                                true -> nil;
                                false -> xan_s_try_poly_contra(al_at(al_cdr(Nr1), 3), DynNl, Terms, al_cdr(Nr1))
                            end,
                            case (not (PolyHit =:= nil orelse PolyHit =:= [])) of
                                true -> PolyHit;
                                false ->
                                    Ue = xan_s_elim_unit_eqs(al_cdr(Nr1), NlVars, nil, 40),
                                    case (not al_null(al_at(Ue, 0))) of
                                        true -> [cg, lists:reverse(al_at(al_at(Ue, 1), 2)), al_at(Ue, 0)];
                                        false ->
                                            St4 = al_at(Ue, 1),
                                            EqTrace = al_at(Ue, 2),
                                            Nr2 = case (DynNl =:= nil orelse DynNl =:= []) of
                                                true -> al_cons(nil, St4);
                                                false ->
                                                    Bs1 = xan_s_collect_bounds(al_at(St4, 3), #{}, #{}),
                                                    Pb1 = xan_s_prop_bounds_rounds(al_at(St4, 3), al_car(Bs1), al_cdr(Bs1), St4, 6),
                                                    Er1 = xan_s_enrich_nl(DynNl, AllTids, Terms, al_at(Pb1, 0), al_at(Pb1, 1), al_at(Pb1, 2), al_cdr(Er0)),
                                                    case (al_at(al_car(Er1), 1) =:= al_at(St4, 1)) of
                                                        true -> al_cons(nil, al_car(Er1));
                                                        false -> xan_s_norm_and_dedup(al_car(Er1), al_at(St4, 1))
                                                    end
                                            end,
                                            case (not al_null(al_car(Nr2))) of
                                                true -> [cg, lists:reverse(al_at(al_cdr(Nr2), 2)), al_car(Nr2)];
                                                false ->
                                                    Fmr = xan_s_fm_loop(al_cdr(Nr2), EqTrace),
                                                    case (al_at(Fmr, 0) =:= contra) of
                                                        true -> [cg, lists:reverse(al_at(al_at(Fmr, 2), 2)), al_at(Fmr, 1)];
                                                        false -> case ((al_at(Fmr, 0) =:= sat) andalso (BbDepth < 8)) of
                                                            true -> Bsr = xan_s_backsub_int(al_at(Fmr, 3), #{}),
                                                            case (al_car(Bsr) =:= gap) of
                                                                true ->
                                                                    Gv = al_car(al_cdr(Bsr)),
                                                                    Gk = al_cdr(al_cdr(Bsr)),
                                                                    Lexpr = xan_lin_var(Gv),
                                                                    LeftLe = xan_lin_add(Lexpr, xan_lin_const((0 - Gk))),
                                                                    RightLe = xan_lin_add(xan_lin_neg(Lexpr), xan_lin_const((Gk + 1))),
                                                                    Lcert = xan_s_refute_lia_ex(
                                                                        al_cons(LeftLe, HypsLe),
                                                                        HypsTeq,
                                                                        AllTids,
                                                                        Terms,
                                                                        CcEqs,
                                                                        NlInfo,
                                                                        al_wrap((BbDepth + 1))
                                                                    ),
                                                                    case (Lcert =:= nil orelse Lcert =:= []) of
                                                                        true -> nil;
                                                                        false ->
                                                                            Rcert = xan_s_refute_lia_ex(
                                                                                al_cons(RightLe, HypsLe),
                                                                                HypsTeq,
                                                                                AllTids,
                                                                                Terms,
                                                                                CcEqs,
                                                                                NlInfo,
                                                                                al_wrap((BbDepth + 1))
                                                                            ),
                                                                            case (Rcert =:= nil orelse Rcert =:= []) of
                                                                                true -> nil;
                                                                                false -> [split, Lexpr, Gk, Lcert, Rcert]
                                                                            end
                                                                    end;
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
    end.

%% Full VC Refuter: CC + Vector Read-Over-Write + LIA + Mandatory Kernel Gate
%% Build the ordered term ID list without allocating a second copy to reverse it.
% local
% -spec xan_s_collect_tids_loop(integer(), xan_intlist()) -> xan_intlist().
xan_s_collect_tids_loop(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            I = al_wrap((N - 1)),
            xan_s_collect_tids_loop(I, al_cons(I, Acc))
    end.

%% Find an exact opposing coefficient vector in a short hypothesis prefix. A miss still goes to full search.
% local
% -spec xan_s_quick_opposite(list(any()), integer(), list(any()), any()) -> integer() | nil.
xan_s_quick_opposite(Hyps, Idx, Cs, Threshold) ->
    case ((Hyps =:= nil orelse Hyps =:= []) orelse (Idx > 32)) of
        true -> nil;
        false -> case ((caar(Hyps) > Threshold) andalso (cdar(Hyps) =:= Cs)) of
            true -> Idx;
            false -> xan_s_quick_opposite(al_cdr(Hyps), al_wrap((Idx + 1)), Cs, Threshold)
        end
    end.

%% Build a plain CG certificate for a constant contradiction or two exact opposing inequalities.
%% Bank indices are in input order; the unmodified kernel replays all arithmetic and checks the conclusion.
% local
% -spec xan_s_quick_cg(list(any())) -> any().
xan_s_quick_cg(Hyps) ->
    case (Hyps =:= nil orelse Hyps =:= []) of
        true -> nil;
        false ->
            H = al_car(Hyps),
            case al_null(al_cdr(H)) of
                true -> case (al_car(H) > 0) of
                    true -> [cg, nil, 0];
                    false -> nil
                end;
                false -> case al_null(al_cdr(Hyps)) of
                    true -> nil;
                    false -> Idx = xan_s_quick_opposite(al_cdr(Hyps), 1, xan_lin_neg_coeffs(al_cdr(H), nil), (0 - al_car(H))),
                    case (Idx =:= nil orelse Idx =:= []) of
                        true -> nil;
                        false -> [cg, [[comb, [al_cons(0, 1), al_cons(Idx, 1)]]], xan_proper_list_len(Hyps)]
                    end
                end
            end
    end.

%% Attempt a pure LIA refutation using precomputed nonlinear metadata and return the certificate only if the kernel checker verifies it.
xan_s_prove_lia_only_ex(HypsLe, HypsTeq, AllTids, Terms, NlInfo) ->
    Cert = case xan_s_quick_cg(HypsLe) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xan_s_refute_lia_ex(HypsLe, HypsTeq, AllTids, Terms, nil, NlInfo, 0)
    end,
    case ((not (Cert =:= nil orelse Cert =:= [])) andalso
        al_truthy(xan_k_check_refutation(HypsLe, HypsTeq, nil, Terms, Cert, 0))) of
        true -> Cert;
        false -> nil
    end.

%% Locate an existing 'vlen(v) term ID in the terms table for vector read-over-write axiom instantiation.
xan_s_find_vlen_id(Tids, Terms, V) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> nil;
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            case ((al_at(Td, 0) =:= app) andalso
                (al_at(Td, 1) =:= vlen) andalso
                (xan_proper_list_len(al_at(Td, 2)) =:= 1) andalso
                (al_car(al_at(Td, 2)) =:= V)) of
                true -> Tid;
                false -> xan_s_find_vlen_id(al_cdr(Tids), Terms, V)
            end
    end.

%% Add exact integer-vector edges using the same nonlinear inventory for every bound proof in this VC.
xan_s_cc_add_vec_axioms(Tids, AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> Adj;
        false ->
            Tid = al_car(Tids),
            Td = maps:get(Tid, Terms, nil),
            case ((al_at(Td, 0) =:= app) andalso
                al_pairp(al_at(Td, 1)) andalso
                (al_car(al_at(Td, 1)) =:= vref) andalso
                al_truthy(xan_exact_int_vec_kind_p(al_cdr(al_at(Td, 1)))) andalso
                (xan_proper_list_len(al_at(Td, 2)) =:= 2)) of
                true ->
                    Vt = al_cdr(al_at(Td, 1)),
                    Vs = al_nth(0, al_at(Td, 2)),
                    J = al_nth(1, al_at(Td, 2)),
                    Ds = maps:get(Vs, Terms, nil),
                    case ((al_at(Ds, 0) =:= app) andalso
                        al_pairp(al_at(Ds, 1)) andalso
                        (al_car(al_at(Ds, 1)) =:= vset) andalso
                        (al_cdr(al_at(Ds, 1)) =:= Vt) andalso
                        (xan_proper_list_len(al_at(Ds, 2)) =:= 3)) of
                        true -> V0 = al_nth(0, al_at(Ds, 2)),
                        I = al_nth(1, al_at(Ds, 2)),
                        X = al_nth(2, al_at(Ds, 2)),
                        VlenId = xan_s_find_vlen_id(AllTids, Terms, V0),
                        EqIj = case (I =:= J) of
                            true -> [refl, I];
                            false ->
                                Clt = xan_s_prove_lia_only_ex(al_cons(xan_lin_lt(I, J), HypsLe), HypsTeq, AllTids, Terms, NlInfo),
                                Cgt = xan_s_prove_lia_only_ex(al_cons(xan_lin_lt(J, I), HypsLe), HypsTeq, AllTids, Terms, NlInfo),
                                case ((not (Clt =:= nil orelse Clt =:= [])) andalso (not (Cgt =:= nil orelse Cgt =:= []))) of
                                    true -> ['lia-eq', Clt, Cgt];
                                    false -> nil
                                end
                        end,
                        case ((not (VlenId =:= nil orelse VlenId =:= [])) andalso (not (EqIj =:= nil orelse EqIj =:= []))) of
                            true ->
                                CGe0 = xan_s_prove_lia_only_ex(
                                    al_cons(xan_lin_add(xan_lin_var(I), xan_lin_const(1)), HypsLe),
                                    HypsTeq,
                                    AllTids,
                                    Terms,
                                    NlInfo
                                ),
                                CLt = xan_s_prove_lia_only_ex(al_cons(xan_lin_diff(VlenId, I), HypsLe), HypsTeq, AllTids, Terms, NlInfo),
                                case ((not (CGe0 =:= nil orelse CGe0 =:= [])) andalso (not (CLt =:= nil orelse CLt =:= []))) of
                                    true ->
                                        xan_s_cc_add_vec_axioms(
                                            al_cdr(Tids),
                                            AllTids,
                                            HypsLe,
                                            HypsTeq,
                                            Terms,
                                            NlInfo,
                                            xan_s_adj_add(Adj, Tid, X, ['vec-ref-set-same', EqIj, VlenId, CGe0, CLt])
                                        );
                                    false -> xan_s_cc_add_vec_axioms(al_cdr(Tids), AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj)
                                end;
                            false -> xan_s_cc_add_vec_axioms(al_cdr(Tids), AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj)
                        end;
                        false -> case ((al_at(Ds, 0) =:= app) andalso
                            al_pairp(al_at(Ds, 1)) andalso
                            (al_car(al_at(Ds, 1)) =:= vmake) andalso
                            (al_cdr(al_at(Ds, 1)) =:= Vt) andalso
                            (xan_proper_list_len(al_at(Ds, 2)) =:= 2)) of
                            true -> N = al_nth(0, al_at(Ds, 2)),
                            X_1 = al_nth(1, al_at(Ds, 2)),
                            CGe0_1 = xan_s_prove_lia_only_ex(
                                al_cons(xan_lin_add(xan_lin_var(J), xan_lin_const(1)), HypsLe),
                                HypsTeq,
                                AllTids,
                                Terms,
                                NlInfo
                            ),
                            CLt_1 = xan_s_prove_lia_only_ex(al_cons(xan_lin_diff(N, J), HypsLe), HypsTeq, AllTids, Terms, NlInfo),
                            case ((not (CGe0_1 =:= nil orelse CGe0_1 =:= [])) andalso (not (CLt_1 =:= nil orelse CLt_1 =:= []))) of
                                true ->
                                    xan_s_cc_add_vec_axioms(
                                        al_cdr(Tids),
                                        AllTids,
                                        HypsLe,
                                        HypsTeq,
                                        Terms,
                                        NlInfo,
                                        xan_s_adj_add(Adj, Tid, X_1, ['vec-ref-make', CGe0_1, CLt_1])
                                    );
                                false -> xan_s_cc_add_vec_axioms(al_cdr(Tids), AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj)
                            end;
                            false -> xan_s_cc_add_vec_axioms(al_cdr(Tids), AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj)
                        end
                    end;
                false -> xan_s_cc_add_vec_axioms(al_cdr(Tids), AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj)
            end
    end.

%% Collect CC-relevant int terms (args of repeated-op app terms, hyps-tne int endpoints, or int nodes already in adj).
%% Any int term outside this set has degree 0 in adj, no tne, and no repeated-op app parent, so Nelson-Oppen LIA->CC
%% propagation on it can never trigger congr, ctor-inj, ctor-disjoint, or teq-contra.
% -spec xan_s_add_int_args(xan_intlist(), #{integer() => any()}, xan_intuset()) -> xan_intuset().
xan_s_add_int_args(Args, Terms, M) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> M;
        false ->
            A = al_car(Args),
            case al_truthy(xan_term_is_int_p(A, Terms)) of
                true -> xan_s_add_int_args(al_cdr(Args), Terms, al_put(M, A, true));
                false -> xan_s_add_int_args(al_cdr(Args), Terms, M)
            end
    end.

%% Record all integer-typed argument term IDs from applications in one congruence bucket for targeted Nelson-Oppen equality probing.
% -spec xan_s_add_bucket_int_args(xan_intlist(), #{integer() => any()}, xan_intuset()) -> xan_intuset().
xan_s_add_bucket_int_args(Tids, Terms, M) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> M;
        false ->
            Td = maps:get(al_car(Tids), Terms, nil),
            xan_s_add_bucket_int_args(al_cdr(Tids), Terms, xan_s_add_int_args(al_at(Td, 2), Terms, M))
    end.

%% Aggregate integer-typed application arguments across all multi-term congruence buckets into `m`.
% -spec xan_s_add_buckets_int_args(list(xan_intlist()), #{integer() => any()}, xan_intuset()) -> xan_intuset().
xan_s_add_buckets_int_args(Buckets, Terms, M) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> M;
        false ->
            xan_s_add_buckets_int_args(
                al_cdr(Buckets),
                Terms,
                xan_s_add_bucket_int_args(al_car(Buckets), Terms, M)
            )
    end.

%% Record integer-typed endpoints of term-disequality hypotheses in the set of Nelson-Oppen relevant integer terms.
% -spec xan_s_add_tne_ints(list({integer(), integer()}), #{integer() => any()}, xan_intuset()) -> xan_intuset().
xan_s_add_tne_ints(HypsTne, Terms, M) ->
    case (HypsTne =:= nil orelse HypsTne =:= []) of
        true -> M;
        false ->
            P = al_car(HypsTne),
            A = al_car(P),
            B = al_cdr(P),
            M1 = case al_truthy(xan_term_is_int_p(A, Terms)) of
                true -> al_put(M, A, true);
                false -> M
            end,
            M2 = case al_truthy(xan_term_is_int_p(B, Terms)) of
                true -> al_put(M1, B, true);
                false -> M1
            end,
            xan_s_add_tne_ints(al_cdr(HypsTne), Terms, M2)
    end.

%% Record integer-typed nodes present in the congruence adjacency graph as Nelson-Oppen relevant integer terms.
% -spec xan_s_add_adj_ints(xan_intlist(), #{integer() => any()}, xan_intuset()) -> xan_intuset().
xan_s_add_adj_ints(Ks, Terms, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            K = al_car(Ks),
            case al_truthy(xan_term_is_int_p(K, Terms)) of
                true -> xan_s_add_adj_ints(al_cdr(Ks), Terms, al_put(M, K, true));
                false -> xan_s_add_adj_ints(al_cdr(Ks), Terms, M)
            end
    end.

%% Collect the minimal set of integer term IDs shared across congruence buckets, disequalities, and EUF edges to avoid wasteful Nelson-Oppen probing.
% -spec xan_s_cc_relevant_ints(list(xan_intlist()), list({integer(), integer()}), #{integer() => any()}, #{integer() => any()}) -> xan_intlist().
xan_s_cc_relevant_ints(Buckets, HypsTne, Adj, Terms) ->
    M0 = xan_s_add_buckets_int_args(Buckets, Terms, #{}),
    M1 = xan_s_add_tne_ints(HypsTne, Terms, M0),
    M2 = case (al_len(Adj) =:= 0) of
        true -> M1;
        false -> xan_s_add_adj_ints(maps:keys(Adj), Terms, M1)
    end,
    maps:keys(M2).

%% Propagate LIA-proved equalities between CC-relevant int terms into CC (for congruence on app args!)
%% Returns (cons changed-p adj)
xan_s_cc_add_lia_eqs_inner(Id1, Rest, HypsLe, HypsTeq, AllTids, Terms, NlInfo, Adj, Chg) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(Chg, Adj);
        false ->
            Id2 = al_car(Rest),
            case al_null(xan_s_cc_find_proof(Adj, Id1, Id2)) of
                true ->
                    Clt = xan_s_prove_lia_only_ex(al_cons(xan_lin_lt(Id1, Id2), HypsLe), HypsTeq, AllTids, Terms, NlInfo),
                    case (Clt =:= nil orelse Clt =:= []) of
                        true -> xan_s_cc_add_lia_eqs_inner(Id1, al_cdr(Rest), HypsLe, HypsTeq, AllTids, Terms, NlInfo, Adj, Chg);
                        false ->
                            Cgt = xan_s_prove_lia_only_ex(al_cons(xan_lin_lt(Id2, Id1), HypsLe), HypsTeq, AllTids, Terms, NlInfo),
                            case (Cgt =:= nil orelse Cgt =:= []) of
                                true -> xan_s_cc_add_lia_eqs_inner(Id1, al_cdr(Rest), HypsLe, HypsTeq, AllTids, Terms, NlInfo, Adj, Chg);
                                false ->
                                    xan_s_cc_add_lia_eqs_inner(
                                        Id1,
                                        al_cdr(Rest),
                                        HypsLe,
                                        HypsTeq,
                                        AllTids,
                                        Terms,
                                        NlInfo,
                                        xan_s_adj_add(Adj, Id1, Id2, ['lia-eq', Clt, Cgt]),
                                        true
                                    )
                            end
                    end;
                false -> xan_s_cc_add_lia_eqs_inner(Id1, al_cdr(Rest), HypsLe, HypsTeq, AllTids, Terms, NlInfo, Adj, Chg)
            end
    end.

%% Probe pairs of relevant integer terms via LIA for implied equalities and add justified `'lia-eq` edges to the EUF graph.
xan_s_cc_add_lia_eqs_loop(Tids, AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj, Chg) ->
    case ((Tids =:= nil orelse Tids =:= []) orelse al_null(al_cdr(Tids))) of
        true -> al_cons(Chg, Adj);
        false ->
            R = xan_s_cc_add_lia_eqs_inner(
                al_car(Tids),
                al_cdr(Tids),
                HypsLe,
                HypsTeq,
                AllTids,
                Terms,
                NlInfo,
                Adj,
                Chg
            ),
            xan_s_cc_add_lia_eqs_loop(
                al_cdr(Tids),
                AllTids,
                HypsLe,
                HypsTeq,
                Terms,
                NlInfo,
                al_cdr(R),
                al_car(R)
            )
    end.

%% MANDATORY KERNEL-GATED REFUTATION ENTRYPOINT
%% Returns (cons 'ok cert) | (cons 'kernel-err msg) | (cons 'unproved nil)
xan_prove_refutation_core(HypsLe, HypsTeq, HypsTne, NextId, Terms) ->
    AllTids = xan_s_collect_tids_loop(NextId, nil),
    NlInfo = xan_s_classify_nl(AllTids, Terms),
    Buckets = xan_s_cc_build_buckets(AllTids, Terms),
    Adj0 = xan_s_cc_init_hyps(HypsTeq, #{}),
    Adj1 = xan_s_cc_add_struct_projs(AllTids, Terms, Adj0),
    Adj2 = xan_s_cc_add_vec_axioms(AllTids, AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj1),
    Adj3 = xan_s_cc_saturate_buckets(Buckets, Terms, Adj2, 5),
    CcHit = case xan_s_cc_check_tne(HypsTne, Adj3) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xan_s_cc_check_disjoint(AllTids, Terms, Adj3)
    end,
    case (not (CcHit =:= nil orelse CcHit =:= [])) of
        true ->
            case al_truthy(xan_k_check_refutation(HypsLe, HypsTeq, HypsTne, Terms, CcHit, 0)) of
                true -> al_cons(ok, CcHit);
                false -> al_cons('kernel-err', "Internal kernel rejection on CC certificate")
            end;
        false ->
            CcEqs = xan_s_cc_collect_int_eqs(AllTids, Terms, Adj3, nil),
            LiaCert = xan_s_refute_lia_ex(HypsLe, HypsTeq, AllTids, Terms, CcEqs, NlInfo, 0),
            case (not (LiaCert =:= nil orelse LiaCert =:= [])) of
                true ->
                    case al_truthy(xan_k_check_refutation(HypsLe, HypsTeq, HypsTne, Terms, LiaCert, 0)) of
                        true -> al_cons(ok, LiaCert);
                        false -> al_cons('kernel-err', "Internal kernel rejection on LIA certificate")
                    end;
                false ->
                    CcInts = case (NextId > 48) of
                        true -> nil;
                        false -> xan_s_cc_relevant_ints(Buckets, HypsTne, Adj3, Terms)
                    end,
                    case ((CcInts =:= nil orelse CcInts =:= []) orelse al_null(al_cdr(CcInts))) of
                        true -> [unproved];
                        false ->
                            NoR = xan_s_cc_add_lia_eqs_loop(CcInts, AllTids, HypsLe, HypsTeq, Terms, NlInfo, Adj3, nil),
                            case al_null(al_car(NoR)) of
                                true -> [unproved];
                                false ->
                                    Adj4 = al_cdr(NoR),
                                    Adj5 = xan_s_cc_saturate_buckets(Buckets, Terms, Adj4, 4),
                                    CcHit2 = case xan_s_cc_check_tne(HypsTne, Adj5) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xan_s_cc_check_disjoint(AllTids, Terms, Adj5)
                                    end,
                                    case (not (CcHit2 =:= nil orelse CcHit2 =:= [])) of
                                        true ->
                                            case al_truthy(xan_k_check_refutation(HypsLe, HypsTeq, HypsTne, Terms, CcHit2, 0)) of
                                                true -> al_cons(ok, CcHit2);
                                                false -> al_cons('kernel-err', "Internal kernel rejection on NO-CC certificate")
                                            end;
                                        false ->
                                            CcEqs2 = xan_s_cc_collect_int_eqs(AllTids, Terms, Adj5, nil),
                                            LiaCert2 = case (CcEqs2 =:= nil orelse CcEqs2 =:= []) of
                                                true -> nil;
                                                false -> xan_s_refute_lia_ex(HypsLe, HypsTeq, AllTids, Terms, CcEqs2, NlInfo, 0)
                                            end,
                                            case (LiaCert2 =:= nil orelse LiaCert2 =:= []) of
                                                true -> [unproved];
                                                false -> case al_truthy(xan_k_check_refutation(HypsLe, HypsTeq, HypsTne, Terms, LiaCert2, 0)) of
                                                    true -> al_cons(ok, LiaCert2);
                                                    false -> al_cons('kernel-err', "Internal kernel rejection on NO-LIA certificate")
                                                end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Run the refutation prover in a scratch arena, avoiding graph construction for a direct CG contradiction.
xan_prove_refutation(HypsLe, HypsTeq, HypsTne, NextId, Terms) ->
    % with-arena
    Cert = xan_s_quick_cg(HypsLe),
    case (Cert =:= nil orelse Cert =:= []) of
        true -> xan_prove_refutation_core(HypsLe, HypsTeq, HypsTne, NextId, Terms);
        false -> case al_truthy(xan_k_check_refutation(HypsLe, HypsTeq, HypsTne, Terms, Cert, 0)) of
            true -> al_cons(ok, Cert);
            false -> al_cons('kernel-err', "Internal kernel rejection on direct CG certificate")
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

