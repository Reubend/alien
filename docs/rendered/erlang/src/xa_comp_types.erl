% [Alien pure view (erlang) | 189 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_typ_mk_zeros/2, xa_typ_last_expr/1, xa_typ_join2/2, xa_typ_num_base_mono_p/1, xa_typ_num_res_mono/2, xa_typ_int_lit_type/1, xa_typ_quote_type/1, xa_typ_f64_push_tests/3, xa_typ_scalar_pred_target/1, xa_typ_f64_test_vars/5, xa_typ_pred_refine_one/2, xa_typ_pred_refine_nt/2, xa_typ_f64_refine/2, xa_struct_match_test_pair/1, xa_typ_struct_match_always_true_p/3, xa_typ_f64_test_env/4, xa_typ_env_get/2, xa_typ_env_bind_params/3, xa_gtyp_f64_refine/3, xa_gtyp_struct_match_always_true_p/4, xa_gtyp_f64_test_env/5, xa_typ_env_shadow/2, xa_typ_scan_mset_loop/2, xa_typ_cond_catch_all_p/3, xa_typ_never_nil_p/1, xa_typ_never_nil_all_p/1, xa_typ_cond_local_never_nil_p/4, xa_typ_cond_exprs/5, xa_typ_case_exprs/3, xa_typ_st_field/3, xa_typ_vec_struct_spec/3, xa_typ_vec_adt_spec/3, xa_typ_nullary_adt_literal/3, xa_typ_vec_chk_step/7, xa_typ_eval_vec/5, xa_typ_stypes_rec/2, xa_typ_vecset_struct/6, xa_typ_body_is_raw_i64_ref_p/1, xa_typ_body_is_raw_i64_ctor_p/1, xa_typ_stypes_has_ri64_ref_p/3, xa_typ_stypes_has_ri64_ctor_p/3, xa_typ_fn_is_raw_i64_p/3, xa_typ_st_field_for/3, xa_typ_eval_fn_ret/3, xa_typ_eval_call/5, xa_typ_ann_num_name/2, xa_typ_ann_widen/2, xa_typ_eval_let/5, xa_typ_eval_mty_marker/4, xa_typ_mfld_call/2, xa_typ_mfld_hint/3, xa_typ_eval/4, xa_typ_cont/3, xa_typ_infer_val/3, xa_typ_merge_fp_flags/3, xa_typ_has_one_p/1, xa_typ_enrich_ptypes/3, xa_typ_flags_to_ptypes/2, xa_typ_sync_fix_loop/4, xa_typ_build_msets/3, xa_typ_infer_round/5, xa_typ_builtin_vec3_arg/3, xa_strbuf_update_p/2, xa_typ_builtin_arg_type/3, xa_typ_chk_push_seq/4, xa_typ_chk_let_bnds/5, xa_typ_chk_letstar_bnds/4, xa_typ_chk_test_only/4, xa_typ_chk_cond_cls/6, xa_typ_chk_case_cls/5, xa_typ_chk_push_all0/3, xa_typ_opt_defer_p/3, xa_typ_opt_like_p/1, xa_typ_chk_fn_args/5, xa_typ_non_num_p/1, xa_typ_non_num_all_p/1, xa_typ_non_pair_p/1, xa_typ_non_pair_all_p/1, xa_typ_unwrap_opt_str/1, xa_typ_null_else_env/3, xa_typ_pairp_env_loop/3, xa_typ_chk_bi_args/6, xa_typ_chk_ret/4, xa_typ_chk_call/7, xa_typ_chk_setq/5, xa_typ_chk_short_circuit/5, xa_typ_chk_loop/2, xa_gtyp_norm_base/1, xa_gtyp_int_lit_type/1, xa_gtyp_mk_opt_k/2, xa_gtyp_mk_opt/1, xa_gtyp_or_member_p/2, xa_gtyp_or_add/2, xa_gtyp_or_add_list/2, xa_gtyp_mk_or_fin_k/3, xa_gtyp_mk_or_fin/2, xa_gtyp_or_lim/0, xa_gtyp_or_budget_err/1, xa_gtyp_mk_or_k_in/3, xa_gtyp_mk_or_in/2, xa_gtyp_mk_or_k/2, xa_gtyp_mk_or/1, xa_gtyp_or_nil_ok_p/1, xa_gtyp_or_non_vec_p/1, xa_gtyp_no_len_p/1, xa_gtyp_or_non_len_p/1, xa_gtyp_or_non_idx_p/1, xa_gtyp_or_p/1, xa_gtyp_mk_fn/3, xa_gtyp_fn_eff/1, xa_gtyp_fmt_eff_items/3, xa_gtyp_fmt_eff_join/2, xa_gtyp_fmt_eff/1, xa_gtyp_eff_term/2, xa_gtyp_eff_var_mem_p/2, xa_gtyp_eff_add_uniq/2, xa_gtyp_subst_eff/2, xa_gtyp_subst_eff_loop/4, xa_gtyp_chk_eff_var_name/1, xa_gtyp_chk_eff_var_names/1, xa_gtyp_kind_err/4, xa_gtyp_chk_targ_kinds/3, xa_gtyp_sym_type/2, xa_gtyp_raw_eval/4, xa_gtyp_raw_cont/4, xa_gtyp_skolem_tmap/2, xa_gtyp_tm_own_tmap/1, xa_gtyp_raw_list/4, xa_gtyp_bind_tmap/3, xa_gtyp_fresh_tmap_loop/5, xa_gtyp_fresh_tmap_walk/7, xa_gtyp_lr_key/1, xa_gtyp_lr_plain/1, xa_gtyp_lr_get/2, xa_gtyp_lr_plain_list/2, xa_gtyp_lr_roots/1, xa_gtyp_fresh_lr_loop/5, xa_gtyp_lr_push/3, xa_gtyp_gen_app_tm/2, xa_gtyp_lr_push_targs/5, xa_gtyp_tparam_role/3, xa_gtyp_tm_role_items/1, xa_gtyp_trole_key/2, xa_gtyp_trole_loop/6, xa_gtyp_trole_targs/10, xa_gtyp_lr_slot_p/2, xa_gtyp_lr_term/2, xa_gtyp_variant_bottom/3, xa_gtyp_variant_tmap/3, xa_gtyp_fresh_from_list/3, xa_gtyp_uvs_from_tmap/3, xa_gtyp_uv_key/1, xa_gtyp_deref_raw/2, xa_gtyp_deref/2, xa_gtyp_size_lim/0, xa_gtyp_size_chk_in/3, xa_gtyp_size_chk/2, xa_gtyp_work_lim/1, xa_gtyp_size_n/4, xa_gtyp_make_state/9, xa_gtyp_charge/3, xa_gtyp_resolve_eval/3, xa_gtyp_resolve_ev/4, xa_gtyp_resolve_cont/4, xa_gtyp_resolve_list/3, xa_gtyp_fmt_eval/3, xa_gtyp_fmt_eval_n/4, xa_gtyp_fmt_cont_n/4, xa_gtyp_occurs_p/3, xa_gtyp_occurs_n/4, xa_gtyp_push_pairs/3, xa_gtyp_gradual_compat_p/2, xa_gtyp_het_compat_str_p/2, xa_gtyp_het_compat_g_p/3, xa_gtyp_mk_het_list/2, xa_gtyp_mk_h/3, xa_gtyp_het_obl/1, xa_gtyp_het_obl_collect/3, xa_gtyp_het_obl_union/2, xa_gtyp_het_distinct/4, xa_gtyp_het_closed_p/3, xa_gtyp_het_list_elems_p/1, xa_gtyp_or_elem_type_p/2, xa_gtyp_het_or_elem_p/3, xa_gtyp_het_list_join/3, xa_gtyp_het_own_obl/2, xa_gtyp_het_elems/1, xa_gtyp_evars_subset_p/2, xa_gtyp_evars_has_euv_p/1]).

%% Builds a list of `n` `0` (`any`) gradual-type tags.
xa_typ_mk_zeros(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_typ_mk_zeros((N - 1), al_cons(0, Acc))
    end.

%% Returns the tail (result-producing) expression of a `progn`/`let`/clause body list.
xa_typ_last_expr(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> xa_typ_last_expr(al_cdr(Xs))
        end
    end.

%% Lattice join of two gradual types: ignores unreachable `"__err__"` branches and widens mismatches to `0` (`any`).
xa_typ_join2(Acc, Val) ->
    case (Val =:= "__err__") of
        true -> Acc;
        false -> case (Val =:= 0) of
            true -> 0;
            false -> case (Acc =:= nil orelse Acc =:= []) of
                true -> Val;
                false -> case (Acc =:= Val) of
                    true -> Acc;
                    false -> case (((Acc =:= 1) andalso (Val =:= "i64b")) orelse ((Acc =:= "i64b") andalso (Val =:= 1))) of
                        true -> 1;
                        false -> case (((Acc =:= "i64b") andalso (Val =:= "int")) orelse ((Acc =:= "int") andalso (Val =:= "i64b"))) of
                            true -> "int";
                            false -> 0
                        end
                    end
                end
            end
        end
    end.

%% Tests whether a mono-pass descriptor is one of the numeric scalars (`1` is `i64`, `"i64b"` is signed 64-bit literal).
xa_typ_num_base_mono_p(D) ->
    ((D =:= 1) orelse (D =:= "i64b") orelse (D =:= "int") orelse (D =:= "num") orelse (D =:= "f64")).

%% Mono-pass result type of a 2-argument `+`/`-`/`*`/`/`: keeps the legacy `f64 x f64 -> f64` and
%% `otherwise gradual` rules untouched, and adds the exact lattice once an `int` or `num` operand appears
%% (`i64 x int -> int`, `int x f64 -> num`, `num x anything-numeric -> num`), so an inexact result never
%% reaches an `i64`, `int` or `f64` slot unchecked.
xa_typ_num_res_mono(A, B) ->
    case ((A =:= "f64") andalso (B =:= "f64")) of
        true -> "f64";
        false -> case al_null(case al_truthy(xa_typ_num_base_mono_p(A)) of true -> xa_typ_num_base_mono_p(B); false -> nil end) of
            true -> 0;
            false -> case (al_null(xa_str_in(A, "int", "num")) andalso al_null(xa_str_in(B, "int", "num"))) of
                true -> 0;
                false -> case (((A =:= 1) orelse (A =:= "i64b") orelse (A =:= "int")) andalso
                    ((B =:= 1) orelse (B =:= "i64b") orelse (B =:= "int"))) of
                    true -> "int";
                    false -> "num"
                end
            end
        end
    end.

%% Mono descriptor of an integer literal in Pass A: a 61-bit fixnum is `i64` (`1`); a BigInt inside the signed
%% 64-bit range stays gradual (`0`) in Pass A so Pass B (`xa-gtyp-int-lit-type` -> `"i64b"`) enforces flow-sensitive
%% `(? i64)` narrowing, strict-mode non-numeric rejections, and nominal newtype isolation; anything wider is `int`.
xa_typ_int_lit_type(X) ->
    case al_truthy(xa_fixnum_fits(X)) of
        true -> 1;
        false -> case ((X >= -9223372036854775808) andalso (X =< 9223372036854775807)) of
            true -> 0;
            false -> "int"
        end
    end.

%% Mono-pass type of a `quote` literal: `nil`/`t`/`f64`/number/string/symbol/vec map to their scalar type, a pair
%% literal is `"pair"` (or `"vec"` when it is a `__xa_vec_lit` wrapper), and anything unexpected stays gradual (`0`).
xa_typ_quote_type(Qv) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> 0;
        false -> case (Qv =:= true) of
            true -> "bool";
            false -> case is_float(Qv) of
                true -> "f64";
                false -> case is_number(Qv) of
                    true -> xa_typ_int_lit_type(Qv);
                    false -> case is_list(Qv) of
                        true -> "str";
                        false -> case is_atom(Qv) of
                            true -> xa_sym_mk(al_str(Qv));
                            false -> case (is_list(Qv) andalso Qv =/= []) of
                                true -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_vec_lit")) of
                                    true -> "vec";
                                    false -> "pair"
                                end;
                                false -> case (is_tuple(Qv) andalso element(1, Qv) =:= al_vec) of
                                    true -> "vec";
                                    false -> 0
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Queues short-circuit operands that must have the selected truth value.
xa_typ_f64_push_tests(Tests, Truth, Stk) ->
    case (is_list(Tests) andalso Tests =/= []) of
        true -> xa_typ_f64_push_tests(al_cdr(Tests), Truth, al_cons(al_cons(al_car(Tests), Truth), Stk));
        false -> Stk
    end.

%% Names the scalar type a 1-argument numeric predicate proves about its argument, or `nil` for every other
%% builtin: `f64p` proves `f64`, `integerp` proves the exact `int`, and `fixnump` proves the 61-bit `i64`.
xa_typ_scalar_pred_target(Name) ->
    case (Name =:= "f64p") of
        true -> "f64";
        false -> case (Name =:= "integerp") of
            true -> "int";
            false -> case (Name =:= "fixnump") of
                true -> "i64";
                false -> nil
            end
        end
    end.

%% Collects `(local . proved-scalar-type)` facts from unshadowed `f64p` / `integerp` / `fixnump` calls along a test path.
xa_typ_f64_test_vars(Stk, Env, Funs, Mset, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Test = al_car(al_car(Stk)),
            Truth = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case ((is_list(Test) andalso Test =/= []) andalso is_atom(al_car(Test))) of
                true ->
                    Hn = al_str(al_car(Test)),
                    C0 = case (al_len(Hn) > 0) of
                        true -> al_at(Hn, 0);
                        false -> 0
                    end,
                    Args = al_cdr(Test),
                    case ((al_truthy(Truth) andalso (C0 =:= 97) andalso (Hn =:= "and")) orelse
                        ((Truth =:= nil orelse Truth =:= []) andalso (C0 =:= 111) andalso (Hn =:= "or"))) of
                        true -> xa_typ_f64_test_vars(xa_typ_f64_push_tests(Args, Truth, Rem), Env, Funs, Mset, Acc);
                        false -> case (((C0 =:= 101) orelse (C0 =:= 95)) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            al_null(al_cdr(al_cdr(Args)))) of
                            true -> Eqf = xa_sym_mono_eq_fact(Hn, Args, Env, Funs, Mset, Truth),
                            xa_typ_f64_test_vars(
                                Rem,
                                Env,
                                Funs,
                                Mset,
                                case (Eqf =:= nil orelse Eqf =:= []) of
                                    true -> Acc;
                                    false -> al_cons(Eqf, Acc)
                                end
                            );
                            false -> case ((is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args)) andalso
                                ((C0 =:= 110) orelse (C0 =:= 102) orelse (C0 =:= 105) orelse (C0 =:= 95))) of
                                true -> IsAl = case (C0 =:= 95) of true -> xa_bi_alias_p(Hn); false -> nil end,
                                Name = case al_truthy(IsAl) of
                                    true -> xa_bi_name(Hn);
                                    false -> Hn
                                end,
                                Isnot = (Name =:= "not"),
                                Tgt = case is_atom(al_car(Args)) of
                                    true -> xa_typ_scalar_pred_fact(Name, Truth);
                                    false -> nil
                                end,
                                case (not (al_truthy(Isnot) orelse al_truthy(Tgt))) of
                                    true -> xa_typ_f64_test_vars(Rem, Env, Funs, Mset, Acc);
                                    false -> case ((not al_truthy(IsAl)) andalso
                                        (al_truthy(xa_sb_has_p(Hn, Env)) orelse al_truthy(xa_sb_has_p(Hn, Funs)))) of
                                        true -> xa_typ_f64_test_vars(Rem, Env, Funs, Mset, Acc);
                                        false -> case al_truthy(Isnot) of
                                            true -> xa_typ_f64_test_vars(
                                                al_cons(al_cons(al_car(Args), (Truth =:= nil orelse Truth =:= [])), Rem),
                                                Env,
                                                Funs,
                                                Mset,
                                                Acc
                                            );
                                            false -> Vn = al_str(al_car(Args)),
                                            xa_typ_f64_test_vars(
                                                Rem,
                                                Env,
                                                Funs,
                                                Mset,
                                                case (al_truthy(xa_sb_has_p(Vn, Env)) andalso al_null(xa_sb_has_p(Vn, Mset))) of
                                                    true -> al_cons(al_cons(Vn, Tgt), Acc);
                                                    false -> Acc
                                                end
                                            )
                                        end
                                    end
                                end;
                                false -> xa_typ_f64_test_vars(Rem, Env, Funs, Mset, Acc)
                            end
                        end
                    end;
                false -> xa_typ_f64_test_vars(Rem, Env, Funs, Mset, Acc)
            end
    end.

%% Refined mono descriptor a local of current type `tp` takes once a scalar predicate proving `tgt` holds,
%% or `'dead` when no value of `tp` can satisfy the predicate (making the branch unreachable). `fixnump` and
%% `integerp` accept every exact-integer, `num` or gradual type, nullable or not, keeping `i64` (also from `opt:i64`).
%% A compound `(or ...)` / `(opt ...)` descriptor is refined, never killed: `(or int str)` under `integerp`
%% narrows to its integer member exactly as `(or f64 str)` under `f64p` narrows to `f64`. A newtype is read through
%% its erased base (`xa-typ-pred-refine-nt`).
xa_typ_pred_refine_one(Tp, Tgt) ->
    case (al_truthy(xa_sym_lit_p(Tgt)) orelse
        ((is_list(Tgt) andalso Tgt =/= []) andalso (al_car(Tgt) =:= 'sym-not'))) of
        true -> xa_sym_mono_refine(Tp, Tgt);
        false -> case al_truthy(xa_nt_code_p(Tp)) of
            true -> xa_typ_pred_refine_nt(Tp, Tgt);
            false -> case (al_truthy(xa_typ_is_opt_p(Tp)) andalso al_truthy(xa_nt_code_p(xa_typ_opt_inner(Tp)))) of
                true -> xa_typ_pred_refine_nt(xa_typ_opt_inner(Tp), Tgt);
                false -> case (Tgt =:= "f64") of
                    true -> case ((Tp =:= 1) orelse
                        (is_list(Tp) andalso
                            (not al_truthy(xa_str_in(Tp, "f64", "opt:f64", "float", "any", "__err__", "num", "opt:num"))))) of
                        true -> dead;
                        false -> "f64"
                    end;
                    false -> case (Tgt =:= "int") of
                        true -> case ((Tp =:= 1) orelse (Tp =:= "opt:i64")) of
                            true -> 1;
                            false -> case ((Tp =:= nil orelse Tp =:= []) orelse (Tp =:= 0)) of
                                true -> "int";
                                false -> case al_null(is_list(Tp)) of
                                    true -> "int";
                                    false -> case al_truthy(xa_str_in(Tp, "int", "num", "opt:int", "opt:num", "any", "__err__")) of
                                        true -> "int";
                                        false -> dead
                                    end
                                end
                            end
                        end;
                        false -> case ((Tp =:= 1) orelse (Tp =:= "opt:i64")) of
                            true -> 1;
                            false -> case ((Tp =:= nil orelse Tp =:= []) orelse (Tp =:= 0)) of
                                true -> 1;
                                false -> case al_null(is_list(Tp)) of
                                    true -> 1;
                                    false -> case al_truthy(xa_str_in(Tp, "int", "num", "opt:int", "opt:num", "any", "__err__")) of
                                        true -> 1;
                                        false -> dead
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Refined mono descriptor of a newtype local (nominal code `c`, a nullable one without its `opt:`) once a scalar
%% predicate proving `tgt` holds: the newtype is erased to its base, so `(fixnump uid)` holds for every `UserId`. It
%% stays itself (never the bare scalar, which would drop its identity) when its representation class
%% (`xa-nt-code-cls`: `f` for `f64`, `i` for `i64`, `o` for any other base) may pass the test, and the path is dead
%% only when the class cannot.
xa_typ_pred_refine_nt(C, Tgt) ->
    Cls = xa_nt_code_cls(C),
    case (Cls =:= "o") of
        true -> C;
        false -> case (Tgt =:= "f64") of
            true -> case (Cls =:= "f") of
                true -> C;
                false -> dead
            end;
            false -> case (Cls =:= "i") of
                true -> C;
                false -> dead
            end
        end
    end.

%% Refines immutable locals through `(local . proved-type)` facts and returns nil when one of them makes the
%% path unreachable.
xa_typ_f64_refine(Vars, Env) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(true, Env);
        false ->
            Vn = al_car(al_car(Vars)),
            Tgt = al_cdr(al_car(Vars)),
            Nt = xa_typ_pred_refine_fact(xa_sb_get_val(Vn, Env), Tgt),
            case (Nt =:= dead) of
                true -> nil;
                false -> xa_typ_f64_refine(al_cdr(Vars), xa_avl_put(Vn, Nt, Env))
            end
    end.

%% Extracts `(vnm . struct-name)` from a `match`-generated boxed or raw struct predicate expression, or `nil`.
xa_struct_match_test_pair(Test) ->
    case ((is_list(Test) andalso Test =/= []) andalso
        is_atom(al_car(Test)) andalso
        ((al_str(al_car(Test)) =:= "__xa_raw_f64_struct_p") orelse
            (al_str(al_car(Test)) =:= "__xa_raw_i64_struct_p")) andalso
        (xa_list_len(al_cdr(Test)) =:= 3) andalso
        is_atom(al_nth(1, Test))) of
        true -> Qtag = al_nth(3, Test),
        case ((is_list(Qtag) andalso Qtag =/= []) andalso
            (al_car(Qtag) =:= quote) andalso
            al_pairp(al_cdr(Qtag)) andalso
            is_atom(al_nth(1, Qtag))) of
            true ->
                Qs = al_str(al_nth(1, Qtag)),
                case ((al_len(Qs) >= 10) andalso (al_sub(Qs, 0, 9) =:= "__struct_")) of
                    true -> al_cons(al_str(al_nth(1, Test)), al_sub(Qs, 9, al_len(Qs)));
                    false -> nil
                end;
            false -> nil
        end;
        false -> case ((is_list(Test) andalso Test =/= []) andalso
            is_atom(al_car(Test)) andalso
            (al_str(al_car(Test)) =:= "and") andalso
            (xa_list_len(al_cdr(Test)) =:= 2)) of
            true -> P1 = al_nth(1, Test),
            P2 = al_nth(2, Test),
            case ((is_list(P1) andalso P1 =/= []) andalso
                is_atom(al_car(P1)) andalso
                ((al_str(al_car(P1)) =:= "__xa_plain_vec_p") orelse (al_str(al_car(P1)) =:= "__xa_b_vecp")) andalso
                (xa_list_len(al_cdr(P1)) =:= 1) andalso
                is_atom(al_nth(1, P1)) andalso
                (is_list(P2) andalso P2 =/= []) andalso
                is_atom(al_car(P2)) andalso
                (al_str(al_car(P2)) =:= "and") andalso
                (xa_list_len(al_cdr(P2)) =:= 2)) of
                true ->
                    P2b = al_nth(2, P2),
                    case ((is_list(P2b) andalso P2b =/= []) andalso
                        is_atom(al_car(P2b)) andalso
                        (al_str(al_car(P2b)) =:= "__xa_b_eq") andalso
                        (xa_list_len(al_cdr(P2b)) =:= 2)) of
                        true ->
                            Qtag_1 = al_nth(2, P2b),
                            case ((is_list(Qtag_1) andalso Qtag_1 =/= []) andalso
                                (al_car(Qtag_1) =:= quote) andalso
                                al_pairp(al_cdr(Qtag_1)) andalso
                                is_atom(al_nth(1, Qtag_1))) of
                                true ->
                                    Qs_1 = al_str(al_nth(1, Qtag_1)),
                                    case ((al_len(Qs_1) >= 10) andalso (al_sub(Qs_1, 0, 9) =:= "__struct_")) of
                                        true -> al_cons(al_str(al_nth(1, P1)), al_sub(Qs_1, 9, al_len(Qs_1)));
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

%% Tests whether a `match`-generated struct predicate is statically guaranteed true in mono env `env`.
xa_typ_struct_match_always_true_p(Test, Env, State) ->
    Pr = xa_struct_match_test_pair(Test),
    case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false ->
            Vnm = al_car(Pr),
            Sn = al_cdr(Pr),
            Hit = case al_truthy(xa_sb_has_p(Vnm, al_nth(3, State))) of
                true -> nil;
                false -> xa_avl_get(Vnm, Env)
            end,
            ((not (Hit =:= nil orelse Hit =:= [])) andalso (al_cdr(Hit) =:= ("struct:" ++ Sn)))
    end.

%% Applies float facts to the selected branch of a test, pruning unreachable `else` branches of `match` struct checks.
xa_typ_f64_test_env(Test, Truth, Env, State) ->
    case ((Truth =:= nil orelse Truth =:= []) andalso
        al_truthy(xa_typ_struct_match_always_true_p(Test, Env, State))) of
        true -> nil;
        false ->
            xa_typ_f64_refine(
                xa_typ_f64_test_vars([al_cons(Test, Truth)], Env, al_nth(5, State), al_nth(3, State), nil),
                Env
            )
    end.

%% Looks up a variable's gradual type in the local type environment, defaulting to `0` (`any`).
xa_typ_env_get(Nm, Env) ->
    Hit = xa_avl_get(Nm, Env),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> 0;
        false -> al_cdr(Hit)
    end.

%% Binds formal parameters to their declared gradual types in the local type environment (shadowing extras to `0`).
xa_typ_env_bind_params(Params, Ptypes, Env) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Env;
        false -> case (Ptypes =:= nil orelse Ptypes =:= []) of
            true -> xa_typ_env_shadow(Params, Env);
            false -> xa_typ_env_bind_params(
                al_cdr(Params),
                al_cdr(Ptypes),
                xa_avl_put(al_str(al_car(Params)), al_car(Ptypes), Env)
            )
        end
    end.

%% Refines dynamic locals through held-`f64p` facts as `xa-gtyp-f64p-kind` classifies them, returning nil only when
%% one makes the path unreachable; every other numeric fact is left to `xa-gtyp-narrow-pred-num`.
xa_gtyp_f64_refine(Vars, Env, Subst) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(true, Env);
        false ->
            Vn = al_car(al_car(Vars)),
            K = case (al_cdr(al_car(Vars)) =:= "f64") of
                true -> xa_gtyp_f64p_kind(xa_sb_get_val(Vn, al_car(Env)), Subst);
                false -> keep
            end,
            case (K =:= dead) of
                true -> nil;
                false -> case (K =:= f64) of
                    true -> xa_gtyp_f64_refine(al_cdr(Vars), xa_gtyp_env_put(Vn, "f64", Env), Subst);
                    false -> xa_gtyp_f64_refine(al_cdr(Vars), Env, Subst)
                end
            end
    end.

%% Tests whether a `match`-generated boxed or raw struct predicate is statically guaranteed true because `v` already holds non-nullable `struct:<name>`.
xa_gtyp_struct_match_always_true_p(Test, Env, State, Subst) ->
    Pr = xa_struct_match_test_pair(Test),
    case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false ->
            Vnm = al_car(Pr),
            Sn = al_cdr(Pr),
            Hit = case al_truthy(xa_sb_has_p(Vnm, al_at(State, 4))) of
                true -> nil;
                false -> xa_avl_get(Vnm, al_car(Env))
            end,
            Cur = case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> xa_gtyp_deref(al_cdr(Hit), Subst)
            end,
            ((Cur =:= ("struct:" ++ Sn)) orelse
                ((is_list(Cur) andalso Cur =/= []) andalso
                    (al_car(Cur) =:= "g") andalso
                    (al_nth(1, Cur) =:= Sn)))
    end.

%% Applies float facts after resolving any substitutions already established by the test, and prunes
%% unreachable `else` branches of `match`-generated struct checks when the scrutinee already has that struct type.
xa_gtyp_f64_test_env(Test, Truth, Env, State, Subst) ->
    case ((Truth =:= nil orelse Truth =:= []) andalso
        al_truthy(xa_gtyp_struct_match_always_true_p(Test, Env, State, Subst))) of
        true -> nil;
        false ->
            xa_gtyp_f64_refine(
                xa_typ_f64_test_vars([al_cons(Test, Truth)], al_car(Env), al_at(State, 1), al_at(State, 4), nil),
                Env,
                Subst
            )
    end.

%% Shadows a list of newly bound variable names (bare or typed pairs) to `0` (`any`) in the gradual type environment.
xa_typ_env_shadow(Syms, Env) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Env;
        false ->
            Nm = xa_chk_binder_name(al_car(Syms)),
            xa_typ_env_shadow(
                al_cdr(Syms),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Env;
                    false -> xa_avl_put(al_str(Nm), 0, Env)
                end
            )
    end.

%% Explicit-stack scan collecting `__xa_setq`-mutated variable names so the type inferencer widens them to `0` (`any`).
xa_typ_scan_mset_loop(Stk, Mset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Mset;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_typ_scan_mset_loop(Rem, Mset);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_typ_scan_mset_loop(xa_rev_prepend(Expr, Rem), Mset);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_typ_scan_mset_loop(Rem, Mset);
                                false -> case (Hn =:= "__xa_setq") of
                                    true -> Nmset = case ((is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
                                        true -> xa_avl_put(al_str(al_car(Args)), true, Mset);
                                        false -> Mset
                                    end,
                                    xa_typ_scan_mset_loop(
                                        case al_pairp(al_cdr(Args)) of
                                            true -> al_cons(al_nth(1, Args), Rem);
                                            false -> Rem
                                        end,
                                        Nmset
                                    );
                                    false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                        true -> xa_typ_scan_mset_loop(xa_rev_prepend(al_cdr(Args), xa_push_mc_rhss(al_car(Args), Rem)), Mset);
                                        false -> case (Hn =:= "mv-let") of
                                            true -> xa_typ_scan_mset_loop(xa_rev_prepend(al_cdr(Args), Rem), Mset);
                                            false -> case (Hn =:= "lambda") of
                                                true -> xa_typ_scan_mset_loop(xa_rev_prepend(al_nth(4, xa_parse_lambda_hdr(Args)), Rem), Mset);
                                                false -> case (Hn =:= "case") of
                                                    true -> xa_typ_scan_mset_loop(al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)), Mset);
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_typ_scan_mset_loop(xa_leaf_cond_push(Args, Rem), Mset);
                                                        false -> xa_typ_scan_mset_loop(xa_rev_prepend(Args, Rem), Mset)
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

%% Recognizes a `cond` catch-all that codegen also treats as unconditional: `t` unless a local `t` is in scope, or
%% `else`/`otherwise` unless bound as a local or a module function (the `xa-air-l-kw-free-p` rule).
xa_typ_cond_catch_all_p(Test, Lex, Funs) ->
    case ((Test =:= nil orelse Test =:= []) orelse al_null(is_atom(Test))) of
        true -> nil;
        false -> case (Test =:= true) of
            true -> al_null(xa_avl_get("t", Lex));
            false -> Nm = al_str(Test),
            (((Nm =:= "else") orelse (Nm =:= "otherwise")) andalso
                al_null(xa_avl_get(Nm, Lex)) andalso
                al_null(xa_sb_has_p(Nm, Funs)))
        end
    end.

%% Tests whether a mono gradual type never holds `nil` at runtime (fixnum, `f64`, string, symbol, slice, pid, packed
%% vector, `vec`, `pvec`, `map`, `pair`, function, future, tuple or struct/ADT); `any`, `bool`, `list` and `opt:*` may.
xa_typ_never_nil_p(Tp) ->
    case (Tp =:= 1) of
        true -> true;
        false -> case al_truthy(xa_norm_or_desc_p(Tp)) of
            true -> xa_typ_never_nil_all_p(al_cdr(Tp));
            false -> case al_null(is_list(Tp)) of
                true -> nil;
                false -> case (al_truthy(xa_typ_is_struct_p(Tp)) orelse
                    al_truthy(xa_typ_is_tup_p(Tp)) orelse
                    al_truthy(xa_typ_is_vecn_p(Tp)) orelse
                    al_truthy(xa_sym_lit_p(Tp))) of
                    true -> true;
                    false -> xa_str_in(
                        Tp,
                        "f64",
                        "str",
                        "sym",
                        "slice",
                        "strbuf",
                        "ext-bytes",
                        "mut-bytes",
                        "pid",
                        "vec",
                        "pvec",
                        "map",
                        "pair",
                        "fn",
                        "future",
                        "i64-vec",
                        "f64-vec",
                        "f32-vec",
                        "i32-vec",
                        "u8-vec"
                    )
                end
            end
        end
    end.

%% Tests whether every member of a closed-union descriptor never holds `nil` at runtime.
xa_typ_never_nil_all_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(xa_typ_never_nil_p(al_car(Ms))) of
            true -> xa_typ_never_nil_all_p(al_cdr(Ms));
            false -> nil
        end
    end.

%% Recognizes a `cond` test naming an unmutated local whose mono type never holds `nil`, so the clause always runs;
%% with `defer` (checking only) an `opt:*` local also qualifies under `?has_gen`, as `xa-gtyp-check-mod` then checks
%% its flow-narrowed fallthrough precisely.
xa_typ_cond_local_never_nil_p(Test, Env, State, Defer) ->
    case ((Test =:= nil orelse Test =:= []) orelse al_null(is_atom(Test))) of
        true -> nil;
        false ->
            Nm = al_str(Test),
            Hit = xa_avl_get(Nm, Env),
            Stypes = al_nth(2, State),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    case al_null(xa_sb_has_p(Nm, al_nth(3, State))) of
                        true ->
                            case xa_typ_never_nil_p(al_cdr(Hit)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(Defer) of
                                        true ->
                                            case al_truthy(xa_typ_is_opt_p(al_cdr(Hit))) of
                                                true ->
                                                    case (not (Stypes =:= nil orelse Stypes =:= [])) of
                                                        true ->
                                                            xa_sb_has_p(" ?has_gen", Stypes);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Collects reachable `cond` arm tails when no path can fall through the last clause: a catch-all ends the scan, while
%% a never-`nil` local test (`exh`) closes the fallthrough and later arms still join.
xa_typ_cond_exprs(Cls, Env, State, Acc, Exh) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case al_truthy(Exh) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Test = al_car(Cl),
                    Branch = xa_typ_f64_test_env(Test, true, Env, State),
                    Next = xa_typ_f64_test_env(Test, nil, Env, State),
                    Nacc = case al_truthy(Branch) of
                        true -> al_cons(al_cons(xa_typ_last_expr(al_cdr(Cl)), al_cdr(Branch)), Acc);
                        false -> Acc
                    end,
                    case ((Next =:= nil orelse Next =:= []) orelse
                        al_truthy(xa_typ_cond_catch_all_p(Test, Env, al_nth(5, State)))) of
                        true -> lists:reverse(Nacc);
                        false ->
                            xa_typ_cond_exprs(
                                al_cdr(Cls),
                                al_cdr(Next),
                                State,
                                Nacc,
                                case Exh of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_typ_cond_local_never_nil_p(Test, Env, State, nil)
                                end
                            )
                    end
            end
    end.

%% Extracts tail expressions of all `case` branches when an `else`/`t` default arm is present.
xa_typ_case_exprs(Cls, Hasdef, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case al_truthy(Hasdef) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Isdef = case Hasdef of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_case_is_def_head_p(al_car(Cl))
                    end,
                    xa_typ_case_exprs(al_cdr(Cls), Isdef, al_cons(xa_typ_last_expr(al_cdr(Cl)), Acc))
            end
    end.

%% Looks up a struct's 1-based field type directly in the `stypes` table, defaulting to `0`.
xa_typ_st_field(Sname, Idx, Stypes) ->
    case (Stypes =:= nil orelse Stypes =:= []) of
        true -> 0;
        false ->
            Rec = xa_sb_get_val(Sname, Stypes),
            case (Rec =:= nil orelse Rec =:= []) of
                true -> 0;
                false -> case ((Idx < 1) orelse (Idx > al_car(Rec))) of
                    true -> 0;
                    false -> al_nth((Idx - 1), al_cdr(Rec))
                end
            end
    end.

%% Checks whether `(quote __struct_<name>)` names a declared struct matching `hn`'s layout (`vec` vs raw f64/i64),
%% returning `(list st ftypes)` or `nil`.
xa_typ_vec_struct_spec(Hn, Args, Stypes) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_car(Args)) andalso
        is_atom(al_car(al_car(Args))) andalso
        (al_str(al_car(al_car(Args))) =:= "quote") andalso
        al_pairp(al_cdr(al_car(Args))) andalso
        al_null(al_cdr(al_cdr(al_car(Args)))) andalso
        is_atom(al_nth(1, al_car(Args)))) of
        true ->
            Qs = string:lowercase(al_str(al_nth(1, al_car(Args)))),
            case (Qs =:= "__pvec") of
                true -> case ((Hn =:= "vec") andalso (xa_list_len(Args) =:= 5)) of
                    true -> ["pvec", [0, 0, 0, 0]];
                    false -> nil
                end;
                false -> case ((al_len(Qs) >= 10) andalso (al_sub(Qs, 0, 9) =:= "__struct_")) of
                    true -> St = ("struct:" ++ al_sub(Qs, 9, al_len(Qs))),
                    Rec = xa_sb_get_val(St, Stypes),
                    case ((not (Rec =:= nil orelse Rec =:= [])) andalso
                        (al_car(Rec) >= 0) andalso
                        (xa_list_len(al_cdr(Args)) =:= al_car(Rec))) of
                        true ->
                            Ftypes = al_cdr(Rec),
                            Isgen = xa_typ_stypes_generic_p(St, Stypes),
                            Israwf64 = case (Isgen =:= nil orelse Isgen =:= []) of
                                true ->
                                    xa_typ_all_f64_fields_p(Ftypes);
                                false -> nil
                            end,
                            Israwi64 = case (Israwf64 =:= nil orelse Israwf64 =:= []) of
                                true ->
                                    case (Isgen =:= nil orelse Isgen =:= []) of
                                        true ->
                                            xa_typ_all_i64_fields_p(Ftypes);
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Repok = case (Hn =:= "vec") of
                                true -> ((Israwf64 =:= nil orelse Israwf64 =:= []) andalso (Israwi64 =:= nil orelse Israwi64 =:= []));
                                false -> case (Hn =:= "__xa_raw_f64_struct") of
                                    true -> Israwf64;
                                    false -> Israwi64
                                end
                            end,
                            case al_truthy(Repok) of
                                true -> [St, Ftypes];
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Checks whether `(vec <tagk> ...)` names a declared ADT variant with matching arity, returning `(list dstr ftypes)` or `nil`.
xa_typ_vec_adt_spec(Hn, Args, Stypes) ->
    case ((Hn =:= "vec") andalso (is_list(Args) andalso Args =/= []) andalso is_number(al_car(Args))) of
        true ->
            Tagk = al_car(Args),
            Dstr = xa_sb_get_val(("datatag:" ++ al_str(Tagk)), Stypes),
            case (Dstr =:= nil orelse Dstr =:= []) of
                true -> nil;
                false ->
                    Tname = al_sub(Dstr, 7, al_len(Dstr)),
                    Dhit = xa_sb_get_val(("data:" ++ Tname), Stypes),
                    case (Dhit =:= nil orelse Dhit =:= []) of
                        true -> nil;
                        false ->
                            Base = al_car(Dhit),
                            Vmeta = al_nth(1, Dhit),
                            Idx = (Tagk - Base),
                            case ((Idx >= 0) andalso (Idx < xa_list_len(Vmeta))) of
                                true ->
                                    Ftypes = al_nth(3, al_nth(Idx, Vmeta)),
                                    case (xa_list_len(al_cdr(Args)) =:= xa_list_len(Ftypes)) of
                                        true -> [Dstr, Ftypes];
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end;
        false -> nil
    end.

%% Gives the generated nullary constructor's singleton literal its declared ADT type without retyping user literals.
xa_typ_nullary_adt_literal(Args, Fn, Stypes) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_null(al_cdr(Args)) andalso
        is_number(al_car(Args)) andalso
        (not is_float(al_car(Args)))) of
        true ->
            Tag = al_car(Args),
            Spec = xa_typ_vec_adt_spec("vec", Args, Stypes),
            case (Spec =:= nil orelse Spec =:= []) of
                true -> nil;
                false ->
                    Ty = al_car(Spec),
                    Rec = xa_sb_get_val(("data:" ++ al_sub(Ty, 7, al_len(Ty))), Stypes),
                    Variant = al_nth((Tag - al_car(Rec)), al_nth(1, Rec)),
                    case (Fn =:= al_str(al_car(Variant))) of
                        true -> Ty;
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% Advances explicit-stack field-type validation for a candidate struct/ADT `(vec tag ...)` constructor call.
xa_typ_vec_chk_step(St, Fb, Es, Fts, Env, Kstk, State) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> xa_typ_cont(St, Kstk, State);
        false ->
            Ft = al_car(Fts),
            case ((Ft =:= nil orelse Ft =:= []) orelse (Ft =:= 0) orelse (Ft =:= "bool")) of
                true -> xa_typ_vec_chk_step(St, Fb, al_cdr(Es), al_cdr(Fts), Env, Kstk, State);
                false -> xa_typ_eval(al_car(Es), Env, al_cons([12, St, Fb, al_cdr(Es), al_cdr(Fts), Env, Ft], Kstk), State)
            end
    end.

%% Types `(vec tag ...)` and raw struct constructors as `"struct:<name>"` or `"pvec"` only when arity, layout,
%% and every element statically fit the declared fields; otherwise falls back to `"vec"` (or `0` for raw ops).
xa_typ_eval_vec(Hn, Args, Env, Kstk, State) ->
    Stypes = al_nth(2, State),
    Fb = case (Hn =:= "vec") of
        true -> "vec";
        false -> 0
    end,
    Sp0 = xa_typ_vec_struct_spec(Hn, Args, Stypes),
    Sp = case (not (Sp0 =:= nil orelse Sp0 =:= [])) of
        true -> Sp0;
        false -> xa_typ_vec_adt_spec(Hn, Args, Stypes)
    end,
    case (Sp =:= nil orelse Sp =:= []) of
        true -> xa_typ_cont(Fb, Kstk, State);
        false -> xa_typ_vec_chk_step(al_nth(0, Sp), Fb, al_cdr(Args), al_nth(1, Sp), Env, Kstk, State)
    end.

%% Looks up a struct or ADT record in `stypes`, normalizing bare names with the `"struct:"` prefix.
xa_typ_stypes_rec(Sname, Stypes) ->
    case (Stypes =:= nil orelse Stypes =:= []) of
        true -> nil;
        false ->
            Hit = xa_sb_get_val(Sname, Stypes),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> case ((al_len(Sname) >= 7) andalso (al_sub(Sname, 0, 7) =:= "struct:")) of
                    true -> nil;
                    false -> xa_sb_get_val(("struct:" ++ string:lowercase(Sname)), Stypes)
                end
            end
    end.

%% Infers the result type of `vec-set`/`put` on a struct: preserves `"struct:<name>"` only if the updated
%% slot's value matches; an ADT target always widens to `"vec"` (its variant, hence field types, is unknown).
xa_typ_vecset_struct(Hn, Val, Args, Env, Rem, State) ->
    Rec = xa_typ_stypes_rec(Val, al_nth(2, State)),
    _Seal = case (Rec =:= nil orelse Rec =:= []) of
        true -> true;
        false -> xa_ref_vecset_seal(Hn, xa_ref_type_nm(Val))
    end,
    case (Rec =:= nil orelse Rec =:= []) of
        true -> xa_typ_cont(Val, Rem, State);
        false -> case (al_car(Rec) < 0) of
            true -> xa_typ_cont("vec", Rem, State);
            false -> Nf = al_car(Rec),
            Ftypes = al_cdr(Rec),
            Isgen = xa_typ_stypes_generic_p(Val, al_nth(2, State)),
            Israwf64 = case (Isgen =:= nil orelse Isgen =:= []) of
                true ->
                    case (Nf >= 1) of
                        true ->
                            case (Nf =< 6) of true -> xa_typ_all_f64_fields_p(Ftypes); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            Israwi64 = case al_truthy(Israwf64) of
                true -> nil;
                false ->
                    case (Isgen =:= nil orelse Isgen =:= []) of
                        true ->
                            case (Nf >= 1) of
                                true ->
                                    case (Nf =< 6) of true -> xa_typ_all_i64_fields_p(Ftypes); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end,
            case ((xa_list_len(Args) =:= 3) andalso
                is_number(al_nth(1, Args)) andalso
                (al_nth(1, Args) >= 1) andalso
                (al_nth(1, Args) =< Nf)) of
                true ->
                    Exp = case al_truthy(Israwf64) of
                        true -> "f64";
                        false -> case al_truthy(Israwi64) of
                            true -> 1;
                            false -> al_nth((al_nth(1, Args) - 1), Ftypes)
                        end
                    end,
                    case ((Exp =:= nil orelse Exp =:= []) orelse (Exp =:= 0)) of
                        true -> xa_typ_cont(Val, Rem, State);
                        false -> xa_typ_eval(al_nth(2, Args), Env, al_cons([13, Val, Exp], Rem), State)
                    end;
                false -> xa_typ_cont("vec", Rem, State)
            end
        end
    end.

%% Detects whether a function body is a single `__xa_raw_i64_ref` accessor (which may return arbitrary i64,
%% not guaranteed 61-bit fixnum).
xa_typ_body_is_raw_i64_ref_p(Body) ->
    case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
        true ->
            E = al_car(Body),
            ((is_list(E) andalso E =/= []) andalso
                is_atom(al_car(E)) andalso
                (al_str(al_car(E)) =:= "__xa_raw_i64_ref"));
        false -> nil
    end.

%% Detects whether a function body is a raw-i64 struct constructor or single-field `vec-set` updater.
xa_typ_body_is_raw_i64_ctor_p(Body) ->
    case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
        true ->
            E = al_car(Body),
            case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))) of
                true ->
                    Hn = al_str(al_car(E)),
                    case (Hn =:= "__xa_raw_i64_struct") of
                        true -> true;
                        false -> case (Hn =:= "vec-set") of
                            true -> ((xa_list_len(al_cdr(E)) =:= 3) andalso
                                is_atom(al_nth(1, E)) andalso
                                is_number(al_nth(2, E)) andalso
                                is_atom(al_nth(3, E)));
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Verifies that `fname` was originally a pre-`-O2` generated raw-i64 field accessor (not a user wrapper expanded by `-O2`).
xa_typ_stypes_has_ri64_ref_p(Fname, Body, Stypes) ->
    case al_null(xa_typ_body_is_raw_i64_ref_p(Body)) of
        true -> nil;
        false -> case ((not (Stypes =:= nil orelse Stypes =:= [])) andalso
            al_truthy(xa_sb_has_p(" ?ri64_tracked", Stypes))) of
            true -> (not al_null(xa_sb_get_val((" ?ri64ref:" ++ Fname), Stypes)));
            false -> true
        end
    end.

%% Verifies that `fname` was originally a pre-`-O2` generated raw-i64 constructor/updater (not a user wrapper expanded by `-O2`).
xa_typ_stypes_has_ri64_ctor_p(Fname, Body, Stypes) ->
    case al_null(xa_typ_body_is_raw_i64_ctor_p(Body)) of
        true -> nil;
        false -> case ((not (Stypes =:= nil orelse Stypes =:= [])) andalso
            al_truthy(xa_sb_has_p(" ?ri64_tracked", Stypes))) of
            true -> (not al_null(xa_sb_get_val((" ?ri64ctor:" ++ Fname), Stypes)));
            false -> true
        end
    end.

%% Checks whether a function name is a genuine raw-i64 struct field accessor via `xa-typ-stypes-has-ri64-ref-p`.
xa_typ_fn_is_raw_i64_p(Hn, Funs, Stypes) ->
    Frec = xa_sb_get_val(Hn, Funs),
    case (Frec =:= nil orelse Frec =:= []) of
        true -> nil;
        false -> xa_typ_stypes_has_ri64_ref_p(Hn, al_nth(3, Frec), Stypes)
    end.

%% Returns a struct field's gradual type. Under sound/inference modes (`(nth 4 state)` non-nil), only
%% unforgeable raw-f64 structs guarantee their field type (`"f64"`); boxed and raw-i64 structs widen to `0`.
xa_typ_st_field_for(Sname, Idx, State) ->
    Ft = xa_typ_st_field(Sname, Idx, al_nth(2, State)),
    case al_null(al_nth(4, State)) of
        true -> Ft;
        false ->
            Rec = xa_typ_stypes_rec(Sname, al_nth(2, State)),
            case ((not (Rec =:= nil orelse Rec =:= [])) andalso
                al_null(xa_typ_stypes_generic_p(Sname, al_nth(2, State))) andalso
                (al_car(Rec) >= 1) andalso
                (al_car(Rec) =< 6) andalso
                al_truthy(xa_typ_all_f64_fields_p(al_cdr(Rec))) andalso
                (Ft =:= "f64")) of
                true -> "f64";
                false -> 0
            end
    end.

%% Looks up a callee's gradual return type (widening raw-i64 accessors in infer/sound mode and treating
%% direct self-calls as `"__err__"` bottom in return-inference mode).
xa_typ_eval_fn_ret(Hn, Kstk, State) ->
    Fhit = xa_sb_get_val(Hn, al_nth(1, State)),
    Rt = case (Fhit =:= nil orelse Fhit =:= []) of
        true -> 0;
        false -> al_cdr(Fhit)
    end,
    case (not (Rt =:= 0)) of
        true -> case ((not al_null(al_nth(4, State))) andalso
            (Rt =:= 1) andalso
            al_truthy(xa_typ_fn_is_raw_i64_p(Hn, al_nth(5, State), al_nth(2, State)))) of
            true -> xa_typ_cont(0, Kstk, State);
            false -> xa_typ_cont(Rt, Kstk, State)
        end;
        false -> case ((al_nth(4, State) =:= true) andalso (Hn =:= al_car(State))) of
            true -> xa_typ_cont("__err__", Kstk, State);
            false -> xa_typ_cont(0, Kstk, State)
        end
    end.

%% Type-inference call dispatcher handling internal parallel ops, shadowing locals, struct/ADT constructors,
%% `vec-ref`/`at`/`put`, and builtins.
xa_typ_eval_call(Hn0, Args, Env, Kstk, State) ->
    case ((Hn0 =:= "__xa_par_vec") orelse (Hn0 =:= "__xa_par_run")) of
        true -> xa_typ_cont("vec", Kstk, State);
        false -> case (Hn0 =:= "__xa_par_ref") of
            true -> xa_typ_cont(0, Kstk, State);
            false -> case (Hn0 =:= "__xa_future") of
                true -> xa_typ_cont("future", Kstk, State);
                false -> case al_truthy(xa_nt_cast_head_p(Hn0)) of
                    true -> xa_typ_cont(xa_nt_cast_code(Args, al_nth(2, State), al_car(State)), Kstk, State);
                    false -> case (not al_null(xa_sb_has_p(Hn0, Env))) of
                        true -> xa_typ_cont(0, Kstk, State);
                        false -> case al_truthy(xa_sb_has_p(Hn0, al_nth(5, State))) of
                            true -> Fhit = xa_sb_get_val(Hn0, al_nth(1, State)),
                            Rt = case (Fhit =:= nil orelse Fhit =:= []) of
                                true -> 0;
                                false -> al_cdr(Fhit)
                            end,
                            case ((Rt =:= 0) andalso
                                al_null(al_nth(4, State)) andalso
                                al_truthy(xa_pub_std_name_p(Hn0)) andalso
                                al_null(xa_sb_get_val((" ?user_std:" ++ Hn0), al_nth(2, State)))) of
                                true ->
                                    Bt = xa_typ_builtin_ret(Hn0, xa_list_len(Args)),
                                    case (not (Bt =:= 0)) of
                                        true -> xa_typ_cont(Bt, Kstk, State);
                                        false -> xa_typ_eval_fn_ret(Hn0, Kstk, State)
                                    end;
                                false -> xa_typ_eval_fn_ret(Hn0, Kstk, State)
                            end;
                            false -> Hn = xa_bi_name(Hn0),
                            Argc = xa_list_len(Args),
                            case ((Hn =:= "error") orelse (Hn =:= "__xa_contract_fail")) of
                                true -> xa_typ_cont("__err__", Kstk, State);
                                false -> case (Hn =:= "not") of
                                    true -> xa_typ_cont("bool", Kstk, State);
                                    false -> case (Hn =:= "cons") of
                                        true -> xa_typ_cont(
                                            case (Argc =:= 2) of
                                                true -> "pair";
                                                false -> 0
                                            end,
                                            Kstk,
                                            State
                                        );
                                        false -> case (Hn =:= "list") of
                                            true -> xa_typ_cont(
                                                case (Argc > 0) of
                                                    true -> "list";
                                                    false -> 0
                                                end,
                                                Kstk,
                                                State
                                            );
                                            false -> case ((Hn =:= "vec") orelse (Hn =:= "__xa_raw_f64_struct") orelse (Hn =:= "__xa_raw_i64_struct")) of
                                                true -> xa_typ_eval_vec(Hn, Args, Env, Kstk, State);
                                                false -> case (Hn =:= "__xa_raw_f64_ref") of
                                                    true -> xa_typ_cont("f64", Kstk, State);
                                                    false -> case (Hn =:= "__xa_raw_i64_ref") of
                                                        true -> xa_typ_cont(0, Kstk, State);
                                                        false -> case ((Hn =:= "__xa_plain_vec_p") orelse
                                                            (Hn =:= "__xa_raw_f64_struct_p") orelse
                                                            (Hn =:= "__xa_raw_i64_struct_p")) of
                                                            true -> xa_typ_cont("bool", Kstk, State);
                                                            false -> case (Hn =:= "vec-set") of
                                                                true -> case (Argc >= 1) of
                                                                    true -> xa_typ_eval(al_car(Args), Env, al_cons([5, Args, Env], Kstk), State);
                                                                    false -> xa_typ_cont("vec", Kstk, State)
                                                                end;
                                                                false -> case (Hn =:= "vec-ref") of
                                                                    true -> case ((Argc =:= 2) andalso is_number(al_nth(1, Args)) andalso (al_nth(1, Args) >= 1)) of
                                                                        true -> xa_typ_eval(al_car(Args), Env, al_cons([4, al_nth(1, Args)], Kstk), State);
                                                                        false -> xa_typ_cont(0, Kstk, State)
                                                                    end;
                                                                    false -> case ((Hn =:= "at") andalso (Argc =:= 2)) of
                                                                        true -> xa_typ_eval(al_car(Args), Env, al_cons([6, al_nth(1, Args)], Kstk), State);
                                                                        false -> case ((Hn =:= "put") andalso (Argc =:= 3)) of
                                                                            true -> xa_typ_eval(al_car(Args), Env, al_cons([7, Args, Env], Kstk), State);
                                                                            false -> case (al_truthy(xa_str_in(Hn, "get", "map-get")) andalso
                                                                                (Argc =:= 2) andalso
                                                                                al_truthy(xa_rec_kw_lit_p(al_nth(1, Args)))) of
                                                                                true -> xa_typ_eval(al_car(Args), Env, al_cons([15, al_str(al_nth(1, al_nth(1, Args)))], Kstk), State);
                                                                                false -> case ((Hn =:= "int") andalso (Argc =:= 1)) of
                                                                                    true -> xa_typ_eval(al_car(Args), Env, al_cons([8], Kstk), State);
                                                                                    false -> case ((Hn =:= "mod") andalso (Argc =:= 2)) of
                                                                                        true -> xa_typ_eval(al_nth(1, Args), Env, al_cons([8], Kstk), State);
                                                                                        false -> case ((Argc =:= 2) andalso
                                                                                            ((Hn =:= "+") orelse (Hn =:= "-") orelse (Hn =:= "*") orelse (Hn =:= "/"))) of
                                                                                            true -> xa_typ_eval(al_car(Args), Env, al_cons([9, al_nth(1, Args), Env], Kstk), State);
                                                                                            false -> case al_truthy(xa_vlu_bi_p(Hn, Argc)) of
                                                                                                true -> xa_typ_eval(
                                                                                                    al_car(Args),
                                                                                                    Env,
                                                                                                    al_cons([
                                                                                                        16,
                                                                                                        case ((Hn =:= "vec-append") andalso (Argc =:= 2)) of
                                                                                                            true -> al_nth(1, Args);
                                                                                                            false -> nil
                                                                                                        end,
                                                                                                        Env
                                                                                                    ], Kstk),
                                                                                                    State
                                                                                                );
                                                                                                false -> Bt_1 = xa_typ_builtin_ret(Hn, Argc),
                                                                                                case (not (Bt_1 =:= 0)) of
                                                                                                    true -> xa_typ_cont(Bt_1, Kstk, State);
                                                                                                    false -> xa_typ_eval_fn_ret(Hn0, Kstk, State)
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

%% Lowercase numeric-tower name the `(quote <T>)` tag of a typed `let`/`let*` binder declares, or nil for every
%% other tag. Only `int` and `num` are read here, and only when the module declares no struct or ADT shadowing
%% that name: they are the two annotations the generic pass reads back wider than a literal initializer's own
%% `i64` or `f64`, so Pass A must honour them or the two passes disagree about the binding's type.
xa_typ_ann_num_name(Tag, State) ->
    case ((is_list(Tag) andalso Tag =/= []) andalso
        is_atom(al_car(Tag)) andalso
        (al_str(al_car(Tag)) =:= "quote") andalso
        al_pairp(al_cdr(Tag)) andalso
        al_null(al_cdr(al_cdr(Tag))) andalso
        is_atom(al_nth(1, Tag)) andalso
        (not al_null(al_nth(1, Tag)))) of
        true ->
            S = string:lowercase(al_str(al_nth(1, Tag))),
            case (not al_null(xa_typ_stypes_rec(S, al_nth(2, State)))) of
                true -> nil;
                false -> case (S =:= "int") of
                    true -> "int";
                    false -> case ((S =:= "num") orelse (S =:= "number")) of
                        true -> "num";
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Widens a typed binder's initializer type to the `int` or `num` the binder declares, leaving every other
%% inferred type exactly as it was: `(let (((x int) 5)) x)` infers `int`, not the literal's `i64`.
xa_typ_ann_widen(D, Val) ->
    case (D =:= "int") of
        true -> case ((Val =:= 1) orelse (Val =:= "i64b") orelse (Val =:= "int")) of
            true -> "int";
            false -> Val
        end;
        false -> case (D =:= "num") of
            true -> case ((Val =:= 1) orelse
                (is_list(Val) andalso al_truthy(xa_str_in(Val, "i64b", "int", "num", "f64", "float")))) of
                true -> "num";
                false -> Val
            end;
            false -> Val
        end
    end.

%% Type-inference step for `let`/`let*`, threading inferred initializer types into the body environment.
xa_typ_eval_let(Isstar, Args, Env, Kstk, State) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    case (Body =:= nil orelse Body =:= []) of
        true -> xa_typ_cont(0, Kstk, State);
        false ->
            Lastb = xa_typ_last_expr(Body),
            case (Bnds =:= nil orelse Bnds =:= []) of
                true -> xa_typ_eval(Lastb, Env, Kstk, State);
                false ->
                    B0 = al_car(Bnds),
                    V0 = al_str(xa_mac_bnd_var(B0)),
                    Fr = case al_truthy(Isstar) of
                        true -> [2, V0, al_cdr(Bnds), Lastb, Env];
                        false -> [1, V0, al_cdr(Bnds), Lastb, Env, Env]
                    end,
                    xa_typ_eval(al_nth(1, B0), Env, al_cons(Fr, Kstk), State)
            end
    end.

%% Legacy-pass view of a Wave-T18 pattern marker: a typed match chain (`__xa_mexh`) and a field default
%% (`__xa_mdflt`) are typed as their wrapped code; every binder, probe and narrowing marker is unknown (0), since
%% only the generic checker models narrowed pattern types.
xa_typ_eval_mty_marker(Args, Env, Kstk, State) ->
    case al_truthy(xa_mty_legacy_inner_p(Args)) of
        true -> xa_typ_eval(al_nth(1, Args), Env, Kstk, State);
        false -> xa_typ_cont(0, Kstk, State)
    end.

%% Legacy-pass view of an ADT `match` field-read marker (see `xa-gtyp-mfld-spec`): the accessor call `(acc v)`
%% whose type the binder takes when `v` is statically the variant's monomorphic ADT (ignoring lexical shadowing of
%% `acc`, since runtime projection lowers directly to `__xa_b_vec-ref`), else nil.
xa_typ_mfld_call(Args, Env) ->
    Spec = xa_gtyp_mfld_spec(Args),
    Rhs = case (Spec =:= nil orelse Spec =:= []) of
        true -> nil;
        false -> al_nth(1, Args)
    end,
    Vs = case ((is_list(Rhs) andalso Rhs =/= []) andalso
        al_pairp(al_cdr(Rhs)) andalso
        is_atom(al_nth(1, Rhs)) andalso
        (not al_null(al_nth(1, Rhs)))) of
        true -> al_nth(1, Rhs);
        false -> nil
    end,
    Vh = case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> xa_avl_get(al_str(Vs), Env)
    end,
    case ((not (Vh =:= nil orelse Vh =:= [])) andalso (al_cdr(Vh) =:= ("struct:" ++ al_nth(1, Spec)))) of
        true -> [al_car(Spec), Vs];
        false -> nil
    end.

%% Legacy type of a generic ADT `match` field binder from the marker's instantiated raw-type hint (see
%% `xa-mac-mfld-hint`), when the matched value is statically that ADT and the accessor is unshadowed; else nil.
xa_typ_mfld_hint(Args, Env, State) ->
    Spec = xa_gtyp_mfld_spec(Args),
    Call = case ((is_list(Spec) andalso Spec =/= []) andalso al_pairp(al_cdr(al_cdr(Spec)))) of
        true -> xa_typ_mfld_call(Args, Env);
        false -> nil
    end,
    Ty = case (Call =:= nil orelse Call =:= []) of
        true -> 0;
        false -> xa_norm_type_in(al_nth(2, Spec), al_nth(2, State), true, nil, true)
    end,
    case (Ty =:= 0) of
        true -> nil;
        false -> Ty
    end.

%% Core explicit-stack gradual type inferencer computing the static type of an expression under `env` and `state`.
xa_typ_eval(Expr, Env, Kstk, State) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> xa_typ_cont("nil", Kstk, State);
        false -> case is_float(Expr) of
            true -> xa_typ_cont("f64", Kstk, State);
            false -> case is_number(Expr) of
                true -> xa_typ_cont(xa_typ_int_lit_type(Expr), Kstk, State);
                false -> case is_list(Expr) of
                    true -> xa_typ_cont("str", Kstk, State);
                    false -> case is_atom(Expr) of
                        true -> Nm = al_str(Expr),
                        Hit = xa_avl_get(Nm, Env),
                        case al_null((Hit =:= nil orelse Hit =:= [])) of
                            true -> xa_typ_cont(al_cdr(Hit), Kstk, State);
                            false -> case (Nm =:= "t") of
                                true -> xa_typ_cont("bool", Kstk, State);
                                false -> xa_typ_cont(0, Kstk, State)
                            end
                        end;
                        false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                            true -> xa_typ_cont(0, Kstk, State);
                            false -> Hd = al_car(Expr),
                            Args = al_cdr(Expr),
                            case al_null(is_atom(Hd)) of
                                true -> xa_typ_cont(0, Kstk, State);
                                false ->
                                    Hn = al_str(Hd),
                                    case (Hn =:= "quote") of
                                        true -> xa_typ_cont(xa_typ_quote_type(al_car(Args)), Kstk, State);
                                        false -> case (Hn =:= "__xa_vec_lit") of
                                            true -> xa_typ_cont(
                                                case xa_typ_nullary_adt_literal(Args, al_nth(0, State), al_nth(2, State)) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        "vec"
                                                end,
                                                Kstk,
                                                State
                                            );
                                            false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                                                true -> case (Args =:= nil orelse Args =:= []) of
                                                    true -> xa_typ_cont(0, Kstk, State);
                                                    false -> xa_typ_eval(xa_typ_last_expr(Args), Env, Kstk, State)
                                                end;
                                                false -> case (Hn =:= "__xa_uniq") of
                                                    true -> case al_truthy(xa_mty_marker_spec(Args)) of
                                                        true -> xa_typ_eval_mty_marker(Args, Env, Kstk, State);
                                                        false -> case al_truthy(xa_trdyn_mspec(Args)) of
                                                            true -> xa_typ_cont(0, Kstk, State);
                                                            false -> case al_truthy(xa_typ_mfld_hint(Args, Env, State)) of
                                                                true -> xa_typ_cont(xa_typ_mfld_hint(Args, Env, State), Kstk, State);
                                                                false -> case al_truthy(xa_typ_mfld_call(Args, Env)) of
                                                                    true -> xa_typ_eval_fn_ret(al_str(al_car(xa_typ_mfld_call(Args, Env))), Kstk, State);
                                                                    false -> case (al_pairp(al_cdr(Args)) andalso
                                                                        al_pairp(al_cdr(al_cdr(Args))) andalso
                                                                        al_truthy(xa_cc_copy_tag_p(al_nth(2, Args)))) of
                                                                        true -> xa_typ_eval(al_nth(1, al_nth(2, Args)), Env, Kstk, State);
                                                                        false -> case al_pairp(al_cdr(Args)) of
                                                                            true -> D = case al_pairp(al_cdr(al_cdr(Args))) of
                                                                                true -> xa_typ_ann_num_name(al_nth(2, Args), State);
                                                                                false -> nil
                                                                            end,
                                                                            xa_typ_eval(
                                                                                al_nth(1, Args),
                                                                                Env,
                                                                                case (D =:= nil orelse D =:= []) of
                                                                                    true -> Kstk;
                                                                                    false -> al_cons([14, D], Kstk)
                                                                                end,
                                                                                State
                                                                            );
                                                                            false -> xa_typ_cont(0, Kstk, State)
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end;
                                                    false -> case (Hn =:= "let") of
                                                        true -> xa_typ_eval_let(nil, Args, Env, Kstk, State);
                                                        false -> case (Hn =:= "let*") of
                                                            true -> xa_typ_eval_let(true, Args, Env, Kstk, State);
                                                            false -> case (Hn =:= "mv-let") of
                                                                true -> Body = al_cdr(al_cdr(Args)),
                                                                case (Body =:= nil orelse Body =:= []) of
                                                                    true -> xa_typ_cont(0, Kstk, State);
                                                                    false -> xa_typ_eval(xa_typ_last_expr(Body), xa_typ_env_shadow(al_car(Args), Env), Kstk, State)
                                                                end;
                                                                false -> case (Hn =:= "lambda") of
                                                                    true -> xa_typ_cont("fn", Kstk, State);
                                                                    false -> case (Hn =:= "__xa_setq") of
                                                                        true -> case al_pairp(al_cdr(Args)) of
                                                                            true -> xa_typ_eval(al_nth(1, Args), Env, Kstk, State);
                                                                            false -> xa_typ_cont(0, Kstk, State)
                                                                        end;
                                                                        false -> case (Hn =:= "if") of
                                                                            true -> case (xa_list_len(Args) =:= 3) of
                                                                                true ->
                                                                                    Yes = xa_typ_f64_test_env(al_car(Args), true, Env, State),
                                                                                    No = xa_typ_f64_test_env(al_car(Args), nil, Env, State),
                                                                                    case (Yes =:= nil orelse Yes =:= []) of
                                                                                        true -> case al_truthy(No) of
                                                                                            true -> xa_typ_eval(al_nth(2, Args), al_cdr(No), Kstk, State);
                                                                                            false -> xa_typ_cont("__err__", Kstk, State)
                                                                                        end;
                                                                                        false -> case (No =:= nil orelse No =:= []) of
                                                                                            true -> xa_typ_eval(al_nth(1, Args), al_cdr(Yes), Kstk, State);
                                                                                            false -> xa_typ_eval(
                                                                                                al_nth(1, Args),
                                                                                                al_cdr(Yes),
                                                                                                al_cons([0, nil, [al_nth(2, Args)], al_cdr(No)], Kstk),
                                                                                                State
                                                                                            )
                                                                                        end
                                                                                    end;
                                                                                false -> xa_typ_cont(0, Kstk, State)
                                                                            end;
                                                                            false -> case (Hn =:= "cond") of
                                                                                true -> Es = xa_typ_cond_exprs(Args, Env, State, nil, nil),
                                                                                case (Es =:= nil orelse Es =:= []) of
                                                                                    true -> xa_typ_cont(0, Kstk, State);
                                                                                    false -> xa_typ_eval(al_car(al_car(Es)), al_cdr(al_car(Es)), al_cons([11, nil, al_cdr(Es)], Kstk), State)
                                                                                end;
                                                                                false -> case (Hn =:= "case") of
                                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                                        true -> xa_typ_cont(0, Kstk, State);
                                                                                        false ->
                                                                                            Es_1 = xa_typ_case_exprs(al_cdr(Args), nil, nil),
                                                                                            case (Es_1 =:= nil orelse Es_1 =:= []) of
                                                                                                true -> xa_typ_cont(0, Kstk, State);
                                                                                                false -> xa_typ_eval(al_car(Es_1), Env, al_cons([0, nil, al_cdr(Es_1), Env], Kstk), State)
                                                                                            end
                                                                                    end;
                                                                                    false -> case (Hn =:= "and") of
                                                                                        true -> case (Args =:= nil orelse Args =:= []) of
                                                                                            true -> xa_typ_cont("bool", Kstk, State);
                                                                                            false -> xa_typ_eval(xa_typ_last_expr(Args), Env, al_cons([3], Kstk), State)
                                                                                        end;
                                                                                        false -> case (Hn =:= "or") of
                                                                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                                                                true -> xa_typ_cont(0, Kstk, State);
                                                                                                false -> xa_typ_eval(al_car(Args), Env, al_cons([0, nil, al_cdr(Args), Env], Kstk), State)
                                                                                            end;
                                                                                            false -> case ((Hn =:= "__xa_while") orelse (Hn =:= "catch-return") orelse (Hn =:= "return-val")) of
                                                                                                true -> xa_typ_cont(0, Kstk, State);
                                                                                                false -> case (Hn =:= "values") of
                                                                                                    true -> case (Args =:= nil orelse Args =:= []) of
                                                                                                        true -> xa_typ_cont("nil", Kstk, State);
                                                                                                        false -> xa_typ_cont(0, Kstk, State)
                                                                                                    end;
                                                                                                    false -> xa_typ_eval_call(Hn, Args, Env, Kstk, State)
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

%% Continuation machine for `xa-typ-eval` handling branch joins, `let`/`let*` bindings, struct
%% indexing/updates, `int`, and `+`/`-`/`*`/`/` f64 propagation.
xa_typ_cont(Val, Kstk, State) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Nacc = xa_typ_join2(al_nth(1, Fr), Val),
                Todo = al_nth(2, Fr),
                case (Nacc =:= 0) of
                    true -> xa_typ_cont(0, Rem, State);
                    false -> case (Todo =:= nil orelse Todo =:= []) of
                        true -> xa_typ_cont(
                            case (Nacc =:= nil orelse Nacc =:= []) of
                                true -> 0;
                                false -> Nacc
                            end,
                            Rem,
                            State
                        );
                        false -> xa_typ_eval(
                            al_car(Todo),
                            al_nth(3, Fr),
                            al_cons([0, Nacc, al_cdr(Todo), al_nth(3, Fr)], Rem),
                            State
                        )
                    end
                end;
                false -> case (Kind =:= 11) of
                    true -> Joined = xa_typ_join2(al_nth(1, Fr), Val),
                    Todo_1 = al_nth(2, Fr),
                    case ((Joined =:= 0) orelse (Todo_1 =:= nil orelse Todo_1 =:= [])) of
                        true -> xa_typ_cont(Joined, Rem, State);
                        false ->
                            xa_typ_eval(
                                al_car(al_car(Todo_1)),
                                al_cdr(al_car(Todo_1)),
                                al_cons([11, Joined, al_cdr(Todo_1)], Rem),
                                State
                            )
                    end;
                    false -> case (Kind =:= 1) of
                        true -> Vn = al_nth(1, Fr),
                        Btodo = al_nth(2, Fr),
                        Lastb = al_nth(3, Fr),
                        Oenv = al_nth(4, Fr),
                        Cenv = al_nth(5, Fr),
                        Btyp = case ((Val =:= "__err__") orelse (not al_null(xa_sb_has_p(Vn, al_nth(3, State))))) of
                            true -> 0;
                            false -> Val
                        end,
                        Nenv = xa_avl_put(Vn, Btyp, Cenv),
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true -> xa_typ_eval(Lastb, Nenv, Rem, State);
                            false ->
                                Bn = al_car(Btodo),
                                Nvn = al_str(xa_mac_bnd_var(Bn)),
                                xa_typ_eval(al_nth(1, Bn), Oenv, al_cons([1, Nvn, al_cdr(Btodo), Lastb, Oenv, Nenv], Rem), State)
                        end;
                        false -> case (Kind =:= 2) of
                            true -> Vn_1 = al_nth(1, Fr),
                            Btodo_1 = al_nth(2, Fr),
                            Lastb_1 = al_nth(3, Fr),
                            Cenv_1 = al_nth(4, Fr),
                            Btyp_1 = case ((Val =:= "__err__") orelse (not al_null(xa_sb_has_p(Vn_1, al_nth(3, State))))) of
                                true -> 0;
                                false -> Val
                            end,
                            Nenv_1 = xa_avl_put(Vn_1, Btyp_1, Cenv_1),
                            case (Btodo_1 =:= nil orelse Btodo_1 =:= []) of
                                true -> xa_typ_eval(Lastb_1, Nenv_1, Rem, State);
                                false ->
                                    Bn_1 = al_car(Btodo_1),
                                    Nvn_1 = al_str(xa_mac_bnd_var(Bn_1)),
                                    xa_typ_eval(
                                        al_nth(1, Bn_1),
                                        Nenv_1,
                                        al_cons([2, Nvn_1, al_cdr(Btodo_1), Lastb_1, Nenv_1], Rem),
                                        State
                                    )
                            end;
                            false -> case (Kind =:= 3) of
                                true -> xa_typ_cont(
                                    case (Val =:= "bool") of
                                        true -> "bool";
                                        false -> 0
                                    end,
                                    Rem,
                                    State
                                );
                                false -> case (Kind =:= 4) of
                                    true -> case al_truthy(xa_typ_is_struct_p(Val)) of
                                        true -> xa_typ_cont(xa_typ_st_field_for(Val, al_nth(1, Fr), State), Rem, State);
                                        false -> xa_typ_cont(0, Rem, State)
                                    end;
                                    false -> case (Kind =:= 5) of
                                        true -> case al_truthy(xa_typ_is_struct_p(Val)) of
                                            true -> xa_typ_vecset_struct("vec-set", Val, al_nth(1, Fr), al_nth(2, Fr), Rem, State);
                                            false -> xa_typ_cont("vec", Rem, State)
                                        end;
                                        false -> case (Kind =:= 6) of
                                            true -> case ((Val =:= "str") orelse (Val =:= "slice") orelse (Val =:= "i32-vec") orelse (Val =:= "u8-vec")) of
                                                true -> xa_typ_cont(1, Rem, State);
                                                false -> case ((Val =:= "f64-vec") orelse (Val =:= "f32-vec")) of
                                                    true -> xa_typ_cont("f64", Rem, State);
                                                    false -> Arg1 = al_nth(1, Fr),
                                                    case (al_truthy(xa_typ_is_struct_p(Val)) andalso is_number(Arg1) andalso (Arg1 >= 1)) of
                                                        true -> xa_typ_cont(xa_typ_st_field_for(Val, Arg1, State), Rem, State);
                                                        false -> xa_typ_cont(0, Rem, State)
                                                    end
                                                end
                                            end;
                                            false -> case (Kind =:= 7) of
                                                true -> case ((Val =:= "map") orelse
                                                    (Val =:= "vec") orelse
                                                    (Val =:= "i64-vec") orelse
                                                    (Val =:= "f64-vec") orelse
                                                    (Val =:= "f32-vec") orelse
                                                    (Val =:= "i32-vec") orelse
                                                    (Val =:= "u8-vec")) of
                                                    true -> xa_typ_cont(Val, Rem, State);
                                                    false -> case al_truthy(xa_typ_is_struct_p(Val)) of
                                                        true -> xa_typ_vecset_struct("put", Val, al_nth(1, Fr), al_nth(2, Fr), Rem, State);
                                                        false -> xa_typ_cont(0, Rem, State)
                                                    end
                                                end;
                                                false -> case (Kind =:= 8) of
                                                    true -> xa_typ_cont(
                                                        case (Val =:= 1) of
                                                            true -> 1;
                                                            false -> case ((Val =:= "int") orelse (Val =:= "num")) of
                                                                true -> "int";
                                                                false -> 0
                                                            end
                                                        end,
                                                        Rem,
                                                        State
                                                    );
                                                    false -> case (Kind =:= 9) of
                                                        true -> case al_truthy(xa_typ_num_base_mono_p(Val)) of
                                                            true -> xa_typ_eval(al_nth(1, Fr), al_nth(2, Fr), al_cons([10, Val], Rem), State);
                                                            false -> xa_typ_cont(0, Rem, State)
                                                        end;
                                                        false -> case (Kind =:= 10) of
                                                            true -> xa_typ_cont(xa_typ_num_res_mono(al_nth(1, Fr), Val), Rem, State);
                                                            false -> case (Kind =:= 12) of
                                                                true -> case (Val =:= al_nth(6, Fr)) of
                                                                    true ->
                                                                        xa_typ_vec_chk_step(
                                                                            al_nth(1, Fr),
                                                                            al_nth(2, Fr),
                                                                            al_nth(3, Fr),
                                                                            al_nth(4, Fr),
                                                                            al_nth(5, Fr),
                                                                            Rem,
                                                                            State
                                                                        );
                                                                    false -> xa_typ_cont(al_nth(2, Fr), Rem, State)
                                                                end;
                                                                false -> case (Kind =:= 13) of
                                                                    true -> case (Val =:= "__err__") of
                                                                        true -> xa_typ_cont("__err__", Rem, State);
                                                                        false ->
                                                                            xa_typ_cont(
                                                                                case (Val =:= al_nth(2, Fr)) of
                                                                                    true -> al_nth(1, Fr);
                                                                                    false -> "vec"
                                                                                end,
                                                                                Rem,
                                                                                State
                                                                            )
                                                                    end;
                                                                    false -> case (Kind =:= 14) of
                                                                        true -> xa_typ_cont(xa_typ_ann_widen(al_nth(1, Fr), Val), Rem, State);
                                                                        false -> case (Kind =:= 15) of
                                                                            true -> xa_typ_cont(xa_rec_mono_get(Val, al_nth(1, Fr)), Rem, State);
                                                                            false -> case (Kind =:= 16) of
                                                                                true -> K = xa_vlu_mono_vec_kind(Val),
                                                                                case is_list(K) of
                                                                                    true -> xa_typ_cont(K, Rem, State);
                                                                                    false -> case (not al_null(al_nth(1, Fr))) of
                                                                                        true -> xa_typ_eval(al_nth(1, Fr), al_nth(2, Fr), al_cons([16, nil, nil], Rem), State);
                                                                                        false -> xa_typ_cont(0, Rem, State)
                                                                                    end
                                                                                end;
                                                                                false -> xa_typ_cont(0, Rem, State)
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

%% Evaluates `xa-typ-eval` and maps unreachable `"__err__"` bottom results back to `0` (`any`).
xa_typ_infer_val(Expr, Env, State) ->
    R = xa_typ_eval(Expr, Env, nil, State),
    case (R =:= "__err__") of
        true -> 0;
        false -> R
    end.

%% Merges declared `i64` parameter types with inferred fixparam flags so codegen treats either as proven fixnum.
xa_typ_merge_fp_flags(Ptypes, Pflags, Acc) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pt = al_car(Ptypes),
            Pf = case (Pflags =:= nil orelse Pflags =:= []) of
                true -> 0;
                false -> al_car(Pflags)
            end,
            Nf = case ((Pt =:= 1) orelse (Pf =:= 1)) of
                true -> 1;
                false -> 0
            end,
            xa_typ_merge_fp_flags(
                al_cdr(Ptypes),
                case (Pflags =:= nil orelse Pflags =:= []) of
                    true -> nil;
                    false -> al_cdr(Pflags)
                end,
                al_cons(Nf, Acc)
            )
    end.

%% Checks whether a fixparam flag list contains at least one proven fixnum (`1`) parameter.
xa_typ_has_one_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= 1) of
            true -> true;
            false -> xa_typ_has_one_p(al_cdr(Xs))
        end
    end.

%% Refines untyped (`0`) parameter slots in `ftypes` to `1` (`i64`) whenever inter-procedural fixparam
%% inference proved them fixnum.
xa_typ_enrich_ptypes(Ptypes, Pflags, Acc) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pt = al_car(Ptypes),
            Pf = case (Pflags =:= nil orelse Pflags =:= []) of
                true -> 0;
                false -> al_car(Pflags)
            end,
            Nt = case ((Pt =:= 0) andalso (Pf =:= 1)) of
                true -> 1;
                false -> Pt
            end,
            xa_typ_enrich_ptypes(
                al_cdr(Ptypes),
                case (Pflags =:= nil orelse Pflags =:= []) of
                    true -> nil;
                    false -> al_cdr(Pflags)
                end,
                al_cons(Nt, Acc)
            )
    end.

%% Converts a fixparam flag list (`1`/`0`) into a gradual parameter-type list for functions lacking explicit
%% annotations.
xa_typ_flags_to_ptypes(Pflags, Acc) ->
    case (Pflags =:= nil orelse Pflags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_typ_flags_to_ptypes(
                al_cdr(Pflags),
                al_cons(case (al_car(Pflags) =:= 1) of
                    true -> 1;
                    false -> 0
                end, Acc)
            )
    end.

%% Synchronizes `ftypes` and `xcmfixparams` bidirectionally across all functions so declared `i64` params
%% and inferred fixparams reinforce each other.
xa_typ_sync_fix_loop(Names, Funs, Ftypes, Fixp) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Ftypes, Fixp);
        false ->
            Fn = al_car(Names),
            Fhit = xa_sb_get_val(Fn, Ftypes),
            Pflags = xa_sb_get_val(Fn, Fixp),
            case (not (Fhit =:= nil orelse Fhit =:= [])) of
                true -> Ptypes = al_car(Fhit),
                Ret = al_cdr(Fhit),
                Mflags = xa_typ_merge_fp_flags(Ptypes, Pflags, nil),
                Nfixp = case al_truthy(xa_typ_has_one_p(Mflags)) of
                    true -> xa_sb_put(Fn, Mflags, Fixp);
                    false -> Fixp
                end,
                Eptypes = case (Pflags =:= nil orelse Pflags =:= []) of
                    true -> Ptypes;
                    false -> xa_typ_enrich_ptypes(Ptypes, Pflags, nil)
                end,
                Nftypes = case (Pflags =:= nil orelse Pflags =:= []) of
                    true -> Ftypes;
                    false -> xa_sb_put(Fn, al_cons(Eptypes, Ret), Ftypes)
                end,
                xa_typ_sync_fix_loop(al_cdr(Names), Funs, Nftypes, Nfixp);
                false -> case (not (Pflags =:= nil orelse Pflags =:= [])) of
                    true -> case al_truthy(xa_typ_has_one_p(Pflags)) of
                        true ->
                            Nptypes = xa_typ_flags_to_ptypes(Pflags, nil),
                            xa_typ_sync_fix_loop(al_cdr(Names), Funs, xa_sb_put(Fn, al_cons(Nptypes, 0), Ftypes), Fixp);
                        false -> xa_typ_sync_fix_loop(al_cdr(Names), Funs, Ftypes, Fixp)
                    end;
                    false -> xa_typ_sync_fix_loop(al_cdr(Names), Funs, Ftypes, Fixp)
                end
            end
    end.

%% Reuse mutability facts across the gradual passes, generic inference, and bottom-flag probes.
xa_typ_build_msets(Names, Funs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Names),
            Body = al_nth(3, maps:get(Fn, Funs, nil)),
            Ms = case (Body =:= nil orelse Body =:= []) of
                true -> nil;
                false -> xa_typ_scan_mset_loop(Body, nil)
            end,
            xa_typ_build_msets(
                al_cdr(Names),
                Funs,
                case (Ms =:= nil orelse Ms =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Fn, Ms)
                end
            )
    end.

%% Runs one inter-procedural gradual return-type inference pass over functions whose return type is still `0` (`any`).
xa_typ_infer_round(Names, Funs, Ftypes, Stypes, Msets) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Ftypes;
        false ->
            Fn = al_car(Names),
            Fhit = xa_sb_get_val(Fn, Ftypes),
            Ptypes = case (Fhit =:= nil orelse Fhit =:= []) of
                true -> nil;
                false -> al_car(Fhit)
            end,
            Ret = case (Fhit =:= nil orelse Fhit =:= []) of
                true -> 0;
                false -> al_cdr(Fhit)
            end,
            case (not (Ret =:= 0)) of
                true -> xa_typ_infer_round(al_cdr(Names), Funs, Ftypes, Stypes, Msets);
                false ->
                    Frec = xa_sb_get_val(Fn, Funs),
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    case (Body =:= nil orelse Body =:= []) of
                        true -> xa_typ_infer_round(al_cdr(Names), Funs, Ftypes, Stypes, Msets);
                        false ->
                            Mset = maps:get(Fn, Msets, nil),
                            Env0 = xa_typ_env_bind_params(Params, Ptypes, nil),
                            State = [Fn, Ftypes, Stypes, Mset, true, Funs],
                            Inf = xa_typ_infer_val(xa_typ_last_expr(Body), Env0, State),
                            case ((Inf =:= 0) orelse (Inf =:= "nil")) of
                                true -> xa_typ_infer_round(al_cdr(Names), Funs, Ftypes, Stypes, Msets);
                                false ->
                                    Nptypes = case (Ptypes =:= nil orelse Ptypes =:= []) of
                                        true -> xa_typ_mk_zeros(xa_list_len(Params), nil);
                                        false -> Ptypes
                                    end,
                                    xa_typ_infer_round(al_cdr(Names), Funs, xa_sb_put(Fn, al_cons(Nptypes, Inf), Ftypes), Stypes, Msets)
                            end
                    end
            end
    end.

%% Expected argument-type table for `f32-vec`, `i32-vec`, and `u8-vec` builtins indexed by call arity and
%% argument position.
xa_typ_builtin_vec3_arg(Hn, Argc, Idx) ->
    case (((Argc =:= 1) andalso al_truthy(xa_str_in(Hn, "f32-vec-len", "f32-vec-sum"))) orelse
        ((Argc =:= 2) andalso al_truthy(xa_str_in(Hn, "f32-vec-dot", "f32-vec-add")))) of
        true -> "f32-vec";
        false -> case ((Argc =:= 2) andalso (Hn =:= "f32-vec-scale")) of
            true -> case (Idx =:= 0) of
                true -> "f32-vec";
                false -> 0
            end;
            false -> case (((Argc =:= 2) andalso (Hn =:= "f32-vec-ref")) orelse
                ((Argc =:= 3) andalso (Hn =:= "f32-vec-set"))) of
                true -> case (Idx =:= 0) of
                    true -> "f32-vec";
                    false -> case (Idx =:= 1) of
                        true -> 1;
                        false -> 0
                    end
                end;
                false -> case ((Argc =:= 2) andalso (Hn =:= "f32-vec-make")) of
                    true -> case (Idx =:= 0) of
                        true -> 1;
                        false -> 0
                    end;
                    false -> case (((Argc =:= 1) andalso al_truthy(xa_str_in(Hn, "i32-vec-len", "i32-vec-sum"))) orelse
                        ((Argc =:= 2) andalso al_truthy(xa_str_in(Hn, "i32-vec-add", "i32-vec-dot")))) of
                        true -> "i32-vec";
                        false -> case (((Argc =:= 2) andalso (Hn =:= "i32-vec-ref")) orelse
                            ((Argc =:= 3) andalso (Hn =:= "i32-vec-set"))) of
                            true -> case (Idx =:= 0) of
                                true -> "i32-vec";
                                false -> 1
                            end;
                            false -> case ((Argc =:= 2) andalso (Hn =:= "i32-vec-make")) of
                                true -> 1;
                                false -> case ((Argc =:= 1) andalso al_truthy(xa_str_in(Hn, "u8-vec-len", "u8-vec-sum"))) of
                                    true -> "u8-vec";
                                    false -> case (((Argc =:= 2) andalso
                                            al_truthy(xa_str_in(Hn, "u8-vec-ref", "u8-vec-u16-at", "u8-vec-u32-at", "u8-vec-u56-at"))) orelse
                                        ((Argc =:= 3) andalso
                                            al_truthy(xa_str_in(Hn, "u8-vec-set", "u8-vec-set-u16", "u8-vec-set-u32", "u8-vec-set-u56", "u8-vec-find"))) orelse
                                        ((Argc =:= 4) andalso (Hn =:= "u8-vec-fill"))) of
                                        true -> case (Idx =:= 0) of
                                            true -> "u8-vec";
                                            false -> 1
                                        end;
                                        false -> case ((Argc =:= 2) andalso (Hn =:= "u8-vec-make")) of
                                            true -> 1;
                                            false -> case ((Argc =:= 3) andalso (Hn =:= "u8-vec-copy-str")) of
                                                true -> case (Idx =:= 0) of
                                                    true -> "u8-vec";
                                                    false -> case (Idx =:= 1) of
                                                        true -> 1;
                                                        false -> "str"
                                                    end
                                                end;
                                                false -> case ((Argc =:= 5) andalso (Hn =:= "u8-vec-copy-str-2d")) of
                                                    true -> case (Idx =:= 0) of
                                                        true -> "u8-vec";
                                                        false -> case (Idx =:= 4) of
                                                            true -> "str";
                                                            false -> 1
                                                        end
                                                    end;
                                                    false -> case ((Argc =:= 5) andalso al_truthy(xa_str_in(Hn, "u8-vec-copy", "u8-vec-eq-range"))) of
                                                        true -> case ((Idx =:= 0) orelse (Idx =:= 2)) of
                                                            true -> "u8-vec";
                                                            false -> 1
                                                        end;
                                                        false -> case ((Argc =:= 6) andalso (Hn =:= "u8-vec-lut256")) of
                                                            true -> case ((Idx =:= 0) orelse (Idx =:= 2) orelse (Idx =:= 4)) of
                                                                true -> "u8-vec";
                                                                false -> 1
                                                            end;
                                                            false -> case ((Argc =:= 6) andalso (Hn =:= "u8-vec-swizzle4")) of
                                                                true -> case ((Idx =:= 0) orelse (Idx =:= 2)) of
                                                                    true -> "u8-vec";
                                                                    false -> 1
                                                                end;
                                                                false -> case ((Argc =:= 7) andalso (Hn =:= "u8-vec-deinterleave")) of
                                                                    true -> case ((Idx =:= 0) orelse (Idx =:= 3)) of
                                                                        true -> "u8-vec";
                                                                        false -> 1
                                                                    end;
                                                                    false -> case ((Argc =:= 7) andalso (Hn =:= "u8-vec-interleave")) of
                                                                        true -> case ((Idx =:= 0) orelse (Idx =:= 2)) of
                                                                            true -> "u8-vec";
                                                                            false -> 1
                                                                        end;
                                                                        false -> case ((Argc =:= 8) andalso (Hn =:= "u8-vec-blit-2d")) of
                                                                            true -> case ((Idx =:= 0) orelse (Idx =:= 3)) of
                                                                                true -> "u8-vec";
                                                                                false -> 1
                                                                            end;
                                                                            false -> case ((Argc =:= 8) andalso (Hn =:= "u8-vec-byte-op")) of
                                                                                true -> case (Idx =:= 1) of
                                                                                    true -> "u8-vec";
                                                                                    false -> case ((Idx =:= 3) orelse (Idx =:= 5)) of
                                                                                        true -> 0;
                                                                                        false -> 1
                                                                                    end
                                                                                end;
                                                                                false -> case ((Argc =:= 8) andalso (Hn =:= "u8-vec-macc-u8")) of
                                                                                    true -> case (Idx =:= 1) of
                                                                                        true -> 1;
                                                                                        false -> case ((Idx =:= 6) orelse (Idx =:= 7)) of
                                                                                            true -> "i64-vec";
                                                                                            false -> "u8-vec"
                                                                                        end
                                                                                    end;
                                                                                    false -> case ((Argc =:= 8) andalso (Hn =:= "u8-vec-resample-h")) of
                                                                                        true -> case (Idx =:= 0) of
                                                                                            true -> "i32-vec";
                                                                                            false -> case (Idx =:= 2) of
                                                                                                true -> "u8-vec";
                                                                                                false -> case ((Idx =:= 1) orelse (Idx =:= 3)) of
                                                                                                    true -> 1;
                                                                                                    false -> "i64-vec"
                                                                                                end
                                                                                            end
                                                                                        end;
                                                                                        false -> case ((Argc =:= 8) andalso (Hn =:= "u8-vec-resample-v16")) of
                                                                                            true -> case (Idx =:= 0) of
                                                                                                true -> "u8-vec";
                                                                                                false -> case (Idx =:= 2) of
                                                                                                    true -> "i32-vec";
                                                                                                    false -> case ((Idx =:= 1) orelse (Idx =:= 3)) of
                                                                                                        true -> 1;
                                                                                                        false -> "i64-vec"
                                                                                                    end
                                                                                                end
                                                                                            end;
                                                                                            false -> case ((Argc =:= 9) andalso (Hn =:= "u8-vec-png-unfilter-row")) of
                                                                                                true -> case ((Idx =:= 2) orelse (Idx =:= 6)) of
                                                                                                    true -> "u8-vec";
                                                                                                    false -> case (Idx =:= 4) of
                                                                                                        true -> 0;
                                                                                                        false -> 1
                                                                                                    end
                                                                                                end;
                                                                                                false -> case ((Argc =:= 6) andalso (Hn =:= "u8-vec-vp8-lpf")) of
                                                                                                    true -> case (Idx =:= 1) of
                                                                                                        true -> "u8-vec";
                                                                                                        false -> 1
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

%% Recognize the arity of each strbuf append for typing and ownership transfer.
xa_strbuf_update_p(Hn, Argc) ->
    case case (Argc =:= 2) of
        true ->
            case xa_str_in(Hn, "strbuf-push-byte!", "strbuf-push-str!", "strbuf-push-i64!") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_word_push_p(Hn) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_word_pushf_p(Hn)
                    end
            end;
        false -> nil
    end of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case (Argc =:= case (Hn =:= "strbuf-push-backref!") of
                true -> 3;
                false -> 4
            end) of
                true ->
                    xa_str_in(Hn, "strbuf-push-slice!", "strbuf-push-backref!");
                false -> nil
            end
    end.

%% Filters builtin signatures by initial byte before checking arity and argument position.
xa_typ_builtin_arg_type(Hn, Argc, Idx) ->
    case (al_len(Hn) =:= 0) of
        true -> 0;
        false ->
            case al_at(Hn, 0) of
                101 -> case ((Argc =:= 1) andalso (Hn =:= "ext-bytes-from-str")) of
                    true -> "str";
                    false -> case ((Argc =:= 1) andalso (Hn =:= "ext-bytes-len")) of
                        true -> "ext-bytes";
                        false -> case ((Argc =:= 2) andalso
                            al_truthy(xa_str_in(
                                Hn,
                                "ext-bytes-u8-at",
                                "ext-bytes-u16-at",
                                "ext-bytes-u32-at",
                                "ext-bytes-i64-at",
                                "ext-bytes-u64-at"
                            ))) of
                            true -> case (Idx =:= 0) of
                                true -> "ext-bytes";
                                false -> 1
                            end;
                            false -> case ((Argc =:= 2) andalso (Hn =:= "ext-bytes-eq")) of
                                true -> "ext-bytes";
                                false -> case ((Argc =:= 3) andalso al_truthy(xa_str_in(Hn, "ext-bytes-slice", "ext-bytes-to-str"))) of
                                    true -> case (Idx =:= 0) of
                                        true -> "ext-bytes";
                                        false -> 1
                                    end;
                                    false -> case ((Argc =:= 3) andalso (Hn =:= "ext-bytes-eq-str-at")) of
                                        true -> case (Idx =:= 0) of
                                            true -> "ext-bytes";
                                            false -> case (Idx =:= 1) of
                                                true -> 1;
                                                false -> "str"
                                            end
                                        end;
                                        false -> case ((Argc =:= 4) andalso (Hn =:= "ext-bytes-crc32c")) of
                                            true -> case (Idx =:= 1) of
                                                true -> "ext-bytes";
                                                false -> 1
                                            end;
                                            false -> case ((Argc =:= 4) andalso (Hn =:= "ext-bytes-cmp-str-range")) of
                                                true -> case (Idx =:= 0) of
                                                    true -> "ext-bytes";
                                                    false -> case (Idx =:= 3) of
                                                        true -> "str";
                                                        false -> 1
                                                    end
                                                end;
                                                false -> case ((Argc =:= 4) andalso al_truthy(xa_str_in(Hn, "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at"))) of
                                                    true -> case (Idx =:= 0) of
                                                        true -> "ext-bytes";
                                                        false -> case (Idx =:= 2) of
                                                            true -> "f32-vec";
                                                            false -> 1
                                                        end
                                                    end;
                                                    false -> case ((Argc =:= 9) andalso (Hn =:= "ext-bytes-f32-dot-batch")) of
                                                        true -> case (Idx =:= 0) of
                                                            true -> "f32-vec";
                                                            false -> case (Idx =:= 1) of
                                                                true -> "ext-bytes";
                                                                false -> case (Idx =:= 5) of
                                                                    true -> "i32-vec";
                                                                    false -> case (Idx =:= 8) of
                                                                        true -> "f64-vec";
                                                                        false -> 1
                                                                    end
                                                                end
                                                            end
                                                        end;
                                                        false -> case ((Argc =:= 5) andalso (Hn =:= "ext-bytes-f32-certify-slab")) of
                                                            true -> case (Idx =:= 0) of
                                                                true -> "ext-bytes";
                                                                false -> 1
                                                            end;
                                                            false -> case ((Argc =:= 4) andalso (Hn =:= "ext-bytes-f32-beam-search")) of
                                                                true -> case (Idx =:= 0) of
                                                                    true -> "f32-vec";
                                                                    false -> case (Idx =:= 1) of
                                                                        true -> "ext-bytes";
                                                                        false -> case (Idx =:= 2) of
                                                                            true -> "i64-vec";
                                                                            false -> "f64-vec"
                                                                        end
                                                                    end
                                                                end;
                                                                false -> 0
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
                102 -> case ((Argc =:= 1) andalso (Hn =:= "ffi-ext-bytes-wrap")) of
                    true -> 1;
                    false -> case ((Argc =:= 3) andalso al_truthy(xa_str_in(Hn, "ffi-f64-dot-ptr", "ffi-f64-dot-norm-ptr"))) of
                        true -> "int";
                        false -> case (((Hn =:= "fx-") andalso ((Argc =:= 1) orelse (Argc =:= 2))) orelse
                            ((Argc =:= 2) andalso
                                al_truthy(xa_str_in(
                                    Hn,
                                    "fx+",
                                    "fx*",
                                    "fx/",
                                    "fxmod",
                                    "fx<",
                                    "fx>",
                                    "fx<=",
                                    "fx>=",
                                    "fx=",
                                    "fxand",
                                    "fxor",
                                    "fxxor",
                                    "fxshl",
                                    "fxshr",
                                    "fxmulhi"
                                )))) of
                            true -> 1;
                            false -> case (((Argc =:= 1) andalso
                                    al_truthy(xa_str_in(Hn, "f64sqrt", "f64-floor", "f64-ceil", "f64-trunc", "f64->int", "f64->str", "f64->bits"))) orelse
                                ((Argc =:= 2) andalso
                                    al_truthy(xa_str_in(Hn, "f64+", "f64-", "f64*", "f64/", "f64<", "f64>", "f64=")))) of
                                true -> "f64";
                                false -> case (((Argc =:= 1) andalso al_truthy(xa_str_in(Hn, "f64-vec-len", "f64-vec-sum"))) orelse
                                    ((Argc =:= 2) andalso al_truthy(xa_str_in(Hn, "f64-vec-dot", "f64-vec-add", "f64-vec-mul")))) of
                                    true -> "f64-vec";
                                    false -> case ((Argc =:= 2) andalso (Hn =:= "f64-vec-scale")) of
                                        true -> case (Idx =:= 0) of
                                            true -> "f64-vec";
                                            false -> "f64"
                                        end;
                                        false -> case ((Argc =:= 3) andalso (Hn =:= "f64-vec-set")) of
                                            true -> case (Idx =:= 0) of
                                                true -> "f64-vec";
                                                false -> case (Idx =:= 1) of
                                                    true -> 1;
                                                    false -> 0
                                                end
                                            end;
                                            false -> case ((Argc =:= 2) andalso (Hn =:= "f64-vec-ref")) of
                                                true -> case (Idx =:= 0) of
                                                    true -> "f64-vec";
                                                    false -> 1
                                                end;
                                                false -> case ((Argc =:= 2) andalso (Hn =:= "f64-vec-make")) of
                                                    true -> case (Idx =:= 0) of
                                                        true -> 1;
                                                        false -> 0
                                                    end;
                                                    false -> case ((Argc =:= 1) andalso (Hn =:= "force")) of
                                                        true -> "future";
                                                        false -> Ty = xa_typ_builtin_vec3_arg(Hn, Argc, Idx),
                                                        case (Ty =:= nil orelse Ty =:= []) of
                                                            true -> 0;
                                                            false -> Ty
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
                105 -> case ((Argc =:= 1) andalso al_truthy(xa_str_in(Hn, "i64-popcnt", "i64-ctz", "i64-clz"))) of
                    true -> "int";
                    false -> case ((Argc =:= 2) andalso (Hn =:= "i64-vec-make")) of
                        true -> 1;
                        false -> case ((Argc =:= 1) andalso al_truthy(xa_str_in(Hn, "i64-vec-len", "i64-vec-sum"))) of
                            true -> "i64-vec";
                            false -> case ((Argc =:= 2) andalso (Hn =:= "i64-vec-ref")) of
                                true -> case (Idx =:= 0) of
                                    true -> "i64-vec";
                                    false -> 1
                                end;
                                false -> case ((Argc =:= 3) andalso (Hn =:= "i64-vec-set")) of
                                    true -> case (Idx =:= 0) of
                                        true -> "i64-vec";
                                        false -> case (Idx =:= 1) of
                                            true -> 1;
                                            false -> "int"
                                        end
                                    end;
                                    false -> Ty_1 = xa_typ_builtin_vec3_arg(Hn, Argc, Idx),
                                    case (Ty_1 =:= nil orelse Ty_1 =:= []) of
                                        true -> 0;
                                        false -> Ty_1
                                    end
                                end
                            end
                        end
                    end
                end;
                117 -> Ty_2 = xa_typ_builtin_vec3_arg(Hn, Argc, Idx),
                case (Ty_2 =:= nil orelse Ty_2 =:= []) of
                    true -> xa_word_arg_type(Hn, Argc, Idx);
                    false -> Ty_2
                end;
                AlCase_1 when AlCase_1 =:= 98; AlCase_1 =:= 99; AlCase_1 =:= 104; AlCase_1 =:= 110; AlCase_1 =:= 115; AlCase_1 =:= 116 -> case ((Argc =:= 1) andalso (Hn =:= "strbuf-new")) of
                    true -> 1;
                    false -> case ((Argc =:= 1) andalso al_truthy(xa_str_in(Hn, "strbuf-to-str", "strbuf-len", "strbuf-clear!"))) of
                        true -> "strbuf";
                        false -> case al_truthy(xa_strbuf_update_p(Hn, Argc)) of
                            true -> case (Idx =:= 0) of
                                true -> "strbuf";
                                false -> case (Hn =:= "strbuf-push-i64!") of
                                    true -> 0;
                                    false -> case ((Idx =:= 1) andalso al_truthy(xa_str_in(Hn, "strbuf-push-str!", "strbuf-push-slice!"))) of
                                        true -> "str";
                                        false -> case al_truthy(xa_word_pushf_p(Hn)) of
                                            true -> "num";
                                            false -> case al_truthy(xa_word_push_p(Hn)) of
                                                true -> "int";
                                                false -> 1
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> case (((Argc =:= 4) andalso (Hn =:= "bytes-find-byte-in")) orelse
                                ((Argc =:= 3) andalso al_truthy(xa_str_in(Hn, "bytes-find-json-special", "bytes-skip-json-ws"))) orelse
                                ((Argc =:= 2) andalso (Hn =:= "bytes-find-html-special"))) of
                                true -> case (Idx =:= 0) of
                                    true -> "str";
                                    false -> 1
                                end;
                                false -> case ((Argc =:= 3) andalso (Hn =:= "bytes-span-eq")) of
                                    true -> case (Idx =:= 1) of
                                        true -> 1;
                                        false -> "str"
                                    end;
                                    false -> case (al_truthy(xa_str_in(Hn, "string-append", "cat")) orelse
                                        ((Argc =:= 2) andalso (Hn =:= "hmac-sha256")) orelse
                                        ((Argc =:= 1) andalso
                                            al_truthy(xa_str_in(Hn, "string-length", "string-downcase", "string-to-symbol", "sha256", "try-parse-lisp")))) of
                                        true -> "str";
                                        false -> case (((Argc =:= 2) andalso al_truthy(xa_str_in(Hn, "string-ref", "char-code-at", "byte"))) orelse
                                            ((Argc =:= 3) andalso al_truthy(xa_str_in(Hn, "substring", "sub")))) of
                                            true -> case (Idx =:= 0) of
                                                true -> "str";
                                                false -> 1
                                            end;
                                            false -> case ((Argc =:= 1) andalso (Hn =:= "symbol-to-string")) of
                                                true -> "sym";
                                                false -> case ((Argc =:= 1) andalso (Hn =:= "number-to-string")) of
                                                    true -> "int";
                                                    false -> case ((Argc =:= 2) andalso (Idx =:= 0) andalso (Hn =:= "send")) of
                                                        true -> "pid";
                                                        false -> case ((Argc =:= 2) andalso (Idx =:= 0) andalso (Hn =:= "has")) of
                                                            true -> "map";
                                                            false -> xa_word_arg_type(Hn, Argc, Idx)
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
                AlCase_2 when AlCase_2 =:= 100; AlCase_2 =:= 103; AlCase_2 =:= 109 -> case ((Argc =:= 1) andalso (Hn =:= "monitor")) of
                    true -> "pid";
                    false -> case ((Argc =:= 2) andalso (Hn =:= "mod")) of
                        true -> "int";
                        false -> case (((Argc =:= 1) andalso al_truthy(xa_str_in(Hn, "map-len", "map-keys"))) orelse
                            ((Argc =:= 2) andalso
                                ((Hn =:= "map-merge") orelse
                                    ((Idx =:= 0) andalso al_truthy(xa_str_in(Hn, "map-get", "get", "map-has", "map-del", "del"))))) orelse
                            ((Argc =:= 3) andalso
                                (Idx =:= 0) andalso
                                al_truthy(xa_str_in(Hn, "map-put", "map-get-or", "get-or"))) orelse
                            ((Argc =:= 3) andalso (Idx =:= 2) andalso (Hn =:= "map-fold"))) of
                            true -> "map";
                            false -> xa_typ_mut_bytes_arg_type(Hn, Argc, Idx)
                        end
                    end
                end;
                112 -> case (((Argc =:= 1) andalso (Hn =:= "pvec-len")) orelse
                    ((Argc =:= 2) andalso (Idx =:= 0) andalso al_truthy(xa_str_in(Hn, "pvec-ref", "pvec-push"))) orelse
                    ((Argc =:= 3) andalso (Idx =:= 0) andalso al_truthy(xa_str_in(Hn, "pvec-set", "pvec-get-or")))) of
                    true -> "pvec";
                    false -> case (((Argc =:= 2) andalso (Idx =:= 1) andalso (Hn =:= "pvec-ref")) orelse
                        ((Argc =:= 3) andalso (Idx =:= 1) andalso al_truthy(xa_str_in(Hn, "pvec-set", "pvec-get-or")))) of
                        true -> 1;
                        false -> case ((Argc =:= 2) andalso (Idx =:= 1) andalso (Hn =:= "pmap-vec")) of
                            true -> "vec";
                            false -> 0
                        end
                    end
                end;
                118 -> case ((Argc =:= 3) andalso (Hn =:= "vec-get-or")) of
                    true -> case (Idx =:= 0) of
                        true -> "vec";
                        false -> case (Idx =:= 1) of
                            true -> 1;
                            false -> 0
                        end
                    end;
                    false -> xa_word_arg_type(Hn, Argc, Idx)
                end;
                97 -> case ((Argc =:= 2) andalso (Idx =:= 1) andalso (Hn =:= "at")) of
                    true -> 1;
                    false -> xa_word_arg_type(Hn, Argc, Idx)
                end;
                _ -> 0
            end
    end.

%% Pushes a sequence of body expressions onto the bidirectional typecheck stack, passing `exp` only to the
%% final tail expression.
xa_typ_chk_push_seq(Exprs, Env, Exp, Stk) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Exprs)) of
            true -> al_cons([al_car(Exprs), Env, Exp], Stk);
            false -> xa_typ_chk_push_seq(al_cdr(Exprs), Env, Exp, al_cons([al_car(Exprs), Env, 0], Stk))
        end
    end.

%% Checks `let` initializers in outer scope and extends the type environment with inferred types of unmutated bindings.
xa_typ_chk_let_bnds(Bnds, Oenv, Cenv, State, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Cenv, Stk);
        false ->
            B = al_car(Bnds),
            Vn = al_str(xa_mac_bnd_var(B)),
            Rhs = al_nth(1, B),
            Tb = xa_typ_infer_val(Rhs, Oenv, State),
            Tbind = case al_null(xa_sb_has_p(Vn, al_nth(3, State))) of
                true -> Tb;
                false -> 0
            end,
            xa_typ_chk_let_bnds(
                al_cdr(Bnds),
                Oenv,
                xa_avl_put(Vn, Tbind, Cenv),
                State,
                al_cons([Rhs, Oenv, 0], Stk)
            )
    end.

%% Checks `let*` initializers sequentially while threading each unmutated binding's inferred type into
%% subsequent bindings.
xa_typ_chk_letstar_bnds(Bnds, Cenv, State, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Cenv, Stk);
        false ->
            B = al_car(Bnds),
            Vn = al_str(xa_mac_bnd_var(B)),
            Rhs = al_nth(1, B),
            Tb = xa_typ_infer_val(Rhs, Cenv, State),
            Tbind = case al_null(xa_sb_has_p(Vn, al_nth(3, State))) of
                true -> Tb;
                false -> 0
            end,
            xa_typ_chk_letstar_bnds(
                al_cdr(Bnds),
                xa_avl_put(Vn, Tbind, Cenv),
                State,
                al_cons([Rhs, Cenv, 0], Stk)
            )
    end.

%% Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
%% test's mono type minus `opt:` must be compatible with `exp`; a `nil`-typed test never takes the clause.
xa_typ_chk_test_only(Test, Env, Exp, State) ->
    case (Exp =:= 0) of
        true -> true;
        false ->
            Tr = case al_truthy(xa_typ_cond_catch_all_p(Test, Env, al_nth(5, State))) of
                true -> "bool";
                false -> xa_typ_eval(Test, Env, nil, State)
            end,
            Vt = case al_truthy(xa_typ_is_opt_p(Tr)) of
                true -> xa_typ_opt_inner(Tr);
                false -> Tr
            end,
            case ((Tr =:= "nil") orelse (Tr =:= "__err__")) of
                true -> true;
                false -> case al_truthy(xa_typ_compat_p(Vt, Exp)) of
                    true -> true;
                    false -> error(("Type error in " ++ (al_car(State) ++ (": return expected " ++ (xa_typ_name(Exp) ++ (", got " ++ xa_typ_name(Vt)))))))
                end
            end
    end.

%% Checks each reachable `cond` test and body with facts from preceding tests and its own guard, stopping after a
%% catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
xa_typ_chk_cond_cls(Cls, Env, Exp, Stk, State, Exh) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case (al_truthy(Exh) orelse (Exp =:= 0)) of
                true -> Stk;
                false -> al_cons([nil, Env, Exp], Stk)
            end;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_typ_chk_cond_cls(al_cdr(Cls), Env, Exp, Stk, State, Exh);
                false ->
                    Test = al_car(Cl),
                    TestStk = al_cons([Test, Env, 0], Stk),
                    Branch = xa_typ_f64_test_env(Test, true, Env, State),
                    Next = xa_typ_f64_test_env(Test, nil, Env, State),
                    BodyStk = case al_truthy(Branch) of
                        true ->
                            case al_null(al_cdr(Cl)) of
                                true ->
                                    _Ok = xa_typ_chk_test_only(Test, Env, Exp, State),
                                    TestStk;
                                false -> xa_typ_chk_push_seq(al_cdr(Cl), al_cdr(Branch), Exp, TestStk)
                            end;
                        false -> TestStk
                    end,
                    case ((Next =:= nil orelse Next =:= []) orelse
                        al_truthy(xa_typ_cond_catch_all_p(Test, Env, al_nth(5, State)))) of
                        true -> BodyStk;
                        false ->
                            xa_typ_chk_cond_cls(
                                al_cdr(Cls),
                                al_cdr(Next),
                                Exp,
                                BodyStk,
                                State,
                                case Exh of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_typ_cond_local_never_nil_p(Test, Env, State, true)
                                end
                            )
                    end
            end
    end.

%% Pushes all `case` clause body sequences checked against `exp` onto the typecheck stack,
%% checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
xa_typ_chk_case_cls(Cls, Hasdef, Env, Exp, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case (al_truthy(Hasdef) orelse (Exp =:= 0)) of
                true -> Stk;
                false -> al_cons([nil, Env, Exp], Stk)
            end;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_typ_chk_case_cls(al_cdr(Cls), Hasdef, Env, Exp, Stk);
                false ->
                    Nd = case Hasdef of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_pairp(al_cdr(Cl)) of true -> xa_case_is_def_head_p(al_car(Cl)); false -> nil end
                    end,
                    S1 = case al_null(al_cdr(Cl)) of
                        true ->
                            case (Exp =:= 0) of
                                true -> Stk;
                                false -> al_cons([nil, Env, Exp], Stk)
                            end;
                        false -> xa_typ_chk_push_seq(al_cdr(Cl), Env, Exp, Stk)
                    end,
                    xa_typ_chk_case_cls(al_cdr(Cls), Nd, Env, Exp, S1)
            end
    end.

%% Pushes a list of expressions onto the typecheck stack with unconstrained (`0`) expected return type.
xa_typ_chk_push_all0(Exprs, Env, Stk) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Stk;
        false -> xa_typ_chk_push_all0(al_cdr(Exprs), Env, al_cons([al_car(Exprs), Env, 0], Stk))
    end.

%% Defers an `opt:*` mismatch against a nil-accepting target to `xa-gtyp-check-mod-lim` when `?has_gen` is set,
%% because flow-sensitive nullable narrowing runs in `xa-gtyp-check-mod-lim` rather than the legacy mono pass.
xa_typ_opt_defer_p(Ta, Exp, Stypes) ->
    case al_truthy(xa_typ_opt_like_p(Ta)) of
        true ->
            case (al_truthy(xa_typ_opt_like_p(Exp)) orelse
                (Exp =:= "nil") orelse
                (Exp =:= "bool") orelse
                (Exp =:= "list")) of
                true ->
                    case (not (Stypes =:= nil orelse Stypes =:= [])) of
                        true ->
                            xa_sb_has_p(" ?has_gen", Stypes);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Recognizes both nullable runtime descriptor forms: the `"opt:<inner>"` string and the `(opt . inner)` pair.
xa_typ_opt_like_p(Tp) ->
    case xa_typ_is_opt_p(Tp) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= opt))
    end.

%% Verifies every call argument's inferred gradual type is compatible with the callee's declared parameter type.
xa_typ_chk_fn_args(Hn, Args, Ptypes, Env, State) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Ptypes =:= nil orelse Ptypes =:= [])) of
        true -> true;
        false ->
            Tk = al_car(Ptypes),
            case (Tk =:= 0) of
                true -> xa_typ_chk_fn_args(Hn, al_cdr(Args), al_cdr(Ptypes), Env, State);
                false ->
                    Ta = xa_typ_infer_val(al_car(Args), Env, State),
                    case (al_truthy(xa_typ_compat_p(Ta, Tk)) orelse
                        al_truthy(xa_typ_opt_defer_p(Ta, Tk, al_nth(2, State)))) of
                        true -> xa_typ_chk_fn_args(Hn, al_cdr(Args), al_cdr(Ptypes), Env, State);
                        false -> error(("Type error in " ++ (al_car(State) ++ (": argument to " ++ (Hn ++ (" expected " ++ (xa_typ_name(Tk) ++ (", got " ++ xa_typ_name(Ta)))))))))
                    end
            end
    end.

%% Tests whether a non-generic gradual type is statically known to be non-numeric (unwrapping `opt:` for coarse legacy checking).
xa_typ_non_num_p(Ta0) ->
    Ta = case al_truthy(xa_typ_is_opt_p(Ta0)) of
        true -> xa_typ_opt_inner(Ta0);
        false -> Ta0
    end,
    case al_truthy(xa_norm_or_desc_p(Ta)) of
        true -> xa_typ_non_num_all_p(al_cdr(Ta));
        false -> case ((is_list(Ta) andalso Ta =/= []) andalso (al_car(Ta) =:= opt)) of
            true -> xa_typ_non_num_p(al_cdr(Ta));
            false -> ((not (Ta =:= 0)) andalso
                (not (Ta =:= 1)) andalso
                (not (Ta =:= "i64b")) andalso
                (not (Ta =:= "int")) andalso
                (not (Ta =:= "num")) andalso
                (not (Ta =:= "f64")) andalso
                (not (Ta =:= "__err__")))
        end
    end.

%% Tests whether EVERY member of a closed-union descriptor is non-numeric. The legacy mono pass stays
%% permissive on a union that still has a numeric member, because flow-sensitive narrowing
%% (`(if (numberp x) (+ x 1) 0)`) is proved by `xa-gtyp-check-mod-lim`, which rejects the un-narrowed call.
xa_typ_non_num_all_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_null(xa_typ_non_num_p(al_car(Ms))) of
            true -> nil;
            false -> case al_null(al_cdr(Ms)) of
                true -> true;
                false -> xa_typ_non_num_all_p(al_cdr(Ms))
            end
        end
    end.

%% Tests whether a non-generic gradual type is statically known not to be a pair or list (unwrapping `opt:` for coarse legacy
%% checking); `"nil"` is the empty list, so `(car nil)` / `(cdr nil)` stay legal and return `nil`.
xa_typ_non_pair_p(Ta0) ->
    Ta = case al_truthy(xa_typ_is_opt_p(Ta0)) of
        true -> xa_typ_opt_inner(Ta0);
        false -> Ta0
    end,
    case al_truthy(xa_norm_or_desc_p(Ta)) of
        true -> xa_typ_non_pair_all_p(al_cdr(Ta));
        false -> case ((is_list(Ta) andalso Ta =/= []) andalso (al_car(Ta) =:= opt)) of
            true -> xa_typ_non_pair_p(al_cdr(Ta));
            false -> ((not (Ta =:= 0)) andalso
                (not (Ta =:= "__err__")) andalso
                (not (Ta =:= "nil")) andalso
                (not (Ta =:= "pair")) andalso
                (not (Ta =:= "list")))
        end
    end.

%% Tests whether EVERY member of a closed-union descriptor is a non-pair type. The legacy mono pass stays
%% permissive on a union that still has a pair/list member; `xa-gtyp-check-mod-lim` rejects the
%% un-narrowed `car` / `cdr` call and accepts the `pairp`-narrowed one.
xa_typ_non_pair_all_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_null(xa_typ_non_pair_p(al_car(Ms))) of
            true -> nil;
            false -> case al_null(al_cdr(Ms)) of
                true -> true;
                false -> xa_typ_non_pair_all_p(al_cdr(Ms))
            end
        end
    end.

%% Strips one or more leading `"opt:"` prefixes from a mono-pass type string, mapping `"i64"` back to `1`.
xa_typ_unwrap_opt_str(T0) ->
    case (is_list(T0) andalso (al_len(T0) >= 5) andalso (al_sub(T0, 0, 4) =:= "opt:")) of
        true ->
            Inner = al_sub(T0, 4, al_len(T0)),
            case (Inner =:= "i64") of
                true -> 1;
                false -> xa_typ_unwrap_opt_str(Inner)
            end;
        false -> T0
    end.

%% Unwraps `"opt:..."` on a non-mutated local variable in the else branch of an unshadowed `(null v)` / `(__xa_b_null v)` test.
xa_typ_null_else_env(Test, Env, State) ->
    case ((is_list(Test) andalso Test =/= []) andalso
        is_atom(al_car(Test)) andalso
        al_pairp(al_cdr(Test)) andalso
        al_null(al_cdr(al_cdr(Test))) andalso
        is_atom(al_nth(1, Test))) of
        true ->
            Rhn = al_str(al_car(Test)),
            Bn = xa_bi_name(Rhn),
            Unshad = case xa_bi_alias_p(Rhn) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (al_null(xa_sb_has_p(Rhn, Env)) andalso al_null(xa_sb_has_p(Rhn, al_nth(5, State))))
            end,
            case ((Bn =:= "null") andalso al_truthy(Unshad)) of
                true ->
                    Vn = al_str(al_nth(1, Test)),
                    Mset = al_nth(4, State),
                    Cur = case al_truthy(xa_sb_has_p(Vn, Mset)) of
                        true -> 0;
                        false -> xa_typ_env_get(Vn, Env)
                    end,
                    case (is_list(Cur) andalso (al_len(Cur) >= 5) andalso (al_sub(Cur, 0, 4) =:= "opt:")) of
                        true -> xa_avl_put(Vn, xa_typ_unwrap_opt_str(Cur), Env);
                        false -> Env
                    end;
                false -> Env
            end;
        false -> Env
    end.

%% Refines local variable types to `"pair"` inside truthy branches guarded by unshadowed `(pairp v)` (including `and` conjunctions).
xa_typ_pairp_env_loop(Stk, Env, State) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Env;
        false ->
            C = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(C) andalso C =/= []) andalso is_atom(al_car(C)) andalso (al_str(al_car(C)) =:= "and")) of
                true -> xa_typ_pairp_env_loop(xa_rev_prepend(al_cdr(C), Rem), Env, State);
                false -> case ((is_list(C) andalso C =/= []) andalso
                    is_atom(al_car(C)) andalso
                    (xa_bi_name(al_str(al_car(C))) =:= "pairp") andalso
                    al_pairp(al_cdr(C)) andalso
                    al_null(al_cdr(al_cdr(C))) andalso
                    is_atom(al_nth(1, C))) of
                    true -> Rhn = al_str(al_car(C)),
                    Unshad = case xa_bi_alias_p(Rhn) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (al_null(xa_sb_has_p(Rhn, Env)) andalso al_null(xa_sb_has_p(Rhn, al_nth(5, State))))
                    end,
                    Vn = al_str(al_nth(1, C)),
                    Mset = al_nth(4, State),
                    Cur = xa_typ_env_get(Vn, Env),
                    xa_typ_pairp_env_loop(
                        Rem,
                        case ((Unshad =:= nil orelse Unshad =:= []) orelse
                            al_truthy(xa_sb_has_p(Vn, Mset)) orelse
                            (Cur =:= "pair") orelse
                            (Cur =:= "list")) of
                            true -> Env;
                            false -> xa_avl_put(Vn, "pair", Env)
                        end,
                        State
                    );
                    false -> xa_typ_pairp_env_loop(Rem, Env, State)
                end
            end
    end.

%% Verifies every builtin call argument's inferred gradual type matches `xa-typ-bi-argk` (allowing
%% `"bool"` for `symbol-to-string` and rejecting known non-numeric / non-pair arguments).
xa_typ_chk_bi_args(Hn, Argc, Args, Idx, Env, State) ->
    case ((Idx =:= 0) andalso al_truthy(xa_vlu_bi_p(Hn, Argc))) of
        true -> xa_vlu_mono_chk_bi(Hn, Argc, Args, Env, State);
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> true;
            false -> Tk = xa_typ_bi_argk(Hn, Argc, Args, Idx, Env, State),
            case (not (Tk =:= 0)) of
                true -> Ta = xa_typ_infer_val(al_car(Args), Env, State),
                Ok = case ((Hn =:= "symbol-to-string") andalso (Argc =:= 1)) of
                    true ->
                        case xa_typ_compat_p(Ta, "sym") of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_typ_compat_p(Ta, "bool")
                        end;
                    false -> xa_typ_compat_p(Ta, Tk)
                end,
                case al_truthy(Ok) of
                    true -> xa_typ_chk_bi_args(Hn, Argc, al_cdr(Args), (Idx + 1), Env, State);
                    false -> error(("Type error in " ++ (al_car(State) ++ (": argument to " ++ (Hn ++ (" expected " ++ (xa_typ_name(Tk) ++ (", got " ++ xa_typ_name(Ta)))))))))
                end;
                false -> case al_truthy(xa_str_in(Hn, "+", "-", "*", "/", "<", "<=", ">", ">=")) of
                    true -> Ta_1 = xa_typ_infer_val(al_car(Args), Env, State),
                    case al_truthy(xa_typ_non_num_p(Ta_1)) of
                        true -> error(("Type error in " ++ (al_car(State) ++ (": argument to " ++ (Hn ++ (" expected numeric, got " ++ xa_typ_name(Ta_1)))))));
                        false -> xa_typ_chk_bi_args(Hn, Argc, al_cdr(Args), (Idx + 1), Env, State)
                    end;
                    false -> case (((Hn =:= "car") orelse (Hn =:= "cdr")) andalso
                        (Argc =:= 1) andalso
                        (not is_number(al_car(Args)))) of
                        true -> Ta_2 = xa_typ_infer_val(al_car(Args), Env, State),
                        case al_truthy(xa_typ_non_pair_p(Ta_2)) of
                            true -> error(("Type error in " ++ (al_car(State) ++ (": argument to " ++ (Hn ++ (" expected pair/list, got " ++ xa_typ_name(Ta_2)))))));
                            false -> xa_typ_chk_bi_args(Hn, Argc, al_cdr(Args), (Idx + 1), Env, State)
                        end;
                        false -> xa_typ_chk_bi_args(Hn, Argc, al_cdr(Args), (Idx + 1), Env, State)
                    end
                end
            end
        end
    end.

%% Verifies an expression's inferred gradual type is compatible with its expected return type `exp`
%% (skipping `"__err__"` and deferring `opt:*` narrowing mismatches to `xa-gtyp-check-mod-lim`).
xa_typ_chk_ret(Expr, Env, Exp, State) ->
    case (Exp =:= 0) of
        true -> true;
        false ->
            Tr = xa_typ_eval(Expr, Env, nil, State),
            case (Tr =:= "__err__") of
                true -> true;
                false -> case al_truthy(xa_typ_compat_p(Tr, Exp)) of
                    true -> true;
                    false -> case al_truthy(xa_typ_opt_defer_p(Tr, Exp, al_nth(2, State))) of
                        true -> true;
                        false -> error(("Type error in " ++ (al_car(State) ++ (": return expected " ++ (xa_typ_name(Exp) ++ (", got " ++ xa_typ_name(Tr)))))))
                    end
                end
            end
    end.

%% Bidirectional call-site checker validating return compatibility, callee/builtin argument types, and
%% recursively checking arguments.
xa_typ_chk_call(Hn, Args, Expr, Env, Exp, Rem, State) ->
    _Nt = xa_nt_chk_mono_call(Hn, Args, Expr, Env, Exp, State),
    Ok1 = case (Exp =:= 0) of
        true -> true;
        false -> xa_typ_chk_ret(Expr, Env, Exp, State)
    end,
    Ok2 = case al_null(xa_sb_has_p(Hn, Env)) of
        true ->
            Fhit = xa_sb_get_val(Hn, al_nth(1, State)),
            case (not (Fhit =:= nil orelse Fhit =:= [])) of
                true -> Ptypes = al_car(Fhit),
                case ((xa_list_len(Args) =:= xa_list_len(Ptypes)) andalso
                    al_null(case al_truthy(xa_rest_any_p(al_nth(2, State))) of
                        true ->
                            xa_sb_get((" ?rest:" ++ Hn), al_nth(2, State));
                        false -> nil
                    end)) of
                    true -> xa_typ_chk_fn_args(Hn, Args, Ptypes, Env, State);
                    false -> true
                end;
                false -> case al_null(xa_sb_has_p(Hn, al_nth(5, State))) of
                    true -> xa_typ_chk_bi_args(xa_bi_name(Hn), xa_list_len(Args), Args, 0, Env, State);
                    false -> true
                end
            end;
        false -> true
    end,
    case (al_truthy(Ok1) andalso al_truthy(Ok2)) of
        true -> xa_typ_chk_loop(xa_typ_chk_push_all0(Args, Env, Rem), State);
        false -> nil
    end.

%% Type-checks `__xa_setq` RHS compatibility against both the target variable's declared type and the
%% enclosing expected type.
xa_typ_chk_setq(Args, Env, Exp, Rem, State) ->
    Rhs = case al_pairp(al_cdr(Args)) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    Trhs = xa_typ_infer_val(Rhs, Env, State),
    Tv = case ((is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
        true -> xa_typ_env_get(al_str(al_car(Args)), Env);
        false -> 0
    end,
    case ((not (Tv =:= 0)) andalso (not al_truthy(xa_typ_compat_p(Trhs, Tv)))) of
        true -> error(("Type error in " ++ (al_car(State) ++ (": setq expected " ++ (xa_typ_name(Tv) ++ (", got " ++ xa_typ_name(Trhs)))))));
        false -> case ((not (Exp =:= 0)) andalso (not al_truthy(xa_typ_compat_p(Trhs, Exp)))) of
            true -> error(("Type error in " ++ (al_car(State) ++ (": return expected " ++ (xa_typ_name(Exp) ++ (", got " ++ xa_typ_name(Trhs)))))));
            false -> xa_typ_chk_loop(
                case al_pairp(al_cdr(Args)) of
                    true -> al_cons([Rhs, Env, 0], Rem);
                    false -> Rem
                end,
                State
            )
        end
    end.

%% Checks short-circuit operands with `f64p` and `(pairp v)` refinements from preceding tests.
xa_typ_chk_short_circuit(Args, Truth, Env, Stk, State) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Stk;
        false ->
            Test = al_car(Args),
            Next = xa_typ_f64_test_env(Test, Truth, Env, State),
            S1 = al_cons([Test, Env, 0], Stk),
            case al_truthy(Next) of
                true ->
                    Nenv = case al_truthy(Truth) of
                        true -> xa_typ_pairp_env_loop([Test], al_cdr(Next), State);
                        false -> al_cdr(Next)
                    end,
                    xa_typ_chk_short_circuit(al_cdr(Args), Truth, Nenv, S1, State);
                false -> S1
            end
    end.

%% Explicit-stack bidirectional gradual typechecker enforcing declared parameter, builtin, `setq`, and return types.
xa_typ_chk_loop(Stk, State) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Item = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Item),
            Env = al_nth(1, Item),
            Exp = al_nth(2, Item),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true ->
                    case (al_truthy(xa_nt_chk_sym_val(Expr, Env, al_nth(2, State))) andalso
                        ((Exp =:= 0) orelse al_truthy(xa_typ_chk_ret(Expr, Env, Exp, State)))) of
                        true -> xa_typ_chk_loop(Rem, State);
                        false -> nil
                    end;
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_typ_chk_loop(xa_typ_chk_push_all0(Expr, Env, Rem), State);
                        false ->
                            case Hd of
                                quote -> case ((Exp =:= 0) orelse al_truthy(xa_typ_chk_ret(Expr, Env, Exp, State))) of
                                    true -> xa_typ_chk_loop(Rem, State);
                                    false -> nil
                                end;
                                AlCase_1 when AlCase_1 =:= progn; AlCase_1 =:= 'with-arena' -> xa_typ_chk_loop(xa_typ_chk_push_seq(Args, Env, Exp, Rem), State);
                                'let' -> Res = xa_typ_chk_let_bnds(al_car(Args), Env, Env, State, Rem),
                                xa_typ_chk_loop(xa_typ_chk_push_seq(al_cdr(Args), al_car(Res), Exp, al_cdr(Res)), State);
                                'let*' -> Res_1 = xa_typ_chk_letstar_bnds(al_car(Args), Env, State, Rem),
                                xa_typ_chk_loop(xa_typ_chk_push_seq(al_cdr(Args), al_car(Res_1), Exp, al_cdr(Res_1)), State);
                                'mv-let' -> S1 = al_cons([al_nth(1, Args), Env, 0], Rem),
                                Nenv = xa_typ_env_shadow(al_car(Args), Env),
                                xa_typ_chk_loop(xa_typ_chk_push_seq(al_cdr(al_cdr(Args)), Nenv, Exp, S1), State);
                                lambda -> case al_truthy(xa_typ_chk_ret(Expr, Env, Exp, State)) of
                                    true ->
                                        Lh = xa_parse_lambda_hdr(Args),
                                        Nenv_1 = xa_typ_env_shadow(al_nth(1, Lh), Env),
                                        xa_typ_chk_loop(xa_typ_chk_push_all0(al_nth(4, Lh), Nenv_1, Rem), State);
                                    false -> nil
                                end;
                                'if' -> Yes = case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_typ_f64_test_env(al_car(Args), true, Env, State);
                                    false -> al_cons(true, Env)
                                end,
                                No = case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_typ_f64_test_env(al_car(Args), nil, Env, State);
                                    false -> al_cons(true, Env)
                                end,
                                Tenv = case (al_truthy(Yes) andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xa_typ_pairp_env_loop([al_car(Args)], al_cdr(Yes), State);
                                    false -> case al_truthy(Yes) of
                                        true -> al_cdr(Yes);
                                        false -> Env
                                    end
                                end,
                                Eenv = case (al_truthy(No) andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xa_typ_null_else_env(al_car(Args), al_cdr(No), State);
                                    false -> case al_truthy(No) of
                                        true -> al_cdr(No);
                                        false -> Env
                                    end
                                end,
                                S1_1 = case al_truthy(No) of
                                    true ->
                                        al_cons([
    case al_pairp(al_cdr(al_cdr(Args))) of
        true -> al_nth(2, Args);
        false -> nil
    end,
    Eenv,
    Exp
], Rem);
                                    false -> Rem
                                end,
                                S2 = case (al_truthy(Yes) andalso al_pairp(al_cdr(Args))) of
                                    true -> al_cons([al_nth(1, Args), Tenv, Exp], S1_1);
                                    false -> S1_1
                                end,
                                S3 = case (is_list(Args) andalso Args =/= []) of
                                    true -> al_cons([al_car(Args), Env, 0], S2);
                                    false -> S2
                                end,
                                xa_typ_chk_loop(S3, State);
                                AlCase_2 when AlCase_2 =:= 'and'; AlCase_2 =:= 'or' -> case al_truthy(xa_typ_chk_ret(Expr, Env, Exp, State)) of
                                    true -> xa_typ_chk_loop(xa_typ_chk_short_circuit(Args, (Hd =:= 'and'), Env, Rem, State), State);
                                    false -> nil
                                end;
                                'cond' -> xa_typ_chk_loop(xa_typ_chk_cond_cls(Args, Env, Exp, Rem, State, nil), State);
                                'case' -> S1_2 = case (is_list(Args) andalso Args =/= []) of
                                    true -> al_cons([al_car(Args), Env, 0], Rem);
                                    false -> Rem
                                end,
                                S2_1 = case al_pairp(al_cdr(Args)) of
                                    true -> xa_typ_chk_case_cls(
                                        al_cdr(Args),
                                        xa_nt_chk_case_mono(
                                            al_car(Args),
                                            al_cdr(Args),
                                            Env,
                                            State,
                                            xa_sym_case_exh_mono(al_car(Args), al_cdr(Args), Env, State)
                                        ),
                                        Env,
                                        Exp,
                                        S1_2
                                    );
                                    false -> case (Exp =:= 0) of
                                        true -> S1_2;
                                        false -> al_cons([nil, Env, Exp], S1_2)
                                    end
                                end,
                                xa_typ_chk_loop(S2_1, State);
                                error -> case (al_null(xa_sb_has_p("error", Env)) andalso al_null(xa_sb_has_p("error", al_nth(5, State)))) of
                                    true -> xa_typ_chk_loop(xa_typ_chk_push_all0(Args, Env, Rem), State);
                                    false -> xa_typ_chk_call("error", Args, Expr, Env, Exp, Rem, State)
                                end;
                                _ -> Hn = al_str(Hd),
                                case ((al_len(Hn) > 0) andalso (al_at(Hn, 0) =:= 95)) of
                                    true ->
                                        case (Hn =:= "__xa_vec_lit") of
                                            true -> case al_truthy(xa_typ_chk_ret(Expr, Env, Exp, State)) of
                                                true -> xa_typ_chk_loop(Rem, State);
                                                false -> nil
                                            end;
                                            false -> case (Hn =:= "__xa_contract_fail") of
                                                true -> xa_typ_chk_loop(xa_typ_chk_push_all0(Args, Env, Rem), State);
                                                false -> case (Hn =:= "__xa_uniq") of
                                                    true -> case al_truthy(xa_mty_marker_spec(Args)) of
                                                        true -> case al_truthy(xa_mty_legacy_inner_p(Args)) of
                                                            true -> xa_typ_chk_loop(al_cons([al_nth(1, Args), Env, Exp], Rem), State);
                                                            false -> xa_typ_chk_loop(Rem, State)
                                                        end;
                                                        false -> case al_truthy(xa_trdyn_mspec(Args)) of
                                                            true -> xa_typ_chk_loop(Rem, State);
                                                            false -> case (not al_null(xa_gtyp_mfld_spec(Args))) of
                                                                true -> case al_truthy(xa_typ_chk_ret(Expr, Env, Exp, State)) of
                                                                    true -> xa_typ_chk_loop(Rem, State);
                                                                    false -> nil
                                                                end;
                                                                false -> case (al_pairp(al_cdr(Args)) andalso
                                                                    al_pairp(al_cdr(al_cdr(Args))) andalso
                                                                    al_truthy(xa_cc_copy_tag_p(al_nth(2, Args)))) of
                                                                    true -> xa_typ_chk_loop(al_cons([al_nth(1, al_nth(2, Args)), Env, Exp], Rem), State);
                                                                    false -> case al_pairp(al_cdr(Args)) of
                                                                        true -> xa_typ_chk_loop(al_cons([al_nth(1, Args), Env, Exp], Rem), State);
                                                                        false -> xa_typ_chk_loop(Rem, State)
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end;
                                                    false -> case (Hn =:= "__xa_setq") of
                                                        true -> xa_typ_chk_setq(Args, Env, Exp, Rem, State);
                                                        false -> xa_typ_chk_call(Hn, Args, Expr, Env, Exp, Rem, State)
                                                    end
                                                end
                                            end
                                        end;
                                    false -> xa_typ_chk_call(Hn, Args, Expr, Env, Exp, Rem, State)
                                end
                            end
                    end
            end
    end.

%% Normalizes a gradual base type to the generic unifier's representation (`nil` for any,
%% `"i64"`/`"f64"`/canonical string, or `("?" inner)` for `"opt:..."`).
xa_gtyp_norm_base(T0) ->
    case ((T0 =:= nil orelse T0 =:= []) orelse (T0 =:= 0)) of
        true -> nil;
        false -> case (T0 =:= 1) of
            true -> "i64";
            false -> case is_list(T0) of
                true -> case (T0 =:= "any") of
                    true -> nil;
                    false -> case ((T0 =:= "i64") orelse (T0 =:= "fixnum")) of
                        true -> "i64";
                        false -> case (T0 =:= "int") of
                            true -> "int";
                            false -> case ((T0 =:= "num") orelse (T0 =:= "number")) of
                                true -> "num";
                                false -> case (T0 =:= "float") of
                                    true -> "f64";
                                    false -> case (T0 =:= "boolean") of
                                        true -> "bool";
                                        false -> case (T0 =:= "string") of
                                            true -> "str";
                                            false -> case (T0 =:= "symbol") of
                                                true -> "sym";
                                                false -> case (T0 =:= "vector") of
                                                    true -> "vec";
                                                    false -> case (T0 =:= "pvec") of
                                                        true -> "pvec";
                                                        false -> case (T0 =:= "function") of
                                                            true -> "fn";
                                                            false -> case al_truthy(xa_typ_is_vecn_p(T0)) of
                                                                true -> Vk = xa_typ_vecn_kind(T0),
                                                                Vl = xa_typ_vecn_len(T0),
                                                                case ((not (Vl =:= nil orelse Vl =:= [])) andalso
                                                                    (not al_truthy(xa_vlin_desc_suffix_p(xa_vecn_desc_suffix(T0))))) of
                                                                    true ->
                                                                        xa_gtyp_mk_vn(
                                                                            Vk,
                                                                            case (Vk =:= "vec") of
                                                                                true -> nil;
                                                                                false -> xa_vecn_packed_elem(Vk)
                                                                            end,
                                                                            Vl
                                                                        );
                                                                    false -> Vk
                                                                end;
                                                                false -> case al_truthy(xa_typ_is_tup_p(T0)) of
                                                                    true -> "vec";
                                                                    false -> case al_truthy(xa_typ_rec_code_p(T0)) of
                                                                        true -> xa_gtrec_from_code(T0);
                                                                        false -> case al_truthy(xa_typ_is_opt_p(T0)) of
                                                                            true -> In = xa_typ_opt_inner(T0),
                                                                            xa_gtyp_mk_opt(
                                                                                case (In =:= 1) of
                                                                                    true -> "i64";
                                                                                    false -> case al_truthy(xa_typ_rec_code_p(In)) of
                                                                                        true -> xa_gtrec_from_code(In);
                                                                                        false -> In
                                                                                    end
                                                                                end
                                                                            );
                                                                            false -> T0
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
                end;
                false -> case al_truthy(xa_norm_or_desc_p(T0)) of
                    true -> xa_gtyp_mk_or(xa_gtyp_norm_list(al_cdr(T0), nil));
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso
                        (al_car(T0) =:= opt) andalso
                        al_truthy(xa_norm_or_desc_p(al_cdr(T0)))) of
                        true -> xa_gtyp_mk_opt(xa_gtyp_mk_or(xa_gtyp_norm_list(al_cdr(al_cdr(T0)), nil)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Static type of an integer literal in the generic checker: a 61-bit fixnum is `i64`; a BigInt inside the
%% signed 64-bit range is `"i64b"` (compatible with `i64`, `int`, and `num`, never with non-numeric types or
%% nominal newtypes); anything wider is the exact `int`.
xa_gtyp_int_lit_type(X) ->
    case al_truthy(xa_fixnum_fits(X)) of
        true -> "i64";
        false -> case ((X >= -9223372036854775808) andalso (X =< 9223372036854775807)) of
            true -> "i64b";
            false -> "int"
        end
    end.

%% Constructs a normalized nullable generic type `("?" t0)` (or `("?" t0 'inf)` when `inf` is non-nil for
%% inferred branch-join nullability), collapsing `any`, `bool`, `list`, `(list T)`, heterogeneous lists, `nil`, and nested `(? ...)`.
xa_gtyp_mk_opt_k(T0, Inf) ->
    case (T0 =:= nil orelse T0 =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_ea_p(T0)) of
            true -> ["ea"];
            false -> case al_truthy(xa_gtyp_ja_p(T0)) of
                true -> xa_gtyp_mk_ja([T0, "nil"]);
                false -> case (T0 =:= "__err__") of
                    true -> "nil";
                    false -> case ((T0 =:= "bool") orelse (T0 =:= "list") orelse (T0 =:= "nil")) of
                        true -> T0;
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                            true -> case (al_truthy(Inf) andalso (not al_null(xa_nth_safe(2, T0)))) of
                                true -> T0;
                                false -> ["?", al_nth(1, T0)]
                            end;
                            false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "h")) andalso
                                (al_nth(1, T0) =:= "list")) of
                                true -> T0;
                                false -> case al_truthy(Inf) of
                                    true -> ["?", T0, inf];
                                    false -> ["?", T0]
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Constructs an explicit normalized nullable generic type `("?" t0)`.
xa_gtyp_mk_opt(T0) ->
    xa_gtyp_mk_opt_k(T0, nil).

%% Tail-recursive structural membership test deduplicating closed-union members.
xa_gtyp_or_member_p(M, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= M) of
            true -> true;
            false -> xa_gtyp_or_member_p(M, al_cdr(Xs))
        end
    end.

%% Adds one member to a closed-union accumulator `(reversed-members . nullable-flag)`, flattening nested
%% `("or" ...)` and join-synthesized `("ja" ...)`, extracting `"nil"` / `("?" T)` nullability, dropping bottom
%% and duplicates; explicit `("ea")` yields `'ea`, inferred `nil` yields `'any`, and an overflowing `"ja"` yields `'over`.
xa_gtyp_or_add(M, Acc) ->
    case (Acc =:= ea) of
        true -> Acc;
        false -> case al_truthy(xa_gtyp_ea_p(M)) of
            true -> ea;
            false -> case (Acc =:= any) of
                true -> Acc;
                false -> case (M =:= nil orelse M =:= []) of
                    true -> any;
                    false -> case (Acc =:= over) of
                        true -> Acc;
                        false -> case (M =:= "__err__") of
                            true -> Acc;
                            false -> case (M =:= "nil") of
                                true -> al_cons(al_car(Acc), true);
                                false -> case al_truthy(xa_gtyp_ja_p(M)) of
                                    true -> case (al_nth(1, M) =:= over) of
                                        true -> over;
                                        false -> xa_gtyp_or_add_list(al_nth(1, M), Acc)
                                    end;
                                    false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "?")) of
                                        true -> xa_gtyp_or_add(al_nth(1, M), al_cons(al_car(Acc), true));
                                        false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "or")) of
                                            true -> xa_gtyp_or_add_list(al_nth(1, M), Acc);
                                            false -> case al_truthy(xa_gtyp_or_member_p(M, al_car(Acc))) of
                                                true -> Acc;
                                                false -> al_cons(al_cons(M, al_car(Acc)), al_cdr(Acc))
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

%% Folds a member list into a closed-union accumulator.
xa_gtyp_or_add_list(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xa_gtyp_or_add_list(al_cdr(Ms), xa_gtyp_or_add(al_car(Ms), Acc))
    end.

%% Finalizes canonicalized union members into `T`, `("or" ms)` (or `("or" ms 'inf)` when `inf` is non-nil),
%% or their nullable `("?" ...)` wrapper.
xa_gtyp_mk_or_fin_k(Rs, Optp, Inf) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> case al_truthy(Optp) of
            true -> "nil";
            false -> nil
        end;
        false -> case al_null(al_cdr(Rs)) of
            true -> case al_truthy(Optp) of
                true -> xa_gtyp_mk_opt(al_car(Rs));
                false -> al_car(Rs)
            end;
            false -> U = case al_truthy(Inf) of
                true -> ["or", Rs, inf];
                false -> ["or", Rs]
            end,
            case al_truthy(Optp) of
                true -> xa_gtyp_mk_opt(U);
                false -> U
            end
        end
    end.

%% Finalizes canonicalized declared union members into `T`, `("or" ms)`, or their nullable `("?" ...)` wrapper.
xa_gtyp_mk_or_fin(Rs, Optp) ->
    xa_gtyp_mk_or_fin_k(Rs, Optp, nil).

%% Maximum member count of one canonical closed union; it bounds the member-by-member search the unifier
%% runs for union subtyping.
xa_gtyp_or_lim() ->
    32.

%% Raises the closed-union member-budget diagnostic, naming the enclosing function when `subst` records `" ?fn"`.
xa_gtyp_or_budget_err(Subst) ->
    Fn = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?fn", Subst, nil)
    end,
    error(case is_list(Fn) of
    true -> ("Type error in " ++ (Fn ++ ": closed union exceeds the member type budget"));
    false -> "Type error: closed union exceeds the member type budget"
end).

%% Constructs the canonical closed-union type of `ms` under `subst`, carrying optional `'inf` provenance and naming
%% the enclosing function on member-budget overflow.
xa_gtyp_mk_or_k_in(Ms, Inf, Subst) ->
    Acc = xa_gtyp_or_add_list(Ms, [nil]),
    case (Acc =:= ea) of
        true -> ["ea"];
        false -> case (Acc =:= any) of
            true -> nil;
            false -> case (Acc =:= over) of
                true -> xa_gtyp_or_budget_err(Subst);
                false -> Rs = lists:reverse(al_car(Acc)),
                case (xa_list_len(Rs) > xa_gtyp_or_lim()) of
                    true -> xa_gtyp_or_budget_err(Subst);
                    false -> xa_gtyp_mk_or_fin_k(Rs, al_cdr(Acc), Inf)
                end
            end
        end
    end.

%% Constructs the canonical closed-union type of `ms` under `subst` (naming the enclosing function on budget overflow).
xa_gtyp_mk_or_in(Ms, Subst) ->
    xa_gtyp_mk_or_k_in(Ms, nil, Subst).

%% Constructs the canonical closed-union type of `ms`, carrying the optional `'inf` provenance marker when
%% `inf` is non-nil (for inferred branch joins and narrowed symbol unions).
xa_gtyp_mk_or_k(Ms, Inf) ->
    xa_gtyp_mk_or_k_in(Ms, Inf, nil).

%% Constructs the canonical closed-union type of `ms`: flattened, deduplicated, `any`-absorbing, with
%% `"nil"` members hoisted into a surrounding `("?" ...)`.
xa_gtyp_mk_or(Ms) ->
    xa_gtyp_mk_or_k_in(Ms, nil, nil).

%% Tests whether `nil` is a value of some member of a closed union (`"nil"`, `"bool"`, a `list` of any
%% shape, or a nullable `(? T)` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
xa_gtyp_or_nil_ok_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case ((al_car(Ms) =:= "nil") orelse
            (al_car(Ms) =:= "bool") orelse
            (al_car(Ms) =:= "list") orelse
            (al_pairp(al_car(Ms)) andalso (al_car(al_car(Ms)) =:= "?")) orelse
            (al_pairp(al_car(Ms)) andalso
                ((al_car(al_car(Ms)) =:= "g") orelse (al_car(al_car(Ms)) =:= "h")) andalso
                (al_nth(1, al_car(Ms)) =:= "list"))) of
            true -> true;
            false -> xa_gtyp_or_nil_ok_p(al_cdr(Ms))
        end
    end.

%% Tests whether any member of a closed union is statically known not to be a vector-like value (including an
%% unrefined or non-vec rigid `("tp" ...)` parameter), so an un-narrowed union never reaches `vec-ref` / `vec-set`.
xa_gtyp_or_non_vec_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ms)) andalso
            (al_car(al_car(Ms)) =:= "tp") andalso
            (not al_truthy(xa_gtyp_vec_tp_p(al_car(Ms)))) andalso
            (not (is_list(xa_gtyp_tp_ref_kind(al_car(Ms))) andalso
                al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(al_car(Ms))))))) of
            true -> true;
            false -> case al_truthy(begin
                K = xa_gtyp_member_kind(al_car(Ms)),
                ((not (K =:= nil orelse K =:= [])) andalso al_null(xa_str_in(K, "vec", "tuple", "struct")))
            end) of
                true -> true;
                false -> xa_gtyp_or_non_vec_p(al_cdr(Ms))
            end
        end
    end.

%% Tests whether a dereferenced type term carries no length or index at all (`pid`, `future`, `strbuf`, a function
%% value), so `len` / `vec-len` / `at` never silently report `i64` for a value that traps at runtime.
xa_gtyp_no_len_p(T0) ->
    case (T0 =:= "pid") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (T0 =:= "future") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (T0 =:= "strbuf") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (is_list(T0) andalso T0 =/= []) of
                                        true ->
                                            case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                                                true ->
                                                    xa_str_in(al_nth(1, T0), "pid", "future");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Tests whether any member of a closed union carries no length or index, so an un-narrowed union never
%% reaches `len` / `at`.
xa_gtyp_or_non_len_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            K = xa_gtyp_member_kind(al_car(Ms)),
            ((not (K =:= nil orelse K =:= [])) andalso
                al_null(xa_str_in(
                    K,
                    "str",
                    "vec",
                    "tuple",
                    "struct",
                    "map",
                    "pvec",
                    "list",
                    "pair",
                    "slice",
                    "i64-vec",
                    "f64-vec",
                    "f32-vec",
                    "i32-vec",
                    "u8-vec",
                    "nil"
                )))
        end) of
            true -> true;
            false -> xa_gtyp_or_non_len_p(al_cdr(Ms))
        end
    end.

%% Tests whether any member of a closed union is a value the runtime `at` never indexes: besides the members
%% `xa-gtyp-or-non-len-p` rejects, a map (`at` traps; use `get`) or a persistent vector (use `pvec-ref`).
xa_gtyp_or_non_idx_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ms)) andalso
            (al_car(al_car(Ms)) =:= "tp") andalso
            (not al_truthy(xa_str_in(
                xa_gtyp_tp_ref_kind(al_car(Ms)),
                "vec",
                "str",
                "pair",
                "nil",
                "slice",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec"
            ))) andalso
            (not (is_list(xa_gtyp_tp_ref_kind(al_car(Ms))) andalso
                al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(al_car(Ms))))))) of
            true -> true;
            false -> case al_truthy(begin
                K = xa_gtyp_member_kind(al_car(Ms)),
                ((not (K =:= nil orelse K =:= [])) andalso
                    al_null(xa_str_in(
                        K,
                        "str",
                        "vec",
                        "tuple",
                        "struct",
                        "list",
                        "pair",
                        "slice",
                        "i64-vec",
                        "f64-vec",
                        "f32-vec",
                        "i32-vec",
                        "u8-vec",
                        "nil"
                    )))
            end) of
                true -> true;
                false -> xa_gtyp_or_non_idx_p(al_cdr(Ms))
            end
        end
    end.

%% Recognizes the canonical closed-union generic type term `("or" (m1 m2 ...))`.
xa_gtyp_or_p(Tp) ->
    ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "or") andalso al_pairp(al_nth(1, Tp))).

%% Constructs a 3-elem `("fn" ps r)` when effect is unconstrained (`nil`) or a 4-elem `("fn" ps r eff)` otherwise.
xa_gtyp_mk_fn(Fps, Fret, Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> ["fn", Fps, Fret];
        false -> ["fn", Fps, Fret, Eff]
    end.

%% Returns the optional 4th effect slot `("eff" mask evars)` of a function type term, or `nil` if unconstrained.
xa_gtyp_fn_eff(Ft) ->
    case ((is_list(Ft) andalso Ft =/= []) andalso (al_car(Ft) =:= "fn")) of
        true -> xa_nth_safe(3, Ft);
        false -> nil
    end.

%% Formats a parsed effect `("eff" mask evars)` into readable surface syntax (`()`, `!io`, `!e`, `(!io !e)`).
xa_gtyp_fmt_eff_items(Cs, Evs, Acc) ->
    case (not (Cs =:= nil orelse Cs =:= [])) of
        true -> xa_gtyp_fmt_eff_items(al_cdr(Cs), Evs, al_cons(("!" ++ al_car(Cs)), Acc));
        false -> case (not (Evs =:= nil orelse Evs =:= [])) of
            true -> Ev = al_car(Evs),
            xa_gtyp_fmt_eff_items(
                nil,
                al_cdr(Evs),
                al_cons(case is_list(Ev) of
                    true -> ("!" ++ Ev);
                    false -> "!e?"
                end, Acc)
            );
            false -> lists:reverse(Acc)
        end
    end.

%% Joins a non-empty list of formatted effect tokens with spaces inside parentheses.
xa_gtyp_fmt_eff_join(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (Acc ++ ")");
        false ->
            Sep = case (al_len(Acc) =:= 1) of
                true -> "";
                false -> " "
            end,
            xa_gtyp_fmt_eff_join(al_cdr(Xs), (Acc ++ (Sep ++ al_car(Xs))))
    end.

%% Pretty-prints an effect term `("eff" mask evars)` for type and capability diagnostics (formatting `nil` as `"dynamic"`).
xa_gtyp_fmt_eff(Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> "dynamic";
        false ->
            Mask = al_nth(1, Eff),
            Evs = al_nth(2, Eff),
            Cs = case (Mask =:= 0) of
                true -> nil;
                false -> xa_mask_to_caps(Mask)
            end,
            Items = xa_gtyp_fmt_eff_items(Cs, Evs, nil),
            case (Items =:= nil orelse Items =:= []) of
                true -> "()";
                false -> case al_null(al_cdr(Items)) of
                    true -> al_car(Items);
                    false -> xa_gtyp_fmt_eff_join(Items, "(")
                end
            end
    end.

%% Generic-unifier term of an effect used as a type argument: a concrete capability (or `!pure`) becomes a
%% closed `("eff" mask ())`, and an effect variable resolves through `tmap` so an instantiated
%% effect-parameterized type substitutes the effect its use site supplied, else it stays rigid.
xa_gtyp_eff_term(X, Tmap) ->
    case al_truthy(xa_eff_list_targ_p(X)) of
        true ->
            Eff = xa_parse_fn_type_eff(X, nil, nil),
            _Chk = xa_gtyp_chk_eff_var_names(al_nth(2, Eff)),
            xa_gtyp_subst_eff(Eff, Tmap);
        false ->
            Nm = xa_eff_token_name(X),
            case (Nm =:= cap) of
                true -> xa_parse_fn_type_eff(X, nil, nil);
                false ->
                    Hit = xa_avl_get(("!" ++ Nm), Tmap),
                    case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                        al_pairp(al_cdr(Hit)) andalso
                        (al_car(al_cdr(Hit)) =:= "eff")) of
                        true -> al_cdr(Hit);
                        false -> ["eff", 0, [Nm]]
                    end
            end
    end.

%% Tests whether an effect variable token (string or `("euv" id)`) already appears in `xs`.
xa_gtyp_eff_var_mem_p(V, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (V =:= al_car(Xs)) of
            true -> true;
            false -> xa_gtyp_eff_var_mem_p(V, al_cdr(Xs))
        end
    end.

%% Prepends each effect variable of `xs` not already present in `acc`, keeping substituted effect sets duplicate-free.
xa_gtyp_eff_add_uniq(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_gtyp_eff_var_mem_p(al_car(Xs), Acc)) of
            true -> xa_gtyp_eff_add_uniq(al_cdr(Xs), Acc);
            false -> xa_gtyp_eff_add_uniq(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Substitutes effect parameters bound in `tmap` into a parsed `("eff" mask evars)` term, so a field such as
%% `(fn (A) R !e)` of `(Router !io)` is read back with `!io` instead of the formal `!e`.
xa_gtyp_subst_eff(Eff, Tmap) ->
    case ((Eff =:= nil orelse Eff =:= []) orelse
        (Tmap =:= nil orelse Tmap =:= []) orelse
        al_null(al_nth(2, Eff))) of
        true -> Eff;
        false -> xa_gtyp_subst_eff_loop(al_nth(2, Eff), Tmap, al_nth(1, Eff), nil)
    end.

%% Tail-recursive worker of `xa-gtyp-subst-eff` folding each formal effect variable into the substituted
%% capability mask and deduplicated residual effect-variable list.
xa_gtyp_subst_eff_loop(Evs, Tmap, Mask, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> ["eff", Mask, lists:reverse(Acc)];
        false ->
            Ev = al_car(Evs),
            Hit = case is_list(Ev) of
                true -> xa_avl_get(("!" ++ Ev), Tmap);
                false -> nil
            end,
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                al_pairp(al_cdr(Hit)) andalso
                (al_car(al_cdr(Hit)) =:= "eff")) of
                true ->
                    xa_gtyp_subst_eff_loop(
                        al_cdr(Evs),
                        Tmap,
                        (Mask bor al_nth(1, al_cdr(Hit))),
                        xa_gtyp_eff_add_uniq(al_nth(2, al_cdr(Hit)), Acc)
                    );
                false ->
                    xa_gtyp_subst_eff_loop(
                        al_cdr(Evs),
                        Tmap,
                        Mask,
                        case al_truthy(xa_gtyp_eff_var_mem_p(Ev, Acc)) of
                            true -> Acc;
                            false -> al_cons(Ev, Acc)
                        end
                    )
            end
    end.

%% Rejects `!unique` and any other reserved word used as an effect VARIABLE. `!unique` reads as a
%% uniqueness annotation everywhere else in the surface syntax, so binding it as an effect parameter
%% would make `(Bad !unique)` mean two different things in two different passes.
xa_gtyp_chk_eff_var_name(Nm) ->
    case (Nm =:= "unique") of
        true -> error("Type error: !unique is not a valid effect variable");
        false -> true
    end.

%% Validates every effect variable name in an effect-list type argument against `xa-gtyp-chk-eff-var-name`.
xa_gtyp_chk_eff_var_names(Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> true;
        false ->
            _C = xa_gtyp_chk_eff_var_name(al_car(Evs)),
            xa_gtyp_chk_eff_var_names(al_cdr(Evs))
    end.

%% Raises the kind mismatch between a declared type parameter and the argument written at a use site:
%% an effect parameter (`!e`) demands an effect argument (`!io`, `!pure`, `!e2`) and a type parameter
%% demands a type, because the two live in different kinds and are substituted by different machinery.
xa_gtyp_kind_err(Hs, Param, Arg, WantEff) ->
    error(("Type error: Type " ++ (Hs ++ (case al_truthy(WantEff) of
    true -> " expects an effect argument for ";
    false -> " expects a type argument for "
end ++ (Param ++ (", got " ++ al_str(Arg))))))).

%% Checks every written type argument of a parameterized nominal type against its declared parameter's
%% kind. `params` keeps declaration order with effect parameters marked by their `!` prefix; a `nil`
%% `params` (a builtin container, or a type whose header is not recorded) admits no effect argument at all.
xa_gtyp_chk_targ_kinds(Hs, Params, Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false ->
            P = case (is_list(Params) andalso Params =/= []) of
                true -> al_car(Params);
                false -> nil
            end,
            Pstr = case is_list(P) of
                true -> P;
                false -> ""
            end,
            WantEff = ((al_len(Pstr) > 0) andalso (al_at(Pstr, 0) =:= 33)),
            Got = case al_truthy(xa_eff_list_targ_p(al_car(Args))) of
                true -> cap;
                false -> xa_eff_token_name(al_car(Args))
            end,
            case (al_truthy(WantEff) andalso (Got =:= nil orelse Got =:= [])) of
                true -> xa_gtyp_kind_err(Hs, Pstr, al_car(Args), true);
                false -> case ((WantEff =:= nil orelse WantEff =:= []) andalso (not (Got =:= nil orelse Got =:= []))) of
                    true -> xa_gtyp_kind_err(
                        Hs,
                        case (Pstr =:= "") of
                            true -> "this position";
                            false -> Pstr
                        end,
                        al_car(Args),
                        nil
                    );
                    false -> xa_gtyp_chk_targ_kinds(
                        Hs,
                        case (is_list(Params) andalso Params =/= []) of
                            true -> al_cdr(Params);
                            false -> nil
                        end,
                        al_cdr(Args)
                    )
                end
            end
    end.

%% Primitive or declared type a bare type symbol names in the generic pass. A `num` or `number` the program
%% declares a struct, ADT or alias for resolves to that declaration; every other name keeps `xa-norm-sym-type`.
xa_gtyp_sym_type(Low, St0) ->
    case (not al_null(xa_nt_code_of_raw(al_sym(Low), St0))) of
        true -> xa_nt_norm_code(al_sym(Low), St0);
        false -> case (al_truthy(xa_num_prim_name_p(Low)) andalso al_truthy(xa_tdecl_any_p(Low, St0))) of
            true -> ("struct:" ++ Low);
            false -> xa_norm_sym_type(Low)
        end
    end.

%% Explicit-stack evaluator instantiating a raw surface type expression into a generic-unifier term (`"tp"`,
%% `"uv"`, `"g"`, `"?"`, `"values"`, `"fn"`, or base string). A bare name resolves to its `tmap` binding, else
%% to a declared nullary type, else to an implicit module-wide type parameter, else to a builtin or struct name; in
%% a type argument slot its generic type uses as a vector length or row, a shadowed implicit parameter stays itself.
xa_gtyp_raw_eval(Rawt, Tmap, St0, Kstk) ->
    case ((Rawt =:= nil orelse Rawt =:= []) orelse (Rawt =:= 0)) of
        true -> xa_gtyp_raw_cont(nil, Tmap, St0, Kstk);
        false -> case (Rawt =:= 1) of
            true -> xa_gtyp_raw_cont("i64", Tmap, St0, Kstk);
            false -> case (not al_null(xa_eff_token_name(Rawt))) of
                true -> _Evn = xa_gtyp_chk_eff_var_name(xa_eff_token_name(Rawt)),
                xa_gtyp_raw_cont(xa_gtyp_eff_term(Rawt, Tmap), Tmap, St0, Kstk);
                false -> case al_truthy(xa_eff_list_targ_p(Rawt)) of
                    true -> xa_gtyp_raw_cont(xa_gtyp_eff_term(Rawt, Tmap), Tmap, St0, Kstk);
                    false -> case (not al_null(xa_vecn_parse(Rawt))) of
                        true -> Pr = xa_vecn_parse(Rawt),
                        Vn = xa_vecn_raw_len(Pr, Rawt, Tmap, St0),
                        Vk = al_nth(0, Pr),
                        case (Vk =:= "vec") of
                            true -> xa_gtyp_raw_eval(al_nth(1, Pr), Tmap, St0, al_cons([10, Vk, Vn], Kstk));
                            false -> xa_gtyp_raw_cont(xa_gtyp_mk_vn(Vk, xa_vecn_packed_elem(Vk), Vn), Tmap, St0, Kstk)
                        end;
                        false -> case (al_truthy(xa_nt_ntu_p(Rawt)) orelse al_truthy(xa_nt_ntb_p(Rawt))) of
                            true -> xa_gtyp_raw_eval(al_nth(1, Rawt), Tmap, St0, Kstk);
                            false -> case al_truthy(xa_bor_type_p(Rawt)) of
                                true -> xa_gtyp_raw_eval(xa_bor_erase(Rawt), Tmap, St0, Kstk);
                                false -> case al_truthy(xa_rec_type_p(Rawt)) of
                                    true -> xa_gtrec_raw_start(Rawt, Tmap, St0, Kstk);
                                    false -> case al_truthy(xa_type_is_unique_p(Rawt)) of
                                        true -> Ubase = xa_type_unique_base(Rawt),
                                        case ((is_list(Rawt) andalso Rawt =/= []) andalso al_pairp(al_cdr(Rawt))) of
                                            true ->
                                                Args = al_cdr(Rawt),
                                                xa_gtyp_raw_eval(al_car(Args), Tmap, St0, al_cons([0, Ubase, nil, al_cdr(Args)], Kstk));
                                            false -> xa_gtyp_raw_cont(xa_gtyp_norm_base(Ubase), Tmap, St0, Kstk)
                                        end;
                                        false -> case is_list(Rawt) of
                                            true -> xa_gtyp_raw_cont(
                                                case (Rawt =:= "any") of
                                                    true -> ["ea"];
                                                    false -> xa_gtyp_norm_base(Rawt)
                                                end,
                                                Tmap,
                                                St0,
                                                Kstk
                                            );
                                            false -> case is_atom(Rawt) of
                                                true -> Low = string:lowercase(al_str(Rawt)),
                                                Thit = xa_avl_get(Low, Tmap),
                                                case (not (Thit =:= nil orelse Thit =:= [])) of
                                                    true -> xa_gtyp_raw_cont(al_cdr(Thit), Tmap, St0, Kstk);
                                                    false -> case (Low =:= "any") of
                                                        true -> xa_gtyp_raw_cont(["ea"], Tmap, St0, Kstk);
                                                        false -> Alltp = xa_sb_get_val(" ?all_tparams", St0),
                                                        case al_null(xa_sb_has_p(Low, Alltp)) of
                                                            true -> xa_gtyp_raw_cont(xa_gtyp_norm_base(xa_gtyp_sym_type(Low, St0)), Tmap, St0, Kstk);
                                                            false -> case al_null(xa_tparam_shadowed_p(Low, St0, true)) of
                                                                true -> xa_gtyp_raw_cont(["tp", Low], Tmap, St0, Kstk);
                                                                false -> case al_truthy(xa_gtyp_lr_slot_p(Kstk, St0)) of
                                                                    true -> xa_gtyp_raw_cont(xa_gtyp_lr_term(Low, Tmap), Tmap, St0, Kstk);
                                                                    false -> xa_gtyp_raw_cont(xa_gtyp_norm_base(xa_gtyp_sym_type(Low, St0)), Tmap, St0, Kstk)
                                                                end
                                                            end
                                                        end
                                                    end
                                                end;
                                                false -> case ((is_list(Rawt) andalso Rawt =/= []) andalso is_atom(al_car(Rawt))) of
                                                    true -> Hs = string:lowercase(al_str(al_car(Rawt))),
                                                    Tm = xa_sb_get_val((" ?typmeta:" ++ Hs), St0),
                                                    case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_nth(0, Tm) > 0)) of
                                                        true -> Args_1 = al_cdr(Rawt),
                                                        case (Args_1 =:= nil orelse Args_1 =:= []) of
                                                            true -> xa_gtyp_raw_cont(("struct:" ++ Hs), Tmap, St0, Kstk);
                                                            false ->
                                                                _Kc = xa_gtyp_chk_targ_kinds(Hs, al_nth(1, Tm), Args_1),
                                                                xa_gtyp_raw_eval(al_car(Args_1), Tmap, St0, al_cons([0, Hs, nil, al_cdr(Args_1)], Kstk))
                                                        end;
                                                        false -> case ((Hs =:= "vec") orelse
                                                            (Hs =:= "list") orelse
                                                            (Hs =:= "pvec") orelse
                                                            (Hs =:= "map") orelse
                                                            (Hs =:= "pair") orelse
                                                            (Hs =:= "tuple") orelse
                                                            (Hs =:= "pid") orelse
                                                            (Hs =:= "future")) of
                                                            true -> Args_2 = al_cdr(Rawt),
                                                            case (Args_2 =:= nil orelse Args_2 =:= []) of
                                                                true -> xa_gtyp_raw_cont(Hs, Tmap, St0, Kstk);
                                                                false ->
                                                                    _Kc_1 = xa_gtyp_chk_targ_kinds(Hs, nil, Args_2),
                                                                    xa_gtyp_raw_eval(al_car(Args_2), Tmap, St0, al_cons([0, Hs, nil, al_cdr(Args_2)], Kstk))
                                                            end;
                                                            false -> case (Hs =:= "or") of
                                                                true -> Args_3 = xa_or_nil_members_as_type(al_cdr(Rawt), nil),
                                                                case (Args_3 =:= nil orelse Args_3 =:= []) of
                                                                    true -> xa_gtyp_raw_cont(nil, Tmap, St0, Kstk);
                                                                    false -> case al_null(al_cdr(Args_3)) of
                                                                        true -> xa_gtyp_raw_eval(al_car(Args_3), Tmap, St0, Kstk);
                                                                        false -> xa_gtyp_raw_eval(al_car(Args_3), Tmap, St0, al_cons([5, nil, al_cdr(Args_3)], Kstk))
                                                                    end
                                                                end;
                                                                false -> case al_truthy(xa_sym_type_quote_p(Rawt)) of
                                                                    true -> xa_gtyp_raw_cont(xa_sym_type_quote_norm(Rawt), Tmap, St0, Kstk);
                                                                    false -> case (Hs =:= "?") of
                                                                        true -> case al_pairp(al_cdr(Rawt)) of
                                                                            true -> xa_gtyp_raw_eval(al_nth(1, Rawt), Tmap, St0, al_cons([4], Kstk));
                                                                            false -> xa_gtyp_raw_cont(nil, Tmap, St0, Kstk)
                                                                        end;
                                                                        false -> case (Hs =:= "fn") of
                                                                            true -> Args_4 = al_cdr(Rawt),
                                                                            Alen = xa_list_len(Args_4),
                                                                            case (((Alen =:= 2) orelse (Alen =:= 3)) andalso al_truthy(xa_proper_list_p(al_car(Args_4)))) of
                                                                                true ->
                                                                                    Fps = al_car(Args_4),
                                                                                    Fret = al_nth(1, Args_4),
                                                                                    Feff = case (Alen =:= 3) of
                                                                                        true -> xa_gtyp_subst_eff(xa_parse_fn_type_eff(al_nth(2, Args_4), nil, nil), Tmap);
                                                                                        false -> nil
                                                                                    end,
                                                                                    case (Fps =:= nil orelse Fps =:= []) of
                                                                                        true -> xa_gtyp_raw_eval(Fret, Tmap, St0, al_cons([2, nil, Feff], Kstk));
                                                                                        false -> xa_gtyp_raw_eval(al_car(Fps), Tmap, St0, al_cons([1, nil, al_cdr(Fps), Fret, Feff], Kstk))
                                                                                    end;
                                                                                false -> xa_gtyp_raw_cont("fn", Tmap, St0, Kstk)
                                                                            end;
                                                                            false -> case (Hs =:= "values") of
                                                                                true -> Args_5 = al_cdr(Rawt),
                                                                                case (Args_5 =:= nil orelse Args_5 =:= []) of
                                                                                    true -> xa_gtyp_raw_cont(nil, Tmap, St0, Kstk);
                                                                                    false -> case al_null(al_cdr(Args_5)) of
                                                                                        true -> xa_gtyp_raw_eval(al_car(Args_5), Tmap, St0, Kstk);
                                                                                        false -> xa_gtyp_raw_eval(al_car(Args_5), Tmap, St0, al_cons([3, nil, al_cdr(Args_5)], Kstk))
                                                                                    end
                                                                                end;
                                                                                false -> case ((Hs =:= "struct") andalso al_pairp(al_cdr(Rawt)) andalso is_atom(al_nth(1, Rawt))) of
                                                                                    true -> xa_gtyp_raw_cont(("struct:" ++ string:lowercase(al_str(al_nth(1, Rawt)))), Tmap, St0, Kstk);
                                                                                    false -> Args_6 = al_cdr(Rawt),
                                                                                    case (Args_6 =:= nil orelse Args_6 =:= []) of
                                                                                        true -> xa_gtyp_raw_cont(("struct:" ++ Hs), Tmap, St0, Kstk);
                                                                                        false -> xa_gtyp_raw_eval(al_car(Args_6), Tmap, St0, al_cons([0, Hs, nil, al_cdr(Args_6)], Kstk))
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end;
                                                    false -> xa_gtyp_raw_cont(nil, Tmap, St0, Kstk)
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

%% Continuation step of `xa-gtyp-raw-eval` assembling `("g" ...)`, `("fn" ...)`, `("values" ...)`, and `("?" ...)` terms.
xa_gtyp_raw_cont(Val, Tmap, St0, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(2, Fr)),
                Todo = al_nth(3, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_gtyp_raw_cont(["g", al_nth(1, Fr), lists:reverse(Ndone)], Tmap, St0, Rem);
                    false -> xa_gtyp_raw_eval(al_car(Todo), Tmap, St0, al_cons([0, al_nth(1, Fr), Ndone, al_cdr(Todo)], Rem))
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    Todo_1 = al_nth(2, Fr),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true -> xa_gtyp_raw_eval(al_nth(3, Fr), Tmap, St0, al_cons([2, lists:reverse(Ndone_1), al_nth(4, Fr)], Rem));
                        false ->
                            xa_gtyp_raw_eval(
                                al_car(Todo_1),
                                Tmap,
                                St0,
                                al_cons([1, Ndone_1, al_cdr(Todo_1), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_gtyp_raw_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Tmap, St0, Rem);
                        false -> case (Kind =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            Todo_2 = al_nth(2, Fr),
                            case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                true -> xa_gtyp_raw_cont(["values", lists:reverse(Ndone_2), true], Tmap, St0, Rem);
                                false -> xa_gtyp_raw_eval(al_car(Todo_2), Tmap, St0, al_cons([3, Ndone_2, al_cdr(Todo_2)], Rem))
                            end;
                            false -> case (Kind =:= 5) of
                                true -> Ndone_3 = al_cons(Val, al_nth(1, Fr)),
                                Todo_3 = al_nth(2, Fr),
                                case (Todo_3 =:= nil orelse Todo_3 =:= []) of
                                    true -> xa_gtyp_raw_cont(xa_gtyp_mk_or(lists:reverse(Ndone_3)), Tmap, St0, Rem);
                                    false -> xa_gtyp_raw_eval(al_car(Todo_3), Tmap, St0, al_cons([5, Ndone_3, al_cdr(Todo_3)], Rem))
                                end;
                                false -> case (Kind =:= 10) of
                                    true -> xa_gtyp_raw_cont(xa_gtyp_mk_vn(al_nth(1, Fr), Val, al_nth(2, Fr)), Tmap, St0, Rem);
                                    false -> case (Kind =:= 11) of
                                        true -> xa_gtrec_raw_cont(Val, Tmap, St0, Fr, Rem);
                                        false -> xa_gtyp_raw_cont(xa_gtyp_mk_opt(Val), Tmap, St0, Rem)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Builds a rigid skolem substitution map (`tp -> ("tp" tp)`) for checking a generic function's own body.
xa_gtyp_skolem_tmap(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false -> xa_gtyp_skolem_tmap(al_cdr(Tps), xa_avl_put(al_car(Tps), ["tp", al_car(Tps)], Acc))
    end.

%% Rigid map of the plain (non-effect) parameters of type metadata `tm` (` ?typmeta:<n>`) for reading the raw field
%% types of an instance whose arguments are unknown: each stays the declaration's own parameter even where a declared
%% nullary type shares its name. Nil for a non-generic declaration.
xa_gtyp_tm_own_tmap(Tm) ->
    Tps = case ((Tm =:= nil orelse Tm =:= []) orelse al_null(al_pairp(al_nth(1, Tm)))) of
        true -> nil;
        false -> xa_nt_plain_tps(al_nth(1, Tm), nil)
    end,
    case (Tps =:= nil orelse Tps =:= []) of
        true -> nil;
        false -> xa_gtyp_skolem_tmap(Tps, nil)
    end.

%% Instantiates a list of raw surface type expressions under a type-parameter substitution map `tmap`.
xa_gtyp_raw_list(Xs, Tmap, St0, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtyp_raw_list(al_cdr(Xs), Tmap, St0, al_cons(xa_gtyp_raw_eval(al_car(Xs), Tmap, St0, nil), Acc))
    end.

%% Zips formal generic type-parameter names with concrete type arguments into an AVL substitution map.
xa_gtyp_bind_tmap(Tps, Targs, Tmap) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (Targs =:= nil orelse Targs =:= [])) of
        true -> Tmap;
        false -> xa_gtyp_bind_tmap(al_cdr(Tps), al_cdr(Targs), xa_avl_put(al_car(Tps), al_car(Targs), Tmap))
    end.

%% Allocates fresh unification variables `("uv" id)` for every generic type parameter referenced in a signature.
%% With the module's `st0` (an implicit module-wide parameter set), a name a declared nullary type shadows stays
%% that type in a type-name position (`xa-tparam-shadowed-p`), but a vector length or record row variable spelled
%% with it is still the implicit parameter and gets its variable under `xa-gtyp-lr-key`; `stk` is then the signature
%% `(rawps rawret)`. A nil `st0` marks `alltp` as the signature's own header scope.
xa_gtyp_fresh_tmap_loop(Stk, Alltp, Tmap, Gid, St0) ->
    xa_gtyp_fresh_tmap_walk(Stk, Alltp, Tmap, Gid, St0, Stk, nil).

%% Worker of `xa-gtyp-fresh-tmap-loop`: `shd` collects the shadowed names met in `sig`, which then binds those it uses
%% as lengths or rows (`xa-gtyp-fresh-lr-loop`).
xa_gtyp_fresh_tmap_walk(Stk, Alltp, Tmap, Gid, St0, Sig, Shd) ->
    case ((Alltp =:= nil orelse Alltp =:= []) orelse (Stk =:= nil orelse Stk =:= [])) of
        true ->
            case (Shd =:= nil orelse Shd =:= []) of
                true -> al_cons(Tmap, Gid);
                false -> xa_gtyp_fresh_lr_loop(xa_gtyp_lr_roots(Sig), Shd, Tmap, Gid, St0)
            end;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> Low = string:lowercase(al_str(X)),
                case (al_null(xa_sb_has_p(Low, Alltp)) orelse (not al_null(xa_sb_has_p(Low, Tmap)))) of
                    true -> xa_gtyp_fresh_tmap_walk(Rem, Alltp, Tmap, Gid, St0, Sig, Shd);
                    false -> case ((St0 =:= nil orelse St0 =:= []) orelse al_null(xa_tparam_shadowed_p(Low, St0, true))) of
                        true -> xa_gtyp_fresh_tmap_walk(Rem, Alltp, xa_avl_put(Low, ["uv", Gid], Tmap), (Gid + 1), St0, Sig, Shd);
                        false -> xa_gtyp_fresh_tmap_walk(Rem, Alltp, Tmap, Gid, St0, Sig, xa_avl_put(Low, true, Shd))
                    end
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_gtyp_fresh_tmap_walk([al_car(X) | al_cons(al_cdr(X), Rem)], Alltp, Tmap, Gid, St0, Sig, Shd);
                    false -> xa_gtyp_fresh_tmap_walk(Rem, Alltp, Tmap, Gid, St0, Sig, Shd)
                end
            end
    end.

%% `tmap` key of an implicit parameter used as a vector length or record row variable while a declared nullary type
%% of the same name shadows it in type-name positions, so the two meanings of one spelling never share an entry.
xa_gtyp_lr_key(Nm) ->
    (" ?lr:" ++ Nm).

%% Name a `tmap` key spells: the parameter inside an `xa-gtyp-lr-key`, else the key itself.
xa_gtyp_lr_plain(K) ->
    case (is_list(K) andalso (al_len(K) > 5) andalso al_truthy(string_eq_at(K, 0, " ?lr:"))) of
        true -> al_sub(K, 5, al_len(K));
        false -> K
    end.

%% Binding `(t . term)` of length or row variable `nm` in `tmap`: its own entry (a header parameter, or an implicit
%% one no declared type shadows), else its `xa-gtyp-lr-key` entry, else nil.
xa_gtyp_lr_get(Nm, Tmap) ->
    Hit = xa_avl_get(Nm, Tmap),
    case ((not (Hit =:= nil orelse Hit =:= [])) orelse
        (Tmap =:= nil orelse Tmap =:= []) orelse
        al_null(is_list(Nm))) of
        true -> Hit;
        false -> xa_avl_get(xa_gtyp_lr_key(Nm), Tmap)
    end.

%% `xa-gtyp-lr-plain` of every key in `ks`, in order.
xa_gtyp_lr_plain_list(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtyp_lr_plain_list(al_cdr(Ks), al_cons(xa_gtyp_lr_plain(al_car(Ks)), Acc))
    end.

%% Role-scan worklist (`xa-vecn-roles-push`) of a signature `(rawps rawret)`: each parameter type, then the result.
xa_gtyp_lr_roots(Sig) ->
    xa_vecn_roles_push_args(
        al_car(Sig),
        case al_pairp(al_cdr(Sig)) of
            true -> [[al_nth(1, Sig)]];
            false -> nil
        end
    ).

%% Gives each name of `shd` that the role-scan worklist `stk` meets as a vector length or a record row variable a
%% fresh variable under its `xa-gtyp-lr-key`. Returns `(tmap . gid)`.
xa_gtyp_fresh_lr_loop(Stk, Shd, Tmap, Gid, St0) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Tmap, Gid);
        false ->
            It = al_car(Stk),
            Typ = al_car(It),
            Rem = al_cdr(Stk),
            case ((not al_null(al_cdr(It))) andalso is_atom(Typ) andalso (not (Typ =:= nil orelse Typ =:= []))) of
                true -> Low = string:lowercase(al_str(Typ)),
                K = xa_gtyp_lr_key(Low),
                case ((not al_null(xa_sb_has_p(Low, Shd))) andalso al_null(xa_sb_has_p(K, Tmap))) of
                    true -> xa_gtyp_fresh_lr_loop(Rem, Shd, xa_avl_put(K, ["uv", Gid], Tmap), (Gid + 1), St0);
                    false -> xa_gtyp_fresh_lr_loop(Rem, Shd, Tmap, Gid, St0)
                end;
                false -> case ((is_list(Typ) andalso Typ =/= []) andalso al_truthy(xa_proper_list_p(Typ))) of
                    true -> xa_gtyp_fresh_lr_loop(xa_gtyp_lr_push(Typ, Rem, St0), Shd, Tmap, Gid, St0);
                    false -> xa_gtyp_fresh_lr_loop(Rem, Shd, Tmap, Gid, St0)
                end
            end
    end.

%% `xa-vecn-roles-push` of `typ`, except that each argument of a generic declared type application is pushed in the
%% role its parameter has inside that declaration (`xa-gtyp-tparam-role`).
xa_gtyp_lr_push(Typ, Rem, St0) ->
    case al_null(xa_gtyp_gen_app_tm(Typ, St0)) of
        true -> xa_vecn_roles_push(Typ, Rem);
        false -> xa_gtyp_lr_push_targs(string:lowercase(al_str(al_car(Typ))), al_cdr(Typ), 0, St0, Rem)
    end.

%% Type metadata (` ?typmeta:<name>`) of `typ` when it applies a declared generic struct, ADT or newtype, else nil
%% (a length-indexed vector, a record, a builtin container, or a non-generic head).
xa_gtyp_gen_app_tm(Typ, St0) ->
    H = al_car(Typ),
    Hs = case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
        true -> string:lowercase(al_str(H));
        false -> nil
    end,
    Tm = case (Hs =:= nil orelse Hs =:= []) of
        true -> nil;
        false -> xa_sb_get_val((" ?typmeta:" ++ Hs), St0)
    end,
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_nth(0, Tm) > 0)) orelse
        (not al_null(xa_vecn_parse(Typ))) orelse
        al_truthy(xa_rec_type_p(Typ))) of
        true -> nil;
        false -> Tm
    end.

%% Pushes the type arguments `args` of generic type `hs`, from parameter index `idx` on, each in its parameter's role.
xa_gtyp_lr_push_targs(Hs, Args, Idx, St0, Rem) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Rem;
        false ->
            xa_gtyp_lr_push_targs(
                Hs,
                al_cdr(Args),
                (Idx + 1),
                St0,
                al_cons(al_cons(al_car(Args), xa_gtyp_tparam_role(Hs, Idx, St0)), Rem)
            )
    end.

%% Role of the `idx`-th parameter of declared generic type `hs` inside its own definition: t when it only names vector
%% lengths, `row` when it only names record row variables, else nil (a value type, or no such parameter). Passing it
%% as an argument of a declared generic type counts as that type's own parameter's uses, followed transitively
%% (`xa-gtyp-trole-loop`), so nested and self- or mutually recursive length- or row-indexed types keep the role.
xa_gtyp_tparam_role(Hs, Idx, St0) ->
    Tm = xa_sb_get_val((" ?typmeta:" ++ Hs), St0),
    P = case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_nth(0, Tm) > 0))) of
        true -> nil;
        false -> xa_nth_safe(Idx, al_nth(1, Tm))
    end,
    case al_null(is_list(P)) of
        true -> nil;
        false ->
            xa_gtyp_trole_loop(
                [al_cons(P, xa_gtyp_tm_role_items(Tm))],
                xa_avl_put(xa_gtyp_trole_key(Hs, Idx), true, nil),
                St0,
                nil,
                nil,
                nil
            )
    end.

%% Role-scan items (`xa-vecn-roles-push`) of the raw field types of type metadata `tm`, every variant's for an ADT.
xa_gtyp_tm_role_items(Tm) ->
    xa_vecn_roles_push_args(
        case al_truthy(al_nth(3, Tm)) of
            true -> xa_data_vars_raw_types(al_nth(2, Tm), nil);
            false -> al_nth(2, Tm)
        end,
        nil
    ).

%% Visited-set key of the `idx`-th parameter of declared generic type `hs` in `xa-gtyp-trole-loop`.
xa_gtyp_trole_key(Hs, Idx) ->
    (Hs ++ (" " ++ al_str(Idx))).

%% Explicit-stack worker of `xa-gtyp-tparam-role`. Each frame `(p . items)` scans role-scan items `(typ . role)` of one
%% declaration for uses of its parameter `p`, accumulating length (`ln`), row (`rw`) and value (`vl`) uses; `vis` holds
%% the `(type, index)` parameters already opened, so a recursive type ends. A value use settles the role at nil.
xa_gtyp_trole_loop(Frs, Vis, St0, Ln, Rw, Vl) ->
    case ((Frs =:= nil orelse Frs =:= []) orelse al_truthy(Vl)) of
        true -> case al_truthy(Vl) of
            true -> nil;
            false -> case al_truthy(Ln) of
                true -> true;
                false -> case al_truthy(Rw) of
                    true -> row;
                    false -> nil
                end
            end
        end;
        false -> case al_null(al_cdr(al_car(Frs))) of
            true -> xa_gtyp_trole_loop(al_cdr(Frs), Vis, St0, Ln, Rw, Vl);
            false -> P = al_car(al_car(Frs)),
            It = al_car(al_cdr(al_car(Frs))),
            Typ = al_car(It),
            Role = al_cdr(It),
            Frs1 = al_cons(al_cons(P, al_cdr(al_cdr(al_car(Frs)))), al_cdr(Frs)),
            case ((Role =:= row) andalso is_atom(Typ)) of
                true -> xa_gtyp_trole_loop(
                    Frs1,
                    Vis,
                    St0,
                    Ln,
                    case Rw of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (string:lowercase(al_str(Typ)) =:= P)
                    end,
                    Vl
                );
                false -> case (al_truthy(Role) andalso is_atom(Typ)) of
                    true -> xa_gtyp_trole_loop(
                        Frs1,
                        Vis,
                        St0,
                        case Ln of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                (xa_vecn_len_sym_name(Typ) =:= P)
                        end,
                        Rw,
                        Vl
                    );
                    false -> case is_atom(Typ) of
                        true -> xa_gtyp_trole_loop(Frs1, Vis, St0, Ln, Rw, (string:lowercase(al_str(Typ)) =:= P));
                        false -> case ((is_list(Typ) andalso Typ =/= []) andalso al_truthy(xa_proper_list_p(Typ))) of
                            true -> Tm = xa_gtyp_gen_app_tm(Typ, St0),
                            case (Tm =:= nil orelse Tm =:= []) of
                                true ->
                                    xa_gtyp_trole_loop(
                                        al_cons(al_cons(P, xa_vecn_roles_push(Typ, al_cdr(al_car(Frs1)))), al_cdr(Frs1)),
                                        Vis,
                                        St0,
                                        Ln,
                                        Rw,
                                        Vl
                                    );
                                false ->
                                    xa_gtyp_trole_targs(
                                        string:lowercase(al_str(al_car(Typ))),
                                        Tm,
                                        al_cdr(Typ),
                                        0,
                                        Frs1,
                                        Vis,
                                        St0,
                                        Ln,
                                        Rw,
                                        Vl
                                    )
                            end;
                            false -> xa_gtyp_trole_loop(Frs1, Vis, St0, Ln, Rw, Vl)
                        end
                    end
                end
            end
        end
    end.

%% Scans the arguments `args` of a declared generic application `hs` (metadata `tm`) from parameter index `idx` on, for
%% the parameter `p` of the top frame of `frs`. An argument spelling exactly `p` opens a frame below the top one for
%% `hs`'s own parameter at that index, once per `vis` entry; every other argument is pushed in value position.
xa_gtyp_trole_targs(Hs, Tm, Args, Idx, Frs, Vis, St0, Ln, Rw, Vl) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> xa_gtyp_trole_loop(Frs, Vis, St0, Ln, Rw, Vl);
        false ->
            A = al_car(Args),
            Top = al_car(Frs),
            Q = xa_nth_safe(Idx, al_nth(1, Tm)),
            K = xa_gtyp_trole_key(Hs, Idx),
            case ((A =:= nil orelse A =:= []) orelse
                al_null(is_atom(A)) orelse
                al_null(is_list(Q)) orelse
                al_null((string:lowercase(al_str(A)) =:= al_car(Top)))) of
                true -> xa_gtyp_trole_targs(
                    Hs,
                    Tm,
                    al_cdr(Args),
                    (Idx + 1),
                    al_cons([al_car(Top) | al_cons([A], al_cdr(Top))], al_cdr(Frs)),
                    Vis,
                    St0,
                    Ln,
                    Rw,
                    Vl
                );
                false -> case (not al_null(xa_sb_has_p(K, Vis))) of
                    true -> xa_gtyp_trole_targs(Hs, Tm, al_cdr(Args), (Idx + 1), Frs, Vis, St0, Ln, Rw, Vl);
                    false -> xa_gtyp_trole_targs(
                        Hs,
                        Tm,
                        al_cdr(Args),
                        (Idx + 1),
                        [Top | al_cons(al_cons(Q, xa_gtyp_tm_role_items(Tm)), al_cdr(Frs))],
                        xa_avl_put(K, true, Vis),
                        St0,
                        Ln,
                        Rw,
                        Vl
                    )
                end
            end
    end.

%% True when the innermost frame of `xa-gtyp-raw-eval`'s stack `kstk` is a type argument slot that its declared
%% generic type uses as a vector length or record row variable (`xa-gtyp-tparam-role`).
xa_gtyp_lr_slot_p(Kstk, St0) ->
    Fr = case (is_list(Kstk) andalso Kstk =/= []) of
        true -> al_car(Kstk);
        false -> nil
    end,
    ((is_list(Fr) andalso Fr =/= []) andalso
        (al_car(Fr) =:= 0) andalso
        is_list(al_nth(1, Fr)) andalso
        (not al_null(xa_gtyp_tparam_role(al_nth(1, Fr), xa_list_len(al_nth(2, Fr)), St0)))).

%% Term of implicit length or row variable `low` in `tmap` (`xa-gtyp-lr-get`), else its rigid `("tp" low)`.
xa_gtyp_lr_term(Low, Tmap) ->
    H = xa_gtyp_lr_get(Low, Tmap),
    case (H =:= nil orelse H =:= []) of
        true -> ["tp", Low];
        false -> al_cdr(H)
    end.

%% Marks type parameters absent from a variant's fields as bottom, so joins can use the other variant's payload type.
xa_gtyp_variant_bottom(Params, Used, Tmap) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Tmap;
        false ->
            xa_gtyp_variant_bottom(
                al_cdr(Params),
                Used,
                case al_truthy(xa_sb_has_p(al_car(Params), Used)) of
                    true -> Tmap;
                    false -> xa_avl_put(al_car(Params), "__err__", Tmap)
                end
            )
    end.

%% Refines a variant's return type without constraining any type parameter that its fields actually use.
xa_gtyp_variant_tmap(Params, Fields, Tmap) ->
    xa_gtyp_variant_bottom(
        Params,
        al_car(xa_gtyp_fresh_tmap_loop([Fields], xa_str_list_to_avl(Params, nil), nil, 0, nil)),
        Tmap
    ).

%% Allocates fresh unification variables for an explicit list of generic type-parameter names.
xa_gtyp_fresh_from_list(Tps, Tmap, Gid) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> al_cons(Tmap, Gid);
        false ->
            Tp = al_car(Tps),
            case al_null(xa_sb_has_p(Tp, Tmap)) of
                true -> xa_gtyp_fresh_from_list(al_cdr(Tps), xa_avl_put(Tp, ["uv", Gid], Tmap), (Gid + 1));
                false -> xa_gtyp_fresh_from_list(al_cdr(Tps), Tmap, Gid)
            end
    end.

%% Extracts the ordered list of allocated unification variables corresponding to a type's formal `tps`.
xa_gtyp_uvs_from_tmap(Tps, Tmap, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Hit = xa_avl_get(al_car(Tps), Tmap),
            xa_gtyp_uvs_from_tmap(
                al_cdr(Tps),
                Tmap,
                al_cons(case (Hit =:= nil orelse Hit =:= []) of
                    true -> nil;
                    false -> al_cdr(Hit)
                end, Acc)
            )
    end.

%% Substitution key of unification variable id `id`: the fixnum itself (hashed and compared without building a
%% string), else its printed form as before.
xa_gtyp_uv_key(Id) ->
    case (is_number(Id) andalso (not is_float(Id))) of
        true -> Id;
        false -> al_str(Id)
    end.

%% Follows unification-variable chains without stripping join-synthesized `("ja" ...)` provenance; stored nil is `any`.
xa_gtyp_deref_raw(Tp, Subst) ->
    case (al_truthy(Subst) andalso (is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "uv")) of
        true ->
            Key = xa_gtyp_uv_key(al_nth(1, Tp)),
            Val = maps:get(Key, Subst, nil),
            case al_truthy(Val) of
                true -> xa_gtyp_deref_raw(Val, Subst);
                false -> case maps:is_key(Key, Subst) of
                    true -> nil;
                    false -> Tp
                end
            end;
        false -> Tp
    end.

%% Follows unification-variable chains without a presence pair; stored nil, explicit `("ea")`, and join-synthesized
%% `("ja" ...)` all mean `any`.
xa_gtyp_deref(Tp, Subst) ->
    case (is_list(Tp) andalso Tp =/= []) of
        true ->
            case ((al_car(Tp) =:= "ja") orelse (al_car(Tp) =:= "ea")) of
                true -> nil;
                false -> case (al_truthy(Subst) andalso (al_car(Tp) =:= "uv")) of
                    true -> Key = xa_gtyp_uv_key(al_nth(1, Tp)),
                    Val = maps:get(Key, Subst, nil),
                    case al_truthy(Val) of
                        true -> xa_gtyp_deref(Val, Subst);
                        false -> case maps:is_key(Key, Subst) of
                            true -> nil;
                            false -> Tp
                        end
                    end;
                    false -> Tp
                end
            end;
        false -> Tp
    end.

%% Size budget (term nodes) for one resolved/unified generic type: resolution copies shared sub-terms per occurrence,
%% so `(cons v v)` chains and nested generic calls (`(dup (dup ...))`) would otherwise grow exponentially.
xa_gtyp_size_lim() ->
    4096.

%% Rejects a generic type operation whose node count `n` passed `lim`, naming the enclosing function recorded in `subst`.
xa_gtyp_size_chk_in(N, Lim, Subst) ->
    case (N > Lim) of
        true ->
            Fn = case (Subst =:= nil orelse Subst =:= []) of
                true -> nil;
                false -> maps:get(" ?fn", Subst, nil)
            end,
            error(case is_list(Fn) of
    true -> ("Type error: inferred type exceeds the type size budget (in " ++ (Fn ++ ")"));
    false -> "Type error: inferred type exceeds the type size budget"
end);
        false -> true
    end.

%% Rejects a generic type operation whose node count `n` passed the budget with a clean compile-time error.
xa_gtyp_size_chk(N, Lim) ->
    xa_gtyp_size_chk_in(N, Lim, nil).

%% Module-wide generic inference work budget: 200000 charged type nodes in untrusted Tier-1 sandbox compiles (a
%% 32,768-node sandbox snippet plus stdlib uses about 20000-60000), else unbounded (`nil`) for trusted AOT/JIT builds
%% and the unforgeable compiler-internal defmacro scratch sandbox (`xa-macro-scratch`), which still enforces every
%% per-operation F1 alias/size/unify/join/fmt DoS budget.
xa_gtyp_work_lim(Mod) ->
    case al_truthy(xa_cmod_sandbox_p(Mod)) of
        true ->
            Cspec = xa_cmod_caps(Mod),
            case ((is_list(Cspec) andalso Cspec =/= []) andalso (al_car(Cspec) =:= 'xa-macro-scratch')) of
                true -> nil;
                false -> 200000
            end;
        false -> nil
    end.

%% Counts the nodes of generic type terms (dereferencing bound unification variables), stopping once past `lim`.
xa_gtyp_size_n(Stk, Subst, N, Lim) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > Lim)) of
        true -> N;
        false ->
            T0 = xa_gtyp_deref_raw(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case ((is_list(T0) andalso T0 =/= []) andalso ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m"))) of
                true -> S1 = xa_rev_prepend(al_nth(2, T0), Rem),
                Lits = xa_nth_safe(3, T0),
                S2 = case (is_list(Lits) andalso Lits =/= []) of
                    true -> xa_rev_prepend(Lits, S1);
                    false -> S1
                end,
                xa_gtyp_size_n(S2, Subst, (N + 1), Lim);
                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h")) of
                    true -> Lits_1 = xa_nth_safe(2, T0),
                    xa_gtyp_size_n(
                        case (is_list(Lits_1) andalso Lits_1 =/= []) of
                            true -> xa_rev_prepend(Lits_1, Rem);
                            false -> Rem
                        end,
                        Subst,
                        (N + 1),
                        Lim
                    );
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "values")) of
                        true -> xa_gtyp_size_n(xa_rev_prepend(al_nth(1, T0), Rem), Subst, (N + 1), Lim);
                        false -> case al_truthy(xa_gtyp_or_p(T0)) of
                            true -> xa_gtyp_size_n(xa_rev_prepend(al_nth(1, T0), Rem), Subst, (N + 1), Lim);
                            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                                true -> xa_gtyp_size_n(al_cons(al_nth(1, T0), Rem), Subst, (N + 1), Lim);
                                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                                    true -> xa_gtyp_size_n(al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)), Subst, (N + 1), Lim);
                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "u")) of
                                        true -> xa_gtyp_size_n([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst, (N + 1), Lim);
                                        false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                                            true -> xa_gtyp_size_n(al_cons(al_nth(2, T0), Rem), Subst, (N + 1), Lim);
                                            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "poly")) of
                                                true -> xa_gtyp_size_n(al_cons(al_nth(2, T0), Rem), Subst, (N + 1), Lim);
                                                false -> xa_gtyp_size_n(Rem, Subst, (N + 1), Lim)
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

%% Checker state slots: fn, funs, ft2, st0, mset, grtbl, isinf, skolem map, wlim, raw-signature index,
%% `" ?strict_tc"`, precomputed monomorphic signature index, pre-normalized `ft2` index, `" ?has-user-std"`, and `" ?has-struct-data"`.
xa_gtyp_make_state(Fn, Funs, Ft2, St0, Mset, Grtbl, Isinf, Sktmap, Wlim) ->
    al_vec([
        Fn,
        Funs,
        Ft2,
        St0,
        Mset,
        Grtbl,
        Isinf,
        Sktmap,
        Wlim,
        xa_sb_get_val(" ?gfn-index", St0),
        ((not (St0 =:= nil orelse St0 =:= [])) andalso (not al_null(xa_sb_get_val(" ?strict_tc", St0)))),
        xa_sb_get_val(" ?gfn-mono", St0),
        xa_sb_get_val(" ?ft2-norm", St0),
        ((not (St0 =:= nil orelse St0 =:= [])) andalso
            (not al_null(xa_sb_get_val(" ?has-user-std", St0)))),
        ((not (St0 =:= nil orelse St0 =:= [])) andalso
            (not al_null(xa_sb_get_val(" ?has-struct-data", St0))))
    ]).

%% Charges a sub-expression's type size (capped by `xa-gtyp-size-lim`) to the work clock kept in the fresh-id counter
%% of `dyn` whenever `state` carries a budget, failing once the clock passes it.
xa_gtyp_charge(Val, Wlim, Dyn) ->
    W = (al_cdr(Dyn) + xa_gtyp_size_n([Val], al_car(Dyn), 0, xa_gtyp_size_lim())),
    case (W > Wlim) of
        true -> error("Type error: type inference exceeds the sandbox work budget");
        false -> al_cons(al_car(Dyn), W)
    end.

%% Explicit-stack deep substitution replacing all bound unification variables inside `"g"`, `"m"`, `"h"`,
%% `"values"`, `"?"`, `"fn"`, and `"u"` types; every visited node counts toward `xa-gtyp-size-lim`.
xa_gtyp_resolve_eval(Tp, Subst, Kstk) ->
    case ((Kstk =:= nil orelse Kstk =:= []) andalso (not (is_list(Tp) andalso Tp =/= []))) of
        true -> Tp;
        false -> xa_gtyp_resolve_ev(Tp, Subst, Kstk, 0)
    end.

%% Worker of `xa-gtyp-resolve-eval` threading the visited-node count `n`; `"ja"` leaves resolve their members under an
%% independent local budget so join provenance never inflates an enclosing type's size budget.
xa_gtyp_resolve_ev(Tp, Subst, Kstk, N) ->
    D = xa_gtyp_deref_raw(Tp, Subst),
    _C = xa_gtyp_size_chk_in(N, xa_gtyp_size_lim(), Subst),
    case ((is_list(D) andalso D =/= []) andalso
        ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) andalso
        al_pairp(al_nth(2, D))) of
        true -> Args = al_nth(2, D),
        Lits = xa_nth_safe(3, D),
        xa_gtyp_resolve_ev(
            al_car(Args),
            Subst,
            al_cons([0, al_car(D), al_nth(1, D), nil, al_cdr(Args), Lits], Kstk),
            (N + 1)
        );
        false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "h") andalso al_pairp(xa_nth_safe(2, D))) of
            true -> Lits_1 = al_nth(2, D),
            xa_gtyp_resolve_ev(
                al_car(Lits_1),
                Subst,
                al_cons([8, al_nth(1, D), nil, al_cdr(Lits_1), xa_gtyp_het_obl(D)], Kstk),
                (N + 1)
            );
            false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "values") andalso al_pairp(al_nth(1, D))) of
                true -> Ts = al_nth(1, D),
                Expl = xa_nth_safe(2, D),
                xa_gtyp_resolve_ev(al_car(Ts), Subst, al_cons([5, nil, al_cdr(Ts), Expl], Kstk), (N + 1));
                false -> case al_truthy(xa_gtyp_or_p(D)) of
                    true -> Ms = al_nth(1, D),
                    xa_gtyp_resolve_ev(
                        al_car(Ms),
                        Subst,
                        al_cons([9, nil, al_cdr(Ms), xa_nth_safe(2, D)], Kstk),
                        (N + 1)
                    );
                    false -> case (al_truthy(xa_gtyp_ja_p(D)) andalso al_pairp(al_nth(1, D))) of
                        true -> Ms_1 = al_nth(1, D),
                        xa_gtyp_resolve_ev(al_car(Ms_1), Subst, al_cons([11, nil, al_cdr(Ms_1), (N + 1)], Kstk), 0);
                        false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?")) of
                            true -> xa_gtyp_resolve_ev(al_nth(1, D), Subst, al_cons([6, xa_nth_safe(2, D)], Kstk), (N + 1));
                            false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "fn")) of
                                true -> Fps = al_nth(1, D),
                                Fret = al_nth(2, D),
                                Feff = xa_gtyp_fn_eff(D),
                                case (Fps =:= nil orelse Fps =:= []) of
                                    true -> xa_gtyp_resolve_ev(Fret, Subst, al_cons([2, nil, Feff], Kstk), (N + 1));
                                    false -> xa_gtyp_resolve_ev(al_car(Fps), Subst, al_cons([1, nil, al_cdr(Fps), Fret, Feff], Kstk), (N + 1))
                                end;
                                false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "u")) of
                                    true -> xa_gtyp_resolve_ev(al_nth(1, D), Subst, al_cons([3, al_nth(2, D)], Kstk), (N + 1));
                                    false -> case al_truthy(xa_gtyp_vn_p(D)) of
                                        true -> xa_gtyp_resolve_ev(
                                            al_nth(2, D),
                                            Subst,
                                            al_cons([10, al_nth(1, D), xa_vecn_resolve_len(al_nth(3, D), Subst), xa_nth_safe(4, D)], Kstk),
                                            (N + 1)
                                        );
                                        false -> xa_gtyp_resolve_cont(D, Subst, Kstk, (N + 1))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Continuation step of `xa-gtyp-resolve-eval` rebuilding resolved `"g"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
xa_gtyp_resolve_cont(Val, Subst, Kstk, N) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(3, Fr)),
                Todo = al_nth(4, Fr),
                Lits = al_nth(5, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true ->
                        Rargs = lists:reverse(Ndone),
                        case (is_list(Lits) andalso Lits =/= []) of
                            true -> xa_gtyp_resolve_ev(
                                al_car(Lits),
                                Subst,
                                al_cons([7, al_nth(1, Fr), al_nth(2, Fr), Rargs, nil, al_cdr(Lits)], Rem),
                                N
                            );
                            false -> case (not (Lits =:= nil orelse Lits =:= [])) of
                                true -> xa_gtyp_resolve_cont([al_nth(1, Fr), al_nth(2, Fr), Rargs, Lits], Subst, Rem, N);
                                false -> xa_gtyp_resolve_cont(xa_gtrec_resolved_fix([al_nth(1, Fr), al_nth(2, Fr), Rargs]), Subst, Rem, N)
                            end
                        end;
                    false ->
                        xa_gtyp_resolve_ev(
                            al_car(Todo),
                            Subst,
                            al_cons([0, al_nth(1, Fr), al_nth(2, Fr), Ndone, al_cdr(Todo), Lits], Rem),
                            N
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    Todo_1 = al_nth(2, Fr),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true ->
                            xa_gtyp_resolve_ev(
                                al_nth(3, Fr),
                                Subst,
                                al_cons([2, lists:reverse(Ndone_1), al_nth(4, Fr)], Rem),
                                N
                            );
                        false ->
                            xa_gtyp_resolve_ev(
                                al_car(Todo_1),
                                Subst,
                                al_cons([1, Ndone_1, al_cdr(Todo_1), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                                N
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_gtyp_resolve_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Subst, Rem, N);
                        false -> case (Kind =:= 3) of
                            true -> xa_gtyp_resolve_ev(al_nth(1, Fr), Subst, al_cons([4, Val], Rem), N);
                            false -> case (Kind =:= 4) of
                                true -> xa_gtyp_resolve_cont(["u", al_nth(1, Fr), Val], Subst, Rem, N);
                                false -> case (Kind =:= 5) of
                                    true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                                    Todo_2 = al_nth(2, Fr),
                                    Expl = al_nth(3, Fr),
                                    case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                        true ->
                                            xa_gtyp_resolve_cont(
                                                case al_truthy(Expl) of
                                                    true -> ["values", lists:reverse(Ndone_2), true];
                                                    false -> ["values", lists:reverse(Ndone_2)]
                                                end,
                                                Subst,
                                                Rem,
                                                N
                                            );
                                        false -> xa_gtyp_resolve_ev(al_car(Todo_2), Subst, al_cons([5, Ndone_2, al_cdr(Todo_2), Expl], Rem), N)
                                    end;
                                    false -> case (Kind =:= 6) of
                                        true -> xa_gtyp_resolve_cont(xa_gtyp_mk_opt_k(Val, al_nth(1, Fr)), Subst, Rem, N);
                                        false -> case (Kind =:= 7) of
                                            true -> Ndone_3 = al_cons(Val, al_nth(4, Fr)),
                                            Todo_3 = al_nth(5, Fr),
                                            case (Todo_3 =:= nil orelse Todo_3 =:= []) of
                                                true ->
                                                    xa_gtyp_resolve_cont(
                                                        [al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), lists:reverse(Ndone_3)],
                                                        Subst,
                                                        Rem,
                                                        N
                                                    );
                                                false ->
                                                    xa_gtyp_resolve_ev(
                                                        al_car(Todo_3),
                                                        Subst,
                                                        al_cons([7, al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), Ndone_3, al_cdr(Todo_3)], Rem),
                                                        N
                                                    )
                                            end;
                                            false -> case (Kind =:= 9) of
                                                true -> Ndone_4 = al_cons(Val, al_nth(1, Fr)),
                                                Todo_4 = al_nth(2, Fr),
                                                Inf = al_nth(3, Fr),
                                                case (Todo_4 =:= nil orelse Todo_4 =:= []) of
                                                    true -> xa_gtyp_resolve_cont(xa_gtyp_mk_or_k_in(lists:reverse(Ndone_4), Inf, Subst), Subst, Rem, N);
                                                    false -> xa_gtyp_resolve_ev(al_car(Todo_4), Subst, al_cons([9, Ndone_4, al_cdr(Todo_4), Inf], Rem), N)
                                                end;
                                                false -> case (Kind =:= 10) of
                                                    true -> xa_gtyp_resolve_cont(
                                                        case al_null(al_nth(2, Fr)) of
                                                            true ->
                                                                case (al_nth(1, Fr) =:= "vec") of
                                                                    true -> ["g", "vec", [Val]];
                                                                    false -> al_nth(1, Fr)
                                                                end;
                                                            false -> xa_gtyp_mk_vn_k(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(3, Fr))
                                                        end,
                                                        Subst,
                                                        Rem,
                                                        N
                                                    );
                                                    false -> case (Kind =:= 11) of
                                                        true -> Ndone_5 = al_cons(Val, al_nth(1, Fr)),
                                                        Todo_5 = al_nth(2, Fr),
                                                        case (Todo_5 =:= nil orelse Todo_5 =:= []) of
                                                            true -> xa_gtyp_resolve_cont(xa_gtyp_mk_ja(lists:reverse(Ndone_5)), Subst, Rem, al_nth(3, Fr));
                                                            false ->
                                                                xa_gtyp_resolve_ev(
                                                                    al_car(Todo_5),
                                                                    Subst,
                                                                    al_cons([11, Ndone_5, al_cdr(Todo_5), al_nth(3, Fr)], Rem),
                                                                    N
                                                                )
                                                        end;
                                                        false -> Ndone_6 = al_cons(Val, al_nth(2, Fr)),
                                                        Todo_6 = al_nth(3, Fr),
                                                        case (Todo_6 =:= nil orelse Todo_6 =:= []) of
                                                            true ->
                                                                xa_gtyp_resolve_cont(
                                                                    xa_gtyp_mk_h(al_nth(1, Fr), lists:reverse(Ndone_6), al_nth(4, Fr)),
                                                                    Subst,
                                                                    Rem,
                                                                    N
                                                                );
                                                            false ->
                                                                xa_gtyp_resolve_ev(
                                                                    al_car(Todo_6),
                                                                    Subst,
                                                                    al_cons([8, al_nth(1, Fr), Ndone_6, al_cdr(Todo_6), al_nth(4, Fr)], Rem),
                                                                    N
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
            end
    end.

%% Deeply resolves every type term in a list under `subst`.
xa_gtyp_resolve_list(Xs, Subst, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtyp_resolve_list(al_cdr(Xs), Subst, al_cons(xa_gtyp_resolve_eval(al_car(Xs), Subst, nil), Acc))
    end.

%% Explicit-stack pretty-printer formatting a generic/unifier/function/nullable/values/union type for diagnostics (bounded at 256 visited nodes).
xa_gtyp_fmt_eval(Tp, Subst, Kstk) ->
    xa_gtyp_fmt_eval_n(Tp, Subst, Kstk, 0).

%% Worker of `xa-gtyp-fmt-eval` threading visited-node budget `n`, truncating huge DAGs to `"..."` once `n > 256`.
xa_gtyp_fmt_eval_n(Tp, Subst, Kstk, N) ->
    case (N > 256) of
        true -> xa_gtyp_fmt_cont_n("...", Subst, Kstk, N);
        false ->
            D = xa_gtyp_deref(Tp, Subst),
            N1 = al_wrap((N + 1)),
            case (D =:= nil orelse D =:= []) of
                true -> xa_gtyp_fmt_cont_n("any", Subst, Kstk, N1);
                false -> case (D =:= "__unk__") of
                    true -> xa_gtyp_fmt_cont_n("unknown", Subst, Kstk, N1);
                    false -> case (D =:= "__het__") of
                        true -> xa_gtyp_fmt_cont_n("mixed", Subst, Kstk, N1);
                        false -> case (D =:= "__err__") of
                            true -> xa_gtyp_fmt_cont_n("?", Subst, Kstk, N1);
                            false -> case (D =:= "i64b") of
                                true -> xa_gtyp_fmt_cont_n("int", Subst, Kstk, N1);
                                false -> case al_truthy(xa_nt_code_p(D)) of
                                    true -> xa_gtyp_fmt_cont_n(xa_nt_code_name(D), Subst, Kstk, N1);
                                    false -> case is_list(D) of
                                        true -> xa_gtyp_fmt_cont_n(
                                            case al_truthy(xa_sym_lit_p(D)) of
                                                true -> xa_sym_disp(D);
                                                false -> D
                                            end,
                                            Subst,
                                            Kstk,
                                            N1
                                        );
                                        false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "uv")) of
                                            true -> xa_gtyp_fmt_cont_n("?", Subst, Kstk, N1);
                                            false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "tp")) of
                                                true -> xa_gtyp_fmt_cont_n(xa_gtyp_tp_fmt_name(al_nth(1, D)), Subst, Kstk, N1);
                                                false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "h")) of
                                                    true -> xa_gtyp_fmt_cont_n((al_nth(1, D) ++ " (heterogeneous)"), Subst, Kstk, N1);
                                                    false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "values")) of
                                                        true -> Ts = al_nth(1, D),
                                                        case (is_list(Ts) andalso Ts =/= []) of
                                                            true -> xa_gtyp_fmt_eval_n(al_car(Ts), Subst, al_cons([0, "values", "", al_cdr(Ts)], Kstk), N1);
                                                            false -> xa_gtyp_fmt_cont_n("(values)", Subst, Kstk, N1)
                                                        end;
                                                        false -> case al_truthy(xa_gtyp_or_p(D)) of
                                                            true -> Ms = al_nth(1, D),
                                                            xa_gtyp_fmt_eval_n(al_car(Ms), Subst, al_cons([0, "or", "", al_cdr(Ms)], Kstk), N1);
                                                            false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?")) of
                                                                true -> xa_gtyp_fmt_eval_n(al_nth(1, D), Subst, al_cons([5], Kstk), N1);
                                                                false -> case al_truthy(xa_gtrec_term_p(D)) of
                                                                    true -> xa_gtyp_fmt_cont_n(xa_gtrec_fmt(D, Subst), Subst, Kstk, N1);
                                                                    false -> case ((is_list(D) andalso D =/= []) andalso
                                                                        (al_car(D) =:= "g") andalso
                                                                        (al_nth(1, D) =:= "vec") andalso
                                                                        al_pairp(al_nth(2, D)) andalso
                                                                        al_null(xa_gtyp_deref(al_car(al_nth(2, D)), Subst)) andalso
                                                                        (not al_null(xa_nth_safe(3, D)))) of
                                                                        true -> xa_gtyp_fmt_cont_n("vec", Subst, Kstk, N1);
                                                                        false -> case ((is_list(D) andalso D =/= []) andalso
                                                                            ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) andalso
                                                                            al_pairp(al_nth(2, D))) of
                                                                            true -> Args = al_nth(2, D),
                                                                            xa_gtyp_fmt_eval_n(al_car(Args), Subst, al_cons([0, al_nth(1, D), "", al_cdr(Args)], Kstk), N1);
                                                                            false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "fn")) of
                                                                                true -> Fps = al_nth(1, D),
                                                                                Fret = al_nth(2, D),
                                                                                Feff = xa_gtyp_fn_eff(D),
                                                                                case (Fps =:= nil orelse Fps =:= []) of
                                                                                    true -> xa_gtyp_fmt_eval_n(Fret, Subst, al_cons([2, "", Feff], Kstk), N1);
                                                                                    false -> xa_gtyp_fmt_eval_n(al_car(Fps), Subst, al_cons([1, "", al_cdr(Fps), Fret, Feff], Kstk), N1)
                                                                                end;
                                                                                false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "u")) of
                                                                                    true -> xa_gtyp_fmt_eval_n(al_nth(1, D), Subst, al_cons([3, al_nth(2, D)], Kstk), N1);
                                                                                    false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "eff")) of
                                                                                        true -> xa_gtyp_fmt_cont_n(xa_gtyp_fmt_eff(D), Subst, Kstk, N1);
                                                                                        false -> case al_truthy(xa_gtyp_vn_p(D)) of
                                                                                            true -> case (al_nth(1, D) =:= "vec") of
                                                                                                true ->
                                                                                                    xa_gtyp_fmt_eval_n(
                                                                                                        al_nth(2, D),
                                                                                                        Subst,
                                                                                                        al_cons([6, "vec", xa_vecn_fmt_len(al_nth(3, D), Subst)], Kstk),
                                                                                                        N1
                                                                                                    );
                                                                                                false ->
                                                                                                    xa_gtyp_fmt_cont_n(
                                                                                                        ("(" ++ (al_nth(1, D) ++ (" " ++ (xa_vecn_fmt_len(al_nth(3, D), Subst) ++ ")")))),
                                                                                                        Subst,
                                                                                                        Kstk,
                                                                                                        N1
                                                                                                    )
                                                                                            end;
                                                                                            false -> xa_gtyp_fmt_cont_n("any", Subst, Kstk, N1)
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

%% Continuation step of `xa-gtyp-fmt-eval-n` formatting `(Name Arg1 Arg2)`, `(? T)`, `(fn (A B) R [eff])`, and `(union A B)`.
xa_gtyp_fmt_cont_n(Val, Subst, Kstk, N) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (N > 256) of
                true -> xa_gtyp_fmt_cont_n("...", Subst, Rem, N);
                false -> case (Kind =:= 0) of
                    true -> Nacc = (al_nth(2, Fr) ++ (" " ++ Val)),
                    Todo = al_nth(3, Fr),
                    case (Todo =:= nil orelse Todo =:= []) of
                        true -> xa_gtyp_fmt_cont_n(("(" ++ (al_nth(1, Fr) ++ (Nacc ++ ")"))), Subst, Rem, N);
                        false -> xa_gtyp_fmt_eval_n(al_car(Todo), Subst, al_cons([0, al_nth(1, Fr), Nacc, al_cdr(Todo)], Rem), N)
                    end;
                    false -> case (Kind =:= 1) of
                        true -> Cur = al_nth(1, Fr),
                        Nacc_1 = case (al_len(Cur) =:= 0) of
                            true -> Val;
                            false -> (Cur ++ (" " ++ Val))
                        end,
                        Todo_1 = al_nth(2, Fr),
                        case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                            true -> xa_gtyp_fmt_eval_n(al_nth(3, Fr), Subst, al_cons([2, Nacc_1, al_nth(4, Fr)], Rem), N);
                            false ->
                                xa_gtyp_fmt_eval_n(
                                    al_car(Todo_1),
                                    Subst,
                                    al_cons([1, Nacc_1, al_cdr(Todo_1), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                                    N
                                )
                        end;
                        false -> case (Kind =:= 2) of
                            true -> Feff = al_nth(2, Fr),
                            case ((Feff =:= nil orelse Feff =:= []) orelse
                                ((al_nth(1, Feff) =:= 0) andalso al_null(al_nth(2, Feff)))) of
                                true -> xa_gtyp_fmt_cont_n(("(fn (" ++ (al_nth(1, Fr) ++ (") " ++ (Val ++ ")")))), Subst, Rem, N);
                                false ->
                                    xa_gtyp_fmt_cont_n(
                                        ("(fn (" ++ (al_nth(1, Fr) ++ (") " ++ (Val ++ (" " ++ (xa_gtyp_fmt_eff(Feff) ++ ")")))))),
                                        Subst,
                                        Rem,
                                        N
                                    )
                            end;
                            false -> case (Kind =:= 3) of
                                true -> xa_gtyp_fmt_eval_n(al_nth(1, Fr), Subst, al_cons([4, Val], Rem), N);
                                false -> case (Kind =:= 4) of
                                    true -> xa_gtyp_fmt_cont_n(("(union " ++ (al_nth(1, Fr) ++ (" " ++ (Val ++ ")")))), Subst, Rem, N);
                                    false -> case (Kind =:= 6) of
                                        true -> xa_gtyp_fmt_cont_n(
                                            ("(" ++ (al_nth(1, Fr) ++ (" " ++ (Val ++ (" " ++ (al_nth(2, Fr) ++ ")")))))),
                                            Subst,
                                            Rem,
                                            N
                                        );
                                        false -> xa_gtyp_fmt_cont_n(("(? " ++ (Val ++ ")")), Subst, Rem, N)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Explicit-stack occurs check preventing cyclic/infinite unification bindings (bounded by 4x `xa-gtyp-size-lim` nodes).
xa_gtyp_occurs_p(Uid, Stk, Subst) ->
    xa_gtyp_occurs_n(Uid, Stk, Subst, 0).

%% Worker of `xa-gtyp-occurs-p` threading the visited-node count `n`.
xa_gtyp_occurs_n(Uid, Stk, Subst, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            N1 = (N + 1),
            _C = xa_gtyp_size_chk(N1, (4 * xa_gtyp_size_lim())),
            case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "uv")) of
                true -> case (al_nth(1, T0) =:= Uid) of
                    true -> true;
                    false -> xa_gtyp_occurs_n(Uid, Rem, Subst, N1)
                end;
                false -> case ((is_list(T0) andalso T0 =/= []) andalso ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m"))) of
                    true -> S1 = xa_rev_prepend(al_nth(2, T0), Rem),
                    Lits = xa_nth_safe(3, T0),
                    S2 = case (is_list(Lits) andalso Lits =/= []) of
                        true -> xa_rev_prepend(Lits, S1);
                        false -> S1
                    end,
                    xa_gtyp_occurs_n(Uid, S2, Subst, N1);
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h")) of
                        true -> Lits_1 = xa_nth_safe(2, T0),
                        xa_gtyp_occurs_n(
                            Uid,
                            case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                true -> xa_rev_prepend(Lits_1, Rem);
                                false -> Rem
                            end,
                            Subst,
                            N1
                        );
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "values")) of
                            true -> xa_gtyp_occurs_n(Uid, xa_rev_prepend(al_nth(1, T0), Rem), Subst, N1);
                            false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                true -> xa_gtyp_occurs_n(Uid, xa_rev_prepend(al_nth(1, T0), Rem), Subst, N1);
                                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                                    true -> xa_gtyp_occurs_n(Uid, al_cons(al_nth(1, T0), Rem), Subst, N1);
                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                                        true -> xa_gtyp_occurs_n(Uid, al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)), Subst, N1);
                                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "u")) of
                                            true -> xa_gtyp_occurs_n(Uid, [al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst, N1);
                                            false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                                                true -> xa_gtyp_occurs_n(Uid, [al_nth(2, T0) | al_cons(al_nth(3, T0), Rem)], Subst, N1);
                                                false -> case al_truthy(xa_vlin_p(T0)) of
                                                    true -> xa_gtyp_occurs_n(Uid, xa_vlu_push_vars(al_nth(2, T0), Rem), Subst, N1);
                                                    false -> xa_gtyp_occurs_n(Uid, Rem, Subst, N1)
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

%% Zips two parallel type-argument lists onto the unification constraint stack.
% -spec xa_gtyp_push_pairs(list(A), list(B), xa_comp_ana_pair_list(A, B)) -> xa_comp_ana_pair_list(A, B).
xa_gtyp_push_pairs(Xs, Ys, Stk) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> Stk;
        false -> xa_gtyp_push_pairs(al_cdr(Xs), al_cdr(Ys), al_cons(al_cons(al_car(Xs), al_car(Ys)), Stk))
    end.

%% Tests gradual compatibility between a parameterized container `("g"|"m" ctor args)` and a bare
%% container base name (`vec`, `list`/`pair`, `map`, `pvec`, `future`, `tuple`).
% -spec xa_gtyp_gradual_compat_p(any(), string()) -> boolean().
xa_gtyp_gradual_compat_p(G, S) ->
    C = al_nth(1, G),
    case (C =:= "vec") of
        true -> (S =:= "vec");
        false -> case (C =:= "tuple") of
            true -> (S =:= "vec");
            false -> case (C =:= "list") of
                true -> ((S =:= "list") orelse (S =:= "pair"));
                false -> case (C =:= "map") of
                    true -> (S =:= "map");
                    false -> case (C =:= "pair") of
                        true -> ((S =:= "pair") orelse (S =:= "list"));
                        false -> case (C =:= "pvec") of
                            true -> (S =:= "pvec");
                            false -> case (C =:= "future") of
                                true -> (S =:= "future");
                                false -> case (C =:= "pid") of
                                    true -> (S =:= "pid");
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tests gradual compatibility between a statically heterogeneous container `("h" ctor)` and a bare
%% container base string (allowing `"pair"` for `"list"`).
% -spec xa_gtyp_het_compat_str_p(any(), string()) -> boolean().
xa_gtyp_het_compat_str_p(H, S) ->
    C = al_nth(1, H),
    ((C =:= S) orelse ((C =:= "list") andalso (S =:= "pair"))).

%% Tests whether a statically heterogeneous container `("h" ctor)` may unify with a parameterized type
%% `("g" ctor args)`, permitting only unconstrained `any` (`nil`) element slots.
xa_gtyp_het_compat_g_p(H, G, Subst) ->
    Hc = al_nth(1, H),
    Gc = al_nth(1, G),
    Gargs = al_nth(2, G),
    case ((Hc =:= Gc) andalso (xa_list_len(Gargs) =:= 1)) of
        true -> al_null(xa_gtyp_deref(al_car(Gargs), Subst));
        false -> case ((Hc =:= "list") andalso (Gc =:= "pair") andalso (xa_list_len(Gargs) =:= 2)) of
            true -> (al_null(xa_gtyp_deref(al_nth(0, Gargs), Subst)) andalso
                al_null(xa_gtyp_deref(al_nth(1, Gargs), Subst)));
            false -> nil
        end
    end.

%% Type of a heterogeneous `(list ...)` literal: `("h" "list" ds)` records its distinct element types `ds` so
%% the literal can still flow into a closed-union element type such as `(list (or i64 str))`. It stays
%% element-less past `xa-gtyp-or-lim` distinct types or when an element type is not closed
%% (`xa-gtyp-het-closed-p`), so `ds` never holds a variable, skolem or function type that the instantiation,
%% generalization, erasure and effect-binding walkers would have to rewrite. An element-less literal still records
%% the resolved element types owing a negative effect claim as `("h" "list" nil obl)`, so the list owes them too.
xa_gtyp_mk_het_list(Ts, Subst) ->
    Ds = xa_gtyp_het_distinct(Ts, Subst, nil, 0),
    case (Ds =:= nil orelse Ds =:= []) of
        true -> xa_gtyp_mk_h("list", nil, xa_gtyp_het_obl_collect(Ts, Subst, nil));
        false -> ["h", "list", Ds]
    end.

%% Heterogeneous container type `("h" ctor ds obl)` with recorded element types `ds` and obligated element types
%% `obl` (`xa-gtyp-mk-het-list`), dropping empty trailing slots so a list owing nothing keeps its old shape.
xa_gtyp_mk_h(Ctor, Ds, Obl) ->
    case (is_list(Obl) andalso Obl =/= []) of
        true -> [
            "h",
            Ctor,
            case (is_list(Ds) andalso Ds =/= []) of
                true -> Ds;
                false -> nil
            end,
            Obl
        ];
        false -> case (is_list(Ds) andalso Ds =/= []) of
            true -> ["h", Ctor, Ds];
            false -> ["h", Ctor]
        end
    end.

%% Obligation slot (slot 3) of a heterogeneous type: the element types owing a negative effect claim, else nil.
xa_gtyp_het_obl(H) ->
    O = xa_nth_safe(3, H),
    case (is_list(O) andalso O =/= []) of
        true -> O;
        false -> nil
    end.

%% Distinct resolved element types of `ts` that owe a negative effect claim at any depth (`xa-gtyp-eff-claim-neg-p`,
%% which reads a nested obligated list through its slot 3), appended to `acc`.
xa_gtyp_het_obl_collect(Ts, Subst, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = xa_gtyp_deref(al_car(Ts), Subst),
            case al_truthy(xa_gtyp_eff_claim_neg_p(D, Subst)) of
                true ->
                    R = xa_gtyp_resolve_eval(D, Subst, nil),
                    xa_gtyp_het_obl_collect(
                        al_cdr(Ts),
                        Subst,
                        case al_truthy(xa_gtyp_or_member_p(R, Acc)) of
                            true -> Acc;
                            false -> al_cons(R, Acc)
                        end
                    );
                false -> xa_gtyp_het_obl_collect(al_cdr(Ts), Subst, Acc)
            end
    end.

%% Union of two obligation slots (`xa-gtyp-het-obl`), keeping the order of `a` then the new members of `b`.
xa_gtyp_het_obl_union(A, B) ->
    case (B =:= nil orelse B =:= []) of
        true -> A;
        false -> case al_truthy(xa_gtyp_or_member_p(al_car(B), A)) of
            true -> xa_gtyp_het_obl_union(A, al_cdr(B));
            false -> xa_gtyp_het_obl_union(xa_append_fast(A, [al_car(B)]), al_cdr(B))
        end
    end.

%% Collects the distinct (`equal`) dereferenced element types of a heterogeneous list literal, or `nil` once
%% more than `xa-gtyp-or-lim` of them turn up or one of them is not closed.
xa_gtyp_het_distinct(Ts, Subst, Acc, N) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = xa_gtyp_deref(al_car(Ts), Subst),
            case al_truthy(xa_gtyp_or_member_p(D, Acc)) of
                true -> xa_gtyp_het_distinct(al_cdr(Ts), Subst, Acc, N);
                false -> case (N >= xa_gtyp_or_lim()) of
                    true -> nil;
                    false -> case al_null(xa_gtyp_het_closed_p([D], Subst, 0)) of
                        true -> nil;
                        false -> xa_gtyp_het_distinct(al_cdr(Ts), Subst, al_cons(D, Acc), (N + 1))
                    end
                end
            end
    end.

%% Explicit-stack test that a type term is closed and first-order within a 64-node budget: no gradual `any`,
%% unbound unification variable, rigid skolem, generalized binding or function type (whose effects an
%% effect-polymorphic callee would have to bind) at any depth. Bound variables are followed through `subst`.
xa_gtyp_het_closed_p(Stk, Subst, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (N > 64) of
                true -> nil;
                false -> case (T0 =:= nil orelse T0 =:= []) of
                    true -> nil;
                    false -> case is_list(T0) of
                        true -> case ((T0 =:= "fn") orelse (T0 =:= "__het__")) of
                            true -> nil;
                            false -> xa_gtyp_het_closed_p(Rem, Subst, (N + 1))
                        end;
                        false -> case al_null((is_list(T0) andalso T0 =/= [])) of
                            true -> nil;
                            false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                                true -> S1 = xa_rev_prepend(al_nth(2, T0), Rem),
                                Lits = xa_nth_safe(3, T0),
                                xa_gtyp_het_closed_p(
                                    case (is_list(Lits) andalso Lits =/= []) of
                                        true -> xa_rev_prepend(Lits, S1);
                                        false -> S1
                                    end,
                                    Subst,
                                    (N + 1)
                                );
                                false -> case ((al_car(T0) =:= "h") andalso al_pairp(xa_gtyp_het_obl(T0))) of
                                    true -> nil;
                                    false -> case (al_car(T0) =:= "h") of
                                        true -> Lits_1 = xa_nth_safe(2, T0),
                                        xa_gtyp_het_closed_p(
                                            case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                                true -> xa_rev_prepend(Lits_1, Rem);
                                                false -> Rem
                                            end,
                                            Subst,
                                            (N + 1)
                                        );
                                        false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                            true -> xa_gtyp_het_closed_p(xa_rev_prepend(al_nth(1, T0), Rem), Subst, (N + 1));
                                            false -> case (al_car(T0) =:= "?") of
                                                true -> xa_gtyp_het_closed_p(al_cons(al_nth(1, T0), Rem), Subst, (N + 1));
                                                false -> case (al_car(T0) =:= "u") of
                                                    true -> xa_gtyp_het_closed_p([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst, (N + 1));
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

%% True when a heterogeneous list type records its element types. Only a literal (`xa-gtyp-mk-het-list`) or a
%% branch join of two literals records them; a type-variable binding or a container-literal element join
%% strips them (`xa-gtyp-strip-vec-tp`), so a recorded list always covers every element the value can hold.
xa_gtyp_het_list_elems_p(H) ->
    ((al_nth(1, H) =:= "list") andalso al_pairp(xa_nth_safe(2, H))).

%% Tests whether a dereferenced element type is a closed union or a nullable closed union.
xa_gtyp_or_elem_type_p(D, Subst) ->
    case xa_gtyp_or_p(D) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(D) andalso D =/= []) of
                true ->
                    case (al_car(D) =:= "?") of
                        true ->
                            xa_gtyp_or_p(xa_gtyp_deref(al_nth(1, D), Subst));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when a heterogeneous list literal type meets `(list E)` with a closed-union element `E`: the unifier
%% then checks every recorded element type against `E` on its own (`(list 1 "a")` into `(list (or i64 str))`).
xa_gtyp_het_or_elem_p(H, G, Subst) ->
    case al_truthy(xa_gtyp_het_list_elems_p(H)) of
        true ->
            case (al_nth(1, G) =:= "list") of
                true ->
                    case (xa_list_len(al_nth(2, G)) =:= 1) of
                        true ->
                            xa_gtyp_or_elem_type_p(xa_gtyp_deref(al_car(al_nth(2, G)), Subst), Subst);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Branch join of two heterogeneous list types: the result records the element types of both sides, or none
%% when either side records none; then it owes the obligations of both sides (slot 3, or a side's own recorded
%% obligated element types).
xa_gtyp_het_list_join(H1, H2, Subst) ->
    case (al_truthy(xa_gtyp_het_list_elems_p(H1)) andalso al_truthy(xa_gtyp_het_list_elems_p(H2))) of
        true -> xa_gtyp_mk_het_list(xa_append_fast(al_nth(2, H1), al_nth(2, H2)), Subst);
        false ->
            xa_gtyp_mk_h(
                "list",
                nil,
                xa_gtyp_het_obl_union(xa_gtyp_het_own_obl(H1, Subst), xa_gtyp_het_own_obl(H2, Subst))
            )
    end.

%% Obligations a heterogeneous type owes: its slot 3, or the obligated members of its recorded element types.
xa_gtyp_het_own_obl(H, Subst) ->
    xa_gtyp_het_obl_union(xa_gtyp_het_obl(H), xa_gtyp_het_obl_collect(xa_gtyp_het_elems(H), Subst, nil)).

%% Element types a heterogeneous literal type `("h" ctor elems)` carries (one per literal slot or distinct closed
%% set from `xa-gtyp-mk-het-list`), or `nil` when it carries none (an `append` result or non-closed element).
xa_gtyp_het_elems(H) ->
    Es = xa_nth_safe(2, H),
    case (is_list(Es) andalso Es =/= []) of
        true -> Es;
        false -> nil
    end.

%% Tests whether every rigid effect variable string in `evs1` appears in `evs2`.
xa_gtyp_evars_subset_p(Evs1, Evs2) ->
    case (Evs1 =:= nil orelse Evs1 =:= []) of
        true -> true;
        false -> case al_pairp(al_car(Evs1)) of
            true -> xa_gtyp_evars_subset_p(al_cdr(Evs1), Evs2);
            false -> case al_truthy(xa_str_in_list_p(al_car(Evs1), Evs2)) of
                true -> xa_gtyp_evars_subset_p(al_cdr(Evs1), Evs2);
                false -> nil
            end
        end
    end.

%% Tests whether an effect variable list contains an instantiated call-site effect unification variable `("euv" ...)`.
xa_gtyp_evars_has_euv_p(Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Evs)) andalso (al_car(al_car(Evs)) =:= "euv")) of
            true -> true;
            false -> xa_gtyp_evars_has_euv_p(al_cdr(Evs))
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

