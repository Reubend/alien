% [Alien pure view (erlang) | 42 fns, 0 structs | 8 effectful]
-module(alien_mod).
-export([xao_print_help/0, xao_law_definition/1, xao_print_builtin_laws_loop/2, xao_list_builtin_laws/1, xao_default_opts/0, xao_take_str/4, xao_take_lib_dir/3, xao_take_uint/4, xao_parse_args_loop/2, xao_mg_add_macro/4, xao_mg_collect/4, xao_mg_collect_in_file_mod/4, xao_mg_imports/2, xao_mg_in_file_module_p/2, xao_str_has_slash/1, xao_str_has_slash_loop/2, xao_mg_find_mod_in_roots/3, xao_mg_find_mod_file/3, xao_mg_walk/2, xao_mg_push_elems/2, xao_opt_module_form_p/1, xao_opt_trait_form_p/1, xao_opt_impl_form_p/1, xao_impl_type_expr_ok_p/1, xao_opt_param_impl_form_p/1, xao_impl_member_forms/1, xao_opt_defun_form_p/1, xao_mg_guarded_def_p/2, xao_mg_protect_loop/4, xao_mg_restore_loop/4, xao_mg_decl_head_p/1, xao_mg_mentions_p/2, xao_mg_add_atoms/2, xao_mg_scan_toplevel/3, xao_mod_depth_exceeded_p/1, xao_count_defuns/2, xao_mg_resolve/3]).

%% Print CLI usage and option descriptions for alien-opt.
% !caps: !io
xao_print_help() ->
    print("Alien Proof-Carrying E-Graph AST Optimizer"),
    print(""),
    print("Usage: alien-opt [options]"),
    print("  --file <in.aln>                 Input Alien source file to optimize"),
    print("  --out <out.aln>                 Output optimized Alien path (default: stdout)"),
    print("  --lib-dir <dir>                 Module search root for (import ...) (repeatable)"),
    print("  --emit-lean-proof <out.lean>    Emit kernel-checkable Lean 4 optimization certificate"),
    print("  --laws <laws.aln>              Optional custom (law ...) / (bidi-law ...) file"),
    print("  --iters <N>                     Max e-graph saturation iterations (default: 4)"),
    print("  --node-cap <N>                  Max e-nodes per expression (default: 250)"),
    print("  --stats                         Print OPT stats line"),
    print("  --equiv-orig                    Output will be checked by alien-verify --equiv-orig: defer laws it does not model (literal map get)"),
    print("  --list-builtin-laws             List built-in rewrite law names (one per line)"),
    print("  --list-builtin-law-definitions  List exact built-in law definitions"),
    print("  --self-test                     Run built-in verification & parity test suite"),
    print("  --help, -h                      Show this help message"),
    0.

%% Serialize a compiled built-in law's patterns and guards for --list-builtin-law-definitions.
xao_law_definition(Law) ->
    [
        xao_law_name(Law),
        xao_law_bidi(Law),
        xao_law_vars(Law),
        xao_law_lhs(Law),
        xao_law_rhs(Law),
        xao_law_fwd_pure(Law),
        xao_law_bwd_pure(Law),
        xao_law_fwd_reqs(Law),
        xao_law_bwd_reqs(Law)
    ].

%% Print each built-in rewrite law's name or full compiled definition.
% !caps: !io
xao_print_builtin_laws_loop(Laws, Definitions) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> 0;
        false ->
            Law = al_car(Laws),
            print(
                case al_truthy(Definitions) of
                    true -> format_sexp(xao_law_definition(Law));
                    false -> al_str(xao_law_name(Law))
                end
            ),
            xao_print_builtin_laws_loop(al_cdr(Laws), Definitions)
    end.

%% Entrypoint for --list-builtin-laws and --list-builtin-law-definitions.
% !caps: !io
xao_list_builtin_laws(Definitions) ->
    xao_print_builtin_laws_loop(xao_builtin_laws(), Definitions).

%% Construct the default CLI options map (iters=4, node-cap=250, lib-dirs=nil).
% -spec xao_default_opts() -> xao_opts_map().
xao_default_opts() ->
    al_put(al_put(al_put(#{}, "iters", 4), "node-cap", 250), "lib-dirs", nil).

%% Consume a required string option value during CLI argument parsing.
% -spec xao_take_str(string(), xao_str_list(), xao_opts_map(), string()) -> {boolean(), any()}.
xao_take_str(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag));
        false -> xao_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, al_car(Rest)))
    end.

%% Consume a repeatable --lib-dir option value, preserving CLI order after reversing on use.
% -spec xao_take_lib_dir(string(), xao_str_list(), xao_opts_map()) -> {boolean(), any()}.
xao_take_lib_dir(Flag, Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag));
        false ->
            Prev = maps:get("lib-dirs", Opts, nil),
            xao_parse_args_loop(al_cdr(Rest), al_put(Opts, "lib-dirs", al_cons(al_car(Rest), Prev)))
    end.

%% Consume, parse, and range-check a required non-negative integer option value (0..1000000) during CLI argument parsing.
% -spec xao_take_uint(string(), xao_str_list(), xao_opts_map(), string()) -> {boolean(), any()}.
xao_take_uint(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing integer value for " ++ Flag));
        false ->
            Val = xao_parse_uint(al_car(Rest)),
            case ((Val =:= nil orelse Val =:= []) orelse (Val > 1000000)) of
                true -> al_cons(nil, ("invalid non-negative integer for " ++ Flag ++ " (expected 0..1000000): " ++ al_car(Rest)));
                false -> xao_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, Val))
            end
    end.

%% Parse alien-opt CLI flags and option arguments into an options map.
% -spec xao_parse_args_loop(xao_str_list(), xao_opts_map()) -> {boolean(), any()}.
xao_parse_args_loop(Args, Opts) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Opts);
        false ->
            A = al_car(Args),
            Rest = al_cdr(Args),
            case ((A =:= "--help") orelse (A =:= "-h")) of
                true -> xao_parse_args_loop(Rest, al_put(Opts, "help", true));
                false -> case (A =:= "--file") of
                    true -> xao_take_str(A, Rest, Opts, "file");
                    false -> case (A =:= "--out") of
                        true -> xao_take_str(A, Rest, Opts, "out");
                        false -> case (A =:= "--lib-dir") of
                            true -> xao_take_lib_dir(A, Rest, Opts);
                            false -> case (A =:= "--emit-lean-proof") of
                                true -> xao_take_str(A, Rest, Opts, "emit-lean-proof");
                                false -> case (A =:= "--laws") of
                                    true -> xao_take_str(A, Rest, Opts, "laws");
                                    false -> case (A =:= "--iters") of
                                        true -> xao_take_uint(A, Rest, Opts, "iters");
                                        false -> case (A =:= "--node-cap") of
                                            true -> xao_take_uint(A, Rest, Opts, "node-cap");
                                            false -> case (A =:= "--stats") of
                                                true -> xao_parse_args_loop(Rest, al_put(Opts, "stats", true));
                                                false -> case (A =:= "--equiv-orig") of
                                                    true -> xao_parse_args_loop(Rest, al_put(Opts, "equiv-orig", true));
                                                    false -> case (A =:= "--list-builtin-laws") of
                                                        true -> xao_parse_args_loop(Rest, al_put(Opts, "list-builtin-laws", true));
                                                        false -> case (A =:= "--list-builtin-law-definitions") of
                                                            true -> xao_parse_args_loop(Rest, al_put(Opts, "list-builtin-law-definitions", true));
                                                            false -> case (A =:= "--self-test-in") of
                                                                true -> xao_take_str(A, Rest, Opts, "self-test-in");
                                                                false -> case (A =:= "--self-test") of
                                                                    true -> xao_parse_args_loop(Rest, al_put(Opts, "self-test", true));
                                                                    false -> case (A =:= "--") of
                                                                        true -> case (Rest =:= nil orelse Rest =:= []) of
                                                                            true -> al_cons(true, Opts);
                                                                            false -> al_cons(nil, ("unexpected argument after --: " ++ al_car(Rest)))
                                                                        end;
                                                                        false -> al_cons(nil, ("unknown argument: " ++ A))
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

%% Record a macro name in unqualified, module-qualified, and alias-qualified forms for the macro-call guard.
% -spec xao_mg_add_macro(atom(), any(), any(), xao_sym_set()) -> xao_sym_set().
xao_mg_add_macro(Name, Mname, Alias, M) ->
    M1 = al_put(M, Name, true),
    M2 = case (Mname =:= nil orelse Mname =:= []) of
        true -> M1;
        false -> al_put(M1, al_sym((Mname ++ "/" ++ al_str(Name))), true)
    end,
    case (Alias =:= nil orelse Alias =:= []) of
        true -> M2;
        false -> al_put(M2, al_sym((Alias ++ "/" ++ al_str(Name))), true)
    end.

%% Collect all defmacro names defined directly or inside nested (module ...) forms.
% -spec xao_mg_collect(list(any()), any(), any(), xao_sym_set()) -> xao_sym_set().
xao_mg_collect(Forms, Mname, Alias, M) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> M;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= defmacro) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F)))) of
                true -> xao_mg_collect(al_cdr(Forms), Mname, Alias, xao_mg_add_macro(al_car(al_cdr(F)), Mname, Alias, M));
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (al_car(F) =:= module) andalso
                    al_truthy(xao_proper_list_p(F))) of
                    true -> Subm = case (al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> string:lowercase(al_str(al_car(al_cdr(F))));
                        false -> Mname
                    end,
                    SubAl = case ((not (Mname =:= nil orelse Mname =:= [])) andalso (Subm =:= Mname)) of
                        true -> Alias;
                        false -> nil
                    end,
                    xao_mg_collect(al_cdr(Forms), Mname, Alias, xao_mg_collect(al_cdr(al_cdr(F)), Subm, SubAl, M));
                    false -> xao_mg_collect(al_cdr(Forms), Mname, Alias, M)
                end
            end
    end.

%% Collect defmacro names from an in-file `(module <target-mname> ...)` definition under both module and `:as` alias prefixes.
% -spec xao_mg_collect_in_file_mod(list(any()), string(), any(), xao_sym_set()) -> xao_sym_set().
xao_mg_collect_in_file_mod(Forms, TargetMname, Alias, M) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> M;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                al_truthy(xao_proper_list_p(F)) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F)))) of
                true ->
                    Subm = string:lowercase(al_str(al_car(al_cdr(F)))),
                    M1 = case (Subm =:= TargetMname) of
                        true -> xao_mg_collect(al_cdr(al_cdr(F)), TargetMname, Alias, M);
                        false -> xao_mg_collect_in_file_mod(al_cdr(al_cdr(F)), TargetMname, Alias, M)
                    end,
                    xao_mg_collect_in_file_mod(al_cdr(Forms), TargetMname, Alias, M1);
                false -> xao_mg_collect_in_file_mod(al_cdr(Forms), TargetMname, Alias, M)
            end
    end.

%% all (import ...) forms, recursing into (module ...) bodies
% -spec xao_mg_imports(list(any()), list(any())) -> list(any()).
xao_mg_imports(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= import)) of
                true -> xao_mg_imports(al_cdr(Forms), al_cons(F, Acc));
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (al_car(F) =:= module) andalso
                    al_truthy(xao_proper_list_p(F))) of
                    true -> xao_mg_imports(al_cdr(Forms), xao_mg_imports(al_cdr(al_cdr(F)), Acc));
                    false -> xao_mg_imports(al_cdr(Forms), Acc)
                end
            end
    end.

%% Check whether an imported module name is already defined inside the current source file.
% -spec xao_mg_in_file_module_p(list(any()), string()) -> boolean().
xao_mg_in_file_module_p(Forms, Mname) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                al_truthy(xao_proper_list_p(F)) andalso
                is_atom(al_car(al_cdr(F)))) of
                true -> case (string:lowercase(al_str(al_car(al_cdr(F)))) =:= Mname) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xao_mg_in_file_module_p(al_cdr(al_cdr(F)), Mname) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xao_mg_in_file_module_p(al_cdr(Forms), Mname)
                        end
                end;
                false -> xao_mg_in_file_module_p(al_cdr(Forms), Mname)
            end
    end.

%% Return true if a string contains a '/' separator byte.
% -spec xao_str_has_slash(string()) -> boolean().
xao_str_has_slash(S) ->
    xao_str_has_slash_loop(S, 0).

%% Byte-scan loop testing whether a string contains '/'.
% -spec xao_str_has_slash_loop(string(), integer()) -> boolean().
xao_str_has_slash_loop(S, I) ->
    case (I >= al_len(S)) of
        true -> nil;
        false -> case (al_at(S, I) =:= 47) of
            true -> true;
            false -> xao_str_has_slash_loop(S, al_wrap((I + 1)))
        end
    end.

%% Probe candidate search roots in order for a validated module relative path, failing closed on stat I/O errors.
% !caps: (!fs-ro !try)
% -spec xao_mg_find_mod_in_roots(xao_str_list(), string(), any()) -> any().
xao_mg_find_mod_in_roots(Roots, Rel1, Rel2) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> nil;
        false ->
            Root = al_car(Roots),
            P1 = xao_path_join(Root, Rel1),
            R1 = xao_mod_file_probe(P1),
            case (R1 =:= err) of
                true -> err;
                false -> case (R1 =:= true) of
                    true -> P1;
                    false -> case (not (Rel2 =:= nil orelse Rel2 =:= [])) of
                        true -> P2 = xao_path_join(Root, Rel2),
                        R2 = xao_mod_file_probe(P2),
                        case (R2 =:= err) of
                            true -> err;
                            false -> case (R2 =:= true) of
                                true -> P2;
                                false -> xao_mg_find_mod_in_roots(al_cdr(Roots), Rel1, Rel2)
                            end
                        end;
                        false -> xao_mg_find_mod_in_roots(al_cdr(Roots), Rel1, Rel2)
                    end
                end
            end
    end.

%% Locate an external module file across entry-dir and --lib-dir roots using dotted-to-path mapping.
% !caps: (!fs-ro !try)
% -spec xao_mg_find_mod_file(xao_str_list(), string(), string()) -> any().
xao_mg_find_mod_file(Roots, RawName, Mname) ->
    Rel1 = xao_mod_name_to_relpath(RawName),
    Rel2 = case (RawName =:= Mname) of
        true -> nil;
        false -> xao_mod_name_to_relpath(Mname)
    end,
    xao_mg_find_mod_in_roots(Roots, Rel1, Rel2).

%% Collect exported type declarations from an external imported module file (wrapped or bare) into `mod-tdecls`, returning `(ok-p . updated-mod-tdecls)`.
% local
% -spec xao_collect_ext_mod_tdecls(list(any()), string(), any()) -> any().
xao_collect_ext_mod_tdecls(ExtForms, Mname, ModTdecls) ->
    Ar = xao_collect_and_validate_aliases_with(ExtForms, #{}, ModTdecls),
    case al_null(al_at(Ar, 0)) of
        true -> al_cons(nil, ModTdecls);
        false ->
            Al = al_at(Ar, 1),
            Mt1 = al_at(Ar, 2),
            Seen = al_at(Ar, 3),
            case al_truthy(xao_has_top_module_p(ExtForms, Mname)) of
                true -> al_cons(true, Mt1);
                false ->
                    Er = xao_collect_mod_body_exps(ExtForms, #{}, nil),
                    Exptm = xao_project_exported_tdecls_loop(maps:keys(Seen), Al, al_car(Er), al_cdr(Er), #{}),
                    al_cons(true, al_put(Mt1, Mname, Exptm))
            end
    end.

%% Read and parse one imported module file, reusing a parse already made in this resolution (the same path is
%% imported by many modules and the result depends only on the file): returns (vec ok-p forms pcache).
% local
% !caps: (!fs-ro !try)
% -spec xao_mg_read_module(string(), any()) -> list().
xao_mg_read_module(Path, Pcache) ->
    Hit = al_map_get_or(Pcache, Path, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_vec([true, Hit, Pcache]);
        false ->
            Rd = al_try(fun() -> read_file(Path) end),
            case (not (al_at(Rd, 0) =:= ok)) of
                true -> al_vec([nil, nil, Pcache]);
                false ->
                    Pr = xao_parse_program_raw(al_at(Rd, 1)),
                    case al_null(al_car(Pr)) of
                        true -> al_vec([nil, nil, Pcache]);
                        false -> al_vec([true, al_cdr(Pr), al_put(Pcache, Path, al_cdr(Pr))])
                    end
            end
    end.

%% Resolve (import ...) declarations recursively across entry-dir and --lib-dir roots, returning macros, unresolved flag, exports, leaked top shadows, external strict flag, visited paths, exported module type declarations, and the module parse cache.
% local
% !caps: (!fs-ro !try)
% -spec xao_mg_import_loop_t(list(any()), list(any()), xao_str_list(), xao_sym_set(), boolean(), xao_mod_exports(), xao_shadow_set(), boolean(), xao_str_set(), any(), any()) -> {xao_sym_set(), boolean(), xao_mod_exports(), xao_shadow_set(), boolean(), xao_str_set(), any(), any()}.
xao_mg_import_loop_t(Imps, Forms, SearchRoots, M, Unres, ModExps, ExtTop, ExtStrict, Visited, ModTdecls, Pc) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> {values, M, Unres, ModExps, ExtTop, ExtStrict, Visited, ModTdecls, Pc};
        false ->
            Imp = al_car(Imps),
            RawName = case (al_pairp(al_cdr(Imp)) andalso is_atom(al_car(al_cdr(Imp)))) of
                true -> al_str(al_car(al_cdr(Imp)));
                false -> nil
            end,
            Mname = case (RawName =:= nil orelse RawName =:= []) of
                true -> nil;
                false -> string:lowercase(RawName)
            end,
            Opts = case ((not (RawName =:= nil orelse RawName =:= [])) andalso al_truthy(xao_proper_list_p(Imp))) of
                true -> xao_parse_import_opts_strict(al_cdr(al_cdr(Imp)), nil, nil, nil);
                false -> al_vec([nil, nil, nil, nil])
            end,
            OptsOk = al_at(Opts, 0),
            Alias = al_at(Opts, 1),
            case ((RawName =:= nil orelse RawName =:= []) orelse
                (OptsOk =:= nil orelse OptsOk =:= []) orelse
                (not al_truthy(xao_valid_mod_name_p(RawName)))) of
                true -> xao_mg_import_loop_t(
                    al_cdr(Imps),
                    Forms,
                    SearchRoots,
                    M,
                    true,
                    ModExps,
                    ExtTop,
                    ExtStrict,
                    Visited,
                    ModTdecls,
                    Pc
                );
                false -> case al_truthy(xao_mg_in_file_module_p(Forms, Mname)) of
                    true -> M1 = xao_mg_collect_in_file_mod(Forms, Mname, Alias, M),
                    xao_mg_import_loop_t(
                        al_cdr(Imps),
                        Forms,
                        SearchRoots,
                        M1,
                        Unres,
                        ModExps,
                        ExtTop,
                        ExtStrict,
                        Visited,
                        ModTdecls,
                        Pc
                    );
                    false -> Path = xao_mg_find_mod_file(SearchRoots, RawName, Mname),
                    case ((Path =:= nil orelse Path =:= []) orelse (Path =:= err)) of
                        true ->
                            xao_mg_import_loop_t(
                                al_cdr(Imps),
                                Forms,
                                SearchRoots,
                                M,
                                true,
                                ModExps,
                                ExtTop,
                                ExtStrict,
                                Visited,
                                ModTdecls,
                                Pc
                            );
                        false ->
                            Rm = xao_mg_read_module(Path, Pc),
                            Pc1 = al_at(Rm, 2),
                            case al_null(al_at(Rm, 0)) of
                                true ->
                                    xao_mg_import_loop_t(
                                        al_cdr(Imps),
                                        Forms,
                                        SearchRoots,
                                        M,
                                        true,
                                        ModExps,
                                        ExtTop,
                                        ExtStrict,
                                        Visited,
                                        ModTdecls,
                                        Pc1
                                    );
                                false ->
                                    ExtForms = al_at(Rm, 1),
                                    M1_1 = xao_mg_collect(ExtForms, Mname, Alias, M),
                                    case maps:is_key(Path, Visited) of
                                        true -> xao_mg_import_loop_t(
                                            al_cdr(Imps),
                                            Forms,
                                            SearchRoots,
                                            M1_1,
                                            Unres,
                                            ModExps,
                                            ExtTop,
                                            ExtStrict,
                                            Visited,
                                            ModTdecls,
                                            Pc1
                                        );
                                        false -> case (al_len(Visited) >= 256) of
                                            true -> xao_mg_import_loop_t(
                                                al_cdr(Imps),
                                                Forms,
                                                SearchRoots,
                                                M1_1,
                                                true,
                                                ModExps,
                                                ExtTop,
                                                ExtStrict,
                                                Visited,
                                                ModTdecls,
                                                Pc1
                                            );
                                            false -> Vis1 = al_put(Visited, Path, true),
                                            SubImps = xao_mg_imports(ExtForms, nil),
                                            {values, M2, Unres2, Me2, Et2, Es2, Vis2, Mt2, Pc2} = xao_mg_import_loop_t(
                                                SubImps,
                                                ExtForms,
                                                SearchRoots,
                                                M1_1,
                                                Unres,
                                                ModExps,
                                                ExtTop,
                                                ExtStrict,
                                                Vis1,
                                                ModTdecls,
                                                Pc1
                                            ),
                                            Me3 = xao_collect_ext_mod_exports(ExtForms, Mname, Me2),
                                            ScExt = xao_mg_scan_toplevel(ExtForms, Es2, M2),
                                            Mtr = xao_collect_ext_mod_tdecls(ExtForms, Mname, Mt2),
                                            Es3 = case al_car(ScExt) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    al_null(al_car(Mtr))
                                            end,
                                            M3 = al_cdr(ScExt),
                                            EtLocal = xao_apply_imports_in_body(ExtForms, Me3, xao_collect_top_shadow(ExtForms, #{})),
                                            Et3 = xao_shadow_merge_op_only(Et2, EtLocal),
                                            xao_mg_import_loop_t(
                                                al_cdr(Imps),
                                                Forms,
                                                SearchRoots,
                                                M3,
                                                Unres2,
                                                Me3,
                                                Et3,
                                                Es3,
                                                Vis2,
                                                al_cdr(Mtr),
                                                Pc2
                                            )
                                        end
                                    end
                            end
                    end
                end
            end
    end.

%% Stack-walk an expression to detect any list headed by a known macro name. Quoted data is walked too: `(quote ...)`
%% is also a case/cond/match clause or a binding named quote, and over-approximating only keeps more defs verbatim.
% -spec xao_mg_walk(list(any()), any()) -> boolean().
xao_mg_walk(Stk, Macros) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xao_mg_walk(al_cdr(Stk), Macros);
                false -> case ((al_car(E) =:= 'pack-dyn') andalso al_pairp(al_cdr(E))) of
                    true -> xao_mg_walk(xao_mg_push_elems(al_cdr(al_cdr(E)), al_cdr(Stk)), Macros);
                    false -> case (is_atom(al_car(E)) andalso maps:is_key(al_car(E), Macros)) of
                        true -> true;
                        false -> xao_mg_walk(xao_mg_push_elems(E, al_cdr(Stk)), Macros)
                    end
                end
            end
    end.

%% Push proper list elements onto the macro-guard traversal stack.
% -spec xao_mg_push_elems(any(), list(any())) -> list(any()).
xao_mg_push_elems(L, Stk) ->
    case (is_list(L) andalso L =/= []) of
        true -> xao_mg_push_elems(al_cdr(L), al_cons(al_car(L), Stk));
        false -> Stk
    end.

%% Module form shape the optimizer recurses into (shared by the optimizer, the protect pass and the restore pass).
% -spec xao_opt_module_form_p(any()) -> boolean().
xao_opt_module_form_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        (al_car(F) =:= module) andalso
        (xao_proper_list_len(F) >= 2) andalso
        is_atom(al_car(al_cdr(F)))).

%% Trait declaration shape `(trait (TraitName tyvar ...) member-spec ...)` (Wave-T9C, and the Wave-T15 N-ary and
%% associated-type forms): recognized only so the form is kept verbatim and its method names shadow same-named
%% builtins. Any other `trait` form makes the guarded entry keep the whole program verbatim.
% -spec xao_opt_trait_form_p(any()) -> boolean().
xao_opt_trait_form_p(F) ->
    xao_t15_trait_form_p(F).

%% Concrete impl shape `(impl (TraitName T1 ... Tn) member ...)` the optimizer recurses into (shared by the optimizer,
%% defun counting, the protect pass and the restore pass); each implemented type may be any type name, builtins
%% included, or a container application such as `(list i64)`. The Wave-T15 shared rule keeps it apart from the
%% parameterized shape.
% -spec xao_opt_impl_form_p(any()) -> boolean().
xao_opt_impl_form_p(F) ->
    xao_t15_cimpl_form_p(F).

%% Recognize an implemented type in an impl header: a plain type name or a container application such as
%% `(list i64)` or `(pair a b)`, never an empty or non-symbol-headed form.
% -spec xao_impl_type_expr_ok_p(any()) -> boolean().
xao_impl_type_expr_ok_p(Ty) ->
    case xao_non_nil_sym_p(Ty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(Ty) andalso Ty =/= []) of
                true ->
                    case al_truthy(xao_proper_list_p(Ty)) of
                        true ->
                            case al_pairp(al_cdr(Ty)) of true -> xao_non_nil_sym_p(al_car(Ty)); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Parameterized impl shape `(impl (a (b Trait ...) ...) (TraitName P1 ... Pn) member ...)`: the variable list (bare
%% or trait-bounded) precedes the applied head. Recognized so its members optimize like a plain impl's while the
%% variable list and head are reprinted verbatim; the Wave-T15 shared rule keeps it apart from the concrete shape.
% -spec xao_opt_param_impl_form_p(any()) -> boolean().
xao_opt_param_impl_form_p(F) ->
    xao_t15_pimpl_form_p(F).

%% Member forms of a recognized impl block: a parameterized impl carries its constraint list and applied head type
%% before the members, a plain Wave-T9C impl only its `(Trait Type)` header.
xao_impl_member_forms(F) ->
    case al_truthy(xao_opt_param_impl_form_p(F)) of
        true -> al_cdr(al_cdr(al_cdr(F)));
        false -> al_cdr(al_cdr(F))
    end.

%% Defun form shape the per-defun optimizer accepts, shared by the top-level branch, impl members and defun counting.
% -spec xao_opt_defun_form_p(any()) -> boolean().
xao_opt_defun_form_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xao_defun_head_p(al_car(F))) of
                true ->
                    case (xao_proper_list_len(F) >= 4) of
                        true ->
                            case al_truthy(xao_fn_hdr_valid_p(al_car(al_cdr(F)))) of
                                true ->
                                    xao_proper_list_p(al_nth(2, F));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Def form the optimizer would rewrite whose tail mentions a known macro call, so it must be kept verbatim.
% -spec xao_mg_guarded_def_p(any(), any()) -> boolean().
xao_mg_guarded_def_p(F, Macros) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xao_defun_head_p(al_car(F))) of
                true ->
                    case (xao_proper_list_len(F) >= 4) of
                        true ->
                            case al_truthy(xao_fn_hdr_valid_p(al_car(al_cdr(F)))) of
                                true ->
                                    case al_truthy(xao_proper_list_p(al_nth(2, F))) of
                                        true ->
                                            xao_mg_walk(al_cdr(al_cdr(al_cdr(F))), Macros);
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

%% Swap each guarded def for a same-header placeholder with an atom body (never rewritten, still shadows its name);
%% returns (values forms count). Nothing in-band marks it: the restore pass matches forms by position.
% -spec xao_mg_protect_loop(list(any()), any(), list(any()), integer()) -> {list(any()), integer()}.
xao_mg_protect_loop(Forms, Macros, Acc, N) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, lists:reverse(Acc), N};
        false ->
            F = al_car(Forms),
            case al_truthy(xao_opt_module_form_p(F)) of
                true -> {values, Sub, N2} = xao_mg_protect_loop(al_cdr(al_cdr(F)), Macros, nil, N),
                xao_mg_protect_loop(
                    al_cdr(Forms),
                    Macros,
                    al_cons([module | al_cons(al_car(al_cdr(F)), Sub)], Acc),
                    N2
                );
                false -> case al_truthy(xao_opt_impl_form_p(F)) of
                    true -> {values, Sub_1, N2_1} = xao_mg_protect_loop(al_cdr(al_cdr(F)), Macros, nil, N),
                    xao_mg_protect_loop(
                        al_cdr(Forms),
                        Macros,
                        al_cons([impl | al_cons(al_car(al_cdr(F)), Sub_1)], Acc),
                        N2_1
                    );
                    false -> case al_truthy(xao_opt_param_impl_form_p(F)) of
                        true -> {values, Sub_2, N2_2} = xao_mg_protect_loop(al_cdr(al_cdr(al_cdr(F))), Macros, nil, N),
                        xao_mg_protect_loop(
                            al_cdr(Forms),
                            Macros,
                            al_cons([impl | [al_car(al_cdr(F)) | al_cons(al_nth(2, F), Sub_2)]], Acc),
                            N2_2
                        );
                        false -> case al_truthy(xao_mg_guarded_def_p(F, Macros)) of
                            true -> xao_mg_protect_loop(
                                al_cdr(Forms),
                                Macros,
                                al_cons([al_car(F), al_car(al_cdr(F)), al_nth(2, F), nil], Acc),
                                al_wrap((N + 1))
                            );
                            false -> xao_mg_protect_loop(al_cdr(Forms), Macros, al_cons(F, Acc), N)
                        end
                    end
                end
            end
    end.

%% Walk original and optimized forms in lockstep (the optimizer keeps form count and order), putting every guarded
%% def back verbatim; returns (ok . forms), ok = nil on any shape mismatch so the caller can fail closed.
% -spec xao_mg_restore_loop(list(any()), list(any()), any(), list(any())) -> {boolean(), any()}.
xao_mg_restore_loop(Forms, Oforms, Macros, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> case (Oforms =:= nil orelse Oforms =:= []) of
            true -> al_cons(true, lists:reverse(Acc));
            false -> [nil]
        end;
        false -> case (not (is_list(Oforms) andalso Oforms =/= [])) of
            true -> [nil];
            false -> F = al_car(Forms),
            Of = al_car(Oforms),
            case al_truthy(xao_opt_module_form_p(F)) of
                true -> case ((is_list(Of) andalso Of =/= []) andalso
                    (al_car(Of) =:= module) andalso
                    al_pairp(al_cdr(Of)) andalso
                    (al_car(al_cdr(Of)) =:= al_car(al_cdr(F)))) of
                    true ->
                        Sub = xao_mg_restore_loop(al_cdr(al_cdr(F)), al_cdr(al_cdr(Of)), Macros, nil),
                        case al_truthy(al_car(Sub)) of
                            true ->
                                xao_mg_restore_loop(
                                    al_cdr(Forms),
                                    al_cdr(Oforms),
                                    Macros,
                                    al_cons([module | al_cons(al_car(al_cdr(F)), al_cdr(Sub))], Acc)
                                );
                            false -> Sub
                        end;
                    false -> [nil]
                end;
                false -> case al_truthy(xao_opt_impl_form_p(F)) of
                    true -> case ((is_list(Of) andalso Of =/= []) andalso
                        (al_car(Of) =:= impl) andalso
                        al_pairp(al_cdr(Of)) andalso
                        (al_car(al_cdr(Of)) =:= al_car(al_cdr(F)))) of
                        true ->
                            Sub_1 = xao_mg_restore_loop(al_cdr(al_cdr(F)), al_cdr(al_cdr(Of)), Macros, nil),
                            case al_truthy(al_car(Sub_1)) of
                                true ->
                                    xao_mg_restore_loop(
                                        al_cdr(Forms),
                                        al_cdr(Oforms),
                                        Macros,
                                        al_cons([impl | al_cons(al_car(al_cdr(F)), al_cdr(Sub_1))], Acc)
                                    );
                                false -> Sub_1
                            end;
                        false -> [nil]
                    end;
                    false -> case al_truthy(xao_opt_param_impl_form_p(F)) of
                        true -> case ((is_list(Of) andalso Of =/= []) andalso
                            (al_car(Of) =:= impl) andalso
                            (xao_proper_list_len(Of) >= 3) andalso
                            (al_car(al_cdr(Of)) =:= al_car(al_cdr(F))) andalso
                            (al_nth(2, Of) =:= al_nth(2, F))) of
                            true ->
                                Sub_2 = xao_mg_restore_loop(al_cdr(al_cdr(al_cdr(F))), al_cdr(al_cdr(al_cdr(Of))), Macros, nil),
                                case al_truthy(al_car(Sub_2)) of
                                    true ->
                                        xao_mg_restore_loop(
                                            al_cdr(Forms),
                                            al_cdr(Oforms),
                                            Macros,
                                            al_cons([impl | [al_car(al_cdr(F)) | al_cons(al_nth(2, F), al_cdr(Sub_2))]], Acc)
                                        );
                                    false -> Sub_2
                                end;
                            false -> [nil]
                        end;
                        false -> case al_truthy(xao_mg_guarded_def_p(F, Macros)) of
                            true -> xao_mg_restore_loop(al_cdr(Forms), al_cdr(Oforms), Macros, al_cons(F, Acc));
                            false -> xao_mg_restore_loop(al_cdr(Forms), al_cdr(Oforms), Macros, al_cons(Of, Acc))
                        end
                    end
                end
            end
        end
    end.

%% Top-level forms that can only define/declare something by themselves.  ANY other top-level form is a
%% macro call (or unknown form) that may itself generate defmacro/def forms alien-opt cannot see, so the whole file
%% then falls back to strict mode (every call head must be a core form/builtin or defined by a literal def here).
% -spec xao_mg_decl_head_p(atom()) -> boolean().
xao_mg_decl_head_p(Hd) ->
    case xao_defun_head_p(Hd) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Hd =:= defmacro) orelse
                (Hd =:= defstruct) orelse
                (Hd =:= struct) orelse
                (Hd =:= data) orelse
                (Hd =:= newtype) orelse
                (Hd =:= type) orelse
                (Hd =:= module) orelse
                (Hd =:= import) orelse
                (Hd =:= export) orelse
                (Hd =:= trait) orelse
                (Hd =:= impl))
    end.

%% Test whether a form mentions a given symbol anywhere in its tree, vectors included (used to spot macro-generating
%% macros).
% -spec xao_mg_mentions_p(list(any()), atom()) -> boolean().
xao_mg_mentions_p(Stk, Sym) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            case (is_list(E) andalso E =/= []) of
                true -> xao_mg_mentions_p([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))], Sym);
                false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                    true -> xao_mg_mentions_p(xao_push_vec_elems(E, al_wrap((al_len(E) - 1)), al_cdr(Stk)), Sym);
                    false -> case (E =:= Sym) of
                        true -> true;
                        false -> xao_mg_mentions_p(al_cdr(Stk), Sym)
                    end
                end
            end
    end.

%% Every symbol atom under the forms, vectors included (an unquote inside a quasiquoted #(...) is code), is a possible
%% generated macro name.
% -spec xao_mg_add_atoms(list(any()), xao_sym_set()) -> xao_sym_set().
xao_mg_add_atoms(Stk, M) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> M;
        false ->
            E = al_car(Stk),
            case (is_list(E) andalso E =/= []) of
                true -> xao_mg_add_atoms([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))], M);
                false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                    true -> xao_mg_add_atoms(xao_push_vec_elems(E, al_wrap((al_len(E) - 1)), al_cdr(Stk)), M);
                    false -> case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
                        true -> xao_mg_add_atoms(al_cdr(Stk), al_put(M, E, true));
                        false -> xao_mg_add_atoms(al_cdr(Stk), M)
                    end
                end
            end
    end.

%% Returns (cons strict-p macro-map). A form headed by a known macro is a macro call even when its name is a declaration
%% keyword the compiler does not reserve for macros (`type`), so it makes the file strict.
% -spec xao_mg_scan_toplevel(list(any()), boolean(), xao_sym_set()) -> {boolean(), xao_sym_set()}.
xao_mg_scan_toplevel(Forms, Strict, M) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Strict, M);
        false ->
            F = al_car(Forms),
            case (not (is_list(F) andalso F =/= [])) of
                true -> xao_mg_scan_toplevel(al_cdr(Forms), Strict, M);
                false -> case (is_atom(al_car(F)) andalso (al_car(F) =:= module) andalso al_truthy(xao_proper_list_p(F))) of
                    true -> R = xao_mg_scan_toplevel(al_cdr(al_cdr(F)), Strict, M),
                    xao_mg_scan_toplevel(al_cdr(Forms), al_car(R), al_cdr(R));
                    false -> case (is_atom(al_car(F)) andalso
                        (al_car(F) =:= impl) andalso
                        (not maps:is_key(al_car(F), M)) andalso
                        al_truthy(xao_proper_list_p(F))) of
                        true -> R_1 = xao_mg_scan_toplevel(xao_t15_drop_assoc_bindings(xao_impl_member_forms(F)), Strict, M),
                        xao_mg_scan_toplevel(al_cdr(Forms), al_car(R_1), al_cdr(R_1));
                        false -> case (is_atom(al_car(F)) andalso
                            al_truthy(xao_mg_decl_head_p(al_car(F))) andalso
                            (not maps:is_key(al_car(F), M))) of
                            true -> xao_mg_scan_toplevel(
                                al_cdr(Forms),
                                case Strict of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case (al_car(F) =:= defmacro) of
                                            true ->
                                                xao_mg_mentions_p([al_cdr(F)], defmacro);
                                            false -> nil
                                        end
                                end,
                                M
                            );
                            false -> xao_mg_scan_toplevel(al_cdr(Forms), true, xao_mg_add_atoms([F], M))
                        end
                    end
                end
            end
    end.

%% Iterative O(1)-stack check whether `(module ...)` nesting exceeds max-depth (fail-closed guard against O(D^3) nested-module DoS).
% local
% -spec xao_mod_depth_work(list({list(any()), integer()}), integer()) -> boolean().
xao_mod_depth_work(Stk, MaxD) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            It = al_car(Stk),
            Forms = al_car(It),
            D = al_cdr(It),
            Rest = al_cdr(Stk),
            case (not (is_list(Forms) andalso Forms =/= [])) of
                true -> xao_mod_depth_work(Rest, MaxD);
                false ->
                    F = al_car(Forms),
                    Tail = al_cdr(Forms),
                    case ((is_list(F) andalso F =/= []) andalso
                        (al_car(F) =:= module) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_truthy(xao_proper_list_p(F))) of
                        true ->
                            case (D >= MaxD) of
                                true -> true;
                                false ->
                                    xao_mod_depth_work(
                                        al_cons(al_cons(al_cdr(al_cdr(F)), al_wrap((D + 1))), case (is_list(Tail) andalso Tail =/= []) of
                                            true -> al_cons(al_cons(Tail, D), Rest);
                                            false -> Rest
                                        end),
                                        MaxD
                                    )
                            end;
                        false ->
                            xao_mod_depth_work(
                                case (is_list(Tail) andalso Tail =/= []) of
                                    true -> al_cons(al_cons(Tail, D), Rest);
                                    false -> Rest
                                end,
                                MaxD
                            )
                    end
            end
    end.

%% True when any `(module ...)` chain in `forms` nests deeper than 16 levels.
% -spec xao_mod_depth_exceeded_p(list(any())) -> boolean().
xao_mod_depth_exceeded_p(Forms) ->
    xao_mod_depth_work([al_cons(Forms, 0)], 16).

%% Iterative O(1)-stack defun counter across top-level, module, and impl forms (avoids stack overflow on deep nesting).
% local
% -spec xao_count_defuns_work(list(list(any())), integer()) -> integer().
xao_count_defuns_work(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Forms = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not (is_list(Forms) andalso Forms =/= [])) of
                true -> xao_count_defuns_work(Rest, Acc);
                false ->
                    F = al_car(Forms),
                    Tail = al_cdr(Forms),
                    R1 = case (is_list(Tail) andalso Tail =/= []) of
                        true -> al_cons(Tail, Rest);
                        false -> Rest
                    end,
                    case ((is_list(F) andalso F =/= []) andalso
                        (al_car(F) =:= module) andalso
                        (xao_proper_list_len(F) >= 2) andalso
                        is_atom(al_car(al_cdr(F)))) of
                        true -> xao_count_defuns_work(al_cons(al_cdr(al_cdr(F)), R1), Acc);
                        false -> case al_truthy(xao_opt_impl_form_p(F)) of
                            true -> xao_count_defuns_work(al_cons(al_cdr(al_cdr(F)), R1), Acc);
                            false -> case al_truthy(xao_opt_param_impl_form_p(F)) of
                                true -> xao_count_defuns_work(al_cons(al_cdr(al_cdr(al_cdr(F))), R1), Acc);
                                false -> case al_truthy(xao_opt_defun_form_p(F)) of
                                    true -> xao_count_defuns_work(R1, al_wrap((Acc + 1)));
                                    false -> xao_count_defuns_work(R1, Acc)
                                end
                            end
                        end
                    end
            end
    end.

%% Count valid defun forms at top level and inside modules and impls, parameterized impls included (for fail-closed
%% stats when imports are unresolved).
% -spec xao_count_defuns(list(any()), integer()) -> integer().
xao_count_defuns(Forms, Acc) ->
    xao_count_defuns_work([Forms], Acc).

%% Resolve imports across dir and repeatable lib-dirs once for the guard and the ->> check:
%% #(macros unresolved-p mod-exports ext-top-shadow ext-strict-p mod-tdecls).
%% Fails closed in O(N) time and O(1) stack if `(module ...)` nesting exceeds 16 levels.
% !caps: (!fs-ro !try)
% -spec xao_mg_resolve(list(any()), string(), xao_str_list()) -> list().
xao_mg_resolve(Forms, Dir, LibDirs) ->
    case al_truthy(xao_mod_depth_exceeded_p(Forms)) of
        true -> al_vec([#{}, true, #{}, #{}, true, #{}]);
        false ->
            M0 = xao_mg_collect(Forms, nil, nil, #{}),
            Me0 = xao_collect_mod_exports_with_imps(Forms, xao_collect_mod_exports(Forms, #{})),
            {values, M1, Unres, ModExps, ExtTop, ExtStrict, _Vis, ModTdecls, _Pc} = xao_mg_import_loop_t(
                xao_mg_imports(Forms, nil),
                Forms,
                al_cons(Dir, LibDirs),
                M0,
                nil,
                Me0,
                #{},
                nil,
                #{},
                #{},
                #{}
            ),
            al_vec([M1, Unres, ModExps, ExtTop, ExtStrict, ModTdecls])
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

