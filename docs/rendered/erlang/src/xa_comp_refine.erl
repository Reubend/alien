% [Alien pure view (erlang) | 246 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_ref_low/1, xa_ref_low2/1, xa_ref_prefix_p/2, xa_ref_binder_sym_p/1, xa_ref_bind_pred/3, xa_ref_conj/2, xa_ref_type_head_p/2, xa_ref_preds_shape_p/1, xa_ref_param_head_p/1, xa_ref_base_ok_p/2, xa_ref_base_atomic_p/2, xa_ref_spec_kind/3, xa_ref_chk_spec/3, xa_ref_collect_tnames/2, xa_ref_hdr_tpset/1, xa_ref_fv_lim/0, xa_ref_fv_binder_head_p/1, xa_ref_fv_opaque_head_p/1, xa_ref_qq_form_p/1, xa_ref_qq_hole_p/1, xa_ref_qq_code/1, xa_ref_fv_literal_sym_p/1, xa_ref_fv_bnd_name/1, xa_ref_fv_add_names/2, xa_ref_fv_push_inits/3, xa_ref_fv_push_inits_seq/3, xa_ref_fv_lam_body/1, xa_ref_fv_scan/6, xa_ref_fv_add_head/4, xa_ref_fv_push_binder/4, xa_ref_fv_push_lam_refs/4, xa_ref_fv_push_lam_ret/4, xa_ref_fv_push_spec/4, xa_ref_ctr_elems/2, xa_ref_fv_push_leaves/4, xa_ref_rec_leaves/2, xa_ref_fv_push_bnd_specs/5, xa_ref_fv_push_var_specs/4, xa_ref_fv_push_param_refs/4, xa_ref_fv_push_pat_slots/4, xa_ref_fv_push_pat_code/4, xa_ref_fv_push_rec_items/2, xa_ref_fv_push_clauses/5, xa_ref_recv_after_p/1, xa_ref_clause_binds/3, xa_ref_fv_pat_names/3, xa_ref_pat_var_p/2, xa_ref_fv_chk_preds/4, xa_ref_fv_chk_rec/4, xa_ref_collect_vars/2, xa_ref_put_vars/2, xa_ref_collect_refs/5, xa_ref_chain_loop/5, xa_ref_resolve_one/3, xa_ref_resolve_all/4, xa_ref_level_pred/2, xa_ref_levels_pred/3, xa_ref_alias_pred/3, xa_ref_alias_pred_tp/4, xa_ref_hy_heads/2, xa_ref_free_refs/2, xa_ref_alias_part/6, xa_ref_alias_parts_decl/6, xa_ref_recal_tgt/3, xa_ref_ratab/2, xa_ref_ctr_alias_part/5, xa_ref_alias_parts/6, xa_ref_hy_chk/4, xa_ref_hy_chk_binders/6, xa_ref_hy_chk_def/6, xa_ref_hy_chk_ret/6, xa_ref_slot_specs/3, xa_ref_hy_chk_fields/5, xa_ref_hy_chk_form/3, xa_ref_hy_walk/3, xa_ref_hy_chk_node/5, xa_ref_tp_chk_node/5, xa_ref_tp_ret_head/3, xa_ref_tp_chk_specs/4, xa_ref_tp_chk_bnds/4, xa_ref_tp_chk_type/4, xa_ref_tp_chk_leaves/4, xa_ref_typed_bnd_p/1, xa_ref_typed_var_p/1, xa_ref_hy_chk_bnd/6, xa_ref_hy_chk_let_bnds/6, xa_ref_hy_chk_seq_bnds/5, xa_ref_hy_chk_vars/6, xa_ref_hy_chk_lam/5, xa_ref_scope_tps/2, xa_ref_tp_names/2, xa_ref_hy_env_add/2, xa_ref_hy_env_put/2, xa_ref_hy_push/5, xa_ref_hy_push_decl/4, xa_ref_hy_push_decls/4, xa_ref_hy_push_bnd_specs/5, xa_ref_hy_push_var_specs/4, xa_ref_hy_push_lam/4, xa_ref_hy_push_def/4, xa_ref_hy_push_body/3, xa_ref_req_method_p/1, xa_ref_sig_parts/1, xa_ref_hy_push_trait/4, xa_ref_hy_push_sig/4, xa_ref_hy_push_ctrs/3, xa_ref_hy_push_ret/5, xa_ref_hy_push_spec/4, xa_ref_recal_name/3, xa_ref_ctral_name/3, xa_ref_hy_push_recal/6, xa_ref_hy_push_leaves/4, xa_ref_hy_push_specs/4, xa_ref_hy_push_fields/4, xa_ref_hy_push_vars/4, xa_ref_tail/2, xa_ref_hy_push_inits/3, xa_ref_hy_push_seq/4, xa_ref_hy_push_pat_slots/4, xa_ref_hy_push_pat_code/4, xa_ref_hy_push_cls/4, xa_ref_unwrap_opt/2, xa_ref_rewrap_opt/2, xa_ref_type_pred_base/6, xa_ref_type_pred/6, xa_ref_rw_binder/5, xa_ref_rw_binders/6, xa_ref_rw_ret/5, xa_ref_ret_pred_form_p/3, xa_ref_rw_ret_spec/5, xa_ref_rw_values_slots/8, xa_ref_values_ret_p/1, xa_ref_rw_def/3, xa_ref_promote_fields/4, xa_ref_rw_struct/3, xa_ref_struct_grouped_p/3, xa_ref_field_texpr_p/3, xa_ref_rw_variant/5, xa_ref_rw_vars/6, xa_ref_rw_data/3, xa_ref_rw_type_form/2, xa_ref_lam_guard/2, xa_ref_lam_params/6, xa_ref_lam_plist_p/1, xa_ref_lam_form_p/1, xa_ref_lam_ret_guard/2, xa_ref_lam_ret_pred/4, xa_ref_rw_lam/4, xa_ref_mk_assert/3, xa_ref_rw_let_bnds/7, xa_ref_fold_letstar/5, xa_ref_rw_let_form/5, xa_ref_rw_bind_vars/7, xa_ref_rw_bind_form/5, xa_ref_rw_some_bnds/7, xa_ref_rw_some_form/5, xa_ref_lam_fix/4, xa_ref_lam_eval/6, xa_ref_lam_decl/4, xa_ref_lam_decls/5, xa_ref_qq_eval/7, xa_ref_lam_cont/4, xa_ref_rw_lams/4, xa_ref_def_head_p/1, xa_ref_spec_maybe_p/1, xa_ref_ty_refined_loop/2, xa_ref_ty_refined_p/1, xa_ref_binders_refined_p/1, xa_ref_lam_binders_need_p/1, xa_ref_lam_strip_preds/1, xa_ref_lam_strip_loop/2, xa_ref_vars_refined_p/1, xa_ref_ret_refined_p/1, xa_ref_needs_top_p/1, xa_ref_def_refined_p/1, xa_ref_members_refined_p/1, xa_ref_has_upper_p/3, xa_ref_lam_head_kind/1, xa_ref_lam_push_spine/2, xa_ref_lam_refined_p/1, xa_ref_node_refined_p/2, xa_ref_bnds_refined_p/1, xa_ref_needs_p/1, xa_ref_rw_top/4, xa_ref_names_alias_loop/3, xa_ref_self_hit_lvs/2, xa_ref_chk_no_self/3, xa_ref_rec_alias_form_p/1, xa_ref_type_form_name/1, xa_ref_rec_alias_set/2, xa_ref_rec_alias_seed/2, xa_ref_rec_alias_fix/3, xa_ref_rec_alias_step/3, xa_ref_chk_rec_cycles/4, xa_ref_rec_cyc_walk/7, xa_ref_rec_chain_hit_p/4, xa_ref_chk_rec_self/3, xa_ref_rec_self_hit/4, xa_ref_rw_member_def/4, xa_ref_rw_members/5, xa_ref_rw_trait/4, xa_ref_rw_trait_ms/5, xa_ref_rw_trait_def/4, xa_ref_rw_trait_sig/4, xa_ref_trait_params/7, xa_ref_trait_ret/5, xa_ref_refined_names/1, xa_ref_refined_names_loop/3, xa_ref_desugar/1, xa_ref_lower_lams/4, xa_ref_lower_lvs/3, xa_ref_lower_ratab/5, xa_ref_lower_rec/4, xa_ref_lower_rec_core/4, xa_ref_lower_rec_list/5, xa_ref_lower_rec_items/5, xa_ref_chk_rec_decls/3, xa_ref_chk_exported/4, xa_ref_chk_exported_loop/3, xa_ref_exported_err/2, xa_ref_chk_exported_recs/4, xa_ref_ctr_alias_form_p/2, xa_ref_rec_reach/7, xa_ref_priv_hit/2, xa_ref_desugar_if/2, xa_ref_field_tail_ok_p/1, xa_ref_mk_param/1, xa_ref_acc_ret/1, xa_ref_upd_param/2, xa_ref_type_nm/1, xa_ref_vecset_seal/2, xa_ref_union_mem_nm/2, xa_ref_seal_lim/0, xa_ref_union_parts/1, xa_ref_vecset_seal_stk/4, xa_ref_vecset_or_seal/3, xa_ta_sub_eff_tok/2, xa_ta_sub_eff_list/3, xa_ta_sub_eff/2, xa_ref_has_assert_p/1, xa_ref_lower_assert_ev/4, xa_ref_lower_assert_cont/3, xa_ref_lower_check/2, xa_ref_lower_asserts/2, xa_ref_lower_assert_list/3, xa_parse_uint_str/3]).

%% Lowercased print name of a symbol, the spelling every declaration table in the compiler is keyed by.
xa_ref_low(X) ->
    string:lowercase(al_str(X)).

%% `xa-ref-low` for a candidate binder of any shape: a non-symbol can never match a declaration name.
xa_ref_low2(X) ->
    case is_atom(X) of
        true -> xa_ref_low(X);
        false -> ""
    end.

%% True when `s` starts with `pfx`, used for the generated `<struct>-with-<field>` updater exemption.
xa_ref_prefix_p(S, Pfx) ->
    case (al_len(S) >= al_len(Pfx)) of true -> string_eq_at(S, 0, Pfx); false -> nil end.

%% True when `x` can bind a refinement predicate: a plain non-reserved symbol, never a keyword, number,
%% effect token, qualified name or list.
xa_ref_binder_sym_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    case (not (X =:= true)) of
                        true ->
                            begin
                                S = xa_ref_low(X),
                                ((al_len(S) > 0) andalso
                                    (not (al_at(S, 0) =:= 33)) andalso
                                    (not (S =:= "_")) andalso
                                    (not (S =:= "nil")) andalso
                                    (string_find(S, "/", 0) < 0))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Binds a refinement predicate's binder to the value it constrains with a `let` instead of renaming the binder
%% inside the predicate. That is capture-avoiding in both directions: a binding inside the predicate that
%% shadows the binder keeps its own meaning, and a predicate that mentions the target name reads the target it
%% always meant, so no rename can turn a predicate into a tautology.
xa_ref_bind_pred(Pred, Bsym, To) ->
    case (Pred =:= nil orelse Pred =:= []) of
        true -> nil;
        false -> ['let', [[Bsym, To]], Pred]
    end.

%% Conjoins an alias predicate with an inline one, dropping either side when it is absent.
xa_ref_conj(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> ['and', A, B]
        end
    end.

%% True when `hd` heads a type expression rather than a predicate call, so `(map k (vec k))` is never read as a
%% refinement of `map` and `(> p 0)` always is.
xa_ref_type_head_p(Hd, Tnames) ->
    case is_atom(Hd) of
        true ->
            begin
                S = xa_ref_low(Hd),
                case xa_builtin_type_name_p(S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xa_numeric_type_name_p(S) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                (not al_null(xa_sb_has_p(S, Tnames)))
                        end
                end
            end;
        false -> nil
    end.

%% True when every element of `ps` is a call-shaped predicate form, the locked refinement grammar for the
%% predicates of a refinement spec (several predicates mean their conjunction).
xa_ref_preds_shape_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Ps)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(Ps))) andalso
                is_atom(al_car(al_car(Ps)))) of
                true -> xa_ref_preds_shape_p(al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% Names a type head that takes type arguments or structure, so it can never be the base of a refinement spec;
%% `(map k (vec k))` and `(fn (a) bool)` stay type applications; Wave-T18 borrow heads (`&vec`, `&strbuf` ...) too.
xa_ref_param_head_p(S) ->
    case xa_bor_head_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_str_in(
                S,
                "fn",
                "function",
                "values",
                "struct",
                "data",
                "type",
                "module",
                "import",
                "?",
                "tuple",
                "or",
                "opt",
                "map",
                "vec",
                "vector",
                "pvec",
                "list",
                "pair",
                "future",
                "pid",
                "t",
                "nil",
                "_",
                "any",
                "record",
                "!record"
            )
    end.

%% True when `hd` can be the base of a refinement spec: a symbol naming an atomic type, a 0-arity declared type
%% or another refinement alias, per the locked Wave-T12 refinement grammar (never a compound type expression).
xa_ref_base_ok_p(Hd, Tnames) ->
    case is_atom(Hd) of
        true ->
            case (not (Hd =:= nil orelse Hd =:= [])) of
                true ->
                    begin
                        S = xa_ref_low(Hd),
                        case (al_len(S) > 0) of
                            true ->
                                case (not (al_at(S, 0) =:= 33)) of
                                    true ->
                                        case al_null(xa_ref_param_head_p(S)) of
                                            true ->
                                                begin
                                                    Ar = xa_sb_get_val(S, Tnames),
                                                    ((Ar =:= nil orelse Ar =:= []) orelse (Ar =:= 0))
                                                end;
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
    end.

%% True when the base of a refinement spec provably takes no type arguments: an atomic builtin or numeric
%% type, or a type this unit declares with arity 0. Such a base can never head a type application, so a
%% binder that merely shares a declared type's name (`(type Port (i64 p ...))`, whose own folded name is the
%% binder, or a binder named after a sibling struct) is still a binder, not a type argument.
xa_ref_base_atomic_p(Hd, Tnames) ->
    case is_atom(Hd) of
        true ->
            begin
                S = xa_ref_low(Hd),
                case xa_builtin_type_name_p(S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xa_numeric_type_name_p(S) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                (xa_sb_get_val(S, Tnames) =:= 0)
                        end
                end
            end;
        false -> nil
    end.

%% Classifies a type expression: 2 for a well-formed refinement spec `(Base binder pred ...)`, 1 for an attempt
%% whose binder is unusable (rejected by the caller), 0 for a plain or parameterized type. A generic type parameter
%% of the scope (`tpset`) is no refinement base, exactly as in alien-eval: it names neither an atomic type nor an alias.
xa_ref_spec_kind(Texpr, Tnames, Tpset) ->
    case (al_null((is_list(Texpr) andalso Texpr =/= [])) orelse
        al_null(xa_asm_proper_list_p(Texpr)) orelse
        (xa_list_len(Texpr) < 3)) of
        true -> 0;
        false ->
            B = al_nth(1, Texpr),
            Ps = al_cdr(al_cdr(Texpr)),
            Atomic = xa_ref_base_atomic_p(al_car(Texpr), Tnames),
            case al_null(xa_ref_base_ok_p(al_car(Texpr), Tnames)) of
                true -> 0;
                false -> case (not al_null(xa_sb_has_p(xa_ref_low2(al_car(Texpr)), Tpset))) of
                    true -> 0;
                    false -> case al_null(xa_ref_preds_shape_p(Ps)) of
                        true -> 0;
                        false -> case (not al_null(xa_sb_has_p(xa_ref_low2(B), Tpset))) of
                            true -> 0;
                            false -> case ((Atomic =:= nil orelse Atomic =:= []) andalso
                                (not al_null(xa_sb_has_p(xa_ref_low2(B), Tnames)))) of
                                true -> 0;
                                false -> case ((Atomic =:= nil orelse Atomic =:= []) andalso
                                    is_atom(B) andalso
                                    al_truthy(xa_ref_type_head_p(B, Tnames))) of
                                    true -> 0;
                                    false -> case al_null(xa_ref_binder_sym_p(B)) of
                                        true -> 1;
                                        false -> 2
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Rejects a refinement spec whose binder is not a plain variable symbol, keeping a malformed alias or field
%% from silently compiling as an unconstrained type.
xa_ref_chk_spec(Kind, Texpr, Ctx) ->
    case (Kind =:= 1) of
        true -> error(("Type error: refinement binder must be a variable symbol in " ++ (Ctx ++ (": " ++ format_sexp(Texpr)))));
        false -> true
    end.

%% Collects every declared struct, ADT and type-alias name of the unit with its arity, the vocabulary that keeps
%% a refinement spec apart from a parameterized type application.
xa_ref_collect_tnames(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(xa_str_in(xa_ref_low(al_car(F)), "type", "struct", "defstruct", "data"))) of
                true ->
                    H = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                    xa_ref_collect_tnames(al_cdr(Forms), xa_avl_put(al_nth(0, H), al_nth(1, H), Acc));
                false -> xa_ref_collect_tnames(al_cdr(Forms), Acc)
            end
    end.

%% Type parameters of a `(type (Name a) ...)` header as a lookup set, so a generic alias body never reads its own
%% parameter as a refinement binder.
xa_ref_hdr_tpset(Hdr) ->
    xa_str_list_to_avl(al_nth(2, xa_parse_type_hdr(Hdr, "Type error")), nil).

%% Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
%% the check never turns a pathological but legal predicate into a compile error.
xa_ref_fv_lim() ->
    2048.

%% Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
%% their expression positions are scanned (a `case` key and a `match` pattern are data, never references).
xa_ref_fv_binder_head_p(S) ->
    xa_str_in(
        S,
        "let",
        "let*",
        "lambda",
        "par-let",
        "bind",
        "mv-let",
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "case",
        "match",
        "recv-match",
        "cond"
    ).

%% Heads whose sub-expression the free-variable scan skips: `quote` and a vector literal, whose data are not
%% expressions at all (a `quasiquote` template is data too, but its holes are code: `xa-ref-qq-code`). Every other form,
%% a binding form the scan does not model included, has all of its arguments scanned as expressions, so an unmodelled
%% binder fails closed as a free name instead of hiding a real free variable (a skipped `case` or `match` arm let
%% `(case p ((0) t) (t (= p y)))` read the use site's `y`).
xa_ref_fv_opaque_head_p(S) ->
    xa_str_in(S, "quote", "__xa_vec_lit").

%% True for a well-formed `(quasiquote T)` form, the one shape the expander lowers as a template.
xa_ref_qq_form_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (xa_ref_low2(al_car(X)) =:= "quasiquote") andalso
        al_pairp(al_cdr(X)) andalso
        al_null(al_cdr(al_cdr(X)))).

%% True for a well-formed `,` or `,@` hole, `(unquote E)` or `(unquote-splicing E)`, of a quasiquote template.
xa_ref_qq_hole_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xa_str_in(xa_ref_low2(al_car(X)), "unquote", "unquote-splicing")) of
                true ->
                    (al_pairp(al_cdr(X)) andalso al_null(al_cdr(al_cdr(X))));
                false -> nil
            end;
        false -> nil
    end.

%% The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, found with the nesting depth the
%% expander tracks (`xa-chk-push-qq-unq-raw`), or nil for a malformed form. Every other part of `T` is data, never a
%% reference, a call or a `lambda`: scanning `` `(a b) `` as code read the literal `b` as a free variable.
xa_ref_qq_code(X) ->
    case al_truthy(xa_ref_qq_form_p(X)) of
        true -> xa_chk_push_qq_unq_raw([al_cons(al_nth(1, X), 0)], nil);
        false -> nil
    end.

%% Names that are values in their own right rather than references: `t`, `nil`, a keyword, an effect token.
xa_ref_fv_literal_sym_p(X) ->
    case (X =:= nil orelse X =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (X =:= true) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    begin
                        S = xa_ref_low(X),
                        ((S =:= "t") orelse
                            (S =:= "nil") orelse
                            (S =:= "_") orelse
                            ((al_len(S) > 0) andalso ((al_at(S, 0) =:= 58) orelse (al_at(S, 0) =:= 33))))
                    end
            end
    end.

%% Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
xa_ref_fv_bnd_name(B) ->
    case is_atom(B) of
        true -> B;
        false -> case al_null((is_list(B) andalso B =/= [])) of
            true -> nil;
            false -> case is_atom(al_car(B)) of
                true -> al_car(B);
                false -> case (al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B)))) of
                    true -> al_car(al_car(B));
                    false -> nil
                end
            end
        end
    end.

%% Adds every name a binding or parameter list introduces to the scope set.
xa_ref_fv_add_names(Bs, Sc) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Sc;
        false ->
            Nm = xa_ref_fv_bnd_name(al_car(Bs)),
            xa_ref_fv_add_names(
                al_cdr(Bs),
                case is_atom(Nm) of
                    true -> xa_avl_put(xa_ref_low(Nm), true, Sc);
                    false -> Sc
                end
            )
    end.

%% Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
xa_ref_fv_push_inits(Bs, Sc, Stk) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bs),
            xa_ref_fv_push_inits(
                al_cdr(Bs),
                Sc,
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> al_cons(al_cons(al_nth(1, B), Sc), Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names
%% earlier bindings introduce and no later one. Extending the scope with all of them upfront would let a
%% later binding back-shadow a free name in an earlier initializer, so `(let* ((a y) (y 1)) (= p a))` read
%% the use site's `y` while the scan called it bound.
xa_ref_fv_push_inits_seq(Bs, Sc, Stk) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bs),
            Nm = xa_ref_fv_bnd_name(B),
            Nstk = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_cons(al_nth(1, B), Sc), Stk);
                false -> Stk
            end,
            xa_ref_fv_push_inits_seq(
                al_cdr(Bs),
                case is_atom(Nm) of
                    true -> xa_avl_put(xa_ref_low(Nm), true, Sc);
                    false -> Sc
                end,
                Nstk
            )
    end.

%% Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
%% tokens are types rather than expressions.
xa_ref_fv_lam_body(E) ->
    Rest = al_cdr(al_cdr(E)),
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (xa_ref_low(al_car(Rest)) =:= "->")) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end.

%% Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
%% inside the predicate and a call head (a function name) may appear. A refined alias is expanded at every
%% use site, so a free name would silently capture whatever the use site happens to bind under that name
%% (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns
%% the set `hs` extended with every free call head; a nil `ctx` only collects heads and rejects nothing, and a `t`
%% `ctx` collects every free value name too (`xa-ref-free-refs`). `tn` is the unit's declared type names plus its
%% ADT variants under `__data_var:`.
xa_ref_fv_scan(Stk, Bsym, Ctx, Hs, Tn, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Hs;
        false -> case (N > xa_ref_fv_lim()) of
            true -> Hs;
            false -> It = al_car(Stk),
            E = al_car(It),
            Sc = al_cdr(It),
            Rem = al_cdr(Stk),
            case al_truthy(xa_ref_fv_literal_sym_p(E)) of
                true -> xa_ref_fv_scan(Rem, Bsym, Ctx, Hs, Tn, (N + 1));
                false -> case (is_atom(E) andalso
                    ((Ctx =:= nil orelse Ctx =:= []) orelse
                        (xa_ref_low(E) =:= xa_ref_low(Bsym)) orelse
                        (not al_null(xa_sb_has_p(xa_ref_low(E), Sc))))) of
                    true -> xa_ref_fv_scan(Rem, Bsym, Ctx, Hs, Tn, (N + 1));
                    false -> case (is_atom(E) andalso (Ctx =:= true)) of
                        true -> xa_ref_fv_scan(Rem, Bsym, Ctx, xa_avl_put(xa_ref_low(E), true, Hs), Tn, (N + 1));
                        false -> case is_atom(E) of
                            true -> error(("Type error: refinement predicate in " ++ (Ctx ++ (" references free variable " ++ (al_str(E) ++ ("; only the binder " ++ (al_str(Bsym) ++ " and function names may appear")))))));
                            false -> case al_null((is_list(E) andalso E =/= [])) of
                                true -> xa_ref_fv_scan(Rem, Bsym, Ctx, Hs, Tn, (N + 1));
                                false -> case al_null(xa_asm_proper_list_p(E)) of
                                    true -> xa_ref_fv_scan(Rem, Bsym, Ctx, Hs, Tn, (N + 1));
                                    false -> case al_null(is_atom(al_car(E))) of
                                        true -> xa_ref_fv_scan(xa_nt_gref_push_pol(E, Sc, Rem), Bsym, Ctx, Hs, Tn, (N + 1));
                                        false -> case al_truthy(xa_ref_fv_opaque_head_p(xa_ref_low(al_car(E)))) of
                                            true -> xa_ref_fv_scan(Rem, Bsym, Ctx, Hs, Tn, (N + 1));
                                            false -> case (xa_ref_low(al_car(E)) =:= "quasiquote") of
                                                true -> xa_ref_fv_scan(xa_nt_gref_push_pol(xa_ref_qq_code(E), Sc, Rem), Bsym, Ctx, Hs, Tn, (N + 1));
                                                false -> case al_truthy(xa_ref_fv_binder_head_p(xa_ref_low(al_car(E)))) of
                                                    true -> xa_ref_fv_scan(xa_ref_fv_push_binder(E, Sc, Tn, Rem), Bsym, Ctx, Hs, Tn, (N + 1));
                                                    false -> xa_ref_fv_scan(
                                                        xa_nt_gref_push_pol(al_cdr(E), Sc, Rem),
                                                        Bsym,
                                                        Ctx,
                                                        xa_ref_fv_add_head(al_car(E), Bsym, Sc, Hs),
                                                        Tn,
                                                        (N + 1)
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

%% Records call head `h` in the head set unless it names the binder, a name bound inside the predicate or a core
%% special form, which no local binding can shadow (`(let ((or f)) (or a b))` still means the special form).
xa_ref_fv_add_head(H, Bsym, Sc, Hs) ->
    S = xa_ref_low(H),
    case ((S =:= xa_ref_low(Bsym)) orelse
        (not al_null(xa_sb_has_p(S, Sc))) orelse
        al_truthy(xa_chk_shape_special_p(S))) of
        true -> Hs;
        false -> xa_avl_put(S, true, Hs)
    end.

%% Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
%% inline refinement spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: the
%% lambda pass checks each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use
%% site's `y` (`xa-ref-fv-push-bnd-specs`).
xa_ref_fv_push_binder(E, Sc, Tn, Rem) ->
    Hs = xa_ref_low(al_car(E)),
    Bs = xa_nth_safe(1, E),
    Nsc = xa_ref_fv_add_names(Bs, Sc),
    case (Hs =:= "lambda") of
        true -> xa_ref_fv_push_lam_refs(E, Nsc, Tn, xa_nt_gref_push_pol(xa_ref_fv_lam_body(E), Nsc, Rem));
        false -> case ((Hs =:= "let") orelse (Hs =:= "par-let")) of
            true -> xa_ref_fv_push_bnd_specs(
                Bs,
                Sc,
                nil,
                Tn,
                xa_ref_fv_push_inits(Bs, Sc, xa_nt_gref_push_pol(al_cdr(al_cdr(E)), Nsc, Rem))
            );
            false -> case (Hs =:= "let*") of
                true -> xa_ref_fv_push_bnd_specs(
                    Bs,
                    Sc,
                    true,
                    Tn,
                    xa_ref_fv_push_inits_seq(Bs, Sc, xa_nt_gref_push_pol(al_cdr(al_cdr(E)), Nsc, Rem))
                );
                false -> case ((Hs =:= "if-some") orelse (Hs =:= "when-some")) of
                    true -> Sbs = case ((is_list(Bs) andalso Bs =/= []) andalso is_atom(al_car(Bs))) of
                        true -> [Bs];
                        false -> Bs
                    end,
                    Snsc = xa_ref_fv_add_names(Sbs, Sc),
                    Rest = al_cdr(al_cdr(E)),
                    ThenEs = case (Hs =:= "if-some") of
                        true ->
                            case (is_list(Rest) andalso Rest =/= []) of
                                true -> [al_car(Rest)];
                                false -> nil
                            end;
                        false -> Rest
                    end,
                    ElseEs = case ((Hs =:= "if-some") andalso (is_list(Rest) andalso Rest =/= [])) of
                        true -> al_cdr(Rest);
                        false -> nil
                    end,
                    xa_ref_fv_push_bnd_specs(
                        Sbs,
                        Sc,
                        true,
                        Tn,
                        xa_ref_fv_push_inits_seq(
                            Sbs,
                            Sc,
                            xa_nt_gref_push_pol(ThenEs, Snsc, xa_nt_gref_push_pol(ElseEs, Sc, Rem))
                        )
                    );
                    false -> case ((Hs =:= "if-match") orelse (Hs =:= "when-match")) of
                        true -> Pat = xa_nth_safe(1, E),
                        Scrut = xa_nth_safe(2, E),
                        Rest_1 = xa_ref_tail(3, E),
                        Psc = xa_ref_clause_binds(Pat, Tn, Sc),
                        ThenEs_1 = case (Hs =:= "if-match") of
                            true ->
                                case (is_list(Rest_1) andalso Rest_1 =/= []) of
                                    true -> [al_car(Rest_1)];
                                    false -> nil
                                end;
                            false -> Rest_1
                        end,
                        ElseEs_1 = case ((Hs =:= "if-match") andalso (is_list(Rest_1) andalso Rest_1 =/= [])) of
                            true -> al_cdr(Rest_1);
                            false -> nil
                        end,
                        xa_ref_fv_push_pat_code(
                            Pat,
                            Sc,
                            Tn,
                            al_cons(al_cons(Scrut, Sc), xa_nt_gref_push_pol(ThenEs_1, Psc, xa_nt_gref_push_pol(ElseEs_1, Sc, Rem)))
                        );
                        false -> case ((Hs =:= "bind") orelse (Hs =:= "mv-let")) of
                            true -> xa_ref_fv_push_var_specs(
                                Bs,
                                Nsc,
                                Tn,
                                al_cons(al_cons(xa_nth_safe(2, E), Sc), xa_nt_gref_push_pol(al_cdr(al_cdr(al_cdr(E))), Nsc, Rem))
                            );
                            false -> case (Hs =:= "cond") of
                                true -> xa_ref_fv_push_clauses(al_cdr(E), Sc, 0, Tn, Rem);
                                false -> case (Hs =:= "case") of
                                    true -> al_cons(al_cons(Bs, Sc), xa_ref_fv_push_clauses(al_cdr(al_cdr(E)), Sc, 1, Tn, Rem));
                                    false -> case (Hs =:= "recv-match") of
                                        true -> xa_ref_fv_push_clauses(al_cdr(E), Sc, 2, Tn, Rem);
                                        false -> al_cons(al_cons(Bs, Sc), xa_ref_fv_push_clauses(al_cdr(al_cdr(E)), Sc, 2, Tn, Rem))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Pushes the inline refinements of a `lambda` nested in an alias predicate: the `(x T pred)` slot of a parameter and
%% every predicate of an inline spec `(Base b pred ...)` on a parameter or on the `->` return, and the predicate of a
%% two-element `(Alias pred)` return (`xa-ref-fv-push-lam-ret`). The lambda pass lowers each into an always-on check run
%% inside the lambda, so each is scanned like its body, a spec binder in scope on top of the lambda's own parameters (a
%% free `y` in `(lambda ((a i64 (= a y))) ...)` read the use site's `y`).
xa_ref_fv_push_lam_refs(E, Nsc, Tn, Stk) ->
    Sig = xa_split_defun_sig(al_cdr(al_cdr(E))),
    xa_ref_fv_push_param_refs(
        xa_nth_safe(1, E),
        Nsc,
        Tn,
        case al_truthy(al_nth(0, Sig)) of
            true -> xa_ref_fv_push_lam_ret(al_nth(1, Sig), Nsc, Tn, Stk);
            false -> Stk
        end
    ).

%% Pushes the code of a nested `lambda`'s `->` return: the predicate of a two-element `(T pred)` return over a 0-arity
%% declared type or a compound type (a refined container or an inline spec), which the always-on return guard checks
%% with `result` bound (`xa-ref-lam-ret-pred`), under `sc` plus `result`, with the head's own spec; any other return goes
%% through `xa-ref-fv-push-spec`. Read only as a spec, `-> (Port (= result y))` inside a record alias's field spec left
%% `y` unscanned, so every `--check-contracts` tier read the caller's `y`.
xa_ref_fv_push_lam_ret(Rawret, Sc, Tn, Stk) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_asm_proper_list_p(Rawret)) andalso
        (xa_list_len(Rawret) =:= 2) andalso
        (al_pairp(al_car(Rawret)) orelse
            (is_atom(al_car(Rawret)) andalso
                (not al_null(al_car(Rawret))) andalso
                (xa_sb_get_val(xa_ref_low(al_car(Rawret)), Tn) =:= 0))) andalso
        al_truthy(xa_ref_ret_pred_form_p(al_nth(1, Rawret), Tn, nil))) of
        true ->
            xa_ref_fv_push_spec(
                al_car(Rawret),
                Sc,
                Tn,
                al_cons(al_cons(al_nth(1, Rawret), xa_avl_put("result", true, Sc)), Stk)
            );
        false -> xa_ref_fv_push_spec(Rawret, Sc, Tn, Stk)
    end.

%% Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
%% desugaring reads it (`xa-ref-type-pred`), under the scope extended with its binder, and those of every field spec
%% of an inline record (`xa-ref-rec-leaves`) or element and key spec of a container (`xa-ref-ctr-elems`), which the
%% record or element check runs under the same scope; any other annotation pushes nothing. Stopping at `(? ...)` hid a
%% lambda parameter `(a (? (i64 q (= q y))))` from the scan, and stopping at a record hid
%% `(let (((r (record (:k (i64 q (= q y))))) p)) t)`.
xa_ref_fv_push_spec(Texpr, Sc, Tn, Stk) ->
    U = al_car(xa_ref_unwrap_opt(Texpr, 0)),
    case (xa_ref_spec_kind(U, Tn, nil) =:= 2) of
        true -> xa_nt_gref_push_pol(al_cdr(al_cdr(U)), xa_avl_put(xa_ref_low(al_nth(1, U)), true, Sc), Stk);
        false -> case al_truthy(xa_rec_type_p(U)) of
            true -> xa_ref_fv_push_leaves(xa_ref_rec_leaves([U], nil), Sc, Tn, Stk);
            false -> case (not al_null(xa_ref_ctr_elems(U, Tn))) of
                true -> xa_ref_fv_push_leaves(xa_ref_ctr_elems(U, Tn), Sc, Tn, Stk);
                false -> Stk
            end
        end
    end.

%% The key and element types of a container annotation `xa-ref-ctr-parts` splits, a nil key type left out, or nil for
%% any other type: the types whose specs an element check runs.
xa_ref_ctr_elems(U, Tn) ->
    Parts = xa_ref_ctr_parts(U, Tn),
    case (Parts =:= nil orelse Parts =:= []) of
        true -> nil;
        false -> case al_null(al_nth(1, Parts)) of
            true -> [al_nth(2, Parts)];
            false -> [al_nth(1, Parts), al_nth(2, Parts)]
        end
    end.

%% `xa-ref-fv-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
xa_ref_fv_push_leaves(Ts, Sc, Tn, Stk) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Stk;
        false -> xa_ref_fv_push_leaves(al_cdr(Ts), Sc, Tn, xa_ref_fv_push_spec(al_car(Ts), Sc, Tn, Stk))
    end.

%% Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
%% `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead. The record
%% desugaring checks each of them under the scope of the record's own check (`xa-rec-refine-fields`); an `&open` row
%% holds no type, and a record alias is named, not walked, as `xa-ref-alias-part` reads an alias name.
xa_ref_rec_leaves(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            U = al_car(xa_ref_unwrap_opt(al_car(Stk), 0)),
            case al_truthy(xa_rec_type_p(U)) of
                true -> xa_ref_rec_leaves(xa_rec_ref_scan_items(al_cdr(U), al_cdr(Stk)), Acc);
                false -> xa_ref_rec_leaves(al_cdr(Stk), al_cons(U, Acc))
            end
    end.

%% Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
%% `let*` (`seq` t) binding list under the scope its check sees (`xa-ref-rw-let-bnds`, `xa-ref-fold-letstar`): the outer
%% scope and the binder itself, plus every earlier binder of a `let*`.
xa_ref_fv_push_bnd_specs(Bs, Sc, Seq, Tn, Stk) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            Bsc = xa_ref_fv_add_names([al_car(Bs)], Sc),
            xa_ref_fv_push_bnd_specs(
                al_cdr(Bs),
                case al_truthy(Seq) of
                    true -> Bsc;
                    false -> Sc
                end,
                Seq,
                Tn,
                case al_truthy(xa_ref_typed_bnd_p(al_car(Bs))) of
                    true -> xa_ref_fv_push_spec(al_nth(1, al_car(al_car(Bs))), Bsc, Tn, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
%% every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
xa_ref_fv_push_var_specs(Vs, Sc, Tn, Stk) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false -> case al_truthy(xa_ref_typed_var_p(al_car(Vs))) of
            true -> xa_ref_fv_push_var_specs(
                al_cdr(Vs),
                Sc,
                Tn,
                xa_ref_fv_push_spec(al_nth(1, al_car(Vs)), Sc, Tn, Stk)
            );
            false -> xa_ref_fv_push_var_specs(al_cdr(Vs), Sc, Tn, Stk)
        end
    end.

%% Pushes the inline refinements of every `lambda` parameter: the third slot of `(x T pred)` and the predicates of an
%% inline spec in the type slot.
xa_ref_fv_push_param_refs(Ps, Sc, Tn, Stk) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> P = al_car(Ps),
            S1 = xa_ref_fv_push_spec(al_nth(1, P), Sc, Tn, Stk),
            xa_ref_fv_push_param_refs(
                al_cdr(Ps),
                Sc,
                Tn,
                case al_pairp(al_cdr(al_cdr(P))) of
                    true -> al_cons(al_cons(al_nth(2, P), Sc), S1);
                    false -> S1
                end
            );
            false -> xa_ref_fv_push_param_refs(al_cdr(Ps), Sc, Tn, Stk)
        end
    end.

%% Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer scope `sc`.
xa_ref_fv_push_pat_slots(Slots, Sc, Tn, Stk) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> Stk;
        false ->
            S = al_car(Slots),
            xa_ref_fv_push_pat_slots(
                al_cdr(Slots),
                Sc,
                Tn,
                case (al_car(S) =:= "D") of
                    true -> al_cons(al_cons(al_nth(1, S), Sc), Stk);
                    false -> case (al_car(S) =:= "T") of
                        true -> xa_ref_fv_push_spec(al_nth(1, S), Sc, Tn, Stk);
                        false -> Stk
                    end
                end
            )
    end.

%% Pushes record default expressions and inline type-pattern specs of `pat` under outer scope `sc`.
xa_ref_fv_push_pat_code(Pat, Sc, Tn, Stk) ->
    case al_null(xa_mpat_pslots_p(Pat)) of
        true -> Stk;
        false -> xa_ref_fv_push_pat_slots(xa_mpat_pslots(Pat), Sc, Tn, Stk)
    end.

%% Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping
%% `&open`, keyword keys, `:opt` markers, and default expressions.
xa_ref_fv_push_rec_items(Its, Stk) ->
    case al_null((is_list(Its) andalso Its =/= [])) of
        true -> Stk;
        false ->
            It = al_car(Its),
            case (al_null((is_list(It) andalso It =/= [])) orelse al_null(xa_asm_proper_list_p(It))) of
                true -> xa_ref_fv_push_rec_items(al_cdr(Its), Stk);
                false ->
                    N = xa_list_len(It),
                    case ((N =:= 1) andalso al_truthy(xa_rec_kw_name(al_car(It)))) of
                        true -> Kw = xa_rec_kw_name(al_car(It)),
                        xa_ref_fv_push_rec_items(al_cdr(Its), al_cons(al_sym(al_sub(Kw, 1, al_len(Kw))), Stk));
                        false -> case (N =:= 2) of
                            true -> xa_ref_fv_push_rec_items(al_cdr(Its), al_cons(al_nth(1, It), Stk));
                            false -> case ((N =:= 3) orelse (N =:= 4)) of
                                true -> xa_ref_fv_push_rec_items(al_cdr(Its), al_cons(al_nth(2, It), Stk));
                                false -> xa_ref_fv_push_rec_items(al_cdr(Its), Stk)
                            end
                        end
                    end
            end
    end.

%% Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
%% `match` / `recv-match` (2: pattern default/spec code under `sc`, plus guard and body under the scope extended with
%% the variables the clause pattern binds; an `(:after ms)` clause binds nothing) clauses.
xa_ref_fv_push_clauses(Cls, Sc, Mode, Tn, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case al_null(al_pairp(al_car(Cls))) of
            true -> xa_ref_fv_push_clauses(al_cdr(Cls), Sc, Mode, Tn, al_cons(al_cons(al_car(Cls), Sc), Stk));
            false -> case (Mode =:= 0) of
                true -> xa_ref_fv_push_clauses(
                    al_cdr(Cls),
                    Sc,
                    Mode,
                    Tn,
                    xa_nt_gref_push_pol(
                        case al_truthy(xa_case_is_def_head_p(al_car(al_car(Cls)))) of
                            true -> al_cdr(al_car(Cls));
                            false -> al_car(Cls)
                        end,
                        Sc,
                        Stk
                    )
                );
                false -> case (Mode =:= 1) of
                    true -> xa_ref_fv_push_clauses(al_cdr(Cls), Sc, Mode, Tn, xa_nt_gref_push_pol(al_cdr(al_car(Cls)), Sc, Stk));
                    false -> case al_truthy(xa_ref_recv_after_p(al_car(al_car(Cls)))) of
                        true -> xa_ref_fv_push_clauses(
                            al_cdr(Cls),
                            Sc,
                            Mode,
                            Tn,
                            xa_nt_gref_push_pol(
                                al_cdr(al_car(al_car(Cls))),
                                Sc,
                                xa_nt_gref_push_pol(al_cdr(al_car(Cls)), Sc, Stk)
                            )
                        );
                        false -> xa_ref_fv_push_clauses(
                            al_cdr(Cls),
                            Sc,
                            Mode,
                            Tn,
                            xa_ref_fv_push_pat_code(
                                al_car(al_car(Cls)),
                                Sc,
                                Tn,
                                xa_nt_gref_push_pol(al_cdr(al_car(Cls)), xa_ref_clause_binds(al_car(al_car(Cls)), Tn, Sc), Stk)
                            )
                        )
                    end
                end
            end
        end
    end.

%% True for the `(:after ms)` head of a `recv-match` timeout clause, which matches no message and binds nothing.
xa_ref_recv_after_p(C0) ->
    ((is_list(C0) andalso C0 =/= []) andalso
        is_atom(al_car(C0)) andalso
        (xa_ref_low2(al_car(C0)) =:= ":after")).

%% Scope a `match` / `recv-match` clause guard and body see: `sc` plus the variables the clause pattern binds, and
%% nothing more for the bare catch-all `else` (`xa-mac-norm-top-else`).
xa_ref_clause_binds(Pat, Tn, Sc) ->
    case (is_atom(Pat) andalso (xa_ref_low2(Pat) =:= "else")) of
        true -> Sc;
        false -> xa_ref_fv_pat_names([Pat], Tn, Sc)
    end.

%% Adds the variables a `match` pattern binds to the scope set, modelling `xa-mac-pat-flat-vars-loop`: a quoted or
%% vector-literal datum binds nothing, `record` binds only its field sub-patterns and puns (never keys or defaults),
%% `(: pat T)` binds only `pat` (never `T`), other list patterns bind in their arguments, and a bare symbol binds
%% unless it is `_`, `t`, `nil`, a keyword, a qualified name or an ADT variant.
xa_ref_fv_pat_names(Stk, Tn, Sc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Sc;
        false -> case al_pairp(al_car(Stk)) of
            true -> P = al_car(Stk),
            Hn = case is_atom(al_car(P)) of
                true -> xa_ref_low(al_car(P));
                false -> ""
            end,
            case ((Hn =:= "") orelse al_truthy(xa_str_in(Hn, "quote", "__xa_vec_lit"))) of
                true -> xa_ref_fv_pat_names(al_cdr(Stk), Tn, Sc);
                false -> case (Hn =:= "record") of
                    true -> xa_ref_fv_pat_names(xa_ref_fv_push_rec_items(al_cdr(P), al_cdr(Stk)), Tn, Sc);
                    false -> case ((Hn =:= ":") andalso al_truthy(xa_asm_proper_list_p(P)) andalso (xa_list_len(P) =:= 3)) of
                        true -> xa_ref_fv_pat_names(al_cons(al_nth(1, P), al_cdr(Stk)), Tn, Sc);
                        false -> xa_ref_fv_pat_names(xa_tgx_push_elems(al_cdr(P), al_cdr(Stk)), Tn, Sc)
                    end
                end
            end;
            false -> case al_truthy(xa_ref_pat_var_p(al_car(Stk), Tn)) of
                true -> xa_ref_fv_pat_names(al_cdr(Stk), Tn, xa_avl_put(xa_ref_low(al_car(Stk)), true, Sc));
                false -> xa_ref_fv_pat_names(al_cdr(Stk), Tn, Sc)
            end
        end
    end.

%% True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, not a keyword, no qualified constructor
%% name, and no variant of the unit's `data` declarations (`tn` carries those under `__data_var:`, as the macro table does).
xa_ref_pat_var_p(X, Tn) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    case (not (X =:= true)) of
                        true ->
                            begin
                                S = xa_ref_low(X),
                                ((not al_truthy(xa_str_in(S, "_", "t", "nil"))) andalso
                                    ((al_len(S) == 0) orelse (not (al_at(S, 0) =:= 58))) andalso
                                    (string_find(S, "/", 0) < 0) andalso
                                    al_null(xa_sb_has_p(("__data_var:" ++ S), Tn)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Runs the free-variable check over every predicate of one refined alias.
xa_ref_fv_chk_preds(Ps, Bsym, Ctx, Tn) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            _R = xa_ref_fv_scan([[al_car(Ps)]], Bsym, Ctx, nil, Tn, 0),
            xa_ref_fv_chk_preds(al_cdr(Ps), Bsym, Ctx, Tn)
    end.

%% Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
%% (`xa-ref-rec-leaves`), each spec's predicates against its own binder, under the alias's type parameters `tps`.
xa_ref_fv_chk_rec(Ts, Ctx, Tn, Tps) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (xa_ref_spec_kind(al_car(Ts), Tn, Tps) =:= 2) of
            true -> _R = xa_ref_fv_chk_preds(al_cdr(al_cdr(al_car(Ts))), al_nth(1, al_car(Ts)), Ctx, Tn),
            xa_ref_fv_chk_rec(al_cdr(Ts), Ctx, Tn, Tps);
            false -> xa_ref_fv_chk_rec(al_cdr(Ts), Ctx, Tn, Tps)
        end
    end.

%% Adds the name of every ADT variant the unit's `data` declarations introduce under `__data_var:<name>`, the key
%% the macro table uses, so the free-variable scan tells a nullary constructor pattern from a pattern variable.
xa_ref_collect_vars(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xa_ref_collect_vars(
                al_cdr(Forms),
                case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (xa_ref_low2(al_car(F)) =:= "data") andalso
                    al_pairp(al_cdr(F))) of
                    true -> xa_ref_put_vars(al_cdr(al_cdr(F)), Acc);
                    false -> Acc
                end
            )
    end.

%% Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
xa_ref_put_vars(Vs, Acc) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Vs)) andalso (not al_null(al_car(Vs)))) of
            true -> xa_ref_put_vars(al_cdr(Vs), xa_avl_put(("__data_var:" ++ xa_ref_low(al_car(Vs))), true, Acc));
            false -> case (al_pairp(al_car(Vs)) andalso
                is_atom(al_car(al_car(Vs))) andalso
                (not al_null(al_car(al_car(Vs))))) of
                true -> xa_ref_put_vars(
                    al_cdr(Vs),
                    xa_avl_put(("__data_var:" ++ xa_ref_low(al_car(al_car(Vs)))), true, Acc)
                );
                false -> xa_ref_put_vars(al_cdr(Vs), Acc)
            end
        end
    end.

%% Collects the unit's refined `(type Name (Base b pred ...))` aliases into `(table plain-table order)`:
%% each refined alias records `(binder preds base)` and each plain `(type A B)` records its target, so a plain
%% alias of a refined one inherits the refinement. A generic `(type (W a) ...)` alias is left out: its applications
%% `(W i64)` never carry a refinement (alien-eval agrees), and its own target `(type (W E) E)` names its parameter,
%% so recording it read `-> (W i64)` as a two-element `(Alias pred)` return and `(W E)` as the alias `E`. A record
%% alias `(type E (record ...))`, generic or not, is expanded at every use site too, so its field specs take the same
%% free-variable check (`xa-ref-fv-chk-rec`): `(:k (i64 q (= q y)))` read the caller's `y`.
xa_ref_collect_refs(Forms, Tnames, Tab, Plains, Order) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [Tab, Plains, lists:reverse(Order)];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (xa_ref_low(al_car(F)) =:= "type") andalso
                al_truthy(xa_asm_proper_list_p(F)) andalso
                (xa_list_len(F) =:= 3)) of
                true ->
                    Hdr = al_nth(1, F),
                    Nm = al_nth(0, xa_parse_type_hdr(Hdr, "Type error")),
                    Tgt = al_nth(2, F),
                    Tps = xa_ref_hdr_tpset(Hdr),
                    Kind = xa_ref_spec_kind(Tgt, Tnames, Tps),
                    _Chk = xa_ref_chk_spec(Kind, Tgt, ("type " ++ Nm)),
                    _Rfv = case al_null(xa_rec_type_p(Tgt)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_ref_fv_chk_rec(xa_ref_rec_leaves([Tgt], nil), ("type " ++ Nm), Tnames, Tps)
                    end,
                    case (not (Tps =:= nil orelse Tps =:= [])) of
                        true -> xa_ref_collect_refs(al_cdr(Forms), Tnames, Tab, Plains, Order);
                        false -> case (Kind =:= 2) of
                            true -> case (not al_null(xa_sb_has_p(Nm, Tab))) of
                                true -> error(("Type error: duplicate type alias " ++ Nm));
                                false ->
                                    _Fv = xa_ref_fv_chk_preds(al_cdr(al_cdr(Tgt)), al_nth(1, Tgt), ("type " ++ Nm), Tnames),
                                    xa_ref_collect_refs(
                                        al_cdr(Forms),
                                        Tnames,
                                        xa_avl_put(Nm, [al_nth(1, Tgt), al_cdr(al_cdr(Tgt)), al_car(Tgt)], Tab),
                                        Plains,
                                        al_cons(Nm, Order)
                                    )
                            end;
                            false -> case (is_atom(Tgt) andalso (not (Tgt =:= nil orelse Tgt =:= []))) of
                                true -> xa_ref_collect_refs(al_cdr(Forms), Tnames, Tab, xa_avl_put(Nm, Tgt, Plains), al_cons(Nm, Order));
                                false -> xa_ref_collect_refs(al_cdr(Forms), Tnames, Tab, Plains, Order)
                            end
                        end
                    end;
                false -> xa_ref_collect_refs(al_cdr(Forms), Tnames, Tab, Plains, Order)
            end
    end.

%% Walks an alias chain from `nm`, collecting each level as `(binder . predicates)` from the innermost base
%% outward; a plain alias is followed through, a chain ending at a foreign refined alias (the `" ?foreign"` table of
%% `tab`) takes its serialized levels first, and a repeated name is a cycle and fails closed.
xa_ref_chain_loop(Nm, Tab, Plains, Seen, Acc) ->
    case (not al_null(xa_sb_has_p(Nm, Seen))) of
        true -> error(("Type error: cyclic refined type alias " ++ Nm));
        false -> Ent = xa_sb_get_val(Nm, Tab),
        Pl = xa_sb_get_val(Nm, Plains),
        case (not (Ent =:= nil orelse Ent =:= [])) of
            true -> xa_ref_chain_loop(
                xa_ref_low(al_nth(2, Ent)),
                Tab,
                Plains,
                xa_avl_put(Nm, true, Seen),
                al_cons(al_cons(al_nth(0, Ent), al_nth(1, Ent)), Acc)
            );
            false -> case (not (Pl =:= nil orelse Pl =:= [])) of
                true -> xa_ref_chain_loop(xa_ref_low(Pl), Tab, Plains, xa_avl_put(Nm, true, Seen), Acc);
                false -> xa_append_fast(xa_sb_get_val(Nm, xa_sb_get_val(" ?foreign", Tab)), Acc)
            end
        end
    end.

%% Resolves one alias to its base-first list of `(binder . predicates)` levels, so a chained alias such as
%% `(type PrivPort (Port p (<= p 1023)))` carries `Port`'s range ahead of its own bound.
xa_ref_resolve_one(Nm, Tab, Plains) ->
    xa_ref_chain_loop(Nm, Tab, Plains, nil, nil).

%% Builds the resolved refinement table keyed by alias name; a plain alias of a refined one resolves to the
%% same levels, so `(type MyPort Port)` keeps `Port`'s predicate.
xa_ref_resolve_all(Names, Tab, Plains, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xa_ref_resolve_all(
                al_cdr(Names),
                Tab,
                Plains,
                xa_avl_put(al_car(Names), xa_ref_resolve_one(al_car(Names), Tab, Plains), Acc)
            )
    end.

%% Conjoins the predicates of one chain level under a `let` binding its own binder to `to`.
xa_ref_level_pred(Lv, To) ->
    xa_ref_bind_pred(xa_vecn_conj_list(al_cdr(Lv)), al_car(Lv), To).

%% Folds every chain level of a resolved alias into one predicate over `to`.
xa_ref_levels_pred(Lvs, To, Acc) ->
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> Acc;
        false -> xa_ref_levels_pred(al_cdr(Lvs), To, xa_ref_conj(Acc, xa_ref_level_pred(al_car(Lvs), To)))
    end.

%% Predicate of refined alias `nm` over the value `to`, or nil when `nm` carries no refinement.
xa_ref_alias_pred(Nm, To, Rtab) ->
    Lvs = xa_sb_get_val(Nm, Rtab),
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> nil;
        false -> xa_ref_levels_pred(Lvs, To, nil)
    end.

%% `xa-ref-alias-pred` for a type name read where the generic type parameters `tpset` are in scope: a parameter that
%% shares a refined alias's spelling (`(def (id E) ((x E)) -> E x)` beside `(type E (i64 p (even-p p)))`) names the
%% parameter, never the alias, so it contributes no predicate.
xa_ref_alias_pred_tp(Nm, To, Rtab, Tpset) ->
    case (not al_null(xa_sb_has_p(Nm, Tpset))) of
        true -> nil;
        false -> xa_ref_alias_pred(Nm, To, Rtab)
    end.

%% Free call heads of an expanded predicate: the function names its calls reach from the declaration site.
xa_ref_hy_heads(Pred, Tn) ->
    xa_ref_fv_scan([[Pred]], nil, nil, nil, Tn, 0).

%% Free names of an expression: every function it calls and every value name it reads without binding it itself, a
%% function passed by value (`(funcall even-p y)`, `(apply1 even-p y)`) included. A binding at the site the expression
%% runs in captures any of them, not only a call head.
xa_ref_free_refs(E, Tn) ->
    xa_ref_fv_scan([[E]], nil, true, nil, Tn, 0).

%% Alias-contributed predicate of a binder or return type over `to`: exactly the part `xa-ref-type-pred`,
%% `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` expand from a refined alias declared elsewhere, namely a refined alias
%% name, the refined alias base of an inline spec, the inner type of a nullable `(? T)`, that of every field type of an
%% inline record (`xa-ref-alias-parts`), that of every element and key type of a container annotation, every element
%% check of a container alias (`xa-ref-ctr-alias-part`), or (`ret`) the type heading a two-element `(T pred)` return
%% with a predicate-shaped `pred` (`xa-ref-ret-pred-form-p`). A type parameter of `tpset` and any other compound type
%% expand nothing; an inline predicate is written at its own use site and may mean that site's locals on purpose.
%% Skipping records let `(r (record (:port Even)))` beside a parameter `even-p` waive `Even` on an odd port, and skipping
%% containers let `(v (vec Even))` waive it on every element.
xa_ref_alias_part(Rawt, To, Rtab, Tn, Tpset, Ret) ->
    Uw = xa_ref_unwrap_opt(Rawt, 0),
    Rt = xa_ref_recal_tgt(Rawt, xa_ref_ratab(Rtab, Tn), Tpset),
    case (al_cdr(Uw) > 0) of
        true -> xa_ref_alias_part(al_car(Uw), To, Rtab, Tn, Tpset, nil);
        false -> case ((not (Rt =:= nil orelse Rt =:= [])) andalso al_null(xa_rec_type_p(Rawt))) of
            true -> xa_ref_alias_parts_decl(xa_ref_rec_leaves([Rt], nil), To, Rtab, Tn, nil, 0);
            false -> case (is_atom(Rawt) andalso (not (Rawt =:= nil orelse Rawt =:= []))) of
                true -> case xa_ref_alias_pred_tp(xa_ref_low(Rawt), To, Rtab, Tpset) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_ref_ctr_alias_part(Rawt, To, Rtab, Tn, Tpset)
                end;
                false -> case al_null((is_list(Rawt) andalso Rawt =/= [])) of
                    true -> nil;
                    false -> case al_truthy(xa_rec_type_p(Rawt)) of
                        true -> xa_ref_alias_parts(xa_ref_rec_leaves([Rawt], nil), To, Rtab, Tn, Tpset, nil);
                        false -> case (not al_null(xa_ref_ctr_elems(Rawt, Tn))) of
                            true -> xa_ref_alias_parts(xa_ref_ctr_elems(Rawt, Tn), xa_ref_el_var(), Rtab, Tn, Tpset, nil);
                            false -> case (is_atom(al_car(Rawt)) andalso
                                (not al_null(al_car(Rawt))) andalso
                                (xa_ref_spec_kind(Rawt, Tn, Tpset) =:= 2)) of
                                true -> xa_ref_alias_pred_tp(xa_ref_low(al_car(Rawt)), To, Rtab, Tpset);
                                false -> case (al_truthy(Ret) andalso
                                    al_truthy(xa_asm_proper_list_p(Rawt)) andalso
                                    (xa_list_len(Rawt) =:= 2) andalso
                                    al_truthy(xa_ref_ret_pred_form_p(al_nth(1, Rawt), Tn, Tpset))) of
                                    true -> xa_ref_alias_part(al_car(Rawt), To, Rtab, Tn, Tpset, nil);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Alias-contributed predicates of a record alias's field types, read in its declaration's scope: an inline spec the
%% declaration wrote contributes its own predicates too (the alias's use site did not write them), through nested
%% records and container key and element types (bounded worklist).
xa_ref_alias_parts_decl(Ts, To, Rtab, Tn, Acc, N) ->
    case ((Ts =:= nil orelse Ts =:= []) orelse (N > 512)) of
        true -> Acc;
        false ->
            U = al_car(xa_ref_unwrap_opt(al_car(Ts), 0)),
            Els = case (is_list(U) andalso U =/= []) of
                true -> xa_ref_ctr_elems(U, Tn);
                false -> nil
            end,
            case (not (Els =:= nil orelse Els =:= [])) of
                true -> xa_ref_alias_parts_decl(xa_append_fast(Els, al_cdr(Ts)), To, Rtab, Tn, Acc, (N + 1));
                false -> case al_truthy(xa_rec_type_p(U)) of
                    true -> xa_ref_alias_parts_decl(
                        xa_append_fast(xa_ref_rec_leaves([U], nil), al_cdr(Ts)),
                        To,
                        Rtab,
                        Tn,
                        Acc,
                        (N + 1)
                    );
                    false -> Own = case (xa_ref_spec_kind(U, Tn, nil) =:= 2) of
                        true -> al_cons('and', al_cdr(al_cdr(U)));
                        false -> nil
                    end,
                    xa_ref_alias_parts_decl(
                        al_cdr(Ts),
                        To,
                        Rtab,
                        Tn,
                        xa_ref_conj(xa_ref_conj(Acc, Own), xa_ref_alias_part(U, To, Rtab, Tn, nil, nil)),
                        (N + 1)
                    )
                end
            end
    end.

%% Record a record alias `rawt` (plain `Cfg` or applied `(Cfg i64)`) names in `ratab` (`xa-rec-refine-target`), or nil
%% when its head is a generic type parameter of `tpset`, which shadows an alias of the same spelling.
xa_ref_recal_tgt(Rawt, Ratab, Tpset) ->
    H = case (is_atom(Rawt) andalso (not (Rawt =:= nil orelse Rawt =:= []))) of
        true -> Rawt;
        false -> case ((is_list(Rawt) andalso Rawt =/= []) andalso
            is_atom(al_car(Rawt)) andalso
            (not al_null(al_car(Rawt))) andalso
            al_null(xa_rec_type_p(Rawt))) of
            true -> al_car(Rawt);
            false -> nil
        end
    end,
    case ((not (H =:= nil orelse H =:= [])) andalso (not al_null(xa_sb_has_p(xa_ref_low(H), Tpset)))) of
        true -> nil;
        false -> xa_rec_refine_target(Rawt, Ratab)
    end.

%% The record alias table the desugaring passes along in the refined-alias table or the type-name set.
xa_ref_ratab(Rtab, Tn) ->
    A = xa_sb_get_val(" ?recalias", Rtab),
    case (A =:= nil orelse A =:= []) of
        true -> xa_sb_get_val(" ?recalias", Tn);
        false -> A
    end.

%% Alias-contributed predicate of a container alias name, every element and key check of its declared target, inline
%% element specs included: the declaration is expanded at the use site (`xa-ref-ctr-alias-pred`). nil for a type
%% parameter of `tpset` or any other name.
xa_ref_ctr_alias_part(Rawt, To, Rtab, Tn, Tpset) ->
    case (not al_null(xa_sb_has_p(xa_ref_low(Rawt), Tpset))) of
        true -> nil;
        false -> al_cdr(xa_ref_ctr_alias_pred(Rawt, To, Rtab, Tn, Tpset, ("type " ++ xa_ref_low(Rawt))))
    end.

%% Conjoined `xa-ref-alias-part` of the field types of an inline record (`xa-ref-rec-leaves`) or of a container's key and
%% element types (a nil key type contributes nothing).
xa_ref_alias_parts(Ts, To, Rtab, Tn, Tpset, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            xa_ref_alias_parts(
                al_cdr(Ts),
                To,
                Rtab,
                Tn,
                Tpset,
                xa_ref_conj(Acc, xa_ref_alias_part(al_car(Ts), To, Rtab, Tn, Tpset, nil))
            )
    end.

%% Rejects an expansion site where a local binding shares the name of a function the alias predicate calls: the
%% synthesized contract or always-on `lambda` guard would call that local instead (a `len` parameter or enclosing
%% `let` turned `(> (len s) 0)` into a call of an integer, and a local `even-p` lambda waived the check outright).
xa_ref_hy_chk(Pred, Locals, Ctx, Tn) ->
    case ((Pred =:= nil orelse Pred =:= []) orelse (Locals =:= nil orelse Locals =:= [])) of
        true -> true;
        false ->
            Hit = xa_vecn_roles_clash(xa_avl_keys_stk([xa_ref_hy_heads(Pred, Tn)], nil), Locals),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> true;
                false -> error(("Type error: refinement predicate expanded in " ++ (Ctx ++ (" calls " ++ (Hit ++ ", which a local binding of the same name shadows there; rename that local")))))
            end
    end.

%% Hygiene of every refined-alias binder of a parameter or field list against the local set.
xa_ref_hy_chk_binders(Ps, Locals, Rtab, Tn, Tpset, Ctx) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            is_atom(al_car(al_car(Ps))) andalso
            (not al_null(al_car(al_car(Ps))))) of
            true -> case al_truthy(xa_ref_hy_chk(
                xa_ref_alias_part(al_nth(1, al_car(Ps)), al_car(al_car(Ps)), Rtab, Tn, Tpset, nil),
                Locals,
                Ctx,
                Tn
            )) of
                true ->
                    xa_ref_hy_chk_binders(al_cdr(Ps), Locals, Rtab, Tn, Tpset, Ctx);
                false -> nil
            end;
            false -> xa_ref_hy_chk_binders(al_cdr(Ps), Locals, Rtab, Tn, Tpset, Ctx)
        end
    end.

%% Hygiene of a definition's refinements: parameter predicates against the parameter names its synthesized
%% `requires` sees, the return predicate against those plus `result`, which its `ensures` binds (a helper named
%% `result` was captured by the return value, waiving the check or trapping "Not callable" on valid data).
xa_ref_hy_chk_def(Ps, Sig, Rtab, Tn, Tpset, Ctx) ->
    Locals = xa_ref_fv_add_names(Ps, nil),
    case al_truthy(xa_ref_hy_chk_binders(Ps, Locals, Rtab, Tn, Tpset, Ctx)) of
        true ->
            case al_null(al_nth(0, Sig)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_ref_hy_chk_ret(al_nth(1, Sig), xa_avl_put("result", true, Locals), Rtab, Tn, Tpset, Ctx)
            end;
        false -> nil
    end.

%% Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
%% multi-value `(values T0 T1 ...)` return (`xa-ref-rw-values-slots` checks slot `k` over `result` / `__xa_cr<k>`).
xa_ref_hy_chk_ret(Rawret, Locals, Rtab, Tn, Tpset, Ctx) ->
    case al_truthy(xa_ref_values_ret_p(Rawret)) of
        true -> xa_ref_hy_chk_binders(xa_ref_slot_specs(al_cdr(Rawret), 0, nil), Locals, Rtab, Tn, Tpset, Ctx);
        false -> xa_ref_hy_chk(xa_ref_alias_part(Rawret, result, Rtab, Tn, Tpset, true), Locals, Ctx, Tn)
    end.

%% The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
xa_ref_slot_specs(Slots, Idx, Acc) ->
    case al_null((is_list(Slots) andalso Slots =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_ref_slot_specs(
                al_cdr(Slots),
                (Idx + 1),
                al_cons([
                    case (Idx =:= 0) of
                        true -> result;
                        false -> al_sym(("__xa_cr" ++ al_str(Idx)))
                    end,
                    al_car(Slots)
                ], Acc)
            )
    end.

%% Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every
%% field name, and the generated accessor's `ensures` binds `result`.
xa_ref_hy_chk_fields(Fs, Rtab, Tn, Tpset, Ctx) ->
    xa_ref_hy_chk_binders(
        Fs,
        xa_avl_put("result", true, xa_ref_fv_add_names(Fs, nil)),
        Rtab,
        Tn,
        Tpset,
        Ctx
    ).

%% Hygiene of every refined `lambda` of one top-level form, each checked against the binders that actually enclose
%% it plus its own parameters: the locals its always-on guards run under. The form is in declaration position.
xa_ref_hy_chk_form(F, Rtab, Tn) ->
    xa_ref_hy_walk(xa_ref_hy_push_decl(F, [nil], Tn, nil), Rtab, Tn).

%% Explicit-stack walk of the code of a top-level form over `(node . (locals . tps))` items: `locals` are the value
%% binders in scope at the node and `tps` the generic type parameters, so every `lambda` reached is checked under its
%% own sets. Every node is an expression: only `xa-ref-hy-push-decl` reads a declaration head. Quoted data and vector
%% literals are skipped and a `quasiquote` template contributes only its holes' code (`xa-ref-qq-code`): a `lambda`
%% written as data in `` `(lambda ((x Even)) ...) `` was checked as code and falsely rejected beside a local `even-p`. A
%% flat set of every binder anywhere in the form rejected a lambda for a `len` bound only in a sibling `let` or another
%% `impl` method.
xa_ref_hy_walk(Stk, Rtab, Tn) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case al_null(al_pairp(al_car(al_car(Stk)))) of
            true -> xa_ref_hy_walk(al_cdr(Stk), Rtab, Tn);
            false -> X = al_car(al_car(Stk)),
            Hs = xa_ref_low2(al_car(X)),
            Env = al_cdr(al_car(Stk)),
            case al_truthy(xa_str_in(Hs, "quote", "__xa_vec_lit")) of
                true -> xa_ref_hy_walk(al_cdr(Stk), Rtab, Tn);
                false -> case (Hs =:= "quasiquote") of
                    true -> xa_ref_hy_walk(xa_air_l_cw_tself_seq_all(xa_ref_qq_code(X), Env, al_cdr(Stk)), Rtab, Tn);
                    false -> _L = xa_ref_hy_chk_node(X, Hs, Env, Rtab, Tn),
                    xa_ref_hy_walk(xa_ref_hy_push(X, Hs, Env, Tn, al_cdr(Stk)), Rtab, Tn)
                end
            end
        end
    end.

%% The hygiene checks one walked node owes under its scope `env`: a refined `lambda`'s guards under its binders, and the
%% contract assertion of each refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder under the binders in
%% scope where `xa-ref-lam-fix` places it. A function parameter named `even-p` was called by an `Even` binder's check.
%% Under generic type parameters each such binder's and `lambda`'s types take `xa-ref-tp-chk-node` first.
xa_ref_hy_chk_node(X, Hs, Env, Rtab, Tn) ->
    _Tp = case al_null(al_cdr(Env)) of
        true -> true;
        false -> xa_ref_tp_chk_node(X, Hs, al_cdr(Env), Rtab, Tn)
    end,
    case ((Hs =:= "lambda") andalso al_truthy(xa_ref_lam_form_p(X))) of
        true -> xa_ref_hy_chk_lam(X, xa_ref_fv_add_names(xa_nth_safe(1, X), al_car(Env)), Rtab, Tn, al_cdr(Env));
        false -> case al_truthy(xa_str_in(Hs, "let", "par-let")) of
            true -> xa_ref_hy_chk_let_bnds(xa_nth_safe(1, X), Hs, al_car(Env), Rtab, Tn, al_cdr(Env));
            false -> case (Hs =:= "let*") of
                true -> xa_ref_hy_chk_seq_bnds(xa_nth_safe(1, X), al_car(Env), Rtab, Tn, al_cdr(Env));
                false -> case al_truthy(xa_str_in(Hs, "if-some", "when-some")) of
                    true -> Bs = xa_nth_safe(1, X),
                    case ((is_list(Bs) andalso Bs =/= []) andalso al_pairp(al_car(Bs))) of
                        true -> xa_ref_hy_chk_seq_bnds(Bs, al_car(Env), Rtab, Tn, al_cdr(Env));
                        false -> true
                    end;
                    false -> case al_truthy(xa_str_in(Hs, "bind", "mv-let")) of
                        true -> xa_ref_hy_chk_vars(
                            xa_nth_safe(1, X),
                            Hs,
                            xa_ref_fv_add_names(xa_nth_safe(1, X), al_car(Env)),
                            Rtab,
                            Tn,
                            al_cdr(Env)
                        );
                        false -> true
                    end
                end
            end
        end
    end.

%% Rejects a typed binder or `lambda` signature whose refinement spec binds a name of the generic type parameters `tps`,
%% with the arity diagnostic of the type application the compiler reads it as (`xa-ref-spec-kind`): a `lambda`'s
%% parameter and return types (the head of a two-element `(T pred)` return) and each typed `let` / `let*` / `par-let`
%% / `if-some` / `when-some` binder and `bind` / `mv-let` variable. alien-eval's declaration walk makes the same check
%% (`xae-t12-sc-chk-node`), and inside a generic record alias's field spec nothing else did until a use expanded it.
xa_ref_tp_chk_node(X, Hs, Tps, Rtab, Tn) ->
    case ((Hs =:= "lambda") andalso al_truthy(xa_ref_lam_form_p(X))) of
        true -> Sig = xa_split_defun_sig(al_cdr(al_cdr(X))),
        case al_truthy(xa_ref_tp_chk_specs(xa_nth_safe(1, X), Tps, Rtab, Tn)) of
            true ->
                case al_null(al_nth(0, Sig)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_ref_tp_chk_type(xa_ref_tp_ret_head(al_nth(1, Sig), Tn, Tps), Tps, Rtab, Tn)
                end;
            false -> nil
        end;
        false -> case al_truthy(xa_str_in(Hs, "let", "let*", "par-let")) of
            true -> xa_ref_tp_chk_bnds(xa_nth_safe(1, X), Tps, Rtab, Tn);
            false -> case al_truthy(xa_str_in(Hs, "if-some", "when-some")) of
                true -> Bs = xa_nth_safe(1, X),
                case ((is_list(Bs) andalso Bs =/= []) andalso al_pairp(al_car(Bs))) of
                    true -> xa_ref_tp_chk_bnds(Bs, Tps, Rtab, Tn);
                    false -> true
                end;
                false -> case al_truthy(xa_str_in(Hs, "bind", "mv-let")) of
                    true -> xa_ref_tp_chk_specs(xa_nth_safe(1, X), Tps, Rtab, Tn);
                    false -> true
                end
            end
        end
    end.

%% The type a `lambda` return refines: the head of a two-element `(T pred)` return with a predicate-shaped `pred`, else
%% the return itself.
xa_ref_tp_ret_head(Rawret, Tn, Tps) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_asm_proper_list_p(Rawret)) andalso
        (xa_list_len(Rawret) =:= 2) andalso
        al_truthy(xa_ref_ret_pred_form_p(al_nth(1, Rawret), Tn, Tps))) of
        true -> al_car(Rawret);
        false -> Rawret
    end.

%% `xa-ref-tp-chk-type` over the type of every `(name T ...)` entry of a parameter or variable list.
xa_ref_tp_chk_specs(Ps, Tps, Rtab, Tn) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> case al_truthy(xa_ref_tp_chk_type(al_nth(1, al_car(Ps)), Tps, Rtab, Tn)) of
                true ->
                    xa_ref_tp_chk_specs(al_cdr(Ps), Tps, Rtab, Tn);
                false -> nil
            end;
            false -> xa_ref_tp_chk_specs(al_cdr(Ps), Tps, Rtab, Tn)
        end
    end.

%% `xa-ref-tp-chk-type` over the type of every typed binding `((name T) init)` of a `let` binding list.
xa_ref_tp_chk_bnds(Bs, Tps, Rtab, Tn) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> true;
        false -> case al_truthy(xa_ref_typed_bnd_p(al_car(Bs))) of
            true -> case al_truthy(xa_ref_tp_chk_type(al_nth(1, al_car(al_car(Bs))), Tps, Rtab, Tn)) of
                true ->
                    xa_ref_tp_chk_bnds(al_cdr(Bs), Tps, Rtab, Tn);
                false -> nil
            end;
            false -> xa_ref_tp_chk_bnds(al_cdr(Bs), Tps, Rtab, Tn)
        end
    end.

%% Rejects a type annotation, read through `(? ...)` and the field types of an inline record, that spells a refinement
%% spec `(Base b pred ...)` over a non-parameter base whose binder `b` is in `tps`: "Type error: Type [alias] <base>
%% expects 0 type arguments, got <n>", as the type checks reject it in a generic definition.
xa_ref_tp_chk_type(Texpr, Tps, Rtab, Tn) ->
    U = al_car(xa_ref_unwrap_opt(Texpr, 0)),
    case al_truthy(xa_rec_type_p(U)) of
        true -> xa_ref_tp_chk_leaves(xa_ref_rec_leaves([U], nil), Tps, Rtab, Tn);
        false -> case (not al_null(xa_ref_ctr_elems(U, Tn))) of
            true -> xa_ref_tp_chk_leaves(xa_ref_ctr_elems(U, Tn), Tps, Rtab, Tn);
            false -> case ((is_list(U) andalso U =/= []) andalso
                al_truthy(xa_asm_proper_list_p(U)) andalso
                (xa_list_len(U) >= 3) andalso
                al_truthy(xa_ref_base_ok_p(al_car(U), Tn)) andalso
                al_truthy(xa_ref_base_atomic_p(al_car(U), Tn)) andalso
                al_null(xa_sb_has_p(xa_ref_low2(al_car(U)), Tps)) andalso
                al_truthy(xa_ref_preds_shape_p(al_cdr(al_cdr(U)))) andalso
                is_atom(al_nth(1, U)) andalso
                (not al_null(al_nth(1, U))) andalso
                (not al_null(xa_sb_has_p(xa_ref_low(al_nth(1, U)), Tps)))) of
                true -> B = xa_ref_low(al_car(U)),
                error(("Type error: Type " ++ (case (al_truthy(xa_sb_has_p(B, Rtab)) orelse
    al_truthy(xa_sb_has_p(B, xa_sb_get_val(" ?recalias", Rtab)))) of
    true -> "alias ";
    false -> ""
end ++ (B ++ (" expects 0 type arguments, got " ++ al_str((xa_list_len(U) - 1)))))));
                false -> true
            end
        end
    end.

%% `xa-ref-tp-chk-type` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
xa_ref_tp_chk_leaves(Ts, Tps, Rtab, Tn) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false ->
            case al_truthy(xa_ref_tp_chk_type(al_car(Ts), Tps, Rtab, Tn)) of
                true ->
                    xa_ref_tp_chk_leaves(al_cdr(Ts), Tps, Rtab, Tn);
                false -> nil
            end
    end.

%% True for a typed binding `((name T) init)`, the shape whose refinement `xa-ref-rw-let-bnds` checks.
xa_ref_typed_bnd_p(B) ->
    case (is_list(B) andalso B =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(B)) of
                true ->
                    case (xa_list_len(B) =:= 2) of true -> xa_ref_typed_var_p(al_car(B)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
xa_ref_typed_var_p(V) ->
    case (is_list(V) andalso V =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(V)) of
                true ->
                    ((xa_list_len(V) =:= 2) andalso is_atom(al_car(V)) andalso (not al_null(al_car(V))));
                false -> nil
            end;
        false -> nil
    end.

%% Hygiene of one typed binder `(name T)` of form `hs`: its alias-contributed predicate against `locals`.
xa_ref_hy_chk_bnd(V, Hs, Locals, Rtab, Tn, Tps) ->
    xa_ref_hy_chk(
        xa_ref_alias_part(al_nth(1, V), al_car(V), Rtab, Tn, Tps, nil),
        Locals,
        (Hs ++ (" binder " ++ al_str(al_car(V)))),
        Tn
    ).

%% Hygiene of a parallel `let` / `par-let`: each refined binding is checked inside its own initializer
%% (`xa-ref-rw-let-bnds`), where the outer scope `locals` and the binder itself are bound and no sibling is.
xa_ref_hy_chk_let_bnds(Bs, Hs, Locals, Rtab, Tn, Tps) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> true;
        false -> case al_truthy(xa_ref_typed_bnd_p(al_car(Bs))) of
            true -> case al_truthy(xa_ref_hy_chk_bnd(
                al_car(al_car(Bs)),
                Hs,
                xa_avl_put(xa_ref_low(al_car(al_car(al_car(Bs)))), true, Locals),
                Rtab,
                Tn,
                Tps
            )) of
                true ->
                    xa_ref_hy_chk_let_bnds(al_cdr(Bs), Hs, Locals, Rtab, Tn, Tps);
                false -> nil
            end;
            false -> xa_ref_hy_chk_let_bnds(al_cdr(Bs), Hs, Locals, Rtab, Tn, Tps)
        end
    end.

%% Hygiene of a `let*`: each refined binding is checked right after it binds (`xa-ref-fold-letstar`), under the outer
%% scope, every earlier binder and itself.
xa_ref_hy_chk_seq_bnds(Bs, Locals, Rtab, Tn, Tps) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> true;
        false ->
            Nl = xa_ref_fv_add_names([al_car(Bs)], Locals),
            case (al_null(xa_ref_typed_bnd_p(al_car(Bs))) orelse
                al_truthy(xa_ref_hy_chk_bnd(al_car(al_car(Bs)), "let*", Nl, Rtab, Tn, Tps))) of
                true ->
                    xa_ref_hy_chk_seq_bnds(al_cdr(Bs), Nl, Rtab, Tn, Tps);
                false -> nil
            end
    end.

%% Hygiene of a `bind` / `mv-let` variable list: every refined variable is checked at the head of the body
%% (`xa-ref-rw-bind-vars`), where all of the variables are bound.
xa_ref_hy_chk_vars(Vs, Hs, Locals, Rtab, Tn, Tps) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> true;
        false -> case al_truthy(xa_ref_typed_var_p(al_car(Vs))) of
            true -> case al_truthy(xa_ref_hy_chk_bnd(al_car(Vs), Hs, Locals, Rtab, Tn, Tps)) of
                true ->
                    xa_ref_hy_chk_vars(al_cdr(Vs), Hs, Locals, Rtab, Tn, Tps);
                false -> nil
            end;
            false -> xa_ref_hy_chk_vars(al_cdr(Vs), Hs, Locals, Rtab, Tn, Tps)
        end
    end.

%% Checks one `lambda`'s refined-alias parameters and return against the binder set its guards run under.
xa_ref_hy_chk_lam(X, Locs, Rtab, Tn, Tps) ->
    Sig = xa_split_defun_sig(al_cdr(al_cdr(X))),
    case al_truthy(xa_ref_hy_chk_binders(xa_nth_safe(1, X), Locs, Rtab, Tn, Tps, "lambda")) of
        true ->
            case al_null(al_nth(0, Sig)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_ref_hy_chk(
                        xa_ref_alias_part(al_nth(1, Sig), '__xa_lrr', Rtab, Tn, Tps, true),
                        Locs,
                        "lambda",
                        Tn
                    )
            end;
        false -> nil
    end.

%% Type-parameter names a definition, `trait`, parameterized `impl`, or generic `struct` / `defstruct` / `data` form
%% opens for everything inside it, added to the enclosing set `tps`: `(def (id E) ...)`, `(trait (C a) ...)`, `(impl ((a
%% Ord)) (Ord (list a)) ...)` and `(struct (Box E) ...)` bind their parameters as types, so a refined alias sharing
%% one's spelling is not what that name means there (a field invariant's `(lambda ((y E)) -> E y)` got the alias guard
%% `(even-p y)`, a type error under `--check-contracts`, and a hygiene rejection beside a field named `even-p`). Only a
%% form in declaration position is such a declaration (`xa-ref-lam-decl`, `xa-ref-hy-push-decl`): `(data (+ 0 Even)
%% ...)` in an expression calls a local `data`, and reading `(+ 0 Even)` as its header made `Even` a type parameter of
%% the call's arguments, erasing every `Even` guard there.
xa_ref_scope_tps(X, Tps) ->
    Hs = xa_ref_low2(al_car(X)),
    case ((al_truthy(xa_ref_def_head_p(Hs)) orelse
            al_truthy(xa_str_in(Hs, "trait", "struct", "defstruct", "data"))) andalso
        al_pairp(al_cdr(X)) andalso
        al_pairp(al_nth(1, X))) of
        true -> xa_ref_tp_names(al_cdr(al_nth(1, X)), Tps);
        false -> case ((Hs =:= "impl") andalso al_truthy(xa_tr_pimpl_form_p(X))) of
            true -> xa_ref_tp_names(al_nth(1, X), Tps);
            false -> Tps
        end
    end.

%% Adds the lowercased name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`.
xa_ref_tp_names(Ps, Tps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Tps;
        false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
            true -> xa_ref_tp_names(al_cdr(Ps), xa_avl_put(xa_ref_low(al_car(Ps)), true, Tps));
            false -> case (al_pairp(al_car(Ps)) andalso
                is_atom(al_car(al_car(Ps))) andalso
                (not al_null(al_car(al_car(Ps))))) of
                true -> xa_ref_tp_names(al_cdr(Ps), xa_avl_put(xa_ref_low(al_car(al_car(Ps))), true, Tps));
                false -> xa_ref_tp_names(al_cdr(Ps), Tps)
            end
        end
    end.

%% The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
xa_ref_hy_env_add(Bs, Env) ->
    al_cons(xa_ref_fv_add_names(Bs, al_car(Env)), al_cdr(Env)).

%% The walker scope `env` with the one lowercase name `s` added to its value binders.
xa_ref_hy_env_put(S, Env) ->
    al_cons(xa_avl_put(S, true, al_car(Env)), al_cdr(Env)).

%% Pushes the sub-forms of one expression node with the scope each sees: `let` / `par-let` initializers outside and the
%% body inside the binders, `let*` initializers under the binders before them, each typed binder's inline spec under the
%% binders its check sees (`xa-ref-hy-push-bnd-specs`), `lambda` parts under the binders its lowering wraps them in
%% (`xa-ref-hy-push-lam`), `bind` and `mv-let` bodies and variable specs under their variables, `match` / `recv-match`
%% guards and bodies under their pattern variables, `case` bodies (never its datum keys) and every other sub-form under
%% the node's own scope. A definition, `trait`, `struct` or `data` head here is a call of a local of that name, whose
%% arguments are code: reading it as a declaration dropped `(data (funcall (lambda ((a Even)) -> i64 a) y))`'s argument.
xa_ref_hy_push(X, Hs, Env, Tn, Stk) ->
    case al_truthy(xa_str_in(Hs, "let", "par-let")) of
        true -> xa_ref_hy_push_bnd_specs(
            xa_nth_safe(1, X),
            Env,
            nil,
            Tn,
            xa_ref_hy_push_inits(
                xa_nth_safe(1, X),
                Env,
                xa_air_l_cw_tself_seq_all(xa_ref_tail(2, X), xa_ref_hy_env_add(xa_nth_safe(1, X), Env), Stk)
            )
        );
        false -> case (Hs =:= "let*") of
            true -> xa_ref_hy_push_bnd_specs(
                xa_nth_safe(1, X),
                Env,
                true,
                Tn,
                xa_ref_hy_push_seq(xa_nth_safe(1, X), Env, xa_ref_tail(2, X), Stk)
            );
            false -> case al_truthy(xa_str_in(Hs, "if-some", "when-some")) of
                true -> Bs0 = xa_nth_safe(1, X),
                Sbs = case ((is_list(Bs0) andalso Bs0 =/= []) andalso is_atom(al_car(Bs0))) of
                    true -> [Bs0];
                    false -> Bs0
                end,
                Rest = xa_ref_tail(2, X),
                ThenEs = case (Hs =:= "if-some") of
                    true ->
                        case (is_list(Rest) andalso Rest =/= []) of
                            true -> [al_car(Rest)];
                            false -> nil
                        end;
                    false -> Rest
                end,
                ElseEs = case ((Hs =:= "if-some") andalso (is_list(Rest) andalso Rest =/= [])) of
                    true -> al_cdr(Rest);
                    false -> nil
                end,
                xa_ref_hy_push_bnd_specs(
                    Sbs,
                    Env,
                    true,
                    Tn,
                    xa_ref_hy_push_seq(Sbs, Env, ThenEs, xa_air_l_cw_tself_seq_all(ElseEs, Env, Stk))
                );
                false -> case (Hs =:= "lambda") of
                    true -> xa_ref_hy_push_lam(X, Env, Tn, Stk);
                    false -> case al_truthy(xa_str_in(Hs, "bind", "mv-let")) of
                        true -> Benv = xa_ref_hy_env_add(xa_nth_safe(1, X), Env),
                        xa_ref_hy_push_var_specs(
                            xa_nth_safe(1, X),
                            Benv,
                            Tn,
                            al_cons(al_cons(xa_nth_safe(2, X), Env), xa_air_l_cw_tself_seq_all(xa_ref_tail(3, X), Benv, Stk))
                        );
                        false -> case al_truthy(xa_str_in(Hs, "if-match", "when-match")) of
                            true -> Pat = xa_nth_safe(1, X),
                            Scrut = xa_nth_safe(2, X),
                            Rest_1 = xa_ref_tail(3, X),
                            Penv = al_cons(xa_ref_clause_binds(Pat, Tn, al_car(Env)), al_cdr(Env)),
                            ThenEs_1 = case (Hs =:= "if-match") of
                                true ->
                                    case (is_list(Rest_1) andalso Rest_1 =/= []) of
                                        true -> [al_car(Rest_1)];
                                        false -> nil
                                    end;
                                false -> Rest_1
                            end,
                            ElseEs_1 = case ((Hs =:= "if-match") andalso (is_list(Rest_1) andalso Rest_1 =/= [])) of
                                true -> al_cdr(Rest_1);
                                false -> nil
                            end,
                            xa_ref_hy_push_pat_code(
                                Pat,
                                Env,
                                Tn,
                                al_cons(al_cons(Scrut, Env), xa_air_l_cw_tself_seq_all(ThenEs_1, Penv, xa_air_l_cw_tself_seq_all(ElseEs_1, Env, Stk)))
                            );
                            false -> case (Hs =:= "match") of
                                true -> al_cons(al_cons(xa_nth_safe(1, X), Env), xa_ref_hy_push_cls(xa_ref_tail(2, X), Env, Tn, Stk));
                                false -> case (Hs =:= "recv-match") of
                                    true -> xa_ref_hy_push_cls(al_cdr(X), Env, Tn, Stk);
                                    false -> case (Hs =:= "case") of
                                        true -> al_cons(al_cons(xa_nth_safe(1, X), Env), xa_ref_hy_push_inits(xa_ref_tail(2, X), Env, Stk));
                                        false -> xa_air_l_cw_tself_seq_all(X, Env, Stk)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Pushes the code of one form in declaration position, a top-level form or a member of a top-level `impl` / `trait`
%% body, under the scopes its lowering gives it: a definition's parts (`xa-ref-hy-push-def`), a `trait`'s members under
%% the scopes their carried contracts see (`xa-ref-hy-push-trait`), an `impl`'s members as declarations in turn, a
%% macro's body under its parameters and `struct` / `data` field specs under every field name and `result`, each under
%% the type parameters its header opens (`xa-ref-scope-tps`). Any other form is an expression node.
xa_ref_hy_push_decl(F, Env, Tn, Stk) ->
    Hs = case (is_list(F) andalso F =/= []) of
        true -> xa_ref_low2(al_car(F));
        false -> ""
    end,
    case al_null(case xa_ref_def_head_p(Hs) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_str_in(Hs, "trait", "impl", "defmacro", "struct", "defstruct", "data")
    end) of
        true -> al_cons(al_cons(F, Env), Stk);
        false ->
            Denv = al_cons(al_car(Env), xa_ref_scope_tps(F, al_cdr(Env))),
            case al_truthy(xa_ref_def_head_p(Hs)) of
                true -> xa_ref_hy_push_def(F, Denv, Tn, Stk);
                false -> case (Hs =:= "trait") of
                    true -> xa_ref_hy_push_trait(xa_ref_tail(2, F), Denv, Tn, Stk);
                    false -> case (Hs =:= "impl") of
                        true -> xa_ref_hy_push_decls(al_cdr(F), Denv, Tn, Stk);
                        false -> case (Hs =:= "defmacro") of
                            true -> xa_air_l_cw_tself_seq_all(al_cdr(F), xa_ref_hy_env_add(xa_nth_safe(2, F), Denv), Stk);
                            false -> case (Hs =:= "data") of
                                true -> xa_ref_hy_push_vars(xa_ref_tail(2, F), Denv, Tn, Stk);
                                false -> xa_ref_hy_push_fields(xa_ref_tail(2, F), Denv, Tn, Stk)
                            end
                        end
                    end
                end
            end
    end.

%% `xa-ref-hy-push-decl` over every element of an `impl` body after its head; an atom tail holds no form.
xa_ref_hy_push_decls(Ms, Env, Tn, Stk) ->
    case (is_list(Ms) andalso Ms =/= []) of
        true -> xa_ref_hy_push_decls(al_cdr(Ms), Env, Tn, xa_ref_hy_push_decl(al_car(Ms), Env, Tn, Stk));
        false -> Stk
    end.

%% Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
%% `let*` (`seq` t) binding list under the scope its contract assertion sees (`xa-ref-rw-let-bnds`,
%% `xa-ref-fold-letstar`): the outer scope and the binder itself, plus every earlier binder of a `let*`. Left out, a
%% nested `(let (((w Even) q)) w)` in such a spec escaped the hygiene check, and its `even-p` call reached a local
%% `even-p`.
xa_ref_hy_push_bnd_specs(Bs, Env, Seq, Tn, Stk) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            Benv = xa_ref_hy_env_add([al_car(Bs)], Env),
            xa_ref_hy_push_bnd_specs(
                al_cdr(Bs),
                case al_truthy(Seq) of
                    true -> Benv;
                    false -> Env
                end,
                Seq,
                Tn,
                case al_truthy(xa_ref_typed_bnd_p(al_car(Bs))) of
                    true -> xa_ref_hy_push_spec(al_nth(1, al_car(al_car(Bs))), Benv, Tn, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
%% every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
xa_ref_hy_push_var_specs(Vs, Env, Tn, Stk) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false -> case al_truthy(xa_ref_typed_var_p(al_car(Vs))) of
            true -> xa_ref_hy_push_var_specs(
                al_cdr(Vs),
                Env,
                Tn,
                xa_ref_hy_push_spec(al_nth(1, al_car(Vs)), Env, Tn, Stk)
            );
            false -> xa_ref_hy_push_var_specs(al_cdr(Vs), Env, Tn, Stk)
        end
    end.

%% Pushes a `lambda`'s code under the scopes its lowering gives it: inline parameter refinements and the body under its
%% parameters, its return refinement under the parameters plus what the always-on return guard binds. Pushing the
%% whole lambda under its parameters alone let a spec binder `len` or a `result` the guard binds capture a nested
%% refined lambda's alias call in every build.
xa_ref_hy_push_lam(X, Env, Tn, Stk) ->
    Penv = xa_ref_hy_env_add(xa_nth_safe(1, X), Env),
    Sig = xa_split_defun_sig(xa_ref_tail(2, X)),
    S1 = xa_ref_hy_push_specs(xa_nth_safe(1, X), Penv, Tn, Stk),
    S2 = case al_truthy(al_nth(0, Sig)) of
        true -> xa_ref_hy_push_ret(al_nth(1, Sig), xa_ref_hy_env_put("__xa_lrr", Penv), Tn, true, S1);
        false -> S1
    end,
    xa_air_l_cw_tself_seq_all(al_nth(4, Sig), Penv, S2).

%% Pushes a definition's code under the scopes its contract lowering gives it: inline parameter refinements, `requires`
%% and `decreases` clauses and the body under the parameters, its `->` return refinement and every leading `ensures`
%% clause under the parameters plus `result`, the return value both are checked against.
xa_ref_hy_push_def(X, Env, Tn, Stk) ->
    Penv = xa_ref_hy_env_add(xa_nth_safe(2, X), Env),
    Sig = xa_split_defun_sig(xa_ref_tail(3, X)),
    S1 = xa_ref_hy_push_specs(xa_nth_safe(2, X), Penv, Tn, Stk),
    S2 = case al_truthy(al_nth(0, Sig)) of
        true -> xa_ref_hy_push_ret(al_nth(1, Sig), Penv, Tn, nil, S1);
        false -> S1
    end,
    xa_ref_hy_push_body(al_nth(4, Sig), Penv, S2).

%% Pushes a definition body: each leading contract clause (never the last form, as `xa-split-defun-contracts` peels
%% them) under `env`, an `ensures` one under `env` plus `result`, then the remaining forms under `env`.
xa_ref_hy_push_body(Body, Env, Stk) ->
    case ((is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_cdr(Body)) andalso
        al_pairp(al_car(Body)) andalso
        is_atom(al_car(al_car(Body))) andalso
        al_truthy(xa_str_in(xa_ref_low2(al_car(al_car(Body))), "requires", "ensures", "decreases"))) of
        true ->
            xa_ref_hy_push_body(
                al_cdr(Body),
                Env,
                xa_air_l_cw_tself_seq_all(
                    al_cdr(al_car(Body)),
                    case (xa_ref_low2(al_car(al_car(Body))) =:= "ensures") of
                        true -> xa_ref_hy_env_put("result", Env);
                        false -> Env
                    end,
                    Stk
                )
            );
        false -> xa_air_l_cw_tself_seq_all(Body, Env, Stk)
    end.

%% True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
%% a parameter list and the return arrow, the shape `xa-tr-parse-method` accepts.
xa_ref_req_method_p(M) ->
    ((is_list(M) andalso M =/= []) andalso
        is_atom(al_car(M)) andalso
        (not al_null(al_car(M))) andalso
        al_null(xa_ref_def_head_p(xa_ref_low(al_car(M)))) andalso
        al_pairp(al_cdr(M)) andalso
        (al_null(al_nth(1, M)) orelse al_pairp(al_nth(1, M))) andalso
        al_pairp(al_cdr(al_cdr(M))) andalso
        (xa_ref_low2(al_nth(2, M)) =:= "->") andalso
        al_pairp(al_cdr(al_cdr(al_cdr(M))))).

%% Parts of a required trait method `(m ps -> R [!cap] contract ...)` as `(R has-cap cap contracts)`, split as
%% `xa-tr-parse-method` splits them: a bodyless method may end right after its return type or capability clause, which
%% `xa-split-defun-sig` would take for a missing return type or a body.
xa_ref_sig_parts(M) ->
    Tl = xa_ref_tail(4, M),
    case ((is_list(Tl) andalso Tl =/= []) andalso al_truthy(xa_tr_cap_spec_p(al_car(Tl)))) of
        true -> [al_nth(3, M), true, al_car(Tl), al_cdr(Tl)];
        false -> [al_nth(3, M), nil, nil, Tl]
    end.

%% Pushes the members of a `trait` body after its header and any `:super <spec>` clause: a default `(def m ...)` as a
%% declaration of its own (`xa-ref-hy-push-decl`), a required method's code under the scopes its carried contracts see
%% (`xa-ref-hy-push-sig`). Walking a required method as plain code left its parameters and `result` out of scope, so a
%% `(requires ...)` whose refined lambda's guard calls `len` passed a trait parameter `len` by, which the impl's carried
%% copy then called.
xa_ref_hy_push_trait(Ms, Env, Tn, Stk) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Stk;
        false -> case (xa_ref_low2(al_car(Ms)) =:= ":super") of
            true -> xa_ref_hy_push_trait(xa_ref_tail(2, Ms), Env, Tn, Stk);
            false -> case al_truthy(xa_ref_req_method_p(al_car(Ms))) of
                true -> xa_ref_hy_push_trait(al_cdr(Ms), Env, Tn, xa_ref_hy_push_sig(al_car(Ms), Env, Tn, Stk));
                false -> xa_ref_hy_push_trait(al_cdr(Ms), Env, Tn, xa_ref_hy_push_decl(al_car(Ms), Env, Tn, Stk))
            end
        end
    end.

%% Pushes a required trait method's code under the scopes of the impls it is carried onto: inline parameter refinements,
%% `requires` and `decreases` clauses under its parameters, its `->` return refinement and every `ensures` clause under
%% the parameters plus `result`. A required method has no body: every form after its return type and capability clause
%% is a contract clause.
xa_ref_hy_push_sig(M, Env, Tn, Stk) ->
    Penv = xa_ref_hy_env_add(al_nth(1, M), Env),
    Sp = xa_ref_sig_parts(M),
    S1 = xa_ref_hy_push_specs(al_nth(1, M), Penv, Tn, Stk),
    xa_ref_hy_push_ctrs(al_nth(3, Sp), Penv, xa_ref_hy_push_ret(al_nth(0, Sp), Penv, Tn, nil, S1)).

%% Pushes the contract clauses of a required trait method: an `ensures` clause's predicates under `env` plus `result`, a
%% `requires` or `decreases` clause's under `env`, and any other form as one node under `env`.
xa_ref_hy_push_ctrs(Cs, Env, Stk) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Cs)) andalso (xa_ref_low2(al_car(al_car(Cs))) =:= "ensures")) of
            true -> xa_ref_hy_push_ctrs(
                al_cdr(Cs),
                Env,
                xa_air_l_cw_tself_seq_all(al_cdr(al_car(Cs)), xa_ref_hy_env_put("result", Env), Stk)
            );
            false -> case (al_pairp(al_car(Cs)) andalso
                al_truthy(xa_str_in(xa_ref_low2(al_car(al_car(Cs))), "requires", "decreases"))) of
                true -> xa_ref_hy_push_ctrs(al_cdr(Cs), Env, xa_air_l_cw_tself_seq_all(al_cdr(al_car(Cs)), Env, Stk));
                false -> xa_ref_hy_push_ctrs(al_cdr(Cs), Env, al_cons(al_cons(al_car(Cs), Env), Stk))
            end
        end
    end.

%% Pushes the code of a `->` return annotation: each slot spec of a definition's multi-value `(values T0 T1 ...)` return
%% and an inline spec's predicates read through any nullable `(? ...)` wrapper, an inline record's, record alias's,
%% container's or container alias's element specs (`xa-ref-hy-push-spec`), under `env` plus `result`, which the
%% synthesized `ensures` binds (`lam` nil), or under `env` alone for a lambda, whose guard binds `__xa_lrr`; and both
%% halves of a two-element `(T pred)` return: `pred` under `env` plus `result` and the spec of `T`, which
%% `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin. A lambda's `-> (? (i64 q pred))` return was read as a `(T pred)`
%% return, walking its spec as code without its binder, and a one-field `(record (:k T))` was too; a `(map K V)`,
%% `(? (vec E))` or `(vec E N)` return, a `values` slot and the `T` of `-> ((i64 q ...) (> result 0))` were never walked,
%% so a refined `let` nested there called a parameter `even-p` in every build.
xa_ref_hy_push_ret(Rawret, Env, Tn, Lam, Stk) ->
    Uw = xa_ref_unwrap_opt(Rawret, 0),
    Renv = case al_truthy(Lam) of
        true -> Env;
        false -> xa_ref_hy_env_put("result", Env)
    end,
    case ((Lam =:= nil orelse Lam =:= []) andalso al_truthy(xa_ref_values_ret_p(Rawret))) of
        true -> xa_ref_hy_push_leaves(al_cdr(Rawret), Renv, Tn, Stk);
        false -> case ((xa_ref_spec_kind(al_car(Uw), Tn, al_cdr(Env)) =:= 2) orelse
            al_truthy(xa_rec_type_p(al_car(Uw))) orelse
            (not al_null(xa_ref_recal_name(al_car(Uw), Env, Tn))) orelse
            (not al_null(xa_ref_ctral_name(al_car(Uw), Env, Tn))) orelse
            (not al_null(xa_ref_ctr_elems(al_car(Uw), Tn)))) of
            true -> xa_ref_hy_push_spec(al_car(Uw), Renv, Tn, Stk);
            false -> case ((al_cdr(Uw) =:= 0) andalso
                (is_list(Rawret) andalso Rawret =/= []) andalso
                al_truthy(xa_asm_proper_list_p(Rawret)) andalso
                (xa_list_len(Rawret) =:= 2)) of
                true -> al_cons(al_cons(al_nth(1, Rawret), xa_ref_hy_env_put("result", Env)), xa_ref_hy_push_spec(al_car(Rawret), Renv, Tn, Stk));
                false -> Stk
            end
        end
    end.

%% Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper
%% as the desugaring reads it, under `env` plus its binder `b`, the `let` the desugaring wraps them in, and those of
%% every field spec of an inline record under `env` (`xa-ref-rec-leaves`), where its record check runs, of the record
%% a record alias names or the container a container alias names (`xa-ref-hy-push-recal`), or of every element and key
%% spec of a container (`xa-ref-ctr-elems`); any other type annotation holds no code and pushes nothing. Stopping at
%% `(? ...)` left a lambda parameter `(a (? (i64 q pred)))`'s predicate, and every refined lambda inside it, out of the
%% check; stopping at a record left a nested `(let (((a Even) p)) ...)` in a typed `let` binder's `(record (:port (i64 p
%% ...)))` free to call a local `even-p`, and stopping at a container alias did the same for its element specs.
xa_ref_hy_push_spec(Texpr, Env, Tn, Stk) ->
    U = al_car(xa_ref_unwrap_opt(Texpr, 0)),
    case (xa_ref_spec_kind(U, Tn, al_cdr(Env)) =:= 2) of
        true -> xa_air_l_cw_tself_seq_all(al_cdr(al_cdr(U)), xa_ref_hy_env_put(xa_ref_low(al_nth(1, U)), Env), Stk);
        false -> case al_truthy(xa_rec_type_p(U)) of
            true -> xa_ref_hy_push_leaves(xa_ref_rec_leaves([U], nil), Env, Tn, Stk);
            false -> case ((not al_null(xa_ref_recal_name(U, Env, Tn))) orelse
                (not al_null(xa_ref_ctral_name(U, Env, Tn)))) of
                true -> xa_ref_hy_push_recal([U], nil, Env, Tn, Stk, 0);
                false -> case (not al_null(xa_ref_ctr_elems(U, Tn))) of
                    true -> xa_ref_hy_push_leaves(xa_ref_ctr_elems(U, Tn), Env, Tn, Stk);
                    false -> Stk
                end
            end
        end
    end.

%% Lowercased name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)`, in the record alias table the
%% desugaring passes along in `tn` (`xa-rec-refine-target`), or nil; a type parameter of the scope names no alias.
xa_ref_recal_name(U, Env, Tn) ->
    Ratab = xa_sb_get_val(" ?recalias", Tn),
    H = case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
        true -> U;
        false -> case ((is_list(U) andalso U =/= []) andalso
            al_truthy(xa_asm_proper_list_p(U)) andalso
            is_atom(al_car(U)) andalso
            (not al_null(al_car(U))) andalso
            al_null(xa_rec_type_p(U))) of
            true -> al_car(U);
            false -> nil
        end
    end,
    case ((H =:= nil orelse H =:= []) orelse
        (Ratab =:= nil orelse Ratab =:= []) orelse
        (not al_null(xa_sb_has_p(xa_ref_low(H), al_cdr(Env)))) orelse
        al_null(xa_rec_refine_target(U, Ratab))) of
        true -> nil;
        false -> xa_ref_low(H)
    end.

%% Lowercased name of the container alias `u` names (`(type Vs (vec ...))`, chained or nullable, a key of the container
%% alias table the desugaring passes along in `tn`), or nil; a type parameter of the scope names no alias.
xa_ref_ctral_name(U, Env, Tn) ->
    Ctab = xa_sb_get_val(" ?ctralias", Tn),
    case ((Ctab =:= nil orelse Ctab =:= []) orelse
        al_null(is_atom(U)) orelse
        (U =:= nil orelse U =:= []) orelse
        (not al_null(xa_sb_has_p(xa_ref_low(U), al_cdr(Env)))) orelse
        al_null(xa_sb_get_val(xa_ref_low(U), Ctab))) of
        true -> nil;
        false -> xa_ref_low(U)
    end.

%% Pushes the spec code of the record a record alias names or the container a container alias names, as
%% `xa-ref-hy-push-spec` pushes an inline record's or container's: a binder typed with the alias has those specs checked
%% at its own site, so each refined `let`, `bind` or `lambda` in them takes the hygiene and type-parameter checks there
%% (`(let (((a Even) p)) ...)` in an alias's field spec called a parameter `even-p` of the definition whose binder the
%% alias typed, in alien-eval). Nested inline records and container key and element types are read in turn
%% (`xa-ref-type-kids`), so a spec inside `(:v (vec (i64 p ...)))` is walked too, and a record or container alias found
%% there is expanded, each once (`seen`, at most 512 steps).
xa_ref_hy_push_recal(Todo, Seen, Env, Tn, Stk, N) ->
    case ((Todo =:= nil orelse Todo =:= []) orelse (N > 512)) of
        true -> Stk;
        false ->
            U = al_car(xa_ref_unwrap_opt(al_car(Todo), 0)),
            Nm = xa_ref_recal_name(U, Env, Tn),
            Cn = case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_ref_ctral_name(U, Env, Tn);
                false -> nil
            end,
            Al = case (Nm =:= nil orelse Nm =:= []) of
                true -> Cn;
                false -> Nm
            end,
            case ((not (Nm =:= nil orelse Nm =:= [])) andalso al_null(xa_sb_has_p(Nm, Seen))) of
                true -> xa_ref_hy_push_recal(
                    xa_append_fast(
                        xa_ref_rec_leaves([xa_rec_refine_target(U, xa_sb_get_val(" ?recalias", Tn))], nil),
                        al_cdr(Todo)
                    ),
                    xa_avl_put(Nm, true, Seen),
                    Env,
                    Tn,
                    Stk,
                    (N + 1)
                );
                false -> case ((not (Cn =:= nil orelse Cn =:= [])) andalso al_null(xa_sb_has_p(Cn, Seen))) of
                    true -> xa_ref_hy_push_recal(
                        al_cons(xa_sb_get_val(Cn, xa_sb_get_val(" ?ctralias", Tn)), al_cdr(Todo)),
                        xa_avl_put(Cn, true, Seen),
                        Env,
                        Tn,
                        Stk,
                        (N + 1)
                    );
                    false -> case (not (Al =:= nil orelse Al =:= [])) of
                        true -> xa_ref_hy_push_recal(al_cdr(Todo), Seen, Env, Tn, Stk, (N + 1));
                        false -> case (xa_ref_spec_kind(U, Tn, al_cdr(Env)) =:= 2) of
                            true -> xa_ref_hy_push_recal(
                                al_cdr(Todo),
                                Seen,
                                Env,
                                Tn,
                                xa_air_l_cw_tself_seq_all(al_cdr(al_cdr(U)), xa_ref_hy_env_put(xa_ref_low(al_nth(1, U)), Env), Stk),
                                (N + 1)
                            );
                            false -> xa_ref_hy_push_recal(
                                xa_append_fast(xa_ref_type_kids(U, Tn), al_cdr(Todo)),
                                Seen,
                                Env,
                                Tn,
                                Stk,
                                (N + 1)
                            )
                        end
                    end
                end
            end
    end.

%% `xa-ref-hy-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
xa_ref_hy_push_leaves(Ts, Env, Tn, Stk) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Stk;
        false -> xa_ref_hy_push_leaves(al_cdr(Ts), Env, Tn, xa_ref_hy_push_spec(al_car(Ts), Env, Tn, Stk))
    end.

%% Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec
%% predicates (`xa-ref-hy-push-spec`) and each `(x T pred)` predicate slot.
xa_ref_hy_push_specs(Ps, Env, Tn, Stk) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> xa_ref_hy_push_specs(
                al_cdr(Ps),
                Env,
                Tn,
                xa_air_l_cw_tself_seq_all(
                    al_cdr(al_cdr(al_car(Ps))),
                    Env,
                    xa_ref_hy_push_spec(al_nth(1, al_car(Ps)), Env, Tn, Stk)
                )
            );
            false -> xa_ref_hy_push_specs(al_cdr(Ps), Env, Tn, Stk)
        end
    end.

%% Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field
%% name (the constructor's parameters) and `result` (the accessor's `ensures`), on top of `env`.
xa_ref_hy_push_fields(Fs, Env, Tn, Stk) ->
    xa_ref_hy_push_specs(Fs, xa_ref_hy_env_put("result", xa_ref_hy_env_add(Fs, Env)), Tn, Stk).

%% Pushes the field specs of every `data` variant, each variant under its own field names (`xa-ref-hy-push-fields`).
xa_ref_hy_push_vars(Vs, Env, Tn, Stk) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_car(Vs)) of
            true -> xa_ref_hy_push_vars(al_cdr(Vs), Env, Tn, xa_ref_hy_push_fields(al_cdr(al_car(Vs)), Env, Tn, Stk));
            false -> xa_ref_hy_push_vars(al_cdr(Vs), Env, Tn, Stk)
        end
    end.

%% The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
xa_ref_tail(K, X) ->
    case (K =:= 0) of
        true -> X;
        false -> case (is_list(X) andalso X =/= []) of
            true -> xa_ref_tail((K - 1), al_cdr(X));
            false -> nil
        end
    end.

%% Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
xa_ref_hy_push_inits(Bs, Env, Stk) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_car(Bs)) of
            true -> xa_ref_hy_push_inits(al_cdr(Bs), Env, xa_air_l_cw_tself_seq_all(al_cdr(al_car(Bs)), Env, Stk));
            false -> xa_ref_hy_push_inits(al_cdr(Bs), Env, Stk)
        end
    end.

%% Pushes each `let*` initializer under the binders before it, then the body under all of them.
xa_ref_hy_push_seq(Bs, Env, Body, Stk) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> xa_air_l_cw_tself_seq_all(Body, Env, Stk);
        false ->
            xa_ref_hy_push_seq(
                al_cdr(Bs),
                xa_ref_hy_env_add([al_car(Bs)], Env),
                Body,
                case al_pairp(al_car(Bs)) of
                    true -> xa_air_l_cw_tself_seq_all(al_cdr(al_car(Bs)), Env, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer hygiene scope `env`.
xa_ref_hy_push_pat_slots(Slots, Env, Tn, Stk) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> Stk;
        false ->
            S = al_car(Slots),
            xa_ref_hy_push_pat_slots(
                al_cdr(Slots),
                Env,
                Tn,
                case (al_car(S) =:= "D") of
                    true -> al_cons(al_cons(al_nth(1, S), Env), Stk);
                    false -> case (al_car(S) =:= "T") of
                        true -> xa_ref_hy_push_spec(al_nth(1, S), Env, Tn, Stk);
                        false -> Stk
                    end
                end
            )
    end.

%% Pushes record default expressions and inline type-pattern specs of `pat` under outer hygiene scope `env`.
xa_ref_hy_push_pat_code(Pat, Env, Tn, Stk) ->
    case al_null(xa_mpat_pslots_p(Pat)) of
        true -> Stk;
        false -> xa_ref_hy_push_pat_slots(xa_mpat_pslots(Pat), Env, Tn, Stk)
    end.

%% Pushes `match` / `recv-match` clauses: pattern default/spec code under `env`, guard and body under the variables
%% the pattern binds, and an `(:after ms)` timeout clause under the outer scope.
xa_ref_hy_push_cls(Cls, Env, Tn, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case al_null(al_pairp(al_car(Cls))) of
            true -> xa_ref_hy_push_cls(al_cdr(Cls), Env, Tn, Stk);
            false -> case al_truthy(xa_ref_recv_after_p(al_car(al_car(Cls)))) of
                true -> xa_ref_hy_push_cls(al_cdr(Cls), Env, Tn, xa_air_l_cw_tself_seq_all(al_car(Cls), Env, Stk));
                false -> xa_ref_hy_push_cls(
                    al_cdr(Cls),
                    Env,
                    Tn,
                    xa_ref_hy_push_pat_code(
                        al_car(al_car(Cls)),
                        Env,
                        Tn,
                        xa_air_l_cw_tself_seq_all(
                            al_cdr(al_car(Cls)),
                            al_cons(xa_ref_clause_binds(al_car(al_car(Cls)), Tn, al_car(Env)), al_cdr(Env)),
                            Stk
                        )
                    )
                )
            end
        end
    end.

%% Peels outer nullable `(? ...)` wrappers off `rawt`, returning `(inner . depth)` tail-recursively.
xa_ref_unwrap_opt(Rawt, Depth) ->
    case ((is_list(Rawt) andalso Rawt =/= []) andalso
        al_truthy(xa_asm_proper_list_p(Rawt)) andalso
        (xa_list_len(Rawt) =:= 2) andalso
        is_atom(al_car(Rawt)) andalso
        (xa_ref_low(al_car(Rawt)) =:= "?")) of
        true -> xa_ref_unwrap_opt(al_nth(1, Rawt), (Depth + 1));
        false -> al_cons(Rawt, Depth)
    end.

%% Re-applies `depth` nullable `(? ...)` type wrappers around `base` tail-recursively.
xa_ref_rewrap_opt(Base, Depth) ->
    case (Depth =< 0) of
        true -> Base;
        false -> xa_ref_rewrap_opt(['?', Base], (Depth - 1))
    end.

%% Splits a non-nullable type annotation into `(base-type . predicate-for-target)`, handling a refined alias
%% name, an inline refinement spec, an inline spec stacked on a refined alias, and a container annotation or
%% container alias whose element types are refined (`xa-ref-ctr-type-pred`, `xa-ref-ctr-alias-pred`); nil when
%% unrefined. A name in the scope's generic type parameters `tpset` is that parameter, never a refined or container
%% alias of the same spelling.
xa_ref_type_pred_base(Rawt, To, Rtab, Tnames, Tpset, Ctx) ->
    case (not al_null(xa_ref_recal_tgt(Rawt, xa_sb_get_val(" ?recalias", Rtab), Tpset))) of
        true -> xa_rec_refine_pred(Rawt, To, Rtab, Tnames, Tpset, Ctx, xa_sb_get_val(" ?recalias", Rtab));
        false -> case (is_atom(Rawt) andalso (not (Rawt =:= nil orelse Rawt =:= []))) of
            true -> P = xa_ref_alias_pred_tp(xa_ref_low(Rawt), To, Rtab, Tpset),
            case (not (P =:= nil orelse P =:= [])) of
                true -> al_cons(Rawt, P);
                false -> case (not al_null(xa_sb_has_p(xa_ref_low(Rawt), Tpset))) of
                    true -> nil;
                    false -> xa_ref_ctr_alias_pred(Rawt, To, Rtab, Tnames, Tpset, Ctx)
                end
            end;
            false -> case (not al_null(xa_ref_ctr_parts(Rawt, Tnames))) of
                true -> xa_ref_ctr_type_pred(Rawt, To, Rtab, Tnames, Tpset, Ctx);
                false -> Kind = xa_ref_spec_kind(Rawt, Tnames, Tpset),
                _Chk = xa_ref_chk_spec(Kind, Rawt, Ctx),
                case (not (Kind =:= 2)) of
                    true -> nil;
                    false ->
                        Base = al_car(Rawt),
                        Inner = xa_ref_bind_pred(xa_vecn_conj_list(al_cdr(al_cdr(Rawt))), al_nth(1, Rawt), To),
                        Outer = case is_atom(Base) of
                            true -> xa_ref_alias_pred_tp(xa_ref_low(Base), To, Rtab, Tpset);
                            false -> nil
                        end,
                        al_cons(Base, xa_ref_conj(Outer, Inner))
                end
            end
        end
    end.

%% Splits a type annotation into `(base-type . predicate-for-target)`, including nullable `(? T)` wrappers
%% whose predicate is guarded by `(if (null to) t <pred>)`; nil when unrefined.
xa_ref_type_pred(Rawt, To, Rtab, Tnames, Tpset, Ctx) ->
    Uw = xa_ref_unwrap_opt(Rawt, 0),
    R = xa_ref_type_pred_base(al_car(Uw), To, Rtab, Tnames, Tpset, Ctx),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> case (al_cdr(Uw) > 0) of
            true -> [xa_ref_rewrap_opt(al_car(R), al_cdr(Uw)) | ['if', [null, To], true, al_cdr(R)]];
            false -> R
        end
    end.

%% Rewrites one `(x T)` / `(x T pred)` binder spec so a refined type contributes its predicate to the inline
%% refinement slot; every other shape is kept verbatim for the existing parameter validation.
xa_ref_rw_binder(P, Rtab, Tnames, Tpset, Ctx) ->
    case (al_null((is_list(P) andalso P =/= [])) orelse
        al_null(xa_asm_proper_list_p(P)) orelse
        al_null(is_atom(al_car(P))) orelse
        al_null(al_pairp(al_cdr(P))) orelse
        (xa_list_len(P) > 3) orelse
        al_truthy(xa_nt_ntu_p(al_nth(1, P))) orelse
        al_truthy(xa_nt_ntb_p(al_nth(1, P)))) of
        true -> P;
        false ->
            Nm = al_car(P),
            Old = case al_pairp(al_cdr(al_cdr(P))) of
                true -> al_nth(2, P);
                false -> nil
            end,
            Ntb = xa_nt_marker_p(al_nth(1, P)),
            R = xa_ref_type_pred(
                case al_truthy(Ntb) of
                    true -> al_nth(1, al_nth(1, P));
                    false -> al_nth(1, P)
                end,
                Nm,
                Rtab,
                Tnames,
                Tpset,
                Ctx
            ),
            case (R =:= nil orelse R =:= []) of
                true -> P;
                false -> case al_truthy(Ntb) of
                    true -> [Nm, ['__xa_ntbase', al_car(R)], xa_ref_conj(al_cdr(R), Old)];
                    false -> [Nm, al_car(R), xa_ref_conj(al_cdr(R), Old)]
                end
            end
    end.

%% Rewrites every parameter or field spec of a list, keeping an improper tail or `&rest` marker verbatim.
xa_ref_rw_binders(Ps, Rtab, Tnames, Tpset, Ctx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xa_rev_prepend(Acc, Ps);
            false -> xa_ref_rw_binders(
                al_cdr(Ps),
                Rtab,
                Tnames,
                Tpset,
                Ctx,
                al_cons(xa_ref_rw_binder(al_car(Ps), Rtab, Tnames, Tpset, Ctx), Acc)
            )
        end
    end.

%% Rewrites a `->` return annotation so a refined return type (including nullable `(? Port)` and a container alias)
%% becomes the `(T pred)` refinement the contract lowering already turns into an `ensures` over `result`; a generic
%% type parameter of `tpset` stays as written. A two-element `(T p0)` over a refined `T` conjoins `T`'s predicate only
%% when `p0` can be a predicate (`xa-ref-ret-pred-form-p`).
xa_ref_rw_ret(Rawret, Rtab, Tnames, Tpset, Ctx) ->
    case (al_truthy(xa_nt_ntu_p(Rawret)) orelse al_truthy(xa_nt_ntb_p(Rawret))) of
        true -> Rawret;
        false -> case (is_atom(Rawret) andalso (not (Rawret =:= nil orelse Rawret =:= []))) of
            true -> P = case xa_ref_alias_pred_tp(xa_ref_low(Rawret), result, Rtab, Tpset) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_cdr(xa_rec_refine_pred(Rawret, result, Rtab, Tnames, Tpset, Ctx, xa_sb_get_val(" ?recalias", Rtab))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (not al_null(xa_sb_has_p(xa_ref_low(Rawret), Tpset))) of
                                true -> nil;
                                false -> al_cdr(xa_ref_ctr_alias_pred(Rawret, result, Rtab, Tnames, Tpset, Ctx))
                            end
                    end
            end,
            case (P =:= nil orelse P =:= []) of
                true -> Rawret;
                false -> [Rawret, P]
            end;
            false -> case ((is_list(Rawret) andalso Rawret =/= []) andalso
                al_truthy(xa_asm_proper_list_p(Rawret)) andalso
                (xa_list_len(Rawret) =:= 2) andalso
                al_truthy(xa_ref_ret_pred_form_p(al_nth(1, Rawret), Tnames, Tpset))) of
                true -> R = xa_ref_type_pred(al_car(Rawret), result, Rtab, Tnames, Tpset, Ctx),
                case (R =:= nil orelse R =:= []) of
                    true -> xa_ref_rw_ret_spec(Rawret, Rtab, Tnames, Tpset, Ctx);
                    false -> [al_car(R), xa_ref_conj(al_cdr(R), al_nth(1, Rawret))]
                end;
                false -> xa_ref_rw_ret_spec(Rawret, Rtab, Tnames, Tpset, Ctx)
            end
        end
    end.

%% True when the second element `p0` of a two-element `(T p0)` return can be its predicate: a call form, or the bare
%% symbol `result` unless a 0-arity type or a type parameter of that name hides it, exactly what alien-eval's
%% `xae-split-ret-refinement-tp` accepts (a parameterized `(Result a e)`, as `lib/result.aln` declares, stands as no
%% type argument, so it hides nothing). Any other atom, and a quoted datum `'foo` (a singleton type, never a
%% predicate), leaves `(Port i64)`, `(Port "hello")`, `(Port x)` or `(Port 'foo)` the type application it spells,
%% which the type checks reject; conjoined, `(and pred i64)` passed as a predicate, so the ill-formed type compiled
%% and ran at every tier while alien-eval, alien-verify and alien-lean refused it.
xa_ref_ret_pred_form_p(P0, Tnames, Tpset) ->
    (((is_list(P0) andalso P0 =/= []) andalso al_null(xa_sym_type_quote_p(P0))) orelse
        (is_atom(P0) andalso
            (not (P0 =:= nil orelse P0 =:= [])) andalso
            (xa_ref_low(P0) =:= "result") andalso
            al_null(xa_sb_has_p("result", Tpset)) andalso
            (not (xa_sb_get_val("result", Tnames) =:= 0)))).

%% Return-position half of `xa-ref-type-pred`: rewrites an inline refinement spec in a `->` annotation.
xa_ref_rw_ret_spec(Rawret, Rtab, Tnames, Tpset, Ctx) ->
    R = xa_ref_type_pred(Rawret, result, Rtab, Tnames, Tpset, Ctx),
    case (R =:= nil orelse R =:= []) of
        true -> Rawret;
        false -> [al_car(R), al_cdr(R)]
    end.

%% Rewrites each slot of a `-> (values T0 T1 ...)` return type into `(base-values . ensures-forms)`, binding
%% slot `idx` to `result` / `__xa_cr<idx>` to match `xa-contract-result-names`.
xa_ref_rw_values_slots(Slots, Idx, Rtab, Tnames, Tpset, Ctx, Bacc, Eacc) ->
    case al_null((is_list(Slots) andalso Slots =/= [])) of
        true -> al_cons(al_cons(values, lists:reverse(Bacc)), lists:reverse(Eacc));
        false ->
            Rsym = case (Idx =:= 0) of
                true -> result;
                false -> al_sym(("__xa_cr" ++ al_str(Idx)))
            end,
            R = xa_ref_type_pred(al_car(Slots), Rsym, Rtab, Tnames, Tpset, Ctx),
            case (R =:= nil orelse R =:= []) of
                true ->
                    xa_ref_rw_values_slots(
                        al_cdr(Slots),
                        (Idx + 1),
                        Rtab,
                        Tnames,
                        Tpset,
                        Ctx,
                        al_cons(al_car(Slots), Bacc),
                        Eacc
                    );
                false ->
                    xa_ref_rw_values_slots(
                        al_cdr(Slots),
                        (Idx + 1),
                        Rtab,
                        Tnames,
                        Tpset,
                        Ctx,
                        al_cons(al_car(R), Bacc),
                        al_cons([ensures, al_cdr(R)], Eacc)
                    )
            end
    end.

%% True when `rawret` is a multi-value `(values T0 ...)` return annotation.
xa_ref_values_ret_p(Rawret) ->
    case (is_list(Rawret) andalso Rawret =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(Rawret)) of
                true ->
                    ((xa_list_len(Rawret) >= 2) andalso
                        is_atom(al_car(Rawret)) andalso
                        (xa_ref_low(al_car(Rawret)) =:= "values"));
                false -> nil
            end;
        false -> nil
    end.

%% Rewrites one `def` / `def-` / `defun` / `defun-local`: parameter refinements and the return refinement
%% (including `(? Port)` and multi-value `(values Port ...)` slots), leaving capabilities intact, and wraps the body's
%% writes into refined containers with their element checks (`xa-ref-wr-body`). Its generic type parameters are never
%% aliases.
xa_ref_rw_def(F, Rtab, Tnames) ->
    Hdr = al_nth(1, F),
    Tps = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_nth(2, xa_parse_fn_hdr(Hdr, "Function error"));
        false -> nil
    end,
    Tpset = xa_str_list_to_avl(Tps, nil),
    Ctx = (xa_ref_low(al_car(F)) ++ (" " ++ al_str(xa_def_hdr_name(Hdr)))),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    _Hy = xa_ref_hy_chk_def(al_nth(2, F), Sig, Rtab, Tnames, Tpset, Ctx),
    Nps = xa_ref_rw_binders(al_nth(2, F), Rtab, Tnames, Tpset, Ctx, nil),
    Hasret = al_nth(0, Sig),
    Rawret = case al_truthy(Hasret) of
        true -> al_nth(1, Sig);
        false -> nil
    end,
    Isvals = case al_truthy(Hasret) of true -> xa_ref_values_ret_p(Rawret); false -> nil end,
    Vr = case al_truthy(Isvals) of
        true -> xa_ref_rw_values_slots(al_cdr(Rawret), 0, Rtab, Tnames, Tpset, Ctx, nil, nil);
        false -> nil
    end,
    Nret = case al_truthy(Isvals) of
        true -> al_car(Vr);
        false -> case al_truthy(Hasret) of
            true -> xa_ref_rw_ret(Rawret, Rtab, Tnames, Tpset, Ctx);
            false -> nil
        end
    end,
    Wbody = xa_ref_wr_body(al_nth(4, Sig), al_nth(2, F), Rtab, Tnames, Tpset, Ctx),
    Body = case (al_truthy(Isvals) andalso (not al_null(al_cdr(Vr)))) of
        true -> xa_append_fast(al_cdr(Vr), Wbody);
        false -> Wbody
    end,
    Withcap = case al_truthy(al_nth(2, Sig)) of
        true -> al_cons(al_nth(3, Sig), Body);
        false -> Body
    end,
    Nrest = case al_truthy(Hasret) of
        true -> ['->' | al_cons(Nret, Withcap)];
        false -> Withcap
    end,
    [al_car(F) | [Hdr | al_cons(Nps, Nrest)]].

%% Auto-promotes bare-symbol field specs naming a 0-arity declared type, in-scope value type parameter, or
%% nullary builtin value type before refinement hygiene and binder rewriting, preserving improper tails verbatim.
xa_ref_promote_fields(Fs, Tnames, Tpset, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Fs) andalso Fs =/= [])) of
            true -> xa_rev_prepend(Acc, Fs);
            false -> Sp = al_car(Fs),
            Bare = (is_atom(Sp) andalso (not (Sp =:= nil orelse Sp =:= [])) andalso (not (Sp =:= true))),
            case (Bare =:= nil orelse Bare =:= []) of
                true -> xa_ref_promote_fields(al_cdr(Fs), Tnames, Tpset, al_cons(Sp, Acc));
                false ->
                    Fnm = xa_ref_low(Sp),
                    Ar = xa_sb_get_val(Fnm, Tnames),
                    Prom = case is_number(Ar) of
                        true -> (Ar =:= 0);
                        false -> case ((not al_null(xa_sb_has_p(Fnm, Tpset))) andalso
                            (al_len(Fnm) > 0) andalso
                            (not (al_at(Fnm, 0) =:= 33))) of
                            true -> true;
                            false -> xa_mac_promotable_builtin_p(Fnm)
                        end
                    end,
                    xa_ref_promote_fields(
                        al_cdr(Fs),
                        Tnames,
                        Tpset,
                        al_cons(case al_truthy(Prom) of
                            true -> [al_sym(Fnm), Sp];
                            false -> Sp
                        end, Acc)
                    )
            end
        end
    end.

%% Rewrites a `struct` / `defstruct` declaration's field specs, giving every refined field the third-element
%% predicate the generated constructor, updater and accessor read. The old grouped field list
%% `(defstruct Rec ((len i64) (name Str)))` is spliced into one spec per field first, as module expansion does, so
%% its refined fields are neither skipped nor left unchecked for hygiene.
xa_ref_rw_struct(F, Rtab, Tnames) ->
    Hdr = al_nth(1, F),
    Tpset = xa_ref_hdr_tpset(Hdr),
    Ctx = ("struct " ++ al_nth(0, xa_parse_type_hdr(Hdr, "Struct error"))),
    Fs0 = case al_truthy(xa_ref_struct_grouped_p(F, Tnames, Tpset)) of
        true -> al_nth(2, F);
        false -> al_cdr(al_cdr(F))
    end,
    Fs = xa_ref_promote_fields(Fs0, Tnames, Tpset, nil),
    _Hy = xa_ref_hy_chk_fields(Fs, Rtab, Tnames, Tpset, Ctx),
    [al_car(F) | al_cons(Hdr, xa_ref_rw_binders(Fs, Rtab, Tnames, Tpset, Ctx, nil))].

%% True for the grouped field-list syntax, decided exactly as `xa-mac-struct-fields-in-with` unwraps it, with the
%% unit's declared type names standing in for the struct table: one field element that is not itself a field spec.
xa_ref_struct_grouped_p(F, Tnames, Tpset) ->
    R2 = al_cdr(al_cdr(F)),
    case (is_list(R2) andalso R2 =/= []) of
        true ->
            case al_null(al_cdr(R2)) of
                true ->
                    case al_pairp(al_car(R2)) of
                        true ->
                            begin
                                F0 = al_car(R2),
                                al_null(case is_atom(al_car(F0)) of
    true ->
        case al_pairp(al_cdr(F0)) of
            true ->
                case al_truthy(xa_ref_field_tail_ok_p(al_cdr(al_cdr(F0)))) of
                    true ->
                        xa_ref_field_texpr_p(al_nth(1, F0), Tnames, Tpset);
                    false -> nil
                end;
            false -> nil
        end;
    false -> nil
end)
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% `xa-mac-field-texpr-p-in` over the unit's declared type names: a type expression, a symbol-headed list, a
%% qualified name or a declared type name.
xa_ref_field_texpr_p(Texpr, Tnames, Tpset) ->
    case al_truthy(xa_is_type_expr_loop([[Texpr]], nil, nil, Tpset, nil, true)) of
        true -> true;
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            al_truthy(xa_asm_proper_list_p(Texpr)) andalso
            is_atom(al_car(Texpr))) of
            true -> true;
            false -> case is_atom(Texpr) of
                true -> Nm = xa_ref_low(Texpr),
                ((string_find(Nm, "/", 0) >= 0) orelse (not al_null(xa_sb_has_p(Nm, Tnames))));
                false -> nil
            end
        end
    end.

%% Rewrites one ADT variant's field specs; a bare variant symbol and an improper variant tail pass through.
xa_ref_rw_variant(V, Rtab, Tnames, Tpset, Ctx) ->
    case al_null((is_list(V) andalso V =/= [])) of
        true -> V;
        false ->
            Fs = xa_ref_promote_fields(al_cdr(V), Tnames, Tpset, nil),
            _Hy = xa_ref_hy_chk_fields(Fs, Rtab, Tnames, Tpset, Ctx),
            al_cons(al_car(V), xa_ref_rw_binders(Fs, Rtab, Tnames, Tpset, Ctx, nil))
    end.

%% Rewrites every variant of a `data` declaration.
xa_ref_rw_vars(Vs, Rtab, Tnames, Tpset, Ctx, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Vs) andalso Vs =/= [])) of
            true -> xa_rev_prepend(Acc, Vs);
            false -> xa_ref_rw_vars(
                al_cdr(Vs),
                Rtab,
                Tnames,
                Tpset,
                Ctx,
                al_cons(xa_ref_rw_variant(al_car(Vs), Rtab, Tnames, Tpset, Ctx), Acc)
            )
        end
    end.

%% Rewrites a `data` declaration's variant field specs so ADT constructors inherit their field invariants.
xa_ref_rw_data(F, Rtab, Tnames) ->
    Hdr = al_nth(1, F),
    Tpset = xa_ref_hdr_tpset(Hdr),
    Ctx = ("data " ++ al_nth(0, xa_parse_type_hdr(Hdr, "Data error"))),
    [al_car(F) | al_cons(Hdr, xa_ref_rw_vars(al_cdr(al_cdr(F)), Rtab, Tnames, Tpset, Ctx, nil))].

%% Replaces a refined `(type Name (Base b pred ...))` declaration with the plain `(type Name Base)` alias the
%% existing expander validates and expands; the predicate lives on in the refinement table. A record-valued alias
%% keeps its record with inline field refinements stripped (`xa-rec-strip-ref`); the record alias table holds them.
xa_ref_rw_type_form(F, Tnames) ->
    case (al_null(xa_asm_proper_list_p(F)) orelse (not (xa_list_len(F) =:= 3))) of
        true -> F;
        false ->
            Hdr = al_nth(1, F),
            Tgt = al_nth(2, F),
            Tpset = xa_ref_hdr_tpset(Hdr),
            Kind = xa_ref_spec_kind(Tgt, Tnames, Tpset),
            case (Kind =:= 2) of
                true -> [al_car(F), Hdr, al_car(Tgt)];
                false -> case (al_truthy(xa_rec_type_p(Tgt)) orelse (not al_null(xa_ref_ctr_parts(Tgt, Tnames)))) of
                    true -> [al_car(F), Hdr, xa_rec_strip_ref(Tgt, Tnames, Tpset)];
                    false -> F
                end
            end
    end.

%% Builds the always-on parameter check a refined `lambda` binder lowers to. A lambda already validates its
%% declared parameter types at run time, so its refinement is checked the same way rather than being skipped.
xa_ref_lam_guard(Nm, Pred) ->
    [
        'if',
        Pred,
        nil,
        ['__xa_b_error', ("Type error: lambda parameter " ++ (al_str(Nm) ++ " failed refinement check"))]
    ].

%% Collects the guard statements of a refined lambda parameter list and the de-refined parameter list itself,
%% returning `(params . guards)`. `tps` are the generic type parameters enclosing the lambda. The reserved element
%% binder of a generated element-check lambda is kept as is: its predicate is the lambda's whole body already.
xa_ref_lam_params(Ps, Rtab, Tnames, Tps, Pacc, Gacc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Pacc), lists:reverse(Gacc));
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> al_cons(xa_rev_prepend(Pacc, Ps), lists:reverse(Gacc));
            false -> case (al_pairp(al_car(Ps)) andalso (al_car(al_car(Ps)) =:= xa_ref_el_var())) of
                true -> xa_ref_lam_params(al_cdr(Ps), Rtab, Tnames, Tps, al_cons(al_car(Ps), Pacc), Gacc);
                false -> P = al_car(Ps),
                Np = xa_ref_rw_binder(P, Rtab, Tnames, Tps, "lambda"),
                case (al_null((is_list(Np) andalso Np =/= [])) orelse
                    al_null(al_pairp(al_cdr(Np))) orelse
                    al_null(al_pairp(al_cdr(al_cdr(Np))))) of
                    true -> xa_ref_lam_params(al_cdr(Ps), Rtab, Tnames, Tps, al_cons(P, Pacc), Gacc);
                    false ->
                        xa_ref_lam_params(
                            al_cdr(Ps),
                            Rtab,
                            Tnames,
                            Tps,
                            al_cons([al_car(Np), al_nth(1, Np)], Pacc),
                            al_cons(xa_ref_lam_guard(al_car(Np), al_nth(2, Np)), Gacc)
                        )
                end
            end
        end
    end.

%% True for a plausible `lambda` parameter list: every entry is a bare symbol or a `(name T [pred])` spec. It
%% keeps a `case` clause keyed on the bare symbol `lambda` from being rewritten as a lambda form.
xa_ref_lam_plist_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
                true -> xa_ref_lam_plist_p(al_cdr(Ps));
                false -> case (al_pairp(al_car(Ps)) andalso
                    al_truthy(xa_asm_proper_list_p(al_car(Ps))) andalso
                    is_atom(al_car(al_car(Ps))) andalso
                    (not al_null(al_car(al_car(Ps)))) andalso
                    al_pairp(al_cdr(al_car(Ps))) andalso
                    (xa_list_len(al_car(Ps)) =< 3)) of
                    true -> xa_ref_lam_plist_p(al_cdr(Ps));
                    false -> nil
                end
            end
        end
    end.

%% True when `x` is a `lambda` form whose parameter list may carry a refined binder. A null parameter list
%% counts: `(lambda () -> Port 0)` carries no refined binder but still declares a refined RETURN, and
%% rejecting the form here left that return unenforced.
xa_ref_lam_form_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case is_atom(al_car(X)) of
                true ->
                    case (xa_ref_low(al_car(X)) =:= "lambda") of
                        true ->
                            case al_pairp(al_cdr(X)) of
                                true ->
                                    case al_null(al_nth(1, X)) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_pairp(al_nth(1, X)) of true -> xa_ref_lam_plist_p(al_nth(1, X)); false -> nil end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Wraps a refined `lambda` return in its always-on check, mirroring how a lambda already validates its
%% declared return type at run time.
xa_ref_lam_ret_guard(Body, Pred) ->
    [
        'let',
        [['__xa_lrr', xa_mac_mk_progn(Body)]],
        ['if', Pred, '__xa_lrr', ['__xa_b_error', "Type error: lambda return failed refinement check"]]
    ].

%% Base type and predicate of a `lambda` return annotation. Besides the inline spec `xa-ref-type-pred`
%% reads, it accepts the two-element `(T pred)` form a `def` return already accepts (`T` a refined alias, a
%% container alias or a refined container), so `-> (Port (>= result 80))` enforces the alias range and the inline
%% bound together instead of dropping both. The inline predicate names its value `result`, exactly as on a `def`, and
%% must be predicate-shaped (`xa-ref-ret-pred-form-p`): `-> (Port "hello")` stays the ill-formed type it spells.
xa_ref_lam_ret_pred(Rawret, Rtab, Tnames, Tps) ->
    R = xa_ref_type_pred(Rawret, '__xa_lrr', Rtab, Tnames, Tps, "lambda"),
    case (not (R =:= nil orelse R =:= [])) of
        true -> R;
        false -> case al_null(case (is_list(Rawret) andalso Rawret =/= []) of
            true ->
                case al_truthy(xa_asm_proper_list_p(Rawret)) of
                    true ->
                        case (xa_list_len(Rawret) =:= 2) of
                            true ->
                                case (not al_null(al_car(Rawret))) of
                                    true ->
                                        xa_ref_ret_pred_form_p(al_nth(1, Rawret), Tnames, Tps);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end) of
            true -> nil;
            false -> R2 = xa_ref_type_pred(al_car(Rawret), '__xa_lrr', Rtab, Tnames, Tps, "lambda"),
            case (R2 =:= nil orelse R2 =:= []) of
                true -> nil;
                false -> al_cons(al_car(R2), xa_ref_conj(al_cdr(R2), xa_ref_bind_pred(al_nth(1, Rawret), result, '__xa_lrr')))
            end
        end
    end.

%% Rewrites one `lambda`: strips refinements off its parameters and its return type and attaches their run-time
%% checks, leaving the capability annotation in place.
xa_ref_rw_lam(X, Rtab, Tnames, Tps) ->
    R = xa_ref_lam_params(al_nth(1, X), Rtab, Tnames, Tps, nil, nil),
    Gs = al_cdr(R),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(X))),
    Rr = case al_truthy(al_nth(0, Sig)) of
        true -> xa_ref_lam_ret_pred(al_nth(1, Sig), Rtab, Tnames, Tps);
        false -> nil
    end,
    case ((Gs =:= nil orelse Gs =:= []) andalso (Rr =:= nil orelse Rr =:= [])) of
        true -> X;
        false ->
            Body0 = case (Rr =:= nil orelse Rr =:= []) of
                true -> al_nth(4, Sig);
                false -> [xa_ref_lam_ret_guard(al_nth(4, Sig), al_cdr(Rr))]
            end,
            Body = xa_append_fast(Gs, Body0),
            Withcap = case al_truthy(al_nth(2, Sig)) of
                true -> al_cons(al_nth(3, Sig), Body);
                false -> Body
            end,
            Rett = case (Rr =:= nil orelse Rr =:= []) of
                true -> al_nth(1, Sig);
                false -> al_car(Rr)
            end,
            Tail = case al_truthy(al_nth(0, Sig)) of
                true -> ['->' | al_cons(Rett, Withcap)];
                false -> Withcap
            end,
            [al_car(X) | al_cons(al_car(R), Tail)]
    end.

%% Builds one contract-assertion marker for a refined `let`/`let*`/`bind` binder, lowered to an `if`/`__xa_contract_fail`
%% check under `--check-contracts` and erased to `nil` otherwise.
xa_ref_mk_assert(Pred, Who, Nm) ->
    [
        '__xa_contract_assert',
        Pred,
        ("Contract violation: " ++ (Who ++ (" binder " ++ (al_str(Nm) ++ " failed refinement check"))))
    ].

%% Rewrites one parallel `let`/`par-let` binding list, checking each refined binding inside its own initializer
%% expression `(let (((nm Base) init)) (__xa_contract_assert ...) nm)` so parallel sibling bindings cannot
%% capture top-level function calls in the refinement predicate. Returns `(rewritten-bnds . changed-p)`.
xa_ref_rw_let_bnds(Bnds, Who, Rtab, Tnames, Tps, Bacc, Chg) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(lists:reverse(Bacc), Chg);
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xa_asm_proper_list_p(B)) andalso
                (xa_list_len(B) =:= 2) andalso
                al_pairp(al_car(B)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(B))) andalso
                (xa_list_len(al_car(B)) =:= 2) andalso
                is_atom(al_car(al_car(B))) andalso
                (not al_null(al_car(al_car(B))))) of
                true ->
                    Nm = al_car(al_car(B)),
                    R = xa_ref_type_pred(al_nth(1, al_car(B)), Nm, Rtab, Tnames, Tps, Who),
                    case (R =:= nil orelse R =:= []) of
                        true -> xa_ref_rw_let_bnds(al_cdr(Bnds), Who, Rtab, Tnames, Tps, al_cons(B, Bacc), Chg);
                        false ->
                            Wrapped = ['let', [[[Nm, al_car(R)], al_nth(1, B)]], xa_ref_mk_assert(al_cdr(R), Who, Nm), Nm],
                            xa_ref_rw_let_bnds(
                                al_cdr(Bnds),
                                Who,
                                Rtab,
                                Tnames,
                                Tps,
                                al_cons([[Nm, al_car(R)], Wrapped], Bacc),
                                true
                            )
                    end;
                false -> xa_ref_rw_let_bnds(al_cdr(Bnds), Who, Rtab, Tnames, Tps, al_cons(B, Bacc), Chg)
            end
    end.

%% Wraps sequential `let*` bindings from right to left so each refined binder's assertion runs immediately after
%% its own binding, before any subsequent initializer can read it.
xa_ref_fold_letstar(Rbnds, Body, Rtab, Tnames, Tps) ->
    case (Rbnds =:= nil orelse Rbnds =:= []) of
        true -> Body;
        false ->
            B = al_car(Rbnds),
            G = case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xa_asm_proper_list_p(B)) andalso
                (xa_list_len(B) =:= 2) andalso
                al_pairp(al_car(B)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(B))) andalso
                (xa_list_len(al_car(B)) =:= 2) andalso
                is_atom(al_car(al_car(B))) andalso
                (not al_null(al_car(al_car(B))))) of
                true ->
                    Nm = al_car(al_car(B)),
                    R = xa_ref_type_pred(al_nth(1, al_car(B)), Nm, Rtab, Tnames, Tps, "let*"),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> al_cons([[Nm, al_car(R)], al_nth(1, B)], xa_ref_mk_assert(al_cdr(R), "let*", Nm))
                    end;
                false -> nil
            end,
            Nb = case (G =:= nil orelse G =:= []) of
                true -> B;
                false -> al_car(G)
            end,
            Nbody = case (G =:= nil orelse G =:= []) of
                true -> [['let' | al_cons([Nb], Body)]];
                false -> [['let' | [[Nb] | al_cons(al_cdr(G), Body)]]]
            end,
            xa_ref_fold_letstar(al_cdr(Rbnds), Nbody, Rtab, Tnames, Tps)
    end.

%% Rewrites a `let`, `let*`, or `par-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
xa_ref_rw_let_form(Node, Hn, Rtab, Tnames, Tps) ->
    case (al_null(xa_asm_proper_list_p(Node)) orelse
        (xa_list_len(Node) < 3) orelse
        al_null(al_pairp(al_nth(1, Node))) orelse
        al_null(xa_asm_proper_list_p(al_nth(1, Node)))) of
        true -> Node;
        false ->
            R = xa_ref_rw_let_bnds(al_nth(1, Node), Hn, Rtab, Tnames, Tps, nil, nil),
            case al_null(al_cdr(R)) of
                true -> Node;
                false -> case (Hn =:= "let*") of
                    true -> al_car(xa_ref_fold_letstar(lists:reverse(al_nth(1, Node)), al_cdr(al_cdr(Node)), Rtab, Tnames, Tps));
                    false -> [al_car(Node) | al_cons(al_car(R), al_cdr(al_cdr(Node)))]
                end
            end
    end.

%% Rewrites a `bind`/`mv-let` binder list, returning `(rewritten-vars . guards)`.
xa_ref_rw_bind_vars(Vars, Who, Rtab, Tnames, Tps, Vacc, Gacc) ->
    case al_null((is_list(Vars) andalso Vars =/= [])) of
        true -> al_cons(lists:reverse(Vacc), lists:reverse(Gacc));
        false ->
            V = al_car(Vars),
            case ((is_list(V) andalso V =/= []) andalso
                al_truthy(xa_asm_proper_list_p(V)) andalso
                (xa_list_len(V) =:= 2) andalso
                is_atom(al_car(V)) andalso
                (not al_null(al_car(V)))) of
                true ->
                    Nm = al_car(V),
                    R = xa_ref_type_pred(al_nth(1, V), Nm, Rtab, Tnames, Tps, Who),
                    case (R =:= nil orelse R =:= []) of
                        true -> xa_ref_rw_bind_vars(al_cdr(Vars), Who, Rtab, Tnames, Tps, al_cons(V, Vacc), Gacc);
                        false ->
                            xa_ref_rw_bind_vars(
                                al_cdr(Vars),
                                Who,
                                Rtab,
                                Tnames,
                                Tps,
                                al_cons([Nm, al_car(R)], Vacc),
                                al_cons(xa_ref_mk_assert(al_cdr(R), Who, Nm), Gacc)
                            )
                    end;
                false -> xa_ref_rw_bind_vars(al_cdr(Vars), Who, Rtab, Tnames, Tps, al_cons(V, Vacc), Gacc)
            end
    end.

%% Rewrites a `bind` or `mv-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
xa_ref_rw_bind_form(Node, Hn, Rtab, Tnames, Tps) ->
    case (al_null(xa_asm_proper_list_p(Node)) orelse
        (xa_list_len(Node) < 4) orelse
        al_null(al_pairp(al_nth(1, Node))) orelse
        al_null(xa_asm_proper_list_p(al_nth(1, Node)))) of
        true -> Node;
        false ->
            R = xa_ref_rw_bind_vars(al_nth(1, Node), Hn, Rtab, Tnames, Tps, nil, nil),
            case al_null(al_cdr(R)) of
                true -> Node;
                false -> [al_car(Node) | [al_car(R) | al_cons(al_nth(2, Node), xa_append_fast(al_cdr(R), al_cdr(al_cdr(al_cdr(Node)))))]]
            end
    end.

%% Rewrites refined `if-some`/`when-some` bindings, guarding each non-nil value immediately before binding so `nil`
%% still short-circuits to `else` and later initializers never see an unvalidated value.
xa_ref_rw_some_bnds(Bnds, Who, Rtab, Tnames, Tps, Bacc, Chg) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(lists:reverse(Bacc), Chg);
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xa_asm_proper_list_p(B)) andalso
                (xa_list_len(B) =:= 2) andalso
                al_pairp(al_car(B)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(B))) andalso
                (xa_list_len(al_car(B)) =:= 2) andalso
                is_atom(al_car(al_car(B))) andalso
                (not al_null(al_car(al_car(B))))) of
                true ->
                    Nm = al_car(al_car(B)),
                    R = xa_ref_type_pred(al_nth(1, al_car(B)), Nm, Rtab, Tnames, Tps, Who),
                    case (R =:= nil orelse R =:= []) of
                        true -> xa_ref_rw_some_bnds(al_cdr(Bnds), Who, Rtab, Tnames, Tps, al_cons(B, Bacc), Chg);
                        false ->
                            Wrapped = [
                                'let',
                                [['__xa_sv', al_nth(1, B)]],
                                [
                                    'if',
                                    ['__xa_b_null', '__xa_sv'],
                                    nil,
                                    ['let', [[[Nm, al_car(R)], '__xa_sv']], xa_ref_mk_assert(al_cdr(R), Who, Nm), Nm]
                                ]
                            ],
                            xa_ref_rw_some_bnds(
                                al_cdr(Bnds),
                                Who,
                                Rtab,
                                Tnames,
                                Tps,
                                al_cons([[Nm, al_car(R)], Wrapped], Bacc),
                                true
                            )
                    end;
                false -> xa_ref_rw_some_bnds(al_cdr(Bnds), Who, Rtab, Tnames, Tps, al_cons(B, Bacc), Chg)
            end
    end.

%% Rewrites an `if-some` or `when-some` form whose multi-binding list carries refined typed binders, leaving others verbatim.
xa_ref_rw_some_form(Node, Hn, Rtab, Tnames, Tps) ->
    case (al_null(xa_asm_proper_list_p(Node)) orelse
        (xa_list_len(Node) < 3) orelse
        al_null(al_pairp(al_nth(1, Node))) orelse
        al_null(xa_asm_proper_list_p(al_nth(1, Node))) orelse
        al_null(al_pairp(al_car(al_nth(1, Node))))) of
        true -> Node;
        false ->
            R = xa_ref_rw_some_bnds(al_nth(1, Node), Hn, Rtab, Tnames, Tps, nil, nil),
            case al_null(al_cdr(R)) of
                true -> Node;
                false -> [al_car(Node) | al_cons(al_car(R), al_cdr(al_cdr(Node)))]
            end
    end.

%% Rewrites a rebuilt node when it is a `lambda` or a refined `let`/`let*`/`par-let`/`if-some`/`when-some`/`bind`/`mv-let`,
%% after its own children are done, so guards this pass synthesizes are never walked again. `tps` are the generic type
%% parameters in scope, which a binder's type names as the parameter, never as a refined alias.
xa_ref_lam_fix(Node, Rtab, Tnames, Tps) ->
    case al_truthy(xa_ref_lam_form_p(Node)) of
        true -> xa_ref_rw_lam(Node, Rtab, Tnames, Tps);
        false -> case ((is_list(Node) andalso Node =/= []) andalso is_atom(al_car(Node))) of
            true -> Hn = xa_ref_low(al_car(Node)),
            case al_truthy(xa_str_in(Hn, "let", "let*", "par-let")) of
                true -> xa_ref_rw_let_form(Node, Hn, Rtab, Tnames, Tps);
                false -> case al_truthy(xa_str_in(Hn, "if-some", "when-some")) of
                    true -> xa_ref_rw_some_form(Node, Hn, Rtab, Tnames, Tps);
                    false -> case al_truthy(xa_str_in(Hn, "bind", "mv-let")) of
                        true -> xa_ref_rw_bind_form(Node, Hn, Rtab, Tnames, Tps);
                        false -> Node
                    end
                end
            end;
            false -> Node
        end
    end.

%% Explicit-stack post-order walk rewriting every `lambda` and refined `let` / `bind` reachable in an expression tree.
%% Quoted data and vector literals are skipped, and a `quasiquote` form is rebuilt by `xa-ref-qq-eval`, which reaches
%% code only through its holes: walking a template as code grafted the always-on guard onto a constant
%% `` `(lambda ((s Str)) -> i64 7) `` or `#((lambda ...))` and rejected a data literal shaped like a malformed spec. Only
%% an element node (`elem`) is ever read as a form, never a list tail: `(f lambda ((x Port)) x)` with a local `lambda`
%% had its tail rewritten as a lambda. `tps` are the generic type parameters in scope, opened by the declarations around
%% the tree (`xa-ref-lam-decl`), so `(lambda ((y E)) ...)` in `(def (id E) ...)` reads `E` as the parameter: reading it
%% as a refined alias `E` guarded a type variable with `even-p` in every build. No node of the tree opens any.
xa_ref_lam_eval(X, Rtab, Tnames, Tps, Elem, Kstk) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> xa_ref_lam_cont(X, Rtab, Tnames, Kstk);
        false -> case (al_truthy(Elem) andalso (xa_ref_low2(al_car(X)) =:= "quote")) of
            true -> xa_ref_lam_cont(X, Rtab, Tnames, Kstk);
            false -> case (al_truthy(Elem) andalso (xa_ref_low2(al_car(X)) =:= "__xa_vec_lit")) of
                true -> xa_ref_lam_cont(X, Rtab, Tnames, Kstk);
                false -> case (al_truthy(Elem) andalso al_truthy(xa_ref_qq_form_p(X))) of
                    true -> xa_ref_qq_eval(al_nth(1, X), 0, nil, Rtab, Tnames, Tps, al_cons([4, al_car(X)], Kstk));
                    false -> xa_ref_lam_eval(al_car(X), Rtab, Tnames, Tps, true, al_cons([0, al_cdr(X), Tps, Elem], Kstk))
                end
            end
        end
    end.

%% Rewrites one form in declaration position, a top-level form or a member of a top-level `impl` / `trait` body: a
%% generic definition, `trait`, parameterized `impl` or generic `struct` / `data` opens its type parameters for
%% everything inside it (`xa-ref-scope-tps`), and the members of an `impl` / `trait` body are declarations in turn.
xa_ref_lam_decl(F, Rtab, Tnames, Tps) ->
    case al_null((is_list(F) andalso F =/= [])) of
        true -> F;
        false ->
            Ntps = xa_ref_scope_tps(F, Tps),
            case al_truthy(xa_str_in(xa_ref_low2(al_car(F)), "impl", "trait")) of
                true -> al_cons(al_car(F), xa_ref_lam_decls(al_cdr(F), Rtab, Tnames, Ntps, nil));
                false -> xa_ref_lam_eval(F, Rtab, Tnames, Ntps, true, nil)
            end
    end.

%% `xa-ref-lam-decl` over every member of an `impl` / `trait` body, an improper tail kept verbatim.
xa_ref_lam_decls(Ms, Rtab, Tnames, Tps, Acc) ->
    case (is_list(Ms) andalso Ms =/= []) of
        true ->
            xa_ref_lam_decls(
                al_cdr(Ms),
                Rtab,
                Tnames,
                Tps,
                al_cons(xa_ref_lam_decl(al_car(Ms), Rtab, Tnames, Tps), Acc)
            );
        false -> xa_rev_prepend(Acc, Ms)
    end.

%% Template half of `xa-ref-lam-eval`: rebuilds a quasiquote template at nesting depth `qd` (0 directly under the
%% outermost backquote) with every `lambda` it holds as data left exactly as written, re-entering code only at a depth-0
%% `,` / `,@` hole. The depth follows `xa-qq-eval`: a nested backquote deepens the template and a hole at a positive
%% depth only shallows it. `vl` marks the rest of a vector literal's element list, whose elements are each a template
%% but whose tail is never itself a hole or a nested form.
xa_ref_qq_eval(X, Qd, Vl, Rtab, Tnames, Tps, Kstk) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> xa_ref_lam_cont(X, Rtab, Tnames, Kstk);
        false -> case ((Vl =:= nil orelse Vl =:= []) andalso al_truthy(xa_ref_qq_hole_p(X))) of
            true -> case (Qd =:= 0) of
                true -> xa_ref_lam_eval(al_nth(1, X), Rtab, Tnames, Tps, true, al_cons([4, al_car(X)], Kstk));
                false -> xa_ref_qq_eval(al_nth(1, X), (Qd - 1), nil, Rtab, Tnames, Tps, al_cons([4, al_car(X)], Kstk))
            end;
            false -> case ((Vl =:= nil orelse Vl =:= []) andalso al_truthy(xa_ref_qq_form_p(X))) of
                true -> xa_ref_qq_eval(al_nth(1, X), (Qd + 1), nil, Rtab, Tnames, Tps, al_cons([4, al_car(X)], Kstk));
                false -> case ((Vl =:= nil orelse Vl =:= []) andalso (xa_ref_low2(al_car(X)) =:= "__xa_vec_lit")) of
                    true -> xa_ref_qq_eval(al_cdr(X), Qd, true, Rtab, Tnames, Tps, al_cons([3, al_car(X)], Kstk));
                    false -> xa_ref_qq_eval(al_car(X), Qd, nil, Rtab, Tnames, Tps, al_cons([2, al_cdr(X), Qd, Vl, Tps], Kstk))
                end
            end
        end
    end.

%% Continuation machine of `xa-ref-lam-eval` and `xa-ref-qq-eval` rebuilding each visited cons cell: frame 0 walks a code
%% cell's tail and frame 1 joins it and, for an element cell, rewrites a completed lambda or typed `let` / `bind`, each
%% carrying the type parameters in scope at its cell and whether it is an element; frame 2 walks a template cell's tail
%% and frame 3 joins a template cell untouched; frame 4 rewraps a hole or a nested backquote around its rebuilt operand.
xa_ref_lam_cont(Val, Rtab, Tnames, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            K = al_car(Fr),
            case (K =:= 0) of
                true -> xa_ref_lam_eval(
                    al_nth(1, Fr),
                    Rtab,
                    Tnames,
                    al_nth(2, Fr),
                    nil,
                    al_cons([1, Val, al_nth(2, Fr), al_nth(3, Fr)], Rem)
                );
                false -> case (K =:= 1) of
                    true -> xa_ref_lam_cont(
                        case al_truthy(al_nth(3, Fr)) of
                            true -> xa_ref_lam_fix(al_cons(al_nth(1, Fr), Val), Rtab, Tnames, al_nth(2, Fr));
                            false -> al_cons(al_nth(1, Fr), Val)
                        end,
                        Rtab,
                        Tnames,
                        Rem
                    );
                    false -> case (K =:= 2) of
                        true -> xa_ref_qq_eval(
                            al_nth(1, Fr),
                            al_nth(2, Fr),
                            al_nth(3, Fr),
                            Rtab,
                            Tnames,
                            al_nth(4, Fr),
                            al_cons([3, Val], Rem)
                        );
                        false -> case (K =:= 3) of
                            true -> xa_ref_lam_cont(al_cons(al_nth(1, Fr), Val), Rtab, Tnames, Rem);
                            false -> xa_ref_lam_cont([al_nth(1, Fr), Val], Rtab, Tnames, Rem)
                        end
                    end
                end
            end
    end.

%% Rewrites refined `lambda` binders across every top-level form of the unit, each in declaration position.
xa_ref_rw_lams(Forms, Rtab, Tnames, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            _Hy = xa_ref_hy_chk_form(al_car(Forms), Rtab, Tnames),
            xa_ref_rw_lams(
                al_cdr(Forms),
                Rtab,
                Tnames,
                al_cons(xa_ref_lam_decl(al_car(Forms), Rtab, Tnames, nil), Acc)
            )
    end.

%% True for the definition heads whose signature carries refinable parameters and return types.
xa_ref_def_head_p(Hn) ->
    xa_str_in(Hn, "def", "def-", "defun", "defun-local").

%% True when `ty` could be a refinement spec `(Base b pred ...)` (never false-negative: matches every form for which
%% `xa-ref-spec-kind` returns 1 or 2, while rejecting plain compound types like `(map K V)`, `(pair A B)` and `(fn ...)`).
xa_ref_spec_maybe_p(Ty) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(Ty)) of
                true ->
                    case (xa_list_len(Ty) >= 3) of
                        true ->
                            case is_atom(al_car(Ty)) of
                                true ->
                                    case (not al_null(al_car(Ty))) of
                                        true ->
                                            case al_truthy(begin
                                                S = xa_ref_low(al_car(Ty)),
                                                ((al_len(S) > 0) andalso (not (al_at(S, 0) =:= 33)) andalso al_null(xa_ref_param_head_p(S)))
                                            end) of
                                                true ->
                                                    xa_ref_preds_shape_p(al_cdr(al_cdr(Ty)));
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
    end.

%% Explicit-stack check: true when any type on `stk` may hold an inline refinement spec (directly, inside `values`,
%% `?`, `or`, a record field or a container element, or as the compound type heading a two-element `(T pred)` return,
%% `-> ((i64 q (> q 0)) (> result 0))`). Conservatively returns `t` if the node budget is exceeded.
xa_ref_ty_refined_loop(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (N > 4096) of
            true -> true;
            false -> Ty = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xa_asm_proper_list_p(Ty)))) of
                true -> xa_ref_ty_refined_loop(Rem, (N + 1));
                false -> case al_truthy(xa_ref_spec_maybe_p(Ty)) of
                    true -> true;
                    false -> case (is_atom(al_car(Ty)) andalso al_truthy(xa_str_in(xa_ref_low(al_car(Ty)), "values", "or", "?"))) of
                        true -> xa_ref_ty_refined_loop(xa_append_fast(al_cdr(Ty), Rem), (N + 1));
                        false -> case (al_truthy(xa_rec_ref_scan_p(Ty)) orelse al_truthy(xa_ref_ctr_scan_p(Ty))) of
                            true -> true;
                            false -> case al_pairp(al_car(Ty)) of
                                true -> xa_ref_ty_refined_loop(al_cons(al_car(Ty), Rem), (N + 1));
                                false -> xa_ref_ty_refined_loop(Rem, (N + 1))
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when raw type `ty` may hold an inline refinement spec at any depth.
xa_ref_ty_refined_p(Ty) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            xa_ref_ty_refined_loop([Ty], 0);
        false -> nil
    end.

%% True when any binder spec of `ps` nests an inline refinement spec, the shallow signal that makes a unit
%% without refined aliases still need the pass.
xa_ref_binders_refined_p(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            al_truthy(xa_ref_ty_refined_p(al_nth(1, al_car(Ps))))) of
            true -> true;
            false -> xa_ref_binders_refined_p(al_cdr(Ps))
        end
    end.

%% True when a `lambda` parameter list carries refinement syntax: a nested inline spec on a binder type or an
%% inline predicate written directly on the binder (`(x Port (> x 1023))`, `(x i64 strict)`).
xa_ref_lam_binders_need_p(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_truthy(xa_asm_proper_list_p(al_car(Ps))) andalso
            (xa_list_len(al_car(Ps)) =:= 3) andalso
            is_atom(al_car(al_car(Ps)))) of
            true -> true;
            false -> case al_truthy(xa_ref_binders_refined_p([al_car(Ps)])) of
                true -> true;
                false -> xa_ref_lam_binders_need_p(al_cdr(Ps))
            end
        end
    end.

%% Shape view of a `lambda` parameter list for the pre-macro check: an inline predicate written directly on a
%% binder (`(x T pred)`) is dropped so the binder is checked like `(x T)`; the refinement pass rewrites the
%% predicate into the lambda's always-on entry check later. Every other entry, and an improper tail, is kept.
xa_ref_lam_strip_preds(Ps) ->
    xa_ref_lam_strip_loop(Ps, nil).

%% Worker of `xa-ref-lam-strip-preds`.
xa_ref_lam_strip_loop(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xa_rev_prepend(Acc, Ps);
            false -> case (al_pairp(al_car(Ps)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(Ps))) andalso
                (xa_list_len(al_car(Ps)) =:= 3) andalso
                is_atom(al_car(al_car(Ps)))) of
                true -> xa_ref_lam_strip_loop(al_cdr(Ps), al_cons([al_car(al_car(Ps)), al_nth(1, al_car(Ps))], Acc));
                false -> xa_ref_lam_strip_loop(al_cdr(Ps), al_cons(al_car(Ps), Acc))
            end
        end
    end.

%% True when any variant of a `data` form nests an inline refined field spec.
xa_ref_vars_refined_p(Vs) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Vs)) andalso al_truthy(xa_ref_binders_refined_p(al_cdr(al_car(Vs))))) of
            true -> true;
            false -> xa_ref_vars_refined_p(al_cdr(Vs))
        end
    end.

%% True when a definition's `->` return annotation nests an inline refinement spec (also on a record field).
xa_ref_ret_refined_p(Rest) ->
    Sig = xa_split_defun_sig(Rest),
    case al_truthy(al_nth(0, Sig)) of true -> xa_ref_ty_refined_p(al_nth(1, Sig)); false -> nil end.

%% Shallow scan of the unit's top-level declarations for refinement syntax: a refined alias (or an alias whose
%% container elements are refined), struct, ADT, or a refined parameter or return on a definition.
xa_ref_needs_top_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case (al_null((is_list(F) andalso F =/= [])) orelse
                al_null(is_atom(al_car(F))) orelse
                al_null(al_pairp(al_cdr(F)))) of
                true -> xa_ref_needs_top_p(al_cdr(Forms));
                false ->
                    Hn = xa_ref_low(al_car(F)),
                    case ((Hn =:= "type") andalso
                        al_truthy(xa_asm_proper_list_p(F)) andalso
                        (xa_list_len(F) =:= 3) andalso
                        al_truthy(xa_ref_ty_refined_p(al_nth(2, F)))) of
                        true -> true;
                        false -> case (al_truthy(xa_str_in(Hn, "struct", "defstruct")) andalso
                            (al_truthy(xa_ref_binders_refined_p(al_cdr(al_cdr(F)))) orelse
                                (al_pairp(al_cdr(al_cdr(F))) andalso al_truthy(xa_ref_binders_refined_p(al_nth(2, F)))))) of
                            true -> true;
                            false -> case ((Hn =:= "data") andalso al_truthy(xa_ref_vars_refined_p(al_cdr(al_cdr(F))))) of
                                true -> true;
                                false -> case (al_truthy(xa_ref_def_head_p(Hn)) andalso al_truthy(xa_ref_def_refined_p(F))) of
                                    true -> true;
                                    false -> case (al_truthy(xa_str_in(Hn, "impl", "trait")) andalso
                                        al_truthy(xa_ref_members_refined_p(al_cdr(F)))) of
                                        true -> true;
                                        false -> xa_ref_needs_top_p(al_cdr(Forms))
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% True when a definition form carries an inline refinement on a parameter or on its `->` return.
xa_ref_def_refined_p(F) ->
    case al_pairp(al_cdr(F)) of
        true ->
            case al_pairp(al_cdr(al_cdr(F))) of
                true ->
                    case xa_ref_binders_refined_p(al_nth(2, F)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_ref_ret_refined_p(al_cdr(al_cdr(al_cdr(F))))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when any definition member of a `trait` or `impl` body, or any required trait method, carries an inline
%% refinement. Only the desugaring turns it into the contract and base type the trait lowering compares, so an `impl`
%% whose unit had no other refinement syntax failed "must return i64" on `-> (i64 r (> r 0))` in every compiled build
%% while alien-eval ran it.
xa_ref_members_refined_p(Ms) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ms)) andalso
            is_atom(al_car(al_car(Ms))) andalso
            al_truthy(xa_ref_def_head_p(xa_ref_low(al_car(al_car(Ms))))) andalso
            al_truthy(xa_ref_def_refined_p(al_car(Ms)))) of
            true -> true;
            false -> case (al_truthy(xa_ref_req_method_p(al_car(Ms))) andalso
                (al_truthy(xa_ref_binders_refined_p(al_nth(1, al_car(Ms)))) orelse
                    al_truthy(xa_ref_ty_refined_p(al_nth(3, al_car(Ms)))))) of
                true -> true;
                false -> xa_ref_members_refined_p(al_cdr(Ms))
            end
        end
    end.

%% True when string `s` contains an ASCII uppercase letter from index `i` onward.
xa_ref_has_upper_p(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_at(S, I),
            ((C >= 65) andalso (C =< 90))
        end) of
            true -> true;
            false -> xa_ref_has_upper_p(S, al_wrap((I + 1)), N)
        end
    end.

%% Classifies a form head symbol for `xa-ref-lam-refined-p` without allocating on common lowercase symbols:
%% 1 quote/quasiquote, 2 lambda, 3 let/let*/par-let, 4 bind/mv-let, 5 if-some/when-some, 0 other.
xa_ref_lam_head_kind(C) ->
    case ((C =:= nil orelse C =:= []) orelse (not is_atom(C))) of
        true -> 0;
        false -> case ((C =:= quote) orelse (C =:= quasiquote)) of
            true -> 1;
            false -> case (C =:= lambda) of
                true -> 2;
                false -> case ((C =:= 'let') orelse (C =:= 'let*') orelse (C =:= 'par-let')) of
                    true -> 3;
                    false -> case ((C =:= bind) orelse (C =:= 'mv-let')) of
                        true -> 4;
                        false -> case ((C =:= 'if-some') orelse (C =:= 'when-some')) of
                            true -> 5;
                            false -> S = al_str(C),
                            N = al_len(S),
                            case ((N >= 3) andalso (N =< 10) andalso al_truthy(xa_ref_has_upper_p(S, 0, N))) of
                                true ->
                                    Hs = string:lowercase(S),
                                    case al_truthy(xa_str_in(Hs, "quote", "quasiquote")) of
                                        true -> 1;
                                        false -> case (Hs =:= "lambda") of
                                            true -> 2;
                                            false -> case al_truthy(xa_str_in(Hs, "let", "let*", "par-let")) of
                                                true -> 3;
                                                false -> case al_truthy(xa_str_in(Hs, "bind", "mv-let")) of
                                                    true -> 4;
                                                    false -> case al_truthy(xa_str_in(Hs, "if-some", "when-some")) of
                                                        true -> 5;
                                                        false -> 0
                                                    end
                                                end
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
    end.

%% Pushes every compound element (and improper pair tail) of list spine `xs` onto `rem`, never treating spine tails
%% as form heads.
xa_ref_lam_push_spine(Xs, Rem) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Rem;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> Rem;
            false -> case al_pairp(al_car(Xs)) of
                true -> xa_ref_lam_push_spine(al_cdr(Xs), al_cons(al_car(Xs), Rem));
                false -> xa_ref_lam_push_spine(al_cdr(Xs), Rem)
            end
        end
    end.

%% True when some `lambda` or typed `let` / `bind` binder ANYWHERE in the unit carries an inline refinement
%% (`xa-ref-node-refined-p`). A unit whose top level declares no refined alias, struct, ADT or definition can still write
%% one there, and only this deeper worklist scan sees it; without it the pass never ran and the refinement was silently
%% dropped, or rejected as a malformed type. The worklist holds element forms only (`xa-ref-lam-push-spine`): every
%% element of a node is pushed on its own, never a list tail, which `(list quasiquote (lambda ...))` made read as a
%% quasiquote. Quoted data and vector literals are skipped and a `quasiquote` contributes only its holes' code
%% (`xa-ref-qq-code`); heads are classified without allocating (`xa-ref-lam-head-kind`).
xa_ref_lam_refined_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_ref_lam_refined_p(al_cdr(Stk));
            false -> X = al_car(Stk),
            Rem = al_cdr(Stk),
            Hk = xa_ref_lam_head_kind(al_car(X)),
            case ((Hk =:= 1) andalso (xa_ref_low(al_car(X)) =:= "quasiquote")) of
                true -> xa_ref_lam_refined_p(xa_append_fast(xa_ref_qq_code(X), Rem));
                false -> case ((Hk =:= 1) orelse (al_car(X) =:= '__xa_vec_lit')) of
                    true -> xa_ref_lam_refined_p(Rem);
                    false -> case al_truthy(xa_ref_node_refined_p(X, Hk)) of
                        true -> true;
                        false -> Rem1 = xa_ref_lam_push_spine(al_cdr(X), Rem),
                        xa_ref_lam_refined_p(
                            case al_pairp(al_car(X)) of
                                true -> al_cons(al_car(X), Rem1);
                                false -> Rem1
                            end
                        )
                    end
                end
            end
        end
    end.

%% True when one code node, its head classified by `xa-ref-lam-head-kind` as `hk`, carries an inline refinement the
%% desugaring reads: a `lambda` parameter or `->` return (over a parameter list `xa-ref-lam-form-p` accepts), or a
%% typed binder of a `let` / `let*` / `par-let` binding list or of a `bind` / `mv-let` variable list.
xa_ref_node_refined_p(X, Hk) ->
    case al_null(al_pairp(al_cdr(X))) of
        true -> nil;
        false -> case (Hk =:= 2) of
            true -> case al_pairp(al_cdr(al_cdr(X))) of
                true ->
                    case al_truthy(xa_ref_lam_plist_p(al_nth(1, X))) of
                        true ->
                            case xa_ref_lam_binders_need_p(al_nth(1, X)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_ref_ret_refined_p(al_cdr(al_cdr(X)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (Hk =:= 3) of
                true -> case al_pairp(al_cdr(al_cdr(X))) of
                    true ->
                        xa_ref_bnds_refined_p(al_nth(1, X));
                    false -> nil
                end;
                false -> case (Hk =:= 4) of
                    true -> case al_pairp(al_cdr(al_cdr(X))) of
                        true ->
                            case al_pairp(al_cdr(al_cdr(al_cdr(X)))) of
                                true ->
                                    xa_ref_binders_refined_p(al_nth(1, X));
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Hk =:= 5) of
                        true -> case al_pairp(al_cdr(al_cdr(X))) of
                            true ->
                                case al_pairp(al_nth(1, X)) of
                                    true ->
                                        case al_pairp(al_car(al_nth(1, X))) of
                                            true ->
                                                xa_ref_bnds_refined_p(al_nth(1, X));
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

%% True when a `let` binding list holds a typed binding `((name T) init)` whose `T` may spell a refinement.
xa_ref_bnds_refined_p(Bs) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> nil;
        false -> case (al_truthy(xa_ref_typed_bnd_p(al_car(Bs))) andalso
            al_truthy(xa_ref_ty_refined_p(al_nth(1, al_car(al_car(Bs)))))) of
            true -> true;
            false -> xa_ref_bnds_refined_p(al_cdr(Bs))
        end
    end.

%% Decides whether a unit uses any refinement syntax at all, so an ordinary program pays one top-level pass
%% and, only when that finds nothing, one read-only tree scan for inline `lambda` refinements.
xa_ref_needs_p(Forms) ->
    case al_null(xa_ref_needs_top_p(Forms)) of
        true -> xa_ref_lam_refined_p(Forms);
        false -> true
    end.

%% Rewrites all top-level declarations of the unit under the resolved refinement table.
xa_ref_rw_top(Forms, Rtab, Tnames, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case (al_null((is_list(F) andalso F =/= [])) orelse
                al_null(is_atom(al_car(F))) orelse
                al_null(al_pairp(al_cdr(F)))) of
                true -> xa_ref_rw_top(al_cdr(Forms), Rtab, Tnames, al_cons(F, Acc));
                false ->
                    Hn = xa_ref_low(al_car(F)),
                    case (Hn =:= "type") of
                        true -> xa_ref_rw_top(al_cdr(Forms), Rtab, Tnames, al_cons(xa_ref_rw_type_form(F, Tnames), Acc));
                        false -> case al_truthy(xa_str_in(Hn, "struct", "defstruct")) of
                            true -> xa_ref_rw_top(al_cdr(Forms), Rtab, Tnames, al_cons(xa_ref_rw_struct(F, Rtab, Tnames), Acc));
                            false -> case (Hn =:= "data") of
                                true -> xa_ref_rw_top(al_cdr(Forms), Rtab, Tnames, al_cons(xa_ref_rw_data(F, Rtab, Tnames), Acc));
                                false -> case (al_truthy(xa_ref_def_head_p(Hn)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                    true -> xa_ref_rw_top(al_cdr(Forms), Rtab, Tnames, al_cons(xa_ref_rw_def(F, Rtab, Tnames), Acc));
                                    false -> case (Hn =:= "impl") of
                                        true -> xa_ref_rw_top(
                                            al_cdr(Forms),
                                            Rtab,
                                            Tnames,
                                            al_cons(xa_ref_rw_members(F, Rtab, Tnames, xa_ref_scope_tps(F, nil), nil), Acc)
                                        );
                                        false -> case (Hn =:= "trait") of
                                            true -> xa_ref_rw_top(
                                                al_cdr(Forms),
                                                Rtab,
                                                Tnames,
                                                al_cons(xa_ref_rw_trait(F, Rtab, Tnames, xa_ref_scope_tps(F, nil)), Acc)
                                            );
                                            false -> xa_ref_rw_top(al_cdr(Forms), Rtab, Tnames, al_cons(F, Acc))
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Scans a worklist of element forms for a symbol naming a refined alias, skipping quoted data, vector literals, the
%% template part of a `quasiquote` (only its holes are code, `xa-ref-qq-code`) and the level's own binder, whose name may
%% legitimately coincide with a declared alias (`(type P (i64 p (>= p 1)))` folds both to `p`). Each element of a node
%% is pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
xa_ref_names_alias_loop(Stk, Rtab, Skip) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> X = al_car(Stk),
            Hs = xa_ref_low2(al_car(X)),
            case al_truthy(xa_str_in(Hs, "quote", "__xa_vec_lit")) of
                true -> xa_ref_names_alias_loop(al_cdr(Stk), Rtab, Skip);
                false -> case (Hs =:= "quasiquote") of
                    true -> xa_ref_names_alias_loop(xa_append_fast(xa_ref_qq_code(X), al_cdr(Stk)), Rtab, Skip);
                    false -> xa_ref_names_alias_loop(xa_tgx_push_elems(X, al_cdr(Stk)), Rtab, Skip)
                end
            end;
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                al_null((xa_ref_low(al_car(Stk)) =:= Skip)) andalso
                (not al_null(xa_sb_has_p(xa_ref_low(al_car(Stk)), Rtab)))) of
                true -> xa_ref_low(al_car(Stk));
                false -> xa_ref_names_alias_loop(al_cdr(Stk), Rtab, Skip)
            end
        end
    end.

%% Scans one resolved alias level by level, so each level's predicates are checked with that level's own
%% binder exempted; returns the offending alias name or nil.
xa_ref_self_hit_lvs(Lvs, Fset) ->
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> nil;
        false ->
            Hit = xa_ref_names_alias_loop(al_cdr(al_car(Lvs)), Fset, xa_ref_low(al_car(al_car(Lvs)))),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ref_self_hit_lvs(al_cdr(Lvs), Fset);
                false -> Hit
            end
    end.

%% Rejects a refinement predicate that names a refined alias or a record alias (`fset`, the unit's refined and plain
%% aliases plus `xa-ref-rec-alias-set`). Such a predicate is only meaningful as an annotation inside the predicate
%% itself (a `lambda` binder, say), and expanding it would re-enter the very alias being expanded, so it fails closed
%% instead of growing without bound: `(type Bad (i64 q (let (((r RecA) ...)) t)))` beside a record alias `RecA` naming
%% `Bad` overflowed alien-eval's stack under `--check-contracts`. `rtab` holds each alias's resolved levels.
xa_ref_chk_no_self(Names, Rtab, Fset) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Nm = al_car(Names),
            Lvs = xa_sb_get_val(Nm, Rtab),
            Hit = xa_ref_self_hit_lvs(Lvs, Fset),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ref_chk_no_self(al_cdr(Names), Rtab, Fset);
                false -> error(("Type error: refinement predicate of " ++ (Nm ++ (" may not name the refined type alias " ++ Hit))))
            end
    end.

%% True for a record alias declaration `(type Name (record ...))`, generic `(type (Name a) ...)` included.
xa_ref_rec_alias_form_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case (xa_ref_low2(al_car(F)) =:= "type") of
                        true ->
                            case al_truthy(xa_asm_proper_list_p(F)) of
                                true ->
                                    case (xa_list_len(F) =:= 3) of true -> xa_rec_type_p(al_nth(2, F)); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Lowercased name a `type` header declares, plain `Name` or generic `(Name a ...)`, or "" for any other shape.
xa_ref_type_form_name(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> xa_ref_low(Hdr);
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr)))) of
            true -> xa_ref_low(al_car(Hdr));
            false -> ""
        end
    end.

%% Lowercased names of the record aliases a unit sees, the names whose use expands a record's field contracts: every
%% `(type Name (record ...))`, generic or not, the record aliases `extra` imported from other units, and to a fixed
%% point every alias whose target is one of them (`(type Cfg2 Cfg)`). nil when there is none.
xa_ref_rec_alias_set(Forms, Extra) ->
    Seed = xa_str_list_to_avl(Extra, xa_ref_rec_alias_seed(Forms, nil)),
    case (Seed =:= nil orelse Seed =:= []) of
        true -> nil;
        false -> xa_ref_rec_alias_fix(Forms, Seed, 0)
    end.

%% The names of the record alias declarations among `forms` added to `acc`.
xa_ref_rec_alias_seed(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_ref_rec_alias_form_p(al_car(Forms))) of
            true -> xa_ref_rec_alias_seed(
                al_cdr(Forms),
                xa_avl_put(xa_ref_type_form_name(al_nth(1, al_car(Forms))), true, Acc)
            );
            false -> xa_ref_rec_alias_seed(al_cdr(Forms), Acc)
        end
    end.

%% Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes, one per chain link).
xa_ref_rec_alias_fix(Forms, Set, N) ->
    R = xa_ref_rec_alias_step(Forms, Set, 0),
    case ((al_cdr(R) =:= 0) orelse (N > 64)) of
        true -> al_car(R);
        false -> xa_ref_rec_alias_fix(Forms, al_car(R), (N + 1))
    end.

%% One pass of `xa-ref-rec-alias-fix` as `(set . added-count)`.
xa_ref_rec_alias_step(Forms, Set, Added) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Set, Added);
        false ->
            F = al_car(Forms),
            Nm = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (xa_ref_low2(al_car(F)) =:= "type") andalso
                al_truthy(xa_asm_proper_list_p(F)) andalso
                (xa_list_len(F) =:= 3) andalso
                is_atom(al_nth(2, F)) andalso
                (not al_null(al_nth(2, F))) andalso
                (not al_null(xa_sb_has_p(xa_ref_low(al_nth(2, F)), Set)))) of
                true -> xa_ref_type_form_name(al_nth(1, F));
                false -> ""
            end,
            case ((Nm =:= "") orelse (not al_null(xa_sb_has_p(Nm, Set)))) of
                true -> xa_ref_rec_alias_step(al_cdr(Forms), Set, Added);
                false -> xa_ref_rec_alias_step(al_cdr(Forms), xa_avl_put(Nm, true, Set), (Added + 1))
            end
    end.

%% Rejects a record alias whose field types reach the alias again (`(type L (record (:v i64) (:next :opt (? L))))`,
%% directly or through another record, container or plain alias), in declaration order, with the type-alias expander's
%% own message. The expander runs after this pass, so the record contracts expanded such an alias at its first use
%% without bound and the compiler died with a stack overflow; alien-eval reports the cycle at the declaration.
xa_ref_chk_rec_cycles(Forms, Ratab, Ctab, Tnames) ->
    case ((Forms =:= nil orelse Forms =:= []) orelse (Ratab =:= nil orelse Ratab =:= [])) of
        true -> true;
        false -> case (al_truthy(xa_ref_rec_alias_form_p(al_car(Forms))) andalso
            al_truthy(xa_ref_rec_cyc_walk(
                [al_nth(2, al_car(Forms))],
                xa_ref_type_form_name(al_nth(1, al_car(Forms))),
                nil,
                Ratab,
                Ctab,
                Tnames,
                0
            ))) of
            true -> error(("Type error: cyclic type alias " ++ xa_ref_type_form_name(al_nth(1, al_car(Forms)))));
            false -> xa_ref_chk_rec_cycles(al_cdr(Forms), Ratab, Ctab, Tnames)
        end
    end.

%% True when a type position on the worklist reaches the record alias `start`: through `(? ...)`, the field types of a
%% record (`xa-ref-rec-leaves`), the key and element types of a container (`xa-ref-ctr-elems`), the target of a record,
%% container or parameterized record alias, each alias followed once (`seen`, at most 4096 steps). Predicates are code,
%% never followed (`xa-ref-chk-rec-self` bans a record alias there).
xa_ref_rec_cyc_walk(Todo, Start, Seen, Ratab, Ctab, Tnames, N) ->
    case ((Todo =:= nil orelse Todo =:= []) orelse (N > 4096)) of
        true -> nil;
        false ->
            U = al_car(xa_ref_unwrap_opt(al_car(Todo), 0)),
            H = case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
                true -> xa_ref_low(U);
                false -> case ((is_list(U) andalso U =/= []) andalso
                    al_truthy(xa_asm_proper_list_p(U)) andalso
                    is_atom(al_car(U)) andalso
                    (not al_null(al_car(U))) andalso
                    al_null(xa_rec_type_p(U))) of
                    true -> xa_ref_low(al_car(U));
                    false -> nil
                end
            end,
            Rest = al_cdr(Todo),
            case ((not (H =:= nil orelse H =:= [])) andalso
                ((H =:= Start) orelse al_truthy(xa_ref_rec_chain_hit_p(H, Start, Ratab, 0)))) of
                true -> true;
                false -> case al_truthy(xa_rec_type_p(U)) of
                    true -> xa_ref_rec_cyc_walk(
                        xa_append_fast(xa_ref_rec_leaves([U], nil), Rest),
                        Start,
                        Seen,
                        Ratab,
                        Ctab,
                        Tnames,
                        (N + 1)
                    );
                    false -> case (not al_null(xa_ref_ctr_elems(U, Tnames))) of
                        true -> xa_ref_rec_cyc_walk(
                            xa_append_fast(xa_ref_ctr_elems(U, Tnames), Rest),
                            Start,
                            Seen,
                            Ratab,
                            Ctab,
                            Tnames,
                            (N + 1)
                        );
                        false -> case ((H =:= nil orelse H =:= []) orelse (not al_null(xa_sb_has_p(H, Seen)))) of
                            true -> xa_ref_rec_cyc_walk(Rest, Start, Seen, Ratab, Ctab, Tnames, (N + 1));
                            false -> Rt = xa_rec_refine_target(U, Ratab),
                            Ct = case is_atom(U) of
                                true -> xa_sb_get_val(H, Ctab);
                                false -> nil
                            end,
                            Nxt = case (not (Rt =:= nil orelse Rt =:= [])) of
                                true -> [Rt];
                                false -> case (not (Ct =:= nil orelse Ct =:= [])) of
                                    true -> [Ct];
                                    false -> nil
                                end
                            end,
                            xa_ref_rec_cyc_walk(
                                xa_append_fast(Nxt, Rest),
                                Start,
                                xa_avl_put(H, true, Seen),
                                Ratab,
                                Ctab,
                                Tnames,
                                (N + 1)
                            )
                        end
                    end
                end
            end
    end.

%% True when the plain alias chain from `nm` (`(type L2 L)`, at most 16 hops) passes through the alias `start`.
xa_ref_rec_chain_hit_p(Nm, Start, Ratab, N) ->
    E = xa_sb_get_val(Nm, Ratab),
    case ((N > 16) orelse (E =:= nil orelse E =:= []) orelse al_null(is_atom(E))) of
        true -> nil;
        false -> case (xa_ref_low(E) =:= Start) of
            true -> true;
            false -> xa_ref_rec_chain_hit_p(xa_ref_low(E), Start, Ratab, (N + 1))
        end
    end.

%% Rejects a record alias whose field spec predicates name a record alias (`rset`), itself included: each use expands
%% those specs, so `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` re-entered `L` and overflowed
%% alien-eval's stack under `--check-contracts`. A refined alias stays nameable there (`(let (((z Even) p)) t)` checks
%% `Even`), and a refined alias's predicate may name neither kind (`xa-ref-chk-no-self`), so no cycle runs through one.
%% The specs are read through container key and element types and nested records too (`xa-ref-spec-leaves`): `(:v (vec
%% (i64 p (let (((r L) ...)) t))))` slipped past, and `rset` carries every container alias that reaches a record alias.
xa_ref_chk_rec_self(Forms, Rset, Tn) ->
    case ((Forms =:= nil orelse Forms =:= []) orelse (Rset =:= nil orelse Rset =:= [])) of
        true -> true;
        false -> case al_truthy(xa_ref_rec_alias_form_p(al_car(Forms))) of
            true -> F = al_car(Forms),
            Hit = xa_ref_rec_self_hit(
                xa_ref_spec_leaves([al_nth(2, F)], Tn, nil),
                Rset,
                Tn,
                xa_ref_hdr_tpset(al_nth(1, F))
            ),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ref_chk_rec_self(al_cdr(Forms), Rset, Tn);
                false -> error(("Type error: refinement predicate of " ++ (xa_ref_type_form_name(al_nth(1, F)) ++ (" may not name the refined type alias " ++ Hit))))
            end;
            false -> xa_ref_chk_rec_self(al_cdr(Forms), Rset, Tn)
        end
    end.

%% First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
%% binder exempted (`xa-ref-names-alias-loop`), or nil.
xa_ref_rec_self_hit(Ts, Rset, Tn, Tps) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case (xa_ref_spec_kind(al_car(Ts), Tn, Tps) =:= 2) of
            true -> Hit = xa_ref_names_alias_loop(al_cdr(al_cdr(al_car(Ts))), Rset, xa_ref_low(al_nth(1, al_car(Ts)))),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ref_rec_self_hit(al_cdr(Ts), Rset, Tn, Tps);
                false -> Hit
            end;
            false -> xa_ref_rec_self_hit(al_cdr(Ts), Rset, Tn, Tps)
        end
    end.

%% Rewrites one `impl` member definition. Parameter refinements are desugared exactly as on a
%% top-level definition. A refined RETURN becomes a leading `ensures` instead of the `(T pred)` return slot:
%% the slot changes the member's declared return type, which both the trait/impl signature comparison and
%% the type-alias expander read verbatim (`-> Port` would turn into the type application `(Port pred)`),
%% while an `ensures` leaves the declared type byte-identical and reaches the same contract lowering. So
%% `(impl (HasPort Svc) (def get-port ((x Svc)) -> Port ...))` enforces `Port` under `--check-contracts`
%% exactly as the same definition does at top level. `ctps` holds the type parameters of the enclosing
%% parameterized impl, which a member's `(x a)` names as surely as its own generic header. Writes into refined
%% containers in the body get their element checks (`xa-ref-wr-body`).
xa_ref_rw_member_def(F, Rtab, Tnames, Ctps) ->
    Hdr = al_nth(1, F),
    Tps = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_nth(2, xa_parse_fn_hdr(Hdr, "Function error"));
        false -> nil
    end,
    Tpset = xa_str_list_to_avl(Tps, Ctps),
    Ctx = (xa_ref_low(al_car(F)) ++ (" " ++ al_str(xa_def_hdr_name(Hdr)))),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    _Hy = xa_ref_hy_chk_def(al_nth(2, F), Sig, Rtab, Tnames, Tpset, Ctx),
    Nps = xa_ref_rw_binders(al_nth(2, F), Rtab, Tnames, Tpset, Ctx, nil),
    Hasret = al_nth(0, Sig),
    Rawret = case al_truthy(Hasret) of
        true -> al_nth(1, Sig);
        false -> nil
    end,
    Isvals = case al_truthy(Hasret) of true -> xa_ref_values_ret_p(Rawret); false -> nil end,
    Vr = case al_truthy(Isvals) of
        true -> xa_ref_rw_values_slots(al_cdr(Rawret), 0, Rtab, Tnames, Tpset, Ctx, nil, nil);
        false -> nil
    end,
    Nr = case (al_truthy(Hasret) andalso (Isvals =:= nil orelse Isvals =:= [])) of
        true -> xa_ref_rw_ret(Rawret, Rtab, Tnames, Tpset, Ctx);
        false -> nil
    end,
    Refined = case al_truthy(Hasret) of
        true ->
            case (Isvals =:= nil orelse Isvals =:= []) of
                true ->
                    case al_null((Nr =:= Rawret)) of
                        true ->
                            case (is_list(Nr) andalso Nr =/= []) of
                                true ->
                                    case al_truthy(xa_asm_proper_list_p(Nr)) of true -> (xa_list_len(Nr) =:= 2); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Wbody = xa_ref_wr_body(al_nth(4, Sig), al_nth(2, F), Rtab, Tnames, Tpset, Ctx),
    Body = case (al_truthy(Isvals) andalso (not al_null(al_cdr(Vr)))) of
        true -> xa_append_fast(al_cdr(Vr), Wbody);
        false -> case al_truthy(Refined) of
            true -> al_cons([ensures, al_nth(1, Nr)], Wbody);
            false -> Wbody
        end
    end,
    Withcap = case al_truthy(al_nth(2, Sig)) of
        true -> al_cons(al_nth(3, Sig), Body);
        false -> Body
    end,
    Nret = case al_truthy(Isvals) of
        true -> al_car(Vr);
        false -> case al_truthy(Refined) of
            true -> al_car(Nr);
            false -> Rawret
        end
    end,
    Nrest = case al_truthy(Hasret) of
        true -> ['->' | al_cons(Nret, Withcap)];
        false -> Withcap
    end,
    [al_car(F) | [Hdr | al_cons(Nps, Nrest)]].

%% Rewrites the member definitions of an `impl` body, so an `impl` method carries the same synthesized contracts a
%% top-level definition does, parameters and return alike.
xa_ref_rw_members(F, Rtab, Tnames, Ctps, Acc) ->
    case (F =:= nil orelse F =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(F),
            xa_ref_rw_members(
                al_cdr(F),
                Rtab,
                Tnames,
                Ctps,
                al_cons(case ((is_list(M) andalso M =/= []) andalso
                    is_atom(al_car(M)) andalso
                    al_truthy(xa_ref_def_head_p(xa_ref_low(al_car(M)))) andalso
                    al_pairp(al_cdr(M)) andalso
                    al_pairp(al_cdr(al_cdr(M)))) of
                    true -> xa_ref_rw_member_def(M, Rtab, Tnames, Ctps);
                    false -> M
                end, Acc)
            )
    end.

%% Rewrites a `trait` for its lowering, which reads two-element `(x T)` parameters only: in a default `(def m ...)` and
%% a required `(m ((x T) ...) -> R ...)` method alike, each refined parameter keeps its base type and its refinement
%% becomes a `(requires pred)` clause, and a refined return its base type plus an `(ensures pred)` clause, ahead of the
%% method's own contracts. The lowering carries those clauses onto every impl of the method, overriding or inheriting,
%% and compares each impl signature with the base types: a required method kept its refinements in the signature (an
%% impl typed `i64` failed "must have type (i64 p (> p 0))", a refined alias `Even` was silently dropped), and a default
%% method's refined parameter became the three-element entry the trait parser rejects.
xa_ref_rw_trait(F, Rtab, Tnames, Ctps) ->
    [al_car(F) | al_cons(al_nth(1, F), xa_ref_rw_trait_ms(xa_ref_tail(2, F), Rtab, Tnames, Ctps, nil))].

%% Rewrites each member of a trait body (`xa-ref-rw-trait`); a `:super <spec>` clause and any other entry stay verbatim.
xa_ref_rw_trait_ms(Ms, Rtab, Tnames, Ctps, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> xa_rev_prepend(Acc, Ms);
        false -> case ((xa_ref_low2(al_car(Ms)) =:= ":super") andalso al_pairp(al_cdr(Ms))) of
            true -> xa_ref_rw_trait_ms(
                al_cdr(al_cdr(Ms)),
                Rtab,
                Tnames,
                Ctps,
                [al_nth(1, Ms) | al_cons(al_car(Ms), Acc)]
            );
            false -> case (al_pairp(al_car(Ms)) andalso
                is_atom(al_car(al_car(Ms))) andalso
                al_truthy(xa_ref_def_head_p(xa_ref_low(al_car(al_car(Ms))))) andalso
                al_pairp(al_cdr(al_car(Ms))) andalso
                al_pairp(al_cdr(al_cdr(al_car(Ms))))) of
                true -> xa_ref_rw_trait_ms(
                    al_cdr(Ms),
                    Rtab,
                    Tnames,
                    Ctps,
                    al_cons(xa_ref_rw_trait_def(al_car(Ms), Rtab, Tnames, Ctps), Acc)
                );
                false -> case al_truthy(xa_ref_req_method_p(al_car(Ms))) of
                    true -> xa_ref_rw_trait_ms(
                        al_cdr(Ms),
                        Rtab,
                        Tnames,
                        Ctps,
                        al_cons(xa_ref_rw_trait_sig(al_car(Ms), Rtab, Tnames, Ctps), Acc)
                    );
                    false -> xa_ref_rw_trait_ms(al_cdr(Ms), Rtab, Tnames, Ctps, al_cons(al_car(Ms), Acc))
                end
            end
        end
    end.

%% One default `(def m ((x T) ...) -> R [!cap] body ...)` of a trait with its refinements lowered into leading contract
%% clauses, which the trait parser reads as the method's own contracts (`xa-ref-rw-trait`).
xa_ref_rw_trait_def(F, Rtab, Tnames, Ctps) ->
    Hdr = al_nth(1, F),
    Tps = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_nth(2, xa_parse_fn_hdr(Hdr, "Function error"));
        false -> nil
    end,
    Tpset = xa_str_list_to_avl(Tps, Ctps),
    Ctx = (xa_ref_low(al_car(F)) ++ (" " ++ al_str(xa_def_hdr_name(Hdr)))),
    Sig = xa_split_defun_sig(xa_ref_tail(3, F)),
    _Hy = xa_ref_hy_chk_def(al_nth(2, F), Sig, Rtab, Tnames, Tpset, Ctx),
    Pr = xa_ref_trait_params(al_nth(2, F), Rtab, Tnames, Tpset, Ctx, nil, nil),
    Rr = case al_truthy(al_nth(0, Sig)) of
        true -> xa_ref_trait_ret(al_nth(1, Sig), Rtab, Tnames, Tpset, Ctx);
        false -> nil
    end,
    Body = xa_append_fast(al_cdr(Pr), xa_append_fast(al_cdr(Rr), al_nth(4, Sig))),
    Withcap = case al_truthy(al_nth(2, Sig)) of
        true -> al_cons(al_nth(3, Sig), Body);
        false -> Body
    end,
    Nrest = case al_truthy(al_nth(0, Sig)) of
        true ->
            ['->' | al_cons(case (Rr =:= nil orelse Rr =:= []) of
    true -> al_nth(1, Sig);
    false -> al_car(Rr)
end, Withcap)];
        false -> Withcap
    end,
    [al_car(F) | [Hdr | al_cons(al_car(Pr), Nrest)]].

%% One required `(m ((x T) ...) -> R [!cap] contract ...)` method of a trait with its refinements lowered into contract
%% clauses ahead of its own (`xa-ref-rw-trait`), after the hygiene check those clauses need: in every impl they are
%% carried onto, the trait's parameters are in scope of each `requires` and `result` too of each `ensures`.
xa_ref_rw_trait_sig(M, Rtab, Tnames, Ctps) ->
    Ctx = ("method " ++ xa_ref_low(al_car(M))),
    Sp = xa_ref_sig_parts(M),
    _Hy = xa_ref_hy_chk_def(al_nth(1, M), [true, al_nth(0, Sp)], Rtab, Tnames, Ctps, Ctx),
    Pr = xa_ref_trait_params(al_nth(1, M), Rtab, Tnames, Ctps, Ctx, nil, nil),
    Rr = xa_ref_trait_ret(al_nth(0, Sp), Rtab, Tnames, Ctps, Ctx),
    Ctrs = xa_append_fast(al_cdr(Pr), xa_append_fast(al_cdr(Rr), al_nth(3, Sp))),
    Tail = case al_truthy(al_nth(1, Sp)) of
        true -> al_cons(al_nth(2, Sp), Ctrs);
        false -> Ctrs
    end,
    [al_car(M) | [al_car(Pr) | [al_nth(2, M) | al_cons(case (Rr =:= nil orelse Rr =:= []) of
    true -> al_nth(0, Sp);
    false -> al_car(Rr)
end, Tail)]]].

%% The parameters of a trait method with every refined two-element `(x T)` entry at its base type, consed onto one
%% `(requires pred)` clause per refined entry in order; any other entry stays verbatim for the trait parser.
xa_ref_trait_params(Ps, Rtab, Tnames, Tpset, Ctx, Pacc, Racc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(xa_rev_prepend(Pacc, Ps), lists:reverse(Racc));
        false ->
            P = al_car(Ps),
            R = case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xa_asm_proper_list_p(P)) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P))) andalso
                al_pairp(al_cdr(P)) andalso
                al_null(al_cdr(al_cdr(P)))) of
                true -> xa_ref_type_pred(al_nth(1, P), al_car(P), Rtab, Tnames, Tpset, Ctx);
                false -> nil
            end,
            case (R =:= nil orelse R =:= []) of
                true -> xa_ref_trait_params(al_cdr(Ps), Rtab, Tnames, Tpset, Ctx, al_cons(P, Pacc), Racc);
                false ->
                    xa_ref_trait_params(
                        al_cdr(Ps),
                        Rtab,
                        Tnames,
                        Tpset,
                        Ctx,
                        al_cons([al_car(P), al_car(R)], Pacc),
                        al_cons([requires, al_cdr(R)], Racc)
                    )
            end
    end.

%% Base type and `(ensures pred)` clauses of a refined trait method return, exactly as `xa-ref-rw-ret` rewrites it (a
%% refined alias, an inline spec, a nullable `(? T)`, or a two-element `(Alias pred)` over a refined alias) and as
%% `xa-ref-rw-values-slots` rewrites each slot of a multi-value `(values T0 T1 ...)` return, or nil when it carries none:
%% a plain two-element `(T pred)` return stays in the signature, where the trait lowering compares it as written.
xa_ref_trait_ret(Rawret, Rtab, Tnames, Tpset, Ctx) ->
    case al_truthy(xa_ref_values_ret_p(Rawret)) of
        true ->
            Vr = xa_ref_rw_values_slots(al_cdr(Rawret), 0, Rtab, Tnames, Tpset, Ctx, nil, nil),
            case al_null(al_cdr(Vr)) of
                true -> nil;
                false -> Vr
            end;
        false ->
            Nr = xa_ref_rw_ret(Rawret, Rtab, Tnames, Tpset, Ctx),
            case (al_null((Nr =:= Rawret)) andalso
                (is_list(Nr) andalso Nr =/= []) andalso
                al_truthy(xa_asm_proper_list_p(Nr)) andalso
                (xa_list_len(Nr) =:= 2)) of
                true -> [al_car(Nr) | [[ensures, al_nth(1, Nr)]]];
                false -> nil
            end
    end.

%% Lowercased names of the unit's own REFINED `(type Name (Base b pred ...))` aliases, read from the RAW
%% forms. The desugaring rewrites each into a plain `(type Name Base)`, so the interface writer has no other
%% way to tell a published refined alias apart from a plain one.
xa_ref_refined_names(Forms) ->
    xa_ref_refined_names_loop(Forms, xa_ref_collect_tnames(Forms, nil), nil).

%% Worker of `xa-ref-refined-names` with the unit's declared type names resolved once.
xa_ref_refined_names_loop(Forms, Tnames, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (xa_ref_low(al_car(F)) =:= "type") andalso
                al_truthy(xa_asm_proper_list_p(F)) andalso
                (xa_list_len(F) =:= 3) andalso
                (xa_ref_spec_kind(al_nth(2, F), Tnames, xa_ref_hdr_tpset(al_nth(1, F))) =:= 2)) of
                true ->
                    xa_ref_refined_names_loop(
                        al_cdr(Forms),
                        Tnames,
                        al_cons(string:lowercase(al_nth(0, xa_parse_type_hdr(al_nth(1, F), "Type error"))), Acc)
                    );
                false -> xa_ref_refined_names_loop(al_cdr(Forms), Tnames, Acc)
            end
    end.

%% Desugars every refinement type alias, refined parameter, return and struct/ADT field of a unit into the
%% inline refinement slots the rest of the pipeline already lowers, before type-alias expansion and therefore
%% before contract lowering. Idempotent: a desugared unit declares no refined alias and is returned unchanged.
xa_ref_desugar(Forms) ->
    xa_ref_desugar_if(Forms, nil).

%% Lowers every refined `lambda` nested in an alias predicate once, up front, so each expansion carries the checks
%% the lambda pass gives any other lambda. The guards a refined `lambda` binder synthesizes are never walked again,
%% so such an inner refinement went unchecked at -O1 and reached the -O2 pre-checks as a malformed parameter.
xa_ref_lower_lams(Names, Src, Tnames, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xa_ref_lower_lams(
                al_cdr(Names),
                Src,
                Tnames,
                xa_avl_put(al_car(Names), xa_ref_lower_lvs(xa_sb_get_val(al_car(Names), Src), Tnames, nil), Acc)
            )
    end.

%% `xa-ref-lower-lams` over the `(binder . predicates)` levels of one resolved alias.
xa_ref_lower_lvs(Lvs, Tnames, Acc) ->
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_ref_lower_lvs(
                al_cdr(Lvs),
                Tnames,
                al_cons(al_cons(al_car(al_car(Lvs)), xa_ref_lam_eval(al_cdr(al_car(Lvs)), nil, Tnames, nil, nil, nil)), Acc)
            )
    end.

%% The record alias table with the field spec predicates of every record lowered up front, as `xa-ref-lower-lams` lowers
%% a refined alias's, a generic alias's under its own type parameters. The lambda pass synthesizes a `let`, `bind` or
%% `lambda` binder's record check from this table and never walks that check again, so `(let (((z Even) p)) t)` or a
%% refined `lambda` in a record alias's field spec waived `Even` on such a binder. The definition contracts read the
%% table as written: the lambda pass walks them afterwards. A record alias's predicates name no record alias and no
%% container alias that reaches one (`xa-ref-chk-rec-self`), so `rtab1`, the lowered refined aliases with the lowered
%% container alias table (`xa-ref-lower-ctab`), is all they need: lowered without the container table, a field spec's
%% `(let (((v Evens) ...)) t)` checked no element of `v`.
xa_ref_lower_ratab(Ks, Ratab, Rtab1, Tnames, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            E = xa_sb_get_val(al_car(Ks), Ratab),
            xa_ref_lower_ratab(
                al_cdr(Ks),
                Ratab,
                Rtab1,
                Tnames,
                xa_avl_put(
                    al_car(Ks),
                    case al_truthy(xa_rec_type_p(E)) of
                        true -> xa_ref_lower_rec(E, Rtab1, Tnames, nil);
                        false -> case (al_truthy(xa_rec_palias_p(E)) andalso al_truthy(xa_rec_type_p(al_nth(2, E)))) of
                            true -> [
                                al_nth(0, E),
                                al_nth(1, E),
                                xa_ref_lower_rec(al_nth(2, E), Rtab1, Tnames, xa_str_list_to_avl(al_nth(1, E), nil))
                            ];
                            false -> E
                        end
                    end,
                    Acc
                )
            )
    end.

%% A record or container type with every refinement spec among its field and element types, at any depth and under
%% `(? ...)`, lowered by the lambda pass under the spec's own scope; every other type is kept as it is (`xa-rec-strip-ref`
%% shape).
xa_ref_lower_rec(Typ, Rtab, Tnames, Tps) ->
    Uw = xa_ref_unwrap_opt(Typ, 0),
    xa_ref_rewrap_opt(xa_ref_lower_rec_core(al_car(Uw), Rtab, Tnames, Tps), al_cdr(Uw)).

%% `xa-ref-lower-rec` of a type with its `(? ...)` wrappers already peeled: a record's field types and a container's
%% type arguments are lowered in turn, so a spec inside `(:v (vec (i64 p (let (((z Even) p)) t))))` is lowered too
%% (left as written, a `let` or `lambda` binder typed with such a record alias waived `Even`).
xa_ref_lower_rec_core(Typ, Rtab, Tnames, Tps) ->
    case al_truthy(xa_rec_type_p(Typ)) of
        true -> al_cons(al_car(Typ), xa_ref_lower_rec_items(al_cdr(Typ), Rtab, Tnames, Tps, nil));
        false -> case (not al_null(xa_ref_ctr_parts(Typ, Tnames))) of
            true -> al_cons(al_car(Typ), xa_ref_lower_rec_list(al_cdr(Typ), Rtab, Tnames, Tps, nil));
            false -> case (xa_ref_spec_kind(Typ, Tnames, Tps) =:= 2) of
                true -> [al_car(Typ) | al_cons(al_nth(1, Typ), xa_ref_lam_eval(al_cdr(al_cdr(Typ)), Rtab, Tnames, Tps, nil, nil))];
                false -> Typ
            end
        end
    end.

%% `xa-ref-lower-rec` over each type argument of a container annotation (a length index is kept as it is).
xa_ref_lower_rec_list(Xs, Rtab, Tnames, Tps, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_rev_prepend(Acc, Xs);
        false ->
            xa_ref_lower_rec_list(
                al_cdr(Xs),
                Rtab,
                Tnames,
                Tps,
                al_cons(xa_ref_lower_rec(al_car(Xs), Rtab, Tnames, Tps), Acc)
            )
    end.

%% Lowers the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
xa_ref_lower_rec_items(Items, Rtab, Tnames, Tps, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> xa_rev_prepend(Acc, Items);
        false -> case al_truthy(xa_rec_sym_is_p(al_car(Items), "&open")) of
            true -> xa_rev_prepend(Acc, Items);
            false -> case (al_pairp(al_car(Items)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(Items))) andalso
                (xa_list_len(al_car(Items)) =:= 2)) of
                true -> xa_ref_lower_rec_items(
                    al_cdr(Items),
                    Rtab,
                    Tnames,
                    Tps,
                    al_cons([al_car(al_car(Items)), xa_ref_lower_rec(al_nth(1, al_car(Items)), Rtab, Tnames, Tps)], Acc)
                );
                false -> case (al_pairp(al_car(Items)) andalso
                    al_truthy(xa_asm_proper_list_p(al_car(Items))) andalso
                    (xa_list_len(al_car(Items)) =:= 3)) of
                    true -> xa_ref_lower_rec_items(
                        al_cdr(Items),
                        Rtab,
                        Tnames,
                        Tps,
                        al_cons([
                            al_car(al_car(Items)),
                            al_nth(1, al_car(Items)),
                            xa_ref_lower_rec(al_nth(2, al_car(Items)), Rtab, Tnames, Tps)
                        ], Acc)
                    );
                    false -> xa_ref_lower_rec_items(al_cdr(Items), Rtab, Tnames, Tps, al_cons(al_car(Items), Acc))
                end
            end
        end
    end.

%% Audits the field specs of every record alias declaration under the alias's own scope, as alien-eval walks its
%% declarations (`xae-t12-sc-push-decl`): each refined `let`, `bind` or `lambda` nested in them takes the hygiene and
%% type-parameter checks (`xa-ref-hy-walk`), so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0))) p)) t)))))`
%% fails at its declaration, as the same spec in a generic definition does, and not only where `(R (list i64))` expands
%% it. `tn` carries no record alias table, so a field naming another record alias is left to that alias's own audit.
xa_ref_chk_rec_decls(Forms, Rtab, Tn) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false -> case al_truthy(xa_ref_rec_alias_form_p(al_car(Forms))) of
            true -> _W = xa_ref_hy_walk(
                xa_ref_hy_push_spec(
                    al_nth(2, al_car(Forms)),
                    al_cons(nil, xa_ref_hdr_tpset(al_nth(1, al_car(Forms)))),
                    Tn,
                    nil
                ),
                Rtab,
                Tn
            ),
            xa_ref_chk_rec_decls(al_cdr(Forms), Rtab, Tn);
            false -> xa_ref_chk_rec_decls(al_cdr(Forms), Rtab, Tn)
        end
    end.

%% Rejects an exported refined alias whose predicate reaches a name its module keeps private. The predicate is
%% expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
%% over a `def-` helper `even-p` compiled yet left `geo/Even` unusable everywhere outside `geo`. An exported record or
%% container alias takes the same check over the field and element specs its uses expand (`xa-ref-chk-exported-recs`).
xa_ref_chk_exported(Forms, Names, Rtab, Tn) ->
    Pm = al_nth(1, xa_mod_find_privmeta(Forms, nil, nil, nil, nil)),
    case (Pm =:= nil orelse Pm =:= []) of
        true -> true;
        false ->
            case al_truthy(xa_ref_chk_exported_loop(Names, Rtab, Pm)) of
                true ->
                    xa_ref_chk_exported_recs(Forms, Rtab, Tn, Pm);
                false -> nil
            end
    end.

%% Worker of `xa-ref-chk-exported` over the unit's alias names; a top-level or private alias is exempt.
xa_ref_chk_exported_loop(Names, Rtab, Pm) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Nm = string:lowercase(al_car(Names)),
            Sl = xa_mod_last_slash(Nm, 0, -1),
            Hit = case ((Sl < 0) orelse (not al_null(xa_mod_priv_hit(Nm, Pm)))) of
                true -> nil;
                false -> xa_ref_priv_hit([xa_sb_get_val(al_car(Names), Rtab)], Pm)
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ref_chk_exported_loop(al_cdr(Names), Rtab, Pm);
                false -> xa_ref_exported_err(Nm, Hit)
            end
    end.

%% Raises the diagnostic for exported alias `nm` reaching the private `(name . module)` symbol `hit`.
xa_ref_exported_err(Nm, Hit) ->
    Pn = al_car(Hit),
    Psl = xa_mod_last_slash(Pn, 0, -1),
    Mem = case (Psl < 0) of
        true -> Pn;
        false -> al_sub(Pn, (Psl + 1), al_len(Pn))
    end,
    error(("Module error: exported refined type alias " ++ (Nm ++ (" calls private symbol " ++ (Mem ++ (" of module " ++ (al_cdr(Hit) ++ ("; export " ++ (Mem ++ " or keep the alias private"))))))))).

%% Rejects an exported record alias or container alias whose field or element specs reach a name its module keeps private
%% (`xa-ref-rec-reach`), as `xa-ref-chk-exported-loop` rejects a refined alias: every use outside the module expands
%% them, so `(type Cfg (record (:port (i64 p (pos-p p)))))` over a `def-` helper `pos-p` failed "symbol pos-p is not
%% exported" in every single-unit build while `--xao-cache` and alien-eval called the private helper from outside the
%% module, and an exported `(type Evens (vec PrivEven))` or `(:v (vec PrivEven))` field went unaudited.
xa_ref_chk_exported_recs(Forms, Rtab, Tn, Pm) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false -> case (al_truthy(xa_ref_rec_alias_form_p(al_car(Forms))) orelse
            al_truthy(xa_ref_ctr_alias_form_p(al_car(Forms), Rtab))) of
            true -> F = al_car(Forms),
            Nm = xa_ref_type_form_name(al_nth(1, F)),
            Hit = case ((xa_mod_last_slash(Nm, 0, -1) < 0) orelse (not al_null(xa_mod_priv_hit(Nm, Pm)))) of
                true -> nil;
                false ->
                    xa_ref_priv_hit(
                        xa_ref_rec_reach([al_nth(2, F)], nil, Rtab, Tn, xa_ref_hdr_tpset(al_nth(1, F)), nil, 0),
                        Pm
                    )
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ref_chk_exported_recs(al_cdr(Forms), Rtab, Tn, Pm);
                false -> xa_ref_exported_err(Nm, Hit)
            end;
            false -> xa_ref_chk_exported_recs(al_cdr(Forms), Rtab, Tn, Pm)
        end
    end.

%% True for a `(type Name T)` declaration of a container alias the table of `rtab` keeps (`xa-ref-collect-ctr-aliases`).
xa_ref_ctr_alias_form_p(F, Rtab) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case (xa_ref_low2(al_car(F)) =:= "type") of
                        true ->
                            case al_truthy(xa_asm_proper_list_p(F)) of
                                true ->
                                    ((xa_list_len(F) =:= 3) andalso
                                        is_atom(al_nth(1, F)) andalso
                                        (not al_null(al_nth(1, F))) andalso
                                        (not al_null(xa_sb_get_val(xa_ref_low(al_nth(1, F)), xa_sb_get_val(" ?ctralias", Rtab)))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% The code a record or container type's check expands, as a list of predicate trees: the predicates of each refinement
%% spec among its field, key and element types plus the levels of its refined alias base, the levels of each refined
%% alias field type, and those of every record alias (`xa-rec-refine-target`) and container alias a field or element
%% names, each alias expanded once (at most 512 steps); a container's key and element types are read in turn.
xa_ref_rec_reach(Todo, Seen, Rtab, Tn, Tps, Acc, N) ->
    case ((Todo =:= nil orelse Todo =:= []) orelse (N > 512)) of
        true -> Acc;
        false ->
            U = al_car(xa_ref_unwrap_opt(al_car(Todo), 0)),
            Rt = case al_truthy(xa_rec_type_p(U)) of
                true -> nil;
                false -> xa_rec_refine_target(U, xa_sb_get_val(" ?recalias", Rtab))
            end,
            Key = xa_ref_low2(
                case (is_list(U) andalso U =/= []) of
                    true -> al_car(U);
                    false -> U
                end
            ),
            Ct = case ((not (Rt =:= nil orelse Rt =:= [])) orelse
                al_null(is_atom(U)) orelse
                (not al_null(xa_sb_has_p(Key, Tps)))) of
                true -> nil;
                false -> xa_sb_get_val(Key, xa_sb_get_val(" ?ctralias", Rtab))
            end,
            case (al_truthy(xa_rec_type_p(U)) orelse (not al_null(xa_ref_ctr_elems(U, Tn)))) of
                true -> xa_ref_rec_reach(
                    xa_append_fast(xa_ref_type_kids(U, Tn), al_cdr(Todo)),
                    Seen,
                    Rtab,
                    Tn,
                    Tps,
                    Acc,
                    (N + 1)
                );
                false -> case (((not (Rt =:= nil orelse Rt =:= [])) orelse (not (Ct =:= nil orelse Ct =:= []))) andalso
                    (not al_null(xa_sb_has_p(Key, Seen)))) of
                    true -> xa_ref_rec_reach(al_cdr(Todo), Seen, Rtab, Tn, Tps, Acc, (N + 1));
                    false -> case (not (Rt =:= nil orelse Rt =:= [])) of
                        true -> xa_ref_rec_reach(
                            xa_append_fast(xa_ref_rec_leaves([Rt], nil), al_cdr(Todo)),
                            xa_avl_put(Key, true, Seen),
                            Rtab,
                            Tn,
                            Tps,
                            Acc,
                            (N + 1)
                        );
                        false -> case (not (Ct =:= nil orelse Ct =:= [])) of
                            true -> xa_ref_rec_reach(
                                al_cons(Ct, al_cdr(Todo)),
                                xa_avl_put(Key, true, Seen),
                                Rtab,
                                Tn,
                                Tps,
                                Acc,
                                (N + 1)
                            );
                            false -> case (xa_ref_spec_kind(U, Tn, Tps) =:= 2) of
                                true -> xa_ref_rec_reach(
                                    al_cdr(Todo),
                                    Seen,
                                    Rtab,
                                    Tn,
                                    Tps,
                                    [al_cdr(al_cdr(U)) | al_cons(xa_sb_get_val(Key, Rtab), Acc)],
                                    (N + 1)
                                );
                                false -> case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
                                    true -> xa_ref_rec_reach(al_cdr(Todo), Seen, Rtab, Tn, Tps, al_cons(xa_sb_get_val(Key, Rtab), Acc), (N + 1));
                                    false -> xa_ref_rec_reach(al_cdr(Todo), Seen, Rtab, Tn, Tps, Acc, (N + 1))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil.
xa_ref_priv_hit(Stk, Pm) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xa_ref_priv_hit([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], Pm);
                false -> case (is_atom(X) andalso
                    (not (X =:= nil orelse X =:= [])) andalso
                    (not al_null(xa_mod_priv_hit(xa_ref_low(X), Pm)))) of
                    true -> xa_mod_priv_hit(xa_ref_low(X), Pm);
                    false -> xa_ref_priv_hit(al_cdr(Stk), Pm)
                end
            end
    end.

%% `xa-ref-desugar` seeded with the sibling interface metas `ifm`, so an alias refined in another compilation unit
%% keeps its predicate here; a unit with foreign refinement marks always runs the pass, which also validates them.
%% Top-level forms are rewritten with the plain tables (`xa-ref-rw-top`); the lambda pass then reads the record aliases
%% with their field specs lowered and the record alias table in its type names (`xa-ref-build-tabs`), for the use-site
%% walk of those field specs (`xa-ref-hy-push-recal`).
xa_ref_desugar_if(Forms, Ifm) ->
    Ft = xa_ref_foreign_tabs(Ifm, nil, nil),
    case (al_null(al_car(Ft)) andalso al_null(al_cdr(Ft)) andalso al_null(xa_ref_needs_p(Forms))) of
        true -> Forms;
        false ->
            Bt = xa_ref_build_tabs(Forms, Ft, xa_ref_foreign_tnames(Ifm, nil)),
            Top = xa_ref_rw_top(Forms, al_nth(0, Bt), al_nth(1, Bt), nil),
            xa_mpat_ref_mark(
                xa_ref_ctr_add_helpers(xa_ref_rw_lams(Top, al_nth(2, Bt), al_nth(3, Bt), nil)),
                al_nth(0, Bt)
            )
    end.

%% True for the field-spec tail shapes `xa-mac-validate-fields` accepts: nothing, or exactly one refinement
%% predicate.
xa_ref_field_tail_ok_p(Tl) ->
    ((Tl =:= nil orelse Tl =:= []) orelse
        ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl)) andalso al_pairp(al_car(Tl)))).

%% Constructor parameter of one field spec, carrying the field invariant as an inline refinement so the
%% generated `make-<T>` gets a `requires` for every refined field.
xa_ref_mk_param(Sp) ->
    case al_null(((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp)))) of
        true -> xa_mac_field_name(Sp);
        false -> case al_null(xa_air_v_param_facts(Sp)) of
            true -> [al_car(Sp), al_nth(1, Sp)];
            false -> [al_car(Sp), al_nth(1, Sp), xa_air_v_param_facts(Sp)]
        end
    end.

%% Accessor return annotation of one field spec: a refined field returns `(T pred)`, which the contract lowering
%% turns into an `ensures` over `result`.
xa_ref_acc_ret(Sp) ->
    P = xa_air_v_param_facts(Sp),
    case (P =:= nil orelse P =:= []) of
        true -> al_nth(1, Sp);
        false -> [al_nth(1, Sp), xa_ref_bind_pred(P, al_car(Sp), result)]
    end.

%% Updater value parameter of one field spec: a refined field gives `<T>-with-<field>` a `requires` on the new
%% value under the updater's own binder name.
xa_ref_upd_param(Sp, Vsym) ->
    P = xa_air_v_param_facts(Sp),
    case (P =:= nil orelse P =:= []) of
        true -> [Vsym, al_nth(1, Sp)];
        false -> [Vsym, al_nth(1, Sp), xa_ref_bind_pred(P, al_car(Sp), Vsym)]
    end.

%% Declared type name inside a `"struct:<name>"` tag, the spelling the encapsulation diagnostic names.
xa_ref_type_nm(V) ->
    case (is_list(V) andalso (al_len(V) >= 7) andalso al_truthy(string_eq_at(V, 0, "struct:"))) of
        true -> al_sub(V, 7, al_len(V));
        false -> V
    end.

%% Rejects `vec-set` / `put` into a declared struct or ADT value, sealing the forgery hole that let a write
%% build a value of a declared type that its constructor would never produce. No caller is exempt: the
%% generated updater rebuilds the value through its constructor op instead of storing into it.
xa_ref_vecset_seal(Hn, Name) ->
    error(("Type error: " ++ (Hn ++ (" cannot mutate or forge struct/ADT value of type " ++ (Name ++ ("; use constructor or " ++ (Name ++ "-with-<field>"))))))).

%% Declared struct or ADT name of one closed-union member, or nil when the member names no declared type.
xa_ref_union_mem_nm(M, St0) ->
    Nm = case (is_list(M) andalso al_truthy(xa_ref_prefix_p(M, "struct:"))) of
        true -> al_sub(M, 7, al_len(M));
        false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "g") andalso is_list(al_nth(1, M))) of
            true -> al_nth(1, M);
            false -> nil
        end
    end,
    case ((Nm =:= nil orelse Nm =:= []) orelse al_null(xa_sb_get_val((" ?typmeta:" ++ Nm), St0))) of
        true -> nil;
        false -> Nm
    end.

%% Node budget of the write-seal type walk, so a pathological type code can never make the seal loop.
xa_ref_seal_lim() ->
    4096.

%% Direct children of a union-shaped type code: the member list of a closed union `("or" (m ...))`, both
%% sides of the two-sided join `("u" t1 t2)` that `pfold` and friends build, and the inner type of a
%% nullable `("?" t)`. Nil for every other type code, which the struct and ADT paths own.
xa_ref_union_parts(T0) ->
    case al_null((is_list(T0) andalso T0 =/= [])) of
        true -> nil;
        false -> case ((al_car(T0) =:= "or") andalso al_pairp(al_cdr(T0)) andalso al_pairp(al_nth(1, T0))) of
            true -> al_nth(1, T0);
            false -> case ((al_car(T0) =:= "u") andalso al_pairp(al_cdr(T0))) of
                true -> al_cdr(T0);
                false -> case ((al_car(T0) =:= "?") andalso al_pairp(al_cdr(T0))) of
                    true -> al_cdr(T0);
                    false -> nil
                end
            end
        end
    end.

%% Seals the first declared struct or ADT reachable through the union wrappers of a written type, opening
%% `("or" ...)`, `("u" t1 t2)` and `("?" ...)` as it goes. A worklist rather than recursion, so a union
%% nested inside a union (a `pfold` accumulator joined with an optional, say) is opened to the same depth.
xa_ref_vecset_seal_stk(Stk, Hn, St0, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case (N > xa_ref_seal_lim()) of
            true -> true;
            false -> M = al_car(Stk),
            Nm = xa_ref_union_mem_nm(M, St0),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_ref_vecset_seal_stk(xa_append_fast(xa_ref_union_parts(M), al_cdr(Stk)), Hn, St0, (N + 1));
                false -> xa_ref_vecset_seal(Hn, Nm)
            end
        end
    end.

%% Union entry point of the write seal; a non-union type is left to the struct and ADT paths.
xa_ref_vecset_or_seal(Hn, T0, St0) ->
    xa_ref_vecset_seal_stk(xa_ref_union_parts(T0), Hn, St0, 0).

%% Resolves one `!e` token of an alias body against the substitution map, returning the effect argument the
%% instantiation bound to it, or the token unchanged when the alias does not parameterize it.
xa_ta_sub_eff_tok(X, Submap) ->
    case al_null(is_atom(X)) of
        true -> X;
        false ->
            Hit = xa_avl_get(string:lowercase(al_str(X)), Submap),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> X;
                false -> al_cdr(Hit)
            end
    end.

%% Substitutes effect arguments into every item of an `(!c1 !e ...)` effect list, splicing a list-valued
%% argument in place and dropping `!pure` (the empty effect), which may not appear inside an effect list.
xa_ta_sub_eff_list(Xs, Submap, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            V = xa_ta_sub_eff_tok(al_car(Xs), Submap),
            case (V =:= nil orelse V =:= []) of
                true -> xa_ta_sub_eff_list(al_cdr(Xs), Submap, Acc);
                false -> case (is_atom(V) andalso (string:lowercase(al_str(V)) =:= "!pure")) of
                    true -> xa_ta_sub_eff_list(al_cdr(Xs), Submap, Acc);
                    false -> case ((is_list(V) andalso V =/= []) andalso al_truthy(xa_asm_proper_list_p(V))) of
                        true -> xa_ta_sub_eff_list(al_cdr(Xs), Submap, xa_rev_prepend(V, Acc));
                        false -> xa_ta_sub_eff_list(al_cdr(Xs), Submap, al_cons(V, Acc))
                    end
                end
            end
    end.

%% Substitutes the instantiated effect arguments into the `eff` slot of a `(fn (A ...) R eff)` inside a type
%% alias body, so `(type (Handler !e) (fn (i64) i64 !e))` expands to `(fn (i64) i64 !pure)` at `(Handler !pure)`
%% and to `(fn (i64) i64 !io)` at `(Handler !io)`. Without it the alias leaves an out-of-scope `!e` behind,
%% which both rejects legitimate parameters and silently casts an effectful callback to a pure one.
xa_ta_sub_eff(Eff, Submap) ->
    case (Submap =:= nil orelse Submap =:= []) of
        true -> Eff;
        false ->
            R = case is_atom(Eff) of
                true -> xa_ta_sub_eff_tok(Eff, Submap);
                false -> case ((is_list(Eff) andalso Eff =/= []) andalso al_truthy(xa_asm_proper_list_p(Eff))) of
                    true -> L = xa_ta_sub_eff_list(Eff, Submap, nil),
                    case (L =:= nil orelse L =:= []) of
                        true -> '!pure';
                        false -> L
                    end;
                    false -> Eff
                end
            end,
            case al_truthy(xa_fn_eff_syntax_p(R)) of
                true -> R;
                false -> error("Type error: a type alias effect parameter needs an effect argument")
            end
    end.

%% Fast pre-scan checking whether an expression tree contains any `__xa_contract_assert` or `__xa_contract_check`
%% marker. The worklist holds element forms only, so a list tail such as the `(quasiquote ...)` of
%% `(list quasiquote (let ...))` is never read as a form and skipped with the marker inside it.
xa_ref_has_assert_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_ref_has_assert_p(al_cdr(Stk));
            false -> X = al_car(Stk),
            Rem = al_cdr(Stk),
            Hd = al_car(X),
            case ((Hd =:= quote) orelse (Hd =:= quasiquote)) of
                true -> xa_ref_has_assert_p(Rem);
                false -> case ((Hd =:= '__xa_contract_assert') orelse (Hd =:= '__xa_contract_check')) of
                    true -> true;
                    false -> case (is_atom(Hd) andalso
                        (not (Hd =:= nil orelse Hd =:= [])) andalso
                        (xa_ref_lam_head_kind(Hd) =:= 1)) of
                        true -> xa_ref_has_assert_p(Rem);
                        false -> Rem1 = xa_ref_lam_push_spine(al_cdr(X), Rem),
                        xa_ref_has_assert_p(
                            case (is_list(Hd) andalso Hd =/= []) of
                                true -> al_cons(Hd, Rem1);
                                false -> Rem1
                            end
                        )
                    end
                end
            end
        end
    end.

%% Explicit-stack post-order walk lowering every `(__xa_contract_assert pred msg)` marker to an active
%% `(if pred nil (__xa_contract_fail msg))` check when `check-p` is non-nil, or erasing it to `nil` otherwise, and
%% every `__xa_contract_check` write-check marker through `xa-ref-lower-check`. `elem` marks an element form: only one
%% is a quoted datum or a marker, never a list tail.
xa_ref_lower_assert_ev(X, CheckP, Elem, Kstk) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> xa_ref_lower_assert_cont(X, CheckP, Kstk);
        false -> case (al_truthy(Elem) andalso
            is_atom(al_car(X)) andalso
            al_truthy(xa_str_in(xa_ref_low(al_car(X)), "quote", "quasiquote"))) of
            true -> xa_ref_lower_assert_cont(X, CheckP, Kstk);
            false -> xa_ref_lower_assert_ev(al_car(X), CheckP, true, al_cons([0, al_cdr(X), Elem], Kstk))
        end
    end.

%% Continuation machine of `xa-ref-lower-assert-ev`, rewriting completed `__xa_contract_assert` and
%% `__xa_contract_check` element nodes.
xa_ref_lower_assert_cont(Val, CheckP, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            case (al_car(Fr) =:= 0) of
                true -> xa_ref_lower_assert_ev(al_nth(1, Fr), CheckP, nil, al_cons([1, Val, al_nth(2, Fr)], Rem));
                false ->
                    Node = al_cons(al_nth(1, Fr), Val),
                    Out = case (al_truthy(al_nth(2, Fr)) andalso
                        is_atom(al_car(Node)) andalso
                        (al_str(al_car(Node)) =:= "__xa_contract_assert") andalso
                        al_pairp(al_cdr(Node)) andalso
                        al_pairp(al_cdr(al_cdr(Node)))) of
                        true -> case al_truthy(CheckP) of
                            true -> ['if', al_nth(1, Node), nil, ['__xa_contract_fail', al_nth(2, Node)]];
                            false -> nil
                        end;
                        false -> case (al_truthy(al_nth(2, Fr)) andalso
                            is_atom(al_car(Node)) andalso
                            (al_str(al_car(Node)) =:= "__xa_contract_check") andalso
                            al_truthy(xa_asm_proper_list_p(Node)) andalso
                            (xa_list_len(Node) =:= 5)) of
                            true -> xa_ref_lower_check(Node, CheckP);
                            false -> Node
                        end
                    end,
                    xa_ref_lower_assert_cont(Out, CheckP, Rem)
            end
    end.

%% Lowers one `(__xa_contract_check expr var pred msg)` write-check marker: under `--check-contracts` the value is
%% bound once to `var` and returned only when `pred` holds, otherwise the marker erases to `expr` itself.
xa_ref_lower_check(Node, CheckP) ->
    case al_truthy(CheckP) of
        true ->
            [
                'let',
                [[al_nth(2, Node), al_nth(1, Node)]],
                ['if', al_nth(3, Node), al_nth(2, Node), ['__xa_contract_fail', al_nth(4, Node)]]
            ];
        false -> al_nth(1, Node)
    end.

%% Entry point lowering `__xa_contract_assert` markers inside `x` only when the fast pre-scan finds one.
xa_ref_lower_asserts(X, CheckP) ->
    case al_truthy(xa_ref_has_assert_p([X])) of
        true -> xa_ref_lower_assert_ev(X, CheckP, true, nil);
        false -> X
    end.

%% `xa-ref-lower-asserts` over each expression of a contract clause list (`requires`, `ensures`, `decreases` and the
%% inline parameter and return refinements folded into them), in order. A refined typed `let` or `bind` inside a
%% contract, or inside an alias predicate a contract carries, leaves its marker there: lowering only the body spliced
%% the bare marker into every `--check-contracts` build ("Unbound variable: __xa_contract_assert").
xa_ref_lower_assert_list(Xs, CheckP, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_rev_prepend(Acc, Xs);
        false -> xa_ref_lower_assert_list(al_cdr(Xs), CheckP, al_cons(xa_ref_lower_asserts(al_car(Xs), CheckP), Acc))
    end.

%% Parses a decimal non-negative integer string `s` starting at `idx`, returning the integer value.
xa_parse_uint_str(S, Idx, Acc) ->
    case (Idx >= al_len(S)) of
        true -> Acc;
        false ->
            C = (char_code(al_sub(S, Idx, (Idx + 1))) - 48),
            case ((C >= 0) andalso (C =< 9)) of
                true -> xa_parse_uint_str(S, (Idx + 1), ((Acc * 10) + C));
                false -> Acc
            end
    end.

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

