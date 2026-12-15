% [Alien pure view (erlang) | 94 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_qq_const_p/1, xa_qq_const_val/1, xa_qq_mk_cons/2, xa_qq_one_arg_p/1, xa_qq_vec_to_list/3, xa_qq_vec_eval/3, xa_qq_eval/3, xa_qq_cont/2, xa_qq_splice_chk/1, xa_qq_expand_args/1, xa_mac_rw_qq/4, xa_mac_sym_is_map_p/1, xa_mac_params_bind_map_p/1, xa_mac_bnds_bind_map_p/1, xa_mac_pat_binds_map_p/1, xa_mac_forms_def_map_p/1, xa_mac_with_map_shad/3, xa_mac_rw_eval/4, xa_mac_rw_cont/4, xa_mac_rw_param_preds/4, xa_mac_rw_gen_preds/5, xa_mac_rw_gen_defun/3, xa_mac_rw_ret_pred/4, xa_mac_param_names_avl/2, xa_mac_bnd_names_avl/2, xa_mac_pat_syms_avl/2, xa_mac_cls_pat_syms_avl/2, xa_mac_body_binders/2, xa_mac_typed_params/3, xa_mac_def_scope_stbl/3, xa_mac_top_count_new/4, xa_mac_mod_top_stbl/2, xa_mac_top_next/7, xa_mac_expand_top_counted/6, xa_mac_expand_top_loop/4, xa_internal_op_name_p/1, xa_chk_licm_pfx_p/1, xa_chk_std_bind_p/1, xa_chk_bad_local_bind_p/2, xa_chk_bad_bind_p/2, xa_chk_bad_val_sym_p/1, xa_mtp_shielded_bi_p/1, xa_chk_bad_op_head_opts/2, xa_chk_push_exprs/3, xa_chk_push_proper_list/2, xa_chk_push_proper_exprs/3, xa_chk_decl_loop/1, xa_chk_let_bnds/2, xa_chk_cond_cls/2, xa_chk_case_cls/2, xa_chk_pat_loop/1, xa_chk_match_cls/2, xa_chk_recv_cls/2, xa_chk_syms_or_exprs/3, xa_chk_param_list_p/1, xa_rest_marker_p/1, xa_rest_marker_idx/2, xa_rest_list_type_p/1, xa_chk_rest_type/1, xa_chk_rest_tail_type/1, xa_chk_rest_tail/1, xa_chk_typed_params/1, xa_chk_binder_name/1, xa_chk_dup_binders/4, xa_chk_dup_let_bnds/3, xa_chk_case_key_tag/1, xa_chk_case_keys/2, xa_chk_case_dups/2, xa_chk_dup_form/2, xa_chk_plen/2, xa_chk_shape_special_p/1, xa_chk_shape_let_bnds/2, xa_chk_shape_params/1, xa_chk_shape_lam_bind_params/1, xa_chk_shape_case_cls/2, xa_chk_shape_cond_cls/1, xa_chk_shape_match_cls/1, xa_chk_shape_form_b/3, xa_lam_ret_has_uniq_list_p/1, xa_lam_ret_has_uniq_p/1, xa_chk_shape_form_a/3, xa_chk_shape_form/2, xa_chk_internal_form/6, xa_chk_push_qq_unq/2, xa_chk_push_qq_unq_raw/2, xa_chk_defmacro_params_bad/1, xa_chk_internal_form_b/6, xa_check_internal_loop/2, xa_check_no_internal_ops_opts/2, xa_check_no_internal_ops/1, xa_chk_int_syms_loop/2, xa_check_no_internal_syms_only_opts/2, xa_check_no_internal_syms_only/1]).

%% Tests whether a quasiquote-lowered expression is a compile-time constant eligible for `quote` folding.
xa_qq_const_p(E) ->
    ((E =:= nil orelse E =:= []) orelse
        (E =:= true) orelse
        is_number(E) orelse
        is_list(E) orelse
        ((is_list(E) andalso E =/= []) andalso
            (al_car(E) =:= quote) andalso
            al_pairp(al_cdr(E)) andalso
            al_null(al_cdr(al_cdr(E))))).

%% Extracts the runtime datum from a `quote` form or self-evaluating literal during quasiquote folding.
xa_qq_const_val(E) ->
    case ((is_list(E) andalso E =/= []) andalso (al_car(E) =:= quote)) of
        true -> al_nth(1, E);
        false -> E
    end.

%% Smart quasiquote list constructor folding constant pairs into `quote` and coalescing into shadow-proof
%% `__xa_b_list` (<=64 args) or `__xa_b_append`.
xa_qq_mk_cons(A, B) ->
    case (al_truthy(xa_qq_const_p(A)) andalso al_truthy(xa_qq_const_p(B))) of
        true -> [quote, al_cons(xa_qq_const_val(A), xa_qq_const_val(B))];
        false -> case (B =:= nil orelse B =:= []) of
            true -> ['__xa_b_list', A];
            false -> case ((is_list(B) andalso B =/= []) andalso
                (al_car(B) =:= '__xa_b_list') andalso
                (xa_list_len(al_cdr(B)) < 64)) of
                true -> ['__xa_b_list' | al_cons(A, al_cdr(B))];
                false -> case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= '__xa_b_list')) of
                    true -> ['__xa_b_append', ['__xa_b_list', A], B];
                    false -> case ((is_list(B) andalso B =/= []) andalso
                        (al_car(B) =:= '__xa_b_append') andalso
                        al_pairp(al_cdr(B)) andalso
                        al_pairp(al_cdr(al_cdr(B))) andalso
                        al_null(al_cdr(al_cdr(al_cdr(B)))) andalso
                        al_pairp(al_nth(1, B)) andalso
                        (al_car(al_nth(1, B)) =:= '__xa_b_list')) of
                        true -> case (xa_list_len(al_cdr(al_nth(1, B))) < 64) of
                            true -> ['__xa_b_append', ['__xa_b_list' | al_cons(A, al_cdr(al_nth(1, B)))], al_nth(2, B)];
                            false -> ['__xa_b_append', ['__xa_b_list', A], B]
                        end;
                        false -> case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= '__xa_b_append')) of
                            true -> ['__xa_b_append', ['__xa_b_list', A], B];
                            false -> case ((is_list(B) andalso B =/= []) andalso
                                (al_car(B) =:= quote) andalso
                                al_pairp(al_cdr(B)) andalso
                                al_null(al_cdr(al_cdr(B))) andalso
                                al_truthy(xa_asm_proper_list_p(al_nth(1, B)))) of
                                true -> ['__xa_b_append', ['__xa_b_list', A], B];
                                false -> ['__xa_b_cons', A, B]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Checks that `quasiquote`, `unquote`, or `unquote-splicing` carries exactly one operand.
xa_qq_one_arg_p(Tl) ->
    ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))).

%% Converts a raw vector into a list of its elements for quasiquote lowering.
xa_qq_vec_to_list(V, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xa_qq_vec_to_list(V, (I - 1), al_cons(al_at(V, I), Acc))
    end.

%% Explicit-stack quasiquote element walker for `__xa_vec_lit` templates; handles depth-0 `,@` splicing
%% element-by-element without misinterpreting tail sublists as dotted unquote/quasiquote forms.
xa_qq_vec_eval(Elems, Depth, Kstk) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> xa_qq_cont(nil, Kstk);
        false ->
            El = al_car(Elems),
            Rest = al_cdr(Elems),
            case ((Depth =:= 0) andalso
                (is_list(El) andalso El =/= []) andalso
                is_atom(al_car(El)) andalso
                (string:lowercase(al_str(al_car(El))) =:= "unquote-splicing")) of
                true ->
                    case al_null(xa_qq_one_arg_p(al_cdr(El))) of
                        true -> error("Malformed unquote-splicing: expects 1 argument");
                        false -> xa_qq_vec_eval(Rest, 0, al_cons([2, al_nth(1, El)], Kstk))
                    end;
                false -> xa_qq_eval(El, Depth, al_cons([5, Rest, Depth], Kstk))
            end
    end.

%% Explicit-stack quasiquote compiler tracking nesting depth and lowering `,`, `,@`, and `__xa_vec_lit` templates.
xa_qq_eval(Form, Depth, Kstk) ->
    case (is_tuple(Form) andalso element(1, Form) =:= al_vec) of
        true -> xa_qq_vec_eval(xa_qq_vec_to_list(Form, (al_len(Form) - 1), nil), Depth, al_cons([4, nil], Kstk));
        false -> case al_null((is_list(Form) andalso Form =/= [])) of
            true -> Lit = case ((Form =:= nil orelse Form =:= []) orelse
                (Form =:= true) orelse
                is_number(Form) orelse
                is_list(Form)) of
                true -> Form;
                false -> [quote, Form]
            end,
            xa_qq_cont(Lit, Kstk);
            false -> Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                true -> case al_null(xa_asm_proper_list_p(Tl)) of
                    true -> error("Malformed vector literal");
                    false -> xa_qq_vec_eval(Tl, Depth, al_cons([4, nil], Kstk))
                end;
                false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "unquote")) of
                    true -> case al_null(xa_qq_one_arg_p(Tl)) of
                        true -> error("Malformed unquote: expects 1 argument");
                        false -> case (Depth =:= 0) of
                            true -> xa_qq_cont(al_car(Tl), Kstk);
                            false -> xa_qq_eval(al_car(Tl), (Depth - 1), al_cons([3, unquote], Kstk))
                        end
                    end;
                    false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) of
                        true -> case al_null(xa_qq_one_arg_p(Tl)) of
                            true -> error("Malformed unquote-splicing: expects 1 argument");
                            false -> case (Depth =:= 0) of
                                true -> error("unquote-splicing (,@) only valid inside list quasiquote");
                                false -> xa_qq_eval(al_car(Tl), (Depth - 1), al_cons([3, 'unquote-splicing'], Kstk))
                            end
                        end;
                        false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "quasiquote")) of
                            true -> case al_null(xa_qq_one_arg_p(Tl)) of
                                true -> error("Malformed quasiquote: expects 1 argument");
                                false -> xa_qq_eval(al_car(Tl), (Depth + 1), al_cons([3, quasiquote], Kstk))
                            end;
                            false -> case ((Depth =:= 0) andalso
                                (is_list(Hd) andalso Hd =/= []) andalso
                                is_atom(al_car(Hd)) andalso
                                (string:lowercase(al_str(al_car(Hd))) =:= "unquote-splicing")) of
                                true -> case al_null(xa_qq_one_arg_p(al_cdr(Hd))) of
                                    true -> error("Malformed unquote-splicing: expects 1 argument");
                                    false -> xa_qq_eval(Tl, 0, al_cons([2, al_nth(1, Hd)], Kstk))
                                end;
                                false -> xa_qq_eval(Hd, Depth, al_cons([0, Tl, Depth], Kstk))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Continuation handler for `xa-qq-eval` assembling folded cons/list/append trees, splice checks, and vector builds.
xa_qq_cont(Val, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> xa_qq_eval(al_nth(1, Fr), al_nth(2, Fr), al_cons([1, Val], Rem));
                false -> case (Kind =:= 1) of
                    true -> xa_qq_cont(xa_qq_mk_cons(al_nth(1, Fr), Val), Rem);
                    false -> case (Kind =:= 2) of
                        true -> Spl = xa_qq_splice_chk(al_nth(1, Fr)),
                        xa_qq_cont(
                            case (Val =:= nil orelse Val =:= []) of
                                true -> Spl;
                                false -> ['__xa_b_append', Spl, Val]
                            end,
                            Rem
                        );
                        false -> case (Kind =:= 4) of
                            true -> Vres = case al_truthy(xa_qq_const_p(Val)) of
                                true -> al_cons('__xa_vec_lit', xa_qq_const_val(Val));
                                false -> ['__xa_b_apply', '__xa_b_vec', Val]
                            end,
                            xa_qq_cont(Vres, Rem);
                            false -> case (Kind =:= 5) of
                                true -> xa_qq_vec_eval(al_nth(1, Fr), al_nth(2, Fr), al_cons([1, Val], Rem));
                                false -> xa_qq_cont(xa_qq_mk_cons([quote, al_nth(1, Fr)], xa_qq_mk_cons(Val, nil)), Rem)
                            end
                        end
                    end
                end
            end
    end.

%% run-time check of a ,@ operand: one non-allocating pass over the list (xa-std-proper-list-p), same error text as alien-eval
xa_qq_splice_chk(X) ->
    [
        'let',
        [['__xa_qs', X]],
        [
            'if',
            ['xa-std-proper-list-p', '__xa_qs'],
            '__xa_qs',
            [
                '__xa_b_error',
                ['__xa_b_cat', "unquote-splicing: expected proper list, got ", ['__xa_b_format-sexp', '__xa_qs']]
            ]
        ]
    ].

%% Entry point validating 1-arg `quasiquote` and lowering its template via `xa-qq-eval`.
xa_qq_expand_args(Args) ->
    case al_null(xa_qq_one_arg_p(Args)) of
        true -> error("Malformed quasiquote: expects 1 argument");
        false -> xa_qq_eval(al_car(Args), 0, nil)
    end.

%% Expands a `quasiquote` form, checks sandbox size limits, and recursively macro-expands the lowered AST.
xa_mac_rw_qq(Args, Kstk, Stbl, Gid) ->
    Form = xa_qq_expand_args(Args),
    _Sbx = xa_mac_sbx_chk(Form, Stbl),
    xa_mac_rw_eval(Form, Kstk, Stbl, Gid).

%% True when `x` is the symbol `map` (case-insensitive).
xa_mac_sym_is_map_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= "map")).

%% True when a parameter list (`x`, `(x T ...)`, or dotted rest) binds the name `map`.
xa_mac_params_bind_map_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case is_atom(Ps) of
            true -> xa_mac_sym_is_map_p(Ps);
            false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
                true -> nil;
                false -> case al_truthy(begin
                    P = al_car(Ps),
                    case xa_mac_sym_is_map_p(P) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (is_list(P) andalso P =/= []) of true -> xa_mac_sym_is_map_p(al_car(P)); false -> nil end
                    end
                end) of
                    true -> true;
                    false -> xa_mac_params_bind_map_p(al_cdr(Ps))
                end
            end
        end
    end.

%% True when any binding in a `let`/`let*`/`par-let` binding list binds `map`.
xa_mac_bnds_bind_map_p(Bs) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            B = al_car(Bs),
            case (is_list(B) andalso B =/= []) of
                true ->
                    xa_mac_sym_is_map_p(xa_mac_bnd_var(B));
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_mac_bnds_bind_map_p(al_cdr(Bs))
        end
    end.

%% True when a `match`/`recv-match` pattern may bind `map` (plain binder or `:map` pun).
xa_mac_pat_binds_map_p(Pat) ->
    (not al_null(xa_sb_has_p("map", xa_mac_pat_syms_avl([Pat], nil)))).

%% True when any top-level definition in `forms` defines a bare function or global named `map`.
xa_mac_forms_def_map_p(Forms) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(xa_str_in(string:lowercase(al_str(al_car(F))), "def", "def-", "defun", "defun-local", "defvar")) andalso
                al_truthy(xa_mac_sym_is_map_p(xa_def_hdr_name(al_nth(1, F))))) of
                true -> true;
                false -> xa_mac_forms_def_map_p(al_cdr(Forms))
            end
    end.

%% Returns `(stbl' . kstk')`: when `cond-p` holds and `map` is not already shadowed in `stbl`, marks
%% `" ?map_shad"` and pushes a restore frame (`kind 13`) onto `kstk`.
xa_mac_with_map_shad(CondP, Stbl, Kstk) ->
    case (al_truthy(CondP) andalso al_null(xa_sb_get_val(" ?map_shad", Stbl))) of
        true -> [xa_avl_put(" ?map_shad", true, Stbl) | al_cons([13, Stbl], Kstk)];
        false -> al_cons(Stbl, Kstk)
    end.

%% Main explicit-stack macro-expansion evaluator dispatching special forms, `match`, `recv-match`,
%% `par-let`, `->>`, and `map`.
xa_mac_rw_eval(Expr, Kstk, Stbl, Gid) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> xa_mac_rw_cont(Expr, Kstk, Stbl, Gid);
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_mac_rw_list(Expr, Kstk, Stbl, Gid);
                false ->
                    Hn = string:lowercase(al_str(Hd)),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_mac_rw_cont(Expr, Kstk, Stbl, Gid);
                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                            true -> xa_mac_rw_let(Hd, Args, Kstk, Stbl, Gid);
                            false -> case (Hn =:= "par-let") of
                                true -> xa_mac_rw_par_let(Args, Kstk, Stbl, Gid);
                                false -> case (Hn =:= "future") of
                                    true -> xa_mac_rw_future(Args, Kstk, Stbl, Gid);
                                    false -> case (Hn =:= "->>") of
                                        true -> xa_mac_rw_thread(Args, Kstk, Stbl, Gid);
                                        false -> case (Hn =:= "quasiquote") of
                                            true -> xa_mac_rw_qq(Args, Kstk, Stbl, Gid);
                                            false -> case (Hn =:= "unquote") of
                                                true -> error("Syntax error: unquote outside quasiquote");
                                                false -> case (Hn =:= "unquote-splicing") of
                                                    true -> error("Syntax error: unquote-splicing outside quasiquote");
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_mac_rw_cond(Hd, Args, Kstk, Stbl, Gid);
                                                        false -> case (Hn =:= "lambda") of
                                                            true -> Lh = xa_parse_lambda_hdr(Args),
                                                            Pfx = case al_truthy(al_nth(2, Lh)) of
                                                                true -> [Hd, al_nth(0, Lh), '->', al_nth(3, Lh)];
                                                                false -> [Hd, al_nth(0, Lh)]
                                                            end,
                                                            Sc = xa_mac_with_map_shad(xa_mac_params_bind_map_p(al_nth(0, Lh)), Stbl, al_cons([1, Pfx], Kstk)),
                                                            xa_mac_rw_list(al_nth(4, Lh), al_cdr(Sc), al_car(Sc), Gid);
                                                            false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                                                true -> Nhd = case (Hn =:= "bind") of
                                                                    true -> 'mv-let';
                                                                    false -> Hd
                                                                end,
                                                                case ((is_list(Args) andalso Args =/= []) andalso
                                                                    al_pairp(al_cdr(Args)) andalso
                                                                    al_truthy(xa_mac_params_bind_map_p(al_car(Args)))) of
                                                                    true ->
                                                                        xa_mac_rw_eval(
                                                                            al_nth(1, Args),
                                                                            al_cons([14, Nhd, al_car(Args), al_cdr(al_cdr(Args))], Kstk),
                                                                            Stbl,
                                                                            Gid
                                                                        );
                                                                    false -> xa_mac_rw_list(al_cdr(Args), al_cons([1, [Nhd, al_car(Args)]], Kstk), Stbl, Gid)
                                                                end;
                                                                false -> case (Hn =:= "__xa_setq") of
                                                                    true -> xa_mac_rw_list(al_cdr(Args), al_cons([1, [Hd, al_car(Args)]], Kstk), Stbl, Gid);
                                                                    false -> case (Hn =:= "case") of
                                                                        true -> xa_mac_rw_eval(al_car(Args), al_cons([5, Hd, al_cdr(Args)], Kstk), Stbl, Gid);
                                                                        false -> case (Hn =:= "match") of
                                                                            true -> xa_mac_rw_eval(al_car(Args), al_cons([6, al_cdr(Args)], Kstk), Stbl, Gid);
                                                                            false -> case al_truthy(xa_str_in(Hn, "if-some", "when-some", "if-match", "when-match")) of
                                                                                true -> Bf = xa_mpat_binding_form(Hn, Args, Gid),
                                                                                xa_mac_rw_eval(al_car(Bf), Kstk, Stbl, al_cdr(Bf));
                                                                                false -> case (Hn =:= "recv-match") of
                                                                                    true -> Parsed = xa_mac_parse_recv_raw(Args, nil, nil, nil),
                                                                                    xa_mac_rw_clauses_mode(xa_mac_recv_to_clauses(Parsed), true, al_cons([9], Kstk), Stbl, Gid);
                                                                                    false -> case ((Hn =:= "map") andalso
                                                                                        al_truthy(xa_mac_even_len_p(Args)) andalso
                                                                                        al_null(xa_sb_get_val(" ?map_shad", Stbl))) of
                                                                                        true -> case (Args =:= nil orelse Args =:= []) of
                                                                                            true -> xa_mac_rw_cont(['__xa_b_make-map'], Kstk, Stbl, Gid);
                                                                                            false -> xa_mac_rw_list(Args, al_cons([8], Kstk), Stbl, Gid)
                                                                                        end;
                                                                                        false -> xa_mac_rw_list(Args, al_cons([1, [Hd]], Kstk), Stbl, Gid)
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

%% Continuation machine for `xa-mac-rw-eval` rebuilding rewritten forms, `__xa_uniq` tags, match trees, and
%% parallel thunks.
xa_mac_rw_cont(Val, Kstk, Stbl, Gid) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, Gid);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_mac_rw_cont(lists:reverse(Ndone), Rem, Stbl, Gid);
                    false -> xa_mac_rw_eval(al_car(Todo), al_cons([0, Ndone, al_cdr(Todo)], Rem), Stbl, Gid)
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_mac_rw_cont(xa_append_fast(al_nth(1, Fr), Val), Rem, Stbl, Gid);
                    false -> case (Kind =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Tinfo = al_nth(6, Fr),
                        Bval = case (Tinfo =:= nil orelse Tinfo =:= []) of
                            true -> Val;
                            false -> ['__xa_uniq', al_car(Tinfo), Val, [quote, al_cdr(Tinfo)]]
                        end,
                        Ndone_1 = al_cons([al_nth(5, Fr), Bval], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        IsStar = (string:lowercase(al_str(Hd)) =:= "let*"),
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true ->
                                Sc = xa_mac_with_map_shad(
                                    case al_truthy(IsStar) of
                                        true -> xa_mac_sym_is_map_p(al_nth(5, Fr));
                                        false -> xa_mac_bnds_bind_map_p(Ndone_1)
                                    end,
                                    Stbl,
                                    al_cons([1, [Hd, lists:reverse(Ndone_1)]], Rem)
                                ),
                                xa_mac_rw_list(Body, al_cdr(Sc), al_car(Sc), Gid);
                            false ->
                                Bn = al_car(Btodo),
                                Sc_1 = xa_mac_with_map_shad(
                                    case al_truthy(IsStar) of true -> xa_mac_sym_is_map_p(al_nth(5, Fr)); false -> nil end,
                                    Stbl,
                                    Rem
                                ),
                                xa_mac_rw_eval(
                                    al_nth(1, Bn),
                                    al_cons([2, Hd, Ndone_1, al_cdr(Btodo), Body, xa_mac_bnd_var(Bn), xa_mac_rw_bnd_type_in(Bn, al_car(Sc_1))], al_cdr(Sc_1)),
                                    al_car(Sc_1),
                                    Gid
                                )
                        end;
                        false -> case (Kind =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            Todo_1 = al_nth(2, Fr),
                            case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                true -> xa_mac_rw_cont(lists:reverse(Ndone_2), Rem, Stbl, Gid);
                                false -> xa_mac_rw_list(al_car(Todo_1), al_cons([3, Ndone_2, al_cdr(Todo_1)], Rem), Stbl, Gid)
                            end;
                            false -> case (Kind =:= 4) of
                                true -> Ncl = al_cons(al_nth(3, Fr), Val),
                                Ndone_3 = al_cons(Ncl, al_nth(1, Fr)),
                                Todo_2 = al_nth(2, Fr),
                                PatP = xa_nth_safe(4, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_mac_rw_cont(lists:reverse(Ndone_3), Rem, Stbl, Gid);
                                    false ->
                                        Nxt = al_car(Todo_2),
                                        K1 = al_cons([4, Ndone_3, al_cdr(Todo_2), al_car(Nxt), PatP], Rem),
                                        Sc_2 = xa_mac_with_map_shad(
                                            case al_truthy(PatP) of true -> xa_mac_pat_binds_map_p(al_car(Nxt)); false -> nil end,
                                            Stbl,
                                            K1
                                        ),
                                        xa_mac_rw_list(al_cdr(Nxt), al_cdr(Sc_2), al_car(Sc_2), Gid)
                                end;
                                false -> case (Kind =:= 5) of
                                    true -> xa_mac_rw_clauses(al_nth(2, Fr), al_cons([1, [al_nth(1, Fr), Val]], Rem), Stbl, Gid);
                                    false -> case (Kind =:= 6) of
                                        true -> xa_mac_rw_clauses_mode(al_nth(1, Fr), true, al_cons([7, Val], Rem), Stbl, Gid);
                                        false -> case (Kind =:= 7) of
                                            true -> Mr = xa_mac_expand_match(al_nth(1, Fr), Val, Stbl, Gid),
                                            xa_mac_rw_cont(al_car(Mr), Rem, Stbl, al_cdr(Mr));
                                            false -> case (Kind =:= 8) of
                                                true -> xa_mac_rw_cont(xa_mac_build_map_put(Val, ['__xa_b_make-map']), Rem, Stbl, Gid);
                                                false -> case (Kind =:= 9) of
                                                    true -> Mr_1 = xa_mac_expand_recv_match(Val, Stbl, Gid),
                                                    xa_mac_rw_cont(al_car(Mr_1), Rem, Stbl, al_cdr(Mr_1));
                                                    false -> case (Kind =:= 10) of
                                                        true -> Form = ['__xa_future', [lambda, nil, Val]],
                                                        _Chk = xa_mac_sbx_chk(Form, Stbl),
                                                        xa_mac_rw_cont(Form, Rem, Stbl, Gid);
                                                        false -> case (Kind =:= 11) of
                                                            true -> Ndone_4 = al_cons(Val, al_nth(1, Fr)),
                                                            Btodo_1 = al_nth(2, Fr),
                                                            Lhss = al_nth(3, Fr),
                                                            Body_1 = al_nth(4, Fr),
                                                            case (Btodo_1 =:= nil orelse Btodo_1 =:= []) of
                                                                true ->
                                                                    Sc_3 = xa_mac_with_map_shad(
                                                                        xa_mac_params_bind_map_p(Lhss),
                                                                        Stbl,
                                                                        al_cons([12, lists:reverse(Lhss), lists:reverse(Ndone_4)], Rem)
                                                                    ),
                                                                    xa_mac_rw_list(Body_1, al_cdr(Sc_3), al_car(Sc_3), Gid);
                                                                false ->
                                                                    Bn_1 = al_car(Btodo_1),
                                                                    xa_mac_rw_eval(
                                                                        al_nth(1, Bn_1),
                                                                        al_cons([11, Ndone_4, al_cdr(Btodo_1), al_cons(al_car(Bn_1), Lhss), Body_1], Rem),
                                                                        Stbl,
                                                                        Gid
                                                                    )
                                                            end;
                                                            false -> case (Kind =:= 13) of
                                                                true -> xa_mac_rw_cont(Val, Rem, al_nth(1, Fr), Gid);
                                                                false -> case (Kind =:= 14) of
                                                                    true -> Sc_4 = xa_mac_with_map_shad(true, Stbl, al_cons([1, [al_nth(1, Fr), al_nth(2, Fr), Val]], Rem)),
                                                                    xa_mac_rw_list(al_nth(3, Fr), al_cdr(Sc_4), al_car(Sc_4), Gid);
                                                                    false -> Lhss_1 = al_nth(1, Fr),
                                                                    Vals = al_nth(2, Fr),
                                                                    case (Lhss_1 =:= nil orelse Lhss_1 =:= []) of
                                                                        true ->
                                                                            Form_1 = ['let' | al_cons(nil, Val)],
                                                                            _Chk_1 = xa_mac_sbx_chk(Form_1, Stbl),
                                                                            xa_mac_rw_cont(Form_1, Rem, Stbl, Gid);
                                                                        false ->
                                                                            Gs = xa_mac_gensym_pfx("__pl_", Gid),
                                                                            Gsym = al_car(Gs),
                                                                            Gid1 = al_cdr(Gs),
                                                                            Thunks = xa_mac_par_build_thunks(Lhss_1, Vals, Stbl, nil),
                                                                            Extbnds = xa_mac_par_build_extracts(Lhss_1, Gsym, 0, Stbl, nil),
                                                                            Inner = ['let' | al_cons(Extbnds, Val)],
                                                                            Form_2 = ['let', [[Gsym, ['__xa_par_run', al_cons('__xa_par_vec', Thunks)]]], Inner],
                                                                            _Chk_2 = xa_mac_sbx_chk(Form_2, Stbl),
                                                                            xa_mac_rw_cont(Form_2, Rem, Stbl, Gid1)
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

%% Macro-expands any refinement predicate expressions attached to typed `defun` parameters.
xa_mac_rw_param_preds(Ps, Stbl, Gid, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Gid);
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                true ->
                    Pred = al_nth(2, P),
                    case al_truthy(xa_mac_has_match_loop([Pred])) of
                        true ->
                            Rw = xa_mac_rw_eval(Pred, nil, Stbl, Gid),
                            xa_mac_rw_param_preds(
                                al_cdr(Ps),
                                Stbl,
                                al_cdr(Rw),
                                al_cons([al_nth(0, P), al_nth(1, P), al_car(Rw)], Acc)
                            );
                        false -> xa_mac_rw_param_preds(al_cdr(Ps), Stbl, Gid, al_cons(P, Acc))
                    end;
                false -> xa_mac_rw_param_preds(al_cdr(Ps), Stbl, Gid, al_cons(P, Acc))
            end
    end.

%% Macro-expands the parameter and return refinement predicates of the helpers a `struct` / `data` expansion just
%% emitted, the forms of `nacc` ahead of `prev`, as the definition arm does for a written `def`. A field invariant
%% holding a typed `let`, `bind`, `match` or other sugar reached the generated constructor, accessor and updater
%% contracts raw, and `-O2` rejected them ("Malformed let form"). Returns `(forms . gid)`.
xa_mac_rw_gen_preds(Nacc, Prev, Stbl, Gid, Racc) ->
    case ((Nacc =:= Prev) orelse al_null((is_list(Nacc) andalso Nacc =/= []))) of
        true -> al_cons(xa_rev_prepend(Racc, Nacc), Gid);
        false ->
            R = xa_mac_rw_gen_defun(al_car(Nacc), Stbl, Gid),
            xa_mac_rw_gen_preds(al_cdr(Nacc), Prev, Stbl, al_cdr(R), al_cons(al_car(R), Racc))
    end.

%% One generated helper `(defun hdr params -> ret body)` with its parameter and return predicates macro-expanded under
%% the helper's own type parameters, or the form itself when none needs it. Returns `(form . gid)`.
xa_mac_rw_gen_defun(F, Stbl, Gid) ->
    case al_null(((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (al_str(al_car(F)) =:= "defun") andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))))) of
        true -> al_cons(F, Gid);
        false ->
            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
            Hasret = al_nth(0, Sig),
            case (al_null(xa_mac_params_need_p(al_nth(2, F))) andalso
                al_null(xa_mac_ret_needs_p(Hasret, al_nth(1, Sig)))) of
                true -> al_cons(F, Gid);
                false ->
                    Hdr = al_nth(1, F),
                    Tps = case (is_list(Hdr) andalso Hdr =/= []) of
                        true -> al_nth(2, xa_parse_fn_hdr(Hdr, "Function error"));
                        false -> nil
                    end,
                    Fnstbl = case (is_list(Hdr) andalso Hdr =/= []) of
                        true -> xa_avl_put("__fn_tparams", xa_str_list_to_avl(Tps, nil), Stbl);
                        false -> Stbl
                    end,
                    Rwp = xa_mac_rw_param_preds(al_nth(2, F), Fnstbl, Gid, nil),
                    Rwr = xa_mac_rw_ret_pred(Hasret, al_nth(1, Sig), Fnstbl, al_cdr(Rwp)),
                    Withcap = case al_truthy(al_nth(2, Sig)) of
                        true -> al_cons(al_nth(3, Sig), al_nth(4, Sig));
                        false -> al_nth(4, Sig)
                    end,
                    Nrest = case al_truthy(Hasret) of
                        true -> ['->' | al_cons(al_car(Rwr), Withcap)];
                        false -> Withcap
                    end,
                    al_cons([al_car(F) | [Hdr | al_cons(al_car(Rwp), Nrest)]], al_cdr(Rwr))
            end
    end.

%% Macro-expands an optional return-type refinement predicate while leaving plain/generic return types untouched.
xa_mac_rw_ret_pred(Hasret, Rawret, Stbl, Gid) ->
    case (Hasret =:= nil orelse Hasret =:= []) of
        true -> al_cons(Rawret, Gid);
        false ->
            Fntp = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false ->
                    H = xa_avl_get("__fn_tparams", Stbl),
                    case (H =:= nil orelse H =:= []) of
                        true -> nil;
                        false -> al_cdr(H)
                    end
            end,
            Sp = xa_split_ret_refinement_tp(Rawret, Stbl, nil, Fntp),
            case al_null(al_cdr(Sp)) of
                true -> al_cons(Rawret, Gid);
                false -> case al_truthy(xa_mac_has_match_loop([al_cdr(Sp)])) of
                    true -> Rw = xa_mac_rw_eval(al_cdr(Sp), nil, Stbl, Gid),
                    al_cons([al_car(Sp), al_car(Rw)], al_cdr(Rw));
                    false -> al_cons(Rawret, Gid)
                end
            end
    end.

%% Adds the names bound by a parameter list (bare symbols and `(name T ...)` entries) to an AVL set.
xa_mac_param_names_avl(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true ->
            case (is_atom(Ps) andalso (not (Ps =:= nil orelse Ps =:= []))) of
                true -> xa_avl_put(string:lowercase(al_str(Ps)), true, Acc);
                false -> Acc
            end;
        false ->
            P = al_car(Ps),
            xa_mac_param_names_avl(
                al_cdr(Ps),
                case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> xa_avl_put(string:lowercase(al_str(P)), true, Acc);
                    false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                        true -> xa_avl_put(string:lowercase(al_str(al_car(P))), true, Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Adds the binder names of a `let`/`let*`/`par-let` binding list (plain or typed binders) to an AVL set.
xa_mac_bnd_names_avl(Bnds, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            V = case is_atom(B) of
                true -> B;
                false -> case (is_list(B) andalso B =/= []) of
                    true -> xa_mac_bnd_var(B);
                    false -> nil
                end
            end,
            xa_mac_bnd_names_avl(
                al_cdr(Bnds),
                case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                    true -> xa_avl_put(string:lowercase(al_str(V)), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Adds every symbol of a pattern (any of them may be a pattern variable, including `:kw` puns) to an AVL set.
xa_mac_pat_syms_avl(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            P = al_car(Stk),
            case (is_list(P) andalso P =/= []) of
                true -> xa_mac_pat_syms_avl([al_car(P) | al_cons(al_cdr(P), al_cdr(Stk))], Acc);
                false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> S = string:lowercase(al_str(P)),
                    Acc1 = xa_avl_put(S, true, Acc),
                    Acc2 = case ((al_len(S) >= 2) andalso (al_at(S, 0) =:= 58)) of
                        true -> xa_avl_put(al_sub(S, 1, al_len(S)), true, Acc1);
                        false -> Acc1
                    end,
                    xa_mac_pat_syms_avl(al_cdr(Stk), Acc2);
                    false -> xa_mac_pat_syms_avl(al_cdr(Stk), Acc)
                end
            end
    end.

%% Adds the pattern symbols of every `match`/`recv-match` clause to an AVL set.
xa_mac_cls_pat_syms_avl(Cls, Acc) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false -> case al_pairp(al_car(Cls)) of
            true -> xa_mac_cls_pat_syms_avl(al_cdr(Cls), xa_mac_pat_syms_avl([al_car(al_car(Cls))], Acc));
            false -> xa_mac_cls_pat_syms_avl(al_cdr(Cls), Acc)
        end
    end.

%% Explicit-stack scan collecting every name a definition body may rebind or assign: let/lambda/bind binders,
%% nested definition names and parameters, match/recv-match pattern symbols, and setq/defvar targets.
xa_mac_body_binders(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_mac_body_binders(Rem, Acc);
                false ->
                    Hd = al_car(E),
                    Args = al_cdr(E),
                    Hn = case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                        true -> string:lowercase(al_str(Hd));
                        false -> ""
                    end,
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_mac_body_binders(Rem, Acc);
                        false ->
                            Nacc = case al_null((is_list(Args) andalso Args =/= [])) of
                                true -> Acc;
                                false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                    true -> xa_mac_bnd_names_avl(al_car(Args), Acc);
                                    false -> case ((Hn =:= "lambda") orelse (Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                        true -> xa_mac_param_names_avl(al_car(Args), Acc);
                                        false -> case ((Hn =:= "def") orelse
                                            (Hn =:= "defun") orelse
                                            (Hn =:= "def-") orelse
                                            (Hn =:= "defun-local") orelse
                                            (Hn =:= "defmacro")) of
                                            true -> xa_mac_param_names_avl(
                                                case al_pairp(al_cdr(Args)) of
                                                    true -> al_nth(1, Args);
                                                    false -> nil
                                                end,
                                                xa_mac_param_names_avl([al_car(Args)], Acc)
                                            );
                                            false -> case ((Hn =:= "setq") orelse (Hn =:= "__xa_setq") orelse (Hn =:= "defvar")) of
                                                true -> xa_mac_param_names_avl([al_car(Args)], Acc);
                                                false -> case ((Hn =:= "if-some") orelse
                                                    (Hn =:= "when-some") orelse
                                                    (Hn =:= "if-match") orelse
                                                    (Hn =:= "when-match") orelse
                                                    (Hn =:= "for") orelse
                                                    (Hn =:= "dotimes") orelse
                                                    (Hn =:= "dolist")) of
                                                    true -> xa_mac_pat_syms_avl([al_car(Args)], Acc);
                                                    false -> case (Hn =:= "match") of
                                                        true -> xa_mac_cls_pat_syms_avl(al_cdr(Args), Acc);
                                                        false -> case (Hn =:= "recv-match") of
                                                            true -> xa_mac_cls_pat_syms_avl(Args, Acc);
                                                            false -> Acc
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end,
                            xa_mac_body_binders(xa_ffi_push_any(E, Rem), Nacc)
                    end
            end
    end.

%% Collects `name -> raw type` for the typed parameters `(name T ...)` that the body never rebinds.
xa_mac_typed_params(Params, Rebound, Acc) ->
    case al_null((is_list(Params) andalso Params =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Params),
            Nacc = case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P))) andalso
                al_pairp(al_cdr(P)) andalso
                al_null(xa_sb_has_p(string:lowercase(al_str(al_car(P))), Rebound))) of
                true -> xa_avl_put(string:lowercase(al_str(al_car(P))), al_nth(1, P), Acc);
                false -> Acc
            end,
            xa_mac_typed_params(al_cdr(Params), Rebound, Nacc)
    end.

%% Scopes a definition body's macro table with typed parameters that are never rebound. Untyped definitions
%% cannot contribute an ADT type argument, so they do not need a whole-body binder scan.
xa_mac_def_scope_stbl(Params, Body, Stbl) ->
    Typed = xa_mac_typed_params(Params, nil, nil),
    Scoped = case (Typed =:= nil orelse Typed =:= []) of
        true -> nil;
        false ->
            Rebound = xa_mac_body_binders(Body, nil),
            case (Rebound =:= nil orelse Rebound =:= []) of
                true -> Typed;
                false -> xa_mac_typed_params(Params, Rebound, nil)
            end
    end,
    xa_avl_put(" ?mtparams", Scoped, Stbl).

%% Count only the new output spine cells and their forms. Its unchanged suffix is already counted.
xa_mac_top_count_new(Acc, Prev, Cnt, Lim) ->
    case (Cnt > Lim) of
        true -> error("Sandbox error: expanded expression too large");
        false -> case (Acc =:= Prev) of
            true -> Cnt;
            false -> xa_mac_top_count_new(
                al_cdr(Acc),
                Prev,
                xa_mac_count_nodes_spine(al_car(Acc), nil, (Cnt + 1), Lim),
                Lim
            )
        end
    end.

%% Scopes `stbl` with `__fn_tparams` when a `__xa_mod_top` form wraps a generic `def`/`defun`, so `let` binder
%% validation inside module-scoped generics sees the function's type parameters.
xa_mac_mod_top_stbl(Inner, Stbl) ->
    case ((is_list(Inner) andalso Inner =/= []) andalso
        is_atom(al_car(Inner)) andalso
        al_pairp(al_cdr(Inner)) andalso
        al_pairp(al_nth(1, Inner)) andalso
        al_truthy(xa_str_in(string:lowercase(al_str(al_car(Inner))), "def", "def-", "defun", "defun-local"))) of
        true ->
            Hi = xa_parse_fn_hdr(al_nth(1, Inner), "Function error"),
            xa_avl_put("__fn_tparams", xa_str_list_to_avl(al_nth(2, Hi), nil), Stbl);
        false -> Stbl
    end.

%% Check the size of newly emitted forms before expanding the next top-level form.
xa_mac_top_next(Forms, Stbl, Gid, Acc, Prev, Lim, Cnt) ->
    N = case (Lim =:= nil orelse Lim =:= []) of
        true -> Cnt;
        false -> xa_mac_top_count_new(Acc, Prev, Cnt, Lim)
    end,
    xa_mac_expand_top_counted(Forms, Stbl, Gid, Acc, Lim, N).

%% Iterate the top-level expansion, retaining the sandbox node count across steps.
xa_mac_expand_top_counted(Forms, Stbl, Gid, Acc, Lim, Cnt) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> Hn = al_str(al_car(F)),
                case al_truthy(xa_nt_carrier_p(F)) of
                    true -> R = xa_mac_rw_gen_preds(xa_nt_expand_decl(F, Stbl, Acc), Acc, Stbl, Gid, nil),
                    xa_mac_top_next(Rem, Stbl, al_cdr(R), al_car(R), Acc, Lim, Cnt);
                    false -> case ((Hn =:= "defstruct") orelse (Hn =:= "struct")) of
                        true -> R_1 = xa_mac_rw_gen_preds(xa_mac_expand_defstruct(F, Stbl, Acc), Acc, Stbl, Gid, nil),
                        xa_mac_top_next(Rem, Stbl, al_cdr(R_1), al_car(R_1), Acc, Lim, Cnt);
                        false -> case (Hn =:= "data") of
                            true -> R_2 = xa_mac_rw_gen_preds(xa_mac_expand_data(F, Stbl, Acc), Acc, Stbl, Gid, nil),
                            xa_mac_top_next(Rem, Stbl, al_cdr(R_2), al_car(R_2), Acc, Lim, Cnt);
                            false -> case ((Hn =:= "export") orelse
                                (Hn =:= "extern-c") orelse
                                (Hn =:= "export-c") orelse
                                (Hn =:= "__xa_mod_priv_meta") orelse
                                (Hn =:= "__xa_struct_meta") orelse
                                (Hn =:= "__xa_data_meta") orelse
                                (Hn =:= "__xa_type_meta") orelse
                                (Hn =:= "__xa_newtype_meta")) of
                                true -> xa_mac_top_next(Rem, Stbl, Gid, al_cons(F, Acc), Acc, Lim, Cnt);
                                false -> case (Hn =:= "__xa_mod_top") of
                                    true -> Inner = al_nth(2, F),
                                    case al_null(xa_mac_has_match_loop([Inner])) of
                                        true -> xa_mac_top_next(Rem, Stbl, Gid, al_cons(F, Acc), Acc, Lim, Cnt);
                                        false ->
                                            Rw = xa_mac_rw_eval(Inner, nil, xa_mac_mod_top_stbl(Inner, Stbl), Gid),
                                            xa_mac_top_next(
                                                Rem,
                                                Stbl,
                                                al_cdr(Rw),
                                                al_cons(['__xa_mod_top', al_nth(1, F), al_car(Rw)], Acc),
                                                Acc,
                                                Lim,
                                                Cnt
                                            )
                                    end;
                                    false -> case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                                        true -> Normhd = case ((Hn =:= "def") orelse (Hn =:= "defun")) of
                                            true -> defun;
                                            false -> 'defun-local'
                                        end,
                                        Hdr = al_nth(1, F),
                                        Fnstbl = case (is_list(Hdr) andalso Hdr =/= []) of
                                            true ->
                                                Hi = xa_parse_fn_hdr(Hdr, "Function error"),
                                                xa_avl_put("__fn_tparams", xa_str_list_to_avl(al_nth(2, Hi), nil), Stbl);
                                            false -> Stbl
                                        end,
                                        Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                                        Hasret = al_nth(0, Sig),
                                        Rawret = al_nth(1, Sig),
                                        Hascap = al_nth(2, Sig),
                                        Rawcap = al_nth(3, Sig),
                                        Body = al_nth(4, Sig),
                                        BodyNeeds = xa_mac_has_match_loop(Body),
                                        case ((BodyNeeds =:= nil orelse BodyNeeds =:= []) andalso
                                            al_null(xa_mac_params_need_p(al_nth(2, F))) andalso
                                            al_null(xa_mac_ret_needs_p(Hasret, Rawret))) of
                                            true ->
                                                Nf = case ((Hn =:= "def") orelse (Hn =:= "def-")) of
                                                    true -> al_cons(Normhd, al_cdr(F));
                                                    false -> F
                                                end,
                                                xa_mac_top_next(Rem, Stbl, Gid, al_cons(Nf, Acc), Acc, Lim, Cnt);
                                            false ->
                                                Rwp = xa_mac_rw_param_preds(al_nth(2, F), Fnstbl, Gid, nil),
                                                Rwr = xa_mac_rw_ret_pred(Hasret, Rawret, Fnstbl, al_cdr(Rwp)),
                                                BodyStbl = begin
                                                    S0 = xa_mac_def_scope_stbl(al_nth(2, F), Body, Fnstbl),
                                                    case (al_truthy(xa_mac_params_bind_map_p(al_nth(2, F))) andalso
                                                        al_null(xa_sb_get_val(" ?map_shad", S0))) of
                                                        true -> xa_avl_put(" ?map_shad", true, S0);
                                                        false -> S0
                                                    end
                                                end,
                                                Rw_1 = case al_truthy(BodyNeeds) of
                                                    true -> xa_mac_rw_list(Body, nil, BodyStbl, al_cdr(Rwr));
                                                    false -> al_cons(Body, al_cdr(Rwr))
                                                end,
                                                Withcap = case al_truthy(Hascap) of
                                                    true -> al_cons(Rawcap, al_car(Rw_1));
                                                    false -> al_car(Rw_1)
                                                end,
                                                Nrest = case al_truthy(Hasret) of
                                                    true -> ['->' | al_cons(al_car(Rwr), Withcap)];
                                                    false -> Withcap
                                                end,
                                                Nf_1 = [Normhd | [Hdr | al_cons(al_car(Rwp), Nrest)]],
                                                xa_mac_top_next(Rem, Stbl, al_cdr(Rw_1), al_cons(Nf_1, Acc), Acc, Lim, Cnt)
                                        end;
                                        false -> case al_null(xa_mac_has_match_loop([F])) of
                                            true -> xa_mac_top_next(Rem, Stbl, Gid, al_cons(F, Acc), Acc, Lim, Cnt);
                                            false -> Rw_2 = xa_mac_rw_eval(F, nil, Stbl, Gid),
                                            xa_mac_top_next(Rem, Stbl, al_cdr(Rw_2), al_cons(al_car(Rw_2), Acc), Acc, Lim, Cnt)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case al_null(xa_mac_has_match_loop([F])) of
                    true -> xa_mac_top_next(Rem, Stbl, Gid, al_cons(F, Acc), Acc, Lim, Cnt);
                    false -> Rw_3 = xa_mac_rw_eval(F, nil, Stbl, Gid),
                    xa_mac_top_next(Rem, Stbl, al_cdr(Rw_3), al_cons(al_car(Rw_3), Acc), Acc, Lim, Cnt)
                end
            end
    end.

%% Lower top-level sugar and enforce the same size bound after each step, without rescanning prior output.
xa_mac_expand_top_loop(Forms, Stbl, Gid, Acc) ->
    Stbl1 = case (al_truthy(xa_mac_forms_def_map_p(Forms)) andalso al_null(xa_sb_get_val(" ?map_shad", Stbl))) of
        true -> xa_avl_put(" ?map_shad", true, Stbl);
        false -> Stbl
    end,
    Hit = xa_avl_get("__sbx_nodelim", Stbl1),
    Lim = al_cdr(Hit),
    Cnt = case (Hit =:= nil orelse Hit =:= []) of
        true -> 0;
        false -> xa_mac_count_nodes_spine(Acc, nil, 0, Lim)
    end,
    case (al_truthy(Hit) andalso (Cnt > Lim)) of
        true -> error("Sandbox error: expanded expression too large");
        false -> xa_mac_expand_top_counted(Forms, Stbl1, Gid, Acc, Lim, Cnt)
    end.

%% Whitelist of compiler-synthesized `__xa_*` internal ops forbidden in raw user source code.
xa_internal_op_name_p(Hn) ->
    xa_str_in(
        Hn,
        "__xa_raw_f64_struct",
        "__xa_raw_f64_ref",
        "__xa_raw_i64_struct",
        "__xa_raw_i64_ref",
        "__xa_raw_f64_struct_p",
        "__xa_raw_i64_struct_p",
        "__xa_plain_vec_p",
        "__xa_lam_ret",
        "__xa_recv_stash_take",
        "__xa_recv_stash_put",
        "__xa_recv_deadline",
        "__xa_recv_mbox_raw",
        "__xa_uniq",
        "__xa_while",
        "__xa_setq",
        "__xa_str_range_to_sym",
        "__xa_map_get_str_range",
        "__xa_mod_priv_meta",
        "__xa_mod_meta",
        "__xa_mod_top",
        "__xa_contract_fail",
        "__xa_contract_nonnegative",
        "__xa_contract_assert",
        "__xa_contract_check",
        "__xa_str_range_eq",
        "__xa_str_range_to_str",
        "__xa_slice_chk",
        "__xa_struct_meta",
        "__xa_data_meta",
        "__xa_type_meta",
        "__xa_par_run",
        "__xa_future",
        "__xa_par_vec",
        "__xa_par_ref",
        "__xa_ffi_cb",
        "__xa_ntbase",
        "__xa_ntu",
        "__xa_ntb",
        "__xa_ntwrap",
        "__xa_ntunwrap",
        "__xa_newtype_meta"
    ).

%% Tests whether an identifier uses the `__xa_licm_` prefix exempted for compiler-hoisted LICM bindings.
xa_chk_licm_pfx_p(S) ->
    ((al_len(S) >= 10) andalso
        (al_at(S, 0) =:= 95) andalso
        (al_at(S, 1) =:= 95) andalso
        (al_sub(string:lowercase(S), 0, 10) =:= "__xa_licm_")).

%% Tests whether an identifier starts with the reserved `xa-std-` embedded-stdlib prefix (case-insensitive).
xa_chk_std_bind_p(S) ->
    case (al_len(S) >= 7) of
        true ->
            case al_truthy(begin
                C0 = al_at(S, 0),
                ((C0 =:= 120) orelse (C0 =:= 88))
            end) of
                true ->
                    (al_sub(string:lowercase(S), 0, 7) =:= "xa-std-");
                false -> nil
            end;
        false -> nil
    end.

%% Rejects local binders naming reserved `__xa_*` compiler internals, `quote`, or `xa-std-*` stdlib hooks.
xa_chk_bad_local_bind_p(S, AllowLicm) ->
    case xa_chk_bad_bind_p(S, AllowLicm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_chk_std_bind_p(S)
    end.

%% Rejects binding `quote`, `__xa_vec_lit`, internal compiler ops, or reserved `__xa_` names (optionally
%% allowing `__xa_licm_` while also rejecting `xa-std-*` local binders when `allow-licm` is true).
xa_chk_bad_bind_p(S, AllowLicm) ->
    N = al_len(S),
    case (N < 5) of
        true -> nil;
        false ->
            C0 = al_at(S, 0),
            case (C0 =:= 95) of
                true -> case (al_at(S, 1) =:= 95) of
                    true ->
                        Low = string:lowercase(S),
                        case (Low =:= "__xa_vec_lit") of
                            true -> true;
                            false -> case al_truthy(xa_internal_op_name_p(Low)) of
                                true -> true;
                                false -> case (al_sub(Low, 0, 5) =:= "__xa_") of
                                    true -> case al_truthy(AllowLicm) of
                                        true -> al_null(xa_chk_licm_pfx_p(Low));
                                        false -> true
                                    end;
                                    false -> nil
                                end
                            end
                        end;
                    false -> nil
                end;
                false -> case (al_truthy(AllowLicm) andalso ((C0 =:= 120) orelse (C0 =:= 88)) andalso (N >= 7)) of
                    true -> (al_sub(string:lowercase(S), 0, 7) =:= "xa-std-");
                    false -> case ((N =:= 5) andalso ((C0 =:= 113) orelse (C0 =:= 81))) of
                        true -> (string:lowercase(S) =:= "quote");
                        false -> nil
                    end
                end
            end
    end.

%% Rejects value-position references to internal compiler ops or reserved `__xa_` symbols outside LICM temps.
xa_chk_bad_val_sym_p(S) ->
    case ((al_len(S) >= 5) andalso (al_at(S, 0) =:= 95) andalso (al_at(S, 1) =:= 95)) of
        true ->
            Low = string:lowercase(S),
            case ((Low =:= "__xa_vec_lit") orelse al_truthy(xa_internal_op_name_p(Low))) of
                true -> true;
                false -> ((al_sub(Low, 0, 5) =:= "__xa_") andalso al_null(xa_chk_licm_pfx_p(Low)))
            end;
        false -> nil
    end.

%% Recognizes unshadowable control/effectful builtins that module macro templates shield via `__xa_b_*`
%% aliases (`error` plus every non-internal capability-bearing builtin in `xa-op-required-cap`).
xa_mtp_shielded_bi_p(Nm) ->
    ((Nm =:= "error") orelse
        ((not ((al_len(Nm) >= 5) andalso (al_sub(Nm, 0, 5) =:= "__xa_"))) andalso
            (not al_null(xa_op_required_cap(Nm))))).

%% Rejects call-head uses of internal compiler ops or reserved `__xa_` symbols (allowing reader-generated
%% `__xa_vec_lit`, shielded hygienic macro builtin aliases, and stash hooks only in trusted evaluator builds).
xa_chk_bad_op_head_opts(S, AllowStash) ->
    case ((al_len(S) >= 5) andalso (al_at(S, 0) =:= 95) andalso (al_at(S, 1) =:= 95)) of
        true ->
            Low = string:lowercase(S),
            case (al_truthy(AllowStash) andalso
                ((Low =:= "__xa_recv_stash_take") orelse (Low =:= "__xa_recv_stash_put"))) of
                true -> nil;
                false -> case al_truthy(xa_internal_op_name_p(Low)) of
                    true -> true;
                    false -> case (Low =:= "__xa_vec_lit") of
                        true -> nil;
                        false -> case ((al_len(Low) > 7) andalso
                            (al_sub(Low, 0, 7) =:= "__xa_b_") andalso
                            al_truthy(xa_mtp_shielded_bi_p(al_sub(Low, 7, al_len(Low))))) of
                            true -> nil;
                            false -> (al_sub(Low, 0, 5) =:= "__xa_")
                        end
                    end
                end
            end;
        false -> nil
    end.

%% Pushes expressions tagged with top-level flag onto the internal-op preflight validation stack.
xa_chk_push_exprs(Xs, Istop, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_chk_push_exprs(al_cdr(Xs), Istop, al_cons(al_cons(al_car(Xs), Istop), Acc));
            false -> al_cons(al_cons(Xs, Istop), Acc)
        end
    end.

%% Pushes all elements of a proper expression list onto the validation worklist, rejecting dotted tails.
xa_chk_push_proper_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_chk_push_proper_list(al_cdr(Xs), al_cons(al_car(Xs), Acc));
            false -> error("Malformed expression: improper argument list")
        end
    end.

%% Pushes expressions of a proper list tagged with top-level flag onto the validation stack, rejecting dotted tails.
xa_chk_push_proper_exprs(Xs, Istop, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_chk_push_proper_exprs(al_cdr(Xs), Istop, al_cons(al_cons(al_car(Xs), Istop), Acc));
            false -> error("Malformed expression: improper argument list")
        end
    end.

%% Explicit-stack check ensuring struct/data/type declarations contain no forbidden internal compiler symbols. A
%% `#(...)` vector literal in a refinement predicate (the `__xa_vec_lit` form, or a vector object from the daemon's
%% reader) has only its elements checked: data, and the holes of a quasiquoted template.
xa_chk_decl_loop(Dstk) ->
    case (Dstk =:= nil orelse Dstk =:= []) of
        true -> true;
        false ->
            D = al_car(Dstk),
            Rem = al_cdr(Dstk),
            case is_atom(D) of
                true -> Dn = al_str(D),
                case al_truthy(xa_chk_bad_bind_p(Dn, nil)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ Dn));
                    false -> xa_chk_decl_loop(Rem)
                end;
                false -> case al_truthy(xa_sym_type_quote_p(D)) of
                    true -> xa_chk_decl_loop(Rem);
                    false -> case ((is_list(D) andalso D =/= []) andalso
                        is_atom(al_car(D)) andalso
                        (al_str(al_car(D)) =:= "__xa_vec_lit")) of
                        true -> xa_chk_decl_loop(xa_ffi_push_any(al_cdr(D), Rem));
                        false -> case (is_tuple(D) andalso element(1, D) =:= al_vec) of
                            true -> xa_chk_decl_loop(xa_append_fast(xa_qq_vec_to_list(D, (al_len(D) - 1), nil), Rem));
                            false -> case (is_list(D) andalso D =/= []) of
                                true -> xa_chk_decl_loop(xa_ffi_push_any(D, Rem));
                                false -> xa_chk_decl_loop(Rem)
                            end
                        end
                    end
                end
            end
    end.

%% Validates `let`/`let*`/`par-let` binding names and type specs against reserved internal ops while
%% queueing RHS expressions.
xa_chk_let_bnds(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Acc;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> al_cons([Bnds], Acc);
            false -> B = al_car(Bnds),
            case (is_list(B) andalso B =/= []) of
                true ->
                    V = al_car(B),
                    _Ok = case is_atom(V) of
                        true -> case al_truthy(xa_chk_bad_local_bind_p(al_str(V), true)) of
                            true -> error(("Forbidden internal compiler op in user code: " ++ al_str(V)));
                            false -> true
                        end;
                        false -> case (is_list(V) andalso V =/= []) of
                            true -> Vn = al_car(V),
                            case is_atom(Vn) of
                                true ->
                                    _Vok = case al_truthy(xa_chk_bad_local_bind_p(al_str(Vn), true)) of
                                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Vn)));
                                        false -> true
                                    end,
                                    xa_chk_decl_loop(xa_ffi_push_any(al_cdr(V), nil));
                                false -> xa_chk_decl_loop([V])
                            end;
                            false -> true
                        end
                    end,
                    xa_chk_let_bnds(al_cdr(Bnds), xa_chk_push_exprs(al_cdr(B), nil, Acc));
                false ->
                    _Ok_1 = case (is_atom(B) andalso al_truthy(xa_chk_bad_local_bind_p(al_str(B), true))) of
                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(B)));
                        false -> true
                    end,
                    xa_chk_let_bnds(al_cdr(Bnds), Acc)
            end
        end
    end.

%% Queues all test and body subexpressions of `cond` clauses for internal-op and shape validation.
xa_chk_cond_cls(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons([Cls], Acc);
            false -> Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_chk_cond_cls(al_cdr(Cls), xa_chk_push_exprs(Cl, nil, Acc));
                false -> xa_chk_cond_cls(al_cdr(Cls), al_cons([Cl], Acc))
            end
        end
    end.

%% Queues `case` clause bodies for validation while skipping literal datum key lists.
xa_chk_case_cls(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons([Cls], Acc);
            false -> Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_chk_case_cls(al_cdr(Cls), xa_chk_push_exprs(al_cdr(Cl), nil, Acc));
                false -> xa_chk_case_cls(al_cdr(Cls), al_cons([Cl], Acc))
            end
        end
    end.

%% Explicit-stack validator rejecting forbidden `__xa_*` binders or op heads inside `match`/`recv-match` patterns.
xa_chk_pat_loop(Pstk) ->
    case (Pstk =:= nil orelse Pstk =:= []) of
        true -> true;
        false ->
            P = al_car(Pstk),
            Rem = al_cdr(Pstk),
            case is_atom(P) of
                true -> Pn = al_str(P),
                case al_truthy(xa_chk_bad_local_bind_p(Pn, nil)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ Pn));
                    false -> xa_chk_pat_loop(Rem)
                end;
                false -> case al_null((is_list(P) andalso P =/= [])) of
                    true -> xa_chk_pat_loop(Rem);
                    false -> Hd = al_car(P),
                    case is_atom(Hd) of
                        true ->
                            Hn = string:lowercase(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_chk_pat_loop(Rem);
                                false -> case al_truthy(xa_chk_bad_bind_p(Hn, nil)) of
                                    true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Hd)));
                                    false -> xa_chk_pat_loop(xa_ffi_push_any(al_cdr(P), Rem))
                                end
                            end;
                        false -> xa_chk_pat_loop(xa_ffi_push_any(P, Rem))
                    end
                end
            end
    end.

%% Validates patterns and queues guard/body expressions for every clause of a `match` form.
xa_chk_match_cls(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons([Cls], Acc);
            false -> Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    _Pok = xa_chk_pat_loop([al_car(Cl)]),
                    xa_chk_match_cls(al_cdr(Cls), xa_chk_push_exprs(al_cdr(Cl), nil, Acc));
                false -> xa_chk_match_cls(al_cdr(Cls), al_cons([Cl], Acc))
            end
        end
    end.

%% Validates `recv-match` patterns, `:when` guards, bodies, and `:after` timeout clauses against internal compiler ops.
xa_chk_recv_cls(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons([Cls], Acc);
            false -> Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_chk_recv_cls(al_cdr(Cls), al_cons([Cl], Acc));
                false ->
                    Pat = al_car(Cl),
                    case ((is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after")) of
                        true ->
                            xa_chk_recv_cls(
                                al_cdr(Cls),
                                xa_chk_push_exprs(al_cdr(Cl), nil, xa_chk_push_exprs(al_cdr(Pat), nil, Acc))
                            );
                        false ->
                            _Pok = xa_chk_pat_loop([Pat]),
                            Rest = al_cdr(Cl),
                            Exprs = case ((is_list(Rest) andalso Rest =/= []) andalso
                                is_atom(al_car(Rest)) andalso
                                (string:lowercase(al_str(al_car(Rest))) =:= ":when")) of
                                true -> al_cdr(Rest);
                                false -> Rest
                            end,
                            xa_chk_recv_cls(al_cdr(Cls), xa_chk_push_exprs(Exprs, nil, Acc))
                    end
            end
        end
    end.

%% Validates symbol elements as non-internal binders and queues any compound elements for expression checking.
xa_chk_syms_or_exprs(Xs, AllowLicm, Rem) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Rem;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> case is_atom(Xs) of
                true ->
                    case al_truthy(xa_chk_bad_local_bind_p(al_str(Xs), AllowLicm)) of
                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Xs)));
                        false -> Rem
                    end;
                false -> al_cons([Xs], Rem)
            end;
            false -> X = al_car(Xs),
            case is_atom(X) of
                true ->
                    case al_truthy(xa_chk_bad_local_bind_p(al_str(X), AllowLicm)) of
                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(X)));
                        false -> xa_chk_syms_or_exprs(al_cdr(Xs), AllowLicm, Rem)
                    end;
                false -> xa_chk_syms_or_exprs(al_cdr(Xs), AllowLicm, al_cons([X], Rem))
            end
        end
    end.

%% Checks whether a `defun` parameter list consists exclusively of symbols or `(name type ...)` specs
%% (an inline refinement spec `(x i64 (> x 0))` included), so parameter and `&rest` validation still runs
%% on a signature whose earlier parameters carry refinements.
xa_chk_param_list_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> P = al_car(Ps),
            case is_atom(P) of
                true -> xa_chk_param_list_p(al_cdr(Ps));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    al_truthy(xa_asm_proper_list_p(P)) andalso
                    al_pairp(al_cdr(P))) of
                    true -> xa_chk_param_list_p(al_cdr(Ps));
                    false -> nil
                end
            end
        end
    end.

%% Recognizes the `&rest` variadic marker in a `defun`/`lambda` parameter list. Every reader and
%% `string-to-symbol` fold ASCII case on interning, so `&REST` and `|&Rest|` are this very symbol and one
%% identity test replaces the per-symbol string copies the whole-program `&rest` scans used to pay.
xa_rest_marker_p(P) ->
    (P =:= '&rest').

%% Returns the 0-based position of the `&rest` marker in a parameter list (names or specs), or `-1`.
xa_rest_marker_idx(Ps, I) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> -1;
        false -> case al_truthy(xa_rest_marker_p(al_car(Ps))) of
            true -> I;
            false -> xa_rest_marker_idx(al_cdr(Ps), (I + 1))
        end
    end.

%% Tests whether a raw `&rest` annotation denotes a list type (`list` or `(list T)`); a missing annotation
%% stays gradual and is accepted.
xa_rest_list_type_p(Rawt) ->
    case (Rawt =:= nil orelse Rawt =:= []) of
        true -> true;
        false -> case is_atom(Rawt) of
            true -> (string:lowercase(al_str(Rawt)) =:= "list");
            false -> case ((is_list(Rawt) andalso Rawt =/= []) andalso is_atom(al_car(Rawt))) of
                true -> (string:lowercase(al_str(al_car(Rawt))) =:= "list");
                false -> nil
            end
        end
    end.

%% Validates a `&rest` annotation that has already been through type-alias expansion: a list type is
%% required and `!unique` is rejected.
xa_chk_rest_type(Rawt) ->
    case al_truthy(xa_type_is_unique_p(Rawt)) of
        true -> error("Type error: &rest parameter cannot be unique");
        false -> case al_truthy(xa_bor_type_p(Rawt)) of
            true -> error(xa_bor_pos_msg());
            false -> case al_truthy(xa_rest_list_type_p(Rawt)) of
                true -> true;
                false -> error("Type error: &rest parameter annotation must be a list type")
            end
        end
    end.

%% Validates the raw annotation of the rest parameter following a `&rest` marker, if any.
xa_chk_rest_tail_type(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        al_pairp(al_car(Rest)) andalso
        al_pairp(al_cdr(al_car(Rest)))) of
        true -> xa_chk_rest_type(al_nth(1, al_car(Rest)));
        false -> true
    end.

%% Validates the shape of a parameter list after `&rest`: exactly one rest parameter, bare or `(name T)`,
%% and never `!unique` (the list-type requirement is enforced after type-alias expansion).
xa_chk_rest_tail(Rest) ->
    case al_null((is_list(Rest) andalso Rest =/= [])) of
        true -> error("Type error: &rest must be followed by a rest parameter");
        false -> case (not al_null(al_cdr(Rest))) of
            true -> error("Type error: no parameters may follow &rest");
            false -> case is_atom(al_car(Rest)) of
                true -> case al_truthy(xa_chk_bad_local_bind_p(al_str(al_car(Rest)), nil)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ al_str(al_car(Rest))));
                    false -> true
                end;
                false -> case (al_pairp(al_car(Rest)) andalso
                    al_truthy(xa_asm_proper_list_p(al_car(Rest))) andalso
                    is_atom(al_car(al_car(Rest))) andalso
                    al_pairp(al_cdr(al_car(Rest))) andalso
                    al_null(al_cdr(al_cdr(al_car(Rest))))) of
                    true -> case al_truthy(xa_chk_bad_local_bind_p(al_str(al_car(al_car(Rest))), nil)) of
                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(al_car(al_car(Rest)))));
                        false -> case al_truthy(xa_type_is_unique_p(al_nth(1, al_car(Rest)))) of
                            true -> error("Type error: &rest parameter cannot be unique");
                            false -> xa_chk_decl_loop([al_car(Rest)])
                        end
                    end;
                    false -> error("Type error: invalid &rest parameter specification")
                end
            end
        end
    end.

%% Validates typed `defun`/`lambda` parameter specs, rejecting internal compiler ops and malformed `&rest` tails.
xa_chk_typed_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> case (is_atom(Ps) andalso al_truthy(xa_chk_bad_local_bind_p(al_str(Ps), nil))) of
                true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Ps)));
                false -> true
            end;
            false -> P = al_car(Ps),
            case al_truthy(xa_rest_marker_p(P)) of
                true -> xa_chk_rest_tail(al_cdr(Ps));
                false -> case is_atom(P) of
                    true -> case al_truthy(xa_chk_bad_local_bind_p(al_str(P), nil)) of
                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(P)));
                        false -> xa_chk_typed_params(al_cdr(Ps))
                    end;
                    false -> case (is_list(P) andalso P =/= []) of
                        true -> _Sp = case (is_atom(al_car(P)) andalso al_truthy(xa_chk_std_bind_p(al_str(al_car(P))))) of
                            true -> error(("Forbidden internal compiler op in user code: " ++ al_str(al_car(P))));
                            false -> true
                        end,
                        _Ok = xa_chk_decl_loop([P]),
                        xa_chk_typed_params(al_cdr(Ps));
                        false -> xa_chk_typed_params(al_cdr(Ps))
                    end
                end
            end
        end
    end.

%% Duplicate binder / case-key checks (run on the raw user forms before expansion).
%% Extracts the bound symbol from a bare binder or typed `(name ...)` binder spec for duplicate checking.
xa_chk_binder_name(B) ->
    case is_atom(B) of
        true -> B;
        false -> case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B))) of
            true -> al_car(B);
            false -> nil
        end
    end.

%% Rejects case-insensitive duplicate parameter or variable names in `defun`, `lambda`, `bind`, and `mv-let`.
xa_chk_dup_binders(Xs, Seen, What, Ctx) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            Nm = xa_chk_binder_name(al_car(Xs)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_chk_dup_binders(al_cdr(Xs), Seen, What, Ctx);
                false ->
                    Key = string:lowercase(al_str(Nm)),
                    case al_null(al_null(xa_sb_has_p(Key, Seen))) of
                        true -> error(("Duplicate " ++ (What ++ (" " ++ (al_str(Nm) ++ (" in " ++ Ctx))))));
                        false -> xa_chk_dup_binders(al_cdr(Xs), xa_avl_put(Key, true, Seen), What, Ctx)
                    end
            end
    end.

%% Rejects duplicate variable bindings within parallel `let` and `par-let` binding lists.
xa_chk_dup_let_bnds(Bnds, Seen, Hn) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> true;
        false ->
            B = al_car(Bnds),
            Nm = case (is_list(B) andalso B =/= []) of
                true -> xa_chk_binder_name(al_car(B));
                false -> xa_chk_binder_name(B)
            end,
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_chk_dup_let_bnds(al_cdr(Bnds), Seen, Hn);
                false ->
                    Key = string:lowercase(al_str(Nm)),
                    case al_null(al_null(xa_sb_has_p(Key, Seen))) of
                        true -> error(("Duplicate binding " ++ (al_str(Nm) ++ (" in " ++ Hn))));
                        false -> xa_chk_dup_let_bnds(al_cdr(Bnds), xa_avl_put(Key, true, Seen), Hn)
                    end
            end
    end.

%% Encodes a `case` key datum with a type prefix (`y:`, `n:`, `s:`, `o:`) so distinct types never falsely collide.
xa_chk_case_key_tag(K) ->
    case (K =:= nil orelse K =:= []) of
        true -> "o:nil";
        false -> case is_atom(K) of
            true -> ("y:" ++ string:lowercase(al_str(K)));
            false -> case is_number(K) of
                true -> ("n:" ++ al_str(K));
                false -> case is_list(K) of
                    true -> ("s:" ++ K);
                    false -> ("o:" ++ al_str(K))
                end
            end
        end
    end.

%% Inserts `case` clause keys into an AVL set and raises on any duplicate key across arms.
xa_chk_case_keys(Ks, Seen) ->
    case al_null((is_list(Ks) andalso Ks =/= [])) of
        true -> Seen;
        false ->
            Tag = xa_chk_case_key_tag(al_car(Ks)),
            case al_null(al_null(xa_sb_has_p(Tag, Seen))) of
                true ->
                    error(("Duplicate case key " ++ case al_null(al_car(Ks)) of
    true -> "nil";
    false -> al_str(al_car(Ks))
end));
                false -> xa_chk_case_keys(al_cdr(Ks), xa_avl_put(Tag, true, Seen))
            end
    end.

%% Walks all non-default `case` arms to enforce uniqueness of every match key before lowering.
xa_chk_case_dups(Cls, Seen) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_null(xa_case_is_def_head_p(al_car(Cl)))) of
                true ->
                    Hd = al_car(Cl),
                    xa_chk_case_dups(
                        al_cdr(Cls),
                        xa_chk_case_keys(
                            case (is_list(Hd) andalso Hd =/= []) of
                                true -> Hd;
                                false -> case (Hd =:= nil orelse Hd =:= []) of
                                    true -> nil;
                                    false -> [Hd]
                                end
                            end,
                            Seen
                        )
                    );
                false -> xa_chk_case_dups(al_cdr(Cls), Seen)
            end
    end.

%% Dispatches pre-expansion duplicate-binder and duplicate-case-key checks by special-form head.
xa_chk_dup_form(Hn, Args) ->
    case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
        true -> Fn0 = case (is_list(Args) andalso Args =/= []) of
            true -> xa_def_hdr_name(al_car(Args));
            false -> nil
        end,
        case ((not (Fn0 =:= nil orelse Fn0 =:= [])) andalso al_pairp(al_cdr(Args))) of
            true -> xa_chk_dup_binders(al_nth(1, Args), nil, "parameter", al_str(Fn0));
            false -> true
        end;
        false -> case (Hn =:= "lambda") of
            true -> case (is_list(Args) andalso Args =/= []) of
                true -> xa_chk_dup_binders(al_car(Args), nil, "parameter", "lambda");
                false -> true
            end;
            false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                true -> case (is_list(Args) andalso Args =/= []) of
                    true -> xa_chk_dup_binders(al_car(Args), nil, "variable", Hn);
                    false -> true
                end;
                false -> case ((Hn =:= "let") orelse (Hn =:= "par-let")) of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true -> xa_chk_dup_let_bnds(al_car(Args), nil, Hn);
                        false -> true
                    end;
                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> xa_chk_case_dups(al_cdr(Args), nil);
                        false -> true
                    end
                end
            end
        end
    end.

%% Special-form shape checks (run on the raw user forms, so every pipeline -- AOT, JIT, sandbox, --eval-fast -- rejects
%% malformed special forms with a clear message instead of silently compiling them to nil / the first argument).
%% The messages mirror the reference evaluator's.
%% Computes the length of a proper list or returns `-1` if the list is improper (dotted).
xa_chk_plen(Xs, N) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_chk_plen(al_cdr(Xs), (N + 1));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> N;
            false -> -1
        end
    end.

%% Identifies special forms whose argument list shape and arity are strictly checked before expansion.
xa_chk_shape_special_p(Hn) ->
    xa_str_in(
        Hn,
        "if",
        "let",
        "par-let",
        "let*",
        "quote",
        "setq",
        "while",
        "lambda",
        "bind",
        "mv-let",
        "case",
        "cond",
        "defvar",
        "match",
        "recv-match",
        "def",
        "defun",
        "def-",
        "defun-local",
        "return-val",
        "progn",
        "and",
        "or",
        "with-arena",
        "catch-return",
        "values",
        "future",
        "->>",
        "quasiquote",
        "unquote",
        "unquote-splicing"
    ).

%% Validates that a `let`/`let*`/`par-let` binding list is a proper list of 2-element `(binder init)` pairs.
xa_chk_shape_let_bnds(Bnds, Hn) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> error(("Malformed " ++ (Hn ++ " bindings list")));
            false -> B = al_car(Bnds),
            N = case (is_list(B) andalso B =/= []) of
                true -> xa_chk_plen(B, 0);
                false -> -1
            end,
            case ((N =:= 2) andalso
                al_null(al_null(al_car(B))) andalso
                (is_atom(al_car(B)) orelse (al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B)))))) of
                true -> xa_chk_shape_let_bnds(al_cdr(Bnds), Hn);
                false -> error(("Invalid " ++ (Hn ++ (" binding: " ++ format_sexp(B)))))
            end
        end
    end.

%% Validates that a parameter list is a proper list of non-nil symbols or `(symbol ...)` typed specs.
xa_chk_shape_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> error("Malformed argument list");
            false -> P = al_car(Ps),
            case ((is_atom(P) andalso al_null((P =:= nil orelse P =:= []))) orelse
                ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)))) of
                true -> xa_chk_shape_params(al_cdr(Ps));
                false -> error("Malformed argument list")
            end
        end
    end.

%% Validates that a `lambda`/`bind`/`mv-let` parameter list contains only non-nil symbols or 2-element `(sym Type)` pairs without `!` unique types.
xa_chk_shape_lam_bind_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> error("Malformed argument list");
            false -> P = al_car(Ps),
            case (is_atom(P) andalso al_null((P =:= nil orelse P =:= []))) of
                true -> xa_chk_shape_lam_bind_params(al_cdr(Ps));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    (xa_chk_plen(P, 0) =:= 2) andalso
                    is_atom(al_car(P)) andalso
                    al_null(al_null(al_car(P)))) of
                    true -> case al_truthy(xa_type_is_unique_p(al_nth(1, P))) of
                        true -> error("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
                        false ->
                            _B = xa_bor_chk_lambda_param(al_nth(1, P)),
                            xa_chk_shape_lam_bind_params(al_cdr(Ps))
                    end;
                    false -> error("Malformed argument list")
                end
            end
        end
    end.

%% Validates `case` clause syntax, rejecting improper datum lists and duplicate `else`/`t` default arms.
xa_chk_shape_case_cls(Cls, Seen) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> error("Malformed case clauses");
                false -> case (xa_chk_plen(Cl, 0) < 1) of
                    true -> error("Malformed case clauses");
                    false -> case (al_pairp(al_car(Cl)) andalso (xa_chk_plen(al_car(Cl), 0) < 0)) of
                        true -> error("Malformed case datum list");
                        false -> case al_truthy(xa_case_is_def_head_p(al_car(Cl))) of
                            true -> case al_truthy(Seen) of
                                true -> error("Duplicate else clause in case");
                                false -> xa_chk_shape_case_cls(al_cdr(Cls), true)
                            end;
                            false -> xa_chk_shape_case_cls(al_cdr(Cls), Seen)
                        end
                    end
                end
            end
    end.

%% Validates that every `cond` clause is a non-empty proper list.
xa_chk_shape_cond_cls(Cls) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (Cl =:= nil orelse Cl =:= []) of
                true -> error("Empty cond clause");
                false -> case (xa_chk_plen(Cl, 0) < 1) of
                    true -> error("Malformed cond clauses");
                    false -> xa_chk_shape_cond_cls(al_cdr(Cls))
                end
            end
    end.

%% Validates that every `match` clause is a non-empty proper list.
xa_chk_shape_match_cls(Cls) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (xa_chk_plen(Cl, 0) < 1) of
                true -> error("Malformed match clauses");
                false -> xa_chk_shape_match_cls(al_cdr(Cls))
            end
    end.

%% Second half of special-form shape validation covering `case`, `cond`, `defvar`, `match`, `def*`,
%% `return-val`, `future`, and `->>`.
xa_chk_shape_form_b(Hn, Args, N) ->
    case (Hn =:= "case") of
        true -> case (N < 1) of
            true -> error("case requires a key expression");
            false -> xa_chk_shape_case_cls(al_cdr(Args), nil)
        end;
        false -> case (Hn =:= "cond") of
            true -> xa_chk_shape_cond_cls(Args);
            false -> case (Hn =:= "defvar") of
                true -> case ((N =:= 2) andalso is_atom(al_car(Args)) andalso al_null(al_null(al_car(Args)))) of
                    true -> true;
                    false -> error("defvar requires name and value")
                end;
                false -> case (Hn =:= "match") of
                    true -> case (N < 1) of
                        true -> error("match requires a scrutinee expression");
                        false -> xa_chk_shape_match_cls(al_cdr(Args))
                    end;
                    false -> case (Hn =:= "recv-match") of
                        true -> case (N < 1) of
                            true -> error("recv-match: expected at least one clause");
                            false -> xa_chk_shape_match_cls(Args)
                        end;
                        false -> case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                            true -> case ((N >= 3) andalso is_atom(al_car(Args)) andalso al_null(al_null(al_car(Args)))) of
                                true -> xa_chk_shape_params(al_nth(1, Args));
                                false -> case ((N >= 3) andalso
                                    al_pairp(al_car(Args)) andalso
                                    al_truthy(xa_asm_proper_list_p(al_car(Args))) andalso
                                    is_atom(al_car(al_car(Args))) andalso
                                    al_null(al_null(al_car(al_car(Args))))) of
                                    true -> Hi = xa_parse_fn_hdr(al_car(Args), "Function error"),
                                    _Rl = xa_vecn_chk_sig_roles(Hi, Args),
                                    xa_chk_shape_params(al_nth(1, Args));
                                    false -> error("defun requires name, params, and body")
                                end
                            end;
                            false -> case (Hn =:= "return-val") of
                                true -> case (N > 1) of
                                    true -> error("return-val expects at most 1 arg");
                                    false -> true
                                end;
                                false -> case (Hn =:= "future") of
                                    true -> case (N =:= 1) of
                                        true -> true;
                                        false -> error("future expects 1 arg")
                                    end;
                                    false -> case (Hn =:= "->>") of
                                        true -> case (N < 1) of
                                            true -> error("Syntax error: ->> requires at least 1 argument");
                                            false -> xa_chk_shape_thread_steps(al_cdr(Args))
                                        end;
                                        false -> true
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Reports whether a lambda return type (or any slot of `(values ...)`) contains an unsupported `!` uniqueness annotation;
%% a dotted `(values i64 . str)` tail is no slot, so it is left to type validation's clean error.
xa_lam_ret_has_uniq_list_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_type_is_unique_p(al_car(Xs))) of
            true -> true;
            false -> xa_lam_ret_has_uniq_list_p(al_cdr(Xs))
        end
    end.

%% Reports whether a lambda `-> RetType` annotation uses `!` uniqueness (including inside `(values ...)`).
xa_lam_ret_has_uniq_p(Rt) ->
    case al_truthy(xa_type_is_unique_p(Rt)) of
        true -> true;
        false -> case ((is_list(Rt) andalso Rt =/= []) andalso
            is_atom(al_car(Rt)) andalso
            (string:lowercase(al_str(al_car(Rt))) =:= "values") andalso
            al_pairp(al_cdr(Rt))) of
            true -> xa_lam_ret_has_uniq_list_p(al_cdr(Rt));
            false -> nil
        end
    end.

%% First half of special-form shape validation covering `if`, `let*`, quote/quasiquote forms, `setq`,
%% `while`, `lambda`, and `mv-let`.
xa_chk_shape_form_a(Hn, Args, N) ->
    case (Hn =:= "if") of
        true -> case ((N < 2) orelse (N > 3)) of
            true -> error("Malformed if");
            false -> true
        end;
        false -> case ((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) of
            true -> case (N < 2) of
                true -> error(("Malformed " ++ Hn));
                false -> xa_chk_shape_let_bnds(al_car(Args), Hn)
            end;
            false -> case (Hn =:= "quote") of
                true -> case (N =:= 1) of
                    true -> true;
                    false -> error("quote expects 1 arg")
                end;
                false -> case (Hn =:= "quasiquote") of
                    true -> case (N =:= 1) of
                        true -> true;
                        false -> error("quasiquote expects 1 arg")
                    end;
                    false -> case (Hn =:= "unquote") of
                        true -> case (N =:= 1) of
                            true -> true;
                            false -> error("unquote expects 1 arg")
                        end;
                        false -> case (Hn =:= "unquote-splicing") of
                            true -> case (N =:= 1) of
                                true -> true;
                                false -> error("unquote-splicing expects 1 arg")
                            end;
                            false -> case (Hn =:= "setq") of
                                true -> case al_null((N =:= 2)) of
                                    true -> error("Malformed setq");
                                    false -> case (is_atom(al_car(Args)) andalso al_null(al_null(al_car(Args)))) of
                                        true -> true;
                                        false -> error(("setq target must be symbol: " ++ format_sexp(al_car(Args))))
                                    end
                                end;
                                false -> case (Hn =:= "while") of
                                    true -> case (N < 1) of
                                        true -> error("Malformed while");
                                        false -> true
                                    end;
                                    false -> case (Hn =:= "lambda") of
                                        true -> case (N < 2) of
                                            true -> error("lambda requires params and body");
                                            false -> case (al_pairp(al_cdr(Args)) andalso
                                                is_atom(al_nth(1, Args)) andalso
                                                (al_str(al_nth(1, Args)) =:= "->") andalso
                                                (N < 4)) of
                                                true -> error("Malformed lambda: -> return type requires a body");
                                                false -> case (al_pairp(al_cdr(Args)) andalso
                                                    is_atom(al_nth(1, Args)) andalso
                                                    (al_str(al_nth(1, Args)) =:= "->") andalso
                                                    al_truthy(xa_lam_ret_has_uniq_p(al_nth(2, Args)))) of
                                                    true -> error("Type error: uniqueness annotation ! is not supported in lambda return type");
                                                    false -> xa_chk_shape_lam_bind_params(xa_ref_lam_strip_preds(al_car(Args)))
                                                end
                                            end
                                        end;
                                        false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                            true -> case (N < 3) of
                                                true -> error("mv-let requires vars, producer, and body");
                                                false -> xa_chk_shape_lam_bind_params(al_car(Args))
                                            end;
                                            false -> xa_chk_shape_form_b(Hn, Args, N)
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

%% Enforces proper argument list and arity/shape invariants for all recognized special forms before expansion.
xa_chk_shape_form(Hn, Args) ->
    case al_truthy(xa_chk_shape_special_p(Hn)) of
        true ->
            N = xa_chk_plen(Args, 0),
            case (N < 0) of
                true -> error(("Malformed " ++ (Hn ++ ": improper argument list")));
                false -> xa_chk_shape_form_a(Hn, Args, N)
            end;
        false -> true
    end.

%% Runs shape, duplicate-binder, and internal-op checks on a compound user form before macro expansion.
xa_chk_internal_form(Hd, Hn, Args, Istop, Rem, AllowStash) ->
    _Shape = xa_chk_shape_form(Hn, Args),
    case (Hn =:= "quote") of
        true -> xa_check_internal_loop(Rem, AllowStash);
        false -> case (Hn =:= "__xa_vec_lit") of
            true -> case (xa_chk_plen(Args, 0) < 0) of
                true -> error("Malformed vector literal: improper argument list");
                false -> xa_check_internal_loop(Rem, AllowStash)
            end;
            false -> _Dup = xa_chk_dup_form(Hn, Args),
            xa_chk_internal_form_b(Hd, Hn, Args, Istop, Rem, AllowStash)
        end
    end.

%% Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto the top-level-tagged
%% check stack.
xa_chk_push_qq_unq(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Out;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_car(It),
            D = al_cdr(It),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_chk_push_qq_unq(Rem, Out);
                false ->
                    Hd = al_car(E),
                    Tl = al_cdr(E),
                    case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                        true -> xa_chk_push_qq_unq(xa_ffi_push_env_exprs(Tl, D, Rem), Out);
                        false -> case (is_atom(Hd) andalso
                            ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                                (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> case (D =:= 0) of
                                true -> xa_chk_push_qq_unq(Rem, al_cons([al_car(Tl)], Out));
                                false -> xa_chk_push_qq_unq(al_cons(al_cons(al_car(Tl), (D - 1)), Rem), Out)
                            end;
                            false -> case (is_atom(Hd) andalso
                                (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                                (is_list(Tl) andalso Tl =/= []) andalso
                                al_null(al_cdr(Tl))) of
                                true -> xa_chk_push_qq_unq(al_cons(al_cons(al_car(Tl), (D + 1)), Rem), Out);
                                false -> xa_chk_push_qq_unq([al_cons(Hd, D) | al_cons(al_cons(Tl, D), Rem)], Out)
                            end
                        end
                    end
            end
    end.

%% Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto a flat symbol-check stack.
xa_chk_push_qq_unq_raw(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Out;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_car(It),
            D = al_cdr(It),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_chk_push_qq_unq_raw(Rem, Out);
                false ->
                    Hd = al_car(E),
                    Tl = al_cdr(E),
                    case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                        true -> xa_chk_push_qq_unq_raw(xa_ffi_push_env_exprs(Tl, D, Rem), Out);
                        false -> case (is_atom(Hd) andalso
                            ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                                (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> case (D =:= 0) of
                                true -> xa_chk_push_qq_unq_raw(Rem, al_cons(al_car(Tl), Out));
                                false -> xa_chk_push_qq_unq_raw(al_cons(al_cons(al_car(Tl), (D - 1)), Rem), Out)
                            end;
                            false -> case (is_atom(Hd) andalso
                                (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                                (is_list(Tl) andalso Tl =/= []) andalso
                                al_null(al_cdr(Tl))) of
                                true -> xa_chk_push_qq_unq_raw(al_cons(al_cons(al_car(Tl), (D + 1)), Rem), Out);
                                false -> xa_chk_push_qq_unq_raw([al_cons(Hd, D) | al_cons(al_cons(Tl, D), Rem)], Out)
                            end
                        end
                    end
            end
    end.

%% Validates `defmacro` parameter lists (including dotted rest params) against forbidden internal compiler names.
xa_chk_defmacro_params_bad(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case is_atom(Ps) of
            true -> case al_truthy(xa_chk_bad_local_bind_p(al_str(Ps), nil)) of
                true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Ps)));
                false -> true
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> P = al_car(Ps),
                _Ok = case (is_atom(P) andalso al_truthy(xa_chk_bad_local_bind_p(al_str(P), nil))) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ al_str(P)));
                    false -> true
                end,
                xa_chk_defmacro_params_bad(al_cdr(Ps));
                false -> true
            end
        end
    end.

%% Dispatches per-special-form traversal rules for the pre-expansion internal-op security and hygiene check; a top-level
%% `module` body is walked as top-level forms (as in the frontend scan), so its definitions get definition rules.
xa_chk_internal_form_b(Hd, Hn, Args, Istop, Rem, AllowStash) ->
    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
        true -> xa_check_internal_loop(Rem, AllowStash);
        false -> case (Hn =:= "quasiquote") of
            true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                true -> xa_check_internal_loop(xa_chk_push_qq_unq([al_cons(al_car(Args), 0)], Rem), AllowStash);
                false -> xa_check_internal_loop(Rem, AllowStash)
            end;
            false -> case (al_truthy(Istop) andalso (Hn =:= "defmacro")) of
                true -> case ((is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_pairp(al_cdr(al_cdr(Args)))) of
                    true ->
                        _Mok = case (is_atom(al_car(Args)) andalso al_truthy(xa_chk_bad_bind_p(al_str(al_car(Args)), nil))) of
                            true -> error(("Forbidden internal compiler op in user code: " ++ al_str(al_car(Args))));
                            false -> true
                        end,
                        _Pok = xa_chk_defmacro_params_bad(al_nth(1, Args)),
                        xa_check_internal_loop(xa_chk_push_exprs(al_cdr(al_cdr(Args)), nil, Rem), AllowStash);
                    false -> xa_check_internal_loop(Rem, AllowStash)
                end;
                false -> case al_truthy(xa_chk_bad_op_head_opts(Hn, AllowStash)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Hd)));
                    false -> case (al_truthy(Istop) andalso (Hn =:= "trait")) of
                        true -> xa_check_internal_loop(xa_chk_trait_args(Args, Rem), AllowStash);
                        false -> case (al_truthy(Istop) andalso (Hn =:= "impl")) of
                            true -> case (is_list(Args) andalso Args =/= []) of
                                true ->
                                    _Dok = xa_chk_decl_loop([al_car(Args)]),
                                    xa_check_internal_loop(xa_chk_push_exprs(al_cdr(Args), true, Rem), AllowStash);
                                false -> xa_check_internal_loop(Rem, AllowStash)
                            end;
                            false -> case ((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        xa_check_internal_loop(
                                            xa_chk_push_exprs(al_cdr(Args), nil, xa_chk_let_bnds(al_car(Args), Rem)),
                                            AllowStash
                                        );
                                    false -> xa_check_internal_loop(xa_chk_push_exprs(Args, nil, Rem), AllowStash)
                                end;
                                false -> case (Hn =:= "cond") of
                                    true -> xa_check_internal_loop(xa_chk_cond_cls(Args, Rem), AllowStash);
                                    false -> case (Hn =:= "case") of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true -> xa_check_internal_loop(al_cons([al_car(Args)], xa_chk_case_cls(al_cdr(Args), Rem)), AllowStash);
                                            false -> xa_check_internal_loop(xa_chk_push_exprs(Args, nil, Rem), AllowStash)
                                        end;
                                        false -> case (Hn =:= "match") of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true -> xa_check_internal_loop(al_cons([al_car(Args)], xa_chk_match_cls(al_cdr(Args), Rem)), AllowStash);
                                                false -> xa_check_internal_loop(xa_chk_push_exprs(Args, nil, Rem), AllowStash)
                                            end;
                                            false -> case (Hn =:= "recv-match") of
                                                true -> xa_check_internal_loop(xa_chk_recv_cls(Args, Rem), AllowStash);
                                                false -> case (Hn =:= "lambda") of
                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                        true ->
                                                            _Pok_1 = xa_chk_typed_params(al_car(Args)),
                                                            Lh = xa_parse_lambda_hdr(Args),
                                                            _Rok = case al_truthy(al_nth(2, Lh)) of
                                                                true -> xa_chk_decl_loop([al_nth(3, Lh)]);
                                                                false -> true
                                                            end,
                                                            xa_check_internal_loop(xa_chk_push_exprs(al_nth(4, Lh), nil, Rem), AllowStash);
                                                        false -> xa_check_internal_loop(xa_chk_push_exprs(Args, nil, Rem), AllowStash)
                                                    end;
                                                    false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                                        true -> case (is_list(Args) andalso Args =/= []) of
                                                            true ->
                                                                _Pok_2 = xa_chk_typed_params(al_car(Args)),
                                                                xa_check_internal_loop(xa_chk_push_exprs(al_cdr(Args), nil, Rem), AllowStash);
                                                            false -> xa_check_internal_loop(xa_chk_push_exprs(Args, nil, Rem), AllowStash)
                                                        end;
                                                        false -> case ((Hn =:= "setq") orelse (Hn =:= "defvar")) of
                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                true ->
                                                                    Vn = al_car(Args),
                                                                    case is_atom(Vn) of
                                                                        true ->
                                                                            case al_truthy(xa_chk_bad_local_bind_p(al_str(Vn), (Hn =:= "setq"))) of
                                                                                true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Vn)));
                                                                                false -> xa_check_internal_loop(xa_chk_push_exprs(al_cdr(Args), nil, Rem), AllowStash)
                                                                            end;
                                                                        false -> xa_check_internal_loop(xa_chk_push_exprs(Args, nil, Rem), AllowStash)
                                                                    end;
                                                                false -> xa_check_internal_loop(xa_chk_push_exprs(Args, nil, Rem), AllowStash)
                                                            end;
                                                            false -> case (al_truthy(Istop) andalso
                                                                ((Hn =:= "defun") orelse (Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))) of
                                                                true -> Fn = case (is_list(Args) andalso Args =/= []) of
                                                                    true -> xa_def_hdr_name(al_car(Args));
                                                                    false -> nil
                                                                end,
                                                                case ((not (Fn =:= nil orelse Fn =:= [])) andalso
                                                                    al_pairp(al_cdr(Args)) andalso
                                                                    al_truthy(xa_chk_param_list_p(al_nth(1, Args)))) of
                                                                    true ->
                                                                        _Fnok = case al_truthy(xa_chk_bad_bind_p(al_str(Fn), nil)) of
                                                                            true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Fn)));
                                                                            false -> true
                                                                        end,
                                                                        _Hdok = case al_pairp(al_car(Args)) of
                                                                            true -> xa_chk_decl_loop([al_car(Args)]);
                                                                            false -> true
                                                                        end,
                                                                        _Pok_3 = xa_chk_typed_params(al_nth(1, Args)),
                                                                        Rest = al_cdr(al_cdr(Args)),
                                                                        case al_truthy(xa_defun_has_ret_p(Rest)) of
                                                                            true ->
                                                                                _Rok_1 = xa_chk_decl_loop([al_nth(1, Rest)]),
                                                                                xa_check_internal_loop(xa_chk_push_exprs(al_cdr(al_cdr(Rest)), nil, Rem), AllowStash);
                                                                            false -> xa_check_internal_loop(xa_chk_push_exprs(Rest, nil, Rem), AllowStash)
                                                                        end;
                                                                    false -> xa_check_internal_loop(xa_chk_push_exprs(Args, nil, Rem), AllowStash)
                                                                end;
                                                                false -> case (al_truthy(Istop) andalso
                                                                    ((Hn =:= "defstruct") orelse (Hn =:= "struct") orelse (Hn =:= "data") orelse (Hn =:= "type"))) of
                                                                    true -> _Dok_1 = xa_chk_decl_loop(xa_ffi_push_any(xa_nt_decl_args(Hn, Args), nil)),
                                                                    xa_check_internal_loop(Rem, AllowStash);
                                                                    false -> case (al_truthy(Istop) andalso (Hn =:= "export")) of
                                                                        true -> xa_check_internal_loop(xa_chk_syms_or_exprs(Args, nil, Rem), AllowStash);
                                                                        false -> case (al_truthy(Istop) andalso ((Hn =:= "extern-c") orelse (Hn =:= "export-c"))) of
                                                                            true -> _Dok_2 = xa_chk_decl_loop(xa_ffi_push_any(Args, nil)),
                                                                            xa_check_internal_loop(Rem, AllowStash);
                                                                            false -> case (al_truthy(Istop) andalso
                                                                                (Hn =:= "module") andalso
                                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                                al_truthy(xa_asm_proper_list_p(Args))) of
                                                                                true -> xa_check_internal_loop(
                                                                                    al_cons([al_car(Args)], xa_chk_push_exprs(al_cdr(Args), true, Rem)),
                                                                                    AllowStash
                                                                                );
                                                                                false -> xa_check_internal_loop(xa_chk_push_proper_exprs(Args, nil, Rem), AllowStash)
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

%% Explicit-stack driver checking all user forms for malformed special forms, duplicate binders, and
%% forbidden `__xa_*` ops.
xa_check_internal_loop(Stk, AllowStash) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Istop = al_cdr(Top),
            case is_atom(Expr) of
                true -> Sn = al_str(Expr),
                case al_truthy(xa_chk_bad_val_sym_p(Sn)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ Sn));
                    false -> xa_check_internal_loop(Rem, AllowStash)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_check_internal_loop(Rem, AllowStash);
                    false -> Hd = al_car(Expr),
                    case is_atom(Hd) of
                        true -> xa_chk_internal_form(Hd, string:lowercase(al_str(Hd)), al_cdr(Expr), Istop, Rem, AllowStash);
                        false -> xa_check_internal_loop(xa_chk_push_proper_exprs(Expr, nil, Rem), AllowStash)
                    end
                end
            end
    end.

%% Preflight gate ensuring forms contain no malformed special forms, duplicate binders, or internal ops
%% (optionally allowing host stash ops in trusted evaluator builds).
xa_check_no_internal_ops_opts(Forms, AllowStash) ->
    xa_check_internal_loop(xa_chk_push_exprs(Forms, true, nil), AllowStash).

%% Preflight gate ensuring raw user code contains no malformed special forms, duplicate binders, or internal
%% `__xa_*` ops.
xa_check_no_internal_ops(Forms) ->
    xa_check_no_internal_ops_opts(Forms, nil).

%% Zero-alloc spine walker for `xa-chk-int-syms-loop`, walking list tails in place and filtering heads by identity
%% and first byte before calling `string-downcase`.
% local
xa_chk_int_syms_spine(Xs, Rem, AllowStash) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> E = al_car(Xs),
        Tl = al_cdr(Xs),
        case (is_list(E) andalso E =/= []) of
            true -> xa_chk_int_syms_loop(
                al_cons(E, case (Tl =:= nil orelse Tl =:= []) of
                    true -> Rem;
                    false -> al_cons(al_cons(0, Tl), Rem)
                end),
                AllowStash
            );
            false -> case is_atom(E) of
                true -> Sn = al_str(E),
                case al_truthy(xa_chk_bad_val_sym_p(Sn)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ Sn));
                    false -> xa_chk_int_syms_spine(Tl, Rem, AllowStash)
                end;
                false -> xa_chk_int_syms_spine(Tl, Rem, AllowStash)
            end
        end;
        false -> case is_atom(Xs) of
            true -> Sn_1 = al_str(Xs),
            case al_truthy(xa_chk_bad_val_sym_p(Sn_1)) of
                true -> error(("Forbidden internal compiler op in user code: " ++ Sn_1));
                false -> xa_chk_int_syms_loop(Rem, AllowStash)
            end;
            false -> xa_chk_int_syms_loop(Rem, AllowStash)
        end
    end.

%% Lightweight explicit-stack scan rejecting forbidden `__xa_*` symbols without re-running full special-form
%% shape checks.
xa_chk_int_syms_loop(Stk, AllowStash) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> Sn = al_str(E),
                case al_truthy(xa_chk_bad_val_sym_p(Sn)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ Sn));
                    false -> xa_chk_int_syms_loop(Rem, AllowStash)
                end;
                false -> case al_null((is_list(E) andalso E =/= [])) of
                    true -> xa_chk_int_syms_loop(Rem, AllowStash);
                    false -> case (al_car(E) =:= 0) of
                        true -> xa_chk_int_syms_spine(al_cdr(E), Rem, AllowStash);
                        false -> Hd = al_car(E),
                        Tl = al_cdr(E),
                        case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                            true -> xa_chk_int_syms_loop(Rem, AllowStash);
                            false -> case (Hd =:= quasiquote) of
                                true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                                    true -> xa_chk_int_syms_loop(xa_chk_push_qq_unq_raw([al_cons(al_car(Tl), 0)], Rem), AllowStash);
                                    false -> xa_chk_int_syms_loop(Rem, AllowStash)
                                end;
                                false -> case is_atom(Hd) of
                                    true -> Raw = al_str(Hd),
                                    N = al_len(Raw),
                                    C0 = case (N > 0) of
                                        true -> al_at(Raw, 0);
                                        false -> 0
                                    end,
                                    case (((N >= 5) andalso (C0 =:= 95) andalso (al_at(Raw, 1) =:= 95)) orelse
                                        (((N =:= 5) orelse (N =:= 10)) andalso ((C0 =:= 113) orelse (C0 =:= 81))) orelse
                                        ((N =:= 6) andalso ((C0 =:= 115) orelse (C0 =:= 83))) orelse
                                        ((N =:= 9) andalso ((C0 =:= 100) orelse (C0 =:= 68)))) of
                                        true ->
                                            Hn = string:lowercase(Raw),
                                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                                true -> xa_chk_int_syms_loop(Rem, AllowStash);
                                                false -> case (Hn =:= "quasiquote") of
                                                    true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                                                        true -> xa_chk_int_syms_loop(xa_chk_push_qq_unq_raw([al_cons(al_car(Tl), 0)], Rem), AllowStash);
                                                        false -> xa_chk_int_syms_loop(Rem, AllowStash)
                                                    end;
                                                    false -> case al_truthy(xa_chk_bad_op_head_opts(Hn, AllowStash)) of
                                                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Hd)));
                                                        false -> xa_chk_int_syms_spine(xa_nt_decl_args(Hn, Tl), Rem, AllowStash)
                                                    end
                                                end
                                            end;
                                        false -> xa_chk_int_syms_spine(Tl, Rem, AllowStash)
                                    end;
                                    false -> xa_chk_int_syms_spine(E, Rem, AllowStash)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Post-module/macro guard ensuring expanded code introduces no forbidden `__xa_*` references
%% (optionally allowing host stash ops in trusted evaluator builds).
xa_check_no_internal_syms_only_opts(Forms, AllowStash) ->
    xa_chk_int_syms_loop(xa_ffi_push_any(Forms, nil), AllowStash).

%% Post-module/macro guard ensuring expanded code introduces no forbidden user-facing `__xa_*` symbol references.
xa_check_no_internal_syms_only(Forms) ->
    xa_check_no_internal_syms_only_opts(Forms, nil).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

