% [Alien pure view (erlang) | 179 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_nt_err/1, xa_nt_head_name/1, xa_nt_head_p/2, xa_nt_head_any_p/1, xa_nt_import_aliases/2, xa_nt_any_top_p/1, xa_nt_any_p/1, xa_nt_desugar_forms/1, xa_nt_nested_roots/2, xa_nt_case_bodies/2, xa_nt_head_cand/1, xa_nt_chk_nested/2, xa_nt_ds_list/3, xa_nt_ds_body/3, xa_nt_valid_sym_p/1, xa_nt_valid_binder_p/1, xa_nt_valid_type_ident_p/1, xa_nt_numeric_text_p/1, xa_nt_valid_type_sym_p/1, xa_nt_chk_tparams/2, xa_nt_chk_hdr/1, xa_nt_chk_base/1, xa_nt_chk_field/1, xa_nt_len_slot/1, xa_nt_chk_len_expr/2, xa_nt_chk_no_len_param/2, xa_nt_hdr_tparams/2, xa_nt_desugar_form/1, xa_nt_decl_args/2, xa_nt_unit/2, xa_nt_nested_err/0, xa_nt_marker_p/1, xa_nt_strip_marker/1, xa_nt_carrier_spec/1, xa_nt_carrier_p/1, xa_nt_chk_carrier/1, xa_nt_meta/1, xa_nt_meta_tparams/2, xa_nt_meta_form_p/1, xa_nt_collect_metas/2, xa_nt_step_name/2, xa_nt_mentions_p/2, xa_nt_plain_tps/2, xa_nt_fmt_path/2, xa_nt_resolve_chain/3, xa_nt_resolve_chain_next/5, xa_nt_code_rk/1, xa_nt_affine_raw_p/1, xa_nt_seed_reps/2, xa_nt_names/2, xa_nt_collect_bases/2, xa_nt_collect_all/3, xa_nt_collect_bodies/2, xa_nt_unwrap_top/1, xa_nt_meta_forms/2, xa_nt_seed_typmeta/2, xa_nt_scan_seed/2, xa_nt_imported_names/2, xa_nt_drop_names/3, xa_nt_helper_seed/3, xa_nt_helper_names/2, xa_nt_defun_name/1, xa_nt_chk_helper_redefs/7, xa_nt_chk_helper_hits/2, xa_nt_helper_clash/2, xa_nt_genfn_count/2, xa_nt_rep/2, xa_nt_rep_test/3, xa_nt_raw_read/4, xa_nt_tpsyms/1, xa_nt_mk_fn/3, xa_nt_strip_nil/1, xa_nt_acc_fn/3, xa_nt_with_fn/3, xa_nt_pred_fn/3, xa_nt_expand_decl/3, xa_nt_code/2, xa_nt_code_of_raw/2, xa_nt_norm_code/2, xa_nt_code_p/1, xa_nt_code_name/1, xa_nt_code_cls/1, xa_nt_cast_head_p/1, xa_nt_cast_type/1, xa_nt_cast_code/3, xa_nt_fn_plain_tps/2, xa_nt_code_cls_of/1, xa_nt_member_cls/2, xa_nt_members/1, xa_nt_members_inner/1, xa_nt_overlap/4, xa_nt_cls_overlap_p/2, xa_nt_chk_pred_call/3, xa_nt_disp/1, xa_nt_pred_name/2, xa_nt_chk_pred_value/2, xa_nt_code_has_nt_p/1, xa_nt_list_has_nt_p/1, xa_nt_all_known_p/1, xa_nt_member_in_p/2, xa_nt_common_p/2, xa_nt_code_disp/1, xa_nt_disp_list/2, xa_nt_ident/1, xa_nt_known_p/1, xa_nt_chk_eq_call/3, xa_nt_eq_err/3, xa_nt_chk_case_mono/5, xa_nt_case_lit/2, xa_nt_lit_kind_elem/2, xa_nt_lit_kind/2, xa_nt_lit_kind_list/2, xa_nt_coll_op_p/1, xa_nt_chk_coll_call/3, xa_nt_eq_op_p/1, xa_nt_refined_name_p/3, xa_nt_refined_claims/3, xa_nt_gref_var/3, xa_nt_gref_push_g/6, xa_nt_gref_push_pol/3, xa_nt_gref_pol/4, xa_nt_gref_pos/3, xa_nt_gref_neg/3, xa_nt_gref_bare_name_p/1, xa_nt_gref_bare_p/2, xa_nt_gref_leaf/4, xa_nt_gref_hole/4, xa_nt_gref_step/5, xa_nt_gref_zip_g/6, xa_nt_gref_rec_pairs/4, xa_nt_gref_unknown_fields/2, xa_nt_gref_seq/1, xa_nt_gref_elems/4, xa_nt_gref_app_p/2, xa_nt_gref_seq_pairs/3, xa_nt_gref_to_each/3, xa_nt_gref_zip/3, xa_nt_gchk_refined/4, xa_nt_gchk_refined_in/4, xa_nt_gchk_refined_args/4, xa_nt_gchk_refined_unk/3, xa_nt_chk_sym_val/3, xa_nt_chk_mono_call/6, xa_nt_gmember_code/2, xa_nt_gcode/3, xa_nt_gcode_list/4, xa_nt_gchk_call/5, xa_nt_gchk_apply/4, xa_nt_gchk_refined_els/4, xa_nt_gchk_refined_all/4, xa_nt_geq_code/3, xa_nt_strip_struct_pfx/2, xa_nt_gcast_term/2, xa_nt_ntu_p/1, xa_nt_ntb_p/1, xa_nt_amp_of/1, xa_nt_rw_ref/4, xa_nt_bang_of/1, xa_nt_amp_base/1, xa_nt_head_ref/2, xa_nt_rw_type/2, xa_nt_rw_types/3, xa_nt_rw_params/3, xa_nt_rw_tail/2, xa_nt_rw_binds/3, xa_nt_typed_bind_p/1, xa_nt_rw_expr/2, xa_nt_rw_variants/3, xa_nt_rw_vfields/3, xa_nt_rw_list/3, xa_nt_rw_top_list/3, xa_nt_rw_top_variants/4, xa_nt_rw_forms/2, xa_nt_affine_acc_name/3, xa_nt_proj_step_p/3, xa_nt_proj_root/3, xa_nt_proj_call_p/3, xa_nt_unproj_args/4, xa_nt_mod_rw_prefixed/3]).

%% Raises a newtype declaration diagnostic with the exact `Macro expansion error:` prefix the old macro produced.
xa_nt_err(Msg) ->
    error(("Macro expansion error: newtype: " ++ Msg)).

%% Lowercased name of a form's head symbol, or nil when the form is not a symbol-headed list.
xa_nt_head_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> nil
    end.

%% True when `hn` spells the newtype declaration head in a scope whose `macros` aliases are `als`.
xa_nt_head_p(Hn, Als) ->
    case (Hn =:= nil orelse Hn =:= []) of
        true -> nil;
        false -> case (Hn =:= "newtype") of
            true -> true;
            false -> case (Hn =:= "macros/newtype") of
                true -> true;
                false -> case ((al_len(Hn) > 8) andalso al_truthy(string_eq_at(Hn, (al_len(Hn) - 8), "/newtype"))) of
                    true -> (not al_null(member(al_sub(Hn, 0, (al_len(Hn) - 8)), Als)));
                    false -> nil
                end
            end
        end
    end.

%% True when a head name could be a newtype declaration in any scope (the cheap fast-path test).
xa_nt_head_any_p(Hn) ->
    case (not (Hn =:= nil orelse Hn =:= [])) of
        true ->
            case (Hn =:= "newtype") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_len(Hn) > 8) of
                        true ->
                            string_eq_at(Hn, (al_len(Hn) - 8), "/newtype");
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% Aliases `m` that `(import macros :as m)` forms in one scope bind.
xa_nt_import_aliases(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Al = case ((xa_nt_head_name(F) =:= "import") andalso
                (xa_list_len(F) =:= 4) andalso
                is_atom(al_nth(1, F)) andalso
                (string:lowercase(al_str(al_nth(1, F))) =:= "macros") andalso
                is_atom(al_nth(2, F)) andalso
                (string:lowercase(al_str(al_nth(2, F))) =:= ":as") andalso
                is_atom(al_nth(3, F))) of
                true -> string:lowercase(al_str(al_nth(3, F)));
                false -> nil
            end,
            xa_nt_import_aliases(
                al_cdr(Forms),
                case (Al =:= nil orelse Al =:= []) of
                    true -> Acc;
                    false -> al_cons(Al, Acc)
                end
            )
    end.

%% True when some form of one scope's list is headed like a newtype declaration.
xa_nt_any_top_p(Forms) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_nt_head_any_p(xa_nt_head_cand(al_car(Forms)))) of
            true -> true;
            false -> xa_nt_any_top_p(al_cdr(Forms))
        end
    end.

%% True when some form of the list, or of a directly nested module body, is headed like a newtype declaration.
xa_nt_any_p(Forms) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_nt_head_any_p(xa_nt_head_cand(al_car(Forms)))) of
            true -> true;
            false -> case ((xa_nt_head_cand(al_car(Forms)) =:= "module") andalso
                al_pairp(al_cdr(al_car(Forms))) andalso
                al_truthy(xa_nt_any_top_p(al_cdr(al_cdr(al_car(Forms)))))) of
                true -> true;
                false -> xa_nt_any_p(al_cdr(Forms))
            end
        end
    end.

%% Desugars every newtype declaration at top level and in module bodies; returns `forms` itself when none occurs.
%% A declaration nested anywhere else raises message 9.
xa_nt_desugar_forms(Forms) ->
    _N = xa_nt_chk_nested(xa_nt_nested_roots(Forms, nil), nil),
    case al_null(xa_nt_any_p(Forms)) of
        true -> Forms;
        false -> xa_nt_ds_list(Forms, xa_nt_import_aliases(Forms, nil), nil)
    end.

%% Sub-forms of the declaration positions (top level and module bodies) that may not hold a newtype declaration.
xa_nt_nested_roots(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case ((xa_nt_head_cand(al_car(Forms)) =:= "module") andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_truthy(xa_asm_proper_list_p(al_car(Forms)))) of
            true -> xa_nt_nested_roots(xa_rev_prepend(al_cdr(al_cdr(al_car(Forms))), al_cdr(Forms)), Acc);
            false -> case al_truthy(xa_nt_head_any_p(xa_nt_head_cand(al_car(Forms)))) of
                true -> xa_nt_nested_roots(al_cdr(Forms), Acc);
                false -> case (al_pairp(al_car(Forms)) andalso al_truthy(xa_asm_proper_list_p(al_car(Forms)))) of
                    true -> xa_nt_nested_roots(al_cdr(Forms), xa_rev_prepend(al_cdr(al_car(Forms)), Acc));
                    false -> xa_nt_nested_roots(al_cdr(Forms), Acc)
                end
            end
        end
    end.

%% Pushes the bodies of `case` clauses (never their literal keys) onto `stk`.
xa_nt_case_bodies(Cls, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xa_asm_proper_list_p(al_car(Cls)))) of
            true -> xa_nt_case_bodies(al_cdr(Cls), xa_rev_prepend(al_cdr(al_car(Cls)), Stk));
            false -> xa_nt_case_bodies(al_cdr(Cls), Stk)
        end
    end.

%% Downcased head name of a symbol-headed form when its byte length could spell a head the declaration walks test
%% (`case`, `quote`, `module`, `newtype`, `quasiquote` or `<alias>/newtype`), else nil, so most forms skip the downcase.
xa_nt_head_cand(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
        true ->
            S = al_str(al_car(F)),
            N = al_len(S),
            case (((N >= 4) andalso (N =< 7)) orelse
                (N =:= 10) orelse
                ((N > 8) andalso (al_at(S, (N - 8)) =:= 47))) of
                true -> string:lowercase(S);
                false -> nil
            end;
        false -> nil
    end.

%% Raises message 9 on a `newtype`-headed form below declaration position (quoted data skipped), walking proper-list
%% tails `cur` with a stack of pending tails so a nested list costs one cons instead of one per element.
xa_nt_chk_nested(Cur, Stk) ->
    case (not (is_list(Cur) andalso Cur =/= [])) of
        true -> case (Stk =:= nil orelse Stk =:= []) of
            true -> true;
            false -> xa_nt_chk_nested(al_car(Stk), al_cdr(Stk))
        end;
        false -> case (not al_pairp(al_car(Cur))) of
            true -> xa_nt_chk_nested(al_cdr(Cur), Stk);
            false -> E = al_car(Cur),
            Hn = xa_nt_head_cand(E),
            Stk2 = case al_null(al_cdr(Cur)) of
                true -> Stk;
                false -> al_cons(al_cdr(Cur), Stk)
            end,
            case al_truthy(xa_str_in(Hn, "quote", "quasiquote")) of
                true -> xa_nt_chk_nested(al_cdr(Cur), Stk);
                false -> case ((Hn =:= "case") andalso al_pairp(al_cdr(E)) andalso al_truthy(xa_asm_proper_list_p(E))) of
                    true -> xa_nt_chk_nested(al_cons(al_nth(1, E), xa_nt_case_bodies(al_cdr(al_cdr(E)), nil)), Stk2);
                    false -> case (al_truthy(xa_nt_head_any_p(Hn)) andalso
                        al_pairp(al_cdr(E)) andalso
                        al_pairp(al_cdr(al_cdr(E)))) of
                        true -> xa_nt_nested_err();
                        false -> case al_truthy(xa_asm_proper_list_p(E)) of
                            true -> xa_nt_chk_nested(E, Stk2);
                            false -> xa_nt_chk_nested(al_cdr(Cur), Stk)
                        end
                    end
                end
            end
        end
    end.

%% Rewrites one scope's form list, recursing into directly nested module bodies.
xa_nt_ds_list(Forms, Als, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> xa_rev_prepend(Acc, Forms);
        false ->
            F = al_car(Forms),
            Hn = xa_nt_head_name(F),
            Nf = case al_truthy(xa_nt_head_p(Hn, Als)) of
                true -> xa_nt_desugar_form(F);
                false -> case ((Hn =:= "module") andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xa_nt_any_top_p(al_cdr(al_cdr(F))))) of
                    true -> [al_car(F) | al_cons(al_nth(1, F), xa_nt_ds_body(al_cdr(al_cdr(F)), xa_nt_import_aliases(al_cdr(al_cdr(F)), nil), nil))];
                    false -> F
                end
            end,
            xa_nt_ds_list(al_cdr(Forms), Als, al_cons(Nf, Acc))
    end.

%% Rewrites one module body's form list (modules do not nest).
xa_nt_ds_body(Forms, Als, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> xa_rev_prepend(Acc, Forms);
        false ->
            F = al_car(Forms),
            xa_nt_ds_body(
                al_cdr(Forms),
                Als,
                al_cons(case al_truthy(xa_nt_head_p(xa_nt_head_name(F), Als)) of
                    true -> xa_nt_desugar_form(F);
                    false -> F
                end, Acc)
            )
    end.

%% Old macro `valid-sym-p`: a non-nil symbol that is not a keyword, `!`-name, quote head or reserved prefix.
xa_nt_valid_sym_p(S) ->
    case (al_null(is_atom(S)) orelse (S =:= nil orelse S =:= []) orelse (S =:= true)) of
        true -> nil;
        false ->
            Low = string:lowercase(al_str(S)),
            N = al_len(Low),
            case (N =:= 0) of
                true -> nil;
                false -> case al_truthy(xa_str_in(Low, "nil", "t", "&rest", "quote", "quasiquote", "unquote", "unquote-splicing")) of
                    true -> nil;
                    false -> case (al_at(Low, 0) =:= 58) of
                        true -> nil;
                        false -> case (al_at(Low, 0) =:= 33) of
                            true -> nil;
                            false -> case al_truthy(string_eq_at(Low, 0, "__xa_")) of
                                true -> nil;
                                false -> case al_truthy(string_eq_at(Low, 0, "__xam_")) of
                                    true -> nil;
                                    false -> case al_truthy(string_eq_at(Low, 0, "xa-std-")) of
                                        true -> nil;
                                        false -> true
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Old macro `valid-binder-p`: a valid symbol with no module qualifier.
xa_nt_valid_binder_p(S) ->
    case al_truthy(xa_nt_valid_sym_p(S)) of
        true ->
            (string_find(al_str(S), "/", 0) < 0);
        false -> nil
    end.

%% Old macro `valid-type-ident-p`: a binder that is a bar-quoted name or not a builtin type or form name.
xa_nt_valid_type_ident_p(S) ->
    case al_truthy(xa_nt_valid_binder_p(S)) of
        true ->
            begin
                Low = string:lowercase(al_str(S)),
                ((string_find(Low, "|", 0) >= 0) orelse
                    (string_find(
                        "|any|t|nil|_|?|or|tuple|future|i64|int|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|data|type|module|import|",
                        ("|" ++ (Low ++ "|")),
                        0
                    ) < 0))
            end;
        false -> nil
    end.

%% True when `s` (text after a `!`) reads back as a number literal rather than a symbol.
xa_nt_numeric_text_p(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case ((al_at(S, 0) >= 48) andalso (al_at(S, 0) =< 57)) of
            true -> true;
            false -> case ((N > 1) andalso
                ((al_at(S, 0) =:= 43) orelse (al_at(S, 0) =:= 45) orelse (al_at(S, 0) =:= 46)) andalso
                (al_at(S, 1) >= 48) andalso
                (al_at(S, 1) =< 57)) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Old macro `valid-type-sym-p`: base symbols including qualified types and `!`-prefixed linear types, never `_`.
xa_nt_valid_type_sym_p(S) ->
    case is_atom(S) of
        true ->
            case (not (S =:= nil orelse S =:= [])) of
                true ->
                    begin
                        Low = string:lowercase(al_str(S)),
                        N = al_len(Low),
                        case (N > 0) of
                            true ->
                                case (not (Low =:= "_")) of
                                    true ->
                                        case (not (al_at(Low, 0) =:= 47)) of
                                            true ->
                                                case (not (al_at(Low, (N - 1)) =:= 47)) of
                                                    true ->
                                                        case (al_at(Low, 0) =:= 33) of
                                                            true ->
                                                                Base = al_sub(Low, 1, N),
                                                                case (N > 1) of
                                                                    true ->
                                                                        case (not (Base =:= "_")) of
                                                                            true ->
                                                                                case (not (al_at(Base, 0) =:= 47)) of
                                                                                    true ->
                                                                                        case al_null(xa_nt_numeric_text_p(Base)) of
                                                                                            true ->
                                                                                                xa_nt_valid_sym_p(al_sym(Base));
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> xa_nt_valid_sym_p(S)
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
            end;
        false -> nil
    end.

%% Validates header parameters: type identifiers or `!e` effect parameters, unique case-insensitively.
xa_nt_chk_tparams(Ps, Seen) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            Tp = al_car(Ps),
            En = xa_eff_token_name(Tp),
            Low = case is_list(En) of
                true -> ("!" ++ En);
                false -> case al_truthy(xa_nt_valid_type_ident_p(Tp)) of
                    true -> string:lowercase(al_str(Tp));
                    false -> xa_nt_err(("invalid type parameter " ++ format_sexp(Tp)))
                end
            end,
            case al_truthy(member(Low, Seen)) of
                true -> xa_nt_err(("duplicate type parameter " ++ format_sexp(Tp)));
                false -> xa_nt_chk_tparams(al_cdr(Ps), al_cons(Low, Seen))
            end
    end.

%% Validates a header as a type identifier or `(Name tp ...)` with at least one unique parameter.
xa_nt_chk_hdr(Hdr) ->
    case is_atom(Hdr) of
        true -> case al_truthy(xa_nt_valid_type_ident_p(Hdr)) of
            true -> true;
            false -> xa_nt_err(("invalid type name " ++ format_sexp(Hdr)))
        end;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xa_asm_proper_list_p(Hdr)) andalso
            al_truthy(xa_nt_valid_type_ident_p(al_car(Hdr)))) of
            true -> case al_pairp(al_cdr(Hdr)) of
                true -> xa_nt_chk_tparams(al_cdr(Hdr), [string:lowercase(al_str(al_car(Hdr)))]);
                false -> xa_nt_err(("generic type header expects at least 1 type parameter " ++ format_sexp(Hdr)))
            end;
            false -> xa_nt_err(("invalid type header " ++ format_sexp(Hdr)))
        end
    end.

%% Validates a base type with the old macro's rule: a valid type symbol or a proper application of one.
xa_nt_chk_base(Base) ->
    case (al_truthy(xa_nt_valid_type_sym_p(Base)) orelse
        ((is_list(Base) andalso Base =/= []) andalso
            al_truthy(xa_asm_proper_list_p(Base)) andalso
            al_truthy(xa_nt_valid_type_sym_p(al_car(Base))) andalso
            al_pairp(al_cdr(Base)))) of
        true -> true;
        false -> xa_nt_err(("invalid base type " ++ format_sexp(Base)))
    end.

%% The field name: `val` by default, else one binder other than `p` and `_`.
xa_nt_chk_field(Rest) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> val;
        false -> case ((is_list(Rest) andalso Rest =/= []) andalso al_null(al_cdr(Rest))) of
            true -> F = al_car(Rest),
            case (al_truthy(xa_nt_valid_binder_p(F)) andalso
                (not (al_str(F) =:= "_")) andalso
                (not (string:lowercase(al_str(F)) =:= "p"))) of
                true -> F;
                false -> xa_nt_err(("invalid field name " ++ format_sexp(F)))
            end;
            false -> xa_nt_err("expected (newtype Name BaseType [field-name])")
        end
    end.

%% Length slot expression of a vector type application (`(vec T N)`, `(vector T N)` or a packed `(f64-vec N)`), else nil.
xa_nt_len_slot(T0) ->
    Hn0 = xa_nt_head_name(T0),
    Hn = case (is_list(Hn0) andalso (al_len(Hn0) > 1) andalso (al_at(Hn0, 0) =:= 33)) of
        true -> al_sub(Hn0, 1, al_len(Hn0));
        false -> Hn0
    end,
    case (Hn =:= nil orelse Hn =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_str_in(Hn, "vec", "vector")) andalso (xa_list_len(T0) =:= 3)) of
            true -> al_nth(2, T0);
            false -> case (al_truthy(xa_str_in(Hn, "f64-vec", "i64-vec", "f32-vec", "i32-vec", "u8-vec")) andalso
                (xa_list_len(T0) =:= 2)) of
                true -> al_nth(1, T0);
                false -> nil
            end
        end
    end.

%% Explicit-stack walk rejecting any symbol inside a vector length expression that names a header parameter (message 17).
xa_nt_chk_len_expr(Stk, Tps) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            E = al_car(Stk),
            case (is_atom(E) andalso
                (not (E =:= nil orelse E =:= [])) andalso
                al_truthy(member(string:lowercase(al_str(E)), Tps))) of
                true -> xa_nt_err(("length parameter " ++ (format_sexp(E) ++ " is not supported in a newtype header")));
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xa_nt_chk_len_expr([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))], Tps);
                    false -> xa_nt_chk_len_expr(al_cdr(Stk), Tps)
                end
            end
    end.

%% Explicit-stack walk rejecting a header parameter used as a vector length anywhere in the base (message 17).
xa_nt_chk_no_len_param(Stk, Tps) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            T0 = al_car(Stk),
            Ls = xa_nt_len_slot(T0),
            _L = case (Ls =:= nil orelse Ls =:= []) of
                true -> true;
                false -> xa_nt_chk_len_expr([Ls], Tps)
            end,
            case ((is_list(T0) andalso T0 =/= []) andalso al_truthy(xa_asm_proper_list_p(T0))) of
                true -> xa_nt_chk_no_len_param(xa_rev_prepend(T0, al_cdr(Stk)), Tps);
                false -> xa_nt_chk_no_len_param(al_cdr(Stk), Tps)
            end
    end.

%% Lowercased names of a header's plain type parameters.
xa_nt_hdr_tparams(Hdr, Acc) ->
    case al_null((is_list(Hdr) andalso Hdr =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Hdr)) andalso al_null(xa_eff_token_name(al_car(Hdr)))) of
            true -> xa_nt_hdr_tparams(al_cdr(Hdr), al_cons(string:lowercase(al_str(al_car(Hdr))), Acc));
            false -> xa_nt_hdr_tparams(al_cdr(Hdr), Acc)
        end
    end.

%% Validates one declaration and returns its carrier `(struct Hdr (field (__xa_ntbase Base)))`.
xa_nt_desugar_form(F) ->
    case al_null(case al_truthy(xa_asm_proper_list_p(F)) of
        true ->
            (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F))));
        false -> nil
    end) of
        true -> xa_nt_err("expected (newtype Name BaseType [field-name])");
        false -> Hdr = al_nth(1, F),
        Base = al_nth(2, F),
        _H = xa_nt_chk_hdr(Hdr),
        _B = xa_nt_chk_base(Base),
        Field = xa_nt_chk_field(al_cdr(al_cdr(al_cdr(F)))),
        _L = case (is_list(Hdr) andalso Hdr =/= []) of
            true -> xa_nt_chk_no_len_param([Base], xa_nt_hdr_tparams(al_cdr(Hdr), nil));
            false -> true
        end,
        [struct, Hdr, [Field, ['__xa_ntbase', Base]]]
    end.

%% Declaration arguments the internal-symbol checks read: a carrier's marker is removed, since a carrier is exactly
%% the desugared `newtype` it came from (writing it by hand declares the same newtype).
xa_nt_decl_args(Hn, Args) ->
    case (al_truthy(xa_str_in(Hn, "struct", "defstruct")) andalso
        al_truthy(xa_nt_carrier_p(al_cons(struct, Args)))) of
        true ->
            Sp = al_nth(1, Args),
            [al_car(Args), [al_car(Sp) | al_cons(al_nth(1, al_nth(1, Sp)), al_cdr(al_cdr(Sp)))]];
        false -> Args
    end.

%% A unit's `(forms . privmap)` for the XAO compile paths (`.xme` privacy restored first), newtypes desugared.
xa_nt_unit(Forms0, XmeP) ->
    U = case al_truthy(XmeP) of
        true -> xa_mod_xao_privmeta(Forms0);
        false -> [Forms0]
    end,
    al_cons(xa_nt_desugar_forms(al_car(U)), al_cdr(U)).

%% Raises message 9 for a newtype declaration reached in expression position.
xa_nt_nested_err() ->
    xa_nt_err("a newtype declaration is only allowed at top level or directly inside a module").

%% True when a field type is the carrier marker `(__xa_ntbase Base)`.
xa_nt_marker_p(T0) ->
    ((is_list(T0) andalso T0 =/= []) andalso
        is_atom(al_car(T0)) andalso
        (al_str(al_car(T0)) =:= "__xa_ntbase") andalso
        al_pairp(al_cdr(T0)) andalso
        al_null(al_cdr(al_cdr(T0)))).

%% A field type with the carrier marker removed (`(__xa_ntbase B)` -> `B`).
xa_nt_strip_marker(T0) ->
    case al_truthy(xa_nt_marker_p(T0)) of
        true -> al_nth(1, T0);
        false -> T0
    end.

%% The single field spec of a carrier struct form, or nil when the form is not a newtype carrier.
xa_nt_carrier_spec(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_truthy(xa_str_in(al_str(al_car(F)), "struct", "defstruct")) andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_null(al_cdr(al_cdr(al_cdr(F))))) of
        true ->
            Sp = al_nth(2, F),
            case ((is_list(Sp) andalso Sp =/= []) andalso
                is_atom(al_car(Sp)) andalso
                al_pairp(al_cdr(Sp)) andalso
                al_truthy(xa_nt_marker_p(al_nth(1, Sp)))) of
                true -> Sp;
                false -> nil
            end;
        false -> nil
    end.

%% True when a top-level form is a newtype carrier struct.
xa_nt_carrier_p(F) ->
    (not al_null(xa_nt_carrier_spec(F))).

%% Validates a carrier's base and field name like the declaration it stands for (its header may be
%% module-qualified by now); returns it.
xa_nt_chk_carrier(F) ->
    Sp = xa_nt_carrier_spec(F),
    _B = xa_nt_chk_base(al_nth(1, al_nth(1, Sp))),
    _F = xa_nt_chk_field([al_car(Sp)]),
    F.

%% The canonical seven-element record `(__xa_newtype_meta name ntparams tparams base field preds)` of a carrier.
xa_nt_meta(F) ->
    Hdr = al_nth(1, F),
    Sp = xa_nt_carrier_spec(F),
    Nstr = string:lowercase(al_str(case (is_list(Hdr) andalso Hdr =/= []) of
    true -> al_car(Hdr);
    false -> Hdr
end)),
    Tps = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> xa_nt_meta_tparams(al_cdr(Hdr), nil);
        false -> nil
    end,
    Pred = case al_pairp(al_cdr(al_cdr(Sp))) of
        true -> [al_nth(2, Sp)];
        false -> nil
    end,
    [
        '__xa_newtype_meta',
        Nstr,
        xa_list_len(Tps),
        Tps,
        al_nth(1, al_nth(1, Sp)),
        string:lowercase(al_str(al_car(Sp))),
        Pred
    ].

%% Lowercased parameter names of a header, effect parameters spelled with their `!`.
xa_nt_meta_tparams(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            En = xa_eff_token_name(al_car(Ps)),
            xa_nt_meta_tparams(
                al_cdr(Ps),
                al_cons(case is_list(En) of
                    true -> ("!" ++ En);
                    false -> string:lowercase(al_str(al_car(Ps)))
                end, Acc)
            )
    end.

%% True when a form is a well-shaped seven-element newtype record.
xa_nt_meta_form_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (al_str(al_car(F)) =:= "__xa_newtype_meta") andalso
        (xa_list_len(F) =:= 7) andalso
        is_list(al_nth(1, F)) andalso
        is_number(al_nth(2, F))).

%% Records every carrier and imported newtype record of `forms` under ` ?ntmeta:<n>` (the record tail).
xa_nt_collect_metas(Forms, Tbl) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Tbl;
        false ->
            F = al_car(Forms),
            M = case al_truthy(xa_nt_carrier_p(F)) of
                true -> xa_nt_meta(xa_nt_chk_carrier(F));
                false -> case al_truthy(xa_nt_meta_form_p(F)) of
                    true -> F;
                    false -> nil
                end
            end,
            xa_nt_collect_metas(
                al_cdr(Forms),
                case (M =:= nil orelse M =:= []) of
                    true -> Tbl;
                    false -> xa_sb_put((" ?ntmeta:" ++ al_nth(1, M)), al_cdr(M), Tbl)
                end
            )
    end.

%% Newtype name an erased-base walk steps into from type `t0`, or nil when `t0` names no newtype.
xa_nt_step_name(T0, Tbl) ->
    S = case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
        true -> string:lowercase(al_str(T0));
        false -> case ((is_list(T0) andalso T0 =/= []) andalso is_atom(al_car(T0)) andalso (not al_null(al_car(T0)))) of
            true -> string:lowercase(al_str(al_car(T0)));
            false -> nil
        end
    end,
    case (is_list(S) andalso (not al_null(xa_sb_get_val((" ?ntmeta:" ++ S), Tbl)))) of
        true -> S;
        false -> nil
    end.

%% True when raw type `t0` mentions one of the header parameter names `tps`.
xa_nt_mentions_p(Stk, Tps) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Stk)) andalso
            (not al_null(al_car(Stk))) andalso
            al_truthy(member(string:lowercase(al_str(al_car(Stk))), Tps))) of
            true -> true;
            false -> case (al_pairp(al_car(Stk)) andalso al_truthy(xa_asm_proper_list_p(al_car(Stk)))) of
                true -> xa_nt_mentions_p(xa_rev_prepend(al_car(Stk), al_cdr(Stk)), Tps);
                false -> xa_nt_mentions_p(al_cdr(Stk), Tps)
            end
        end
    end.

%% Plain (non-effect) parameter names of a newtype record.
xa_nt_plain_tps(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(al_car(Tps)) andalso (al_len(al_car(Tps)) > 0) andalso (al_at(al_car(Tps), 0) =:= 33)) of
            true -> xa_nt_plain_tps(al_cdr(Tps), Acc);
            false -> xa_nt_plain_tps(al_cdr(Tps), al_cons(al_car(Tps), Acc))
        end
    end.

%% Formats a cycle path `a -> b -> ... -> a` for message 16.
xa_nt_fmt_path(Path, Acc) ->
    case (Path =:= nil orelse Path =:= []) of
        true -> Acc;
        false ->
            xa_nt_fmt_path(
                al_cdr(Path),
                case (Acc =:= "") of
                    true -> al_car(Path);
                    false -> (al_car(Path) ++ (" -> " ++ Acc))
                end
            )
    end.

%% Follows a newtype chain from `n` to its erased raw base, rejecting cycles; a base naming a parameter is `any`.
xa_nt_resolve_chain(N, Tbl, Seen) ->
    case al_truthy(member(N, Seen)) of
        true -> xa_nt_err(("cyclic newtype definition " ++ xa_nt_fmt_path(al_cons(N, Seen), "")));
        false ->
            M = xa_sb_get_val((" ?ntmeta:" ++ N), Tbl),
            Tps = al_nth(2, M),
            Base = al_nth(3, M),
            Nx = xa_nt_step_name(Base, Tbl),
            case (not (Nx =:= nil orelse Nx =:= [])) of
                true -> xa_nt_resolve_chain_next(Nx, Base, Tps, Tbl, al_cons(N, Seen));
                false -> case al_truthy(xa_nt_affine_raw_p(Base)) of
                    true -> Base;
                    false -> case ((not (Tps =:= nil orelse Tps =:= [])) andalso
                        al_truthy(xa_nt_mentions_p([Base], xa_nt_plain_tps(Tps, nil)))) of
                        true -> any;
                        false -> Base
                    end
                end
            end
    end.

%% Chain step of `xa-nt-resolve-chain`: the next newtype's erased base (cycles detected first); a step through a
%% parameter-mentioning application of a non-affine newtype erases to `any`.
xa_nt_resolve_chain_next(Nx, Base, Tps, Tbl, Seen) ->
    R = xa_nt_resolve_chain(Nx, Tbl, Seen),
    case (al_truthy(xa_nt_affine_raw_p(R)) orelse
        (Tps =:= nil orelse Tps =:= []) orelse
        al_null(xa_nt_mentions_p([Base], xa_nt_plain_tps(Tps, nil)))) of
        true -> R;
        false -> any
    end.

%% Representation class of an erased raw base: `"f"` for `f64`, `"i"` for `i64`, else `"o"`.
xa_nt_code_rk(Raw) ->
    S = case (is_atom(Raw) andalso (not (Raw =:= nil orelse Raw =:= []))) of
        true -> string:lowercase(al_str(Raw));
        false -> ""
    end,
    case al_truthy(xa_str_in(S, "f64", "float")) of
        true -> "f";
        false -> case al_truthy(xa_str_in(S, "i64", "fixnum")) of
            true -> "i";
            false -> "o"
        end
    end.

%% True when an erased raw base is an FBIP unique form (`!vec`, `(!vec i64)`), making the newtype affine.
xa_nt_affine_raw_p(Raw) ->
    H = case is_atom(Raw) of
        true -> Raw;
        false -> case (is_list(Raw) andalso Raw =/= []) of
            true -> al_car(Raw);
            false -> nil
        end
    end,
    (is_atom(H) andalso
        (not (H =:= nil orelse H =:= [])) andalso
        (al_len(al_str(H)) > 1) andalso
        (al_at(al_str(H), 0) =:= 33)).

%% Seeds ` ?ntrep:<n>` = `(raw rk affine-p)` for every newtype name in `names`.
xa_nt_seed_reps(Names, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Raw = xa_nt_resolve_chain(al_car(Names), Tbl, nil),
            xa_nt_seed_reps(
                al_cdr(Names),
                xa_sb_put((" ?ntrep:" ++ al_car(Names)), [Raw, xa_nt_code_rk(Raw), xa_nt_affine_raw_p(Raw)], Tbl)
            )
    end.

%% Newtype names declared or imported by `forms`.
xa_nt_names(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xa_nt_names(
                al_cdr(Forms),
                case al_truthy(xa_nt_carrier_p(F)) of
                    true -> al_cons(al_nth(1, xa_nt_meta(F)), Acc);
                    false -> case al_truthy(xa_nt_meta_form_p(F)) of
                        true -> al_cons(al_nth(1, F), Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Collects every local carrier and imported record of `forms` into the newtype tables of `tbl` (fast no-op).
xa_nt_collect_bases(Forms, Tbl) ->
    Names = xa_nt_names(Forms, nil),
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            T1 = xa_sb_put(" ?nt", true, xa_nt_collect_metas(Forms, Tbl)),
            xa_nt_seed_reps(Names, T1)
    end.

%% Header, newtype and body collection in one call, the shared entry of the macro and interface front ends.
xa_nt_collect_all(Forms, Stbl, Alltp) ->
    xa_nt_collect_bodies(Forms, xa_nt_collect_bases(Forms, xa_mac_collect_hdrs(Forms, Stbl, Alltp))).

%% Struct and ADT body collection over forms whose `!N` / `&N` / affine field types are rewritten first, so a field
%% type naming an affine newtype normalizes like its wrapper (and `!UserId` raises message 14).
xa_nt_collect_bodies(Forms, Tbl) ->
    xa_mac_collect_bodies(xa_nt_rw_forms(Forms, Tbl), Tbl).

%% Unwraps a module-flattened `(__xa_mod_top owner form)` to its form.
xa_nt_unwrap_top(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (al_str(al_car(F)) =:= "__xa_mod_top") andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F)))) of
        true -> al_nth(2, F);
        false -> F
    end.

%% Newtype record forms of an expanded form list (module wrappers unwrapped).
xa_nt_meta_forms(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = xa_nt_unwrap_top(al_car(Forms)),
            xa_nt_meta_forms(
                al_cdr(Forms),
                case al_truthy(xa_nt_meta_form_p(F)) of
                    true -> al_cons(F, Acc);
                    false -> Acc
                end
            )
    end.

%% Registers each record's one-field struct view under ` ?typmeta:<n>` (variance, kinds, effect parameters).
xa_nt_seed_typmeta(Ms, St) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> St;
        false ->
            M = al_car(Ms),
            Ntp = al_nth(2, M),
            Tps = al_nth(3, M),
            St1 = xa_sb_put((" ?typmeta:" ++ al_nth(1, M)), [Ntp, Tps, [al_nth(4, M)], nil], St),
            St2 = case ((Ntp > 0) orelse (not al_null(al_nth(6, M)))) of
                true -> xa_sb_put(" ?has_gen", true, St1);
                false -> St1
            end,
            Oldall = xa_sb_get_val(" ?all_tparams", St2),
            St3 = case (Tps =:= nil orelse Tps =:= []) of
                true -> St2;
                false -> xa_sb_put(" ?all_tparams", xa_str_list_to_avl(xa_nt_plain_tps(Tps, nil), Oldall), St2)
            end,
            xa_nt_seed_typmeta(al_cdr(Ms), St3)
    end.

%% Scan pre-pass seeding of stypes from the expanded forms' newtype records (fast no-op without a record or an imported
%% newtype). A definition sharing its name with a generated helper of a local or imported newtype is rejected first,
%% and the imported names stay in ` ?nt_names`, so erasure rewrites their helper calls in a unit with local newtypes too.
xa_nt_scan_seed(Forms, Mod) ->
    Ms = xa_nt_meta_forms(Forms, nil),
    Tt = xa_cmod_typtbl(Mod),
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    Imp = xa_nt_imported_names(St, Ms),
    case ((Ms =:= nil orelse Ms =:= []) andalso (Imp =:= nil orelse Imp =:= [])) of
        true -> Mod;
        false -> case (Ms =:= nil orelse Ms =:= []) of
            true -> _Hr = xa_nt_chk_helper_redefs(Forms, St, nil, nil, xa_nt_helper_seed(Imp, St, nil), nil, nil),
            Mod;
            false -> Ft = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(Tt)
            end,
            St1 = xa_nt_collect_bases(Ms, St),
            _Hr_1 = xa_nt_chk_helper_redefs(Forms, St1, nil, nil, xa_nt_helper_seed(Imp, St1, nil), nil, nil),
            St2 = xa_sb_put(" ?nt_names", xa_append_fast(xa_nt_names(Ms, nil), Imp), xa_nt_seed_typmeta(Ms, St1)),
            xa_cmod_set_typtbl(Mod, [Ft, St2])
        end
    end.

%% Newtype names stypes `st` already records (the sibling and imported newtypes the interface pass of a separately
%% compiled unit seeds) that no record of `ms` declares again, so a re-scan never reserves a local newtype's own helpers.
xa_nt_imported_names(St, Ms) ->
    Ns = case (St =:= nil orelse St =:= []) of
        true -> nil;
        false -> xa_sb_get_val(" ?nt_names", St)
    end,
    case al_null((is_list(Ns) andalso Ns =/= [])) of
        true -> nil;
        false -> xa_nt_drop_names(Ns, xa_nt_names(Ms, nil), nil)
    end.

%% Names of `ns` that are not members of `local`, in order.
xa_nt_drop_names(Ns, Local, Acc) ->
    case al_null((is_list(Ns) andalso Ns =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(member(al_car(Ns), Local)) of
            true -> xa_nt_drop_names(al_cdr(Ns), Local, Acc);
            false -> xa_nt_drop_names(al_cdr(Ns), Local, al_cons(al_car(Ns), Acc))
        end
    end.

%% Helper map `name -> newtype` of the imported newtypes `ns`: their helpers are as reserved in the unit as local ones.
xa_nt_helper_seed(Ns, St, Hm) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Hm;
        false ->
            xa_nt_helper_seed(
                al_cdr(Ns),
                St,
                xa_air_l_scc_store_eff(xa_nt_helper_names(al_car(Ns), St), al_car(Ns), Hm)
            )
    end.

%% Generated helper names of newtype `n` in emission order: `make-<n>`, `<n>-p` (not for an affine newtype),
%% `<n>-<field>` and `<n>-with-<field>`, the names `xa-nt-expand-decl` defines and `xa-nte-add-helpers` erases.
xa_nt_helper_names(N, St) ->
    M = xa_sb_get_val((" ?ntmeta:" ++ N), St),
    Rep = xa_nt_rep(N, St),
    Fld = al_nth(4, M),
    Mp = xa_split_mod_prefix(N),
    Tl = [(N ++ ("-" ++ Fld)), (N ++ ("-with-" ++ Fld))],
    Mk = (al_car(Mp) ++ ("make-" ++ al_cdr(Mp))),
    case ((is_list(Rep) andalso Rep =/= []) andalso al_truthy(al_nth(2, Rep))) of
        true -> al_cons(Mk, Tl);
        false -> [Mk | al_cons((N ++ "-p"), Tl)]
    end.

%% Lowercased name of an expanded top-level `defun` / `defun-local` (module wrapper removed), or nil.
xa_nt_defun_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_truthy(xa_str_in(al_str(al_car(F)), "defun", "defun-local")) andalso
        al_pairp(al_cdr(F))) of
        true ->
            H = xa_def_hdr_name(al_nth(1, F)),
            case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
                true -> string:lowercase(al_str(H));
                false -> nil
            end;
        false -> nil
    end.

%% Rejects a unit in which a generated newtype helper shares its name with any other definition (a user `def`, or a
%% struct, ADT or other newtype helper): the checkers would type its calls with that definition while erasure rewrites
%% them to the helper's guard identity. The helpers of a local record directly follow it (`pend`: the names still
%% expected, of newtype `own`); `hm` maps each generated name to its newtype (seeded with the imported newtypes') and
%% `defs` lists every other name, newest first, so the first clashing definition in source order is the one reported
%% (as `alien-eval` reports it). The embedded stdlib block (`instd`) is skipped: a helper may shadow a stdlib name.
xa_nt_chk_helper_redefs(Forms, St, Pend, Own, Hm, Defs, Instd) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true ->
            case (Hm =:= nil orelse Hm =:= []) of
                true -> true;
                false -> xa_nt_chk_helper_hits(lists:reverse(Defs), Hm)
            end;
        false ->
            F = xa_nt_unwrap_top(al_car(Forms)),
            Dn = case al_truthy(Instd) of
                true -> nil;
                false -> xa_nt_defun_name(F)
            end,
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_std_begin')) of
                true -> xa_nt_chk_helper_redefs(al_cdr(Forms), St, nil, nil, Hm, Defs, true);
                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_std_end')) of
                    true -> xa_nt_chk_helper_redefs(al_cdr(Forms), St, nil, nil, Hm, Defs, nil);
                    false -> case al_truthy(Instd) of
                        true -> xa_nt_chk_helper_redefs(al_cdr(Forms), St, nil, nil, Hm, Defs, true);
                        false -> case al_truthy(xa_nt_meta_form_p(F)) of
                            true -> xa_nt_chk_helper_redefs(
                                al_cdr(Forms),
                                St,
                                xa_nt_helper_names(al_nth(1, F), St),
                                al_nth(1, F),
                                Hm,
                                Defs,
                                nil
                            );
                            false -> case (is_list(Dn) andalso (is_list(Pend) andalso Pend =/= []) andalso (Dn =:= al_car(Pend))) of
                                true -> case al_truthy(xa_sb_has_p(Dn, Hm)) of
                                    true -> xa_nt_helper_clash(Dn, Own);
                                    false -> xa_nt_chk_helper_redefs(al_cdr(Forms), St, al_cdr(Pend), Own, xa_sb_put(Dn, Own, Hm), Defs, nil)
                                end;
                                false -> case is_list(Dn) of
                                    true -> xa_nt_chk_helper_redefs(al_cdr(Forms), St, nil, nil, Hm, al_cons(Dn, Defs), nil);
                                    false -> xa_nt_chk_helper_redefs(al_cdr(Forms), St, nil, nil, Hm, Defs, nil)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Final step of `xa-nt-chk-helper-redefs`: the first name of `ds` (source order) that is a generated helper raises.
xa_nt_chk_helper_hits(Ds, Hm) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false -> case al_truthy(xa_sb_has_p(al_car(Ds), Hm)) of
            true -> xa_nt_helper_clash(al_car(Ds), xa_sb_get_val(al_car(Ds), Hm));
            false -> xa_nt_chk_helper_hits(al_cdr(Ds), Hm)
        end
    end.

%% Raises the helper collision diagnostic for generated name `h` of newtype `n`.
xa_nt_helper_clash(H, N) ->
    xa_nt_err(("helper " ++ (H ++ (" of newtype " ++ (N ++ (" collides with another definition of " ++ (H ++ " in this unit"))))))).

%% Number of generated helper defuns following a newtype record (three for an affine newtype, which has no `-p`).
xa_nt_genfn_count(F, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Rep = xa_nt_rep(
        al_nth(1, F),
        case (Tt =:= nil orelse Tt =:= []) of
            true -> nil;
            false -> al_car(al_cdr(Tt))
        end
    ),
    case ((is_list(Rep) andalso Rep =/= []) andalso al_truthy(al_nth(2, Rep))) of
        true -> 3;
        false -> 4
    end.

%% ` ?ntrep:<n>` record of a newtype name, or nil.
xa_nt_rep(N, Tbl) ->
    case ((Tbl =:= nil orelse Tbl =:= []) orelse al_null(is_list(N))) of
        true -> nil;
        false -> xa_sb_get_val((" ?ntrep:" ++ N), Tbl)
    end.

%% Representation test of the erased base on variable `v`: the AIR entry guard for primitives, the declared
%% predicate for a struct or ADT base, `t` when the base erases to `any`.
xa_nt_rep_test(V, Raw, Tbl) ->
    Code = xa_norm_type_in(Raw, nil, nil, nil, nil),
    Pg = case ((Code =:= 1) orelse (Code =:= "i64")) of
        true -> ['__xa_b_fixnump', V];
        false -> case is_list(Code) of
            true -> xa_air_l_cmod_prim_guard_expr(V, Code);
            false -> nil
        end
    end,
    case (not (Pg =:= nil orelse Pg =:= [])) of
        true -> Pg;
        false -> case (is_list(Code) andalso al_truthy(xa_typ_is_struct_p(Code))) of
            true -> [al_sym((al_sub(Code, 7, al_len(Code)) ++ "-p")), V];
            false -> true
        end
    end.

%% Raw struct slot read `(refop __xa_sv idx)`, wrapped back into the nominal type when field spec `sp` of a raw
%% struct names a newtype, so accessors, updaters and `match` projections agree with the nominal field type.
xa_nt_raw_read(Refop, Idx, Sp, Stbl) ->
    Rd = [Refop, '__xa_sv', Idx],
    Ft = case ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp))) of
        true -> al_nth(1, Sp);
        false -> nil
    end,
    case (is_atom(Refop) andalso
        al_truthy(xa_str_in(al_str(Refop), "__xa_raw_f64_ref", "__xa_raw_i64_ref")) andalso
        (not (Ft =:= nil orelse Ft =:= [])) andalso
        (not al_null(xa_nt_step_name(Ft, Stbl)))) of
        true -> ['__xa_ntwrap', [quote, Ft], Rd];
        false -> Rd
    end.

%% Generic header parameters as `(Name a ...)` symbols for helper headers, or nil for a plain header.
xa_nt_tpsyms(Hdr) ->
    case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_cdr(Hdr);
        false -> nil
    end.

%% Constructor `make-<n>`: wraps its (possibly refined) parameter into the nominal type with a cast.
xa_nt_mk_fn(Nstr, Hdr, Sp) ->
    Mp = xa_split_mod_prefix(Nstr),
    Mksym = al_sym((al_car(Mp) ++ ("make-" ++ al_cdr(Mp)))),
    Par = xa_ref_mk_param([al_car(Sp), al_nth(1, al_nth(1, Sp)), xa_nth_safe(2, Sp)]),
    xa_mac_gen_defun(
        Mksym,
        xa_nt_tpsyms(Hdr),
        [xa_nt_strip_nil(Par)],
        Hdr,
        ['__xa_ntwrap', [quote, Hdr], al_car(Sp)]
    ).

%% Drops a trailing nil predicate slot from a three-element parameter spec.
xa_nt_strip_nil(Par) ->
    case ((is_list(Par) andalso Par =/= []) andalso
        (xa_list_len(Par) =:= 3) andalso
        al_null(al_nth(2, Par))) of
        true -> [al_car(Par), al_nth(1, Par)];
        false -> Par
    end.

%% Accessor `<n>-<field>`: unwraps to the base, ensuring a refinement on `result`.
xa_nt_acc_fn(Nstr, Hdr, Sp) ->
    Fstr = string:lowercase(al_str(al_car(Sp))),
    Accsym = al_sym((Nstr ++ ("-" ++ Fstr))),
    Base = al_nth(1, al_nth(1, Sp)),
    Fsp = case al_pairp(al_cdr(al_cdr(Sp))) of
        true -> [al_car(Sp), Base, al_nth(2, Sp)];
        false -> [al_car(Sp), Base]
    end,
    xa_mac_gen_defun_pure(
        Accsym,
        xa_nt_tpsyms(Hdr),
        [['__xa_sv', Hdr]],
        xa_ref_acc_ret(Fsp),
        ['__xa_ntunwrap', [quote, Base], '__xa_sv']
    ).

%% Updater `<n>-with-<field>`: rewraps the replacement value, checking its refinement like the constructor.
xa_nt_with_fn(Nstr, Hdr, Sp) ->
    Fstr = string:lowercase(al_str(al_car(Sp))),
    Updsym = al_sym((Nstr ++ ("-with-" ++ Fstr))),
    Base = al_nth(1, al_nth(1, Sp)),
    Fsp = case al_pairp(al_cdr(al_cdr(Sp))) of
        true -> [al_car(Sp), Base, al_nth(2, Sp)];
        false -> [al_car(Sp), Base]
    end,
    xa_mac_gen_defun(
        Updsym,
        xa_nt_tpsyms(Hdr),
        [['__xa_sv', Hdr], xa_ref_upd_param(Fsp, '__xa_snv')],
        Hdr,
        ['__xa_ntwrap', [quote, Hdr], '__xa_snv']
    ).

%% Predicate `<n>-p`: the representation test of the erased base only, never the refinement.
xa_nt_pred_fn(Nstr, Raw, Tbl) ->
    [defun, al_sym((Nstr ++ "-p")), [v], '->', bool, xa_nt_rep_test(v, Raw, Tbl)].

%% Expands one carrier into its record and helpers, consed onto `acc` in expansion order (affine: no `-p`).
xa_nt_expand_decl(Form, Stbl, Acc) ->
    Hdr = al_nth(1, Form),
    Sp = xa_nt_carrier_spec(Form),
    Meta = xa_nt_meta(Form),
    Nstr = al_nth(1, Meta),
    Rep = xa_nt_rep(Nstr, Stbl),
    Raw = case (Rep =:= nil orelse Rep =:= []) of
        true -> any;
        false -> al_car(Rep)
    end,
    A1 = [xa_nt_rw_expr(xa_nt_mk_fn(Nstr, Hdr, Sp), Stbl) | al_cons(Meta, Acc)],
    A2 = case ((is_list(Rep) andalso Rep =/= []) andalso al_truthy(al_nth(2, Rep))) of
        true -> A1;
        false -> al_cons(xa_nt_pred_fn(Nstr, Raw, Stbl), A1)
    end,
    [xa_nt_rw_expr(xa_nt_with_fn(Nstr, Hdr, Sp), Stbl) | al_cons(xa_nt_rw_expr(xa_nt_acc_fn(Nstr, Hdr, Sp), Stbl), A2)].

%% Nominal code `"nt:<n>:<rk>"` of a declared newtype name, or nil when `s` names none in `tbl`.
xa_nt_code(S, Tbl) ->
    Rep = xa_nt_rep(S, Tbl),
    case (Rep =:= nil orelse Rep =:= []) of
        true -> nil;
        false -> ("nt:" ++ (S ++ (":" ++ al_nth(1, Rep))))
    end.

%% Nominal code of a raw type head (symbol or application), or nil.
xa_nt_code_of_raw(Typ, Tbl) ->
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> nil;
        false -> case al_null(xa_sb_has_p(" ?nt", Tbl)) of
            true -> nil;
            false -> case (is_atom(Typ) andalso (not (Typ =:= nil orelse Typ =:= []))) of
                true -> xa_nt_code(string:lowercase(al_str(Typ)), Tbl);
                false -> case ((is_list(Typ) andalso Typ =/= []) andalso
                    is_atom(al_car(Typ)) andalso
                    (not al_null(al_car(Typ)))) of
                    true -> xa_nt_code(string:lowercase(al_str(al_car(Typ))), Tbl);
                    false -> nil
                end
            end
        end
    end.

%% Code a newtype-headed raw type normalizes to: the nominal code, or the erased base once the module is erased.
xa_nt_norm_code(Typ, Tbl) ->
    case al_truthy(xa_sb_has_p(" ?nt_erased", Tbl)) of
        true ->
            xa_nte_name_code(
                string:lowercase(al_str(case (is_list(Typ) andalso Typ =/= []) of
                    true -> al_car(Typ);
                    false -> Typ
                end)),
                Tbl
            );
        false -> xa_nt_code_of_raw(Typ, Tbl)
    end.

%% True for a nominal newtype code string.
xa_nt_code_p(C) ->
    case is_list(C) of
        true ->
            case (al_len(C) > 5) of true -> string_eq_at(C, 0, "nt:"); false -> nil end;
        false -> nil
    end.

%% Newtype name inside a nominal code.
xa_nt_code_name(C) ->
    E = (al_len(C) - 2),
    al_sub(C, 3, E).

%% Representation class letter of a nominal code.
xa_nt_code_cls(C) ->
    al_sub(C, (al_len(C) - 1), al_len(C)).

%% True for the two internal casts.
xa_nt_cast_head_p(Hn) ->
    ((Hn =:= "__xa_ntwrap") orelse (Hn =:= "__xa_ntunwrap")).

%% Raw type quoted in a cast's first argument.
xa_nt_cast_type(Args) ->
    A = al_car(Args),
    case ((is_list(A) andalso A =/= []) andalso
        is_atom(al_car(A)) andalso
        (al_str(al_car(A)) =:= "quote")) of
        true -> al_nth(1, A);
        false -> A
    end.

%% Nominal (or base) code a cast evaluates to, normalized through stypes `st` in the scope of the enclosing generated
%% helper `fn`: its own header parameters erase to `any` even where a declared nullary type shares one's name.
xa_nt_cast_code(Args, St, Fn) ->
    Tps = xa_nt_fn_plain_tps(Fn, St),
    xa_norm_type_in(
        xa_nt_cast_type(Args),
        St,
        true,
        case (Tps =:= nil orelse Tps =:= []) of
            true -> nil;
            false -> xa_str_list_to_avl(Tps, nil)
        end,
        true
    ).

%% Plain (non-effect) explicit header parameters of function `fn` (` ?gfntp:<fn>`), or nil.
xa_nt_fn_plain_tps(Fn, St) ->
    case ((St =:= nil orelse St =:= []) orelse al_null(is_list(Fn))) of
        true -> nil;
        false -> xa_nt_plain_tps(xa_sb_get_val((" ?gfntp:" ++ Fn), St), nil)
    end.

%% Canonical disjointness class of a mono code: `"*"` overlaps every class (a nullable `"opt:..."` code included, as it
%% holds `nil` and its base); the generic checker's `"tuple"` is a `vec`, and a singleton symbol keeps its own class,
%% which `sym` contains (`xa-nt-cls-overlap-p`).
xa_nt_code_cls_of(C) ->
    case (C =:= 1) of
        true -> "i";
        false -> case ((C =:= 0) orelse al_null(is_list(C))) of
            true -> "*";
            false -> case (C =:= "f64") of
                true -> "f";
                false -> case (al_truthy(xa_str_in(C, "int", "num", "number")) orelse al_truthy(xa_typ_is_opt_p(C))) of
                    true -> "*";
                    false -> case al_truthy(xa_str_in(C, "sym", "bool")) of
                        true -> "sym";
                        false -> case al_truthy(xa_str_in(C, "list", "pair")) of
                            true -> "pair";
                            false -> case (al_truthy(xa_str_in(C, "vec", "pvec", "tuple")) orelse
                                al_truthy(xa_typ_is_struct_p(C)) orelse
                                al_truthy(string_eq_at(C, 0, "tup:")) orelse
                                al_truthy(string_eq_at(C, 0, "vecn:"))) of
                                true -> "vec";
                                false -> case al_truthy(xa_typ_rec_code_p(C)) of
                                    true -> "map";
                                    false -> C
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Disjointness class of one mono member, reading a nominal code through its erased base.
xa_nt_member_cls(C, St) ->
    case al_truthy(xa_nt_code_p(C)) of
        true ->
            Rep = xa_nt_rep(xa_nt_code_name(C), St),
            case (Rep =:= nil orelse Rep =:= []) of
                true -> "*";
                false -> xa_nt_code_cls_of(xa_norm_type_in(al_car(Rep), nil, nil, nil, nil))
            end;
        false -> xa_nt_code_cls_of(C)
    end.

%% Members of a mono code (flattening `(or ...)` and `(opt ...)`, adding `"nil"` for nullable forms).
xa_nt_members(C) ->
    case ((is_list(C) andalso C =/= []) andalso ((al_car(C) =:= 'or') orelse (al_car(C) =:= 'or-inf'))) of
        true -> al_cdr(C);
        false -> case ((is_list(C) andalso C =/= []) andalso (al_car(C) =:= opt)) of
            true -> al_cons("nil", xa_nt_members_inner(al_cdr(C)));
            false -> case al_truthy(xa_typ_is_opt_p(C)) of
                true -> ["nil", xa_typ_opt_inner(C)];
                false -> [C]
            end
        end
    end.

%% Members of the inner code of a nullable descriptor.
xa_nt_members_inner(C) ->
    case ((is_list(C) andalso C =/= []) andalso ((al_car(C) =:= 'or') orelse (al_car(C) =:= 'or-inf'))) of
        true -> al_cdr(C);
        false -> [C]
    end.

%% First member of `ms` (other than nominal code `self`) whose class overlaps class `cls`, or nil.
xa_nt_overlap(Ms, Self, Cls, St) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (al_car(Ms) =:= Self) of
            true -> xa_nt_overlap(al_cdr(Ms), Self, Cls, St);
            false -> case (al_car(Ms) =:= "nil") of
                true -> case al_truthy(xa_str_in(Cls, "sym", "pair", "*")) of
                    true -> "nil";
                    false -> xa_nt_overlap(al_cdr(Ms), Self, Cls, St)
                end;
                false -> Mc = xa_nt_member_cls(al_car(Ms), St),
                case al_truthy(xa_nt_cls_overlap_p(Mc, Cls)) of
                    true -> al_car(Ms);
                    false -> xa_nt_overlap(al_cdr(Ms), Self, Cls, St)
                end
            end
        end
    end.

%% True when disjointness classes `a` and `b` overlap: equal, either `"*"`, or `sym` beside a singleton symbol.
xa_nt_cls_overlap_p(A, B) ->
    case (A =:= "*") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (B =:= "*") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (A =:= B) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case case (A =:= "sym") of true -> xa_sym_lit_p(B); false -> nil end of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (B =:= "sym") of true -> xa_sym_lit_p(A); false -> nil end
                            end
                    end
            end
    end.

%% Message 11 check for `(<n>-p e)` given the argument's static code; returns t when admissible. A predicate that is
%% `t` (`xa-mty-nt-test-all-p`: a record, tuple, length-indexed vector, `bool`, nullable, union or parametric base)
%% tells nothing apart, so it overlaps every class and is admitted only against the newtype itself, like `(: x N)`.
xa_nt_chk_pred_call(N, Targ, St) ->
    Self = xa_nt_code(N, St),
    Cls = case al_truthy(xa_mty_nt_test_all_p(xa_nte_name_code(N, St))) of
        true -> "*";
        false -> xa_nt_member_cls(Self, St)
    end,
    Bad = case (Targ =:= 0) of
        true -> 0;
        false -> xa_nt_overlap(xa_nt_members(Targ), Self, Cls, St)
    end,
    case (Bad =:= nil orelse Bad =:= []) of
        true -> true;
        false -> error(("Type error: " ++ (N ++ ("-p cannot distinguish " ++ (N ++ (" from " ++ (xa_typ_name(xa_nt_disp(Bad)) ++ "; newtypes are erased to their base representation, so test a tagged data type instead")))))))
    end.

%% Displayable code: a nominal code prints as its newtype name.
xa_nt_disp(C) ->
    case al_truthy(xa_nt_code_p(C)) of
        true -> xa_nt_code_name(C);
        false -> C
    end.

%% Newtype name when `hn` is a `<n>-p` predicate of a non-affine newtype in `st`, else nil.
xa_nt_pred_name(Hn, St) ->
    case (is_list(Hn) andalso
        (al_len(Hn) > 2) andalso
        al_truthy(string_eq_at(Hn, (al_len(Hn) - 2), "-p")) andalso
        al_truthy(xa_sb_has_p(" ?nt", St))) of
        true ->
            N = al_sub(Hn, 0, (al_len(Hn) - 2)),
            Rep = xa_nt_rep(N, St),
            case ((is_list(Rep) andalso Rep =/= []) andalso al_null(al_nth(2, Rep))) of
                true -> N;
                false -> nil
            end;
        false -> nil
    end.

%% Message 12: a newtype predicate used as a first-class value.
xa_nt_chk_pred_value(Hn, St) ->
    N = xa_nt_pred_name(Hn, St),
    case (N =:= nil orelse N =:= []) of
        true -> true;
        false -> error(("Type error: newtype predicate " ++ (Hn ++ " cannot be used as a value; its answer depends on the static type of its argument")))
    end.

%% True when a mono code mentions a nominal newtype code anywhere.
xa_nt_code_has_nt_p(C) ->
    case al_truthy(xa_nt_code_p(C)) of
        true -> true;
        false -> case al_truthy(xa_typ_is_opt_p(C)) of
            true -> xa_nt_code_has_nt_p(xa_typ_opt_inner(C));
            false -> case (is_list(C) andalso C =/= []) of
                true -> xa_nt_list_has_nt_p(al_cdr(C));
                false -> nil
            end
        end
    end.

%% List form of `xa-nt-code-has-nt-p`.
xa_nt_list_has_nt_p(Xs) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_nt_code_has_nt_p(Xs);
        false -> case al_truthy(xa_nt_code_has_nt_p(al_car(Xs))) of
            true -> true;
            false -> xa_nt_list_has_nt_p(al_cdr(Xs))
        end
    end.

%% True when every member code is a known identity (no `any`, unknown or error member).
xa_nt_all_known_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case ((al_car(Ms) =:= "nil") orelse al_truthy(xa_nt_known_p(al_car(Ms)))) of
            true -> xa_nt_all_known_p(al_cdr(Ms));
            false -> nil
        end
    end.

%% True when member code `a` matches any code in `m2` (treating `sym` and singleton `"sym:<name>"` as overlapping).
xa_nt_member_in_p(A, M2) ->
    case (M2 =:= nil orelse M2 =:= []) of
        true -> nil;
        false -> case ((A =:= al_car(M2)) orelse al_truthy(xa_sym_mono_compat_p(A, al_car(M2)))) of
            true -> true;
            false -> xa_nt_member_in_p(A, al_cdr(M2))
        end
    end.

%% True when the member lists share a member.
xa_nt_common_p(M1, M2) ->
    case (M1 =:= nil orelse M1 =:= []) of
        true -> nil;
        false -> case al_truthy(xa_nt_member_in_p(al_car(M1), M2)) of
            true -> true;
            false -> xa_nt_common_p(al_cdr(M1), M2)
        end
    end.

%% Display name of a mono code for messages 13 and 19: nominal codes print as their newtype name.
xa_nt_code_disp(C) ->
    N = xa_nt_ident(C),
    case ((not (N =:= nil orelse N =:= [])) andalso (N =:= C)) of
        true -> xa_nt_code_name(N);
        false -> case ((is_list(C) andalso C =/= []) andalso ((al_car(C) =:= 'or') orelse (al_car(C) =:= 'or-inf'))) of
            true -> ("(or" ++ (xa_nt_disp_list(al_cdr(C), "") ++ ")"));
            false -> xa_typ_name(xa_nt_disp(C))
        end
    end.

%% Space-prefixed display names of member codes.
xa_nt_disp_list(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xa_nt_disp_list(al_cdr(Ms), (Acc ++ (" " ++ xa_nt_code_disp(al_car(Ms)))))
    end.

%% The one nominal identity of a mono code (a bare `nt:` code or its nullable form), else nil.
xa_nt_ident(C) ->
    case al_truthy(xa_nt_code_p(C)) of
        true -> C;
        false -> case (al_truthy(xa_typ_is_opt_p(C)) andalso al_truthy(xa_nt_code_p(xa_typ_opt_inner(C)))) of
            true -> xa_typ_opt_inner(C);
            false -> case ((is_list(C) andalso C =/= []) andalso (al_car(C) =:= opt)) of
                true -> xa_nt_ident(al_cdr(C));
                false -> nil
            end
        end
    end.

%% True when `c` is a known nominal identity (a newtype, struct, ADT or concrete base) other than `any`.
xa_nt_known_p(C) ->
    ((not (C =:= 0)) andalso
        (is_list(C) orelse (C =:= 1)) andalso
        (not al_truthy(xa_str_in(C, "nil", "__err__")))).

%% Message 13 for an equality builtin between two fully known static types with a newtype among them and no
%% member in common (two different identities, `(or UserId str)` against `OrderId`, a newtype against its base).
xa_nt_chk_eq_call(Op, T1, T2) ->
    M1 = xa_nt_members(T1),
    M2 = xa_nt_members(T2),
    case ((al_truthy(xa_nt_list_has_nt_p(M1)) orelse al_truthy(xa_nt_list_has_nt_p(M2))) andalso
        al_truthy(xa_nt_all_known_p(M1)) andalso
        al_truthy(xa_nt_all_known_p(M2)) andalso
        al_null(xa_nt_common_p(M1, M2))) of
        true -> xa_nt_eq_err(Op, xa_nt_code_disp(T1), xa_nt_code_disp(T2));
        false -> true
    end.

%% Raises message 13 with display names `d1` and `d2`.
xa_nt_eq_err(Op, D1, D2) ->
    error(("Type error: " ++ (Op ++ (" compares " ++ (D1 ++ (" with " ++ (D2 ++ "; newtypes are erased to their base representation, so unwrap both sides or compare values of one type"))))))).

%% Message 13 for `case` literal keys compared against a newtype scrutinee; returns `v` (the exhaustiveness result
%% the caller threads through) when admissible. A nullable `(? N)` scrutinee may still match `nil`.
xa_nt_chk_case_mono(Scrut, Cls, Env, State, V) ->
    St = al_nth(2, State),
    case ((St =:= nil orelse St =:= []) orelse al_null(xa_sb_has_p(" ?nt", St))) of
        true -> V;
        false ->
            Ts = xa_typ_infer_val(Scrut, Env, State),
            N = xa_nt_ident(Ts),
            OptP = ((not (N =:= nil orelse N =:= [])) andalso (not (N =:= Ts))),
            Lit = case (N =:= nil orelse N =:= []) of
                true -> nil;
                false -> xa_nt_case_lit(Cls, OptP)
            end,
            case (Lit =:= nil orelse Lit =:= []) of
                true -> V;
                false -> xa_nt_eq_err("case", xa_nt_code_name(N), Lit)
            end
    end.

%% Type name of the first disallowed literal key among `case` clauses, else nil.
xa_nt_case_lit(Cls, OptP) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Cls))) of
            true -> xa_nt_case_lit(al_cdr(Cls), OptP);
            false -> K = xa_nt_lit_kind(al_car(al_car(Cls)), OptP),
            case (K =:= nil orelse K =:= []) of
                true -> xa_nt_case_lit(al_cdr(Cls), OptP);
                false -> K
            end
        end
    end.

%% Type name of one key inside a `case` key list `(k1 k2 ...)`: `t` is the literal boolean `t`, not a catch-all.
xa_nt_lit_kind_elem(K, OptP) ->
    case (K =:= nil orelse K =:= []) of
        true -> case al_truthy(OptP) of
            true -> nil;
            false -> "nil"
        end;
        false -> case (K =:= true) of
            true -> "bool";
            false -> case is_list(K) of
                true -> "str";
                false -> case (is_number(K) andalso is_float(K)) of
                    true -> "f64";
                    false -> case is_number(K) of
                        true -> "i64";
                        false -> case is_atom(K) of
                            true -> ("'" ++ string:lowercase(al_str(K)));
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Type name of a literal `case` key (or the first disallowed literal of a key list): `i64`, `f64`, `str`, `nil`, `bool`, or `'sym`.
xa_nt_lit_kind(K, OptP) ->
    case (K =:= nil orelse K =:= []) of
        true -> case al_truthy(OptP) of
            true -> nil;
            false -> "nil"
        end;
        false -> case (K =:= true) of
            true -> nil;
            false -> case is_list(K) of
                true -> "str";
                false -> case (is_number(K) andalso is_float(K)) of
                    true -> "f64";
                    false -> case is_number(K) of
                        true -> "i64";
                        false -> case is_atom(K) of
                            true -> Low = string:lowercase(al_str(K)),
                            case al_truthy(xa_str_in(Low, "else", "otherwise", "default", "t")) of
                                true -> nil;
                                false -> ("'" ++ Low)
                            end;
                            false -> case ((is_list(K) andalso K =/= []) andalso
                                (xa_nt_head_name(K) =:= "quote") andalso
                                al_pairp(al_cdr(K))) of
                                true -> xa_nt_lit_kind_elem(al_nth(1, K), OptP);
                                false -> case (is_list(K) andalso K =/= []) of
                                    true -> xa_nt_lit_kind_list(K, OptP);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% List form of `xa-nt-lit-kind-elem`.
xa_nt_lit_kind_list(Ks, OptP) ->
    case al_null((is_list(Ks) andalso Ks =/= [])) of
        true -> nil;
        false ->
            D = xa_nt_lit_kind_elem(al_car(Ks), OptP),
            case (D =:= nil orelse D =:= []) of
                true -> xa_nt_lit_kind_list(al_cdr(Ks), OptP);
                false -> D
            end
    end.

%% Collection builtins that never apply to a newtype implicitly (message 19).
xa_nt_coll_op_p(Hn) ->
    xa_str_in(
        Hn,
        "at",
        "len",
        "put",
        "get",
        "has",
        "del",
        "vec-set",
        "vec-ref",
        "vec-len",
        "sub",
        "slice",
        "map-get",
        "map-put",
        "map-has",
        "map-del",
        "string-length",
        "length",
        "first",
        "rest",
        "car",
        "cdr",
        "nth",
        "vec-push",
        "push"
    ).

%% Message 19: a collection builtin applied to a value of static newtype type.
xa_nt_chk_coll_call(Op, Targ, St) ->
    N = xa_nt_ident(Targ),
    case ((not (N =:= nil orelse N =:= [])) andalso (N =:= Targ)) of
        true ->
            Nm = xa_nt_code_name(N),
            M = xa_sb_get_val((" ?ntmeta:" ++ Nm), St),
            error(("Type error: " ++ (Op ++ (" cannot take newtype " ++ (Nm ++ ("; unwrap it with " ++ (Nm ++ ("-" ++ (case (is_list(M) andalso M =/= []) of
    true -> al_nth(4, M);
    false -> "val"
end ++ " first")))))))));
        false -> true
    end.

%% True for the equality builtins message 13 covers.
xa_nt_eq_op_p(Hn) ->
    xa_str_in(Hn, "equal", "eq", "=", "/=", "__xa_b_equal", "__xa_b_eq", "__xa_b_num_eq").

%% True when newtype `n` is refined in `st`: its own record or a newtype it is declared over carries a predicate.
xa_nt_refined_name_p(N, St, Seen) ->
    M = xa_sb_get_val((" ?ntmeta:" ++ N), St),
    case (al_null((is_list(M) andalso M =/= [])) orelse al_truthy(member(N, Seen))) of
        true -> nil;
        false -> case (not al_null(al_nth(5, M))) of
            true -> true;
            false -> Nx = xa_nt_step_name(al_nth(3, M), St),
            case (Nx =:= nil orelse Nx =:= []) of
                true -> nil;
                false -> xa_nt_refined_name_p(Nx, St, al_cons(N, Seen))
            end
        end
    end.

%% Positive effect-claim table seed (`name -> t`, or `acc` when none) of the refined newtypes among the
%% `" ?ntmeta:<n>"` records of `keys` in `st0` whose own record carries a predicate (`xa-gtyp-claim-noms`); a newtype
%% declared over a refined one claims through its base in that table's fixpoint.
xa_nt_refined_claims(Keys, St0, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            M = case (is_list(K) andalso (al_len(K) > 9) andalso al_truthy(string_eq_at(K, 0, " ?ntmeta:"))) of
                true -> maps:get(K, St0, nil);
                false -> nil
            end,
            xa_nt_refined_claims(
                al_cdr(Keys),
                St0,
                case ((is_list(M) andalso M =/= []) andalso (not al_null(al_nth(5, M)))) of
                    true -> xa_avl_put(al_sub(K, 9, al_len(K)), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Variance of argument `idx` of a `("g"/"m" name args)` term for the refined-flow walks: the immutable builtin
%% containers and records are covariant (`'cov`), a `pid` protocol is invariant (`'inv`), and a user generic (struct,
%% ADT or newtype) reads its field-use variance from `" ?tvar"` (`'cov`, `'contra`, `'inv`, or `'none` for a phantom
%% parameter); a position the table does not cover is invariant.
xa_nt_gref_var(Name, Idx, St) ->
    case (al_truthy(xa_gtrec_name_p(Name)) orelse
        al_truthy(xa_str_in(Name, "list", "vec", "pvec", "pair", "tuple", "map", "future"))) of
        true -> cov;
        false -> case (Name =:= "pid") of
            true -> inv;
            false -> Tv = xa_sb_get_val(" ?tvar", St),
            Vs = case (Tv =:= nil orelse Tv =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Name, Tv)
            end,
            V = xa_nth_safe(Idx, Vs),
            case (V =:= cov) of
                true -> cov;
                false -> case (V =:= contra) of
                    true -> contra;
                    false -> case (V =:= none) of
                        true -> none;
                        false -> inv
                    end
                end
            end
        end
    end.

%% Pushes the arguments `args` of a `("g"/"m" name args)` term onto a polarity worklist of `(term . positive-p)` items
%% read in polarity `pos`, by each position's variance: an invariant one both ways, a contravariant one flipped, a
%% phantom one not at all.
xa_nt_gref_push_g(Name, Args, Idx, Pos, St, Rem) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Rem;
        false ->
            V = xa_nt_gref_var(Name, Idx, St),
            A = al_car(Args),
            xa_nt_gref_push_g(
                Name,
                al_cdr(Args),
                (Idx + 1),
                Pos,
                St,
                case (V =:= cov) of
                    true -> al_cons(al_cons(A, Pos), Rem);
                    false -> case (V =:= contra) of
                        true -> al_cons(al_cons(A, (not al_truthy(Pos))), Rem);
                        false -> case (V =:= none) of
                            true -> Rem;
                            false -> [al_cons(A, true) | al_cons([A], Rem)]
                        end
                    end
                end
            )
    end.

%% Pushes every term of the list `xs` onto a polarity worklist as an item of polarity `pos`.
xa_nt_gref_push_pol(Xs, Pos, Rem) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Rem;
        false -> xa_nt_gref_push_pol(al_cdr(Xs), Pos, al_cons(al_cons(al_car(Xs), Pos), Rem))
    end.

%% Refined newtype met at a positive item of the worklist `stk` of `(term . positive-p)` items, or nil. A positive
%% position is one its holder reads a value from (the term itself, `(? T)`, union and `values` members, container
%% elements and record fields, a function result); a function parameter flips the polarity, since the holder supplies
%% that value, and a generic argument follows its variance (`xa-nt-gref-push-g`). Seeded positive, the walk finds where
%% an unknown value would be read as a refined one; seeded negative, where a function inside the term expects one.
xa_nt_gref_pol(Stk, Subst, St, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > xa_gtyp_size_lim())) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(al_car(Stk)), Subst),
            Pos = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case (al_truthy(Pos) andalso
                al_truthy(xa_nt_code_p(D)) andalso
                al_truthy(xa_nt_refined_name_p(xa_nt_code_name(D), St, nil))) of
                true -> xa_nt_code_name(D);
                false -> case al_null((is_list(D) andalso D =/= [])) of
                    true -> xa_nt_gref_pol(Rem, Subst, St, (N + 1));
                    false -> case (al_truthy(Pos) andalso
                        al_truthy(xa_str_in(al_car(D), "g", "m")) andalso
                        is_list(al_nth(1, D)) andalso
                        al_truthy(xa_nt_refined_name_p(al_nth(1, D), St, nil))) of
                        true -> al_nth(1, D);
                        false -> case al_truthy(xa_str_in(al_car(D), "g", "m")) of
                            true -> xa_nt_gref_pol(
                                xa_nt_gref_push_g(al_nth(1, D), xa_nth_safe(2, D), 0, Pos, St, Rem),
                                Subst,
                                St,
                                (N + 1)
                            );
                            false -> case (al_car(D) =:= "fn") of
                                true -> xa_nt_gref_pol(
                                    al_cons(al_cons(xa_nth_safe(2, D), Pos), xa_nt_gref_push_pol(xa_nth_safe(1, D), (not al_truthy(Pos)), Rem)),
                                    Subst,
                                    St,
                                    (N + 1)
                                );
                                false -> case al_truthy(xa_str_in(al_car(D), "or", "values")) of
                                    true -> xa_nt_gref_pol(xa_nt_gref_push_pol(xa_nth_safe(1, D), Pos, Rem), Subst, St, (N + 1));
                                    false -> case (al_car(D) =:= "h") of
                                        true -> xa_nt_gref_pol(xa_nt_gref_push_pol(xa_nth_safe(2, D), Pos, Rem), Subst, St, (N + 1));
                                        false -> case al_truthy(xa_str_in(al_car(D), "?", "u")) of
                                            true -> xa_nt_gref_pol(xa_nt_gref_push_pol(al_cdr(D), Pos, Rem), Subst, St, (N + 1));
                                            false -> case (al_car(D) =:= "vn") of
                                                true -> xa_nt_gref_pol(al_cons(al_cons(xa_nth_safe(2, D), Pos), Rem), Subst, St, (N + 1));
                                                false -> xa_nt_gref_pol(Rem, Subst, St, (N + 1))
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

%% Refined newtype read at a positive position of term `t0` (an unknown value flowing into `t0` would be read there as a
%% refined one), or nil.
xa_nt_gref_pos(T0, Subst, St) ->
    xa_nt_gref_pol([al_cons(T0, true)], Subst, St, 0).

%% Refined newtype a function held inside term `t0` expects as an argument (once `t0` is widened to `any`, a bare
%% container or a bare `fn`, any value could be passed there), or nil.
xa_nt_gref_neg(T0, Subst, St) ->
    xa_nt_gref_pol([[T0]], Subst, St, 0).

%% True for a bare container or `fn` name, a type that stands for every instance of its shape (its positions unknown).
xa_nt_gref_bare_name_p(D) ->
    case is_list(D) of
        true ->
            xa_str_in(D, "vec", "list", "pvec", "pair", "tuple", "map", "fn", "future");
        false -> nil
    end.

%% True when bare container or `fn` name `da` (an actual standing for every instance, its positions unknown) meets an
%% expected instance `dk` of a shape it may hold: `vec` or `tuple` against `(vec T)`, `(tuple ...)`, `(vec T N)` or a
%% vector literal, a bare `pair` or `list` against `(list T)` or `(pair A B)`, `map` against `(map K V)` or a record,
%% `fn` against a function type.
xa_nt_gref_bare_p(Da, Dk) ->
    case (al_truthy(xa_str_in(al_car(Dk), "g", "m")) andalso al_truthy(xa_str_in(Da, "pair", "list"))) of
        true -> xa_str_in(al_nth(1, Dk), "pair", "list");
        false -> case (al_truthy(xa_str_in(al_car(Dk), "g", "m")) andalso al_truthy(xa_str_in(Da, "vec", "tuple"))) of
            true -> xa_str_in(al_nth(1, Dk), "vec", "tuple");
            false -> case (al_truthy(xa_str_in(al_car(Dk), "g", "m")) andalso (Da =:= "map")) of
                true -> case (al_nth(1, Dk) =:= "map") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_gtrec_name_p(al_nth(1, Dk))
                end;
                false -> case al_truthy(xa_str_in(al_car(Dk), "g", "m")) of
                    true -> (Da =:= al_nth(1, Dk));
                    false -> case (al_car(Dk) =:= "fn") of
                        true -> (Da =:= "fn");
                        false -> case (al_car(Dk) =:= "vn") of
                            true -> xa_str_in(Da, "vec", "tuple");
                            false -> case (al_car(Dk) =:= "h") of
                                true -> (Da =:= al_nth(1, Dk));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Refined newtype the flow of actual `da` into expected `dk` exposes at their top, or nil: an unknown actual (`any`,
%% or a bare name standing for every instance of `dk`'s shape) where `dk` reads a refined value, or a known actual
%% widened to `any` or a bare name while a function it holds expects a refined argument.
xa_nt_gref_leaf(Da, Dk, Subst, St) ->
    case (Da =:= nil orelse Da =:= []) of
        true -> case (Dk =:= nil orelse Dk =:= []) of
            true -> nil;
            false -> xa_nt_gref_pos(Dk, Subst, St)
        end;
        false -> case (Dk =:= nil orelse Dk =:= []) of
            true -> case (is_list(Da) andalso Da =/= []) of
                true -> xa_nt_gref_neg(Da, Subst, St);
                false -> nil
            end;
            false -> case ((is_list(Da) andalso Da =/= []) andalso al_truthy(xa_nt_gref_bare_name_p(Dk))) of
                true -> xa_nt_gref_neg(Da, Subst, St);
                false -> case (is_list(Da) andalso
                    (is_list(Dk) andalso Dk =/= []) andalso
                    al_truthy(xa_nt_gref_bare_p(Da, Dk))) of
                    true -> xa_nt_gref_pos(Dk, Subst, St);
                    false -> nil
                end
            end
        end
    end.

%% Refined newtype the flow of actual term `ta` into expected term `tk` lets an unknown value reach, or nil, checked at
%% the top and at every position the two terms share (`xa-nt-gref-step`), so no unknown value reaches a refined newtype
%% through a container element, record field, union member, option or function result, nor through the parameter of a
%% function once the function is widened. Worklist of `(actual . expected)` pairs.
xa_nt_gref_hole(Stk, Subst, St, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > xa_gtyp_size_lim())) of
        true -> nil;
        false ->
            Da = xa_gtyp_deref(al_car(al_car(Stk)), Subst),
            Dk = xa_gtyp_deref(al_cdr(al_car(Stk)), Subst),
            Hit = xa_nt_gref_leaf(Da, Dk, Subst, St),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_nt_gref_hole(xa_nt_gref_step(Da, Dk, Subst, St, al_cdr(Stk)), Subst, St, (N + 1));
                false -> Hit
            end
    end.

%% Worklist step of `xa-nt-gref-hole` for known terms `da` (actual) and `dk` (expected): pushes the `(actual . expected)`
%% pairs of the positions they share in the direction values flow. A function parameter and a contravariant generic
%% argument flow from the expected side into the actual one, so their pairs are swapped; an actual union meets the
%% expected type with every member, and an expected union every member with the actual (the value may be read as any).
xa_nt_gref_step(Da, Dk, Subst, St, Rem) ->
    case al_null((is_list(Dk) andalso Dk =/= [])) of
        true -> Rem;
        false -> case (al_car(Dk) =:= "?") of
            true -> al_cons(al_cons(case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "?")) of
    true -> al_nth(1, Da);
    false -> Da
end, al_nth(1, Dk)), Rem);
            false -> case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "or")) of
                true -> xa_nt_gref_push_pol(al_nth(1, Da), Dk, Rem);
                false -> case (al_car(Dk) =:= "or") of
                    true -> xa_nt_gref_to_each(Da, al_nth(1, Dk), Rem);
                    false -> case al_null((is_list(Da) andalso Da =/= [])) of
                        true -> Rem;
                        false -> case (al_car(Da) =:= "?") of
                            true -> al_cons(al_cons(al_nth(1, Da), Dk), Rem);
                            false -> case (al_truthy(xa_gtrec_term_p(Da)) andalso al_truthy(xa_gtrec_term_p(Dk))) of
                                true -> xa_nt_gref_rec_pairs(Da, Dk, Subst, Rem);
                                false -> case (al_truthy(xa_str_in(al_car(Da), "g", "m")) andalso
                                    al_truthy(xa_str_in(al_car(Dk), "g", "m")) andalso
                                    (al_nth(1, Da) =:= al_nth(1, Dk))) of
                                    true -> xa_nt_gref_zip_g(al_nth(1, Dk), xa_nth_safe(2, Da), xa_nth_safe(2, Dk), 0, St, Rem);
                                    false -> case ((al_car(Da) =:= "fn") andalso (al_car(Dk) =:= "fn")) of
                                        true -> al_cons(al_cons(xa_nth_safe(2, Da), xa_nth_safe(2, Dk)), xa_nt_gref_zip(xa_nth_safe(1, Dk), xa_nth_safe(1, Da), Rem));
                                        false -> case ((al_car(Da) =:= "values") andalso (al_car(Dk) =:= "values")) of
                                            true -> xa_nt_gref_zip(al_nth(1, Da), al_nth(1, Dk), Rem);
                                            false -> xa_nt_gref_elems(Da, Dk, Subst, Rem)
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

%% Pushes the argument pairs of two applications of one generic `name` in their flow direction: a covariant argument
%% `(a . k)`, a contravariant one `(k . a)`, an invariant one both ways, a phantom one neither.
xa_nt_gref_zip_g(Name, As, Ks, Idx, St, Rem) ->
    case (al_null((is_list(As) andalso As =/= [])) orelse al_null((is_list(Ks) andalso Ks =/= []))) of
        true -> Rem;
        false ->
            V = xa_nt_gref_var(Name, Idx, St),
            xa_nt_gref_zip_g(
                Name,
                al_cdr(As),
                al_cdr(Ks),
                (Idx + 1),
                St,
                case (V =:= cov) of
                    true -> al_cons(al_cons(al_car(As), al_car(Ks)), Rem);
                    false -> case (V =:= contra) of
                        true -> al_cons(al_cons(al_car(Ks), al_car(As)), Rem);
                        false -> case (V =:= none) of
                            true -> Rem;
                            false -> [al_cons(al_car(As), al_car(Ks)) | al_cons(al_cons(al_car(Ks), al_car(As)), Rem)]
                        end
                    end
                end
            )
    end.

%% Field pairs of two record terms by key, over their flattened views: a shared key pairs its two field types, and a
%% key only the expected record has meets `any` when the actual record is open (its other fields are unknown).
xa_nt_gref_rec_pairs(Da, Dk, Subst, Rem) ->
    Fa = xa_gtrec_flat(Da, Subst),
    Fk = xa_gtrec_flat(Dk, Subst),
    C = xa_gtrec_cmp(xa_gtrec_f_fields(Fa), xa_gtrec_f_fields(Fk), true, nil, nil, nil),
    xa_obj_wasm_bs(
        al_nth(1, C),
        case (al_truthy(al_nth(1, Fa)) andalso al_null(al_nth(2, Fa))) of
            true -> xa_nt_gref_unknown_fields(al_nth(3, C), Rem);
            false -> Rem
        end
    ).

%% Pushes `(any . T)` for the type `T` of every record field of `fs`.
xa_nt_gref_unknown_fields(Fs, Rem) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Rem;
        false -> xa_nt_gref_unknown_fields(al_cdr(Fs), al_cons(al_cons(nil, al_nth(2, al_car(Fs))), Rem))
    end.

%% Element view of a sequence term: `("hom" T)` for one element type (`(vec T)`, `(list T)`, `(pvec T)`, a
%% length-indexed `("vn" kind T n)`), `("pos" T1 ...)` per position (a tuple, a literal `("h" ctor (T1 ...))`), else nil.
xa_nt_gref_seq(D) ->
    case (al_car(D) =:= "vn") of
        true -> ["hom", xa_nth_safe(2, D)];
        false -> case ((al_car(D) =:= "h") andalso al_pairp(xa_nth_safe(2, D))) of
            true -> al_cons("pos", al_nth(2, D));
            false -> case (al_truthy(xa_str_in(al_car(D), "g", "m")) andalso
                al_truthy(xa_str_in(al_nth(1, D), "vec", "list", "pvec")) andalso
                al_pairp(xa_nth_safe(2, D))) of
                true -> ["hom", al_car(al_nth(2, D))];
                false -> case (al_truthy(xa_str_in(al_car(D), "g", "m")) andalso
                    (al_nth(1, D) =:= "tuple") andalso
                    al_pairp(xa_nth_safe(2, D))) of
                    true -> al_cons("pos", al_nth(2, D));
                    false -> nil
                end
            end
        end
    end.

%% Element pairs of two known terms of different shapes the checker lets meet: a pair's head and tail against a list,
%% a list against a pair, sequence elements against sequence elements (`xa-nt-gref-seq`: one element type feeds every
%% slot, slots of equal count pair by position, any other slot meets the one element type), and record fields against
%% the value type of a map, either way round.
xa_nt_gref_elems(Da, Dk, Subst, Rem) ->
    case (al_truthy(xa_nt_gref_app_p(Da, "pair")) andalso al_truthy(xa_nt_gref_app_p(Dk, "list"))) of
        true -> [al_cons(al_car(al_nth(2, Da)), al_car(al_nth(2, Dk))) | al_cons(al_cons(xa_nth_safe(1, al_nth(2, Da)), Dk), Rem)];
        false -> case (al_truthy(xa_nt_gref_app_p(Da, "list")) andalso al_truthy(xa_nt_gref_app_p(Dk, "pair"))) of
            true -> [al_cons(al_car(al_nth(2, Da)), al_car(al_nth(2, Dk))) | al_cons(al_cons(Da, xa_nth_safe(1, al_nth(2, Dk))), Rem)];
            false -> case (al_truthy(xa_gtrec_term_p(Da)) andalso al_truthy(xa_nt_gref_app_p(Dk, "map"))) of
                true -> xa_nt_gref_push_pol(
                    xa_gtrec_field_types(xa_gtrec_f_fields(xa_gtrec_flat(Da, Subst)), nil),
                    xa_nth_safe(1, al_nth(2, Dk)),
                    Rem
                );
                false -> case (al_truthy(xa_nt_gref_app_p(Da, "map")) andalso al_truthy(xa_gtrec_term_p(Dk))) of
                    true -> xa_nt_gref_to_each(
                        xa_nth_safe(1, al_nth(2, Da)),
                        xa_gtrec_field_types(xa_gtrec_f_fields(xa_gtrec_flat(Dk, Subst)), nil),
                        Rem
                    );
                    false -> xa_nt_gref_seq_pairs(xa_nt_gref_seq(Da), xa_nt_gref_seq(Dk), Rem)
                end
            end
        end
    end.

%% True for a `("g"/"m" name (args ...))` application of builtin container `name` with at least one argument.
xa_nt_gref_app_p(D, Name) ->
    case al_truthy(xa_str_in(al_car(D), "g", "m")) of
        true ->
            ((al_nth(1, D) =:= Name) andalso al_pairp(xa_nth_safe(2, D)));
        false -> nil
    end.

%% Pairs the element views `sa` (actual) and `sk` (expected) of `xa-nt-gref-elems`.
xa_nt_gref_seq_pairs(Sa, Sk, Rem) ->
    case ((Sa =:= nil orelse Sa =:= []) orelse (Sk =:= nil orelse Sk =:= [])) of
        true -> Rem;
        false -> case (al_car(Sk) =:= "hom") of
            true -> xa_nt_gref_push_pol(al_cdr(Sa), al_nth(1, Sk), Rem);
            false -> case (al_car(Sa) =:= "hom") of
                true -> xa_nt_gref_to_each(al_nth(1, Sa), al_cdr(Sk), Rem);
                false -> case (xa_list_len(al_cdr(Sa)) =:= xa_list_len(al_cdr(Sk))) of
                    true -> xa_nt_gref_zip(al_cdr(Sa), al_cdr(Sk), Rem);
                    false -> Rem
                end
            end
        end
    end.

%% Pushes `(a . k)` for actual term `a` against every expected term `k` of `ks` onto `rem`.
xa_nt_gref_to_each(A, Ks, Rem) ->
    case al_null((is_list(Ks) andalso Ks =/= [])) of
        true -> Rem;
        false -> xa_nt_gref_to_each(A, al_cdr(Ks), al_cons(al_cons(A, al_car(Ks)), Rem))
    end.

%% Pushes the pairs of two term lists, position by position, onto `rem`.
xa_nt_gref_zip(As, Ks, Rem) ->
    case (al_null((is_list(As) andalso As =/= [])) orelse al_null((is_list(Ks) andalso Ks =/= []))) of
        true -> Rem;
        false -> xa_nt_gref_zip(al_cdr(As), al_cdr(Ks), al_cons(al_cons(al_car(As), al_car(Ks)), Rem))
    end.

%% Message 18 in the generic checker: an actual term `ta` flowing into expected term `tk` lets a value of static type
%% `any` reach a refined newtype (`xa-nt-gref-hole`: directly, at a position the terms share, or through the parameter
%% of a function widened to `any`, a bare `fn` or an `any` parameter); returns t when admissible.
xa_nt_gchk_refined(Ta, Tk, State, Dyn) ->
    xa_nt_gchk_refined_in(Ta, Tk, al_at(State, 3), al_car(Dyn)).

%% `xa-nt-gchk-refined` over symbol table `st` and substitution `subst` (the typed-match analysis holds no state).
xa_nt_gchk_refined_in(Ta, Tk, St, Subst) ->
    case ((St =:= nil orelse St =:= []) orelse al_null(xa_sb_has_p(" ?nt", St))) of
        true -> true;
        false ->
            N = xa_nt_gref_hole([al_cons(Ta, Tk)], Subst, St, 0),
            case (N =:= nil orelse N =:= []) of
                true -> true;
                false ->
                    Mp = xa_split_mod_prefix(N),
                    error(("Type error: a value of type any cannot flow into refined newtype " ++ (N ++ ("; construct it with " ++ (al_car(Mp) ++ ("make-" ++ al_cdr(Mp)))))))
            end
    end.

%% `xa-nt-gchk-refined` over argument and parameter term lists.
xa_nt_gchk_refined_args(Args, Exps, State, Dyn) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse
        al_null((is_list(Exps) andalso Exps =/= []))) of
        true -> true;
        false -> _R = xa_nt_gchk_refined(al_car(Args), al_car(Exps), State, Dyn),
        xa_nt_gchk_refined_args(al_cdr(Args), al_cdr(Exps), State, Dyn)
    end.

%% `xa-nt-gchk-refined` of every actual term of `args` against an `any` parameter (a call to an all-`any` signature).
xa_nt_gchk_refined_unk(Args, State, Dyn) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> true;
        false -> _R = xa_nt_gchk_refined(al_car(Args), nil, State, Dyn),
        xa_nt_gchk_refined_unk(al_cdr(Args), State, Dyn)
    end.

%% Message 12 for a newtype predicate read as a value (a bare symbol not bound locally); returns t otherwise.
xa_nt_chk_sym_val(Expr, Env, St) ->
    case (is_atom(Expr) andalso
        (not (Expr =:= nil orelse Expr =:= [])) andalso
        al_truthy(xa_sb_has_p(" ?nt", St)) andalso
        al_null(xa_sb_has_p(al_str(Expr), Env))) of
        true -> xa_nt_chk_pred_value(string:lowercase(al_str(Expr)), St);
        false -> true
    end.

%% Mono-checker newtype rules for one call: `<n>-p` admissibility, nominal equality and refined flow
%% (arguments and the expected result); a module without newtypes returns t at once.
xa_nt_chk_mono_call(Hn, Args, Expr, Env, Exp, State) ->
    St = al_nth(2, State),
    case ((St =:= nil orelse St =:= []) orelse
        al_null(xa_sb_has_p(" ?nt", St)) orelse
        al_truthy(xa_sb_has_p(Hn, Env))) of
        true -> true;
        false ->
            Pn = xa_nt_pred_name(Hn, St),
            Fhit = xa_sb_get_val(Hn, al_nth(1, State)),
            _P = case ((not (Pn =:= nil orelse Pn =:= [])) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_null(al_cdr(Args))) of
                true -> xa_nt_chk_pred_call(Pn, xa_typ_infer_val(al_car(Args), Env, State), St);
                false -> true
            end,
            _E = case (al_truthy(xa_nt_eq_op_p(xa_bi_name(Hn))) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                al_null(al_cdr(al_cdr(Args)))) of
                true ->
                    xa_nt_chk_eq_call(
                        xa_bi_name(Hn),
                        xa_typ_infer_val(al_car(Args), Env, State),
                        xa_typ_infer_val(al_nth(1, Args), Env, State)
                    );
                false -> true
            end,
            case ((Fhit =:= nil orelse Fhit =:= []) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_truthy(xa_nt_coll_op_p(xa_bi_name(Hn)))) of
                true -> xa_nt_chk_coll_call(xa_bi_name(Hn), xa_typ_infer_val(al_car(Args), Env, State), St);
                false -> true
            end
    end.

%% Mono view of one dereferenced generic member term: nominal codes, base codes, `"struct:<n>"`, container heads,
%% `0` for unknown, parametric and unification terms.
xa_nt_gmember_code(T0, St) ->
    case (T0 =:= nil orelse T0 =:= []) of
        true -> 0;
        false -> case (T0 =:= "i64") of
            true -> 1;
            false -> case is_list(T0) of
                true -> T0;
                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "g") andalso is_list(al_nth(1, T0))) of
                    true -> C = xa_nt_code(al_nth(1, T0), St),
                    case (not (C =:= nil orelse C =:= [])) of
                        true -> C;
                        false -> case al_truthy(xa_str_in(al_nth(1, T0), "vec", "list", "pvec", "map", "pair", "tuple")) of
                            true -> al_nth(1, T0);
                            false -> case al_truthy(xa_gtrec_name_p(al_nth(1, T0))) of
                                true -> "map";
                                false -> ("struct:" ++ al_nth(1, T0))
                            end
                        end
                    end;
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                        true -> "fn";
                        false -> 0
                    end
                end
            end
        end
    end.

%% Mono union code of a generic term (members of `("or" ...)` and `("?" x)` flattened, `nil` kept).
xa_nt_gcode(T0, Dyn, St) ->
    D = xa_gtyp_deref(T0, al_car(Dyn)),
    case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?")) of
        true -> ['or' | al_cons("nil", xa_nt_gcode_list([al_nth(1, D)], Dyn, St, nil))];
        false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "or") andalso al_pairp(al_cdr(D))) of
            true -> al_cons('or', xa_nt_gcode_list(al_nth(1, D), Dyn, St, nil));
            false -> xa_nt_gmember_code(D, St)
        end
    end.

%% Member codes of a list of generic terms, flattening nested unions.
xa_nt_gcode_list(Ts, Dyn, St, Acc) ->
    case al_null((is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = xa_nt_gcode(al_car(Ts), Dyn, St),
            xa_nt_gcode_list(
                al_cdr(Ts),
                Dyn,
                St,
                case ((is_list(C) andalso C =/= []) andalso (al_car(C) =:= 'or')) of
                    true -> xa_rev_prepend(al_cdr(C), Acc);
                    false -> al_cons(C, Acc)
                end
            )
    end.

%% Generic-checker newtype rules for one builtin or user call: nominal equality and `<n>-p` admissibility.
xa_nt_gchk_call(Hn, Argc, ArgVals, State, Dyn) ->
    St = al_at(State, 3),
    case ((St =:= nil orelse St =:= []) orelse al_null(xa_sb_has_p(" ?nt", St))) of
        true -> true;
        false -> case ((Argc =:= 2) andalso al_truthy(xa_nt_eq_op_p(Hn))) of
            true -> xa_nt_chk_eq_call(
                Hn,
                xa_nt_geq_code(al_car(ArgVals), Dyn, St),
                xa_nt_geq_code(al_nth(1, ArgVals), Dyn, St)
            );
            false -> case ((Argc =:= 2) andalso ((Hn =:= "apply") orelse (Hn =:= "spawn"))) of
                true -> xa_nt_gchk_apply(al_car(ArgVals), al_nth(1, ArgVals), State, Dyn);
                false -> case ((Argc > 0) andalso
                    al_truthy(xa_nt_coll_op_p(Hn)) andalso
                    al_null(xa_sb_has_p((" ?gfn:" ++ Hn), St))) of
                    true -> xa_nt_chk_coll_call(Hn, xa_nt_gcode(al_car(ArgVals), Dyn, St), St);
                    false -> case ((Argc =:= 1) andalso (not al_null(xa_nt_pred_name(Hn, St)))) of
                        true -> C = xa_nt_gcode(al_car(ArgVals), Dyn, St),
                        xa_nt_chk_pred_call(
                            xa_nt_pred_name(Hn, St),
                            case ((is_list(C) andalso C =/= []) andalso al_truthy(member(0, al_cdr(C)))) of
                                true -> 0;
                                false -> C
                            end,
                            St
                        );
                        false -> true
                    end
                end
            end
        end
    end.

%% Message 18 for `(apply f xs)` and `(spawn f xs)`: an argument list element of unknown type cannot feed a refined
%% newtype parameter of `f`. A heterogeneous list type records its distinct element types, not their positions, so
%% each of them is checked against every parameter; one with no recorded elements holds unknown ones.
xa_nt_gchk_apply(Ft, Lt, State, Dyn) ->
    Df = xa_gtyp_deref(Ft, al_car(Dyn)),
    Dl = xa_gtyp_deref(Lt, al_car(Dyn)),
    Els = case ((is_list(Dl) andalso Dl =/= []) andalso
        (al_car(Dl) =:= "g") andalso
        al_pairp(al_cdr(al_cdr(Dl))) andalso
        al_pairp(al_nth(2, Dl))) of
        true -> [al_car(al_nth(2, Dl))];
        false -> case ((is_list(Dl) andalso Dl =/= []) andalso
            (al_car(Dl) =:= "h") andalso
            al_pairp(xa_nth_safe(2, Dl))) of
            true -> al_nth(2, Dl);
            false -> [nil]
        end
    end,
    case ((is_list(Df) andalso Df =/= []) andalso (al_car(Df) =:= "fn") andalso al_pairp(al_cdr(Df))) of
        true -> xa_nt_gchk_refined_els(Els, al_nth(1, Df), State, Dyn);
        false -> true
    end.

%% `xa-nt-gchk-refined-all` of every possible element type of `els` against the parameter types `exps`.
xa_nt_gchk_refined_els(Els, Exps, State, Dyn) ->
    case al_null((is_list(Els) andalso Els =/= [])) of
        true -> true;
        false -> _R = xa_nt_gchk_refined_all(al_car(Els), Exps, State, Dyn),
        xa_nt_gchk_refined_els(al_cdr(Els), Exps, State, Dyn)
    end.

%% `xa-nt-gchk-refined` of one actual term against every expected term of a list.
xa_nt_gchk_refined_all(Ta, Exps, State, Dyn) ->
    case al_null((is_list(Exps) andalso Exps =/= [])) of
        true -> true;
        false -> _R = xa_nt_gchk_refined(Ta, al_car(Exps), State, Dyn),
        xa_nt_gchk_refined_all(Ta, al_cdr(Exps), State, Dyn)
    end.

%% Equality view of a generic term: an applied newtype with ground arguments keeps them (`(id user)` and
%% `(id order)` are different identities), everything else is `xa-nt-gcode`.
xa_nt_geq_code(T0, Dyn, St) ->
    D = xa_gtyp_deref(T0, al_car(Dyn)),
    case ((is_list(D) andalso D =/= []) andalso
        (al_car(D) =:= "g") andalso
        is_list(al_nth(1, D)) andalso
        al_pairp(al_cdr(al_cdr(D))) andalso
        al_pairp(al_nth(2, D)) andalso
        (not al_null(xa_nt_rep(al_nth(1, D), St)))) of
        true ->
            F = xa_gtyp_fmt_eval(D, al_car(Dyn), nil),
            C = xa_nt_code(al_nth(1, D), St),
            case ((string_find(F, "?", 0) >= 0) orelse (string_find(F, "any", 0) >= 0)) of
                true -> C;
                false -> ("nt:" ++ (xa_nt_strip_struct_pfx(F, "") ++ al_sub(C, (al_len(C) - 2), al_len(C))))
            end;
        false -> xa_nt_gcode(T0, Dyn, St)
    end.

%% Display text with every `struct:` prefix removed.
xa_nt_strip_struct_pfx(S, Acc) ->
    I = string_find(S, "struct:", 0),
    case (I < 0) of
        true -> (Acc ++ S);
        false -> xa_nt_strip_struct_pfx(al_sub(S, (I + 7), al_len(S)), (Acc ++ al_sub(S, 0, I)))
    end.

%% Generic term of a cast's quoted raw type, in the scope of the enclosing generated helper: its own header
%% parameters read as their rigid skolems even where a declared nullary type shares one's name.
xa_nt_gcast_term(Args, State) ->
    St0 = al_at(State, 3),
    Tps = xa_nt_fn_plain_tps(al_at(State, 0), St0),
    xa_gtyp_raw_eval(
        xa_nt_cast_type(Args),
        case (Tps =:= nil orelse Tps =:= []) of
            true -> nil;
            false -> xa_gtyp_skolem_tmap(Tps, nil)
        end,
        St0,
        nil
    ).

%% True for the internal unique wrapper `(__xa_ntu RawNominal BaseBang)`.
xa_nt_ntu_p(T0) ->
    ((is_list(T0) andalso T0 =/= []) andalso
        is_atom(al_car(T0)) andalso
        (not al_null(al_car(T0))) andalso
        (al_str(al_car(T0)) =:= "__xa_ntu") andalso
        al_pairp(al_cdr(T0)) andalso
        al_pairp(al_cdr(al_cdr(T0)))).

%% True for the internal borrow wrapper `(__xa_ntb RawNominal BaseAmp)`.
xa_nt_ntb_p(T0) ->
    ((is_list(T0) andalso T0 =/= []) andalso
        is_atom(al_car(T0)) andalso
        (not al_null(al_car(T0))) andalso
        (al_str(al_car(T0)) =:= "__xa_ntb") andalso
        al_pairp(al_cdr(T0)) andalso
        al_pairp(al_cdr(al_cdr(T0)))).

%% The `&` spelling of an FBIP `!` base (`(!vec i64)` -> `(&vec i64)`, `!strbuf` -> `&strbuf`).
xa_nt_amp_of(B) ->
    H = case (is_list(B) andalso B =/= []) of
        true -> al_car(B);
        false -> B
    end,
    A = al_sym(("&" ++ al_sub(al_str(H), 1, al_len(al_str(H))))),
    case (is_list(B) andalso B =/= []) of
        true -> al_cons(A, al_cdr(B));
        false -> A
    end.

%% Rewrites one newtype reference `raw` (symbol or application of newtype `n`) under prefix `pfx`
%% (`""`, `"!"` or `"&"`), raising messages 14 and 15 for a newtype whose base has no unique form.
xa_nt_rw_ref(N, Raw, Pfx, Stbl) ->
    Rep = xa_nt_rep(N, Stbl),
    Aff = case (is_list(Rep) andalso Rep =/= []) of true -> al_nth(2, Rep); false -> nil end,
    case ((Pfx =:= "!") andalso (Aff =:= nil orelse Aff =:= [])) of
        true -> error(("Type error: !" ++ (N ++ (" is not a unique type: newtype " ++ (N ++ (" erases to " ++ (format_sexp(al_car(Rep)) ++ ", which has no unique form")))))));
        false -> case (Pfx =:= "&") of
            true -> Amp = case (is_list(Rep) andalso Rep =/= []) of
                true -> xa_nt_amp_base(al_car(Rep));
                false -> nil
            end,
            case (Amp =:= nil orelse Amp =:= []) of
                true -> error(("Type error: &" ++ (N ++ (" is not a borrow type: newtype " ++ (N ++ (" erases to " ++ (format_sexp(al_car(Rep)) ++ ", which has no borrowed form")))))));
                false -> ['__xa_ntb', Raw, Amp]
            end;
            false -> case (Aff =:= nil orelse Aff =:= []) of
                true -> Raw;
                false -> ['__xa_ntu', Raw, al_car(Rep)]
            end
        end
    end.

%% The `!` spelling of a plain container base (`f64-vec` -> `!f64-vec`, `(vec str)` -> `(!vec str)`), or nil for a
%% base that is not a symbol or a proper application headed by one.
xa_nt_bang_of(B) ->
    case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
        true -> al_sym(("!" ++ al_str(B)));
        false -> case ((is_list(B) andalso B =/= []) andalso
            al_truthy(xa_asm_proper_list_p(B)) andalso
            is_atom(al_car(B)) andalso
            (not al_null(al_car(B)))) of
            true -> al_cons(al_sym(("!" ++ al_str(al_car(B)))), al_cdr(B));
            false -> nil
        end
    end.

%% The `&` base of a borrowable erased base: the `&` spelling of an affine `!B`, or of a plain `B` whose `!B` is a
%% well-formed unique type (`vec`, `map`, `record`, `strbuf`, a packed vector); nil for a scalar or other base.
xa_nt_amp_base(Raw) ->
    case al_truthy(xa_nt_affine_raw_p(Raw)) of
        true -> xa_nt_amp_of(Raw);
        false ->
            Bang = xa_nt_bang_of(Raw),
            case ((not (Bang =:= nil orelse Bang =:= [])) andalso al_truthy(xa_bor_valid_bang_p(Bang))) of
                true -> xa_nt_amp_of(Bang);
                false -> nil
            end
    end.

%% Newtype name and prefix of a type head symbol (`Buf`, `!Buf`, `&Buf`), as `(n . pfx)`, or nil.
xa_nt_head_ref(H, Stbl) ->
    case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
        true ->
            S = string:lowercase(al_str(H)),
            C0 = case (al_len(S) > 1) of
                true -> al_at(S, 0);
                false -> 0
            end,
            Pfx = case (C0 =:= 33) of
                true -> "!";
                false -> case (C0 =:= 38) of
                    true -> "&";
                    false -> ""
                end
            end,
            N = case (Pfx =:= "") of
                true -> S;
                false -> al_sub(S, 1, al_len(S))
            end,
            case al_null(xa_nt_rep(N, Stbl)) of
                true -> nil;
                false -> al_cons(N, Pfx)
            end;
        false -> nil
    end.

%% Rewrites one raw type: affine and prefixed newtype references become internal wrappers; other applications
%% are rewritten argument by argument.
xa_nt_rw_type(T0, Stbl) ->
    case al_truthy(xa_nt_marker_p(T0)) of
        true -> T0;
        false -> case (al_truthy(xa_nt_ntu_p(T0)) orelse al_truthy(xa_nt_ntb_p(T0))) of
            true -> T0;
            false -> case is_atom(T0) of
                true -> R = xa_nt_head_ref(T0, Stbl),
                case (R =:= nil orelse R =:= []) of
                    true -> T0;
                    false ->
                        xa_nt_rw_ref(
                            al_car(R),
                            case (al_cdr(R) =:= "") of
                                true -> T0;
                                false -> al_sym(al_car(R))
                            end,
                            al_cdr(R),
                            Stbl
                        )
                end;
                false -> case ((is_list(T0) andalso T0 =/= []) andalso al_truthy(xa_asm_proper_list_p(T0))) of
                    true -> R_1 = xa_nt_head_ref(al_car(T0), Stbl),
                    case (R_1 =:= nil orelse R_1 =:= []) of
                        true -> xa_nt_rw_types(T0, Stbl, nil);
                        false ->
                            xa_nt_rw_ref(
                                al_car(R_1),
                                case (al_cdr(R_1) =:= "") of
                                    true -> T0;
                                    false -> al_cons(al_sym(al_car(R_1)), al_cdr(T0))
                                end,
                                al_cdr(R_1),
                                Stbl
                            )
                    end;
                    false -> T0
                end
            end
        end
    end.

%% Type-rewrites each element of a type application.
xa_nt_rw_types(Ts, Stbl, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_nt_rw_types(al_cdr(Ts), Stbl, al_cons(xa_nt_rw_type(al_car(Ts), Stbl), Acc))
    end.

%% Rewrites the type slot of each `(name T ...)` parameter or field spec of a list.
xa_nt_rw_params(Ps, Stbl, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xa_rev_prepend(Acc, Ps);
            false -> case (al_pairp(al_car(Ps)) andalso is_atom(al_car(al_car(Ps))) andalso al_pairp(al_cdr(al_car(Ps)))) of
                true -> P = al_car(Ps),
                xa_nt_rw_params(
                    al_cdr(Ps),
                    Stbl,
                    al_cons([al_car(P) | al_cons(xa_nt_rw_type(al_nth(1, P), Stbl), al_cdr(al_cdr(P)))], Acc)
                );
                false -> xa_nt_rw_params(al_cdr(Ps), Stbl, al_cons(al_car(Ps), Acc))
            end
        end
    end.

%% Rewrites a definition tail `[-> T] body...`: the return type, then the body expressions.
xa_nt_rw_tail(Rest, Stbl) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true -> [al_car(Rest) | al_cons(xa_nt_rw_type(al_nth(1, Rest), Stbl), xa_nt_rw_list(al_cdr(al_cdr(Rest)), Stbl, nil))];
        false -> xa_nt_rw_list(Rest, Stbl, nil)
    end.

%% Rewrites the typed bindings `((x T) e)` (and the legacy `(x T e)` spelling) of a `let` / `let*` and the
%% initializers of all bindings, so an affine `((b Buf) e)` binder becomes `(__xa_ntu ...)` and is tracked as unique.
xa_nt_rw_binds(Bs, Stbl, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Bs) andalso Bs =/= [])) of
            true -> xa_rev_prepend(Acc, Bs);
            false -> case al_truthy(xa_nt_typed_bind_p(al_car(Bs))) of
                true -> B = al_car(Bs),
                Lhs = al_car(B),
                xa_nt_rw_binds(
                    al_cdr(Bs),
                    Stbl,
                    al_cons(al_cons([al_car(Lhs) | al_cons(xa_nt_rw_type(al_nth(1, Lhs), Stbl), xa_nt_rw_list(al_cdr(al_cdr(Lhs)), Stbl, nil))], xa_nt_rw_list(al_cdr(B), Stbl, nil)), Acc)
                );
                false -> case (al_pairp(al_car(Bs)) andalso
                    al_truthy(xa_asm_proper_list_p(al_car(Bs))) andalso
                    (xa_list_len(al_car(Bs)) =:= 3)) of
                    true -> B_1 = al_car(Bs),
                    xa_nt_rw_binds(
                        al_cdr(Bs),
                        Stbl,
                        al_cons([al_car(B_1), xa_nt_rw_type(al_nth(1, B_1), Stbl), xa_nt_rw_expr(al_nth(2, B_1), Stbl)], Acc)
                    );
                    false -> case al_pairp(al_car(Bs)) of
                        true -> xa_nt_rw_binds(al_cdr(Bs), Stbl, al_cons(xa_nt_rw_list(al_car(Bs), Stbl, nil), Acc));
                        false -> xa_nt_rw_binds(al_cdr(Bs), Stbl, al_cons(al_car(Bs), Acc))
                    end
                end
            end
        end
    end.

%% True for a typed `let` / `let*` / `par-let` binding `((name T ...) e)`: a proper 2-element list whose binder is `(symbol T ...)`.
xa_nt_typed_bind_p(B) ->
    case (is_list(B) andalso B =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(B)) of
                true ->
                    case (xa_list_len(B) =:= 2) of
                        true ->
                            case al_pairp(al_car(B)) of
                                true ->
                                    case al_truthy(xa_asm_proper_list_p(al_car(B))) of
                                        true ->
                                            ((xa_list_len(al_car(B)) >= 2) andalso
                                                is_atom(al_car(al_car(B))) andalso
                                                (not al_null(al_car(al_car(B)))));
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

%% Rewrites one form: definitions, lambdas, typed bindings (`let`/`let*`/`par-let`/`bind`/`mv-let`) and struct/ADT fields get their type slots rewritten.
xa_nt_rw_expr(E, Stbl) ->
    Hn = xa_nt_head_name(E),
    case al_null((is_list(E) andalso E =/= [])) of
        true -> E;
        false -> case al_truthy(xa_str_in(Hn, "quote", "quasiquote")) of
            true -> E;
            false -> case (al_truthy(xa_str_in(Hn, "def", "def-", "defun", "defun-local")) andalso
                al_pairp(al_cdr(E)) andalso
                al_pairp(al_cdr(al_cdr(E)))) of
                true -> [al_car(E) | [al_nth(1, E) | al_cons(xa_nt_rw_params(al_nth(2, E), Stbl, nil), xa_nt_rw_tail(al_cdr(al_cdr(al_cdr(E))), Stbl))]];
                false -> case ((Hn =:= "lambda") andalso
                    al_pairp(al_cdr(E)) andalso
                    al_truthy(xa_asm_proper_list_p(al_nth(1, E)))) of
                    true -> [al_car(E) | al_cons(xa_nt_rw_params(al_nth(1, E), Stbl, nil), xa_nt_rw_tail(al_cdr(al_cdr(E)), Stbl))];
                    false -> case (al_truthy(xa_str_in(Hn, "let", "let*", "par-let")) andalso al_pairp(al_cdr(E))) of
                        true -> [al_car(E) | al_cons(xa_nt_rw_binds(al_nth(1, E), Stbl, nil), xa_nt_rw_list(al_cdr(al_cdr(E)), Stbl, nil))];
                        false -> case (al_truthy(xa_str_in(Hn, "bind", "mv-let")) andalso al_pairp(al_cdr(E))) of
                            true -> [al_car(E) | al_cons(xa_nt_rw_params(al_nth(1, E), Stbl, nil), xa_nt_rw_list(al_cdr(al_cdr(E)), Stbl, nil))];
                            false -> case (al_truthy(xa_str_in(Hn, "struct", "defstruct")) andalso
                                al_pairp(al_cdr(E)) andalso
                                al_null(xa_nt_carrier_p(E))) of
                                true -> [al_car(E) | al_cons(al_nth(1, E), xa_nt_rw_params(al_cdr(al_cdr(E)), Stbl, nil))];
                                false -> case (al_truthy(xa_str_in(Hn, "data", "defdata")) andalso
                                    al_pairp(al_cdr(E)) andalso
                                    al_truthy(xa_asm_proper_list_p(E))) of
                                    true -> [al_car(E) | al_cons(al_nth(1, E), xa_nt_rw_variants(al_cdr(al_cdr(E)), Stbl, nil))];
                                    false -> xa_nt_rw_list(E, Stbl, nil)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Rewrites the field types of ADT variants `(V f (g T) ...)` (bare or typed field specs, like struct fields).
xa_nt_rw_variants(Vs, Stbl, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Vs)) andalso al_truthy(xa_asm_proper_list_p(al_car(Vs)))) of
            true -> xa_nt_rw_variants(
                al_cdr(Vs),
                Stbl,
                al_cons(al_cons(al_car(al_car(Vs)), xa_nt_rw_vfields(al_cdr(al_car(Vs)), Stbl, nil)), Acc)
            );
            false -> xa_nt_rw_variants(al_cdr(Vs), Stbl, al_cons(al_car(Vs), Acc))
        end
    end.

%% Variant field entries: typed `(f T)` entries like struct fields, and positional `!N` / `&N` type symbols.
xa_nt_rw_vfields(Fs, Stbl, Acc) ->
    case al_null((is_list(Fs) andalso Fs =/= [])) of
        true -> xa_rev_prepend(Acc, Fs);
        false -> case (is_atom(al_car(Fs)) andalso
            (not al_null(al_car(Fs))) andalso
            (al_len(al_str(al_car(Fs))) > 1) andalso
            ((al_at(al_str(al_car(Fs)), 0) =:= 33) orelse (al_at(al_str(al_car(Fs)), 0) =:= 38))) of
            true -> xa_nt_rw_vfields(al_cdr(Fs), Stbl, al_cons(xa_nt_rw_type(al_car(Fs), Stbl), Acc));
            false -> xa_nt_rw_vfields(al_cdr(Fs), Stbl, al_cons(al_car(xa_nt_rw_params([al_car(Fs)], Stbl, nil)), Acc))
        end
    end.

%% Rewrites each form of a list, keeping an improper tail.
xa_nt_rw_list(Xs, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_rev_prepend(Acc, Xs);
            false -> xa_nt_rw_list(al_cdr(Xs), Stbl, al_cons(xa_nt_rw_expr(al_car(Xs), Stbl), Acc))
        end
    end.

%% Rewrites top-level forms for newtype `!N`/`&N`/affine-`N` wrappers, auto-promoting bare 0-arity type
%% fields on top-level non-carrier `struct`/`defstruct` and `data` declarations before rewriting their types.
xa_nt_rw_top_list(Forms, Stbl, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Forms) andalso Forms =/= [])) of
            true -> xa_rev_prepend(Acc, Forms);
            false -> E = al_car(Forms),
            Hn = xa_nt_head_name(E),
            Ne = case (al_truthy(xa_str_in(Hn, "struct", "defstruct")) andalso
                al_pairp(al_cdr(E)) andalso
                al_truthy(xa_asm_proper_list_p(E)) andalso
                al_null(xa_nt_carrier_p(E))) of
                true -> Tpset = xa_str_list_to_avl(al_nth(2, xa_parse_type_hdr(al_nth(1, E), "Struct error")), nil),
                Fs = xa_mac_rewrite_fields_type_promote(xa_mac_struct_fields_in_with(E, Stbl, Tpset), Stbl, Tpset, nil),
                [al_car(E) | al_cons(al_nth(1, E), xa_nt_rw_params(Fs, Stbl, nil))];
                false -> case (al_truthy(xa_str_in(Hn, "data", "defdata")) andalso
                    al_pairp(al_cdr(E)) andalso
                    al_truthy(xa_asm_proper_list_p(E))) of
                    true -> Tpset_1 = xa_str_list_to_avl(al_nth(2, xa_parse_type_hdr(al_nth(1, E), "Data error")), nil),
                    [al_car(E) | al_cons(al_nth(1, E), xa_nt_rw_top_variants(al_cdr(al_cdr(E)), Stbl, Tpset_1, nil))];
                    false -> xa_nt_rw_expr(E, Stbl)
                end
            end,
            xa_nt_rw_top_list(al_cdr(Forms), Stbl, al_cons(Ne, Acc))
        end
    end.

%% Rewrites top-level ADT variants, auto-promoting bare 0-arity type fields before newtype type rewriting.
xa_nt_rw_top_variants(Vs, Stbl, Tpset, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Vs) andalso Vs =/= [])) of
            true -> xa_rev_prepend(Acc, Vs);
            false -> case (al_pairp(al_car(Vs)) andalso al_truthy(xa_asm_proper_list_p(al_car(Vs)))) of
                true -> Fs = xa_mac_rewrite_fields_type_promote(al_cdr(al_car(Vs)), Stbl, Tpset, nil),
                xa_nt_rw_top_variants(
                    al_cdr(Vs),
                    Stbl,
                    Tpset,
                    al_cons(al_cons(al_car(al_car(Vs)), xa_nt_rw_vfields(Fs, Stbl, nil)), Acc)
                );
                false -> xa_nt_rw_top_variants(al_cdr(Vs), Stbl, Tpset, al_cons(al_car(Vs), Acc))
            end
        end
    end.

%% Rewrites `!N`, `&N` and bare affine `N` in every type slot after newtype collection (fast no-op without newtypes).
xa_nt_rw_forms(Forms, Stbl) ->
    case al_null(xa_sb_has_p(" ?nt", Stbl)) of
        true -> Forms;
        false -> xa_nt_rw_top_list(Forms, Stbl, nil)
    end.

%% Newtype name when `hn` is the field accessor of a borrowable newtype (an affine base, or a plain base with a
%% borrowed form) in stypes `st`, else nil.
xa_nt_affine_acc_name(Hn, Ns, St) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            N = al_car(Ns),
            M = xa_sb_get_val((" ?ntmeta:" ++ N), St),
            Rep = xa_nt_rep(N, St),
            case (is_list(Rep) andalso Rep =/= []) of
                true ->
                    case (is_list(M) andalso M =/= []) of
                        true ->
                            case (Hn =:= (N ++ ("-" ++ al_nth(4, M)))) of
                                true ->
                                    case al_nth(2, Rep) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            (not al_null(xa_nt_amp_base(al_car(Rep))))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> al_car(Ns);
            false -> xa_nt_affine_acc_name(Hn, al_cdr(Ns), St)
        end
    end.

%% True when `a` is one borrowable newtype field accessor call `(<n>-<field> x)` with exactly one operand and
%% its head is not lexically shadowed in `vars`.
xa_nt_proj_step_p(A, St, Vars) ->
    case (is_list(A) andalso A =/= []) of
        true ->
            case is_atom(al_car(A)) of
                true ->
                    case (not al_null(al_car(A))) of
                        true ->
                            case al_pairp(al_cdr(A)) of
                                true ->
                                    case al_null(al_cdr(al_cdr(A))) of
                                        true ->
                                            begin
                                                S = al_str(al_car(A)),
                                                Low = string:lowercase(S),
                                                (al_null(xa_sb_has_p(S, Vars)) andalso
                                                    al_null(xa_sb_has_p(Low, Vars)) andalso
                                                    (not al_null(xa_nt_affine_acc_name(Low, xa_sb_get_val(" ?nt_names", St), St))))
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

%% Variable projected by a chain of unshadowed borrowable newtype field accessors (`(names-val (hi-val h))` -> `h`),
%% or nil.
xa_nt_proj_root(A, St, Vars) ->
    case al_null(xa_nt_proj_step_p(A, St, Vars)) of
        true -> nil;
        false -> case (is_atom(al_nth(1, A)) andalso (not al_null(al_nth(1, A)))) of
            true -> al_nth(1, A);
            false -> xa_nt_proj_root(al_nth(1, A), St, Vars)
        end
    end.

%% True when `a` is a chain of unshadowed borrowable newtype field accessors over one variable: in a borrow position
%% (a read-only builtin operand) it projects that variable in borrow mode instead of consuming it.
xa_nt_proj_call_p(A, St, Vars) ->
    (not al_null(xa_nt_proj_root(A, St, Vars))).

%% Read-only builtin operands with unshadowed borrow-projecting accessor calls replaced by the variable they project.
xa_nt_unproj_args(Args, St, Vars, Acc) ->
    case ((St =:= nil orelse St =:= []) orelse al_null(xa_sb_has_p(" ?nt", St))) of
        true -> Args;
        false -> case al_null((is_list(Args) andalso Args =/= [])) of
            true -> xa_rev_prepend(Acc, Args);
            false -> case al_truthy(xa_nt_proj_call_p(al_car(Args), St, Vars)) of
                true -> xa_nt_unproj_args(al_cdr(Args), St, Vars, al_cons(xa_nt_proj_root(al_car(Args), St, Vars), Acc));
                false -> xa_nt_unproj_args(al_cdr(Args), St, Vars, al_cons(al_car(Args), Acc))
            end
        end
    end.

%% Module qualification of a `!`- or `&`-prefixed type symbol: the name after the prefix is qualified like any type
%% name (`!buf` -> `!bufs/buf` for an imported newtype), while builtin `!vec` / `&vec` forms are kept.
xa_nt_mod_rw_prefixed(Texpr, Tpset, Env) ->
    S = al_str(Texpr),
    Rest = al_sub(S, 1, al_len(S)),
    Q = case (al_truthy(xa_type_fbip_base_p(string:lowercase(Rest))) orelse
        (string:lowercase(Rest) =:= "record")) of
        true -> nil;
        false -> xa_mod_rw_sym(al_sym(Rest), Tpset, true, Env)
    end,
    case ((Q =:= nil orelse Q =:= []) orelse (al_str(Q) =:= Rest)) of
        true -> Texpr;
        false -> al_sym((al_sub(S, 0, 1) ++ al_str(Q)))
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

