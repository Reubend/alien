% [Alien pure view (erlang) | 67 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xao_str_contains_p/2, xao_str_starts_with_p/2, xao_join/2, xao_lean_keyword_p/1, xao_lean_ident_char_p/1, xao_lean_san_char/1, xao_lean_san_loop/5, xao_lean_ident/1, xao_lean_law_ident/1, xao_lean_int/1, xao_lean_esc_loop/5, xao_lean_str/1, xao_add_uniq_str/2, xao_collect_steps_rules/3, xao_pcert_list_collect_rules/3, xao_bcerts_collect_rules/3, xao_pcert_collect_rules/3, xao_collect_crecs_rules/3, xao_builtin_law_names_map_loop/2, xao_builtin_law_names_map/0, xao_cert_op_info/1, xao_cert_expr_list_ok_p/3, xao_cert_let_binds_ok_p/6, xao_cert_expr_ok_p/3, xao_pred_is_total_p/1, xao_pred_is_int_p/1, xao_pred_is_tint_p/1, xao_pred_is_fix_p/1, xao_pred_is_list_p/1, xao_pred_join/3, xao_cert_all_total_p/3, xao_cert_infer_pred/3, xao_cert_pred_lean_name/1, xao_emit_cert_args/4, xao_emit_cert_list_elems/3, xao_emit_cert_letstar/4, xao_emit_cert_let/5, xao_emit_cert_expr/3, xao_emit_cert_root_step/3, xao_find_diff_idx_loop/3, xao_emit_cert_args_with_hole/7, xao_emit_cert_list_with_hole/6, xao_emit_cert_ctx_hole/5, xao_replace_nth_loop/5, xao_cert_closure_lemma/2, xao_cert_let_guard_tactic/3, xao_cert_promote_let_pred/1, xao_build_param_cert_envs/6, xao_pick_unique_thm_name_loop/3, xao_emit_defun_cert/4, xao_emit_defun_certs_loop/5, xao_lean_str_list/2, xao_emit_lean_proof_text_core/2, xao_emit_lean_proof_text/2]).

%% Search byte strings with the native scanner rather than walking candidate offsets in Alien.
% -spec xao_str_contains_p(string(), string()) -> boolean().
xao_str_contains_p(Hay, Needle) ->
    ((al_len(Needle) =:= 0) orelse (string_find(Hay, Needle, 0) >= 0)).

%% Test a literal prefix without slicing or walking its bytes in Alien.
% -spec xao_str_starts_with_p(string(), string()) -> boolean().
xao_str_starts_with_p(S, Pfx) ->
    string_eq_at(S, 0, Pfx).

%% Concatenate certificate fragments with the native separator-aware builder.
% -spec xao_join(xao_str_list(), string()) -> string().
xao_join(Items, Sep) ->
    string_join(Items, Sep).

%% Identify Lean 4 reserved keywords and forbidden proof tokens (sorry, axiom, native_decide) for identifier escaping.
xao_lean_keyword_p(S) ->
    ((S =:= "def") orelse
        (S =:= "end") orelse
        (S =:= "if") orelse
        (S =:= "then") orelse
        (S =:= "else") orelse
        (S =:= "match") orelse
        (S =:= "with") orelse
        (S =:= "let") orelse
        (S =:= "in") orelse
        (S =:= "do") orelse
        (S =:= "fun") orelse
        (S =:= "by") orelse
        (S =:= "where") orelse
        (S =:= "import") orelse
        (S =:= "namespace") orelse
        (S =:= "theorem") orelse
        (S =:= "lemma") orelse
        (S =:= "inductive") orelse
        (S =:= "structure") orelse
        (S =:= "class") orelse
        (S =:= "instance") orelse
        (S =:= "return") orelse
        (S =:= "for") orelse
        (S =:= "partial") orelse
        (S =:= "mutual") orelse
        (S =:= "open") orelse
        (S =:= "variable") orelse
        (S =:= "section") orelse
        (S =:= "private") orelse
        (S =:= "protected") orelse
        (S =:= "abbrev") orelse
        (S =:= "axiom") orelse
        (S =:= "opaque") orelse
        (S =:= "example") orelse
        (S =:= "have") orelse
        (S =:= "show") orelse
        (S =:= "from") orelse
        (S =:= "calc") orelse
        (S =:= "try") orelse
        (S =:= "deriving") orelse
        (S =:= "extends") orelse
        (S =:= "true") orelse
        (S =:= "false") orelse
        (S =:= "type") orelse
        (S =:= "prop") orelse
        (S =:= "at") orelse
        (S =:= "of") orelse
        (S =:= "to") orelse
        (S =:= "is") orelse
        (S =:= "as") orelse
        (S =:= "noncomputable") orelse
        (S =:= "forall") orelse
        (S =:= "exists") orelse
        (S =:= "sorry") orelse
        (S =:= "admit") orelse
        (S =:= "sorryAx") orelse
        (S =:= "unsafe") orelse
        (S =:= "extern") orelse
        (S =:= "implemented_by") orelse
        (S =:= "native_decide")).

%% Check whether a byte is valid in an ASCII Lean 4 identifier (letter, digit, or underscore).
xao_lean_ident_char_p(C) ->
    (((C >= 97) andalso (C =< 122)) orelse
        ((C >= 65) andalso (C =< 90)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 95)).

%% Map non-identifier Alien symbol punctuation to readable, injective Lean 4 identifier suffixes.
xao_lean_san_char(C) ->
    case (C =:= 45) of
        true -> "_";
        false -> case (C =:= 63) of
            true -> "_p";
            false -> case (C =:= 33) of
                true -> "_bang";
                false -> case (C =:= 43) of
                    true -> "_plus";
                    false -> case (C =:= 42) of
                        true -> "_star";
                        false -> case (C =:= 47) of
                            true -> "_slash";
                            false -> case (C =:= 61) of
                                true -> "_eq";
                                false -> case (C =:= 60) of
                                    true -> "_lt";
                                    false -> case (C =:= 62) of
                                        true -> "_gt";
                                        false -> ("_c" ++ al_str(C) ++ "_")
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Sanitize every character of an Alien symbol into valid Lean 4 identifier syntax.
xao_lean_san_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Start =:= 0)) of
                true -> S;
                false ->
                    Acc1 = case (Start < N) of
                        true -> al_cons(al_sub(S, Start, N), Acc);
                        false -> Acc
                    end,
                    bytes_concat(lists:reverse(Acc1))
            end;
        false ->
            C = al_at(S, I),
            case al_truthy(xao_lean_ident_char_p(C)) of
                true -> xao_lean_san_loop(S, al_wrap((I + 1)), N, Start, Acc);
                false ->
                    Acc1_1 = case (I > Start) of
                        true -> al_cons(al_sub(S, Start, I), Acc);
                        false -> Acc
                    end,
                    xao_lean_san_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(xao_lean_san_char(C), Acc1_1))
            end
    end.

%% Convert an Alien symbol into a hygienic Lean 4 identifier avoiding keywords and internal _lv_/_xa_ prefixes.
xao_lean_ident(Sym) ->
    Raw = case is_atom(Sym) of
        true -> al_str(Sym);
        false -> Sym
    end,
    San = xao_lean_san_loop(Raw, 0, al_len(Raw), 0, nil),
    San1 = case (al_len(San) =:= 0) of
        true -> "v_empty";
        false -> San
    end,
    C0 = al_at(San1, 0),
    San2 = case ((C0 >= 48) andalso (C0 =< 57)) of
        true -> ("v_" ++ San1);
        false -> San1
    end,
    San3 = case (al_truthy(xao_str_starts_with_p(San2, "_lv_")) orelse
        al_truthy(xao_str_starts_with_p(San2, "_hlv_")) orelse
        al_truthy(xao_str_starts_with_p(San2, "_xa_"))) of
        true -> ("u" ++ San2);
        false -> San2
    end,
    case al_truthy(xao_lean_keyword_p(San3)) of
        true -> (San3 ++ "_v");
        false -> San3
    end.

%% Sanitize a built-in law name to match its theorem name (law_<name>_sound) in alien_opt_rules.lean.
xao_lean_law_ident(Sym) ->
    S = al_str(Sym),
    xao_lean_san_loop(S, 0, al_len(S), 0, nil).

%% Format an integer literal for Lean 4, parenthesizing negative values.
xao_lean_int(N) ->
    case (N < 0) of
        true -> ("(" ++ al_str(N) ++ ")");
        false -> al_str(N)
    end.

%% Escape quotes, backslashes, and control characters for Lean 4 string literals.
xao_lean_esc_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Start =:= 0)) of
                true -> S;
                false ->
                    Acc1 = case (Start < N) of
                        true -> al_cons(al_sub(S, Start, N), Acc);
                        false -> Acc
                    end,
                    bytes_concat(lists:reverse(Acc1))
            end;
        false ->
            C = al_at(S, I),
            Esc = case C of
                34 -> "\\\"";
                92 -> "\\\\";
                10 -> "\\n";
                13 -> "\\r";
                9 -> "\\t";
                _ -> nil
            end,
            case (Esc =:= nil orelse Esc =:= []) of
                true -> xao_lean_esc_loop(S, al_wrap((I + 1)), N, Start, Acc);
                false ->
                    Acc1_1 = case (I > Start) of
                        true -> al_cons(al_sub(S, Start, I), Acc);
                        false -> Acc
                    end,
                    xao_lean_esc_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(Esc, Acc1_1))
            end
    end.

%% Format a string as a double-quoted Lean 4 literal.
xao_lean_str(S) ->
    ("\"" ++ xao_lean_esc_loop(S, 0, al_len(S), 0, nil) ++ "\"").

%% Prepend a string to a list only if not already present (preserving manifest uniqueness).
% -spec xao_add_uniq_str(string(), xao_str_list()) -> xao_str_list().
xao_add_uniq_str(S, Xs) ->
    xao_add_uniq_elem(S, Xs).

%% Collect distinct law names and step rule names referenced in a rewrite step chain.
xao_collect_steps_rules(Steps, LawsAcc, StepsAcc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> {values, LawsAcc, StepsAcc};
        false ->
            St = al_car(Steps),
            Rname = al_nth(2, St),
            Rs = al_str(Rname),
            Sacc1 = xao_add_uniq_str(Rs, StepsAcc),
            Lacc1 = case (Rname =:= 'const-fold') of
                true -> LawsAcc;
                false -> xao_add_uniq_str(Rs, LawsAcc)
            end,
            xao_collect_steps_rules(al_cdr(Steps), Lacc1, Sacc1)
    end.

%% Collect used law and step names across a list of structured proof certificates.
xao_pcert_list_collect_rules(Pcs, LawsAcc, StepsAcc) ->
    case (Pcs =:= nil orelse Pcs =:= []) of
        true -> {values, LawsAcc, StepsAcc};
        false ->
            {values, L1, S1} = xao_pcert_collect_rules(al_car(Pcs), LawsAcc, StepsAcc),
            xao_pcert_list_collect_rules(al_cdr(Pcs), L1, S1)
    end.

%% Collect used law and step names from per-binding proof certificates.
xao_bcerts_collect_rules(Bcerts, LawsAcc, StepsAcc) ->
    case (Bcerts =:= nil orelse Bcerts =:= []) of
        true -> {values, LawsAcc, StepsAcc};
        false ->
            Bc = al_car(Bcerts),
            case (Bc =:= nil orelse Bc =:= []) of
                true -> xao_bcerts_collect_rules(al_cdr(Bcerts), LawsAcc, StepsAcc);
                false ->
                    {values, L1, S1} = xao_pcert_collect_rules(al_at(Bc, 3), LawsAcc, StepsAcc),
                    xao_bcerts_collect_rules(al_cdr(Bcerts), L1, S1)
            end
    end.

%% Recursively traverse a structured proof certificate (steps, let, let*, app, opaque) to list used rules.
xao_pcert_collect_rules(Pc, LawsAcc, StepsAcc) ->
    case (Pc =:= nil orelse Pc =:= []) of
        true -> {values, LawsAcc, StepsAcc};
        false ->
            Tag = al_at(Pc, 0),
            case (Tag =:= steps) of
                true -> xao_collect_steps_rules(al_at(Pc, 1), LawsAcc, StepsAcc);
                false -> case ((Tag =:= 'let*') orelse (Tag =:= 'let')) of
                    true -> {values, L1, S1} = xao_bcerts_collect_rules(al_at(Pc, 1), LawsAcc, StepsAcc),
                    xao_pcert_collect_rules(al_at(Pc, 2), L1, S1);
                    false -> case (Tag =:= app) of
                        true -> {values, L1_1, S1_1} = xao_pcert_list_collect_rules(al_at(Pc, 4), LawsAcc, StepsAcc),
                        xao_collect_steps_rules(al_at(Pc, 5), L1_1, S1_1);
                        false -> case (Tag =:= opaque) of
                            true -> xao_pcert_list_collect_rules(al_at(Pc, 1), LawsAcc, StepsAcc);
                            false -> {values, LawsAcc, StepsAcc}
                        end
                    end
                end
            end
    end.

%% Aggregate all law and step names used across every certified defun record for the Lean 4 manifest.
xao_collect_crecs_rules(Crecs, LawsAcc, StepsAcc) ->
    case (Crecs =:= nil orelse Crecs =:= []) of
        true -> {values, lists:reverse(LawsAcc), lists:reverse(StepsAcc)};
        false ->
            Rec = al_car(Crecs),
            {values, L1, S1} = xao_pcert_list_collect_rules(al_at(Rec, 5), LawsAcc, StepsAcc),
            xao_collect_crecs_rules(al_cdr(Crecs), L1, S1)
    end.

%% Insert the declared built-in law names into a linear lookup map.
% -spec xao_builtin_law_names_map_loop(xao_sym_list(), xao_uniq_sym_set()) -> xao_uniq_sym_set().
xao_builtin_law_names_map_loop(Names, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false -> xao_builtin_law_names_map_loop(al_cdr(Names), al_put(M, al_car(Names), true))
    end.

%% Build the membership map of kernel-certified built-in law names without recompiling the law suite.
% -spec xao_builtin_law_names_map() -> xao_sym_set().
xao_builtin_law_names_map() ->
    xao_builtin_law_names_map_loop(xao_builtin_law_names(), #{}).

%% Map each Alien operator supported by AlienOptRules to its arity and Lean 4 evaluator function name.
xao_cert_op_info(Op) ->
    case Op of
        '+' -> al_cons(2, "evalAdd");
        '-' -> al_cons(2, "evalSub");
        '*' -> al_cons(2, "evalMul");
        'fx+' -> al_cons(2, "evalFxAdd");
        'fx-' -> al_cons(2, "evalFxSub");
        'fx*' -> al_cons(2, "evalFxMul");
        fxand -> al_cons(2, "evalFxAnd");
        fxor -> al_cons(2, "evalFxOr");
        fxxor -> al_cons(2, "evalFxXor");
        fxshl -> al_cons(2, "evalFxShl");
        fxshr -> al_cons(2, "evalFxShr");
        'fx<' -> al_cons(2, "evalFxLt");
        'fx>' -> al_cons(2, "evalFxGt");
        'fx<=' -> al_cons(2, "evalFxLe");
        'fx>=' -> al_cons(2, "evalFxGe");
        'fx=' -> al_cons(2, "evalFxEq");
        '<' -> al_cons(2, "evalLt");
        '>' -> al_cons(2, "evalGt");
        '<=' -> al_cons(2, "evalLe");
        '>=' -> al_cons(2, "evalGe");
        '=' -> al_cons(2, "evalNumEq");
        equal -> al_cons(2, "evalEqual");
        'not' -> al_cons(1, "evalNot");
        null -> al_cons(1, "evalNull");
        pairp -> al_cons(1, "evalPairp");
        numberp -> al_cons(1, "evalNumberp");
        car -> al_cons(1, "evalCar");
        cdr -> al_cons(1, "evalCdr");
        reverse -> al_cons(1, "evalReverse");
        cons -> al_cons(2, "evalCons");
        append -> al_cons(2, "evalAppend");
        'and' -> al_cons(2, "evalAnd");
        'or' -> al_cons(2, "evalOr");
        'if' -> al_cons(3, "evalIf");
        _ -> nil
    end.

%% Verify that every argument expression lies within the Lean 4 certificateable fragment.
xao_cert_expr_list_ok_p(Args, Vmap, Shadow) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case al_truthy(xao_cert_expr_ok_p(al_car(Args), Vmap, Shadow)) of
            true -> xao_cert_expr_list_ok_p(al_cdr(Args), Vmap, Shadow);
            false -> nil
        end
    end.

%% Validate let/let* bindings for Lean 4 certificate emission while updating bound-variable and shadow maps.
xao_cert_let_binds_ok_p(Binds, Vmap, Shadow, SeqP, VmapOut, ShadowOut) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> {values, true, VmapOut, ShadowOut};
        false ->
            B = al_car(Binds),
            case (not ((is_list(B) andalso B =/= []) andalso al_truthy(xao_list_len_eq(B, 2)))) of
                true -> {values, nil, VmapOut, ShadowOut};
                false ->
                    Vs = xao_bind_var_sym(B),
                    case ((Vs =:= nil orelse Vs =:= []) orelse
                        (Vs =:= '__xa_nil_sym') orelse
                        (not al_truthy(xao_cert_expr_ok_p(al_car(al_cdr(B)), Vmap, Shadow)))) of
                        true -> {values, nil, VmapOut, ShadowOut};
                        false ->
                            Vm1 = al_put(VmapOut, Vs, true),
                            Sh1 = al_put(ShadowOut, Vs, true),
                            case al_truthy(SeqP) of
                                true -> xao_cert_let_binds_ok_p(al_cdr(Binds), Vm1, Sh1, true, Vm1, Sh1);
                                false -> xao_cert_let_binds_ok_p(al_cdr(Binds), Vmap, Shadow, nil, Vm1, Sh1)
                            end
                    end
            end
    end.

%% Check whether an expression can be faithfully translated into AlienOptRules Lean 4 terms.
xao_cert_expr_ok_p(Expr, Vmap, Shadow) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> (not maps:is_key('__xa_nil_sym', Shadow));
        false -> case (Expr =:= true) of
            true -> (not maps:is_key(true, Shadow));
            false -> case al_truthy(xao_int_lit_p(Expr)) of
                true -> true;
                false -> case is_atom(Expr) of
                    true -> maps:is_key(Expr, Vmap);
                    false -> case (not ((is_list(Expr) andalso Expr =/= []) andalso
                        al_truthy(xao_proper_list_p(Expr)) andalso
                        is_atom(al_car(Expr)))) of
                        true -> nil;
                        false -> Hd = al_car(Expr),
                        Args = al_cdr(Expr),
                        case (((Hd =:= 'let') orelse (Hd =:= 'let*')) andalso
                            al_truthy(xao_list_len_eq(Expr, 3)) andalso
                            al_truthy(xao_proper_list_p(al_car(al_cdr(Expr))))) of
                            true -> {values, Ok, Vm2, Sh2} = xao_cert_let_binds_ok_p(al_car(al_cdr(Expr)), Vmap, Shadow, (Hd =:= 'let*'), Vmap, Shadow),
                            case al_truthy(Ok) of true -> xao_cert_expr_ok_p(al_nth(2, Expr), Vm2, Sh2); false -> nil end;
                            false -> case maps:is_key(Hd, Shadow) of
                                true -> nil;
                                false -> case (Hd =:= list) of
                                    true -> xao_cert_expr_list_ok_p(Args, Vmap, Shadow);
                                    false -> Info = xao_cert_op_info(Hd),
                                    case (not (Info =:= nil orelse Info =:= [])) of
                                        true ->
                                            case al_truthy(xao_list_len_eq(Args, al_car(Info))) of
                                                true ->
                                                    xao_cert_expr_list_ok_p(Args, Vmap, Shadow);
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
    end.

%% Check that a single Lean certificate rewrite step replays cleanly at root or via valid single-argument congruence under `tctx`.
% local
% -spec xao_cert_one_step_replays_p(any(), any(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xao_cert_one_step_replays_p(Sfrom, Sto, Srule, Sdir, Vmap, Shadow, IntVars, LawMap, Tctx) ->
    Vshadow = xao_shadow_add_syms(maps:keys(Vmap), Shadow),
    case (Sfrom =:= Sto) of
        true -> true;
        false -> case ((not (LawMap =:= nil orelse LawMap =:= [])) andalso
            al_truthy(xao_verify_root_step_k_ctx(Sfrom, Sto, Srule, Sdir, LawMap, nil, Vshadow, IntVars, untyped, Tctx))) of
            true -> true;
            false -> case (not ((is_list(Sfrom) andalso Sfrom =/= []) andalso
                (is_list(Sto) andalso Sto =/= []) andalso
                is_atom(al_car(Sfrom)) andalso
                (al_car(Sfrom) =:= al_car(Sto)) andalso
                al_truthy(xao_proper_list_p(al_cdr(Sfrom))) andalso
                al_truthy(xao_proper_list_p(al_cdr(Sto))) andalso
                (xao_proper_list_len(al_cdr(Sfrom)) =:= xao_proper_list_len(al_cdr(Sto))))) of
                true -> nil;
                false -> A1 = al_cdr(Sfrom),
                A2 = al_cdr(Sto),
                Sdiff = xao_find_single_diff_loop(A1, A2, nil),
                case (Sdiff =:= nil orelse Sdiff =:= []) of
                    true -> nil;
                    false ->
                        Didx = xao_find_diff_idx_loop(A1, A2, 0),
                        case (Didx < 0) of
                            true -> nil;
                            false ->
                                xao_cert_one_step_replays_p(
                                    al_nth(Didx, A1),
                                    al_nth(Didx, A2),
                                    Srule,
                                    Sdir,
                                    Vmap,
                                    Vshadow,
                                    IntVars,
                                    LawMap,
                                    Tctx
                                )
                        end
                end
            end
        end
    end.

%% Verify that every step in a proof chain uses only built-in/const-fold rules, certificateable terms, and replays under `tctx`.
% local
xao_cert_steps_ok_p_ctx(Steps, Vmap, Shadow, IntVars, LawMap, Bmap, Tctx) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> true;
        false ->
            St = al_car(Steps),
            Sfrom = al_nth(0, St),
            Sto = al_nth(1, St),
            Srule = al_nth(2, St),
            Sdir = al_nth(3, St),
            case (((Srule =:= 'const-fold') orelse maps:is_key(Srule, Bmap)) andalso
                al_truthy(xao_cert_expr_ok_p(Sfrom, Vmap, Shadow)) andalso
                al_truthy(xao_cert_expr_ok_p(Sto, Vmap, Shadow)) andalso
                ((LawMap =:= nil orelse LawMap =:= []) orelse
                    al_truthy(xao_cert_one_step_replays_p(Sfrom, Sto, Srule, Sdir, Vmap, Shadow, IntVars, LawMap, Tctx)))) of
                true -> xao_cert_steps_ok_p_ctx(al_cdr(Steps), Vmap, Shadow, IntVars, LawMap, Bmap, Tctx);
                false -> nil
            end
    end.

%% Verify per-argument proof certificates for a bottom-up optimized operator application under `tctx`.
% local
xao_cert_arg_pcerts_ok_p_ctx(Origs, Opts, Pcs, Vmap, Shadow, IntVars, LawMap, Bmap, Tctx) ->
    case ((Origs =:= nil orelse Origs =:= []) andalso
        (Opts =:= nil orelse Opts =:= []) andalso
        (Pcs =:= nil orelse Pcs =:= [])) of
        true -> true;
        false -> case ((Origs =:= nil orelse Origs =:= []) orelse
            (Opts =:= nil orelse Opts =:= []) orelse
            (Pcs =:= nil orelse Pcs =:= [])) of
            true -> nil;
            false -> case al_truthy(xao_cert_pcert_ok_p_ctx(
                al_car(Origs),
                al_car(Opts),
                al_car(Pcs),
                Vmap,
                Shadow,
                IntVars,
                LawMap,
                Bmap,
                Tctx
            )) of
                true ->
                    xao_cert_arg_pcerts_ok_p_ctx(
                        al_cdr(Origs),
                        al_cdr(Opts),
                        al_cdr(Pcs),
                        Vmap,
                        Shadow,
                        IntVars,
                        LawMap,
                        Bmap,
                        Tctx
                    );
                false -> nil
            end
        end
    end.

%% Verify binding RHS proof certificates for a let or let* form under `tctx`, tracking `int-vars` for step replay.
% local
xao_cert_bcerts_ok_p_ctx(Bcerts, Vmap, Shadow, EvalIv, SeqP, VmapOut, ShadowOut, IvOut, LawMap, Bmap, Tctx) ->
    case (Bcerts =:= nil orelse Bcerts =:= []) of
        true -> {values, true, VmapOut, ShadowOut, IvOut};
        false ->
            Bc = al_car(Bcerts),
            case (Bc =:= nil orelse Bc =:= []) of
                true -> {values, nil, VmapOut, ShadowOut, IvOut};
                false ->
                    Vs = al_at(Bc, 0),
                    Ro = al_at(Bc, 1),
                    Rn = al_at(Bc, 2),
                    Rp = al_at(Bc, 3),
                    case ((Vs =:= nil orelse Vs =:= []) orelse
                        (Vs =:= '__xa_nil_sym') orelse
                        (not al_truthy(xao_cert_pcert_ok_p_ctx(Ro, Rn, Rp, Vmap, Shadow, EvalIv, LawMap, Bmap, Tctx)))) of
                        true -> {values, nil, VmapOut, ShadowOut, IvOut};
                        false ->
                            Vm1 = al_put(VmapOut, Vs, true),
                            Sh1 = al_put(ShadowOut, Vs, true),
                            Blhs = al_vec_get_or(Bc, 4, Vs),
                            Iv1 = case (EvalIv =:= nil orelse EvalIv =:= []) of
                                true -> IvOut;
                                false -> case al_truthy(SeqP) of
                                    true -> xao_bind_update_intvars_ctx([Blhs, Rn], Shadow, EvalIv, Tctx);
                                    false -> xao_bind_update_intvars_into_ctx([Blhs, Rn], Shadow, EvalIv, IvOut, Tctx)
                                end
                            end,
                            case al_truthy(SeqP) of
                                true -> xao_cert_bcerts_ok_p_ctx(al_cdr(Bcerts), Vm1, Sh1, Iv1, true, Vm1, Sh1, Iv1, LawMap, Bmap, Tctx);
                                false ->
                                    xao_cert_bcerts_ok_p_ctx(
                                        al_cdr(Bcerts),
                                        Vmap,
                                        Shadow,
                                        EvalIv,
                                        nil,
                                        Vm1,
                                        Sh1,
                                        Iv1,
                                        LawMap,
                                        Bmap,
                                        Tctx
                                    )
                            end
                    end
            end
    end.

%% Decide whether a structured proof certificate can be emitted as a complete sorry-free Lean 4 proof under `tctx`.
% local
xao_cert_pcert_ok_p_ctx(Orig, Opt, Pcert, Vmap, Shadow, IntVars, LawMap, Bmap, Tctx) ->
    case (Pcert =:= nil orelse Pcert =:= []) of
        true -> case (Orig =:= Opt) of true -> xao_cert_expr_ok_p(Orig, Vmap, Shadow); false -> nil end;
        false ->
            Tag = al_at(Pcert, 0),
            case (Tag =:= steps) of
                true -> case al_truthy(xao_cert_expr_ok_p(Orig, Vmap, Shadow)) of
                    true ->
                        case al_truthy(xao_cert_expr_ok_p(Opt, Vmap, Shadow)) of
                            true ->
                                xao_cert_steps_ok_p_ctx(al_at(Pcert, 1), Vmap, Shadow, IntVars, LawMap, Bmap, Tctx);
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case ((Tag =:= 'let*') orelse (Tag =:= 'let')) of
                    true -> case (is_list(Orig) andalso Orig =/= []) of
                        true ->
                            case (is_list(Opt) andalso Opt =/= []) of
                                true ->
                                    case al_truthy(xao_list_len_eq(Orig, 3)) of
                                        true ->
                                            case al_truthy(xao_list_len_eq(Opt, 3)) of
                                                true ->
                                                    begin
                                                        {values, Ok, Vm2, Sh2, Iv2} = xao_cert_bcerts_ok_p_ctx(
                                                            al_at(Pcert, 1),
                                                            Vmap,
                                                            Shadow,
                                                            IntVars,
                                                            (Tag =:= 'let*'),
                                                            Vmap,
                                                            Shadow,
                                                            IntVars,
                                                            LawMap,
                                                            Bmap,
                                                            Tctx
                                                        ),
                                                        case al_truthy(Ok) of
                                                            true ->
                                                                xao_cert_pcert_ok_p_ctx(
                                                                    al_nth(2, Orig),
                                                                    al_nth(2, Opt),
                                                                    al_at(Pcert, 2),
                                                                    Vm2,
                                                                    Sh2,
                                                                    Iv2,
                                                                    LawMap,
                                                                    Bmap,
                                                                    Tctx
                                                                );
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
                    false -> case (Tag =:= app) of
                        true -> case al_truthy(xao_cert_expr_ok_p(Orig, Vmap, Shadow)) of
                            true ->
                                case al_truthy(xao_cert_expr_ok_p(Opt, Vmap, Shadow)) of
                                    true ->
                                        case al_truthy(xao_cert_arg_pcerts_ok_p_ctx(
                                            al_at(Pcert, 2),
                                            al_at(Pcert, 3),
                                            al_at(Pcert, 4),
                                            Vmap,
                                            Shadow,
                                            IntVars,
                                            LawMap,
                                            Bmap,
                                            Tctx
                                        )) of
                                            true ->
                                                xao_cert_steps_ok_p_ctx(al_at(Pcert, 5), Vmap, Shadow, IntVars, LawMap, Bmap, Tctx);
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
    end.

%% Return true if an inferred Lean 4 semantic predicate guarantees trap-free totality.
xao_pred_is_total_p(Pk) ->
    ((Pk =:= tfix) orelse (Pk =:= tint) orelse (Pk =:= tlist) orelse (Pk =:= total)).

%% Return true if an inferred Lean 4 semantic predicate guarantees an integer result when ok.
xao_pred_is_int_p(Pk) ->
    ((Pk =:= tfix) orelse (Pk =:= tint) orelse (Pk =:= fix) orelse (Pk =:= int)).

%% Return true if an inferred Lean 4 semantic predicate guarantees a total integer result.
xao_pred_is_tint_p(Pk) ->
    ((Pk =:= tfix) orelse (Pk =:= tint)).

%% Return true if an inferred Lean 4 semantic predicate guarantees a 61-bit fixnum result when ok.
xao_pred_is_fix_p(Pk) ->
    ((Pk =:= tfix) orelse (Pk =:= fix)).

%% Return true if an inferred Lean 4 semantic predicate guarantees a list result when ok.
xao_pred_is_list_p(Pk) ->
    ((Pk =:= tlist) orelse (Pk =:= list)).

%% Join two branch predicates across an if-expression, preserving totality only when condition and both branches are total.
xao_pred_join(P1, P2, CTotal) ->
    case (al_truthy(CTotal) andalso (P1 =:= tfix) andalso (P2 =:= tfix)) of
        true -> tfix;
        false -> case (al_truthy(xao_pred_is_fix_p(P1)) andalso al_truthy(xao_pred_is_fix_p(P2))) of
            true -> fix;
            false -> case (al_truthy(CTotal) andalso
                al_truthy(xao_pred_is_tint_p(P1)) andalso
                al_truthy(xao_pred_is_tint_p(P2))) of
                true -> tint;
                false -> case (al_truthy(xao_pred_is_int_p(P1)) andalso al_truthy(xao_pred_is_int_p(P2))) of
                    true -> int;
                    false -> case (al_truthy(CTotal) andalso (P1 =:= tlist) andalso (P2 =:= tlist)) of
                        true -> tlist;
                        false -> case (al_truthy(xao_pred_is_list_p(P1)) andalso al_truthy(xao_pred_is_list_p(P2))) of
                            true -> list;
                            false -> case (al_truthy(CTotal) andalso
                                al_truthy(xao_pred_is_total_p(P1)) andalso
                                al_truthy(xao_pred_is_total_p(P2))) of
                                true -> total;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check that every argument expression infers a total Lean 4 semantic predicate.
xao_cert_all_total_p(Args, Pmap, Shadow) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_car(Args), Pmap, Shadow))) of
            true -> xao_cert_all_total_p(al_cdr(Args), Pmap, Shadow);
            false -> nil
        end
    end.

%% Infer the strongest AlienOptRules result predicate (tfix/fix/tint/int/tlist/list/total) for let-binding proof hygiene.
% -spec xao_cert_infer_pred(any(), xao_sym_any_map(), xao_shadow_set()) -> any().
xao_cert_infer_pred(Expr, Pmap, Shadow) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> case maps:is_key('__xa_nil_sym', Shadow) of
            true -> nil;
            false -> tlist
        end;
        false -> case (Expr =:= true) of
            true -> case maps:is_key(true, Shadow) of
                true -> nil;
                false -> total
            end;
            false -> case al_truthy(xao_int_lit_p(Expr)) of
                true -> case al_truthy(xao_fixnum_fits(Expr)) of
                    true -> tfix;
                    false -> tint
                end;
                false -> case is_atom(Expr) of
                    true -> al_map_get_or(Pmap, Expr, nil);
                    false -> case (not ((is_list(Expr) andalso Expr =/= []) andalso
                        al_truthy(xao_proper_list_p(Expr)) andalso
                        is_atom(al_car(Expr)))) of
                        true -> nil;
                        false -> Op = al_car(Expr),
                        Args = al_cdr(Expr),
                        case maps:is_key(Op, Shadow) of
                            true -> nil;
                            false -> case al_truthy(xao_fix_op_p(Op)) of
                                true -> case al_truthy(xao_list_len_eq(Args, 2)) of
                                    true ->
                                        case ((xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow) =:= tfix) andalso
                                            (xao_cert_infer_pred(al_nth(1, Args), Pmap, Shadow) =:= tfix)) of
                                            true -> tfix;
                                            false -> fix
                                        end;
                                    false -> nil
                                end;
                                false -> case ((Op =:= '+') orelse (Op =:= '-') orelse (Op =:= '*')) of
                                    true -> case al_truthy(xao_list_len_eq(Args, 2)) of
                                        true ->
                                            P0 = xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow),
                                            P1 = xao_cert_infer_pred(al_nth(1, Args), Pmap, Shadow),
                                            case (al_truthy(xao_pred_is_tint_p(P0)) andalso al_truthy(xao_pred_is_tint_p(P1))) of
                                                true -> tint;
                                                false -> case (al_truthy(xao_pred_is_int_p(P0)) andalso al_truthy(xao_pred_is_int_p(P1))) of
                                                    true -> int;
                                                    false -> nil
                                                end
                                            end;
                                        false -> nil
                                    end;
                                    false -> case (Op =:= list) of
                                        true -> case al_truthy(xao_cert_all_total_p(Args, Pmap, Shadow)) of
                                            true -> tlist;
                                            false -> list
                                        end;
                                        false -> case ((Op =:= cons) andalso al_truthy(xao_list_len_eq(Args, 2))) of
                                            true -> Pa = xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow),
                                            Pd = xao_cert_infer_pred(al_nth(1, Args), Pmap, Shadow),
                                            case (al_truthy(xao_pred_is_total_p(Pa)) andalso (Pd =:= tlist)) of
                                                true -> tlist;
                                                false -> case al_truthy(xao_pred_is_list_p(Pd)) of
                                                    true -> list;
                                                    false -> case (al_truthy(xao_pred_is_total_p(Pa)) andalso al_truthy(xao_pred_is_total_p(Pd))) of
                                                        true -> total;
                                                        false -> nil
                                                    end
                                                end
                                            end;
                                            false -> case ((Op =:= reverse) andalso al_truthy(xao_list_len_eq(Args, 1))) of
                                                true -> case al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow))) of
                                                    true -> tlist;
                                                    false -> list
                                                end;
                                                false -> case ((Op =:= append) andalso al_truthy(xao_list_len_eq(Args, 2))) of
                                                    true -> Pa_1 = xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow),
                                                    Pb = xao_cert_infer_pred(al_nth(1, Args), Pmap, Shadow),
                                                    case (al_truthy(xao_pred_is_total_p(Pa_1)) andalso (Pb =:= tlist)) of
                                                        true -> tlist;
                                                        false -> case al_truthy(xao_pred_is_list_p(Pb)) of
                                                            true -> list;
                                                            false -> case (al_truthy(xao_pred_is_total_p(Pa_1)) andalso al_truthy(xao_pred_is_total_p(Pb))) of
                                                                true -> total;
                                                                false -> nil
                                                            end
                                                        end
                                                    end;
                                                    false -> case ((Op =:= 'if') andalso al_truthy(xao_list_len_eq(Args, 3))) of
                                                        true -> xao_pred_join(
                                                            xao_cert_infer_pred(al_nth(1, Args), Pmap, Shadow),
                                                            xao_cert_infer_pred(al_nth(2, Args), Pmap, Shadow),
                                                            xao_pred_is_total_p(xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow))
                                                        );
                                                        false -> case (((Op =:= 'not') orelse (Op =:= null) orelse (Op =:= pairp) orelse (Op =:= numberp)) andalso
                                                            al_truthy(xao_list_len_eq(Args, 1))) of
                                                            true -> case al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow))) of
                                                                true -> total;
                                                                false -> nil
                                                            end;
                                                            false -> case (((Op =:= 'and') orelse (Op =:= 'or') orelse (Op =:= equal)) andalso
                                                                al_truthy(xao_list_len_eq(Args, 2))) of
                                                                true -> case (al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow))) andalso
                                                                    al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(al_nth(1, Args), Pmap, Shadow)))) of
                                                                    true -> total;
                                                                    false -> nil
                                                                end;
                                                                false -> case (al_truthy(xao_total_cmp_fix_op_p(Op)) andalso al_truthy(xao_list_len_eq(Args, 2))) of
                                                                    true -> case ((xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow) =:= tfix) andalso
                                                                        (xao_cert_infer_pred(al_nth(1, Args), Pmap, Shadow) =:= tfix)) of
                                                                        true -> total;
                                                                        false -> nil
                                                                    end;
                                                                    false -> case (al_truthy(xao_total_cmp_int_op_p(Op)) andalso al_truthy(xao_list_len_eq(Args, 2))) of
                                                                        true -> case (al_truthy(xao_pred_is_tint_p(xao_cert_infer_pred(al_nth(0, Args), Pmap, Shadow))) andalso
                                                                            al_truthy(xao_pred_is_tint_p(xao_cert_infer_pred(al_nth(1, Args), Pmap, Shadow)))) of
                                                                            true -> total;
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
                        end
                    end
                end
            end
        end
    end.

%% Map an internal semantic predicate tag to its Lean 4 predicate name in AlienOptRules.
xao_cert_pred_lean_name(Pk) ->
    case Pk of
        tfix -> "isTotalFixRes";
        fix -> "isFixRes";
        tint -> "isTotalIntRes";
        int -> "isIntRes";
        tlist -> "isTotalListRes";
        list -> "isListRes";
        total -> "isTotalRes";
        _ -> nil
    end.

%% Emit Lean 4 AlienOptRules evaluation terms for a list of call arguments.
% -spec xao_emit_cert_args(list(any()), xao_sym_str_map(), integer(), xao_str_list()) -> {xao_str_list(), integer()}.
xao_emit_cert_args(Args, Vmap, Ctr, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, lists:reverse(Acc), Ctr};
        false ->
            {values, S, C1} = xao_emit_cert_expr(al_car(Args), Vmap, Ctr),
            xao_emit_cert_args(al_cdr(Args), Vmap, C1, al_cons(S, Acc))
    end.

%% Emit nested evalCons / (.ok .nil) Lean 4 terms for a (list ...) expression.
% -spec xao_emit_cert_list_elems(list(any()), xao_sym_str_map(), integer()) -> {string(), integer()}.
xao_emit_cert_list_elems(Elems, Vmap, Ctr) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> {values, "(.ok .nil)", Ctr};
        false ->
            {values, Sh, C1} = xao_emit_cert_expr(al_car(Elems), Vmap, Ctr),
            {values, St, C2} = xao_emit_cert_list_elems(al_cdr(Elems), Vmap, C1),
            {values, ("(evalCons " ++ Sh ++ " " ++ St ++ ")"), C2}
    end.

%% Emit nested evalLet Lean 4 terms for sequential let* bindings with fresh _lv_ binders.
% -spec xao_emit_cert_letstar(list(any()), any(), xao_sym_str_map(), integer()) -> {string(), integer()}.
xao_emit_cert_letstar(Binds, Body, Vmap, Ctr) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> xao_emit_cert_expr(Body, Vmap, Ctr);
        false ->
            B = al_car(Binds),
            Vs = xao_bind_var_sym(B),
            Lid = ("_lv_" ++ al_str(Ctr)),
            {values, Rs, C1} = xao_emit_cert_expr(al_car(al_cdr(B)), Vmap, al_wrap((Ctr + 1))),
            {values, Bs, C2} = xao_emit_cert_letstar(al_cdr(Binds), Body, al_put(Vmap, Vs, ("(.ok " ++ Lid ++ ")")), C1),
            {values, ("(evalLet " ++ Rs ++ " (fun " ++ Lid ++ " => " ++ Bs ++ "))"), C2}
    end.

%% Emit nested evalLet Lean 4 terms for parallel let bindings evaluating all RHSes in the outer env.
% -spec xao_emit_cert_let(list(any()), any(), xao_sym_str_map(), xao_sym_str_map(), integer()) -> {string(), integer()}.
xao_emit_cert_let(Binds, Body, EvalVmap, BodyVmap, Ctr) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> xao_emit_cert_expr(Body, BodyVmap, Ctr);
        false ->
            B = al_car(Binds),
            Vs = xao_bind_var_sym(B),
            Lid = ("_lv_" ++ al_str(Ctr)),
            {values, Rs, C1} = xao_emit_cert_expr(al_car(al_cdr(B)), EvalVmap, al_wrap((Ctr + 1))),
            {values, Bs, C2} = xao_emit_cert_let(al_cdr(Binds), Body, EvalVmap, al_put(BodyVmap, Vs, ("(.ok " ++ Lid ++ ")")), C1),
            {values, ("(evalLet " ++ Rs ++ " (fun " ++ Lid ++ " => " ++ Bs ++ "))"), C2}
    end.

%% Translate a certificateable Alien expression into its AlienOptRules Lean 4 evaluation term.
% -spec xao_emit_cert_expr(any(), xao_sym_str_map(), integer()) -> {string(), integer()}.
xao_emit_cert_expr(Expr, Vmap, Ctr) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> {values, "(.ok .nil)", Ctr};
        false -> case (Expr =:= true) of
            true -> {values, "(.ok .tVal)", Ctr};
            false -> case al_truthy(xao_int_lit_p(Expr)) of
                true -> case al_truthy(xao_fixnum_fits(Expr)) of
                    true -> {values, ("(.ok (ofFix " ++ xao_lean_int(Expr) ++ "))"), Ctr};
                    false -> {values, ("(.ok (ofInt " ++ xao_lean_int(Expr) ++ "))"), Ctr}
                end;
                false -> case is_atom(Expr) of
                    true -> {values, maps:get(Expr, Vmap, nil), Ctr};
                    false -> case (is_list(Expr) andalso Expr =/= []) of
                        true -> Hd = al_car(Expr),
                        Args = al_cdr(Expr),
                        case (Hd =:= 'let*') of
                            true -> xao_emit_cert_letstar(al_car(Args), al_car(al_cdr(Args)), Vmap, Ctr);
                            false -> case (Hd =:= 'let') of
                                true -> xao_emit_cert_let(al_car(Args), al_car(al_cdr(Args)), Vmap, Vmap, Ctr);
                                false -> case (Hd =:= list) of
                                    true -> xao_emit_cert_list_elems(Args, Vmap, Ctr);
                                    false -> Info = xao_cert_op_info(Hd),
                                    {values, Astrs, C1} = xao_emit_cert_args(Args, Vmap, Ctr, nil),
                                    {values, ("(" ++ al_cdr(Info) ++ " " ++ xao_join(Astrs, " ") ++ ")"), C1}
                                end
                            end
                        end;
                        false -> {values, "(.ok .nil)", Ctr}
                    end
                end
            end
        end
    end.

%% Emit the Lean 4 tactic proving one root rewrite step (decide for const-fold, or apply law_*_sound).
% -spec xao_emit_cert_root_step(atom(), atom(), xao_law_map()) -> string().
xao_emit_cert_root_step(Srule, Sdir, LawMap) ->
    case (Srule =:= 'const-fold') of
        true -> "decide";
        false ->
            Law = maps:get(Srule, LawMap, nil),
            Thm = ("law_" ++ xao_lean_law_ident(Srule) ++ "_sound"),
            Reqs = case (Sdir =:= bwd) of
                true -> xao_law_bwd_reqs(Law);
                false -> xao_law_fwd_reqs(Law)
            end,
            Pfx = case (Sdir =:= bwd) of
                true -> "symm; apply ";
                false -> "apply "
            end,
            case (Reqs =:= nil orelse Reqs =:= []) of
                true -> (Pfx ++ Thm);
                false -> (Pfx ++ Thm ++ " <;> opt_guard")
            end
    end.

%% Return the 0-based index of the first differing element between two lists, or -1 if identical.
% -spec xao_find_diff_idx_loop(list(A), list(A), integer()) -> integer().
xao_find_diff_idx_loop(Xs, Ys, Idx) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> -1;
        false -> case (al_car(Xs) =:= al_car(Ys)) of
            true -> xao_find_diff_idx_loop(al_cdr(Xs), al_cdr(Ys), al_wrap((Idx + 1)));
            false -> Idx
        end
    end.

%% Emit Lean 4 call arguments with a single argument slot replaced by a congruence hole variable.
xao_emit_cert_args_with_hole(Args, Idx, Cur, HoleStr, Vmap, Ctr, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, lists:reverse(Acc), Ctr};
        false -> case (Cur =:= Idx) of
            true -> xao_emit_cert_args_with_hole(
                al_cdr(Args),
                Idx,
                al_wrap((Cur + 1)),
                HoleStr,
                Vmap,
                Ctr,
                al_cons(HoleStr, Acc)
            );
            false -> {values, S, C1} = xao_emit_cert_expr(al_car(Args), Vmap, Ctr),
            xao_emit_cert_args_with_hole(
                al_cdr(Args),
                Idx,
                al_wrap((Cur + 1)),
                HoleStr,
                Vmap,
                C1,
                al_cons(S, Acc)
            )
        end
    end.

%% Emit nested evalCons Lean 4 terms with one list element replaced by a congruence hole variable.
xao_emit_cert_list_with_hole(Args, Idx, Cur, HoleStr, Vmap, Ctr) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, "(.ok .nil)", Ctr};
        false -> case (Cur =:= Idx) of
            true -> {values, St, C1} = xao_emit_cert_list_with_hole(al_cdr(Args), Idx, al_wrap((Cur + 1)), HoleStr, Vmap, Ctr),
            {values, ("(evalCons " ++ HoleStr ++ " " ++ St ++ ")"), C1};
            false -> {values, Sh, C1_1} = xao_emit_cert_expr(al_car(Args), Vmap, Ctr),
            {values, St_1, C2} = xao_emit_cert_list_with_hole(al_cdr(Args), Idx, al_wrap((Cur + 1)), HoleStr, Vmap, C1_1),
            {values, ("(evalCons " ++ Sh ++ " " ++ St_1 ++ ")"), C2}
        end
    end.

%% Emit the single-hole Lean 4 context lambda body for congrArg congruence lifting.
xao_emit_cert_ctx_hole(Op, Args, Idx, Vmap, Ctr) ->
    case (Op =:= list) of
        true -> xao_emit_cert_list_with_hole(Args, Idx, 0, "_xa_hole", Vmap, Ctr);
        false ->
            Info = xao_cert_op_info(Op),
            {values, Astrs, C1} = xao_emit_cert_args_with_hole(Args, Idx, 0, "_xa_hole", Vmap, Ctr, nil),
            {values, ("(" ++ al_cdr(Info) ++ " " ++ xao_join(Astrs, " ") ++ ")"), C1}
    end.

%% Emit a Lean 4 tactic proof for one equational rewrite step under `tctx`, wrapping single-arg nested edits in congrArg.
% local
xao_emit_cert_one_step_ctx(Sfrom, Sto, Srule, Sdir, Vmap, Shadow, IntVars, LawMap, Tctx, Ctr) ->
    Vshadow = xao_shadow_add_syms(maps:keys(Vmap), Shadow),
    case (Sfrom =:= Sto) of
        true -> {values, "rfl", Ctr};
        false -> case al_truthy(xao_verify_root_step_k_ctx(Sfrom, Sto, Srule, Sdir, LawMap, nil, Vshadow, IntVars, untyped, Tctx)) of
            true -> {values, xao_emit_cert_root_step(Srule, Sdir, LawMap), Ctr};
            false -> case (not ((is_list(Sfrom) andalso Sfrom =/= []) andalso
                (is_list(Sto) andalso Sto =/= []) andalso
                is_atom(al_car(Sfrom)) andalso
                (al_car(Sfrom) =:= al_car(Sto)))) of
                true -> {values, "rfl", Ctr};
                false -> Op = al_car(Sfrom),
                A1 = al_cdr(Sfrom),
                A2 = al_cdr(Sto),
                Didx = xao_find_diff_idx_loop(A1, A2, 0),
                case (Didx < 0) of
                    true -> {values, "rfl", Ctr};
                    false ->
                        {values, CtxS, C1} = xao_emit_cert_ctx_hole(Op, A1, Didx, Vmap, Ctr),
                        {values, SubT, C2} = xao_emit_cert_one_step_ctx(
                            al_nth(Didx, A1),
                            al_nth(Didx, A2),
                            Srule,
                            Sdir,
                            Vmap,
                            Vshadow,
                            IntVars,
                            LawMap,
                            Tctx,
                            C1
                        ),
                        {values, ("exact congrArg (fun _xa_hole => " ++ CtxS ++ ") (by " ++ SubT ++ ")"), C2}
                end
            end
        end
    end.

%% Accumulate Eq.trans prefixes in order under `tctx`, sharing one closing parenthesis per preceding step.
% local
% -spec xao_emit_cert_step_chain_loop_ctx(any(), any(), any(), any(), any(), any(), any(), xao_str_list(), xao_str_list()) -> any().
xao_emit_cert_step_chain_loop_ctx(Steps, Vmap, Shadow, IntVars, LawMap, Tctx, Ctr, Prefix, Suffix) ->
    St = al_car(Steps),
    From = al_car(St),
    To = al_car(al_cdr(St)),
    Rule = al_car(al_cdr(al_cdr(St))),
    Dir = al_car(al_cdr(al_cdr(al_cdr(St)))),
    case al_null(al_cdr(Steps)) of
        true ->
            {values, Last, C1} = xao_emit_cert_one_step_ctx(From, To, Rule, Dir, Vmap, Shadow, IntVars, LawMap, Tctx, Ctr),
            {values, case (Prefix =:= nil orelse Prefix =:= []) of
    true -> Last;
    false -> bytes_concat(xao_rev_append(Prefix, al_cons(Last, Suffix)))
end, C1};
        false ->
            {values, MidS, C1_1} = xao_emit_cert_expr(To, Vmap, Ctr),
            {values, Proof, C2} = xao_emit_cert_one_step_ctx(From, To, Rule, Dir, Vmap, Shadow, IntVars, LawMap, Tctx, C1_1),
            xao_emit_cert_step_chain_loop_ctx(
                al_cdr(Steps),
                Vmap,
                Shadow,
                IntVars,
                LawMap,
                Tctx,
                C2,
                [") (by " | [Proof | [") (by " | [MidS | al_cons("exact Eq.trans (b := ", Prefix)]]]],
                al_cons(")", Suffix)
            )
    end.

%% Chain Lean rewrite steps in one pass under `tctx` without repeatedly copying the remaining proof string.
% local
xao_emit_cert_step_chain_ctx(Steps, Vmap, Shadow, IntVars, LawMap, Tctx, Ctr) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> {values, "rfl", Ctr};
        false -> xao_emit_cert_step_chain_loop_ctx(Steps, Vmap, Shadow, IntVars, LawMap, Tctx, Ctr, nil, nil)
    end.

%% Replace the nth element of a list (used to step arguments one by one during app congruence proof emission).
% -spec xao_replace_nth_loop(list(A), integer(), A, integer(), list(A)) -> list(A).
xao_replace_nth_loop(Xs, Idx, Val, Cur, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xao_replace_nth_loop(
                al_cdr(Xs),
                Idx,
                Val,
                al_wrap((Cur + 1)),
                al_cons(case (Cur =:= Idx) of
                    true -> Val;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% Emit sequential congrArg + Eq.trans proofs under `tctx` for optimized call arguments followed by outer e-graph steps.
% local
xao_emit_cert_app_args_ctx(Op, CurArgs, ArgOpts, ArgPcs, Idx, Vmap, Pmap, Shadow, IntVars, LawMap, OuterSteps, Tctx, Ctr) ->
    case (ArgPcs =:= nil orelse ArgPcs =:= []) of
        true ->
            case (OuterSteps =:= nil orelse OuterSteps =:= []) of
                true -> {values, "rfl", Ctr};
                false -> xao_emit_cert_step_chain_ctx(OuterSteps, Vmap, Shadow, IntVars, LawMap, Tctx, Ctr)
            end;
        false ->
            AOld = al_nth(Idx, CurArgs),
            ANew = al_car(ArgOpts),
            Apc = al_car(ArgPcs),
            case (AOld =:= ANew) of
                true ->
                    xao_emit_cert_app_args_ctx(
                        Op,
                        CurArgs,
                        al_cdr(ArgOpts),
                        al_cdr(ArgPcs),
                        al_wrap((Idx + 1)),
                        Vmap,
                        Pmap,
                        Shadow,
                        IntVars,
                        LawMap,
                        OuterSteps,
                        Tctx,
                        Ctr
                    );
                false ->
                    NextArgs = xao_replace_nth_loop(CurArgs, Idx, ANew, 0, nil),
                    {values, CtxS, C1} = xao_emit_cert_ctx_hole(Op, CurArgs, Idx, Vmap, Ctr),
                    {values, SubT, C2} = xao_emit_cert_proof_ctx(AOld, ANew, Apc, Vmap, Pmap, Shadow, IntVars, LawMap, Tctx, C1),
                    StepT = ("exact congrArg (fun _xa_hole => " ++ CtxS ++ ") (by " ++ SubT ++ ")"),
                    {values, RestT, C3} = xao_emit_cert_app_args_ctx(
                        Op,
                        NextArgs,
                        al_cdr(ArgOpts),
                        al_cdr(ArgPcs),
                        al_wrap((Idx + 1)),
                        Vmap,
                        Pmap,
                        Shadow,
                        IntVars,
                        LawMap,
                        OuterSteps,
                        Tctx,
                        C2
                    ),
                    case (RestT =:= "rfl") of
                        true -> {values, StepT, C3};
                        false ->
                            {values, MidS, C4} = xao_emit_cert_expr(al_cons(Op, NextArgs), Vmap, C3),
                            {values, ("exact Eq.trans (b := " ++ MidS ++ ") (by " ++ StepT ++ ") (by " ++ RestT ++ ")"), C4}
                    end
            end
    end.

%% Unconditional AlienOptRules closure lemma for a partial fix (fx ops) or int (generic + - *) predicate, or nil.
xao_cert_closure_lemma(Pk, Op) ->
    case (Pk =:= fix) of
        true -> case Op of
            'fx+' -> "isFixRes_evalFxAdd";
            'fx-' -> "isFixRes_evalFxSub";
            'fx*' -> "isFixRes_evalFxMul";
            fxand -> "isFixRes_evalFxAnd";
            fxor -> "isFixRes_evalFxOr";
            fxxor -> "isFixRes_evalFxXor";
            fxshl -> "isFixRes_evalFxShl";
            fxshr -> "isFixRes_evalFxShr";
            _ -> nil
        end;
        false -> case (Pk =:= int) of
            true -> case Op of
                '+' -> "isIntRes_evalAdd";
                '-' -> "isIntRes_evalSub";
                '*' -> "isIntRes_evalMul";
                _ -> nil
            end;
            false -> nil
        end
    end.

%% Tactic proving a let binding's predicate on its optimized RHS: a partial fix/int predicate of a binary fx or generic
%% op uses its unconditional closure lemma directly (opt_guard's depth-first search can time out there).
% -spec xao_cert_let_guard_tactic(any(), any(), any()) -> string().
xao_cert_let_guard_tactic(Pk, Rn, Shadow) ->
    Lem = case ((is_list(Rn) andalso Rn =/= []) andalso
        is_atom(al_car(Rn)) andalso
        al_truthy(xao_list_len_eq(Rn, 3)) andalso
        (not maps:is_key(al_car(Rn), Shadow))) of
        true -> xao_cert_closure_lemma(Pk, al_car(Rn));
        false -> nil
    end,
    case (Lem =:= nil orelse Lem =:= []) of
        true -> "opt_guard";
        false -> ("exact " ++ Lem ++ " _ _")
    end.

%% Promote a binding RHS predicate to its total counterpart inside evalLet_congr_pred once evaluation succeeds.
xao_cert_promote_let_pred(Pk) ->
    case Pk of
        tfix -> tfix;
        fix -> tfix;
        tint -> tint;
        int -> tint;
        tlist -> tlist;
        list -> tlist;
        _ -> total
    end.

%% Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a sequential let* expression under `tctx`.
% local
xao_emit_cert_letstar_proof_ctx(Bcerts, OrigBody, OptBody, BodyPc, Vmap, Pmap, Shadow, IntVars, LawMap, Tctx, Ctr) ->
    case (Bcerts =:= nil orelse Bcerts =:= []) of
        true -> xao_emit_cert_proof_ctx(OrigBody, OptBody, BodyPc, Vmap, Pmap, Shadow, IntVars, LawMap, Tctx, Ctr);
        false ->
            Bc = al_car(Bcerts),
            Vs = al_at(Bc, 0),
            Ro = al_at(Bc, 1),
            Rn = al_at(Bc, 2),
            Rp = al_at(Bc, 3),
            Lid = ("_lv_" ++ al_str(Ctr)),
            Hid = ("_hlv_" ++ al_str(Ctr)),
            {values, RhsT, C1} = xao_emit_cert_proof_ctx(Ro, Rn, Rp, Vmap, Pmap, Shadow, IntVars, LawMap, Tctx, al_wrap((Ctr + 1))),
            Pk = xao_cert_infer_pred(Rn, Pmap, Shadow),
            Pname = xao_cert_pred_lean_name(Pk),
            Vm1 = al_put(Vmap, Vs, ("(.ok " ++ Lid ++ ")")),
            Pm1 = al_put(Pmap, Vs, xao_cert_promote_let_pred(Pk)),
            Sh1 = al_put(Shadow, Vs, true),
            Blhs = al_vec_get_or(Bc, 4, Vs),
            Iv1 = xao_bind_update_intvars_ctx([Blhs, Rn], Shadow, IntVars, Tctx),
            {values, RestT, C2} = xao_emit_cert_letstar_proof_ctx(
                al_cdr(Bcerts),
                OrigBody,
                OptBody,
                BodyPc,
                Vm1,
                Pm1,
                Sh1,
                Iv1,
                LawMap,
                Tctx,
                C1
            ),
            case (not (Pname =:= nil orelse Pname =:= [])) of
                true -> {values, ("exact evalLet_congr_pred (P := " ++ Pname ++ ") (by " ++ RhsT ++ ") (by " ++ xao_cert_let_guard_tactic(Pk, Rn, Shadow) ++ ") (fun " ++ Lid ++ " " ++ Hid ++ " => by " ++ RestT ++ ")"), C2};
                false -> {values, ("exact evalLet_congr (by " ++ RhsT ++ ") (fun " ++ Lid ++ " => by " ++ RestT ++ ")"), C2}
            end
    end.

%% Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a parallel let expression under `tctx`.
% local
xao_emit_cert_let_proof_ctx(Bcerts, OrigBody, OptBody, BodyPc, EvalVm, EvalPm, EvalSh, EvalIv, BodyVm, BodyPm, BodySh, BodyIv, LawMap, Tctx, Ctr) ->
    case (Bcerts =:= nil orelse Bcerts =:= []) of
        true ->
            xao_emit_cert_proof_ctx(
                OrigBody,
                OptBody,
                BodyPc,
                BodyVm,
                BodyPm,
                BodySh,
                BodyIv,
                LawMap,
                Tctx,
                Ctr
            );
        false ->
            Bc = al_car(Bcerts),
            Vs = al_at(Bc, 0),
            Ro = al_at(Bc, 1),
            Rn = al_at(Bc, 2),
            Rp = al_at(Bc, 3),
            Lid = ("_lv_" ++ al_str(Ctr)),
            Hid = ("_hlv_" ++ al_str(Ctr)),
            {values, RhsT, C1} = xao_emit_cert_proof_ctx(
                Ro,
                Rn,
                Rp,
                EvalVm,
                EvalPm,
                EvalSh,
                EvalIv,
                LawMap,
                Tctx,
                al_wrap((Ctr + 1))
            ),
            Pk = xao_cert_infer_pred(Rn, EvalPm, EvalSh),
            Pname = xao_cert_pred_lean_name(Pk),
            Bvm1 = al_put(BodyVm, Vs, ("(.ok " ++ Lid ++ ")")),
            Bpm1 = al_put(BodyPm, Vs, xao_cert_promote_let_pred(Pk)),
            Bsh1 = al_put(BodySh, Vs, true),
            Blhs = al_vec_get_or(Bc, 4, Vs),
            Biv1 = xao_bind_update_intvars_into_ctx([Blhs, Rn], EvalSh, EvalIv, BodyIv, Tctx),
            {values, RestT, C2} = xao_emit_cert_let_proof_ctx(
                al_cdr(Bcerts),
                OrigBody,
                OptBody,
                BodyPc,
                EvalVm,
                EvalPm,
                EvalSh,
                EvalIv,
                Bvm1,
                Bpm1,
                Bsh1,
                Biv1,
                LawMap,
                Tctx,
                C1
            ),
            case (not (Pname =:= nil orelse Pname =:= [])) of
                true -> {values, ("exact evalLet_congr_pred (P := " ++ Pname ++ ") (by " ++ RhsT ++ ") (by " ++ xao_cert_let_guard_tactic(Pk, Rn, EvalSh) ++ ") (fun " ++ Lid ++ " " ++ Hid ++ " => by " ++ RestT ++ ")"), C2};
                false -> {values, ("exact evalLet_congr (by " ++ RhsT ++ ") (fun " ++ Lid ++ " => by " ++ RestT ++ ")"), C2}
            end
    end.

%% Dispatch Lean 4 tactic proof generation over structured proof certificates under `tctx`.
% local
xao_emit_cert_proof_ctx(Orig, Opt, Pcert, Vmap, Pmap, Shadow, IntVars, LawMap, Tctx, Ctr) ->
    case ((Orig =:= Opt) orelse (Pcert =:= nil orelse Pcert =:= [])) of
        true -> {values, "rfl", Ctr};
        false ->
            Tag = al_at(Pcert, 0),
            case (Tag =:= steps) of
                true -> xao_emit_cert_step_chain_ctx(al_at(Pcert, 1), Vmap, Shadow, IntVars, LawMap, Tctx, Ctr);
                false -> case (Tag =:= 'let*') of
                    true -> xao_emit_cert_letstar_proof_ctx(
                        al_at(Pcert, 1),
                        al_nth(2, Orig),
                        al_nth(2, Opt),
                        al_at(Pcert, 2),
                        Vmap,
                        Pmap,
                        Shadow,
                        IntVars,
                        LawMap,
                        Tctx,
                        Ctr
                    );
                    false -> case (Tag =:= 'let') of
                        true -> xao_emit_cert_let_proof_ctx(
                            al_at(Pcert, 1),
                            al_nth(2, Orig),
                            al_nth(2, Opt),
                            al_at(Pcert, 2),
                            Vmap,
                            Pmap,
                            Shadow,
                            IntVars,
                            Vmap,
                            Pmap,
                            Shadow,
                            IntVars,
                            LawMap,
                            Tctx,
                            Ctr
                        );
                        false -> case (Tag =:= app) of
                            true -> xao_emit_cert_app_args_ctx(
                                al_at(Pcert, 1),
                                al_at(Pcert, 2),
                                al_at(Pcert, 3),
                                al_at(Pcert, 4),
                                0,
                                Vmap,
                                Pmap,
                                Shadow,
                                IntVars,
                                LawMap,
                                al_at(Pcert, 5),
                                Tctx,
                                Ctr
                            );
                            false -> {values, "rfl", Ctr}
                        end
                    end
                end
            end
    end.

%% Build Lean 4 theorem parameter binders, value mappings, and initial semantic predicates for a defun (skipping valid `&rest`).
%% Only an i64/fixnum parameter outside a BigInt-capable scope gets the `BitVec 61` fix61 binder; an exact `int`
%% parameter is modelled as a mathematical `Int`, and a `num` parameter stays an opaque total `OptVal`.
% -spec xao_build_param_cert_envs(list(any()), boolean(), xao_str_set(), xao_str_list(), xao_sym_str_map(), xao_sym_any_map()) -> {boolean(), xao_str_list(), xao_sym_str_map(), xao_sym_any_map()}.
xao_build_param_cert_envs(Params, AllowBig, SeenLids, Binders, Vmap, Pmap) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> {values, true, lists:reverse(Binders), Vmap, Pmap};
        false ->
            P = al_car(Params),
            case al_truthy(xao_rest_kw_p(P)) of
                true ->
                    case (al_pairp(al_cdr(Params)) andalso
                        al_null(al_cdr(al_cdr(Params))) andalso
                        (not al_truthy(xao_rest_kw_p(al_car(al_cdr(Params)))))) of
                        true -> xao_build_param_cert_envs(al_cdr(Params), AllowBig, SeenLids, Binders, Vmap, Pmap);
                        false -> {values, nil, nil, Vmap, Pmap}
                    end;
                false ->
                    Ps = xao_param_sym(P),
                    Pt = xao_param_type(P),
                    case ((Ps =:= nil orelse Ps =:= []) orelse (Ps =:= '__xa_nil_sym')) of
                        true -> {values, nil, nil, Vmap, Pmap};
                        false ->
                            Lid = ("p_" ++ xao_lean_ident(Ps)),
                            case (maps:is_key(Lid, SeenLids) orelse maps:is_key(Ps, Vmap)) of
                                true -> {values, nil, nil, Vmap, Pmap};
                                false ->
                                    IsInt = xao_int_type_p(Pt),
                                    IsFix = case al_truthy(xao_i64_type_p(Pt)) of
                                        true ->
                                            (AllowBig =:= nil orelse AllowBig =:= []);
                                        false -> nil
                                    end,
                                    Bstr = case al_truthy(IsFix) of
                                        true -> ("(" ++ Lid ++ " : BitVec 61)");
                                        false -> case al_truthy(IsInt) of
                                            true -> ("(" ++ Lid ++ " : Int)");
                                            false -> ("(" ++ Lid ++ " : OptVal)")
                                        end
                                    end,
                                    Vexpr = case al_truthy(IsFix) of
                                        true -> ("(.ok (.fix " ++ Lid ++ "))");
                                        false -> case al_truthy(IsInt) of
                                            true -> ("(.ok (ofInt " ++ Lid ++ "))");
                                            false -> ("(.ok " ++ Lid ++ ")")
                                        end
                                    end,
                                    Pk = case al_truthy(IsFix) of
                                        true -> tfix;
                                        false -> case al_truthy(IsInt) of
                                            true -> tint;
                                            false -> total
                                        end
                                    end,
                                    xao_build_param_cert_envs(
                                        al_cdr(Params),
                                        AllowBig,
                                        al_put(SeenLids, Lid, true),
                                        al_cons(Bstr, Binders),
                                        al_put(Vmap, Ps, Vexpr),
                                        al_put(Pmap, Ps, Pk)
                                    )
                            end
                    end
            end
    end.

%% Disambiguate colliding Lean 4 theorem names by appending a numeric suffix.
% -spec xao_pick_unique_thm_name_loop(string(), integer(), xao_str_set()) -> string().
xao_pick_unique_thm_name_loop(Base, Idx, Seen) ->
    Cand = case (Idx =:= 0) of
        true -> Base;
        false -> (Base ++ "_" ++ al_str(Idx))
    end,
    case maps:is_key(Cand, Seen) of
        true -> xao_pick_unique_thm_name_loop(Base, al_wrap((Idx + 1)), Seen);
        false -> Cand
    end.

%% Emit one Lean 4 equivalence theorem and `#print axioms` check inside a scratch arena under `tctx`.
% local
% -spec xao_emit_defun_cert_body_ctx(string(), string(), any(), any(), any(), xao_sym_str_map(), xao_sym_any_map(), xao_shadow_set(), xao_sym_any_map(), xao_law_map(), any()) -> string().
xao_emit_defun_cert_body_ctx(Tname, Bstr, EOrig, EOpt, Pc, Vmap, Pmap, Psh, Piv, LawMap, Tctx) ->
    % with-arena
    {values, SOrig, _C1} = xao_emit_cert_expr(EOrig, Vmap, 0),
    {values, SOpt, _C2} = xao_emit_cert_expr(EOpt, Vmap, 0),
    {values, SProof, _C3} = xao_emit_cert_proof_ctx(EOrig, EOpt, Pc, Vmap, Pmap, Psh, Piv, LawMap, Tctx, 0),
    ("theorem " ++ Tname ++ Bstr ++ " :\n" ++ "    " ++ SOrig ++ " =\n" ++ "    " ++ SOpt ++ " := by\n" ++ "  " ++ SProof ++ "\n" ++ "#print axioms " ++ Tname ++ "\n\n").

%% Emit one complete Lean 4 soundness theorem and #print axioms check for a rewritten defun.
% -spec xao_emit_defun_cert(list(), xao_law_map(), xao_sym_set(), xao_str_set()) -> {string(), xao_str_set()}.
xao_emit_defun_cert(Rec, LawMap, Bmap, SeenThms) ->
    Fname = al_at(Rec, 0),
    Params = al_at(Rec, 1),
    AllowBig = al_at(Rec, 2),
    OrigBody = al_at(Rec, 3),
    OptBody = al_at(Rec, 4),
    BodyCerts = al_at(Rec, 5),
    Chg = al_at(Rec, 6),
    Ok = al_at(Rec, 7),
    Psh = al_at(Rec, 8),
    Piv = al_at(Rec, 9),
    Tctx = case (al_len(Rec) > 10) of
        true -> al_at(Rec, 10);
        false -> nil
    end,
    case ((Chg =:= nil orelse Chg =:= []) orelse
        (Ok =:= nil orelse Ok =:= []) orelse
        (not al_truthy(xao_list_len_eq_fast(OrigBody, 1))) orelse
        (not al_truthy(xao_list_len_eq_fast(OptBody, 1))) orelse
        (not al_truthy(xao_list_len_eq_fast(BodyCerts, 1)))) of
        true -> {values, "", SeenThms};
        false ->
            {values, Pok, Binders, Vmap, Pmap} = xao_build_param_cert_envs(Params, AllowBig, #{}, nil, #{}, #{}),
            case (Pok =:= nil orelse Pok =:= []) of
                true -> {values, "", SeenThms};
                false ->
                    EOrig = al_car(OrigBody),
                    EOpt = al_car(OptBody),
                    Pc = al_car(BodyCerts),
                    case ((EOrig =:= EOpt) orelse
                        (not al_truthy(xao_cert_pcert_ok_p_ctx(EOrig, EOpt, Pc, Vmap, Psh, Piv, LawMap, Bmap, Tctx)))) of
                        true -> {values, "", SeenThms};
                        false ->
                            BaseThm = ("opt_" ++ xao_lean_ident(Fname) ++ "_sound"),
                            Tname = xao_pick_unique_thm_name_loop(BaseThm, 0, SeenThms),
                            Bstr = case (Binders =:= nil orelse Binders =:= []) of
                                true -> "";
                                false -> (" " ++ xao_join(Binders, " "))
                            end,
                            {values, xao_emit_defun_cert_body_ctx(Tname, Bstr, EOrig, EOpt, Pc, Vmap, Pmap, Psh, Piv, LawMap, Tctx), al_put(SeenThms, Tname, true)}
                    end
            end
    end.

%% Emit Lean 4 soundness theorems for all certified defun records in a program.
% -spec xao_emit_defun_certs_loop(list(list()), xao_law_map(), xao_sym_set(), xao_str_set(), xao_str_list()) -> string().
xao_emit_defun_certs_loop(Crecs, LawMap, Bmap, SeenThms, Acc) ->
    case (Crecs =:= nil orelse Crecs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Txt, Seen2} = xao_emit_defun_cert(al_car(Crecs), LawMap, Bmap, SeenThms),
            xao_emit_defun_certs_loop(
                al_cdr(Crecs),
                LawMap,
                Bmap,
                Seen2,
                case (al_len(Txt) =:= 0) of
                    true -> Acc;
                    false -> al_cons(Txt, Acc)
                end
            )
    end.

%% Format a list of strings as a Lean 4 list literal for the usedLaws / usedSteps manifest.
% -spec xao_lean_str_list(xao_str_list(), xao_str_list()) -> string().
xao_lean_str_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ("[" ++ xao_join(lists:reverse(Acc), ", ") ++ "]");
        false -> xao_lean_str_list(al_cdr(Xs), al_cons(xao_lean_str(al_car(Xs)), Acc))
    end.

%% Assemble the full AlienOptCert Lean 4 certificate file with manifest decide-theorems and per-defun proofs.
xao_emit_lean_proof_text_core(Crecs, Laws) ->
    LawMap = xao_build_law_map(Laws),
    Bmap = xao_builtin_law_names_map(),
    {values, UsedLaws, UsedSteps} = xao_collect_crecs_rules(Crecs, nil, nil),
    InitSeen = al_put(al_put(#{}, "opt_cert_laws_certified", true), "opt_cert_steps_certified", true),
    ThmsTxt = xao_emit_defun_certs_loop(Crecs, LawMap, Bmap, InitSeen, nil),
    bytes_concat(
        [
            "-- Mechanically generated proof-carrying optimization certificate by alien-opt\n",
            "-- Kernel-checked in Lean 4 against AlienOptRules (complete proof, Init only).\n",
            "import alien_opt_rules\n",
            "open AlienOptRules\n\n",
            "set_option linter.unusedVariables false\n\n",
            "namespace AlienOptCert\n\n",
            "def usedLaws : List String :=\n",
            "  ",
            xao_lean_str_list(UsedLaws, nil),
            "\n\n",
            "def usedSteps : List String :=\n",
            "  ",
            xao_lean_str_list(UsedSteps, nil),
            "\n\n",
            "theorem opt_cert_laws_certified : allLawsCertified usedLaws = true := by\n",
            "  decide\n",
            "#print axioms opt_cert_laws_certified\n\n",
            "theorem opt_cert_steps_certified : allStepsCertified usedSteps = true := by\n",
            "  decide\n",
            "#print axioms opt_cert_steps_certified\n\n",
            ThmsTxt,
            "end AlienOptCert\n"
        ]
    ).

%% Generate the complete Lean 4 optimization certificate inside a temporary allocation arena.
xao_emit_lean_proof_text(Crecs, Laws) ->
    xao_emit_lean_proof_text_core(Crecs, Laws).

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

