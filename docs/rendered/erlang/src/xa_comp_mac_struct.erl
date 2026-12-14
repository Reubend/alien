% [Alien pure view (erlang) | 101 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_str_has_upper_p/3, xa_mac_used_sym/2, xa_mac_used_list/3, xa_mac_used_names/2, xa_mac_gensym_pfx/2, xa_mac_gensym/1, xa_mac_bnds_typed_p/1, xa_mac_bnd_var/1, xa_mac_even_len_p/1, xa_mac_build_map_put/2, xa_mac_has_match_str/3, xa_mac_has_match_loop/1, xa_defun_has_ret_p/1, xa_parse_lambda_hdr/1, xa_sym_bang_p/1, xa_defun_split_cap/1, xa_split_defun_sig/1, xa_ret_pred_head_sym_p/1, xa_ret_user_type_head_p/2, xa_ret_or_union_shape_p/1, xa_ret_or_type_args_loop/2, xa_ret_or_type_union_p/2, xa_ret_pred_head_ctx_p/2, xa_ret_pred_head_p/1, xa_split_ret_refinement_tp/4, xa_split_ret_refinement_in/3, xa_cap_name_valid_p/1, xa_fmt_cap_list_loop/2, xa_parse_one_cap_in/2, xa_parse_cap_list_in/4, xa_parse_fn_cap_spec_in/2, xa_split_defun_contracts/4, xa_wrap_ensures_loop/3, xa_wrap_requires_loop/3, xa_wrap_decreases_loop/3, xa_contract_result_names/3, xa_cc_copy_vec/2, xa_cc_copy_map/1, xa_cc_copy_tag_p/1, xa_cc_borrow_read_p/1, xa_cc_pset_union/2, xa_cc_mut_init_env/3, xa_cc_mut_shadow_syms/2, xa_cc_mut_mark_call/3, xa_cc_mut_seq/5, xa_cc_mut_eval_let/7, xa_cc_mut_eval_letstar/6, xa_cc_mut_eval_cond/6, xa_cc_mut_eval_case/6, xa_cc_mut_eval_or/6, xa_cc_mut_finish_call/6, xa_cc_mut_eval/5, xa_cc_mut_cont/4, xa_cc_any_consumed_free_p/5, xa_cc_copy_bind/3, xa_cc_shared_binds/2, xa_cc_copy_binds_loop/8, xa_cc_copy_binds/7, xa_cc_copy_binds_u/7, xa_cc_any_free_p/3, xa_wrap_contracts_mv_uq/8, xa_mac_params_need_p/1, xa_mac_ret_needs_p/2, xa_mac_top_needs_p/1, xa_mac_field_name/1, xa_mac_field_type_in/3, xa_chk_not_values_type/1, xa_mac_field_texpr_p_in/3, xa_mac_struct_fields_in_with/3, xa_data_str_hash/4, xa_data_alloc_base_loop/3, xa_data_alloc_base_tag/2, xa_mac_struct_ftypes_in/4, xa_mac_struct_rawftypes/2, xa_mac_validate_fields/4, xa_mac_promotable_builtin_p/1, xa_mac_rewrite_fields_type_promote/4, xa_mac_data_build_vmeta_in/8, xa_mac_data_put_vars/5, xa_chk_user_type_name/2, xa_mac_shad_bi_p/1, xa_mac_mark_shad_bi/2, xa_mac_mark_field_shad/4, xa_mac_mark_data_shad/2, xa_mac_bi_sym/2, xa_mac_collect_hdrs/3, xa_mac_collect_bodies/2, xa_mac_collect_structs/2, xa_mac_struct_fnames/2, xa_mac_struct_mk_params/2, xa_mac_struct_update_fields/7, xa_mac_gen_hdr/2, xa_mac_gen_eff_syms/2, xa_mac_gen_caps/1, xa_mac_gen_defun/5, xa_mac_gen_defun_pure/5, xa_mac_struct_field_fns/12, xa_mac_expand_defstruct/3, xa_mac_data_field_fns/10, xa_mac_data_expand_vars/8, xa_mac_expand_data/3]).

%% Scans a string slice for any ASCII uppercase byte (`A`–`Z`) so frontend and macro scanners can skip
%% `string-downcase` on already-lowercase identifiers.
xa_str_has_upper_p(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case ((C >= 65) andalso (C =< 90)) of
                true -> true;
                false -> xa_str_has_upper_p(S, al_wrap((I + 1)), N)
            end
    end.

%% Records any `__xm_`, `__pl_`, or `__th_` symbol (case-insensitively) into the used-name AVL set so
%% macro gensyms never collide with user identifiers.
xa_mac_used_sym(Item, Names) ->
    Raw = al_str(Item),
    N = al_len(Raw),
    case ((N >= 5) andalso
        (al_at(Raw, 0) =:= 95) andalso
        (al_at(Raw, 1) =:= 95) andalso
        (al_at(Raw, 4) =:= 95)) of
        true ->
            Name = string:lowercase(Raw),
            Pfx = al_sub(Name, 0, 5),
            case ((Pfx =:= "__xm_") orelse (Pfx =:= "__pl_") orelse (Pfx =:= "__th_")) of
                true -> xa_avl_put(Name, true, Names);
                false -> Names
            end;
        false -> Names
    end.

%% Inner list-walking step of `xa-mac-used-names` that checks the 5-char `__*_` prefix inline before calling `xa-mac-used-sym`.
xa_mac_used_list(Xs, Rest, Names) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> Hd = al_car(Xs),
        Tl = al_cdr(Xs),
        case is_atom(Hd) of
            true -> Raw = al_str(Hd),
            case ((al_len(Raw) >= 5) andalso
                (al_at(Raw, 0) =:= 95) andalso
                (al_at(Raw, 1) =:= 95) andalso
                (al_at(Raw, 4) =:= 95)) of
                true -> xa_mac_used_list(Tl, Rest, xa_mac_used_sym(Hd, Names));
                false -> xa_mac_used_list(Tl, Rest, Names)
            end;
            false -> case (is_list(Hd) andalso Hd =/= []) of
                true -> xa_mac_used_list(Tl, al_cons(Hd, Rest), Names);
                false -> xa_mac_used_list(Tl, Rest, Names)
            end
        end;
        false -> case is_atom(Xs) of
            true -> Raw_1 = al_str(Xs),
            case ((al_len(Raw_1) >= 5) andalso
                (al_at(Raw_1, 0) =:= 95) andalso
                (al_at(Raw_1, 1) =:= 95) andalso
                (al_at(Raw_1, 4) =:= 95)) of
                true -> xa_mac_used_names(Rest, xa_mac_used_sym(Xs, Names));
                false -> xa_mac_used_names(Rest, Names)
            end;
            false -> xa_mac_used_names(Rest, Names)
        end
    end.

%% Explicit-stack scan recording existing `__xm_`/`__pl_`/`__th_` user symbols so macro gensyms never collide.
xa_mac_used_names(Stk, Names) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Names;
        false ->
            Item = al_car(Stk),
            Rest = al_cdr(Stk),
            case (is_list(Item) andalso Item =/= []) of
                true -> xa_mac_used_list(Item, Rest, Names);
                false -> case is_atom(Item) of
                    true -> Raw = al_str(Item),
                    case ((al_len(Raw) >= 5) andalso
                        (al_at(Raw, 0) =:= 95) andalso
                        (al_at(Raw, 1) =:= 95) andalso
                        (al_at(Raw, 4) =:= 95)) of
                        true -> xa_mac_used_names(Rest, xa_mac_used_sym(Item, Names));
                        false -> xa_mac_used_names(Rest, Names)
                    end;
                    false -> xa_mac_used_names(Rest, Names)
                end
            end
    end.

%% Generates a hygienic macro symbol with the requested prefix, realizing a lazy used-name set on first gensym.
xa_mac_gensym_pfx(Pfx, Gid) ->
    U0 = al_cdr(Gid),
    Used = case ((is_list(U0) andalso U0 =/= []) andalso (al_car(U0) =:= lazy)) of
        true -> xa_mac_used_names(al_cdr(U0), nil);
        false -> U0
    end,
    Name = (Pfx ++ al_str(al_car(Gid))),
    Next = al_cons((al_car(Gid) + 1), Used),
    case al_truthy(xa_avl_get(Name, Used)) of
        true -> xa_mac_gensym_pfx(Pfx, Next);
        false -> al_cons(al_sym(Name), Next)
    end.

%% Generates a fresh `__xm_<n>` hygienic macro temporary symbol.
xa_mac_gensym(Gid) ->
    xa_mac_gensym_pfx("__xm_", Gid).

%% Checks whether a `let`/`let*` binding list contains any typed `((x T) init)` binder needing desugaring.
xa_mac_bnds_typed_p(Bnds) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Bnds)) andalso al_pairp(al_car(al_car(Bnds)))) of
            true -> true;
            false -> xa_mac_bnds_typed_p(al_cdr(Bnds))
        end
    end.

%% Extracts the variable symbol from a plain `(x init)` or typed `((x T) init)` binding entry.
xa_mac_bnd_var(B) ->
    V = al_car(B),
    case (is_list(V) andalso V =/= []) of
        true -> al_car(V);
        false -> V
    end.

%% Tests even list length to recognize `(map k1 v1 ...)` map-literal sugar.
xa_mac_even_len_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_null(al_pairp(al_cdr(Xs))) of
                true -> nil;
                false -> xa_mac_even_len_p(al_cdr(al_cdr(Xs)))
            end
        end
    end.

%% Desugars alternating key/value pairs from `(map ...)` into shadow-proof nested `(__xa_b_map-put ...)` calls.
xa_mac_build_map_put(Kvs, Acc) ->
    case ((Kvs =:= nil orelse Kvs =:= []) orelse al_null(al_cdr(Kvs))) of
        true -> Acc;
        false -> xa_mac_build_map_put(al_cdr(al_cdr(Kvs)), ['__xa_b_map-put', Acc, al_car(Kvs), al_car(al_cdr(Kvs))])
    end.

%% Case-normalized fallback for `xa-mac-has-match-loop` that detects macro-expandable forms on mixed-case
%% or `_`-prefixed heads and resumes the worklist scan.
xa_mac_has_match_str(Hn, Args, Rem) ->
    case ((Hn =:= "match") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "future") orelse
        (Hn =:= "->>") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing")) of
        true -> true;
        false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
            true -> xa_mac_has_match_loop(Rem);
            false -> case ((Hn =:= "map") andalso al_truthy(xa_mac_even_len_p(Args))) of
                true -> true;
                false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                    true -> case al_null((is_list(Args) andalso Args =/= [])) of
                        true -> xa_mac_has_match_loop(Rem);
                        false -> case al_truthy(xa_mac_bnds_typed_p(al_car(Args))) of
                            true -> true;
                            false -> xa_mac_has_match_loop(xa_ffi_push_any(al_cdr(Args), xa_push_mc_rhss_safe(al_car(Args), Rem)))
                        end
                    end;
                    false -> case (Hn =:= "mv-let") of
                        true -> case al_null((is_list(Args) andalso Args =/= [])) of
                            true -> xa_mac_has_match_loop(Rem);
                            false -> xa_mac_has_match_loop(xa_ffi_push_any(al_cdr(Args), Rem))
                        end;
                        false -> case (Hn =:= "lambda") of
                            true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                true -> xa_mac_has_match_loop(Rem);
                                false -> xa_mac_has_match_loop(xa_ffi_push_any(al_nth(4, xa_parse_lambda_hdr(Args)), Rem))
                            end;
                            false -> case (Hn =:= "case") of
                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_mac_has_match_loop(Rem);
                                    false -> xa_mac_has_match_loop(al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)))
                                end;
                                false -> case (Hn =:= "cond") of
                                    true -> xa_mac_has_match_loop(xa_leaf_cond_push(Args, Rem));
                                    false -> case (Hn =:= "__xa_setq") of
                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> xa_mac_has_match_loop(al_cons(al_nth(1, Args), Rem));
                                            false -> xa_mac_has_match_loop(Rem)
                                        end;
                                        false -> xa_mac_has_match_loop(xa_ffi_push_any(Args, Rem))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Fast-path scan detecting whether an AST contains sugar forms (`match`, `bind`, `->>`, quasiquote, typed `let`, etc.).
xa_mac_has_match_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_mac_has_match_loop(Rem);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_mac_has_match_loop(xa_ffi_push_any(Expr, Rem));
                        false -> case al_truthy(xa_str_in(al_str(Hd), "if-some", "when-some", "if-match", "when-match")) of
                            true -> true;
                            false -> case Hd of
                                AlCase_1 when AlCase_1 =:= match; AlCase_1 =:= bind; AlCase_1 =:= 'recv-match'; AlCase_1 =:= 'par-let'; AlCase_1 =:= future; AlCase_1 =:= '->>'; AlCase_1 =:= quasiquote; AlCase_1 =:= unquote; AlCase_1 =:= 'unquote-splicing' -> true;
                                quote -> xa_mac_has_match_loop(Rem);
                                map -> case al_truthy(xa_mac_even_len_p(Args)) of
                                    true -> true;
                                    false -> xa_mac_has_match_loop(xa_ffi_push_any(Args, Rem))
                                end;
                                AlCase_2 when AlCase_2 =:= 'let'; AlCase_2 =:= 'let*' -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_mac_has_match_loop(Rem);
                                    false -> case al_truthy(xa_mac_bnds_typed_p(al_car(Args))) of
                                        true -> true;
                                        false -> xa_mac_has_match_loop(xa_ffi_push_any(al_cdr(Args), xa_push_mc_rhss_safe(al_car(Args), Rem)))
                                    end
                                end;
                                'mv-let' -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_mac_has_match_loop(Rem);
                                    false -> xa_mac_has_match_loop(xa_ffi_push_any(al_cdr(Args), Rem))
                                end;
                                lambda -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_mac_has_match_loop(Rem);
                                    false -> xa_mac_has_match_loop(xa_ffi_push_any(al_nth(4, xa_parse_lambda_hdr(Args)), Rem))
                                end;
                                'case' -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_mac_has_match_loop(Rem);
                                    false -> xa_mac_has_match_loop(al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)))
                                end;
                                'cond' -> xa_mac_has_match_loop(xa_leaf_cond_push(Args, Rem));
                                _ -> Raw = al_str(Hd),
                                N = al_len(Raw),
                                case ((N < 3) orelse (N > 16)) of
                                    true -> xa_mac_has_match_loop(xa_ffi_push_any(Args, Rem));
                                    false ->
                                        case al_at(Raw, 0) of
                                            AlCase_3 when AlCase_3 =:= 95; AlCase_3 =:= 66; AlCase_3 =:= 67; AlCase_3 =:= 70; AlCase_3 =:= 76; AlCase_3 =:= 77; AlCase_3 =:= 80; AlCase_3 =:= 81; AlCase_3 =:= 82; AlCase_3 =:= 85 -> xa_mac_has_match_str(string:lowercase(Raw), Args, Rem);
                                            AlCase_4 when AlCase_4 =:= 98; AlCase_4 =:= 99; AlCase_4 =:= 102; AlCase_4 =:= 108; AlCase_4 =:= 109; AlCase_4 =:= 112; AlCase_4 =:= 113; AlCase_4 =:= 114; AlCase_4 =:= 117 -> case al_truthy(xa_str_has_upper_p(Raw, 1, N)) of
                                                true -> xa_mac_has_match_str(string:lowercase(Raw), Args, Rem);
                                                false -> xa_mac_has_match_loop(xa_ffi_push_any(Args, Rem))
                                            end;
                                            _ -> xa_mac_has_match_loop(xa_ffi_push_any(Args, Rem))
                                        end
                                end
                            end
                        end
                    end
            end
    end.

%% Checks whether a `defun` signature tail begins with `-> <ret-type>` followed by body forms.
xa_defun_has_ret_p(Rest) ->
    ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))).

%% Parses a `lambda` argument tail `(params [-> RetType] body...)` into `(rawps pnames hasret rawret body)`.
xa_parse_lambda_hdr(Args) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> [nil, nil, nil, nil, nil];
        false ->
            Rawps = al_car(Args),
            Pnames = xa_pure_param_names(Rawps, nil),
            Rest = al_cdr(Args),
            Hasret = xa_defun_has_ret_p(Rest),
            Rawret = case al_truthy(Hasret) of
                true -> al_nth(1, Rest);
                false -> nil
            end,
            Body = case al_truthy(Hasret) of
                true -> al_cdr(al_cdr(Rest));
                false -> Rest
            end,
            [Rawps, Pnames, Hasret, Rawret, Body]
    end.

%% Tests whether a datum is a `!`-prefixed annotation symbol (capability or uniqueness).
xa_sym_bang_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Separates an optional `!cap` or `(!c1 !c2)` capability annotation from a `defun` body.
xa_defun_split_cap(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true ->
            C0 = al_car(Rest),
            case al_truthy(xa_sym_bang_p(C0)) of
                true -> [true, C0, al_cdr(Rest)];
                false -> case ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xa_sym_bang_p(al_car(C0)))) of
                    true -> [true, C0, al_cdr(Rest)];
                    false -> [nil, nil, Rest]
                end
            end;
        false -> [nil, nil, Rest]
    end.

%% Parses a `defun` tail after its parameter list into `(has-ret raw-ret has-cap raw-cap body)`.
xa_split_defun_sig(Rest) ->
    Hasret = xa_defun_has_ret_p(Rest),
    Rawret = case al_truthy(Hasret) of
        true -> al_nth(1, Rest);
        false -> nil
    end,
    Afterret = case al_truthy(Hasret) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    Cr = xa_defun_split_cap(Afterret),
    [Hasret, Rawret, al_car(Cr), al_nth(1, Cr), al_nth(2, Cr)].

%% Names a refinement predicate head (`(= result 1)`, `(and ...)`): the vocabulary that tells a refinement
%% apart from a nested type argument in a 2-element return spec.
xa_ret_pred_head_sym_p(Hd) ->
    case is_atom(Hd) of
        true ->
            case (not (Hd =:= nil orelse Hd =:= [])) of
                true ->
                    xa_str_in(
                        string:lowercase(al_str(Hd)),
                        "=",
                        "<",
                        ">",
                        "<=",
                        ">=",
                        "fx=",
                        "fx<",
                        "fx>",
                        "fx<=",
                        "fx>=",
                        "f64=",
                        "f64<",
                        "f64>",
                        "and",
                        "or",
                        "not",
                        "eq",
                        "equal",
                        "null",
                        "pairp",
                        "vecp",
                        "pvecp",
                        "mapp",
                        "numberp",
                        "stringp",
                        "symbolp",
                        "futurep"
                    );
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether `hd` names a declared parameterized user type (a generic struct, ADT, or type alias) in the
%% caller's declaration context `ctx`: `(tbl stbl isstypes)` for the scanner's type table, `(env env)` for
%% module and template rewriting, `(ta sdmap tamap)` for the alias pass, or `nil` (no user types known).
%% The reader folds symbol case, so only the declarations can tell `(Box i64)` from a predicate call.
xa_ret_user_type_head_p(Hd, Ctx) ->
    case ((Ctx =:= nil orelse Ctx =:= []) orelse
        (Hd =:= nil orelse Hd =:= []) orelse
        al_null(is_atom(Hd))) of
        true -> nil;
        false ->
            Nm = string:lowercase(al_str(Hd)),
            K = al_car(Ctx),
            case (K =:= tbl) of
                true -> Td = xa_lookup_tdecl_info(Nm, al_nth(1, Ctx), al_nth(2, Ctx)),
                ((not (Td =:= nil orelse Td =:= [])) andalso
                    is_number(al_nth(1, Td)) andalso
                    (al_nth(1, Td) > 0));
                false -> case (K =:= env) of
                    true -> Ar = xa_mod_type_arity(Hd, al_nth(1, Ctx)),
                    (is_number(Ar) andalso (Ar > 0));
                    false -> case (K =:= ta) of
                        true -> Sh = xa_avl_get(Nm, al_nth(1, Ctx)),
                        Ah = xa_avl_get(Nm, al_nth(2, Ctx)),
                        (((not (Sh =:= nil orelse Sh =:= [])) andalso is_number(al_cdr(Sh)) andalso (al_cdr(Sh) > 0)) orelse
                            ((not (Ah =:= nil orelse Ah =:= [])) andalso
                                al_pairp(al_cdr(Ah)) andalso
                                is_number(al_nth(0, al_cdr(Ah))) andalso
                                (al_nth(0, al_cdr(Ah)) > 0)));
                        false -> nil
                    end
                end
            end
    end.

%% Recognizes the shape of a closed union form `(or T1 T2 ...)`: a proper list with at least two arguments.
xa_ret_or_union_shape_p(P0) ->
    case (is_list(P0) andalso P0 =/= []) of
        true ->
            case is_atom(al_car(P0)) of
                true ->
                    case (not al_null(al_car(P0))) of
                        true ->
                            case (string:lowercase(al_str(al_car(P0))) =:= "or") of
                                true ->
                                    case al_truthy(xa_asm_proper_list_p(P0)) of
                                        true ->
                                            (xa_list_len(al_cdr(P0)) >= 2);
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

%% Explicit-stack check that every pending `(or ...)` argument reads as a type rather than as a predicate call: a bare
%% symbol (`i64`), a quoted symbol literal (`'get`), the nullable `nil` member, a builtin container application, an
%% application of a user type declared in `ctx` (see `xa-ret-user-type-head-p`), or a nested closed union, whose own
%% arguments are pushed in turn.
xa_ret_or_type_args_loop(Stk, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            A = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((A =:= nil orelse A =:= []) orelse is_atom(A)) of
                true -> xa_ret_or_type_args_loop(Rem, Ctx);
                false -> case al_null((is_list(A) andalso A =/= [])) of
                    true -> nil;
                    false -> case al_null(is_atom(al_car(A))) of
                        true -> nil;
                        false -> case al_truthy(xa_ret_or_union_shape_p(A)) of
                            true -> xa_ret_or_type_args_loop(xa_ffi_push_any(al_cdr(A), Rem), Ctx);
                            false -> case al_truthy(xa_sym_type_quote_p(A)) of
                                true -> xa_ret_or_type_args_loop(Rem, Ctx);
                                false -> case al_truthy(xa_ret_pred_head_sym_p(al_car(A))) of
                                    true -> nil;
                                    false -> case (al_truthy(xa_ret_user_type_head_p(al_car(A), Ctx)) orelse
                                        al_truthy(xa_str_in(
                                            string:lowercase(al_str(al_car(A))),
                                            "list",
                                            "vec",
                                            "pvec",
                                            "!vec",
                                            "map",
                                            "!map",
                                            "pair",
                                            "tuple",
                                            "fn",
                                            "?",
                                            "pid",
                                            "future",
                                            "slice",
                                            "i64-vec",
                                            "f64-vec",
                                            "f32-vec",
                                            "i32-vec",
                                            "u8-vec",
                                            "!i64-vec",
                                            "!f64-vec",
                                            "!f32-vec",
                                            "!i32-vec",
                                            "!u8-vec",
                                            "record",
                                            "!record"
                                        ))) of
                                        true -> xa_ret_or_type_args_loop(Rem, Ctx);
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Recognizes a closed union TYPE argument `(or T1 T2 ...)` (nested unions and `nil` members included), so the `or`
%% refinement head never swallows the element type of `-> (<container> (or ...))`.
xa_ret_or_type_union_p(P0, Ctx) ->
    case al_truthy(xa_ret_or_union_shape_p(P0)) of
        true ->
            xa_ret_or_type_args_loop(al_cdr(P0), Ctx);
        false -> nil
    end.

%% Tests whether a 2-element return spec's second item starts with a known refinement predicate head,
%% distinguishing `(list (= x 999))` refinements from nested type arguments like `(list (or i64 str))` and
%% `(list (or (Box i64) str))` (whose user type `ctx` declares; see `xa-ret-user-type-head-p`).
xa_ret_pred_head_ctx_p(P0, Ctx) ->
    case (is_list(P0) andalso P0 =/= []) of
        true ->
            case al_truthy(xa_ret_pred_head_sym_p(al_car(P0))) of
                true ->
                    al_null(xa_ret_or_type_union_p(P0, Ctx));
                false -> nil
            end;
        false -> nil
    end.

%% Context-free `xa-ret-pred-head-ctx-p`, for callers that know no user type declarations.
xa_ret_pred_head_p(P0) ->
    xa_ret_pred_head_ctx_p(P0, nil).

%% Splits a return refinement `(T (pred result ...))` under optional local `tpset` while leaving generic return types intact.
%% A quoted datum is a singleton type, never a predicate: split, `(Port 'foo)` dropped `Port`'s refinement for an
%% always-true `'foo`, and `(i64 'foo)` compiled while every `lambda` return of that shape was rejected.
xa_split_ret_refinement_tp(Rawret, Stbl, Isstypes, Tpset) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_asm_proper_list_p(Rawret)) andalso
        al_pairp(al_cdr(Rawret)) andalso
        al_null(al_cdr(al_cdr(Rawret)))) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_nth(1, Rawret),
            ResIsTp = ((not (Tpset =:= nil orelse Tpset =:= [])) andalso (not al_null(xa_sb_has_p("result", Tpset)))),
            MentRes = case (ResIsTp =:= nil orelse ResIsTp =:= []) of
                true ->
                    xa_ret_mentions_result_p(P0);
                false -> nil
            end,
            case (al_null((is_list(P0) andalso P0 =/= [])) orelse al_truthy(xa_sym_type_quote_p(P0))) of
                true -> [Rawret];
                false -> case is_atom(T0) of
                    true -> Ts = string:lowercase(al_str(T0)),
                    case (al_truthy(xa_xif_lenvec_ret_p(Rawret)) orelse
                        (Ts =:= "values") orelse
                        (Ts =:= "fn") orelse
                        (Ts =:= "struct") orelse
                        (Ts =:= "?") orelse
                        (Ts =:= "tuple") orelse
                        (Ts =:= "record") orelse
                        (Ts =:= "!record")) of
                        true -> [Rawret];
                        false ->
                            Td = xa_lookup_tdecl_info(Ts, Stbl, Isstypes),
                            case ((not (Td =:= nil orelse Td =:= [])) andalso (al_nth(1, Td) > 0)) of
                                true -> case ((al_nth(1, Td) =:= 1) andalso
                                    (MentRes =:= nil orelse MentRes =:= []) andalso
                                    al_truthy(xa_is_type_expr_loop([al_cons(P0, true)], Stbl, Isstypes, Tpset, true, true))) of
                                    true -> [Rawret];
                                    false -> case al_truthy(MentRes) of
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
                                    true -> case (al_truthy(MentRes) orelse al_truthy(xa_ret_pred_head_ctx_p(P0, [tbl, Stbl, Isstypes]))) of
                                        true -> al_cons(T0, P0);
                                        false -> [Rawret]
                                    end;
                                    false -> al_cons(T0, P0)
                                end
                            end
                    end;
                    false -> al_cons(T0, P0)
                end
            end;
        false -> [Rawret]
    end.

%% Splits a return refinement `(T (pred result ...))` while leaving generic return types like `(list T)` intact.
xa_split_ret_refinement_in(Rawret, Stbl, Isstypes) ->
    xa_split_ret_refinement_tp(Rawret, Stbl, Isstypes, nil).

%% Whitelist of valid capability annotation names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`, `actors`,
%% `jit`, `try`, `dyn`, `ffi`).
xa_cap_name_valid_p(Low) ->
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

%% Formats a list of capability symbols into `(!c1 !c2)` syntax for diagnostics and metadata.
xa_fmt_cap_list_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (Acc ++ ")");
        false ->
            Sep = case (al_len(Acc) =:= 1) of
                true -> "";
                false -> " "
            end,
            xa_fmt_cap_list_loop(al_cdr(Xs), (Acc ++ (Sep ++ al_str(al_car(Xs)))))
    end.

%% Validates one `!cap` or declared `!e` effect variable annotation against `effset`, returning `('cap . low)` or `('evar . low)`.
xa_parse_one_cap_in(Sym, Effset) ->
    case al_null(is_atom(Sym)) of
        true -> error(("Unknown capability annotation: " ++ al_str(Sym)));
        false ->
            Raw = al_str(Sym),
            case ((al_len(Raw) < 2) orelse (not (al_at(Raw, 0) =:= 33))) of
                true -> error(("Unknown capability annotation: " ++ Raw));
                false ->
                    Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                    case (Low =:= "pure") of
                        true -> error("Capability error: functions are pure by default; !pure is removed");
                        false -> case al_truthy(xa_cap_name_valid_p(Low)) of
                            true -> al_cons(cap, Low);
                            false -> case ((not (Effset =:= nil orelse Effset =:= [])) andalso al_truthy(xa_sb_has_p(Low, Effset))) of
                                true -> al_cons(evar, Low);
                                false -> error(("Unknown capability annotation: " ++ Raw))
                            end
                        end
                    end
            end
    end.

%% Validates a list of `!cap`/`!e` capability annotations against `effset`, partitioning them into `(caps evars)`.
xa_parse_cap_list_in(Xs, Effset, Caps, Evs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(Caps), lists:reverse(Evs)];
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> error("Unknown capability annotation: invalid capability list");
            false -> Pr = xa_parse_one_cap_in(al_car(Xs), Effset),
            case (al_car(Pr) =:= evar) of
                true -> xa_parse_cap_list_in(al_cdr(Xs), Effset, Caps, al_cons(al_cdr(Pr), Evs));
                false -> xa_parse_cap_list_in(al_cdr(Xs), Effset, al_cons(al_cdr(Pr), Caps), Evs)
            end
        end
    end.

%% Parses a `defun` capability annotation allowing declared effect variables in `effset`, returning `(list (cons caps rawstr) evars)`.
xa_parse_fn_cap_spec_in(C0, Effset) ->
    case is_atom(C0) of
        true -> Pr = xa_parse_one_cap_in(C0, Effset),
        case (al_car(Pr) =:= evar) of
            true -> [al_cons(nil, al_str(C0)), [al_cdr(Pr)]];
            false -> [al_cons([al_cdr(Pr)], al_str(C0)), nil]
        end;
        false -> case (is_list(C0) andalso C0 =/= []) of
            true -> Res = xa_parse_cap_list_in(C0, Effset, nil, nil),
            Caps = al_nth(0, Res),
            Evs = al_nth(1, Res),
            case ((Caps =:= nil orelse Caps =:= []) andalso (Evs =:= nil orelse Evs =:= [])) of
                true -> error("Unknown capability annotation: empty capability list");
                false -> [al_cons(Caps, xa_fmt_cap_list_loop(C0, "(")), Evs]
            end;
            false -> error("Unknown capability annotation: invalid capability spec")
        end
    end.

%% Peels leading `requires`, `ensures`, and `decreases` contract clauses off a function body.
xa_split_defun_contracts(Body, Reqs, Enss, Decs) ->
    case ((is_list(Body) andalso Body =/= []) andalso al_pairp(al_cdr(Body))) of
        true ->
            Form = al_car(Body),
            case ((is_list(Form) andalso Form =/= []) andalso is_atom(al_car(Form))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(Form))),
                    case (Hn =:= "requires") of
                        true -> xa_split_defun_contracts(al_cdr(Body), xa_append_fast(Reqs, al_cdr(Form)), Enss, Decs);
                        false -> case (Hn =:= "ensures") of
                            true -> xa_split_defun_contracts(al_cdr(Body), Reqs, xa_append_fast(Enss, al_cdr(Form)), Decs);
                            false -> case (Hn =:= "decreases") of
                                true -> xa_split_defun_contracts(al_cdr(Body), Reqs, Enss, xa_append_fast(Decs, al_cdr(Form)));
                                false -> [Reqs, Enss, Decs, Body]
                            end
                        end
                    end;
                false -> [Reqs, Enss, Decs, Body]
            end;
        false -> [Reqs, Enss, Decs, Body]
    end.

%% Wraps a return expression in runtime `ensures` checks triggering `__xa_contract_fail` on failure.
xa_wrap_ensures_loop(Revs, Fname, Acc) ->
    case (Revs =:= nil orelse Revs =:= []) of
        true -> Acc;
        false ->
            Msg = ("Contract violation: ensures in " ++ Fname),
            Nacc = ['if', al_car(Revs), Acc, ['__xa_contract_fail', Msg]],
            xa_wrap_ensures_loop(al_cdr(Revs), Fname, Nacc)
    end.

%% Wraps a function body in runtime `requires` precondition checks triggering `__xa_contract_fail`.
xa_wrap_requires_loop(Revs, Fname, Acc) ->
    case (Revs =:= nil orelse Revs =:= []) of
        true -> Acc;
        false ->
            Msg = ("Contract violation: requires in " ++ Fname),
            Nacc = ['if', al_car(Revs), Acc, ['__xa_contract_fail', Msg]],
            xa_wrap_requires_loop(al_cdr(Revs), Fname, Nacc)
    end.

%% Wraps a function body in runtime non-negativity checks for `decreases` termination measures.
xa_wrap_decreases_loop(Revs, Fname, Acc) ->
    case (Revs =:= nil orelse Revs =:= []) of
        true -> Acc;
        false ->
            Msg = ("Contract violation: decreases < 0 in " ++ Fname),
            Nacc = ['if', ['__xa_contract_nonnegative', al_car(Revs), 0], Acc, ['__xa_contract_fail', Msg]],
            xa_wrap_decreases_loop(al_cdr(Revs), Fname, Nacc)
    end.

%% Generates `(result __xa_cr1 ... __xa_cr<N-1>)` binder names for multi-value `ensures` contract checks.
xa_contract_result_names(N, Idx, Acc) ->
    case (Idx >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_contract_result_names(
                N,
                al_wrap((Idx + 1)),
                al_cons(case (Idx =:= 0) of
                    true -> result;
                    false -> al_sym(("__xa_cr" ++ al_str(Idx)))
                end, Acc)
            )
    end.

%% Emits a persistent vector update through the builtin closure, never the FBIP updater.
%% The predicate and nonempty guard make the same-element update total on valid input.
%% A `strbuf` has no `-ref`/`-set` pair and stays appendable when empty, so it is always cloned into a fresh builder
%% from a `strbuf-to-str` snapshot taken through the builtin closure (never the consuming FBIP `strbuf-to-str`).
xa_cc_copy_vec(V, Base) ->
    case (Base =:= "strbuf") of
        true ->
            [
                'if',
                ['__xa_b_strbufp', V],
                ['__xa_b_strbuf-push-str!', ['__xa_b_strbuf-new', 0], ['__xa_b_funcall', '__xa_b_strbuf-to-str', V]],
                V
            ];
        false ->
            Pred = al_sym(("__xa_b_" ++ (Base ++ "p"))),
            Lenop = al_sym(("__xa_b_" ++ (Base ++ "-len"))),
            Refop = al_sym(("__xa_b_" ++ (Base ++ "-ref"))),
            Setop = al_sym(("__xa_b_" ++ (Base ++ "-set"))),
            Idx = case (Base =:= "vec") of
                true -> ['if', ['__xa_b_fx>', [Lenop, V], 1], 1, 0];
                false -> 0
            end,
            [
                'if',
                ['and', [Pred, V], ['__xa_b_fx>', [Lenop, V], 0]],
                ['__xa_b_funcall', Setop, V, Idx, [Refop, V, Idx]],
                V
            ]
    end.

%% Copy the body input, leaving the original handle in scope for `ensures`. Persistent insertion and
%% deletion of a fresh identity key give the body a new HAMT header; its older shared nodes are not FBIP-owned.
xa_cc_copy_map(V) ->
    Key = '__xa_cc_key',
    [
        'if',
        ['__xa_b_mapp', V],
        [
            'let',
            [[Key, [lambda, nil, nil]]],
            ['__xa_b_map-del', ['__xa_b_funcall', '__xa_b_map-put', V, Key, nil], Key]
        ],
        V
    ].

%% Recognizes a contract snapshot wrapper tag `(cc-copy <param-sym>)` carrying the original parameter symbol.
xa_cc_copy_tag_p(Tag) ->
    ((is_list(Tag) andalso Tag =/= []) andalso
        (al_car(Tag) =:= 'cc-copy') andalso
        al_pairp(al_cdr(Tag)) andalso
        is_atom(al_nth(1, Tag))).

%% Recognizes a contract wrapper's shared read `(__xa_uniq nil <param> cc-borrow)` of a `!T` parameter
%% (xa-cc-copy-bind, xa-cc-shared-binds). A `!T` cast of it is a non-copying rebind of the very object an `ensures`
%% reads after the body, so neither the type-annotation strip nor AIR lowering lets that rebind update it in place.
xa_cc_borrow_read_p(E) ->
    ((is_list(E) andalso E =/= []) andalso
        (al_car(E) =:= '__xa_uniq') andalso
        al_pairp(al_cdr(E)) andalso
        al_null(al_nth(1, E)) andalso
        al_pairp(al_cdr(al_cdr(E))) andalso
        is_atom(al_nth(2, E)) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(E)))) andalso
        (al_nth(3, E) =:= 'cc-borrow') andalso
        al_null(al_cdr(al_cdr(al_cdr(al_cdr(E)))))).

%% Unions two parameter-provenance string lists without duplicates.
xa_cc_pset_union(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> case al_truthy(xa_air_dual_str_mem_p(al_car(A), B)) of
                true -> xa_cc_pset_union(al_cdr(A), B);
                false -> xa_cc_pset_union(al_cdr(A), al_cons(al_car(A), B))
            end
        end
    end.

%% Initializes provenance env mapping each `!T` parameter name to `(name)` and non-unique params to `nil`.
xa_cc_mut_init_env(Params, Pu, Env) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Env;
        false ->
            Nm = al_str(al_car(Params)),
            U = case (is_list(Pu) andalso Pu =/= []) of
                true -> al_car(Pu);
                false -> nil
            end,
            Rpu = case (is_list(Pu) andalso Pu =/= []) of
                true -> al_cdr(Pu);
                false -> nil
            end,
            xa_cc_mut_init_env(
                al_cdr(Params),
                Rpu,
                xa_avl_put(
                    Nm,
                    case al_truthy(U) of
                        true -> [Nm];
                        false -> nil
                    end,
                    Env
                )
            )
    end.

%% Shadows a list of local binder symbols in provenance `env` by mapping each to `nil`.
xa_cc_mut_shadow_syms(Syms, Env) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Env;
        false -> xa_cc_mut_shadow_syms(al_cdr(Syms), xa_avl_put(al_str(al_car(Syms)), nil, Env))
    end.

%% Marks parameter provenances for every argument passed to a callee's `!T` parameter slot.
xa_cc_mut_mark_call(Pvals, Pu, Mut) ->
    case ((Pvals =:= nil orelse Pvals =:= []) orelse (Pu =:= nil orelse Pu =:= [])) of
        true -> Mut;
        false ->
            Mut1 = case is_list(al_car(Pu)) of
                true -> xa_str_list_to_avl(al_car(Pvals), Mut);
                false -> Mut
            end,
            xa_cc_mut_mark_call(al_cdr(Pvals), al_cdr(Pu), Mut1)
    end.

%% Evaluates a sequence of forms in the contract mutation-provenance scan, forwarding only the final provenance.
xa_cc_mut_seq(Forms, Env, Mut, Kstk, State) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
        false -> case al_null(al_cdr(Forms)) of
            true -> xa_cc_mut_eval(al_car(Forms), Env, Mut, Kstk, State);
            false -> xa_cc_mut_eval(al_car(Forms), Env, Mut, al_cons([seq, al_cdr(Forms), Env], Kstk), State)
        end
    end.

%% Starts parallel `let` provenance evaluation, binding all evaluated RHS provenances before scanning `body`.
xa_cc_mut_eval_let(Bnds, Body, Oenv, Cenv, Mut, Kstk, State) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_cc_mut_seq(Body, Cenv, Mut, Kstk, State);
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse al_null(al_pairp(al_cdr(B0)))) of
                true -> xa_cc_mut_eval_let(al_cdr(Bnds), Body, Oenv, Cenv, Mut, Kstk, State);
                false ->
                    xa_cc_mut_eval(
                        al_nth(1, B0),
                        Oenv,
                        Mut,
                        al_cons(['let-bnd', al_str(xa_mac_bnd_var(B0)), al_cdr(Bnds), Body, Oenv, Cenv], Kstk),
                        State
                    )
            end
    end.

%% Starts sequential `let*` provenance evaluation, extending `cenv` after each binding RHS.
xa_cc_mut_eval_letstar(Bnds, Body, Cenv, Mut, Kstk, State) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_cc_mut_seq(Body, Cenv, Mut, Kstk, State);
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse al_null(al_pairp(al_cdr(B0)))) of
                true -> xa_cc_mut_eval_letstar(al_cdr(Bnds), Body, Cenv, Mut, Kstk, State);
                false ->
                    xa_cc_mut_eval(
                        al_nth(1, B0),
                        Cenv,
                        Mut,
                        al_cons(['letstar-bnd', al_str(xa_mac_bnd_var(B0)), al_cdr(Bnds), Body, Cenv], Kstk),
                        State
                    )
            end
    end.

%% Evaluates `cond` clauses in the mutation-provenance scan, unioning all arm provenances.
xa_cc_mut_eval_cond(Cls, Env, Acc, Mut, Kstk, State) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_cc_mut_cont(Acc, Mut, Kstk, State);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_cc_mut_eval_cond(al_cdr(Cls), Env, Acc, Mut, Kstk, State);
                false -> xa_cc_mut_eval(al_car(Cl), Env, Mut, al_cons(['cond-tst', Cl, al_cdr(Cls), Env, Acc], Kstk), State)
            end
    end.

%% Evaluates `case` clauses in the mutation-provenance scan, unioning all arm provenances.
xa_cc_mut_eval_case(Cls, Env, Acc, Mut, Kstk, State) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_cc_mut_cont(Acc, Mut, Kstk, State);
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> xa_cc_mut_eval_case(al_cdr(Cls), Env, Acc, Mut, Kstk, State);
                false -> xa_cc_mut_seq(al_cdr(Cl), Env, Mut, al_cons(['case-cl', al_cdr(Cls), Env, Acc], Kstk), State)
            end
    end.

%% Evaluates `or` operands left-to-right in the mutation-provenance scan, unioning their provenances.
xa_cc_mut_eval_or(Args, Env, Acc, Mut, Kstk, State) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_cc_mut_cont(Acc, Mut, Kstk, State);
        false -> xa_cc_mut_eval(al_car(Args), Env, Mut, al_cons(['or-arg', al_cdr(Args), Env, Acc], Kstk), State)
    end.

%% Applies callee `!T` parameter and FBIP updater mutation effects once all call arguments are evaluated. The updated
%% container of an in-place SIMD/beam builtin (xa-uq-ro-upd-idx) counts as mutated like a `put`/`*-set` target.
xa_cc_mut_finish_call(Hn, Pvals, Env, Mut, Kstk, State) ->
    IsBi = xa_bi_alias_p(Hn),
    Bhn = case al_truthy(IsBi) of
        true -> xa_bi_name(Hn);
        false -> Hn
    end,
    Funs = al_nth(0, State),
    case ((IsBi =:= nil orelse IsBi =:= []) andalso (not al_null(xa_sb_has_p(Hn, Env)))) of
        true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
        false ->
            Frec = case al_truthy(IsBi) of
                true -> nil;
                false ->
                    Fh0 = xa_sb_get_val(Hn, Funs),
                    case (Fh0 =:= nil orelse Fh0 =:= []) of
                        true -> xa_sb_get_val(string:lowercase(Hn), Funs);
                        false -> Fh0
                    end
            end,
            case (not (Frec =:= nil orelse Frec =:= [])) of
                true ->
                    Utbl = al_nth(1, State),
                    Uhit = xa_uq_utbl_get(Hn, Utbl),
                    Pu = case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
                        true -> nil;
                        false -> al_car(al_cdr(Uhit))
                    end,
                    Mut1 = xa_cc_mut_mark_call(Pvals, Pu, Mut),
                    xa_cc_mut_cont(nil, Mut1, Kstk, State);
                false ->
                    Argc = xa_list_len(Pvals),
                    Tidx0 = xa_uq_upd_target_idx(Bhn, Argc),
                    Tidx = case (Tidx0 >= 0) of
                        true -> Tidx0;
                        false -> xa_uq_ro_upd_idx(Bhn, Argc)
                    end,
                    case (Tidx >= 0) of
                        true -> Tp = al_nth(Tidx, Pvals),
                        xa_cc_mut_cont(Tp, xa_str_list_to_avl(Tp, Mut), Kstk, State);
                        false -> case ((Bhn =:= "send") andalso (xa_list_len(Pvals) =:= 2)) of
                            true -> xa_cc_mut_cont(nil, xa_str_list_to_avl(al_nth(1, Pvals), Mut), Kstk, State);
                            false -> xa_cc_mut_cont(nil, Mut, Kstk, State)
                        end
                    end
            end
    end.

%% Explicit-stack provenance evaluator tracking which `!T` parameters reach an FBIP updater or `!T` callee slot.
xa_cc_mut_eval(Expr, Env, Mut, Kstk, State) ->
    case ((Expr =:= nil orelse Expr =:= []) orelse
        is_number(Expr) orelse
        is_list(Expr) orelse
        (Expr =:= true)) of
        true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
        false -> case is_atom(Expr) of
            true -> xa_cc_mut_cont(xa_sb_get_val(al_str(Expr), Env), Mut, Kstk, State);
            false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
                false -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                case al_null(is_atom(Hd)) of
                    true -> xa_cc_mut_seq(Expr, Env, Mut, al_cons(['discard-nil'], Kstk), State);
                    false ->
                        Hn = al_str(Hd),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit") orelse (Hn =:= "function")) of
                            true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
                            false -> case (Hn =:= "__xa_uniq") of
                                true -> case al_pairp(al_cdr(Args)) of
                                    true -> xa_cc_mut_eval(al_nth(1, Args), Env, Mut, Kstk, State);
                                    false -> xa_cc_mut_cont(nil, Mut, Kstk, State)
                                end;
                                false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena") orelse (Hn =:= "and")) of
                                    true -> xa_cc_mut_seq(Args, Env, Mut, Kstk, State);
                                    false -> case (Hn =:= "or") of
                                        true -> xa_cc_mut_eval_or(Args, Env, nil, Mut, Kstk, State);
                                        false -> case (Hn =:= "let") of
                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
                                                false -> xa_cc_mut_eval_let(al_car(Args), al_cdr(Args), Env, Env, Mut, Kstk, State)
                                            end;
                                            false -> case (Hn =:= "let*") of
                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                    true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
                                                    false -> xa_cc_mut_eval_letstar(al_car(Args), al_cdr(Args), Env, Mut, Kstk, State)
                                                end;
                                                false -> case (Hn =:= "mv-let") of
                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                        al_null(al_pairp(al_cdr(Args))) orelse
                                                        al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                                        true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
                                                        false ->
                                                            xa_cc_mut_eval(
                                                                al_nth(1, Args),
                                                                Env,
                                                                Mut,
                                                                al_cons([mvlet, al_car(Args), al_cdr(al_cdr(Args)), Env], Kstk),
                                                                State
                                                            )
                                                    end;
                                                    false -> case (Hn =:= "lambda") of
                                                        true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                            true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
                                                            false ->
                                                                Lh = xa_parse_lambda_hdr(Args),
                                                                Lenv = xa_cc_mut_shadow_syms(al_nth(1, Lh), Env),
                                                                xa_cc_mut_seq(al_nth(4, Lh), Lenv, Mut, al_cons(['discard-nil'], Kstk), State)
                                                        end;
                                                        false -> case (Hn =:= "__xa_while") of
                                                            true -> xa_cc_mut_seq(Args, Env, Mut, al_cons(['discard-nil'], Kstk), State);
                                                            false -> case (Hn =:= "__xa_setq") of
                                                                true -> case al_pairp(al_cdr(Args)) of
                                                                    true -> xa_cc_mut_eval(al_nth(1, Args), Env, Mut, Kstk, State);
                                                                    false -> xa_cc_mut_cont(nil, Mut, Kstk, State)
                                                                end;
                                                                false -> case (Hn =:= "if") of
                                                                    true -> Argc = xa_list_len(Args),
                                                                    case ((Argc < 2) orelse (Argc > 3)) of
                                                                        true -> xa_cc_mut_seq(Args, Env, Mut, al_cons(['discard-nil'], Kstk), State);
                                                                        false ->
                                                                            xa_cc_mut_eval(
                                                                                al_car(Args),
                                                                                Env,
                                                                                Mut,
                                                                                al_cons([
                                                                                    'if-thn',
                                                                                    al_nth(1, Args),
                                                                                    case (Argc =:= 3) of
                                                                                        true -> al_nth(2, Args);
                                                                                        false -> nil
                                                                                    end,
                                                                                    (Argc =:= 3),
                                                                                    Env
                                                                                ], Kstk),
                                                                                State
                                                                            )
                                                                    end;
                                                                    false -> case (Hn =:= "cond") of
                                                                        true -> xa_cc_mut_eval_cond(Args, Env, nil, Mut, Kstk, State);
                                                                        false -> case (Hn =:= "case") of
                                                                            true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                                true -> xa_cc_mut_cont(nil, Mut, Kstk, State);
                                                                                false -> xa_cc_mut_eval(al_car(Args), Env, Mut, al_cons(['case-key', al_cdr(Args), Env], Kstk), State)
                                                                            end;
                                                                            false -> case ((Hn =:= "catch-return") orelse
                                                                                (Hn =:= "return-val") orelse
                                                                                (Hn =:= "values") orelse
                                                                                (Hn =:= "__xa_par_run") orelse
                                                                                (Hn =:= "__xa_future") orelse
                                                                                (Hn =:= "__xa_par_vec") orelse
                                                                                (Hn =:= "__xa_par_ref")) of
                                                                                true -> xa_cc_mut_seq(Args, Env, Mut, al_cons(['discard-nil'], Kstk), State);
                                                                                false -> case (Args =:= nil orelse Args =:= []) of
                                                                                    true -> xa_cc_mut_finish_call(Hn, nil, Env, Mut, Kstk, State);
                                                                                    false -> xa_cc_mut_eval(
                                                                                        al_car(Args),
                                                                                        Env,
                                                                                        Mut,
                                                                                        al_cons(['call-arg', Hn, nil, al_cdr(Args), Env], Kstk),
                                                                                        State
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
                                end
                            end
                        end
                end
            end
        end
    end.

%% Continuation machine for `xa-cc-mut-eval`, returning `(provenance . mutated-param-set)` when `kstk` empties.
xa_cc_mut_cont(Pval, Mut, Kstk, State) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Pval, Mut);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= seq) of
                true -> xa_cc_mut_seq(al_nth(1, Fr), al_nth(2, Fr), Mut, Rem, State);
                false -> case (Kind =:= 'discard-nil') of
                    true -> xa_cc_mut_cont(nil, Mut, Rem, State);
                    false -> case (Kind =:= 'let-bnd') of
                        true -> Nenv = xa_avl_put(al_nth(1, Fr), Pval, al_nth(5, Fr)),
                        xa_cc_mut_eval_let(al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr), Nenv, Mut, Rem, State);
                        false -> case (Kind =:= 'letstar-bnd') of
                            true -> Nenv_1 = xa_avl_put(al_nth(1, Fr), Pval, al_nth(4, Fr)),
                            xa_cc_mut_eval_letstar(al_nth(2, Fr), al_nth(3, Fr), Nenv_1, Mut, Rem, State);
                            false -> case (Kind =:= mvlet) of
                                true -> Nenv_2 = xa_cc_mut_shadow_syms(al_nth(1, Fr), al_nth(3, Fr)),
                                xa_cc_mut_seq(al_nth(2, Fr), Nenv_2, Mut, Rem, State);
                                false -> case (Kind =:= 'if-thn') of
                                    true -> xa_cc_mut_eval(
                                        al_nth(1, Fr),
                                        al_nth(4, Fr),
                                        Mut,
                                        al_cons(['if-els', al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                                        State
                                    );
                                    false -> case (Kind =:= 'if-els') of
                                        true -> case al_truthy(al_nth(2, Fr)) of
                                            true -> xa_cc_mut_eval(al_nth(1, Fr), al_nth(3, Fr), Mut, al_cons(['if-done', Pval], Rem), State);
                                            false -> xa_cc_mut_cont(Pval, Mut, Rem, State)
                                        end;
                                        false -> case (Kind =:= 'if-done') of
                                            true -> xa_cc_mut_cont(xa_cc_pset_union(al_nth(1, Fr), Pval), Mut, Rem, State);
                                            false -> case (Kind =:= 'cond-tst') of
                                                true -> Cl = al_nth(1, Fr),
                                                case al_pairp(al_cdr(Cl)) of
                                                    true ->
                                                        xa_cc_mut_seq(
                                                            al_cdr(Cl),
                                                            al_nth(3, Fr),
                                                            Mut,
                                                            al_cons(['cond-arm', al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                                                            State
                                                        );
                                                    false ->
                                                        xa_cc_mut_eval_cond(
                                                            al_nth(2, Fr),
                                                            al_nth(3, Fr),
                                                            xa_cc_pset_union(al_nth(4, Fr), Pval),
                                                            Mut,
                                                            Rem,
                                                            State
                                                        )
                                                end;
                                                false -> case (Kind =:= 'cond-arm') of
                                                    true -> xa_cc_mut_eval_cond(
                                                        al_nth(1, Fr),
                                                        al_nth(2, Fr),
                                                        xa_cc_pset_union(al_nth(3, Fr), Pval),
                                                        Mut,
                                                        Rem,
                                                        State
                                                    );
                                                    false -> case (Kind =:= 'case-key') of
                                                        true -> xa_cc_mut_eval_case(al_nth(1, Fr), al_nth(2, Fr), nil, Mut, Rem, State);
                                                        false -> case (Kind =:= 'case-cl') of
                                                            true -> xa_cc_mut_eval_case(
                                                                al_nth(1, Fr),
                                                                al_nth(2, Fr),
                                                                xa_cc_pset_union(al_nth(3, Fr), Pval),
                                                                Mut,
                                                                Rem,
                                                                State
                                                            );
                                                            false -> case (Kind =:= 'or-arg') of
                                                                true -> xa_cc_mut_eval_or(
                                                                    al_nth(1, Fr),
                                                                    al_nth(2, Fr),
                                                                    xa_cc_pset_union(al_nth(3, Fr), Pval),
                                                                    Mut,
                                                                    Rem,
                                                                    State
                                                                );
                                                                false -> Ndone = al_cons(Pval, al_nth(2, Fr)),
                                                                Todo = al_nth(3, Fr),
                                                                Env = al_nth(4, Fr),
                                                                case (Todo =:= nil orelse Todo =:= []) of
                                                                    true -> xa_cc_mut_finish_call(al_nth(1, Fr), lists:reverse(Ndone), Env, Mut, Rem, State);
                                                                    false ->
                                                                        xa_cc_mut_eval(
                                                                            al_car(Todo),
                                                                            Env,
                                                                            Mut,
                                                                            al_cons(['call-arg', al_nth(1, Fr), Ndone, al_cdr(Todo), Env], Rem),
                                                                            State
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
                end
            end
    end.

%% Checks whether any unique parameter appearing free in `ensures` was consumed in the body.
xa_cc_any_consumed_free_p(Params, Pu, Dead, Free, Uid) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Pu =:= nil orelse Pu =:= [])) of
        true -> nil;
        false -> case (al_truthy(al_car(Pu)) andalso
            al_truthy(xa_uq_dead_has_p(Uid, Dead)) andalso
            al_truthy(xa_sb_has_p(al_str(al_car(Params)), Free))) of
            true -> true;
            false -> xa_cc_any_consumed_free_p(al_cdr(Params), al_cdr(Pu), Dead, Free, al_wrap((Uid + 1)))
        end
    end.

%% Give the body a private input when it may mutate a handle, keeping the original alive for `ensures`.
%% Non-mutating moves only rebind ownership so pointer identity `(eq result p)` is preserved.
xa_cc_copy_bind(P, Base, CopyP) ->
    V = '__xa_cc_input',
    Borrow = ['__xa_uniq', nil, P, 'cc-borrow'],
    Input = case al_truthy(CopyP) of
        true ->
            [
                'let',
                [[V, Borrow]],
                case (Base =:= "map") of
                    true -> xa_cc_copy_map(V);
                    false -> xa_cc_copy_vec(V, Base)
                end
            ];
        false -> Borrow
    end,
    [P, ['__xa_uniq', Base, Input, ['cc-copy', P]]].

%% Rebind postcondition inputs as shared. Even an update in a predicate must not mutate the original
%% handle or any HAMT nodes the body retained from it.
xa_cc_shared_binds(Copies, Acc) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(al_car(Copies)),
            xa_cc_shared_binds(al_cdr(Copies), al_cons([P, ['__xa_uniq', nil, P, 'cc-borrow']], Acc))
    end.

%% Copies only array/map values that may be mutated in place; non-mutating moves and direct returns only rebind ownership.
%% Postconditions still see the entry value and run after the body, in their original order.
xa_cc_copy_binds_loop(Params, Pu, Dead, Val, Free, Mut, Uid, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Pu =:= nil orelse Pu =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            Base = al_car(Pu),
            Ps = al_str(P),
            Consumed = xa_uq_dead_has_p(Uid, Dead),
            Returned = ((is_list(Val) andalso Val =/= []) andalso
                (al_car(Val) =:= uvar) andalso
                (Uid =:= al_nth(2, Val))),
            CopyP = (not al_null(xa_sb_has_p(Ps, Mut))),
            Next = case (al_truthy(Base) andalso
                (al_truthy(Consumed) orelse al_truthy(Returned)) andalso
                al_truthy(xa_sb_has_p(Ps, Free))) of
                true -> al_cons(xa_cc_copy_bind(P, Base, CopyP), Acc);
                false -> Acc
            end,
            xa_cc_copy_binds_loop(al_cdr(Params), al_cdr(Pu), Dead, Val, Free, Mut, al_wrap((Uid + 1)), Next)
    end.

%% Reuse the affine checker (including lexical shadowing and callee ownership) to detect moves and
%% potential in-place mutations in the body.
xa_cc_copy_binds(Fname, Params, Pu0, Enss, Body, Results, State) ->
    Pu = xa_bor_uniq_only(Pu0),
    xa_cc_copy_binds_u(Fname, Params, Pu, Enss, Body, Results, State).

%% Worker of `xa-cc-copy-binds` over the owned (`!T`) slots only: a `&` borrow parameter is never mutated by its
%% callee, so a postcondition reading it needs no pre-state copy.
xa_cc_copy_binds_u(Fname, Params, Pu, Enss, Body, Results, State) ->
    case (Pu =:= nil orelse Pu =:= []) of
        true -> nil;
        false ->
            Pset = xa_o2_uniq_param_names(Params, Pu, nil),
            Bnd = xa_sym_set_add_list(Results, nil),
            Free = al_car(xa_free_vars_loop(xa_push_exprs_with(Bnd, nil, Enss), Pset, nil, nil)),
            case al_null(xa_cc_any_free_p(Params, Pu, Free)) of
                true -> nil;
                false ->
                    Bp = xa_uq_bind_params(Params, Pu, nil, 1),
                    Env = [al_car(Bp), 0, 0, 0],
                    R = xa_uq_eval_seq(
                        Body,
                        Env,
                        [nil],
                        al_cdr(Bp),
                        nil,
                        [al_nth(0, State), al_nth(1, State), al_nth(2, State), Fname, al_nth(3, State)]
                    ),
                    Dead = al_nth(1, R),
                    Mut = case al_truthy(xa_cc_any_consumed_free_p(Params, Pu, Dead, Free, 1)) of
                        true -> al_cdr(xa_cc_mut_seq(Body, xa_cc_mut_init_env(Params, Pu, nil), nil, nil, State));
                        false -> nil
                    end,
                    xa_cc_copy_binds_loop(Params, Pu, Dead, al_car(R), Free, Mut, 1, nil)
            end
    end.

%% Skip the ownership walk when no unique parameter appears free in a postcondition.
xa_cc_any_free_p(Params, Pu, Free) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Pu =:= nil orelse Pu =:= [])) of
        true -> nil;
        false -> case (al_truthy(al_car(Pu)) andalso al_truthy(xa_sb_has_p(al_str(al_car(Params)), Free))) of
            true -> true;
            false -> xa_cc_any_free_p(al_cdr(Params), al_cdr(Pu), Free)
        end
    end.

%% Lower runtime checks without moving postcondition evaluation across the body, guards, or earlier clauses.
xa_wrap_contracts_mv_uq(Fname, Reqs, Enss, Decs, Body, Retcnt, Copies, Runiq) ->
    Body1 = case (Enss =:= nil orelse Enss =:= []) of
        true -> Body;
        false ->
            Bexpr0 = case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ['let' | al_cons(nil, Body)]
            end,
            Ncap = case (Retcnt > 8) of
                true -> 8;
                false -> Retcnt
            end,
            Results = case (Ncap =< 1) of
                true -> nil;
                false -> xa_contract_result_names(Ncap, 0, nil)
            end,
            Input = case (Copies =:= nil orelse Copies =:= []) of
                true -> Bexpr0;
                false -> ['let', Copies, Bexpr0]
            end,
            Bexpr = case ((Ncap =< 1) andalso (not (Runiq =:= nil orelse Runiq =:= []))) of
                true -> ['__xa_uniq', Runiq, Input];
                false -> Input
            end,
            RetExpr = case (Ncap =< 1) of
                true -> result;
                false -> al_cons(values, Results)
            end,
            Checks0 = xa_wrap_ensures_loop(lists:reverse(Enss), Fname, RetExpr),
            Checks = case (Copies =:= nil orelse Copies =:= []) of
                true -> Checks0;
                false -> ['let', xa_cc_shared_binds(Copies, nil), Checks0]
            end,
            case (Ncap =< 1) of
                true -> [['let', [[result, Bexpr]], Checks]];
                false -> [['mv-let', Results, Bexpr, Checks]]
            end
    end,
    Body2 = case (Decs =:= nil orelse Decs =:= []) of
        true -> Body1;
        false ->
            Inner1 = case al_null(al_cdr(Body1)) of
                true -> al_car(Body1);
                false -> ['let' | al_cons(nil, Body1)]
            end,
            [xa_wrap_decreases_loop(lists:reverse(Decs), Fname, Inner1)]
    end,
    case (Reqs =:= nil orelse Reqs =:= []) of
        true -> Body2;
        false ->
            Inner2 = case al_null(al_cdr(Body2)) of
                true -> al_car(Body2);
                false -> ['let' | al_cons(nil, Body2)]
            end,
            [xa_wrap_requires_loop(lists:reverse(Reqs), Fname, Inner2)]
    end.

%% Checks whether any typed parameter default expression contains macro/sugar forms needing expansion.
xa_mac_params_need_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                true ->
                    case al_truthy(xa_mac_has_match_loop([al_nth(2, P)])) of
                        true -> true;
                        false -> xa_mac_params_need_p(al_cdr(Ps))
                    end;
                false -> xa_mac_params_need_p(al_cdr(Ps))
            end
    end.

%% Checks whether a compound return-type or refinement expression contains sugar forms needing expansion.
xa_mac_ret_needs_p(Hasret, Rawret) ->
    case (Hasret =:= nil orelse Hasret =:= []) of
        true -> nil;
        false -> case (is_list(Rawret) andalso Rawret =/= []) of
            true -> xa_mac_has_match_loop([Rawret]);
            false -> nil
        end
    end.

%% Whole-program fast path deciding whether the struct/data/match/sugar expansion pass can be skipped. A `defun` /
%% `defun-local` carrying refinement syntax (`xa-ref-needs-p`) needs it too: the pass runs `xa-ref-desugar`, and a
%% module a user-macro expansion had already flattened into `defun`s skipped it, so every inline spec failed.
xa_mac_top_needs_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> Hn = string:lowercase(al_str(al_car(F))),
                case ((Hn =:= "defstruct") orelse
                    (Hn =:= "struct") orelse
                    (Hn =:= "data") orelse
                    (Hn =:= "type") orelse
                    (Hn =:= "trait") orelse
                    (Hn =:= "impl") orelse
                    (Hn =:= "def") orelse
                    (Hn =:= "def-") orelse
                    (Hn =:= "__xa_mod_priv_meta") orelse
                    (Hn =:= "__xa_mod_top")) of
                    true -> true;
                    false -> case ((Hn =:= "export") orelse
                        (Hn =:= "extern-c") orelse
                        (Hn =:= "export-c") orelse
                        (Hn =:= "__xa_type_meta") orelse
                        (Hn =:= "__xa_struct_meta") orelse
                        (Hn =:= "__xa_data_meta") orelse
                        (Hn =:= "__xa_newtype_meta")) of
                        true -> xa_mac_top_needs_p(al_cdr(Forms));
                        false -> case ((Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                            true -> Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                            case (al_pairp(al_nth(1, F)) orelse
                                al_truthy(xa_mac_has_match_loop(al_nth(4, Sig))) orelse
                                al_truthy(al_nth(2, Sig)) orelse
                                al_truthy(xa_mac_params_need_p(al_nth(2, F))) orelse
                                al_truthy(xa_mac_ret_needs_p(al_car(Sig), al_nth(1, Sig))) orelse
                                al_truthy(xa_ref_needs_p([F]))) of
                                true -> true;
                                false -> xa_mac_top_needs_p(al_cdr(Forms))
                            end;
                            false -> case al_truthy(xa_mac_has_match_loop([F])) of
                                true -> true;
                                false -> case al_truthy(xa_ref_needs_p([F])) of
                                    true -> true;
                                    false -> xa_mac_top_needs_p(al_cdr(Forms))
                                end
                            end
                        end
                    end
                end;
                false -> case al_truthy(xa_mac_has_match_loop([F])) of
                    true -> true;
                    false -> xa_mac_top_needs_p(al_cdr(Forms))
                end
            end
    end.

%% Extracts the field name symbol from a bare `f` or typed `(f T)` struct/variant field specification.
xa_mac_field_name(Spec) ->
    case (is_list(Spec) andalso Spec =/= []) of
        true -> al_car(Spec);
        false -> Spec
    end.

%% Extracts and normalizes a field's optional type annotation within the active type and generic scope.
xa_mac_field_type_in(Spec, Stbl, Tpset) ->
    case ((is_list(Spec) andalso Spec =/= []) andalso al_pairp(al_cdr(Spec))) of
        true ->
            _Vchk = xa_chk_not_values_type(al_nth(1, Spec)),
            xa_norm_type_in(al_nth(1, Spec), Stbl, nil, Tpset, nil);
        false -> 0
    end.

%% Rejects a `(values ...)` annotation on a parameter, binder or field: it is only valid as a function return type.
xa_chk_not_values_type(Rawt) ->
    case ((is_list(Rawt) andalso Rawt =/= []) andalso
        is_atom(al_car(Rawt)) andalso
        (string:lowercase(al_str(al_car(Rawt))) =:= "values")) of
        true -> error(("Type error: (values ...) is only allowed as a return type, got " ++ format_sexp(Rawt)));
        false -> true
    end.

%% Heuristic identifying type expressions in 2-element lists to disambiguate `(defstruct S (x T))` vs
%% `(defstruct S (x y))`.
xa_mac_field_texpr_p_in(Texpr, Stbl, Tpset) ->
    case al_truthy(xa_is_type_expr_loop([[Texpr]], Stbl, nil, Tpset, nil, true)) of
        true -> true;
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            al_truthy(xa_asm_proper_list_p(Texpr)) andalso
            is_atom(al_car(Texpr))) of
            true -> true;
            false -> case is_atom(Texpr) of
                true -> Nm = string:lowercase(al_str(Texpr)),
                case (string_find(Nm, "/", 0) >= 0) of
                    true -> true;
                    false -> case (not (Stbl =:= nil orelse Stbl =:= [])) of
                        true -> ((not al_null(xa_sb_has_p(Nm, Stbl))) orelse
                            (not al_null(xa_sb_has_p(("__data_type:" ++ Nm), Stbl))) orelse
                            (not al_null(xa_sb_has_p(("__typ_decl:" ++ Nm), Stbl))));
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Extracts field specs from either `(defstruct S (f1 f2))` or `(defstruct S (f1 T1) (f2 T2))` syntax.
xa_mac_struct_fields_in_with(Form, Stbl, Tpset) ->
    R2 = al_cdr(al_cdr(Form)),
    case (R2 =:= nil orelse R2 =:= []) of
        true -> nil;
        false ->
            F0 = al_car(R2),
            case al_null(al_cdr(R2)) of
                true ->
                    case (F0 =:= nil orelse F0 =:= []) of
                        true -> nil;
                        false -> case (is_list(F0) andalso F0 =/= []) of
                            true -> case (is_atom(al_car(F0)) andalso
                                al_pairp(al_cdr(F0)) andalso
                                al_truthy(xa_ref_field_tail_ok_p(al_cdr(al_cdr(F0)))) andalso
                                al_truthy(xa_mac_field_texpr_p_in(al_nth(1, F0), Stbl, Tpset))) of
                                true -> R2;
                                false -> F0
                            end;
                            false -> R2
                        end
                    end;
                false -> R2
            end
    end.

%% Deterministic polynomial hash (mod 100000) seeding an ADT's variant discriminant base tag.
xa_data_str_hash(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_data_str_hash(S, (I + 1), N, al_mod(((Acc * 31) + al_at(S, I)), 100000))
    end.

%% Linear-probing allocator assigning each ADT a collision-free 64-tag discriminant range starting at 1000.
xa_data_alloc_base_loop(H, Cnt, Stbl) ->
    case (Cnt >= 100000) of
        true -> error("Data error: exhausted ADT tag space");
        false ->
            Base = (1000 + (H * 64)),
            case al_null(xa_sb_has_p(("__data_base:" ++ al_str(Base)), Stbl)) of
                true -> Base;
                false -> xa_data_alloc_base_loop(al_mod((H + 1), 100000), (Cnt + 1), Stbl)
            end
    end.

%% Allocates a unique base integer tag for an ADT from its lowercased name. Under separate compilation the linker pins
%% the base (`__data_base_pin:<name>`, seeded from `__xa_data_base`) to the whole-program allocation, failing closed if
%% another type already holds that base in this unit.
xa_data_alloc_base_tag(Tname, Stbl) ->
    Low = string:lowercase(Tname),
    Pin = xa_avl_get(("__data_base_pin:" ++ Low), Stbl),
    case (Pin =:= nil orelse Pin =:= []) of
        true -> xa_data_alloc_base_loop(xa_data_str_hash(Low, 0, al_len(Low), 7), 0, Stbl);
        false ->
            Owner = xa_avl_get(("__data_base:" ++ al_str(al_cdr(Pin))), Stbl),
            case (Owner =:= nil orelse Owner =:= []) of
                true -> al_cdr(Pin);
                false -> error(("Data error: pinned ADT tag base " ++ (al_str(al_cdr(Pin)) ++ (" of " ++ (Low ++ (" is taken by " ++ al_cdr(Owner)))))))
            end
    end.

%% Collects and validates normalized field types for a struct or ADT variant.
xa_mac_struct_ftypes_in(Fields, Stbl, Tpset, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mac_struct_ftypes_in(
                al_cdr(Fields),
                Stbl,
                Tpset,
                al_cons(xa_mac_field_type_in(al_car(Fields), Stbl, Tpset), Acc)
            )
    end.

%% Collects raw surface field type expressions for generic instantiation and static typechecking.
xa_mac_struct_rawftypes(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sp = al_car(Fields),
            Rt = case ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp))) of
                true -> al_nth(1, Sp);
                false -> 0
            end,
            xa_mac_struct_rawftypes(al_cdr(Fields), al_cons(Rt, Acc))
    end.

%% Validates that every struct/variant field spec is either a bare symbol or a 2-element
%% proper list `(field type)` with a symbol name, rejecting malformed or duplicate fields.
xa_mac_validate_fields(Fields, Pfx, Ctx, Seen) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> error((Pfx ++ (": malformed field list in " ++ Ctx)));
            false -> Sp = al_car(Fields),
            case (not (is_atom(Sp) orelse
                ((is_list(Sp) andalso Sp =/= []) andalso
                    is_atom(al_car(Sp)) andalso
                    al_pairp(al_cdr(Sp)) andalso
                    al_truthy(xa_ref_field_tail_ok_p(al_cdr(al_cdr(Sp))))))) of
                true -> error((Pfx ++ (": invalid field specification in " ++ Ctx)));
                false ->
                    Fnm = string:lowercase(al_str(case (is_list(Sp) andalso Sp =/= []) of
    true -> al_car(Sp);
    false -> Sp
end)),
                    _B = case (is_list(Sp) andalso Sp =/= []) of
                        true -> xa_bor_chk_not_here(al_nth(1, Sp));
                        false -> true
                    end,
                    case (not al_null(xa_sb_has_p(Fnm, Seen))) of
                        true -> error((Pfx ++ (": duplicate field name " ++ (Fnm ++ (" in " ++ Ctx)))));
                        false -> xa_mac_validate_fields(al_cdr(Fields), Pfx, Ctx, xa_sb_put(Fnm, true, Seen))
                    end
            end
        end
    end.

%% Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
%% excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
xa_mac_promotable_builtin_p(S) ->
    case (al_truthy(xa_builtin_type_name_p(S)) orelse al_truthy(xa_numeric_type_name_p(S))) of
        true ->
            al_null(xa_str_in(
    S,
    "type",
    "module",
    "import",
    "struct",
    "data",
    "values",
    "_",
    "t",
    "nil",
    "?",
    "tuple",
    "or",
    "record",
    "dyn"
));
        false -> nil
    end.

%% Opus-R479 / Neon-R479b: Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type
%% (newtype, struct, data, or type alias), an in-scope value generic type parameter, or a nullary builtin value
%% type to the equivalent `(name type)` spec with the lowercase type as the field name. A bare-symbol spec in
%% `(struct Box (OrderId))`, `(data MyBox (B OrderId))` or `(data (Box a) (B a))` otherwise reads as the FIELD
%% NAME with NO type annotation, so the generated constructor's parameter `(def mkbox (OrderId) ...)` accepts
%% ANY value and a later read casts into `OrderId` under gradual typing - a silent newtype forgery
%% (`(take (B 42))` of the sort R434 sealed for `apply`). Form-head keywords, compound-only type constructors,
%% parameterized (arity > 0) declared types, and non-type names keep their untyped field meaning, and improper
%% field-list tails are preserved verbatim so `xa-mac-validate-fields` still rejects malformed dotted lists.
xa_mac_rewrite_fields_type_promote(Fields, Stbl, Tpset, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> xa_rev_prepend(Acc, Fields);
            false -> Sp = al_car(Fields),
            Bare = (is_atom(Sp) andalso (not (Sp =:= nil orelse Sp =:= [])) andalso (not (Sp =:= true))),
            case (Bare =:= nil orelse Bare =:= []) of
                true -> xa_mac_rewrite_fields_type_promote(al_cdr(Fields), Stbl, Tpset, al_cons(Sp, Acc));
                false -> Fnm = string:lowercase(al_str(Sp)),
                Td = xa_avl_get(("__typ_decl:" ++ Fnm), Stbl),
                Nt = case (Td =:= nil orelse Td =:= []) of
                    true -> xa_avl_get((" ?ntmeta:" ++ Fnm), Stbl);
                    false -> nil
                end,
                Prom = case (not (Td =:= nil orelse Td =:= [])) of
                    true -> (al_nth(1, al_cdr(Td)) =:= 0);
                    false -> case (not (Nt =:= nil orelse Nt =:= [])) of
                        true -> (al_nth(1, al_cdr(Nt)) =:= 0);
                        false -> case ((not al_null(xa_sb_has_p(Fnm, Tpset))) andalso
                            (al_len(Fnm) > 0) andalso
                            (not (al_at(Fnm, 0) =:= 33))) of
                            true -> true;
                            false -> xa_mac_promotable_builtin_p(Fnm)
                        end
                    end
                end,
                xa_mac_rewrite_fields_type_promote(
                    al_cdr(Fields),
                    Stbl,
                    Tpset,
                    al_cons(case al_truthy(Prom) of
                        true -> [al_sym(Fnm), Sp];
                        false -> Sp
                    end, Acc)
                )
            end
        end
    end.

%% Validates up to 64 ADT variants (forbidding `nil`/`t`/`_`) and constructs variant tag and field metadata.
xa_mac_data_build_vmeta_in(Tname, Vars, Base, Idx, Acc, Racc, Stbl, Tpset) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(lists:reverse(Acc), lists:reverse(Racc));
        false -> case (not (is_list(Vars) andalso Vars =/= [])) of
            true -> error(("Data error: malformed data declaration in " ++ Tname));
            false -> case (Idx >= 64) of
                true -> error(("Data error: too many variants (max 64) in " ++ Tname));
                false -> V = al_car(Vars),
                case (not (is_atom(V) orelse
                    ((is_list(V) andalso V =/= []) andalso
                        al_truthy(xa_asm_proper_list_p(V)) andalso
                        is_atom(al_car(V))))) of
                    true -> error(("Data error: invalid variant spec in " ++ Tname));
                    false ->
                        Vname = case is_atom(V) of
                            true -> string:lowercase(al_str(V));
                            false -> string:lowercase(al_str(al_car(V)))
                        end,
                        case al_truthy(xa_str_in(Vname, "nil", "t", "_", "record", ":")) of
                            true -> error(("Data error: reserved variant name " ++ Vname));
                            false ->
                                Fspecs0 = case (is_list(V) andalso V =/= []) of
                                    true -> al_cdr(V);
                                    false -> nil
                                end,
                                Fspecs = xa_mac_rewrite_fields_type_promote(Fspecs0, Stbl, Tpset, nil),
                                _Fchk = xa_mac_validate_fields(Fspecs, "Data error", (Tname ++ ("/" ++ Vname)), nil),
                                Fnames = xa_mac_struct_fnames(Fspecs, nil),
                                Ftypes = xa_mac_struct_ftypes_in(Fspecs, Stbl, Tpset, nil),
                                Rawftypes = xa_mac_struct_rawftypes(Fspecs, nil),
                                Entry = [Vname, (Base + Idx), Fnames, Ftypes],
                                xa_mac_data_build_vmeta_in(
                                    Tname,
                                    al_cdr(Vars),
                                    Base,
                                    (Idx + 1),
                                    al_cons(Entry, Acc),
                                    al_cons(al_cons(Vname, Rawftypes), Racc),
                                    Stbl,
                                    Tpset
                                )
                        end
                end
            end
        end
    end.

%% Registers every ADT variant in the macro table under `"__data_var:<vname>"`, rejecting duplicate variant names.
xa_mac_data_put_vars(Vmeta, Tname, Base, Allv, Stbl) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> Stbl;
        false ->
            Ent = al_car(Vmeta),
            Vname = al_car(Ent),
            Vkey = ("__data_var:" ++ Vname),
            case (not al_null(xa_sb_has_p(Vkey, Stbl))) of
                true -> error(("Data error: duplicate variant name " ++ Vname));
                false ->
                    Tagk = al_nth(1, Ent),
                    Fnames = al_nth(2, Ent),
                    Ftypes = al_nth(3, Ent),
                    Vrec = [Tname, Base, Tagk, Fnames, Ftypes, Allv],
                    xa_mac_data_put_vars(al_cdr(Vmeta), Tname, Base, Allv, xa_avl_put(Vkey, Vrec, Stbl))
            end
    end.

%% Rejects a user `struct`/`data` name that is empty, starts with `!`, or is a builtin type name, which annotations
%% would never resolve to (`i64` stays the builtin) yet generated constructors and guards would silently use.
xa_chk_user_type_name(Nm, Pfx) ->
    case ((al_len(Nm) =:= 0) orelse (al_at(Nm, 0) =:= 33) orelse al_truthy(xa_builtin_type_name_p(Nm))) of
        true -> error((Pfx ++ (": cannot redefine builtin type " ++ Nm)));
        false -> _B = xa_bor_chk_type_name(Nm),
        xa_rec_chk_decl_name(Nm)
    end.

%% Recognizes builtin names used in compiler-generated struct/ADT helpers that must switch to `__xa_b_*` if shadowed.
xa_mac_shad_bi_p(Nm) ->
    xa_str_in(
        Nm,
        "vec",
        "vecp",
        "vec-len",
        "vec-ref",
        "vec-set",
        "eq",
        "fx=",
        "numberp",
        ">=",
        "<",
        "error"
    ).

%% Marks a shadowed builtin name inside `stbl` so generated struct/ADT helpers emit its unshadowable `__xa_b_` alias.
xa_mac_mark_shad_bi(Nm, Stbl) ->
    case ((not (Nm =:= nil orelse Nm =:= [])) andalso al_truthy(xa_mac_shad_bi_p(Nm))) of
        true -> xa_avl_put(("__shad_bi:" ++ Nm), true, Stbl);
        false -> Stbl
    end.

%% Records accessor and updater names that can shadow builtins in generated helpers.
xa_mac_mark_field_shad(Owner, Fields, Isstruct, Stbl) ->
    case al_null((is_list(Fields) andalso Fields =/= [])) of
        true -> Stbl;
        false ->
            Field = xa_mac_field_name(al_car(Fields)),
            Name = case is_atom(Field) of
                true -> string:lowercase(al_str(Field));
                false -> nil
            end,
            S1 = case (Name =:= nil orelse Name =:= []) of
                true -> Stbl;
                false -> xa_mac_mark_shad_bi((Owner ++ ("-" ++ Name)), Stbl)
            end,
            S2 = case (al_truthy(Isstruct) andalso al_truthy(Name)) of
                true -> xa_mac_mark_shad_bi((Owner ++ ("-with-" ++ Name)), S1);
                false -> S1
            end,
            xa_mac_mark_field_shad(Owner, al_cdr(Fields), Isstruct, S2)
    end.

%% Records variant constructor, predicate and accessor names that shadow generated helper builtins.
xa_mac_mark_data_shad(Vars, Stbl) ->
    case al_null((is_list(Vars) andalso Vars =/= [])) of
        true -> Stbl;
        false ->
            V = al_car(Vars),
            Vs = case is_atom(V) of
                true -> string:lowercase(al_str(V));
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                    true -> string:lowercase(al_str(al_car(V)));
                    false -> nil
                end
            end,
            S1 = xa_mac_mark_shad_bi(Vs, Stbl),
            S2 = case (Vs =:= nil orelse Vs =:= []) of
                true -> S1;
                false -> xa_mac_mark_shad_bi((Vs ++ "-p"), S1)
            end,
            S3 = case (al_truthy(Vs) andalso (is_list(V) andalso V =/= [])) of
                true -> xa_mac_mark_field_shad(Vs, al_cdr(V), nil, S2);
                false -> S2
            end,
            xa_mac_mark_data_shad(al_cdr(Vars), S3)
    end.

%% Returns the builtin symbol `nm`, or its unshadowable `__xa_b_<nm>` alias whenever user code shadows `nm`.
xa_mac_bi_sym(Nm, Stbl) ->
    case (not al_null(xa_sb_has_p(("__shad_bi:" ++ Nm), Stbl))) of
        true -> al_sym(("__xa_b_" ++ Nm));
        false -> al_sym(Nm)
    end.

%% Pass 1 of type collection: registers struct/data headers, cross-module metas, and generic type params for
%% mutual recursion.
xa_mac_collect_hdrs(Forms, Stbl, Alltp) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> xa_avl_put("__all_tparams", Alltp, Stbl);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = al_str(al_car(F)),
                    case ((Hn =:= "defstruct") orelse (Hn =:= "struct")) of
                        true -> case al_null(al_pairp(al_cdr(F))) of
                            true -> error("Struct error: expected struct name");
                            false ->
                                Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                                Nstr = al_nth(0, Hinfo),
                                _Bchk = xa_chk_user_type_name(Nstr, "Struct error"),
                                _Dupchk = case (not al_null(xa_sb_has_p(("__data_type:" ++ Nstr), Stbl))) of
                                    true -> error(("Struct error: type " ++ (Nstr ++ " conflicts with existing data type")));
                                    false -> case (not al_null(xa_sb_has_p(("__typ_decl:" ++ Nstr), Stbl))) of
                                        true -> error(("Struct error: duplicate struct type " ++ Nstr));
                                        false -> true
                                    end
                                end,
                                Ntparams = al_nth(1, Hinfo),
                                Tparams = al_nth(2, Hinfo),
                                St1 = xa_avl_put(("__typ_decl:" ++ Nstr), [nil, Ntparams, Tparams], Stbl),
                                xa_mac_collect_hdrs(al_cdr(Forms), St1, xa_str_list_to_avl(Tparams, Alltp))
                        end;
                        false -> case (Hn =:= "data") of
                            true -> case al_null(al_pairp(al_cdr(F))) of
                                true -> error("Data error: expected type name");
                                false ->
                                    Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                    Tname = al_nth(0, Hinfo_1),
                                    _Bchk_1 = xa_chk_user_type_name(Tname, "Data error"),
                                    Ntparams_1 = al_nth(1, Hinfo_1),
                                    Tparams_1 = al_nth(2, Hinfo_1),
                                    case (not al_null(xa_sb_has_p(("__data_type:" ++ Tname), Stbl))) of
                                        true -> error(("Data error: duplicate data type " ++ Tname));
                                        false -> case (not al_null(xa_sb_has_p(("__typ_decl:" ++ Tname), Stbl))) of
                                            true -> error(("Data error: type " ++ (Tname ++ " conflicts with existing struct type")));
                                            false -> Base = xa_data_alloc_base_tag(Tname, Stbl),
                                            St0 = xa_avl_put(("__data_base:" ++ al_str(Base)), Tname, Stbl),
                                            St1_1 = xa_avl_put(("__data_type:" ++ Tname), [Tname, Base, nil, Ntparams_1, Tparams_1, nil], St0),
                                            St2 = xa_avl_put(("__typ_decl:" ++ Tname), [true, Ntparams_1, Tparams_1], St1_1),
                                            St3 = xa_mac_mark_data_shad(al_cdr(al_cdr(F)), St2),
                                            xa_mac_collect_hdrs(al_cdr(Forms), St3, xa_str_list_to_avl(Tparams_1, Alltp))
                                        end
                                    end
                            end;
                            false -> case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                                true -> Fnm = case al_pairp(al_cdr(F)) of
                                    true -> xa_def_hdr_name(al_nth(1, F));
                                    false -> nil
                                end,
                                St1_2 = case (Fnm =:= nil orelse Fnm =:= []) of
                                    true -> Stbl;
                                    false -> xa_mac_mark_shad_bi(string:lowercase(al_str(Fnm)), Stbl)
                                end,
                                xa_mac_collect_hdrs(al_cdr(Forms), St1_2, Alltp);
                                false -> case (Hn =:= "__xa_struct_meta") of
                                    true -> Nstr_1 = al_nth(1, F),
                                    Ntparams_2 = case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso is_number(al_nth(4, F))) of
                                        true -> al_nth(4, F);
                                        false -> 0
                                    end,
                                    Tparams_2 = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))) of
                                        true -> al_nth(6, F);
                                        false -> nil
                                    end,
                                    St1_3 = xa_avl_put(("__typ_decl:" ++ Nstr_1), [nil, Ntparams_2, Tparams_2], Stbl),
                                    xa_mac_collect_hdrs(al_cdr(Forms), St1_3, xa_str_list_to_avl(Tparams_2, Alltp));
                                    false -> case ((Hn =:= "__xa_newtype_meta") andalso al_truthy(xa_nt_meta_form_p(F))) of
                                        true -> St1_4 = xa_avl_put(("__typ_decl:" ++ al_nth(1, F)), [nil, al_nth(2, F), al_nth(3, F)], Stbl),
                                        xa_mac_collect_hdrs(
                                            al_cdr(Forms),
                                            St1_4,
                                            xa_str_list_to_avl(xa_nt_plain_tps(al_nth(3, F), nil), Alltp)
                                        );
                                        false -> case (Hn =:= "__xa_data_meta") of
                                            true -> Tname_1 = al_nth(1, F),
                                            Ntparams_3 = case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso is_number(al_nth(4, F))) of
                                                true -> al_nth(4, F);
                                                false -> 0
                                            end,
                                            Tparams_3 = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))) of
                                                true -> al_nth(5, F);
                                                false -> nil
                                            end,
                                            St1_5 = xa_avl_put(("__typ_decl:" ++ Tname_1), [true, Ntparams_3, Tparams_3], Stbl),
                                            xa_mac_collect_hdrs(al_cdr(Forms), St1_5, xa_str_list_to_avl(Tparams_3, Alltp));
                                            false -> xa_mac_collect_hdrs(al_cdr(Forms), Stbl, Alltp)
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_mac_collect_hdrs(al_cdr(Forms), Stbl, Alltp)
            end
    end.

%% Pass 2 of type collection: validates struct fields and ADT variants against all headers and fills the macro table.
xa_mac_collect_bodies(Forms, Stbl) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = al_str(al_car(F)),
                    case al_truthy(xa_nt_carrier_p(F)) of
                        true -> xa_mac_collect_bodies(al_cdr(Forms), Stbl);
                        false -> case ((Hn =:= "defstruct") orelse (Hn =:= "struct")) of
                            true -> _Pchk = case (al_truthy(xa_asm_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
                                true -> true;
                                false -> error("Struct error: malformed struct form")
                            end,
                            Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                            Nstr = al_nth(0, Hinfo),
                            Ntparams = al_nth(1, Hinfo),
                            Tparams = al_nth(2, Hinfo),
                            Tpset = xa_str_list_to_avl(Tparams, nil),
                            Fields0 = xa_mac_struct_fields_in_with(F, Stbl, Tpset),
                            Fields = xa_mac_rewrite_fields_type_promote(Fields0, Stbl, Tpset, nil),
                            _Fchk = xa_mac_validate_fields(Fields, "Struct error", Nstr, nil),
                            Ftypes = xa_mac_struct_ftypes_in(Fields, Stbl, Tpset, nil),
                            Isf64raw = case (Ntparams =:= 0) of true -> xa_typ_all_f64_fields_p(Ftypes); false -> nil end,
                            Isi64raw = case al_truthy(Isf64raw) of
                                true -> nil;
                                false -> case (Ntparams =:= 0) of true -> xa_typ_all_i64_fields_p(Ftypes); false -> nil end
                            end,
                            Rk = case al_truthy(Isf64raw) of
                                true -> f64;
                                false -> case al_truthy(Isi64raw) of
                                    true -> i64;
                                    false -> nil
                                end
                            end,
                            Tag = al_sym(("__struct_" ++ Nstr)),
                            Nf = xa_list_len(Fields),
                            St1 = xa_mac_mark_field_shad(Nstr, Fields, true, Stbl),
                            St2 = case (Rk =:= nil orelse Rk =:= []) of
                                true -> St1;
                                false -> xa_avl_put(("__struct_raw:" ++ Nstr), Rk, St1)
                            end,
                            xa_mac_collect_bodies(al_cdr(Forms), xa_avl_put(Nstr, al_cons(Tag, Nf), St2));
                            false -> case (Hn =:= "data") of
                                true -> Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                Tname = al_nth(0, Hinfo_1),
                                Ntparams_1 = al_nth(1, Hinfo_1),
                                Tparams_1 = al_nth(2, Hinfo_1),
                                Tpset_1 = xa_str_list_to_avl(Tparams_1, nil),
                                Drec = al_cdr(xa_avl_get(("__data_type:" ++ Tname), Stbl)),
                                Base = al_nth(1, Drec),
                                Vres = xa_mac_data_build_vmeta_in(Tname, al_cdr(al_cdr(F)), Base, 0, nil, nil, Stbl, Tpset_1),
                                Vmeta = al_car(Vres),
                                Rawvars = al_cdr(Vres),
                                _Th1 = Stbl,
                                _Th2 = xa_avl_put(("__data_type:" ++ Tname), [Tname, Base, Vmeta, Ntparams_1, Tparams_1, Rawvars], _Th1),
                                _Th3 = xa_mac_data_put_vars(Vmeta, Tname, Base, Vmeta, _Th2),
                                xa_mac_collect_bodies(al_cdr(Forms), _Th3);
                                false -> xa_mac_collect_bodies(al_cdr(Forms), Stbl)
                            end
                        end
                    end;
                false -> xa_mac_collect_bodies(al_cdr(Forms), Stbl)
            end
    end.

%% Two-pass entry point collecting all `defstruct`/`struct`/`data` declarations before macro expansion.
xa_mac_collect_structs(Forms, Stbl) ->
    St1 = xa_mac_collect_hdrs(Forms, Stbl, nil),
    xa_nt_collect_bodies(Forms, xa_nt_collect_bases(Forms, St1)).

%% Extracts the ordered list of field name symbols from a struct or variant field-spec list.
xa_mac_struct_fnames(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mac_struct_fnames(al_cdr(Fields), al_cons(xa_mac_field_name(al_car(Fields)), Acc))
    end.

%% Converts struct/variant field specs into typed formal parameters for the generated constructor.
xa_mac_struct_mk_params(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sp = al_car(Fields),
            Item = xa_ref_mk_param(Sp),
            xa_mac_struct_mk_params(al_cdr(Fields), al_cons(Item, Acc))
    end.

%% Rebuilds a struct around one replacement field so a functional updater never stores into a struct value,
%% which keeps the Wave-T12 write seal absolute: every `vec-set` / `put` into a declared type is rejected.
xa_mac_struct_update_fields(I, Count, Updated, Refop, Fts, Stbl, Acc) ->
    case (I > Count) of
        true -> lists:reverse(Acc);
        false ->
            xa_mac_struct_update_fields(
                (I + 1),
                Count,
                Updated,
                Refop,
                case (is_list(Fts) andalso Fts =/= []) of
                    true -> al_cdr(Fts);
                    false -> nil
                end,
                Stbl,
                al_cons(case (I =:= Updated) of
                    true -> '__xa_snv';
                    false ->
                        xa_nt_raw_read(
                            Refop,
                            I,
                            case (is_list(Fts) andalso Fts =/= []) of
                                true -> al_car(Fts);
                                false -> nil
                            end,
                            Stbl
                        )
                end, Acc)
            )
    end.

%% Wraps a generated struct/ADT function name with generic type parameters when `tpsyms` is non-empty.
xa_mac_gen_hdr(Sym0, Tpsyms) ->
    case (Tpsyms =:= nil orelse Tpsyms =:= []) of
        true -> Sym0;
        false -> al_cons(Sym0, Tpsyms)
    end.

%% Collects the `!e` effect-parameter symbols of a generated type header, in declaration order.
xa_mac_gen_eff_syms(Tpsyms, Acc) ->
    case (Tpsyms =:= nil orelse Tpsyms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mac_gen_eff_syms(
                al_cdr(Tpsyms),
                case is_list(xa_eff_token_name(al_car(Tpsyms))) of
                    true -> al_cons(al_car(Tpsyms), Acc);
                    false -> Acc
                end
            )
    end.

%% Capability annotation a generated struct/ADT helper carries: the type's own effect parameters, so an
%% effect-carrying field may be constructed, read, or updated without `!dyn`; `nil` when there are none.
xa_mac_gen_caps(Tpsyms) ->
    Es = xa_mac_gen_eff_syms(Tpsyms, nil),
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Es)) of
            true -> al_car(Es);
            false -> Es
        end
    end.

%% Builds one generated struct/ADT helper `defun` with a return type, inserting the effect-parameter
%% capability annotation only when the type declares effect parameters. Used for the helpers that BIND an
%% effect-carrying field value (constructors and updaters), whose parameter would otherwise escape into the
%% built value without a declared effect variable.
xa_mac_gen_defun(Sym0, Tpsyms, Params, Rett, Body) ->
    Caps = xa_mac_gen_caps(Tpsyms),
    case (Caps =:= nil orelse Caps =:= []) of
        true -> [defun, xa_mac_gen_hdr(Sym0, Tpsyms), Params, '->', Rett, Body];
        false -> [defun, xa_mac_gen_hdr(Sym0, Tpsyms), Params, '->', Rett, Caps, Body]
    end.

%% Builds one generated struct/ADT READER `defun` (a field accessor) with a return type and no capability
%% annotation: reading a field is pure even when the type carries effect parameters, so
%% `(def get-name ((r (Router !io))) -> str (Router-name r))` stays a pure function. The `!e` parameters stay
%% in the header so the field type may still name them, which keeps CALLING the extracted callback checked.
xa_mac_gen_defun_pure(Sym0, Tpsyms, Params, Rett, Body) ->
    [defun, xa_mac_gen_hdr(Sym0, Tpsyms), Params, '->', Rett, Body].

%% Generates typed `<struct>-<field>` accessor and `<struct>-with-<field>` updater `defun`s using raw or boxed
%% ops; the updater rebuilds the value with the type's constructor op rather than storing into it.
xa_mac_struct_field_fns(Nstr, Ptsym, Tpsyms, Fields, Idx, Accop, Mkop, Tag, Nf, Allf, Stbl, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            Sp = al_car(Fields),
            Fstr = string:lowercase(al_str(xa_mac_field_name(Sp))),
            Accsym = al_sym((Nstr ++ ("-" ++ Fstr))),
            Updsym = al_sym((Nstr ++ ("-with-" ++ Fstr))),
            Hastyp = ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp))),
            Accfn = case al_truthy(Hastyp) of
                true ->
                    xa_mac_gen_defun_pure(
                        Accsym,
                        Tpsyms,
                        [['__xa_sv', Ptsym]],
                        xa_ref_acc_ret(Sp),
                        xa_nt_raw_read(Accop, Idx, Sp, Stbl)
                    );
                false -> [defun, xa_mac_gen_hdr(Accsym, Tpsyms), [['__xa_sv', Ptsym]], [Accop, '__xa_sv', Idx]]
            end,
            UpdBody = [Mkop | al_cons([quote, Tag], xa_mac_struct_update_fields(1, Nf, Idx, Accop, Allf, Stbl, nil))],
            Updfn = case al_truthy(Hastyp) of
                true ->
                    xa_mac_gen_defun(
                        Updsym,
                        Tpsyms,
                        [['__xa_sv', Ptsym], xa_ref_upd_param(Sp, '__xa_snv')],
                        Ptsym,
                        UpdBody
                    );
                false -> [defun, xa_mac_gen_hdr(Updsym, Tpsyms), [['__xa_sv', Ptsym], '__xa_snv'], '->', Ptsym, UpdBody]
            end,
            xa_mac_struct_field_fns(
                Nstr,
                Ptsym,
                Tpsyms,
                al_cdr(Fields),
                (Idx + 1),
                Accop,
                Mkop,
                Tag,
                Nf,
                Allf,
                Stbl,
                [Updfn | al_cons(Accfn, Acc)]
            )
    end.

%% Expands `defstruct`/`struct` into `__xa_struct_meta`, constructor (raw-f64/raw-i64 when eligible),
%% predicate, and accessors.
xa_mac_expand_defstruct(Form, Stbl, Acc) ->
    Hdr = al_nth(1, Form),
    Hinfo = xa_parse_type_hdr(Hdr, "Struct error"),
    Nstr = al_nth(0, Hinfo),
    Ntparams = al_nth(1, Hinfo),
    Tparams = al_nth(2, Hinfo),
    Tpsyms = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_cdr(Hdr);
        false -> nil
    end,
    Tpset = xa_str_list_to_avl(Tparams, nil),
    Fields0 = xa_mac_struct_fields_in_with(Form, Stbl, Tpset),
    Fields = xa_mac_rewrite_fields_type_promote(Fields0, Stbl, Tpset, nil),
    Tag = al_sym(("__struct_" ++ Nstr)),
    Nf = xa_list_len(Fields),
    Fnames = xa_mac_struct_fnames(Fields, nil),
    Ftypes = xa_mac_struct_ftypes_in(Fields, Stbl, Tpset, nil),
    Rawftypes = xa_mac_struct_rawftypes(Fields, nil),
    Ptsym = Hdr,
    Isf64raw = case (Ntparams =:= 0) of true -> xa_typ_all_f64_fields_p(Ftypes); false -> nil end,
    Isi64raw = case al_truthy(Isf64raw) of
        true -> nil;
        false -> case (Ntparams =:= 0) of true -> xa_typ_all_i64_fields_p(Ftypes); false -> nil end
    end,
    Vrefop = xa_mac_bi_sym("vec-ref", Stbl),
    Accop = case al_truthy(Isf64raw) of
        true -> '__xa_raw_f64_ref';
        false -> case al_truthy(Isi64raw) of
            true -> '__xa_raw_i64_ref';
            false -> Vrefop
        end
    end,
    Mkop = case al_truthy(Isf64raw) of
        true -> '__xa_raw_f64_struct';
        false -> case al_truthy(Isi64raw) of
            true -> '__xa_raw_i64_struct';
            false -> xa_mac_bi_sym("vec", Stbl)
        end
    end,
    Metafn = ['__xa_struct_meta', Nstr, Nf, Ftypes, Ntparams, Rawftypes, Tparams],
    Mp = xa_split_mod_prefix(Nstr),
    Mksym = al_sym((al_car(Mp) ++ ("make-" ++ al_cdr(Mp)))),
    Predsym = al_sym((Nstr ++ "-p")),
    Mkparams = xa_mac_struct_mk_params(Fields, nil),
    Mkbody = [Mkop | al_cons([quote, Tag], Fnames)],
    Mkfn = xa_mac_gen_defun(Mksym, Tpsyms, Mkparams, Ptsym, Mkbody),
    Predbody = case al_truthy(Isf64raw) of
        true -> ['__xa_raw_f64_struct_p', v, Nf, [quote, Tag]];
        false -> case al_truthy(Isi64raw) of
            true -> ['__xa_raw_i64_struct_p', v, Nf, [quote, Tag]];
            false -> [
                'and',
                ['__xa_plain_vec_p', v],
                [
                    'and',
                    [xa_mac_bi_sym("fx=", Stbl), [xa_mac_bi_sym("vec-len", Stbl), v], (Nf + 1)],
                    [xa_mac_bi_sym("eq", Stbl), [Vrefop, v, 0], [quote, Tag]]
                ]
            ]
        end
    end,
    Predfn = [defun, Predsym, [v], '->', bool, Predbody],
    xa_mac_struct_field_fns(
        Nstr,
        Ptsym,
        Tpsyms,
        Fields,
        1,
        Accop,
        Mkop,
        Tag,
        Nf,
        Fields,
        Stbl,
        [Predfn | [Mkfn | al_cons(Metafn, Acc)]]
    ).

%% Generates tag-and-length-checked `<variant>-<field>` accessor `defun`s for each field of an ADT variant.
xa_mac_data_field_fns(Vname, Tsym, Tpsyms, Tagk, Nf, Fspecs, Idx, Tpset, Stbl, Acc) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> Acc;
        false ->
            Sp = al_car(Fspecs),
            Fstr = string:lowercase(al_str(xa_mac_field_name(Sp))),
            Accsym = al_sym((Vname ++ ("-" ++ Fstr))),
            Ftyp = xa_mac_field_type_in(Sp, nil, Tpset),
            Rawt = case ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp))) of
                true -> al_nth(1, Sp);
                false -> nil
            end,
            Istv = ((not (Tpset =:= nil orelse Tpset =:= [])) andalso
                is_atom(Rawt) andalso
                (not al_null(xa_sb_has_p(string:lowercase(al_str(Rawt)), Tpset)))),
            Hastyp = case (is_list(Sp) andalso Sp =/= []) of
                true ->
                    case al_pairp(al_cdr(Sp)) of
                        true ->
                            case (not (Ftyp =:= 0)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case Istv of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            (is_list(Rawt) andalso Rawt =/= [])
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Vrefop = xa_mac_bi_sym("vec-ref", Stbl),
            Chk = [
                'if',
                [
                    'and',
                    [xa_mac_bi_sym("vecp", Stbl), '__xa_sx'],
                    [
                        'and',
                        [xa_mac_bi_sym("fx=", Stbl), [xa_mac_bi_sym("vec-len", Stbl), '__xa_sx'], (Nf + 1)],
                        [xa_mac_bi_sym("eq", Stbl), [Vrefop, '__xa_sx', 0], Tagk]
                    ]
                ],
                [Vrefop, '__xa_sx', Idx],
                ['__xa_b_error', ("ADT accessor tag mismatch: " ++ (Vname ++ ("-" ++ Fstr)))]
            ],
            Accfn = case al_truthy(Hastyp) of
                true -> xa_mac_gen_defun_pure(Accsym, Tpsyms, [['__xa_sx', Tsym]], xa_ref_acc_ret(Sp), Chk);
                false -> [defun, xa_mac_gen_hdr(Accsym, Tpsyms), [['__xa_sx', Tsym]], Chk]
            end,
            xa_mac_data_field_fns(
                Vname,
                Tsym,
                Tpsyms,
                Tagk,
                Nf,
                al_cdr(Fspecs),
                (Idx + 1),
                Tpset,
                Stbl,
                al_cons(Accfn, Acc)
            )
    end.

%% Generates variant constructors, `<variant>-p` predicates, and field accessors for all variants of an ADT.
xa_mac_data_expand_vars(Vars, Tsym, Tpsyms, Base, Idx, Tpset, Stbl, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vname = case is_atom(V) of
                true -> string:lowercase(al_str(V));
                false -> string:lowercase(al_str(al_car(V)))
            end,
            Fspecs0 = case is_atom(V) of
                true -> nil;
                false -> al_cdr(V)
            end,
            Fspecs = xa_mac_rewrite_fields_type_promote(Fspecs0, Stbl, Tpset, nil),
            Tagk = (Base + Idx),
            M = xa_list_len(Fspecs),
            Fnames = xa_mac_struct_fnames(Fspecs, nil),
            Mkparams = xa_mac_struct_mk_params(Fspecs, nil),
            Vsym = al_sym(Vname),
            Vpredsym = al_sym((Vname ++ "-p")),
            Mkbody = case (M =:= 0) of
                true -> ['__xa_vec_lit', Tagk];
                false -> [xa_mac_bi_sym("vec", Stbl) | al_cons(Tagk, Fnames)]
            end,
            Mkfn = xa_mac_gen_defun(Vsym, Tpsyms, Mkparams, Tsym, Mkbody),
            Vpredfn = [
                defun,
                Vpredsym,
                [x],
                '->',
                bool,
                [
                    'if',
                    [xa_mac_bi_sym("vecp", Stbl), x],
                    [
                        'if',
                        [xa_mac_bi_sym("fx=", Stbl), [xa_mac_bi_sym("vec-len", Stbl), x], (M + 1)],
                        [xa_mac_bi_sym("eq", Stbl), [xa_mac_bi_sym("vec-ref", Stbl), x, 0], Tagk],
                        nil
                    ],
                    nil
                ]
            ],
            Acc1 = xa_mac_data_field_fns(
                Vname,
                Tsym,
                Tpsyms,
                Tagk,
                M,
                Fspecs,
                1,
                Tpset,
                Stbl,
                [Vpredfn | al_cons(Mkfn, Acc)]
            ),
            xa_mac_data_expand_vars(al_cdr(Vars), Tsym, Tpsyms, Base, (Idx + 1), Tpset, Stbl, Acc1)
    end.

%% Expands a `data` ADT declaration into `__xa_data_meta`, tag-range predicate `<type>-p`, and all variant helpers.
xa_mac_expand_data(Form, Stbl, Acc) ->
    Hdr = al_nth(1, Form),
    Hinfo = xa_parse_type_hdr(Hdr, "Data error"),
    Tname = al_nth(0, Hinfo),
    Dhit = xa_avl_get(("__data_type:" ++ Tname), Stbl),
    Drec = al_cdr(Dhit),
    Base = al_nth(1, Drec),
    Vmeta = al_nth(2, Drec),
    Ntparams = al_nth(3, Drec),
    Tparams = al_nth(4, Drec),
    Tpsyms = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_cdr(Hdr);
        false -> nil
    end,
    Rawvars = al_nth(5, Drec),
    Tpset = xa_str_list_to_avl(Tparams, nil),
    Nvars = xa_list_len(Vmeta),
    Tsym = Hdr,
    Predsym = al_sym((Tname ++ "-p")),
    Metafn = ['__xa_data_meta', Tname, Base, Vmeta, Ntparams, Tparams, Rawvars],
    Geop = xa_mac_bi_sym(">=", Stbl),
    Predfn = [
        defun,
        Predsym,
        [x],
        '->',
        bool,
        [
            'if',
            [xa_mac_bi_sym("vecp", Stbl), x],
            [
                'if',
                [Geop, [xa_mac_bi_sym("vec-len", Stbl), x], 1],
                [
                    'let',
                    [['__dt', [xa_mac_bi_sym("vec-ref", Stbl), x, 0]]],
                    [
                        'if',
                        [xa_mac_bi_sym("numberp", Stbl), '__dt'],
                        ['if', [Geop, '__dt', Base], [xa_mac_bi_sym("<", Stbl), '__dt', (Base + Nvars)], nil],
                        nil
                    ]
                ],
                nil
            ],
            nil
        ]
    ],
    xa_mac_data_expand_vars(
        al_cdr(al_cdr(Form)),
        Tsym,
        Tpsyms,
        Base,
        0,
        Tpset,
        Stbl,
        [Predfn | al_cons(Metafn, Acc)]
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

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

