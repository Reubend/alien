% [Alien pure view (erlang) | 108 fns, 0 structs | 11 effectful]
-module(alien_mod).
-export([xao_write_stdout/1, xao_write_stderr/1, xao_err/1, xao_rev_append/2, xao_append_fast/2, xao_proper_list_all_p/2, xao_proper_list_len_loop/2, xao_proper_list_len/1, xao_non_nil_sym_p/1, xao_all_symbols_p/1, xao_eparam_sym_p/1, xao_trait_name_p/1, xao_fn_hdr_constraint_p/1, xao_fn_hdr_param_binder/1, xao_fn_hdr_params_valid_loop/2, xao_fn_hdr_filter_params_loop/3, xao_fn_hdr_valid_p/1, xao_fn_hdr_name/1, xao_fn_hdr_tparams/1, xao_fn_hdr_eparams/1, xao_add_uniq_elem/2, xao_add_uniq_sym/2, xao_fixnum_fits/1, xao_ms_since/1, xao_format_ms/1, xao_parse_uint_loop/4, xao_parse_uint/1, xao_last_slash/2, xao_dirname/1, xao_path_join/2, xao_regular_file_p/1, xao_try_stat/1, xao_mod_file_probe/1, xao_mod_file_p/1, xao_dir_p/1, xao_has_bad_path_ctrl_loop/3, xao_has_bad_path_ctrl_p/1, xao_validate_lib_dirs/1, xao_executable_p/1, xao_push_vec_elems/3, xao_ast_size_spine/3, xao_ast_size_loop/2, xao_ast_size/1, xao_prog_ast_size_loop/2, xao_prog_ast_size/1, xao_fl_enc/1, xao_fl_form_p/1, xao_f64_pfx_p/2, xao_str_has_f64_pfx_loop/3, xao_str_has_f64_pfx_p/1, xao_esc_sym/1, xao_unesc_sym/1, xao_fl_lit/2, xao_needs_dec_vec_p/3, xao_needs_dec_loop/2, xao_fl_dec_m_core/2, xao_fl_dec_m/2, xao_fl_dec/1, xao_tok_delim_p/1, xao_skip_comment/3, xao_tok_end/3, xao_str_end/3, xao_bar_end/3, xao_rewrite_atom/1, xao_fixup_flush/5, xao_fixup_loop/5, xao_format_out/1, xao_needs_enc_vec_p/3, xao_needs_enc_loop/2, xao_enc_core/1, xao_enc_with_hint/2, xao_proper_list_p/1, xao_improper_push/3, xao_improper_push_vec/4, xao_code_spine_ok_p/1, xao_macro_params_ok_p/1, xao_improper_push_clauses/3, xao_improper_qq/4, xao_improper_loop/2, xao_improper_walk/4, xao_improper_code_m/2, xao_improper_code/1, xao_lc_first/1, xao_parse_lisp/1, xao_thread_bad_head_p/1, xao_check_thread_list/2, xao_check_thread_qq_vec/5, xao_check_thread_qq_list/3, xao_check_thread_qq/3, xao_check_thread_steps/2, xao_check_thread_bnds/2, xao_check_thread_cond/2, xao_check_thread_case/2, xao_check_thread_match/2, xao_check_thread_recv/2, xao_check_thread_expr/2, xao_check_thread_params/2, xao_check_thread_def_rest_with_eff/4, xao_check_thread_top/2, xao_improper_msg/1, xao_reader_macro_p/2, xao_parse_program_raw/1, xao_macro_reserved_p/1, xao_check_res/3, xao_parse_program/1]).
-export_type([xao_str_list/0, xao_sym_list/0, xao_int_list/0, xao_req_list/0, xao_str_set/0, xao_uniq_str_set/0, xao_sym_set/0, xao_uniq_sym_set/0, xao_shadow_set/0, xao_uniq_shadow_set/0, xao_int_set/0, xao_uniq_int_set/0, xao_int_map/0, xao_uniq_int_map/0, xao_sym_int_map/0, xao_uniq_sym_int_map/0, xao_sym_str_map/0, xao_sym_any_map/0, xao_law_map/0, xao_uniq_law_map/0, xao_raw_table/0, xao_hcons_map/0, xao_uniq_hcons_map/0, xao_class_map/0, xao_uniq_class_map/0, xao_opnids_map/0, xao_uniq_opnids_map/0, xao_op_rules_map/0, xao_sparse_costs/0, xao_uniq_sparse_costs/0, xao_adj_map/0, xao_uniq_adj_map/0, xao_bfs_par_map/0, xao_uniq_bfs_par_map/0, xao_mod_exports/0, xao_opts_map/0]).

%% List of strings.
-type xao_str_list() :: list(string()).

%% List of symbols.
-type xao_sym_list() :: list(atom()).

%% List of integer e-node / e-class IDs.
-type xao_int_list() :: list(integer()).

%% List of rewrite guard requirements ((var . kind) pairs).
-type xao_req_list() :: list({atom(), atom()}).

%% Set of string keys (type parameter scopes, seen theorem/binder names, visited module paths).
-type xao_str_set() :: #{string() => boolean()}.

%% Unique linear builder for string sets.
-type xao_uniq_str_set() :: #{string() => boolean()}.

%% Set of symbol keys (built-in law names, relevant ops, impure functions, macro names).
-type xao_sym_set() :: #{atom() => boolean()}.

%% Unique linear builder for symbol sets.
-type xao_uniq_sym_set() :: #{atom() => boolean()}.

%% Lexical/top-level shadow set: key present means the name is not the builtin; value `t` marks a genuine value
%% binding, `'type` a struct/ADT type name that names no runtime value (referencing it traps).
-type xao_shadow_set() :: #{any() => any()}.

%% Unique linear builder for lexical/top-level shadow sets (same `t` vs `'type` value convention).
-type xao_uniq_shadow_set() :: #{any() => any()}.

%% Set of integer node/class IDs (reduced markers, visited extraction classes).
-type xao_int_set() :: #{integer() => boolean()}.

%% Unique linear builder for integer ID sets.
-type xao_uniq_int_set() :: #{integer() => boolean()}.

%% Union-find parent table mapping e-node/e-class IDs to parent IDs.
-type xao_int_map() :: #{integer() => integer()}.

%% Unique linear builder for union-find parent tables.
-type xao_uniq_int_map() :: #{integer() => integer()}.

%% Substitution environment mapping pattern variable symbols to e-class/e-node IDs.
-type xao_sym_int_map() :: #{atom() => integer()}.

%% Unique linear builder for pattern-variable-to-ID environments.
-type xao_uniq_sym_int_map() :: #{atom() => integer()}.

%% Symbol-keyed map to strings (Lean 4 certificate variable-to-term environment).
-type xao_sym_str_map() :: #{atom() => string()}.

%% Symbol-keyed map to arbitrary values (known int/fix/list var info, sexp substitution envs, pred envs).
-type xao_sym_any_map() :: #{atom() => any()}.

%% Name-indexed map of compiled rewrite law vectors.
-type xao_law_map() :: #{atom() => list()}.

%% Unique linear builder for name-indexed law maps.
-type xao_uniq_law_map() :: #{atom() => list()}.

%% E-graph raw node table mapping e-node IDs to node-data vectors.
-type xao_raw_table() :: #{integer() => list()}.

%% E-graph hash-cons table mapping canonical e-nodes to canonical e-node IDs.
-type xao_hcons_map() :: #{any() => integer()}.

%% Unique linear builder for e-graph hash-cons tables.
-type xao_uniq_hcons_map() :: #{any() => integer()}.

%% E-graph class membership table mapping root class IDs to member node ID lists.
-type xao_class_map() :: #{integer() => xao_int_list()}.

%% Unique linear builder for e-graph class membership tables.
-type xao_uniq_class_map() :: #{integer() => xao_int_list()}.

%% Operator index mapping operator symbols to lists of canonical e-node IDs.
-type xao_opnids_map() :: #{atom() => xao_int_list()}.

%% Unique linear builder for operator-to-node-ID indices.
-type xao_uniq_opnids_map() :: #{atom() => xao_int_list()}.

%% Operator index mapping operator symbols to lists of directed rewrite rule vectors.
-type xao_op_rules_map() :: #{atom() => list(list())}.

%% Sparse extraction costs for graphs too large for the packed table.
-type xao_sparse_costs() :: #{integer() => {integer(), integer()}}.

%% Unique builder preserves the same cost and node tie-breaks beyond the packed capacity.
-type xao_uniq_sparse_costs() :: #{integer() => {integer(), integer()}}.

%% Proof-graph adjacency table mapping e-node IDs to incident edge records.
-type xao_adj_map() :: #{integer() => list(list())}.

%% Unique linear builder for proof-graph adjacency tables.
-type xao_uniq_adj_map() :: #{integer() => list(list())}.

%% BFS parent table mapping visited e-node IDs to (parent-nid . (fwd-p . edge)) records.
-type xao_bfs_par_map() :: #{integer() => {integer(), {boolean(), list()}}}.

%% Unique linear builder for BFS parent tables.
-type xao_uniq_bfs_par_map() :: #{integer() => {integer(), {boolean(), list()}}}.

%% Module export table mapping lowercased module names to exported shadow symbol sets.
-type xao_mod_exports() :: #{string() => xao_shadow_set()}.

%% CLI options map keyed by option name strings.
-type xao_opts_map() :: #{string() => any()}.

%% Hygienic Result short-circuiting binders for (cons t val) / (cons nil err).
% @macro
xao_let_ok(Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case (Body =:= nil orelse Body =:= []) of
                true -> nil;
                false ->
                    case al_null(al_cdr(Body)) of
                        true -> al_car(Body);
                        false -> ([progn] ++ Body)
                    end
            end;
        false ->
            B = al_car(Bnds),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], 'res#', ['let', [[al_car(B), [cdr, 'res#']]], (['xao-let-ok'] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Hygienic Result short-circuiting binder that invokes a custom error handler on failure.
% @macro
xao_let_ok_or(ErrFn, Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case (Body =:= nil orelse Body =:= []) of
                true -> nil;
                false ->
                    case al_null(al_cdr(Body)) of
                        true -> al_car(Body);
                        false -> ([progn] ++ Body)
                    end
            end;
        false ->
            B = al_car(Bnds),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], [ErrFn, [cdr, 'res#']], ['let', [[al_car(B), [cdr, 'res#']]], (['xao-let-ok-or'] ++ [ErrFn] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Checked fixnum binary constant-folding helper (single-eval, zero capture).
% @macro
xao_fold_fx_bin(Op, A, B) ->
    ['let', [['a#', A], ['b#', B]], ['if', ['and', ['xao-fixnum-fits', 'a#'], ['xao-fixnum-fits', 'b#']], ['xao-fold-fixnum-result', [Op, 'a#', 'b#']], [cons, nil, nil]]].

%% Concise law builder: quotes name, vars, lhs, rhs, fwd-pure, bwd-pure.
% @macro
xao_def_law(Name, IsBidi, Vars, Lhs, Rhs, Opts) ->
    Fp = al_list_head_or(Opts, nil),
    Bp = case ((is_list(Opts) andalso Opts =/= []) andalso al_pairp(al_cdr(Opts))) of
        true -> al_car(al_cdr(Opts));
        false -> nil
    end,
    Fr = case ((is_list(Opts) andalso Opts =/= []) andalso
        al_pairp(al_cdr(Opts)) andalso
        al_pairp(al_cdr(al_cdr(Opts)))) of
        true -> al_nth(2, Opts);
        false -> nil
    end,
    Br = case ((is_list(Opts) andalso Opts =/= []) andalso
        al_pairp(al_cdr(Opts)) andalso
        al_pairp(al_cdr(al_cdr(Opts))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Opts))))) of
        true -> al_nth(3, Opts);
        false -> nil
    end,
    ['xao-make-law-ex', [quote, Name], IsBidi, [quote, Vars], [quote, Lhs], [quote, Rhs], [quote, Fp], [quote, Bp], Fr, Br].

%% Eager self-test runner (runs every form without short-circuiting) + kept check.
% @macro
xao_all_pass(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> ['not', nil];
        false ->
            case al_null(al_cdr(Forms)) of
                true -> al_car(Forms);
                false -> ['let', [['ok#', al_car(Forms)], ['rest#', (['xao-all-pass'] ++ al_cdr(Forms))]], ['and', 'ok#', 'rest#']]
            end
    end.

%% Self-test helper asserting that an expression survives optimization unchanged.
% @macro
xao_st_kept(Name, Expr, Laws) ->
    ['let', [['e#', Expr]], ['xao-st-check-opt', Name, 'e#', 'e#', Laws]].

%% Discovered pure macro (via alien-fmt --discover-macros)
%% Check that a form is a proper list of an exact length.
% @macro
xao_list_len_eq(Xs, N) ->
    ['fx=', ['xao-proper-list-len', Xs], N].

%% Write text to stdout without duplicating a trailing newline.
% !caps: !io
% -spec xao_write_stdout(string()) -> any().
xao_write_stdout(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(S, -1) =:= 10) of
            true -> print(al_sub(S, 0, al_wrap((N - 1))));
            false -> print(S)
        end
    end.

%% Write text to stderr, falling back to stdout if /dev/stderr is absent.
% !caps: (!io !fs)
% -spec xao_write_stderr(string()) -> any().
xao_write_stderr(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (not al_null(sys_stat("/dev/stderr"))) of
            true -> case (al_at(S, -1) =:= 10) of
                true -> print_err(al_sub(S, 0, al_wrap((N - 1))));
                false -> print_err(S)
            end;
            false -> xao_write_stdout(S)
        end
    end.

%% Report a fatal xa_opt CLI error to stderr and return exit code 1.
% !caps: (!io !fs)
% -spec xao_err(string()) -> integer().
xao_err(Msg) ->
    xao_write_stderr(("xa_opt: error: " ++ Msg ++ "\n")),
    1.

%% Tail-recursively prepend reversed list elements onto a tail (proper list or dotted atom) without stack growth.
xao_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xao_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Concatenate two proper lists in O(n) via tail-recursive reverse-append.
% -spec xao_append_fast(list(A), list(A)) -> list(A).
xao_append_fast(Xs, Ys) ->
    xao_rev_append(lists:reverse(Xs), Ys).

%% Check that a value is a proper list whose every element satisfies a checked predicate.
% -spec xao_proper_list_all_p(any(), fun((any()) -> boolean())) -> boolean().
xao_proper_list_all_p(Xs, Pred) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(Pred(al_car(Xs)))) of
            true -> xao_proper_list_all_p(al_cdr(Xs), Pred);
            false -> nil
        end
    end.

%% Tail-recursive proper-list length counter returning -1 on dotted lists.
% -spec xao_proper_list_len_loop(any(), integer()) -> integer().
xao_proper_list_len_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xao_proper_list_len_loop(al_cdr(Xs), al_wrap((Acc + 1)));
            false -> -1
        end
    end.

%% Return the length of a proper list, or -1 if the value is improper/dotted.
% -spec xao_proper_list_len(any()) -> integer().
xao_proper_list_len(Xs) ->
    xao_proper_list_len_loop(Xs, 0).

%% Return true if a value is a non-nil symbol.
% -spec xao_non_nil_sym_p(any()) -> boolean().
xao_non_nil_sym_p(X) ->
    (is_atom(X) andalso (not (X =:= nil orelse X =:= []))).

%% Verify that every element of a proper list is a symbol (used for law variable lists).
% -spec xao_all_symbols_p(any()) -> boolean().
xao_all_symbols_p(Xs) ->
    xao_proper_list_all_p(Xs, symbolp).

%% Return true if a symbol is a valid effect parameter (!e, not a builtin cap, !pure, unique base, or containing '/').
% -spec xao_eparam_sym_p(any()) -> boolean().
xao_eparam_sym_p(X) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            begin
                Raw = al_str(X),
                case (al_len(Raw) > 1) of
                    true ->
                        case (al_at(Raw, 0) =:= 33) of
                            true ->
                                case (not al_truthy(xao_str_has_slash(Raw))) of
                                    true ->
                                        begin
                                            Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                                            ((not al_truthy(xao_cap_name_valid_p(Low))) andalso
                                                (not (Low =:= "pure")) andalso
                                                (not al_truthy(xao_type_fbip_base_p(Low))))
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Trait names name a Wave-T9C trait, never a builtin type, effect sigil or module-qualified symbol, so a constraint
%% naming one of those is malformed and must fail closed rather than silently type-check.
% -spec xao_trait_name_p(any()) -> boolean().
xao_trait_name_p(X) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            begin
                Low = string:lowercase(al_str(X)),
                ((al_len(Low) > 0) andalso
                    (not (al_at(Low, 0) =:= 33)) andalso
                    (not al_truthy(xao_str_has_slash(Low))) andalso
                    (not al_truthy(xao_reserved_type_alias_name_p(Low))))
            end;
        false -> nil
    end.

%% Validate every trait name in a constrained generic binder `(tyvar Trait1 Trait2 ...)`, rejecting
%% non-trait names and duplicate trait bounds on the same type variable.
% local
% -spec xao_trait_names_valid_loop(any(), any()) -> boolean().
xao_trait_names_valid_loop(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not al_truthy(xao_trait_name_p(al_car(Xs)))) of
                true -> nil;
                false -> Low = string:lowercase(al_str(al_car(Xs))),
                case maps:is_key(Low, Seen) of
                    true -> nil;
                    false -> xao_trait_names_valid_loop(al_cdr(Xs), al_put(Seen, Low, true))
                end
            end
        end
    end.

%% Recognize a Wave-T9C constrained generic binder `(tyvar Trait1 ...)` in a def header tail; empty or
%% 1-element lists, non-symbol members, builtin types in trait position, or duplicate trait bounds are rejected.
% -spec xao_fn_hdr_constraint_p(any()) -> boolean().
xao_fn_hdr_constraint_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(X)) of
                true ->
                    case al_pairp(al_cdr(X)) of
                        true ->
                            case al_truthy(xao_non_nil_sym_p(al_car(X))) of
                                true ->
                                    xao_trait_names_valid_loop(al_cdr(X), #{});
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Reduce a header-tail entry to the binder it introduces: the tyvar of a `(tyvar TraitName)` constraint, else itself.
xao_fn_hdr_param_binder(P) ->
    case (is_list(P) andalso P =/= []) of
        true -> al_car(P);
        false -> P
    end.

%% Validate generic type, constrained `(tyvar TraitName)`, and effect parameter symbols in a function header,
%% rejecting empty, duplicate, and invalid ! names.
% -spec xao_fn_hdr_params_valid_loop(any(), any()) -> boolean().
xao_fn_hdr_params_valid_loop(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> P0 = al_car(Xs),
            Cstr = (is_list(P0) andalso P0 =/= []),
            P = xao_fn_hdr_param_binder(P0),
            case ((al_truthy(Cstr) andalso (not al_truthy(xao_fn_hdr_constraint_p(P0)))) orelse
                (not al_truthy(xao_non_nil_sym_p(P)))) of
                true -> nil;
                false ->
                    Low = string:lowercase(al_str(P)),
                    case (al_len(Low) =:= 0) of
                        true -> nil;
                        false -> case (al_at(Low, 0) =:= 58) of
                            true -> nil;
                            false -> case al_truthy(xao_str_has_slash(Low)) of
                                true -> nil;
                                false -> case maps:is_key(Low, Seen) of
                                    true -> nil;
                                    false -> case (al_at(Low, 0) =:= 33) of
                                        true -> case ((not al_truthy(Cstr)) andalso al_truthy(xao_eparam_sym_p(P))) of
                                            true -> xao_fn_hdr_params_valid_loop(al_cdr(Xs), al_put(Seen, Low, true));
                                            false -> nil
                                        end;
                                        false -> case al_truthy(xao_reserved_type_alias_name_p(Low)) of
                                            true -> nil;
                                            false -> xao_fn_hdr_params_valid_loop(al_cdr(Xs), al_put(Seen, Low, true))
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Tail-recursively extract either value type params (want-eff=nil) or effect params (want-eff=t) from a header tail,
%% reporting a constrained `(tyvar TraitName)` binder as the plain value type param `tyvar`.
% -spec xao_fn_hdr_filter_params_loop(any(), boolean(), any()) -> any().
xao_fn_hdr_filter_params_loop(Xs, WantEff, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P0 = al_car(Xs),
            IsEff = case (not (is_list(P0) andalso P0 =/= [])) of true -> xao_sym_bang_p(P0); false -> nil end,
            xao_fn_hdr_filter_params_loop(
                al_cdr(Xs),
                WantEff,
                case (IsEff =:= WantEff) of
                    true -> al_cons(xao_fn_hdr_param_binder(P0), Acc);
                    false -> Acc
                end
            )
    end.

%% Validate a def/def-/defun/defun-local header: a non-empty symbol or (name p1 ...) of unique type, constrained
%% `(tyvar TraitName)`, and effect params, optionally followed by a non-empty Wave-T15 `:where` constraint tail.
xao_fn_hdr_valid_p(Hdr) ->
    case (al_truthy(xao_non_nil_sym_p(Hdr)) andalso (al_len(al_str(Hdr)) > 0)) of
        true -> true;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xao_proper_list_p(Hdr)) andalso
            al_truthy(xao_non_nil_sym_p(al_car(Hdr))) andalso
            (al_len(al_str(al_car(Hdr))) > 0) andalso
            al_pairp(al_cdr(Hdr)) andalso
            al_pairp(xao_t15_hdr_pre(al_cdr(Hdr))) andalso
            al_truthy(xao_fn_hdr_params_valid_loop(xao_t15_hdr_pre(al_cdr(Hdr)), #{})) andalso
            al_truthy(xao_t15_hdr_where_ok_p(al_cdr(Hdr)))) of
            true -> true;
            false -> nil
        end
    end.

%% Extract the function name symbol from a plain or parameterized (name p1 ...) function header, or nil if invalid.
xao_fn_hdr_name(Hdr) ->
    case al_truthy(xao_fn_hdr_valid_p(Hdr)) of
        true ->
            case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_car(Hdr);
                false -> Hdr
            end;
        false -> nil
    end.

%% Extract value type parameters (excluding !e effect params, constrained binders reduced to their tyvar) from a
%% parameterized function header, or nil.
xao_fn_hdr_tparams(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xao_fn_hdr_valid_p(Hdr))) of
        true -> xao_fn_hdr_filter_params_loop(xao_t15_hdr_pre(al_cdr(Hdr)), nil, nil);
        false -> nil
    end.

%% Extract !e effect parameters from a parameterized function header, or nil.
xao_fn_hdr_eparams(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xao_fn_hdr_valid_p(Hdr))) of
        true -> xao_fn_hdr_filter_params_loop(xao_t15_hdr_pre(al_cdr(Hdr)), true, nil);
        false -> nil
    end.

%% Prepend an element onto a list only if not already present (preserving membership uniqueness).
% -spec xao_add_uniq_elem(A, list(A)) -> list(A).
xao_add_uniq_elem(X, Xs) ->
    case al_truthy(member(X, Xs)) of
        true -> Xs;
        false -> al_cons(X, Xs)
    end.

%% Prepend a symbol onto a list only if not already present.
% -spec xao_add_uniq_sym(atom(), xao_sym_list()) -> xao_sym_list().
xao_add_uniq_sym(S, Xs) ->
    xao_add_uniq_elem(S, Xs).

%% Check whether an integer falls within Alien's signed 61-bit tagged fixnum range.
xao_fixnum_fits(N) ->
    (is_number(N) andalso (N >= -1152921504606846976) andalso (N =< 1152921504606846975)).

%% Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
% !caps: !io
xao_ms_since(T0) ->
    Dt = (sys_time_ns() - T0),
    case (Dt < 0) of
        true -> 0;
        false -> al_div(Dt, 1000000)
    end.

%% Format a nanosecond duration as milliseconds with one decimal place.
xao_format_ms(DtNs) ->
    SafeDt = case (DtNs < 0) of
        true -> 0;
        false -> DtNs
    end,
    Tenths = al_div((SafeDt + 50000), 100000),
    Whole = al_div(Tenths, 10),
    Frac = al_mod(Tenths, 10),
    (al_str(Whole) ++ "." ++ al_str(Frac)).

%% Accumulate an unsigned decimal integer in signed 61-bit fixnum range, returning nil on invalid bytes or overflow.
xao_parse_uint_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    D = al_wrap((C - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> nil;
                        false -> xao_parse_uint_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end;
                false -> nil
            end
    end.

%% Parse a non-empty unsigned decimal string for CLI integer flags (--iters, --node-cap).
xao_parse_uint(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> xao_parse_uint_loop(S, 0, N, 0)
    end.

%% Find the index of the final '/' byte in a path string, or -1 if none.
xao_last_slash(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 47) of
            true -> I;
            false -> xao_last_slash(S, al_wrap((I - 1)))
        end
    end.

%% Return the parent directory of a file path (used to locate sibling imported modules).
xao_dirname(Path) ->
    N = al_len(Path),
    Idx = xao_last_slash(Path, al_wrap((N - 1))),
    case (Idx < 0) of
        true -> ".";
        false -> case (Idx =:= 0) of
            true -> "/";
            false -> al_sub(Path, 0, Idx)
        end
    end.

%% Join a directory path and filename with a single slash separator.
xao_path_join(Dir, Name) ->
    N = al_len(Dir),
    case (N =:= 0) of
        true -> Name;
        false -> case (al_at(Dir, -1) =:= 47) of
            true -> (Dir ++ Name);
            false -> (Dir ++ "/" ++ Name)
        end
    end.

%% Return true if path exists and is not a directory according to sys-stat.
% !caps: !fs-ro
xao_regular_file_p(Path) ->
    St = sys_stat(Path),
    ((not (St =:= nil orelse St =:= [])) andalso (not al_truthy(al_nth(3, St)))).

%% Stat a path safely under xa-try, returning #(ok stat) on success or #(err msg) on I/O errors (EACCES/ELOOP).
% !caps: (!fs-ro !try)
% -spec xao_try_stat(string()) -> any().
xao_try_stat(Path) ->
    al_try(fun() -> sys_stat(Path) end).

%% Probe whether path is an existing regular file, returning t, nil, or 'err on a stat I/O failure.
% !caps: (!fs-ro !try)
% -spec xao_mod_file_probe(string()) -> any().
xao_mod_file_probe(Path) ->
    R = xao_try_stat(Path),
    case (not (al_at(R, 0) =:= ok)) of
        true -> err;
        false ->
            St = al_at(R, 1),
            ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 32768))
    end.

%% Return true if path exists and is a regular file (S_IFREG) according to sys-stat.
% !caps: (!fs-ro !try)
% -spec xao_mod_file_p(string()) -> boolean().
xao_mod_file_p(Path) ->
    (xao_mod_file_probe(Path) =:= true).

%% Return true if path exists and is a directory according to sys-stat, failing closed on stat I/O errors.
% !caps: (!fs-ro !try)
% -spec xao_dir_p(string()) -> boolean().
xao_dir_p(Path) ->
    R = xao_try_stat(Path),
    case (not (al_at(R, 0) =:= ok)) of
        true -> nil;
        false ->
            St = al_at(R, 1),
            ((not (St =:= nil orelse St =:= [])) andalso (not al_null(al_nth(3, St))))
    end.

%% Byte-scan loop checking for ASCII control bytes (< 32 or 127) in CLI paths.
% -spec xao_has_bad_path_ctrl_loop(string(), integer(), integer()) -> boolean().
xao_has_bad_path_ctrl_loop(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case ((C < 32) orelse (C =:= 127)) of
                true -> true;
                false -> xao_has_bad_path_ctrl_loop(S, al_wrap((I + 1)), N)
            end
    end.

%% Return true if a CLI path contains ASCII control bytes.
% -spec xao_has_bad_path_ctrl_p(string()) -> boolean().
xao_has_bad_path_ctrl_p(S) ->
    xao_has_bad_path_ctrl_loop(S, 0, al_len(S)).

%% Validate every --lib-dir entry is non-empty, control-char-free, and an existing directory; return nil or an error message.
% !caps: (!fs-ro !try)
% -spec xao_validate_lib_dirs(xao_str_list()) -> any().
xao_validate_lib_dirs(Dirs) ->
    case (Dirs =:= nil orelse Dirs =:= []) of
        true -> nil;
        false ->
            Ld = al_car(Dirs),
            case ((al_len(Ld) =:= 0) orelse al_truthy(xao_has_bad_path_ctrl_p(Ld))) of
                true -> ("--lib-dir is invalid: " ++ Ld);
                false -> case (not al_truthy(xao_dir_p(Ld))) of
                    true -> ("--lib-dir is not an existing directory: " ++ Ld);
                    false -> xao_validate_lib_dirs(al_cdr(Dirs))
                end
            end
    end.

%% Return true if path is a regular file with at least one execute permission bit set.
% !caps: !fs-ro
xao_executable_p(Path) ->
    St = sys_stat(Path),
    ((not (St =:= nil orelse St =:= [])) andalso
        (not al_truthy(al_nth(3, St))) andalso
        (not ((al_nth(2, St) band 73) =:= 0))).

%% Push vector elements in reverse index order onto an explicit traversal stack.
% -spec xao_push_vec_elems(list(A), integer(), list(A)) -> list(A).
xao_push_vec_elems(V, Idx, Stk) ->
    case (Idx < 0) of
        true -> Stk;
        false -> xao_push_vec_elems(V, al_wrap((Idx - 1)), al_cons(al_at(V, Idx), Stk))
    end.

%% Count atom children directly and queue only nested lists, treating a dotted tail as another atom.
% -spec xao_ast_size_spine(any(), any(), integer()) -> integer().
xao_ast_size_spine(Xs, Stk, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xao_ast_size_loop(Stk, Acc);
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> xao_ast_size_loop(Stk, al_wrap((Acc + 1)));
            false -> E = al_car(Xs),
            case ((is_list(E) andalso E =/= []) andalso (not (al_car(E) =:= quote))) of
                true -> xao_ast_size_spine(al_cdr(Xs), al_cons(E, Stk), Acc);
                false -> xao_ast_size_spine(al_cdr(Xs), Stk, al_wrap((Acc + 1)))
            end
        end
    end.

%% Count queued, unquoted lists without allocating worklist cells for their atoms.
% -spec xao_ast_size_loop(any(), integer()) -> integer().
xao_ast_size_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> xao_ast_size_spine(al_car(Stk), al_cdr(Stk), Acc)
    end.

%% Compute the AST node count of a single expression for cost and stats reporting.
% -spec xao_ast_size(any()) -> integer().
xao_ast_size(Expr) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso (not (al_car(Expr) =:= quote))) of
        true -> xao_ast_size_spine(Expr, nil, 0);
        false -> 1
    end.

%% Sum AST node counts across a list of top-level forms.
xao_prog_ast_size_loop(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> xao_prog_ast_size_loop(al_cdr(Forms), al_wrap((Acc + xao_ast_size(al_car(Forms)))))
    end.

%% Compute total AST node count across an entire program for --stats.
xao_prog_ast_size(Forms) ->
    xao_prog_ast_size_loop(Forms, 0).

%% f64 literals. The e-graph hash-conses leaves with `equal`, which identifies 0.0 with -0.0 (and never matches NaN), so
%% a raw f64 atom would let two different literals share one e-class. Literals are therefore carried through the
%% optimizer as the pure private call (%f64 "<canonical text>") -- distinct text, distinct leaf -- and turned back into
%% f64 atoms by xao-fl-dec before anything is printed. No built-in law rewrites an f64 expression: every arithmetic law
%% demands a proven fixnum/integer operand, and the folder only folds integer literals.
xao_fl_enc(S) ->
    ['%f64', al_str(al_f64(S))].

%% Recognize the internal (%f64 "<text>") wrapper used to keep float leaves distinct in the e-graph.
xao_fl_form_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (al_car(X) =:= '%f64') andalso
        al_pairp(al_cdr(X)) andalso
        is_list(al_car(al_cdr(X))) andalso
        al_null(al_cdr(al_cdr(X)))).

%% The encoding must be unforgeable: user symbols whose name starts with "%f64" are escaped by inserting a "~" after that
%% prefix ("%f64" -> "%f64~", "%f64~" -> "%f64~~", "%f64x" -> "%f64~x"), so the bare symbol %f64 (and the print-time
%% sentinels %f64pinf / %f64ninf) can only ever come from the encoder itself. Escaping is injective and undone on decode.
xao_f64_pfx_p(N, K) ->
    (is_list(N) andalso
        (al_len(N) >= K) andalso
        (al_at(N, 0) =:= 37) andalso
        (al_at(N, 1) =:= 102) andalso
        (al_at(N, 2) =:= 54) andalso
        (al_at(N, 3) =:= 52) andalso
        ((K =:= 4) orelse (al_at(N, 4) =:= 126))).

%% Fast byte-scan helper looking for any `%f64` substring starting at `i` via `bytes-find-byte` on `'%'`.
xao_str_has_f64_pfx_loop(S, I, N) ->
    case (al_wrap((I + 4)) > N) of
        true -> nil;
        false ->
            Hit = bytes_find_byte(S, I, 37),
            case ((Hit < 0) orelse (al_wrap((Hit + 4)) > N)) of
                true -> nil;
                false -> case ((al_at(S, al_wrap((Hit + 1))) =:= 102) andalso
                    (al_at(S, al_wrap((Hit + 2))) =:= 54) andalso
                    (al_at(S, al_wrap((Hit + 3))) =:= 52)) of
                    true -> true;
                    false -> xao_str_has_f64_pfx_loop(S, al_wrap((Hit + 1)), N)
                end
            end
    end.

%% Quick pre-check for whether serialized text contains `%f64` so the print-mode float fixup pass can be skipped when absent.
xao_str_has_f64_pfx_p(S) ->
    xao_str_has_f64_pfx_loop(S, 0, al_len(S)).

%% Escape user symbols starting with "%f64" by inserting '~' so the internal float wrapper is unforgeable.
xao_esc_sym(X) ->
    N = al_str(X),
    case al_truthy(xao_f64_pfx_p(N, 4)) of
        true -> al_sym(("%f64~" ++ al_sub(N, 4, al_len(N))));
        false -> X
    end.

%% Undo the "%f64~" escape on user symbols when decoding ASTs back to external form.
xao_unesc_sym(X) ->
    N = al_str(X),
    case al_truthy(xao_f64_pfx_p(N, 5)) of
        true -> al_sym(("%f64" ++ al_sub(N, 5, al_len(N))));
        false -> X
    end.

%% Decoders. mode 1 ("compare"): real f64 atoms (inf included), symbols unescaped -- equals the compiler reader's output.
%% mode 0 ("print"): +-inf become the symbols %f64pinf / %f64ninf and escaped symbols stay escaped; xao-format-out then
%% prints and rewrites those tokens to the literals 1e999 / -1e999 (format-program would print a bare, unreadable inf).
xao_fl_lit(Text, Mode) ->
    case ((Mode =:= 0) andalso (Text =:= "inf")) of
        true -> '%f64pinf';
        false -> case ((Mode =:= 0) andalso (Text =:= "-inf")) of
            true -> '%f64ninf';
            false -> al_f64(Text)
        end
    end.

%% Check whether any element of a vector AST node requires float-wrapper decoding or `%f64~` symbol unescaping.
xao_needs_dec_vec_p(V, I, Mode) ->
    case (I < 0) of
        true -> nil;
        false -> case al_truthy(xao_needs_dec_loop([al_at(V, I)], Mode)) of
            true -> true;
            false -> xao_needs_dec_vec_p(V, al_wrap((I - 1)), Mode)
        end
    end.

%% Worklist scan checking whether an AST contains any `%f64` float wrapper (or escaped `%f64~` symbol in compare mode) so unchanged trees avoid rebuilding.
xao_needs_dec_loop(Stk, Mode) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xao_fl_form_p(X)) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xao_needs_dec_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Mode);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> case al_truthy(xao_needs_dec_vec_p(X, al_wrap((al_len(X) - 1)), Mode)) of
                            true -> true;
                            false -> xao_needs_dec_loop(Rem, Mode)
                        end;
                        false -> case ((Mode =:= 1) andalso is_atom(X) andalso al_truthy(xao_f64_pfx_p(al_str(X), 5))) of
                            true -> true;
                            false -> xao_needs_dec_loop(Rem, Mode)
                        end
                    end
                end
            end
    end.

%% Self-tail-recursive O(1)-stack float-wrapper decoder over explicit list/vector continuation frames.
%% Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
% local
% -spec xao_fl_dec_work(boolean(), any(), list(list()), integer()) -> any().
xao_fl_dec_work(RetP, Val, Stk, Mode) ->
    case al_truthy(RetP) of
        true -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Val;
            false ->
                Fr = al_car(Stk),
                Rest = al_cdr(Stk),
                K = al_at(Fr, 0),
                case (K =:= 0) of
                    true -> Tail = al_at(Fr, 1),
                    Acc = al_cons(Val, al_at(Fr, 2)),
                    case al_truthy(xao_fl_form_p(Tail)) of
                        true -> xao_fl_dec_work(true, xao_rev_append(Acc, xao_fl_lit(al_car(al_cdr(Tail)), Mode)), Rest, Mode);
                        false -> case (is_list(Tail) andalso Tail =/= []) of
                            true -> xao_fl_dec_work(nil, al_car(Tail), al_cons(al_vec([0, al_cdr(Tail), Acc]), Rest), Mode);
                            false -> case (Tail =:= nil orelse Tail =:= []) of
                                true -> xao_fl_dec_work(true, lists:reverse(Acc), Rest, Mode);
                                false -> xao_fl_dec_work(nil, Tail, al_cons(al_vec([1, Acc]), Rest), Mode)
                            end
                        end
                    end;
                    false -> case (K =:= 1) of
                        true -> xao_fl_dec_work(true, xao_rev_append(al_at(Fr, 1), Val), Rest, Mode);
                        false -> V = al_at(Fr, 1),
                        I = al_at(Fr, 2),
                        Acc_1 = al_cons(Val, al_at(Fr, 3)),
                        case (I < 0) of
                            true -> xao_fl_dec_work(true, al_apply(vec, Acc_1), Rest, Mode);
                            false -> xao_fl_dec_work(nil, al_at(V, I), al_cons(al_vec([2, V, al_wrap((I - 1)), Acc_1]), Rest), Mode)
                        end
                    end
                end
        end;
        false -> case al_truthy(xao_fl_form_p(Val)) of
            true -> xao_fl_dec_work(true, xao_fl_lit(al_car(al_cdr(Val)), Mode), Stk, Mode);
            false -> case (is_list(Val) andalso Val =/= []) of
                true -> xao_fl_dec_work(nil, al_car(Val), al_cons(al_vec([0, al_cdr(Val), nil]), Stk), Mode);
                false -> case (is_tuple(Val) andalso element(1, Val) =:= al_vec) of
                    true -> N = al_len(Val),
                    case (N =:= 0) of
                        true -> xao_fl_dec_work(true, Val, Stk, Mode);
                        false ->
                            xao_fl_dec_work(
                                nil,
                                al_at(Val, al_wrap((N - 1))),
                                al_cons(al_vec([2, Val, al_wrap((N - 2)), nil]), Stk),
                                Mode
                            )
                    end;
                    false -> case ((Mode =:= 1) andalso is_atom(Val)) of
                        true -> xao_fl_dec_work(true, xao_unesc_sym(Val), Stk, Mode);
                        false -> xao_fl_dec_work(true, Val, Stk, Mode)
                    end
                end
            end
        end
    end.

%% Decode `(%f64 <text>)` wrappers back into `f64` literals (or print sentinels) and unescape `%f64~` symbols in O(1) stack.
xao_fl_dec_m_core(X, Mode) ->
    xao_fl_dec_work(nil, X, nil, Mode).

%% Recursively decode internal float wrappers and symbol escapes in compare (1) or print (0) mode.
xao_fl_dec_m(X, Mode) ->
    case al_truthy(xao_needs_dec_loop([X], Mode)) of
        true -> xao_fl_dec_m_core(X, Mode);
        false -> X
    end.

%% Decode an optimizer AST back into compiler-equivalent S-expressions with real f64 atoms.
xao_fl_dec(X) ->
    xao_fl_dec_m(X, 1).

%% ---- print-back: format-program on the print-mode tree, then a string/|sym|-aware token rewrite ----
%% Return true if a byte delimits S-expression atoms during print-back token fixup.
xao_tok_delim_p(C) ->
    ((C =:= 32) orelse
        (C =:= 9) orelse
        (C =:= 10) orelse
        (C =:= 13) orelse
        (C =:= 40) orelse
        (C =:= 41) orelse
        (C =:= 59) orelse
        (C =:= 34) orelse
        (C =:= 39) orelse
        (C =:= 44) orelse
        (C =:= 96)).

%% Advance past a line comment up to the terminating newline or end of text.
% -spec xao_skip_comment(string(), integer(), integer()) -> integer().
xao_skip_comment(S, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case (al_at(S, I) =:= 10) of
            true -> I;
            false -> xao_skip_comment(S, al_wrap((I + 1)), N)
        end
    end.

%% Scan forward to the next delimiter byte to isolate one printed atom token.
xao_tok_end(S, I, N) ->
    case ((I < N) andalso (not al_truthy(xao_tok_delim_p(al_at(S, I))))) of
        true -> xao_tok_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Scan past a double-quoted string literal (honoring backslash escapes) during print-back fixup.
xao_str_end(S, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case (al_at(S, I) =:= 92) of
            true -> xao_str_end(S, al_wrap((I + 2)), N);
            false -> case (al_at(S, I) =:= 34) of
                true -> al_wrap((I + 1));
                false -> xao_str_end(S, al_wrap((I + 1)), N)
            end
        end
    end.

%% Scan past a |...| bar-quoted symbol (honoring backslash escapes), returning -1 if unterminated.
xao_bar_end(S, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(S, I) =:= 92) of
            true -> xao_bar_end(S, al_wrap((I + 2)), N);
            false -> case (al_at(S, I) =:= 124) of
                true -> al_wrap((I + 1));
                false -> xao_bar_end(S, al_wrap((I + 1)), N)
            end
        end
    end.

%% Rewrite print-mode inf sentinels to readable 1e999/-1e999 literals and unescape %f64~ atoms.
xao_rewrite_atom(Tok) ->
    case (Tok =:= "%f64pinf") of
        true -> "1e999";
        false -> case (Tok =:= "%f64ninf") of
            true -> "-1e999";
            false -> case al_truthy(xao_f64_pfx_p(Tok, 5)) of
                true -> ("%f64" ++ al_sub(Tok, 5, al_len(Tok)));
                false -> Tok
            end
        end
    end.

%% Append the pending unmodified source slice followed by a rewritten token into the string-builder accumulator.
xao_fixup_flush(S, Start, End, Repl, Acc) ->
    Acc1 = case (End > Start) of
        true -> al_cons(al_sub(S, Start, End), Acc);
        false -> Acc
    end,
    al_cons(Repl, Acc1).

%% String- and |sym|-aware post-pass rewriting print-mode float sentinels without altering literal text.
xao_fixup_loop(S, I, N, Start, Acc) ->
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
            case (C =:= 34) of
                true -> xao_fixup_loop(S, xao_str_end(S, al_wrap((I + 1)), N), N, Start, Acc);
                false -> case (C =:= 59) of
                    true -> xao_fixup_loop(S, xao_skip_comment(S, al_wrap((I + 1)), N), N, Start, Acc);
                    false -> case (C =:= 124) of
                        true -> E = xao_bar_end(S, al_wrap((I + 1)), N),
                        case (E < 0) of
                            true -> xao_fixup_loop(S, N, N, Start, Acc);
                            false -> case ((al_wrap((E - I)) >= 7) andalso
                                (al_at(S, al_wrap((I + 1))) =:= 37) andalso
                                (al_at(S, al_wrap((I + 2))) =:= 102) andalso
                                (al_at(S, al_wrap((I + 3))) =:= 54) andalso
                                (al_at(S, al_wrap((I + 4))) =:= 52) andalso
                                (al_at(S, al_wrap((I + 5))) =:= 126)) of
                                true -> Repl = ("|%f64" ++ al_sub(S, al_wrap((I + 6)), al_wrap((E - 1))) ++ "|"),
                                xao_fixup_loop(S, E, N, E, xao_fixup_flush(S, Start, I, Repl, Acc));
                                false -> xao_fixup_loop(S, E, N, Start, Acc)
                            end
                        end;
                        false -> case al_truthy(xao_tok_delim_p(C)) of
                            true -> xao_fixup_loop(S, al_wrap((I + 1)), N, Start, Acc);
                            false -> case (C =:= 37) of
                                true -> E_1 = xao_tok_end(S, I, N),
                                Tok = al_sub(S, I, E_1),
                                Rtok = xao_rewrite_atom(Tok),
                                case (Rtok =:= Tok) of
                                    true -> xao_fixup_loop(S, E_1, N, Start, Acc);
                                    false -> xao_fixup_loop(S, E_1, N, E_1, xao_fixup_flush(S, Start, I, Rtok, Acc))
                                end;
                                false -> xao_fixup_loop(S, xao_tok_end(S, I, N), N, Start, Acc)
                            end
                        end
                    end
                end
            end
    end.

%% Render optimized AST forms to readable Alien source with exact f64 and escaped-symbol round-tripping.
xao_format_out(Forms) ->
    Txt = format_program(xao_fl_dec_m(Forms, 0)),
    case al_truthy(xao_str_has_f64_pfx_p(Txt)) of
        true -> xao_fixup_loop(Txt, 0, al_len(Txt), 0, nil);
        false -> Txt
    end.

%% Reader: the compiler's own builtin parse-lisp (authoritative: |...| symbols, strings, comments, #( ), quotes, dots and
%% f64 literals all tokenize exactly as the compiler does). f64 atoms are then carried as (%f64 "text") leaves (see above).
xao_needs_enc_vec_p(V, I, CheckSym) ->
    case (I < 0) of
        true -> nil;
        false -> case al_truthy(xao_needs_enc_loop([al_at(V, I)], CheckSym)) of
            true -> true;
            false -> xao_needs_enc_vec_p(V, al_wrap((I - 1)), CheckSym)
        end
    end.

%% Worklist scan checking whether an AST contains any `f64` value (or `%f64`-prefixed symbol when `check-sym` is set) so float-free trees skip encoding.
xao_needs_enc_loop(Stk, CheckSym) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xao_needs_enc_loop([al_car(X) | al_cons(al_cdr(X), Rem)], CheckSym);
                false -> case is_float(X) of
                    true -> true;
                    false -> case (al_truthy(CheckSym) andalso is_atom(X)) of
                        true -> case al_truthy(xao_f64_pfx_p(al_str(X), 4)) of
                            true -> true;
                            false -> xao_needs_enc_loop(Rem, CheckSym)
                        end;
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> case al_truthy(xao_needs_enc_vec_p(X, al_wrap((al_len(X) - 1)), CheckSym)) of
                                true -> true;
                                false -> xao_needs_enc_loop(Rem, CheckSym)
                            end;
                            false -> xao_needs_enc_loop(Rem, CheckSym)
                        end
                    end
                end
            end
    end.

%% Self-tail-recursive O(1)-stack float-wrapper encoder over explicit list/vector continuation frames.
%% Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
% local
% -spec xao_enc_work(boolean(), any(), list(list())) -> any().
xao_enc_work(RetP, Val, Stk) ->
    case al_truthy(RetP) of
        true -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Val;
            false ->
                Fr = al_car(Stk),
                Rest = al_cdr(Stk),
                K = al_at(Fr, 0),
                case (K =:= 0) of
                    true -> Tail = al_at(Fr, 1),
                    Acc = al_cons(Val, al_at(Fr, 2)),
                    case (is_list(Tail) andalso Tail =/= []) of
                        true -> xao_enc_work(nil, al_car(Tail), al_cons(al_vec([0, al_cdr(Tail), Acc]), Rest));
                        false -> case (Tail =:= nil orelse Tail =:= []) of
                            true -> xao_enc_work(true, lists:reverse(Acc), Rest);
                            false -> case is_float(Tail) of
                                true -> xao_enc_work(true, xao_rev_append(Acc, xao_fl_enc(Tail)), Rest);
                                false -> xao_enc_work(nil, Tail, al_cons(al_vec([1, Acc]), Rest))
                            end
                        end
                    end;
                    false -> case (K =:= 1) of
                        true -> xao_enc_work(true, xao_rev_append(al_at(Fr, 1), Val), Rest);
                        false -> V = al_at(Fr, 1),
                        I = al_at(Fr, 2),
                        Acc_1 = al_cons(Val, al_at(Fr, 3)),
                        case (I < 0) of
                            true -> xao_enc_work(true, al_apply(vec, Acc_1), Rest);
                            false -> xao_enc_work(nil, al_at(V, I), al_cons(al_vec([2, V, al_wrap((I - 1)), Acc_1]), Rest))
                        end
                    end
                end
        end;
        false -> case (is_list(Val) andalso Val =/= []) of
            true -> xao_enc_work(nil, al_car(Val), al_cons(al_vec([0, al_cdr(Val), nil]), Stk));
            false -> case (is_tuple(Val) andalso element(1, Val) =:= al_vec) of
                true -> N = al_len(Val),
                case (N =:= 0) of
                    true -> xao_enc_work(true, Val, Stk);
                    false ->
                        xao_enc_work(
                            nil,
                            al_at(Val, al_wrap((N - 1))),
                            al_cons(al_vec([2, Val, al_wrap((N - 2)), nil]), Stk)
                        )
                end;
                false -> case is_float(Val) of
                    true -> xao_enc_work(true, ['%f64', al_str(Val)], Stk);
                    false -> case is_atom(Val) of
                        true -> xao_enc_work(true, xao_esc_sym(Val), Stk);
                        false -> xao_enc_work(true, Val, Stk)
                    end
                end
            end
        end
    end.

%% Wrap `f64` literals as `(%f64 <text>)` and escape `%f64`-prefixed user symbols in O(1) call stack.
xao_enc_core(X) ->
    xao_enc_work(nil, X, nil).

%% Encode an AST for e-graph rewriting only when a fast pre-scan finds floats or (if `check-sym`) `%f64`-prefixed symbols.
xao_enc_with_hint(X, CheckSym) ->
    case al_truthy(xao_needs_enc_loop([X], CheckSym)) of
        true -> xao_enc_core(X);
        false -> X
    end.

%% Unquoted dotted code (a . b) is not a program the optimizer can walk: return the first offending form, else nil.
xao_proper_list_p(L) ->
    case (L =:= nil orelse L =:= []) of
        true -> true;
        false -> case (is_list(L) andalso L =/= []) of
            true -> xao_proper_list_p(al_cdr(L));
            false -> nil
        end
    end.

%% Push the elements of a list onto the improper-check worklist as (form . qq-depth) items.
% -spec xao_improper_push(any(), integer(), any()) -> any().
xao_improper_push(Xs, D, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xao_improper_push(al_cdr(Xs), D, al_cons(al_cons(al_car(Xs), D), Stk));
        false -> Stk
    end.

%% Push the elements of a vector (quasiquote templates evaluate unquotes inside #(...)) at qq depth d.
% -spec xao_improper_push_vec(any(), integer(), integer(), any()) -> any().
xao_improper_push_vec(V, I, D, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xao_improper_push_vec(V, al_wrap((I - 1)), D, al_cons(al_cons(al_at(V, I), D), Stk))
    end.

%% True when a code list spine is proper and does not end in an encoded dotted float tail (the reader's (a . 1.5)).
% -spec xao_code_spine_ok_p(any()) -> boolean().
xao_code_spine_ok_p(L) ->
    case (L =:= nil orelse L =:= []) of
        true -> true;
        false -> case (not (is_list(L) andalso L =/= [])) of
            true -> nil;
            false -> case al_truthy(xao_fl_form_p(L)) of
                true -> nil;
                false -> xao_code_spine_ok_p(al_cdr(L))
            end
        end
    end.

%% Accept a defmacro parameter list that is proper or ends in a dotted rest symbol `(a . rest)`, as the compiler does
%% (an encoded dotted float tail `(a . 1.5)` is not a rest symbol).
xao_macro_params_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xao_fl_form_p(Ps)) of
            true -> nil;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> xao_macro_params_ok_p(al_cdr(Ps));
                false -> (is_atom(Ps) andalso (not (Ps =:= true)))
            end
        end
    end.

%% Push case/match/recv-match clauses as code while skipping their data slots (case keys, match patterns); a
%% recv-match `((:after ms) ...)` head is code. Returns the new worklist, or (nil . clause) for a malformed clause.
% -spec xao_improper_push_clauses(any(), atom(), any()) -> any().
xao_improper_push_clauses(Cls, Kind, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_cons(true, Stk);
        false -> case (not al_pairp(al_car(Cls))) of
            true -> xao_improper_push_clauses(al_cdr(Cls), Kind, Stk);
            false -> Cl = al_car(Cls),
            AfterP = ((Kind =:= 'recv-match') andalso
                al_pairp(al_car(Cl)) andalso
                is_atom(al_car(al_car(Cl))) andalso
                (string:lowercase(al_str(al_car(al_car(Cl)))) =:= ":after")),
            case (not al_truthy(xao_code_spine_ok_p(Cl))) of
                true -> al_cons(nil, Cl);
                false ->
                    S0 = case ((Kind =:= match) orelse ((Kind =:= 'recv-match') andalso (not al_truthy(AfterP)))) of
                        true -> xao_t18_improper_push_pat(al_car(Cl), Stk);
                        false -> Stk
                    end,
                    xao_improper_push_clauses(
                        al_cdr(Cls),
                        Kind,
                        xao_improper_push(
                            case al_truthy(AfterP) of
                                true -> Cl;
                                false -> al_cdr(Cl)
                            end,
                            0,
                            S0
                        )
                    )
            end
        end
    end.

%% Check one quasiquote template node at depth d >= 1: dotted data is fine, (unquote x) at depth 1 is code again.
% -spec xao_improper_qq(any(), integer(), any(), any()) -> any().
xao_improper_qq(X, D, Rest, Macros) ->
    Hd = al_car(X),
    case (Hd =:= quasiquote) of
        true -> case al_truthy(xao_code_spine_ok_p(al_cdr(X))) of
            true -> xao_improper_loop(xao_improper_push(al_cdr(X), al_wrap((D + 1)), Rest), Macros);
            false -> X
        end;
        false -> case ((Hd =:= unquote) orelse (Hd =:= 'unquote-splicing')) of
            true -> case al_truthy(xao_code_spine_ok_p(al_cdr(X))) of
                true -> xao_improper_loop(xao_improper_push(al_cdr(X), al_wrap((D - 1)), Rest), Macros);
                false -> X
            end;
            false -> xao_improper_loop([al_cons(al_car(X), D) | al_cons(al_cons(al_cdr(X), D), Rest)], Macros)
        end
    end.

%% Iterative worklist of (form . qq-depth) items: depth 0 is code where dotted lists are rejected, depth > 0 is
%% quasiquote template data (dotted allowed). Data slots are skipped: quote, case keys, match patterns, defmacro rest
%% params and the arguments of calls headed by a name in `macros`.
% -spec xao_improper_loop(any(), any()) -> any().
xao_improper_loop(Stack, Macros) ->
    case (Stack =:= nil orelse Stack =:= []) of
        true -> nil;
        false ->
            It = al_car(Stack),
            X = al_car(It),
            D = al_cdr(It),
            Rest = al_cdr(Stack),
            case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> xao_improper_loop(
                    case (D > 0) of
                        true -> xao_improper_push_vec(X, al_wrap((al_len(X) - 1)), D, Rest);
                        false -> Rest
                    end,
                    Macros
                );
                false -> case (not (is_list(X) andalso X =/= [])) of
                    true -> xao_improper_loop(Rest, Macros);
                    false -> case al_truthy(xao_fl_form_p(X)) of
                        true -> xao_improper_loop(Rest, Macros);
                        false -> case (D > 0) of
                            true -> xao_improper_qq(X, D, Rest, Macros);
                            false -> case (al_car(X) =:= quote) of
                                true -> case al_truthy(xao_code_spine_ok_p(al_cdr(X))) of
                                    true -> xao_improper_loop(Rest, Macros);
                                    false -> X
                                end;
                                false -> case (al_car(X) =:= quasiquote) of
                                    true -> xao_improper_qq(X, 0, Rest, Macros);
                                    false -> case ((al_car(X) =:= defmacro) andalso
                                        al_truthy(xao_code_spine_ok_p(X)) andalso
                                        al_pairp(al_cdr(X)) andalso
                                        al_pairp(al_cdr(al_cdr(X)))) of
                                        true -> case al_truthy(xao_macro_params_ok_p(al_nth(2, X))) of
                                            true -> xao_improper_loop(xao_improper_push(al_cdr(al_cdr(al_cdr(X))), 0, Rest), Macros);
                                            false -> al_nth(2, X)
                                        end;
                                        false -> case ((al_car(X) =:= 'case') orelse (al_car(X) =:= match) orelse (al_car(X) =:= 'recv-match')) of
                                            true -> case (not al_truthy(xao_code_spine_ok_p(X))) of
                                                true -> X;
                                                false ->
                                                    Recv = (al_car(X) =:= 'recv-match'),
                                                    Stk1 = case ((not al_truthy(Recv)) andalso al_pairp(al_cdr(X))) of
                                                        true -> al_cons(al_cons(al_car(al_cdr(X)), 0), Rest);
                                                        false -> Rest
                                                    end,
                                                    Pc = xao_improper_push_clauses(
                                                        case al_truthy(Recv) of
                                                            true -> al_cdr(X);
                                                            false -> case al_pairp(al_cdr(X)) of
                                                                true -> al_cdr(al_cdr(X));
                                                                false -> nil
                                                            end
                                                        end,
                                                        al_car(X),
                                                        Stk1
                                                    ),
                                                    case al_truthy(al_car(Pc)) of
                                                        true -> xao_improper_loop(al_cdr(Pc), Macros);
                                                        false -> al_cdr(Pc)
                                                    end
                                            end;
                                            false -> case ((al_car(X) =:= 'if-match') orelse (al_car(X) =:= 'when-match')) of
                                                true -> case (not al_truthy(xao_code_spine_ok_p(X))) of
                                                    true -> X;
                                                    false ->
                                                        S1 = case al_pairp(al_cdr(X)) of
                                                            true -> xao_t18_improper_push_pat(al_car(al_cdr(X)), xao_improper_push(al_cdr(al_cdr(X)), 0, Rest));
                                                            false -> Rest
                                                        end,
                                                        xao_improper_loop(S1, Macros)
                                                end;
                                                false -> case (is_atom(al_car(X)) andalso al_truthy(xao_reader_macro_p(al_car(X), Macros))) of
                                                    true -> case al_truthy(xao_code_spine_ok_p(X)) of
                                                        true -> xao_improper_loop(Rest, Macros);
                                                        false -> X
                                                    end;
                                                    false -> xao_improper_walk(X, Rest, X, Macros)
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

%% Traverse one code list spine looking for a non-nil dotted tail outside quote.
% -spec xao_improper_walk(any(), any(), any(), any()) -> any().
xao_improper_walk(L, Rest, Whole, Macros) ->
    case (is_list(L) andalso L =/= []) of
        true -> case al_truthy(xao_fl_form_p(L)) of
            true -> Whole;
            false -> xao_improper_walk(al_cdr(L), al_cons(al_cons(al_car(L), 0), Rest), Whole, Macros)
        end;
        false -> case (L =:= nil orelse L =:= []) of
            true -> xao_improper_loop(Rest, Macros);
            false -> Whole
        end
    end.

%% Return the first improper (dotted) code form in a program treating calls to `macros` as data, or nil if none.
% -spec xao_improper_code_m(list(any()), any()) -> any().
xao_improper_code_m(Forms, Macros) ->
    xao_improper_loop(xao_improper_push(Forms, 0, nil), Macros).

%% Return the first unquoted improper (dotted) code form in a program (no macro knowledge), or nil if none.
xao_improper_code(Forms) ->
    xao_improper_code_m(Forms, #{}).

%% the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
xao_lc_first(Msg) ->
    case (is_list(Msg) andalso (al_len(Msg) > 0)) of
        true -> (string:lowercase(al_sub(Msg, 0, 1)) ++ al_sub(Msg, 1, al_len(Msg)));
        false -> Msg
    end.

%% Parse Alien source via pure builtin try-parse-lisp and encode f64 leaves for the e-graph.
% -spec xao_parse_lisp(string()) -> {boolean(), any()}.
xao_parse_lisp(Src) ->
    R = al_try_parse_lisp(Src),
    case (al_at(R, 0) =:= ok) of
        true -> al_cons(true, xao_enc_with_hint(al_at(R, 1), (bytes_find_byte(Src, 0, 37) >= 0)));
        false -> al_cons(nil, xao_lc_first(al_at(R, 1)))
    end.

%% Thread-last (->>) step heads the compiler's xa-mac-thread-bad-head-p rejects (One Reader parity; a bound `t` is a
%% valid step, only `nil` is refused separately).
% -spec xao_thread_bad_head_p(string()) -> boolean().
xao_thread_bad_head_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "if") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "pack-dyn") orelse
        (Hn =:= "case") orelse
        (Hn =:= "match") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "if-some") orelse
        (Hn =:= "when-some") orelse
        (Hn =:= "if-match") orelse
        (Hn =:= "when-match") orelse
        (Hn =:= "let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "def") orelse
        (Hn =:= "defun") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "newtype") orelse
        (Hn =:= "module") orelse
        (Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "setq") orelse
        (Hn =:= "defvar") orelse
        (Hn =:= "while") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "values") orelse
        (Hn =:= "future") orelse
        (Hn =:= "map") orelse
        (Hn =:= "->>") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "defmacro")).

%% Validate ->> steps across a list of expressions, returning the first error string or nil.
% -spec xao_check_thread_list(any(), any()) -> any().
xao_check_thread_list(Xs, Macros) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Err = xao_check_thread_expr(al_car(Xs), Macros),
            case (Err =:= nil orelse Err =:= []) of
                true -> xao_check_thread_list(al_cdr(Xs), Macros);
                false -> Err
            end
    end.

%% Validate ->> steps inside unquoted expressions nested within a quasiquoted vector literal.
% -spec xao_check_thread_qq_vec(any(), integer(), integer(), integer(), any()) -> any().
xao_check_thread_qq_vec(V, I, N, Depth, Macros) ->
    case (I >= N) of
        true -> nil;
        false ->
            Err = xao_check_thread_qq(al_at(V, I), Depth, Macros),
            case (Err =:= nil orelse Err =:= []) of
                true -> xao_check_thread_qq_vec(V, al_wrap((I + 1)), N, Depth, Macros);
                false -> Err
            end
    end.

%% Validate ->> steps inside unquoted expressions nested within a quasiquoted list.
% -spec xao_check_thread_qq_list(any(), integer(), any()) -> any().
xao_check_thread_qq_list(Xs, Depth, Macros) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Err = xao_check_thread_qq(al_car(Xs), Depth, Macros),
            case (Err =:= nil orelse Err =:= []) of
                true -> xao_check_thread_qq_list(al_cdr(Xs), Depth, Macros);
                false -> Err
            end
    end.

%% Track quasiquote nesting depth and validate ->> forms only when unquoted back to depth 0.
% -spec xao_check_thread_qq(any(), integer(), any()) -> any().
xao_check_thread_qq(E, Depth, Macros) ->
    case (is_tuple(E) andalso element(1, E) =:= al_vec) of
        true -> xao_check_thread_qq_vec(E, 0, al_len(E), Depth, Macros);
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> nil;
            false -> case al_truthy(xao_fl_form_p(E)) of
                true -> nil;
                false -> case (is_atom(al_car(E)) andalso (al_car(E) =:= quasiquote)) of
                    true -> case al_truthy(xao_proper_list_p(al_cdr(E))) of
                        true -> xao_check_thread_qq_list(al_cdr(E), al_wrap((Depth + 1)), Macros);
                        false -> nil
                    end;
                    false -> case (is_atom(al_car(E)) andalso ((al_car(E) =:= unquote) orelse (al_car(E) =:= 'unquote-splicing'))) of
                        true -> case al_truthy(xao_proper_list_p(al_cdr(E))) of
                            true ->
                                case (Depth =< 1) of
                                    true -> xao_check_thread_list(al_cdr(E), Macros);
                                    false -> xao_check_thread_qq_list(al_cdr(E), al_wrap((Depth - 1)), Macros)
                                end;
                            false -> nil
                        end;
                        false -> Err = xao_check_thread_qq(al_car(E), Depth, Macros),
                        case (Err =:= nil orelse Err =:= []) of
                            true -> xao_check_thread_qq(al_cdr(E), Depth, Macros);
                            false -> Err
                        end
                    end
                end
            end
        end
    end.

%% Validate every pipeline step of a ->> form against forbidden heads and malformed step shapes. The compiler never
%% macro-expands a step head, so step arguments are code even when the head names a macro.
% -spec xao_check_thread_steps(any(), any()) -> any().
xao_check_thread_steps(Steps, Macros) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> nil;
        false ->
            St = al_car(Steps),
            case is_atom(St) of
                true -> case ((St =:= nil orelse St =:= []) orelse
                    al_truthy(xao_thread_bad_head_p(string:lowercase(al_str(St))))) of
                    true -> ("Invalid ->> step: " ++ format_sexp(xao_fl_dec(St)));
                    false -> xao_check_thread_steps(al_cdr(Steps), Macros)
                end;
                false -> case ((is_list(St) andalso St =/= []) andalso
                    (not al_truthy(xao_fl_form_p(St))) andalso
                    al_truthy(xao_proper_list_p(St))) of
                    true -> Shd = al_car(St),
                    case (((is_list(Shd) andalso Shd =/= []) andalso (not al_truthy(xao_fl_form_p(Shd)))) orelse
                        (is_atom(Shd) andalso
                            (not (Shd =:= nil orelse Shd =:= [])) andalso
                            (not al_truthy(xao_thread_bad_head_p(string:lowercase(al_str(Shd))))))) of
                        true ->
                            Err = xao_check_thread_list(St, Macros),
                            case (Err =:= nil orelse Err =:= []) of
                                true -> xao_check_thread_steps(al_cdr(Steps), Macros);
                                false -> Err
                            end;
                        false -> ("Invalid ->> step: " ++ format_sexp(xao_fl_dec(St)))
                    end;
                    false -> ("Invalid ->> step: " ++ format_sexp(xao_fl_dec(St)))
                end
            end
    end.

%% Validate ->> steps in the RHS expressions of let/let*/par-let bindings.
% -spec xao_check_thread_bnds(any(), any()) -> any().
xao_check_thread_bnds(Bnds, Macros) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> nil;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xao_proper_list_p(B)) andalso
                (xao_proper_list_len(B) =:= 2)) of
                true ->
                    Err = xao_check_thread_expr(al_car(al_cdr(B)), Macros),
                    case (Err =:= nil orelse Err =:= []) of
                        true -> xao_check_thread_bnds(al_cdr(Bnds), Macros);
                        false -> Err
                    end;
                false -> xao_check_thread_bnds(al_cdr(Bnds), Macros)
            end
    end.

%% Validate ->> steps across all clauses of a cond form.
% -spec xao_check_thread_cond(any(), any()) -> any().
xao_check_thread_cond(Cls, Macros) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xao_proper_list_p(Cl))) of
                true ->
                    Err = xao_check_thread_list(Cl, Macros),
                    case (Err =:= nil orelse Err =:= []) of
                        true -> xao_check_thread_cond(al_cdr(Cls), Macros);
                        false -> Err
                    end;
                false -> xao_check_thread_cond(al_cdr(Cls), Macros)
            end
    end.

%% Validate ->> steps across case branch bodies while skipping match key lists.
% -spec xao_check_thread_case(any(), any()) -> any().
xao_check_thread_case(Cls, Macros) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xao_proper_list_p(Cl))) of
                true ->
                    Err = xao_check_thread_list(al_cdr(Cl), Macros),
                    case (Err =:= nil orelse Err =:= []) of
                        true -> xao_check_thread_case(al_cdr(Cls), Macros);
                        false -> Err
                    end;
                false -> xao_check_thread_case(al_cdr(Cls), Macros)
            end
    end.

%% Validate ->> steps across match :when guards and clause bodies while skipping patterns.
% -spec xao_check_thread_match(any(), any()) -> any().
xao_check_thread_match(Cls, Macros) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xao_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    De = xao_t18_check_thread_pat(al_car(Cl), Macros),
                    case (not (De =:= nil orelse De =:= [])) of
                        true -> De;
                        false ->
                            Rest = al_cdr(Cl),
                            case (is_atom(al_car(Rest)) andalso
                                (string:lowercase(al_str(al_car(Rest))) =:= ":when") andalso
                                al_pairp(al_cdr(Rest)) andalso
                                al_pairp(al_cdr(al_cdr(Rest)))) of
                                true ->
                                    Err = xao_check_thread_expr(al_car(al_cdr(Rest)), Macros),
                                    case (Err =:= nil orelse Err =:= []) of
                                        true ->
                                            Err2 = xao_check_thread_list(al_cdr(al_cdr(Rest)), Macros),
                                            case (Err2 =:= nil orelse Err2 =:= []) of
                                                true -> xao_check_thread_match(al_cdr(Cls), Macros);
                                                false -> Err2
                                            end;
                                        false -> Err
                                    end;
                                false ->
                                    Err_1 = xao_check_thread_list(Rest, Macros),
                                    case (Err_1 =:= nil orelse Err_1 =:= []) of
                                        true -> xao_check_thread_match(al_cdr(Cls), Macros);
                                        false -> Err_1
                                    end
                            end
                    end;
                false -> xao_check_thread_match(al_cdr(Cls), Macros)
            end
    end.

%% Validate ->> steps across recv-match timeout expressions, :when guards, and branch bodies.
% -spec xao_check_thread_recv(any(), any()) -> any().
xao_check_thread_recv(Cls, Macros) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xao_proper_list_p(Cl)))) of
                true -> xao_check_thread_recv(al_cdr(Cls), Macros);
                false -> case (al_pairp(al_car(Cl)) andalso
                    is_atom(al_car(al_car(Cl))) andalso
                    al_truthy(begin
                        Kw = string:lowercase(al_str(al_car(al_car(Cl)))),
                        ((Kw =:= ":after") orelse (Kw =:= ":timeout"))
                    end)) of
                    true -> Err = case al_pairp(al_cdr(al_car(Cl))) of
                        true -> xao_check_thread_expr(al_car(al_cdr(al_car(Cl))), Macros);
                        false -> nil
                    end,
                    case (Err =:= nil orelse Err =:= []) of
                        true ->
                            Err2 = xao_check_thread_list(al_cdr(Cl), Macros),
                            case (Err2 =:= nil orelse Err2 =:= []) of
                                true -> xao_check_thread_recv(al_cdr(Cls), Macros);
                                false -> Err2
                            end;
                        false -> Err
                    end;
                    false -> Err_1 = xao_check_thread_match([Cl], Macros),
                    case (Err_1 =:= nil orelse Err_1 =:= []) of
                        true -> xao_check_thread_recv(al_cdr(Cls), Macros);
                        false -> Err_1
                    end
                end
            end
    end.

%% Validate ->> forms recursively within an expression, respecting quoting and special binding forms; the
%% arguments of a known macro call are unevaluated syntax handed to the macro, so they are never checked.
% -spec xao_check_thread_expr(any(), any()) -> any().
xao_check_thread_expr(Expr, Macros) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> nil;
        false -> case al_truthy(xao_fl_form_p(Expr)) of
            true -> nil;
            false -> case (not al_truthy(xao_proper_list_p(Expr))) of
                true -> nil;
                false -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                case (not is_atom(Hd)) of
                    true -> xao_check_thread_list(Expr, Macros);
                    false -> case al_truthy(xao_reader_macro_p(Hd, Macros)) of
                        true -> nil;
                        false -> Hn = string:lowercase(al_str(Hd)),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> nil;
                            false -> case (Hn =:= "quasiquote") of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true -> xao_check_thread_qq(al_car(Args), 1, Macros);
                                    false -> nil
                                end;
                                false -> case (Hn =:= "->>") of
                                    true -> case (Args =:= nil orelse Args =:= []) of
                                        true -> "Syntax error: ->> requires at least 1 argument";
                                        false ->
                                            Err = xao_check_thread_expr(al_car(Args), Macros),
                                            case (Err =:= nil orelse Err =:= []) of
                                                true -> xao_check_thread_steps(al_cdr(Args), Macros);
                                                false -> Err
                                            end
                                    end;
                                    false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_truthy(xao_proper_list_p(al_car(Args)))) of
                                        true -> Err_1 = xao_check_thread_bnds(al_car(Args), Macros),
                                        case (Err_1 =:= nil orelse Err_1 =:= []) of
                                            true -> xao_check_thread_list(al_cdr(Args), Macros);
                                            false -> Err_1
                                        end;
                                        false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            al_pairp(al_cdr(Args))) of
                                            true -> Err_2 = xao_check_thread_expr(al_car(al_cdr(Args)), Macros),
                                            case (Err_2 =:= nil orelse Err_2 =:= []) of
                                                true -> xao_check_thread_list(al_cdr(al_cdr(Args)), Macros);
                                                false -> Err_2
                                            end;
                                            false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> Rest = al_cdr(Args),
                                                case ((is_list(Rest) andalso Rest =/= []) andalso
                                                    is_atom(al_car(Rest)) andalso
                                                    (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
                                                    al_pairp(al_cdr(Rest)) andalso
                                                    al_pairp(al_cdr(al_cdr(Rest)))) of
                                                    true -> xao_check_thread_list(al_cdr(al_cdr(Rest)), Macros);
                                                    false -> xao_check_thread_list(Rest, Macros)
                                                end;
                                                false -> case (Hn =:= "cond") of
                                                    true -> xao_check_thread_cond(Args, Macros);
                                                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> Err_3 = xao_check_thread_expr(al_car(Args), Macros),
                                                        case (Err_3 =:= nil orelse Err_3 =:= []) of
                                                            true -> xao_check_thread_case(al_cdr(Args), Macros);
                                                            false -> Err_3
                                                        end;
                                                        false -> case ((Hn =:= "pack-dyn") andalso al_truthy(xao_list_len_eq_fast(Args, 2))) of
                                                            true -> xao_check_thread_expr(al_car(al_cdr(Args)), Macros);
                                                            false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                                true -> Err_4 = xao_check_thread_expr(al_car(Args), Macros),
                                                                case (Err_4 =:= nil orelse Err_4 =:= []) of
                                                                    true -> xao_check_thread_match(al_cdr(Args), Macros);
                                                                    false -> Err_4
                                                                end;
                                                                false -> case (Hn =:= "recv-match") of
                                                                    true -> xao_check_thread_recv(Args, Macros);
                                                                    false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                                                                        true -> xao_t18_check_thread_some(Args, Macros);
                                                                        false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                                                            true -> xao_t18_check_thread_ifmatch(Args, Macros);
                                                                            false -> xao_check_thread_list(Args, Macros)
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

%% Validate ->> steps inside inline parameter refinement predicates.
% -spec xao_check_thread_params(any(), any()) -> any().
xao_check_thread_params(Ps, Macros) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xao_proper_list_p(P)) andalso
                (xao_proper_list_len(P) =:= 3)) of
                true ->
                    Err = xao_check_thread_expr(al_nth(2, P), Macros),
                    case (Err =:= nil orelse Err =:= []) of
                        true -> xao_check_thread_params(al_cdr(Ps), Macros);
                        false -> Err
                    end;
                false -> xao_check_thread_params(al_cdr(Ps), Macros)
            end
    end.

%% Validate ->> steps in a defun tail with in-scope type/effect params: at most one `-> ret` (its refinement predicate
%% checked) and one capability slot are skipped exactly like xao-split-def-parts, then the whole remaining tail is code.
% -spec xao_check_thread_def_rest_with_eff(any(), any(), any(), any()) -> any().
xao_check_thread_def_rest_with_eff(Rest, Tpset, Epset, Macros) ->
    HasRet = ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))),
    Pred = case al_truthy(HasRet) of
        true -> al_cdr(xao_split_ret_refinement_with_eff(al_car(al_cdr(Rest)), Tpset, Epset));
        false -> nil
    end,
    Err0 = case (Pred =:= nil orelse Pred =:= []) of
        true -> nil;
        false -> xao_check_thread_expr(Pred, Macros)
    end,
    Rem0 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    Rem1 = case ((is_list(Rem0) andalso Rem0 =/= []) andalso
        al_pairp(al_cdr(Rem0)) andalso
        al_truthy(xao_cap_slot_p(al_car(Rem0)))) of
        true -> al_cdr(Rem0);
        false -> Rem0
    end,
    case (Err0 =:= nil orelse Err0 =:= []) of
        true -> xao_check_thread_list(Rem1, Macros);
        false -> Err0
    end.

%% Validate ->> steps across all top-level and module forms, skipping type/struct/data/import/export declarations
%% and the unevaluated arguments of calls to the known macros in `macros`.
% -spec xao_check_thread_top(any(), any()) -> any().
xao_check_thread_top(Forms, Macros) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            Err = case ((not (is_list(F) andalso F =/= [])) orelse
                (not al_truthy(xao_proper_list_p(F))) orelse
                (not is_atom(al_car(F)))) of
                true -> xao_check_thread_expr(F, Macros);
                false -> Hn = string:lowercase(al_str(al_car(F))),
                case ((Hn =:= "struct") orelse
                    (Hn =:= "defstruct") orelse
                    (Hn =:= "data") orelse
                    (Hn =:= "newtype") orelse
                    (Hn =:= "type") orelse
                    (Hn =:= "import") orelse
                    (Hn =:= "export")) of
                    true -> nil;
                    false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(F))) of
                        true -> xao_check_thread_top(al_cdr(al_cdr(F)), Macros);
                        false -> case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                            (xao_proper_list_len(F) >= 4) andalso
                            al_truthy(xao_fn_hdr_valid_p(al_car(al_cdr(F)))) andalso
                            al_truthy(xao_proper_list_p(al_nth(2, F)))) of
                            true -> Tpset = xao_tparams_set(xao_fn_hdr_tparams(al_car(al_cdr(F))), #{}),
                            Epset = xao_eparams_set(xao_fn_hdr_eparams(al_car(al_cdr(F))), #{}),
                            Pe = xao_check_thread_params(al_nth(2, F), Macros),
                            case (Pe =:= nil orelse Pe =:= []) of
                                true -> xao_check_thread_def_rest_with_eff(al_cdr(al_cdr(al_cdr(F))), Tpset, Epset, Macros);
                                false -> Pe
                            end;
                            false -> case ((Hn =:= "defmacro") andalso (xao_proper_list_len(F) >= 4)) of
                                true -> xao_check_thread_list(al_cdr(al_cdr(al_cdr(F))), Macros);
                                false -> case (((Hn =:= "law") orelse (Hn =:= "bidi-law") orelse (Hn =:= "verify-theorem")) andalso
                                    (xao_proper_list_len(F) >= 5)) of
                                    true -> xao_check_thread_list(al_cdr(al_cdr(al_cdr(F))), Macros);
                                    false -> case ((Hn =:= "defvar") andalso (xao_proper_list_len(F) =:= 3)) of
                                        true -> xao_check_thread_expr(al_nth(2, F), Macros);
                                        false -> xao_check_thread_expr(F, Macros)
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            case (Err =:= nil orelse Err =:= []) of
                true -> xao_check_thread_top(al_cdr(Forms), Macros);
                false -> Err
            end
    end.

%% Clean error message for the first improper (dotted) code form found by xao-improper-code-m.
% -spec xao_improper_msg(any()) -> string().
xao_improper_msg(Bad) ->
    case ((is_list(Bad) andalso Bad =/= []) andalso (al_car(Bad) =:= quote)) of
        true -> "malformed quote: improper argument list";
        false -> ("improper (dotted) list outside quote: " ++ format_sexp(xao_fl_dec(Bad)))
    end.

%% The lenient reader treats every non-reserved symbol in the input as a possible macro head.
%% Check that case on demand rather than collecting, sorting and filtering the whole symbol set.
% -spec xao_reader_macro_p(any(), any()) -> boolean().
xao_reader_macro_p(Hd, Macros) ->
    case (Macros =:= nil orelse Macros =:= []) of
        true -> ((not (Hd =:= nil orelse Hd =:= [])) andalso (not al_truthy(xao_macro_reserved_p(Hd))));
        false -> maps:is_key(Hd, Macros)
    end.

%% Reader core: builtin parse plus a first, lenient dotted-code check (any non-reserved head may be a macro, so only
%% special-form structure is checked), enough for import resolution to walk the forms safely.
% -spec xao_parse_program_raw(string()) -> {boolean(), any()}.
xao_parse_program_raw(Src) ->
    R = xao_parse_lisp(Src),
    case al_null(al_car(R)) of
        true -> R;
        false ->
            Bad = xao_improper_code_m(al_cdr(R), nil),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> R;
                false -> al_cons(nil, xao_improper_msg(Bad))
            end
    end.

%% Names the compiler refuses as defmacro names (xa-umac-reserved-p), so a call headed by one is never a macro call.
% -spec xao_macro_reserved_p(any()) -> boolean().
xao_macro_reserved_p(S) ->
    Hn = string:lowercase(al_str(S)),
    N = al_len(Hn),
    ((Hn =:= "nil") orelse
        (Hn =:= "t") orelse
        (Hn =:= "quote") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "if") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "pack-dyn") orelse
        (Hn =:= "case") orelse
        (Hn =:= "match") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "if-some") orelse
        (Hn =:= "when-some") orelse
        (Hn =:= "if-match") orelse
        (Hn =:= "when-match") orelse
        (Hn =:= "let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "def") orelse
        (Hn =:= "defun") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "newtype") orelse
        (Hn =:= "module") orelse
        (Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "law") orelse
        (Hn =:= "bidi-law") orelse
        (Hn =:= "verify-theorem") orelse
        (Hn =:= "requires") orelse
        (Hn =:= "ensures") orelse
        (Hn =:= "decreases") orelse
        (Hn =:= "setq") orelse
        (Hn =:= "defvar") orelse
        (Hn =:= "while") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "values") orelse
        (Hn =:= "future") orelse
        (Hn =:= "map") orelse
        (Hn =:= "->>") orelse
        ((N >= 5) andalso (al_sub(Hn, 0, 5) =:= "__xa_")) orelse
        ((N >= 6) andalso (al_sub(Hn, 0, 6) =:= "__xam_")) orelse
        ((N >= 7) andalso (al_sub(Hn, 0, 7) =:= "xa-std-"))).

%% Post-resolution source checks (dotted code, then ->> shapes) outside macro-call arguments; returns an error or nil.
%% When the guard keeps the program verbatim (unresolved import, external or local strict mode) any non-reserved head
%% may be an unseen macro, so only special-form structure is checked.
% -spec xao_check_res(list(any()), string(), list()) -> any().
xao_check_res(Forms, Src, Res) ->
    Sc = xao_mg_scan_toplevel(Forms, nil, al_at(Res, 0)),
    Fc = case al_at(Res, 1) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_at(Res, 4) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    al_car(Sc)
            end
    end,
    Macros = case al_truthy(Fc) of
        true -> nil;
        false -> al_cdr(Sc)
    end,
    Bad = case al_truthy(Fc) of
        true -> nil;
        false -> xao_improper_code_m(Forms, Macros)
    end,
    case (not (Bad =:= nil orelse Bad =:= [])) of
        true -> xao_improper_msg(Bad);
        false -> case (not (al_truthy(xao_str_contains_p(Src, ">>")) orelse al_truthy(xao_str_contains_p(Src, "|")))) of
            true -> nil;
            false -> xao_check_thread_top(Forms, Macros)
        end
    end.

%% Program reader: like xao-parse-lisp, but unquoted dotted code and malformed ->> are clean errors. File-system
%% free: in-file macros are known and any import counts as unresolved (the CLI uses xao-parse-program-file).
% -spec xao_parse_program(string()) -> {boolean(), any()}.
xao_parse_program(Src) ->
    R = xao_parse_program_raw(Src),
    case al_null(al_car(R)) of
        true -> R;
        false ->
            Forms = al_cdr(R),
            Res = al_vec([
                xao_mg_collect(Forms, nil, nil, #{}),
                (not al_null(xao_mg_imports(Forms, nil))),
                nil,
                nil,
                nil
            ]),
            Err = xao_check_res(Forms, Src, Res),
            case (Err =:= nil orelse Err =:= []) of
                true -> R;
                false -> al_cons(nil, Err)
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

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

