% [Alien pure view (erlang) | 51 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_erl_render_decreases/4, xar_erl_fmt_spec_params/2, xar_erl_has_any_type_p/1, xar_erl_render_defun/7, xar_erl_struct_field_pairs/3, xar_erl_pair_cdrs/2, xar_erl_struct_ctor_args/4, xar_erl_struct_field_helpers/8, xar_erl_render_struct/5, xar_erl_data_var_type/4, xar_erl_data_field_types/5, xar_erl_data_variants_types/5, xar_erl_tparams_vars/2, xar_erl_render_data/5, xar_erl_prim_type_p/1, xar_erl_builtin_type_set/0, xar_erl_tparams_dup_p/2, xar_erl_tvar_used_list_p/2, xar_erl_tvar_used_p/2, xar_erl_alias_tparams_vars/3, xar_erl_type_safe_list_p/5, xar_erl_type_safe_p/5, xar_erl_collect_type_aliases_loop/8, xar_erl_filter_safe_once/5, xar_erl_compute_safe_types/3, xar_erl_finalize_safe_types/4, xar_erl_render_type_alias/6, xar_erl_env_apply_import/3, xar_erl_render_forms_loop/12, xar_erl_helpers_used/1, xar_erl_render_helpers/1, xar_erl_trait_ptys/5, xar_erl_trait_callbacks/6, xar_erl_render_trait/5, xar_erl_trait_supers_note/3, xar_erl_trait_defaults_note/3, xar_erl_vec_elem_guard/3, xar_erl_impl_resolve_tkey/3, xar_erl_adt_tag_checks/4, xar_erl_struct_key_atom/3, xar_erl_type_guard/4, xar_erl_split_guarded/6, xar_erl_order_impls/4, xar_erl_param_vars/2, xar_erl_dispatch_clauses/10, xar_erl_trait_dispatchers/6, xar_erl_render_impl_defs/5, xar_erl_stub_def_p/2, xar_erl_render_impl/5, xar_render_erl_program_docs/4, xar_render_erl_program/3]).

%% Render termination `(decreases ...)` measures as indented `% decreases:` comments inside Erlang function bodies.
xar_erl_render_decreases(Decs, Env, Stbl, Acc) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Es, _U} = xar_erl_expr(al_car(Decs), Env, Stbl, nil, 0),
            xar_erl_render_decreases(
                al_cdr(Decs),
                Env,
                Stbl,
                al_cons(("    % decreases: " ++ xar_sanitize_comment(Es, nil) ++ "\n"), Acc)
            )
    end.

%% Format parameter type annotations into a comma-separated Erlang `-spec` argument list, defaulting untyped slots to `any()`.
xar_erl_fmt_spec_params(Ptypes, Acc) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            xar_erl_fmt_spec_params(
                al_cdr(Ptypes),
                al_cons(case al_null(al_car(Ptypes)) of
                    true -> "any()";
                    false -> al_car(Ptypes)
                end, Acc)
            )
    end.

%% Check whether at least one parameter carries a type annotation so `-spec` comments are emitted only when typed.
xar_erl_has_any_type_p(Ptypes) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> nil;
        false -> case (not al_null(al_car(Ptypes))) of
            true -> true;
            false -> xar_erl_has_any_type_p(al_cdr(Ptypes))
        end
    end.

%% Render a `def`/`defun`/`def-`/`defmacro` as an Erlang function clause with docblocks, `-spec` comments, contracts, and `Result` postcondition checks.
xar_erl_render_defun(Form, IsLocal, IsMacro, Env0, Stbl, Doc, Annotate) ->
    {values, _FnSym, RawFn, Tparams0} = xar_split_fn_hdr(al_car(al_cdr(Form))),
    {values, TparamsAll, Evars} = xar_partition_tparams(Tparams0),
    Lenvs = xar_t12_len_tparams(Form, TparamsAll),
    Tparams = xar_t12_strip_len_tps(TparamsAll, Lenvs, nil),
    RawPs = al_car(al_cdr(al_cdr(Form))),
    Params = xar_append_fast(
        xar_t15_erl_where_params(al_car(al_cdr(Form))),
        case al_truthy(xar_proper_list_p(RawPs)) of
            true -> RawPs;
            false -> nil
        end
    ),
    Rest = al_cdr(al_cdr(al_cdr(Form))),
    Kw = xar_erl_env_kw(Env0),
    Cm = xar_erl_env_curmod(Env0),
    FnName = xar_erl_flat_fn_name(RawFn, Cm, Kw, Stbl),
    ModCtx = xar_env_to_mod_ctx(xar_env_with_mod(xar_env_empty("py"), Cm, xar_erl_env_aliases(Env0), xar_erl_env_unqual(Env0))),
    Tpset = xar_t12_tpset_with_lens(
        case (Tparams =:= nil orelse Tparams =:= []) of
            true -> nil;
            false -> xar_tparam_strs_to_set(Tparams, #{})
        end,
        Lenvs
    ),
    Evset = case (Evars =:= nil orelse Evars =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Evars, #{})
    end,
    StblTp = xar_stbl_with_evset(xar_stbl_with_tpset(Stbl, Tpset), Evset),
    Ann = case al_truthy(Annotate) of
        true -> xar_erl_annotate_line(Form);
        false -> ""
    end,
    {values, HasRet, RawRet, HasCap, CapSpec, Reqs0, Ens0, Decs, Body} = xar_split_defun_parts_ev(Rest, Evset),
    {values, RetTyExpr, HasRpred, Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, StblTp, Tpset, ModCtx);
        false -> {values, nil, nil, nil}
    end,
    FnEnv0 = xar_erl_env_make(
        #{},
        #{},
        Kw,
        Cm,
        xar_erl_env_aliases(Env0),
        xar_erl_env_unqual(Env0),
        xar_erl_env_funs(Env0),
        xar_erl_env_vars(Env0)
    ),
    {values, Pnames, Ptypes, ParamReqs, UniqPs, Env1} = xar_erl_bind_params_ex(Params, IsMacro, FnEnv0, StblTp, nil, nil, nil, nil),
    Reqs = xar_append_fast(ParamReqs, Reqs0),
    Ens = case al_truthy(HasRpred) of
        true -> al_cons(Rpred, Ens0);
        false -> Ens0
    end,
    RetTy = case al_truthy(HasRet) of
        true -> xar_erl_render_type(RetTyExpr, Env1, StblTp, Tpset);
        false -> nil
    end,
    UniqAll = case (al_truthy(HasRet) andalso al_truthy(xar_ty_is_unique_p(RetTyExpr))) of
        true -> xar_append_fast(UniqPs, [("-> " ++ al_str(RetTyExpr))]);
        false -> UniqPs
    end,
    SpecCmt = case (al_truthy(HasRet) orelse al_truthy(xar_erl_has_any_type_p(Ptypes))) of
        true ->
            ("% -spec " ++ FnName ++ "(" ++ xar_erl_fmt_spec_params(Ptypes, nil) ++ ") -> " ++ case al_truthy(HasRet) of
    true -> RetTy;
    false -> "any()"
end ++ ".\n");
        false -> ""
    end,
    Bounds = xar_tparam_bounds(Tparams, xar_hdr_constraints(al_car(al_cdr(Form))), nil),
    Benv = al_vec([#{}, #{}, Kw, Cm, xar_erl_env_aliases(Env0), xar_erl_env_unqual(Env0)]),
    ReqCmt = (case al_truthy(xar_any_bounds_p(Bounds)) of
    true ->
        ("% requires: " ++ xar_sanitize_comment(
    xar_bounds_note_in(xar_pascal_tparams(Tparams, Kw, nil), Bounds, Benv, Stbl, Kw, "py", nil),
    nil
) ++ "\n");
    false -> ""
end ++ xar_t15_erl_where_comment(al_car(al_cdr(Form)), Env1, StblTp)),
    LocCmt = case al_truthy(IsMacro) of
        true -> "% @macro\n";
        false -> case al_truthy(IsLocal) of
            true -> "% local\n";
            false -> ""
        end
    end,
    CapS = case al_truthy(HasCap) of
        true -> xar_fmt_cap_spec(CapSpec);
        false -> case (not (Evars =:= nil orelse Evars =:= [])) of
            true -> string_join(Evars, " ");
            false -> nil
        end
    end,
    CapCmt = case (CapS =:= nil orelse CapS =:= []) of
        true -> "";
        false -> ("% !caps: " ++ xar_sanitize_comment(CapS, nil) ++ "\n")
    end,
    UniqCmt = case (UniqAll =:= nil orelse UniqAll =:= []) of
        true -> "";
        false -> ("% !unique: " ++ xar_sanitize_comment(string_join(UniqAll, ", "), nil) ++ "\n")
    end,
    BorCmt = xar_t21_bor_comment(Params, Pnames, "% &borrow: "),
    DecS = xar_erl_render_decreases(Decs, Env1, StblTp, nil),
    {values, ReqLines, U1} = xar_erl_render_asserts(Reqs, "requires", Env1, StblTp, nil),
    Env2 = xar_erl_env_with_used(Env1, U1),
    ReqPfx = case (ReqLines =:= nil orelse ReqLines =:= []) of
        true -> "";
        false -> (string_join(ReqLines, ",\n") ++ ",\n")
    end,
    case (Ens =:= nil orelse Ens =:= []) of
        true ->
            {values, Bstr, _U2} = xar_erl_render_body(Body, Env2, StblTp, true, 1),
            (Ann ++ Doc ++ LocCmt ++ CapCmt ++ UniqCmt ++ BorCmt ++ ReqCmt ++ SpecCmt ++ FnName ++ "(" ++ string_join(Pnames, ", ") ++ ") ->\n" ++ DecS ++ ReqPfx ++ "    " ++ Bstr ++ ".\n\n");
        false ->
            {values, Rvar, Env3} = xar_erl_fresh_tmp("Result", Env2),
            {values, Bstr_1, U2} = xar_erl_render_body(Body, Env3, StblTp, nil, 1),
            EnsEnv = xar_erl_env_make(
                al_put(xar_erl_env_rmap(Env3), "result", Rvar),
                U2,
                Kw,
                Cm,
                xar_erl_env_aliases(Env3),
                xar_erl_env_unqual(Env3),
                xar_erl_env_funs(Env3),
                xar_erl_env_vars(Env3)
            ),
            {values, EnsLines, _U3} = xar_erl_render_asserts(Ens, "ensures", EnsEnv, StblTp, nil),
            (Ann ++ Doc ++ LocCmt ++ CapCmt ++ UniqCmt ++ BorCmt ++ ReqCmt ++ SpecCmt ++ FnName ++ "(" ++ string_join(Pnames, ", ") ++ ") ->\n" ++ DecS ++ ReqPfx ++ "    " ++ Rvar ++ " = " ++ Bstr_1 ++ ",\n" ++ string_join(EnsLines, ",\n") ++ ",\n" ++ "    " ++ Rvar ++ ".\n\n")
    end.

%% Struct -> -record(name, {f1, f2}). + non-colliding make_/p/getter/with_ helpers
%% Collect `(raw-field-str . mangled-field-atom)` pairs so getters/updaters derive names from raw
%% Alien field spellings while record patterns match the mangled Erlang field atoms.
xar_erl_struct_field_pairs(Fields, Kw, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, Fsym, _Ht, _Ty} = xar_split_typed_item(al_car(Fields)),
            Raw = al_str(Fsym),
            xar_erl_struct_field_pairs(
                al_cdr(Fields),
                Kw,
                al_cons(al_cons(Raw, xar_erl_atom_ident(Raw, Kw)), Acc)
            )
    end.

%% Extract the mangled Erlang field atom list from `(raw . atom)` struct field pairs.
xar_erl_pair_cdrs(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_erl_pair_cdrs(al_cdr(Ps), al_cons(al_cdr(al_car(Ps)), Acc))
    end.

%% Build deduplicated Erlang constructor variable names and `field = Var` record initializer pairs from
%% a struct's field atoms so distinct fields like `a-1` and `a1` never collide in the head pattern.
xar_erl_struct_ctor_args(Fatoms, Used, AccV, AccP) ->
    case (Fatoms =:= nil orelse Fatoms =:= []) of
        true -> {values, lists:reverse(AccV), lists:reverse(AccP)};
        false ->
            Fa = al_car(Fatoms),
            Base = xar_erl_var_base(Fa),
            Vn = case maps:is_key(Base, Used) of
                true -> xar_erl_fresh_var_loop(Base, 1, Used);
                false -> Base
            end,
            xar_erl_struct_ctor_args(
                al_cdr(Fatoms),
                al_put(Used, Vn, true),
                al_cons(Vn, AccV),
                al_cons((Fa ++ " = " ++ Vn), AccP)
            )
    end.

%% Emit non-colliding per-field record getter and functional-update (`with_`) helper functions for an
%% Erlang `-record`, deriving function names from raw Alien field names and threading `seen`.
xar_erl_struct_field_helpers(Rname, Sraw, Curmod, Fentries, Kw, Stbl, Seen, Acc) ->
    case (Fentries =:= nil orelse Fentries =:= []) of
        true -> {values, bytes_concat(lists:reverse(Acc)), Seen};
        false ->
            Fraw = al_car(al_car(Fentries)),
            Fa = al_cdr(al_car(Fentries)),
            Gfn = xar_erl_flat_fn_name((Sraw ++ "-" ++ Fraw), Curmod, Kw, Stbl),
            Wfn = xar_erl_flat_fn_name((Sraw ++ "-with-" ++ Fraw), Curmod, Kw, Stbl),
            Gkey = ("__def_" ++ Gfn ++ "/1"),
            Wkey = ("__def_" ++ Wfn ++ "/2"),
            HasG = maps:is_key(Gkey, Seen),
            Gline = case al_truthy(HasG) of
                true -> "";
                false -> (Gfn ++ "(#" ++ Rname ++ "{" ++ Fa ++ " = Val}) -> Val.\n")
            end,
            Seen1 = case al_truthy(HasG) of
                true -> Seen;
                false -> al_put(Seen, Gkey, true)
            end,
            HasW = maps:is_key(Wkey, Seen1),
            Wline = case al_truthy(HasW) of
                true -> "";
                false -> (Wfn ++ "(Rec, Val) -> Rec#" ++ Rname ++ "{" ++ Fa ++ " = Val}.\n")
            end,
            Seen2 = case al_truthy(HasW) of
                true -> Seen1;
                false -> al_put(Seen1, Wkey, true)
            end,
            xar_erl_struct_field_helpers(
                Rname,
                Sraw,
                Curmod,
                al_cdr(Fentries),
                Kw,
                Stbl,
                Seen2,
                al_cons((Gline ++ Wline), Acc)
            )
    end.

%% Render `(struct ...)` / `(defstruct ...)` as an Erlang `-record(...)` declaration plus non-colliding
%% `make_*`, `*_p`, getter, and updater helpers (giving a field named `p` priority over `s_p/1` as in Alien).
xar_erl_render_struct(Form, Env, Stbl, Doc, Annotate) ->
    {values, _Ssym, SnameRaw, Tparams0} = xar_split_type_hdr(al_car(al_cdr(Form))),
    {values, Tparams, _Evs} = xar_partition_tparams(Tparams0),
    Kw = xar_erl_env_kw(Env),
    Cm = xar_erl_env_curmod(Env),
    Rname = xar_erl_flat_fn_name(SnameRaw, Cm, Kw, Stbl),
    ModCtx = xar_env_to_mod_ctx(xar_env_with_mod(xar_env_empty("py"), Cm, xar_erl_env_aliases(Env), xar_erl_env_unqual(Env))),
    Tpset = xar_tparam_strs_to_set(Tparams, #{}),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams0),
    Fields = xar_struct_fields_ctx(Form, StblTp, Tpset, ModCtx),
    Fentries = xar_erl_struct_field_pairs(Fields, Kw, nil),
    Fatoms = xar_erl_pair_cdrs(Fentries, nil),
    Ann = case al_truthy(Annotate) of
        true -> xar_erl_annotate_line(Form);
        false -> ""
    end,
    RecDecl = (Ann ++ Doc ++ "-record(" ++ Rname ++ ", {" ++ string_join(Fatoms, ", ") ++ "}).\n\n"),
    Funs = xar_erl_env_funs(Env),
    Nfields = xar_proper_list_len(Fatoms),
    MkFn = xar_erl_flat_fn_name(("make-" ++ SnameRaw), Cm, Kw, Stbl),
    PFn = xar_erl_flat_fn_name((SnameRaw ++ "-p"), Cm, Kw, Stbl),
    MkKey = ("__def_" ++ MkFn ++ "/" ++ al_str(Nfields)),
    PKey = ("__def_" ++ PFn ++ "/1"),
    {values, Vargs, Fpairs} = xar_erl_struct_ctor_args(Fatoms, #{}, nil, nil),
    HasMk = maps:is_key(MkKey, Funs),
    MkLine = case al_truthy(HasMk) of
        true -> "";
        false -> (MkFn ++ "(" ++ string_join(Vargs, ", ") ++ ") -> #" ++ Rname ++ "{" ++ string_join(Fpairs, ", ") ++ "}.\n")
    end,
    Seen1 = case al_truthy(HasMk) of
        true -> Funs;
        false -> al_put(Funs, MkKey, true)
    end,
    {values, Flines, Seen2} = xar_erl_struct_field_helpers(Rname, SnameRaw, Cm, Fentries, Kw, Stbl, Seen1, nil),
    HasP = maps:is_key(PKey, Seen2),
    PLine = case al_truthy(HasP) of
        true -> "";
        false -> (PFn ++ "(X) -> is_record(X, " ++ Rname ++ ").\n")
    end,
    Seen3 = case al_truthy(HasP) of
        true -> Seen2;
        false -> al_put(Seen2, PKey, true)
    end,
    Hblock = (MkLine ++ PLine ++ Flines),
    {values, RecDecl, case (al_len(Hblock) =:= 0) of
    true -> "";
    false -> (Hblock ++ "\n")
end, Seen3}.

%% Data ADT -> tagged tuple -type comment/spec
xar_erl_data_var_type(V, Env, Stbl, Tpset) ->
    Kw = xar_erl_env_kw(Env),
    case is_atom(V) of
        true -> ("{" ++ xar_erl_adt_tag(al_str(V), Kw) ++ "}");
        false -> case (not (is_list(V) andalso V =/= [])) of
            true -> "any()";
            false -> Vraw = al_str(al_car(V)),
            Tag = xar_erl_adt_tag(Vraw, Kw),
            Ftys = xar_erl_data_field_types(al_cdr(V), Env, Stbl, Tpset, nil),
            case (Ftys =:= nil orelse Ftys =:= []) of
                true -> ("{" ++ Tag ++ "}");
                false -> ("{" ++ Tag ++ ", " ++ string_join(Ftys, ", ") ++ "}")
            end
        end
    end.

%% Render the field types of an ADT variant into Erlang Dialyzer type strings, defaulting untyped fields to `any()`.
xar_erl_data_field_types(Fields, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, _Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            xar_erl_data_field_types(
                al_cdr(Fields),
                Env,
                Stbl,
                Tpset,
                al_cons(case al_truthy(HasTy) of
                    true -> xar_erl_render_type(Ty, Env, Stbl, Tpset);
                    false -> "any()"
                end, Acc)
            )
    end.

%% Render all variants of a `(data ...)` sum type into `{tag, ...}` Erlang tagged-tuple type expressions.
xar_erl_data_variants_types(Vs, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_erl_data_variants_types(
                al_cdr(Vs),
                Env,
                Stbl,
                Tpset,
                al_cons(xar_erl_data_var_type(al_car(Vs), Env, Stbl, Tpset), Acc)
            )
    end.

%% Convert generic type parameter names into Erlang capitalized type variables for `%% -type` comments.
xar_erl_tparams_vars(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_erl_tparams_vars(al_cdr(Tps), al_cons(xar_erl_tvar_name(al_car(Tps)), Acc))
    end.

%% Render an algebraic `(data ...)` type as a `%% -type name(Params) :: {tag, ...} | ...` tagged-tuple specification comment.
xar_erl_render_data(Form, Env, Stbl, Doc, Annotate) ->
    {values, _Tsym, TnameRaw, Tparams0} = xar_split_type_hdr(al_car(al_cdr(Form))),
    {values, Tparams, _Evs} = xar_partition_tparams(Tparams0),
    Kw = xar_erl_env_kw(Env),
    Cm = xar_erl_env_curmod(Env),
    Tatom = xar_erl_flat_fn_name(TnameRaw, Cm, Kw, Stbl),
    Tpset = xar_tparam_strs_to_set(Tparams, #{}),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams0),
    Tvars = xar_erl_tparams_vars(Tparams, nil),
    Vstrs = xar_erl_data_variants_types(al_cdr(al_cdr(Form)), Env, StblTp, Tpset, nil),
    Ann = case al_truthy(Annotate) of
        true -> xar_erl_annotate_line(Form);
        false -> ""
    end,
    Rhs = case (Vstrs =:= nil orelse Vstrs =:= []) of
        true -> "none()";
        false -> string_join(Vstrs, " | ")
    end,
    (Ann ++ Doc ++ "%% -type " ++ Tatom ++ "(" ++ string_join(Tvars, ", ") ++ ") :: " ++ Rhs ++ ".\n\n").

%% Recognize Alien primitive/container names that translate directly to built-in Erlang Dialyzer types.
xar_erl_prim_type_p(Nm) ->
    ((Nm =:= "i64") orelse
        (Nm =:= "int") orelse
        (Nm =:= "fixnum") orelse
        (Nm =:= "num") orelse
        (Nm =:= "f64") orelse
        (Nm =:= "float") orelse
        (Nm =:= "bool") orelse
        (Nm =:= "boolean") orelse
        (Nm =:= "str") orelse
        (Nm =:= "string") orelse
        (Nm =:= "slice") orelse
        (Nm =:= "sym") orelse
        (Nm =:= "symbol") orelse
        (Nm =:= "pid") orelse
        (Nm =:= "any") orelse
        (Nm =:= "val") orelse
        (Nm =:= "t") orelse
        (Nm =:= "f64-vec") orelse
        (Nm =:= "f32-vec") orelse
        (Nm =:= "i64-vec") orelse
        (Nm =:= "i32-vec") orelse
        (Nm =:= "u8-vec") orelse
        (Nm =:= "list") orelse
        (Nm =:= "vec") orelse
        (Nm =:= "vector") orelse
        (Nm =:= "pvec") orelse
        (Nm =:= "map") orelse
        (Nm =:= "pair") orelse
        (Nm =:= "tuple") orelse
        (Nm =:= "future")).

%% Return the set of built-in Erlang `name/arity` type keys that must not be redefined by user `-type` attributes.
xar_erl_builtin_type_set() ->
    xar_list_to_set(
        [
            "integer/0",
            "string/0",
            "list/0",
            "list/1",
            "map/0",
            "boolean/0",
            "term/0",
            "number/0",
            "node/0",
            "timeout/0",
            "byte/0",
            "char/0",
            "any/0",
            "none/0",
            "tuple/0",
            "atom/0",
            "float/0",
            "binary/0",
            "bitstring/0",
            "pid/0",
            "port/0",
            "reference/0",
            "function/0",
            "fun/0",
            "iolist/0",
            "iodata/0",
            "module/0",
            "mfa/0",
            "arity/0",
            "identifier/0",
            "no_return/0",
            "pos_integer/0",
            "neg_integer/0",
            "non_neg_integer/0",
            "nonempty_list/0",
            "nonempty_list/1",
            "maybe_improper_list/0",
            "maybe_improper_list/2",
            "nonempty_improper_list/2",
            "nonempty_maybe_improper_list/0",
            "nonempty_maybe_improper_list/2",
            "nonempty_string/0",
            "nonempty_binary/0",
            "nonempty_bitstring/0",
            "nil/0",
            "dynamic/0"
        ]
    ).

%% Check whether a list of type parameter names contains duplicate Erlang variable spellings.
xar_erl_tparams_dup_p(Tps, Seen) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> nil;
        false ->
            V = xar_erl_tvar_name(al_car(Tps)),
            case maps:is_key(V, Seen) of
                true -> true;
                false -> xar_erl_tparams_dup_p(al_cdr(Tps), al_put(Seen, V, true))
            end
    end.

%% Check whether a lowercased type parameter occurs anywhere inside a proper list of Alien type expressions.
xar_erl_tvar_used_list_p(Tp, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case al_truthy(xar_erl_tvar_used_p(Tp, al_car(Xs))) of
                true -> true;
                false -> xar_erl_tvar_used_list_p(Tp, al_cdr(Xs))
            end;
            false -> nil
        end
    end.

%% Check whether a lowercased type parameter is actually emitted by `xar-erl-render-type` for `ty`, matching its exact arity rules so unused Erlang `-type` params get `_`-prefixed.
xar_erl_tvar_used_p(Tp, Ty) ->
    case al_truthy(xar_t15_record_p(Ty)) of
        true -> xar_t15_erl_record_tvar_used_p(Tp, Ty);
        false -> case al_truthy(xar_t18b_dyn_type_p(Ty)) of
            true -> nil;
            false -> case is_atom(Ty) of
                true -> {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
                (Nm =:= Tp);
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                    true -> {values, _Isb_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                    Args = al_cdr(Ty),
                    case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec") orelse (Hn =:= "?")) of
                        true -> case (is_list(Args) andalso Args =/= []) of
                            true ->
                                xar_erl_tvar_used_p(Tp, al_car(Args));
                            false -> nil
                        end;
                        false -> case al_truthy(xar_str_eq2(Hn, "map", "pair")) of
                            true -> case case (is_list(Args) andalso Args =/= []) of
                                true ->
                                    xar_erl_tvar_used_p(Tp, al_car(Args));
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case al_pairp(al_cdr(Args)) of
                                                true ->
                                                    xar_erl_tvar_used_p(Tp, al_car(al_cdr(Args)));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                            false -> case al_truthy(xar_str_eq2(Hn, "values", "tuple")) of
                                true -> case al_truthy(xar_proper_list_p(Args)) of
                                    true ->
                                        xar_erl_tvar_used_list_p(Tp, Args);
                                    false -> nil
                                end;
                                false -> case (Hn =:= "future") of
                                    true -> nil;
                                    false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                        true -> case case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                case al_truthy(xar_proper_list_p(al_car(Args))) of
                                                    true ->
                                                        xar_erl_tvar_used_list_p(Tp, al_car(Args));
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                case (is_list(Args) andalso Args =/= []) of
                                                    true ->
                                                        case al_pairp(al_cdr(Args)) of
                                                            true ->
                                                                xar_erl_tvar_used_p(Tp, al_car(al_cdr(Args)));
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end
                                        end;
                                        false -> case (Hn =:= "struct") of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    case al_null(al_cdr(Args)) of true -> xar_erl_tvar_used_p(Tp, al_car(Args)); false -> nil end;
                                                false -> nil
                                            end;
                                            false -> case (Hn =:= "or") of
                                                true -> case al_truthy(xar_proper_list_p(Args)) of
                                                    true ->
                                                        xar_erl_tvar_used_list_p(Tp, Args);
                                                    false -> nil
                                                end;
                                                false -> case (Hn =:= "pid") of
                                                    true -> nil;
                                                    false -> case al_truthy(xar_proper_list_p(Args)) of
                                                        true ->
                                                            xar_erl_tvar_used_list_p(Tp, Args);
                                                        false -> nil
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Format generic type parameters for an Erlang `-type` header, mapping bare `_` to `_V` and prefixing `_` on parameters unused in the RHS so `erlc` accepts them.
xar_erl_alias_tparams_vars(Tps, Ty, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tp = al_car(Tps),
            V0 = xar_erl_tvar_name(Tp),
            V = case (al_truthy(xar_erl_tvar_used_p(Tp, Ty)) orelse ((al_len(V0) > 0) andalso (al_at(V0, 0) =:= 95))) of
                true -> V0;
                false -> ("_" ++ V0)
            end,
            xar_erl_alias_tparams_vars(al_cdr(Tps), Ty, al_cons(V, Acc))
    end.

%% Validate that every type expression in a list is safe to emit inside a real Erlang `-type` attribute.
xar_erl_type_safe_list_p(Xs, Env, Stbl, Tpset, SafeSet) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case al_truthy(xar_erl_type_safe_p(al_car(Xs), Env, Stbl, Tpset, SafeSet)) of
                true -> xar_erl_type_safe_list_p(al_cdr(Xs), Env, Stbl, Tpset, SafeSet);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check whether an Alien type expression references only built-in Erlang types, scoped type vars, and declared safe `-type` aliases.
xar_erl_type_safe_p(Ty, Env, Stbl, Tpset, SafeSet) ->
    case al_truthy(xar_t15_record_p(Ty)) of
        true -> xar_t15_erl_record_safe_p(Ty, Env, Stbl, Tpset, SafeSet);
        false -> case al_truthy(xar_t18b_dyn_type_p(Ty)) of
            true -> true;
            false -> case al_truthy(xar_t15_projection_trait(Ty, Stbl)) of
                true -> true;
                false -> case is_atom(Ty) of
                    true -> {values, Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
                    RawSym = case al_truthy(Isb) of
                        true -> al_sub(al_str(Ty), 1, al_len(al_str(Ty)));
                        false -> al_str(Ty)
                    end,
                    case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key(Nm, Tpset)) of
                        true -> true;
                        false -> case al_truthy(xar_erl_prim_type_p(Nm)) of
                            true -> true;
                            false -> {values, Tatom, IsRem} = xar_erl_resolve_type_atom(RawSym, Env, Stbl),
                            ((not al_truthy(IsRem)) andalso maps:is_key((Tatom ++ "/0"), SafeSet))
                        end
                    end;
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                        true -> {values, Isb_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                        Args = al_cdr(Ty),
                        RawHd = case al_truthy(Isb_1) of
                            true -> al_sub(al_str(al_car(Ty)), 1, al_len(al_str(al_car(Ty))));
                            false -> al_str(al_car(Ty))
                        end,
                        case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec") orelse (Hn =:= "?")) of
                            true -> case (is_list(Args) andalso Args =/= []) of
                                true -> xar_erl_type_safe_p(al_car(Args), Env, Stbl, Tpset, SafeSet);
                                false -> true
                            end;
                            false -> case al_truthy(xar_str_eq2(Hn, "map", "pair")) of
                                true -> case al_truthy(case (is_list(Args) andalso Args =/= []) of
                                    true -> xar_erl_type_safe_p(al_car(Args), Env, Stbl, Tpset, SafeSet);
                                    false -> true
                                end) of
                                    true ->
                                        case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> xar_erl_type_safe_p(al_car(al_cdr(Args)), Env, Stbl, Tpset, SafeSet);
                                            false -> true
                                        end;
                                    false -> nil
                                end;
                                false -> case al_truthy(xar_str_eq2(Hn, "values", "tuple")) of
                                    true -> case al_truthy(xar_proper_list_p(Args)) of
                                        true ->
                                            xar_erl_type_safe_list_p(Args, Env, Stbl, Tpset, SafeSet);
                                        false -> nil
                                    end;
                                    false -> case (Hn =:= "future") of
                                        true -> true;
                                        false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                            true -> case al_truthy(case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xar_proper_list_p(al_car(Args)))) of
                                                true -> xar_erl_type_safe_list_p(al_car(Args), Env, Stbl, Tpset, SafeSet);
                                                false -> true
                                            end) of
                                                true ->
                                                    case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                        true -> xar_erl_type_safe_p(al_car(al_cdr(Args)), Env, Stbl, Tpset, SafeSet);
                                                        false -> true
                                                    end;
                                                false -> nil
                                            end;
                                            false -> case (Hn =:= "struct") of
                                                true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                                    true -> xar_erl_type_safe_p(al_car(Args), Env, Stbl, Tpset, SafeSet);
                                                    false -> true
                                                end;
                                                false -> case (Hn =:= "or") of
                                                    true -> case al_truthy(xar_proper_list_p(Args)) of
                                                        true ->
                                                            xar_erl_type_safe_list_p(Args, Env, Stbl, Tpset, SafeSet);
                                                        false -> nil
                                                    end;
                                                    false -> case (Hn =:= "pid") of
                                                        true -> true;
                                                        false -> case al_truthy(xar_prim_vec_head_p(Hn)) of
                                                            true -> (xar_prim_vec_len(Args) >= 0);
                                                            false -> {values, Tatom_1, IsRem_1} = xar_erl_resolve_type_atom(RawHd, Env, Stbl),
                                                            Vargs = xar_strip_eff_type_args(Args, string:lowercase(al_str(al_car(Ty))), Stbl, xar_env_to_mod_ctx(Env)),
                                                            N = xar_proper_list_len(Vargs),
                                                            case (not al_truthy(IsRem_1)) of
                                                                true ->
                                                                    case (N >= 0) of
                                                                        true ->
                                                                            case maps:is_key((Tatom_1 ++ "/" ++ al_str(N)), SafeSet) of
                                                                                true ->
                                                                                    xar_erl_type_safe_list_p(Vargs, Env, Stbl, Tpset, SafeSet);
                                                                                false -> nil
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
                                end
                            end
                        end;
                        false -> true
                    end
                end
            end
        end
    end.

%% Collect all `(type ...)` alias declarations across top-level and module forms, skipping duplicates and built-in Erlang type keys.
xar_erl_collect_type_aliases_loop(Forms, Env, Stbl, PosPfx, Idx, Builtins, Seen, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, lists:reverse(Acc), Seen};
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            Nidx = al_wrap((Idx + 1)),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_erl_collect_type_aliases_loop(Rem, Env, Stbl, PosPfx, Nidx, Builtins, Seen, Acc);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case (Hn =:= "import") of
                        true -> xar_erl_collect_type_aliases_loop(
                            Rem,
                            xar_erl_env_apply_import(Env, F, Stbl),
                            Stbl,
                            PosPfx,
                            Nidx,
                            Builtins,
                            Seen,
                            Acc
                        );
                        false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                            true -> Mlow = string:lowercase(al_str(al_car(al_cdr(F)))),
                            Cpfx = case (PosPfx =:= "t:") of
                                true -> ("m:" ++ al_str(Idx) ++ ":");
                                false -> (PosPfx ++ al_str(Idx) ++ ":")
                            end,
                            Menv = xar_erl_env_with_mod(Env, Mlow, #{}, #{}),
                            {values, SubEntries, Seen1} = xar_erl_collect_type_aliases_loop(al_cdr(al_cdr(F)), Menv, Stbl, Cpfx, 0, Builtins, Seen, nil),
                            xar_erl_collect_type_aliases_loop(
                                Rem,
                                Env,
                                Stbl,
                                PosPfx,
                                Nidx,
                                Builtins,
                                Seen1,
                                xar_rev_append(SubEntries, Acc)
                            );
                            false -> case (((Hn =:= "type") orelse (Hn =:= "newtype")) andalso
                                (Flen >= 3) andalso
                                (is_atom(al_car(al_cdr(F))) orelse
                                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                true -> {values, _Tsym, Traw, Tparams0} = xar_split_type_hdr(al_car(al_cdr(F))),
                                {values, Tparams, _Evs} = xar_partition_tparams(Tparams0),
                                Kw = xar_erl_env_kw(Env),
                                Cm = xar_erl_env_curmod(Env),
                                Tatom = xar_erl_flat_fn_name(Traw, Cm, Kw, Stbl),
                                Arity = xar_proper_list_len(Tparams),
                                TaKey = (Tatom ++ "/" ++ al_str(Arity)),
                                PosKey = (PosPfx ++ al_str(Idx)),
                                DupTp = xar_erl_tparams_dup_p(Tparams, #{}),
                                RawTgt = al_car(al_cdr(al_cdr(F))),
                                Tgt = case (Hn =:= "newtype") of
                                    true ->
                                        {values, Bc, _A} = xar_t21a_unwrap_base(RawTgt, Stbl, xar_env_to_mod_ctx(Env)),
                                        Bc;
                                    false -> RawTgt
                                end,
                                case (al_truthy(DupTp) orelse maps:is_key(TaKey, Seen) orelse maps:is_key(TaKey, Builtins)) of
                                    true -> xar_erl_collect_type_aliases_loop(Rem, Env, Stbl, PosPfx, Nidx, Builtins, Seen, Acc);
                                    false ->
                                        xar_erl_collect_type_aliases_loop(
                                            Rem,
                                            Env,
                                            Stbl,
                                            PosPfx,
                                            Nidx,
                                            Builtins,
                                            al_put(Seen, TaKey, true),
                                            al_cons(al_vec([TaKey, PosKey, Tparams, Tgt, Env, Tparams0]), Acc)
                                        )
                                end;
                                false -> xar_erl_collect_type_aliases_loop(Rem, Env, Stbl, PosPfx, Nidx, Builtins, Seen, Acc)
                            end
                        end
                    end
            end
    end.

%% Run one filtering pass over collected Erlang type aliases, retaining only those whose RHS is `erlc`-safe under `safe-set`.
xar_erl_filter_safe_once(Entries, Stbl, SafeSet, NextSet, Dropped) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> {values, NextSet, Dropped};
        false ->
            E = al_car(Entries),
            TaKey = al_at(E, 0),
            Tparams = al_at(E, 2),
            Target = al_at(E, 3),
            Eenv = al_at(E, 4),
            Tparams0 = case (al_len(E) > 5) of
                true -> al_at(E, 5);
                false -> Tparams
            end,
            case (not maps:is_key(TaKey, SafeSet)) of
                true -> xar_erl_filter_safe_once(al_cdr(Entries), Stbl, SafeSet, NextSet, Dropped);
                false ->
                    Tpset = case (Tparams =:= nil orelse Tparams =:= []) of
                        true -> nil;
                        false -> xar_tparam_strs_to_set(Tparams, #{})
                    end,
                    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams0),
                    case al_truthy(xar_erl_type_safe_p(Target, Eenv, StblTp, Tpset, SafeSet)) of
                        true -> xar_erl_filter_safe_once(al_cdr(Entries), Stbl, SafeSet, al_put(NextSet, TaKey, true), Dropped);
                        false -> xar_erl_filter_safe_once(al_cdr(Entries), Stbl, SafeSet, NextSet, true)
                    end
            end
    end.

%% Compute the greatest fixed point of mutually `erlc`-safe Erlang `-type` aliases.
xar_erl_compute_safe_types(Entries, Stbl, SafeSet) ->
    {values, NextSet, Dropped} = xar_erl_filter_safe_once(Entries, Stbl, SafeSet, #{}, nil),
    case al_truthy(Dropped) of
        true -> xar_erl_compute_safe_types(Entries, Stbl, NextSet);
        false -> NextSet
    end.

%% Extract positional keys and ordered `atom/arity` export entries for all `erlc`-safe Erlang type aliases.
xar_erl_finalize_safe_types(Entries, SafeSet, SafePos, ExpAcc) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> {values, SafePos, lists:reverse(ExpAcc)};
        false ->
            E = al_car(Entries),
            TaKey = al_at(E, 0),
            PosKey = al_at(E, 1),
            case maps:is_key(TaKey, SafeSet) of
                true ->
                    xar_erl_finalize_safe_types(
                        al_cdr(Entries),
                        SafeSet,
                        al_put(SafePos, PosKey, true),
                        al_cons(TaKey, ExpAcc)
                    );
                false -> xar_erl_finalize_safe_types(al_cdr(Entries), SafeSet, SafePos, ExpAcc)
            end
    end.

%% Render a `(type Alias Target)` or `(type (Alias tp1 ...) Target)` form as a real Erlang `-type` attribute when `erlc`-safe, or a `%% -type` comment otherwise.
xar_erl_render_type_alias(Form, Env, Stbl, Doc, Annotate, PosKey) ->
    {values, _Tsym, TnameRaw, Tparams0} = xar_split_type_hdr(al_car(al_cdr(Form))),
    {values, Tparams, _Evs} = xar_partition_tparams(Tparams0),
    TargetTy = al_car(al_cdr(al_cdr(Form))),
    Kw = xar_erl_env_kw(Env),
    Cm = xar_erl_env_curmod(Env),
    Tatom = xar_erl_flat_fn_name(TnameRaw, Cm, Kw, Stbl),
    Tpset = case (Tparams =:= nil orelse Tparams =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Tparams, #{})
    end,
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams0),
    Tvars = xar_erl_alias_tparams_vars(Tparams, TargetTy, nil),
    Rhs = xar_erl_render_type(TargetTy, Env, StblTp, Tpset),
    Ann = case al_truthy(Annotate) of
        true -> xar_erl_annotate_line(Form);
        false -> ""
    end,
    Note = case al_truthy(xar_t12_refine_p(TargetTy, Stbl, xar_env_to_mod_ctx(Env))) of
        true -> ("% " ++ xar_t12_refine_note(TargetTy) ++ "\n");
        false -> ""
    end,
    Spos = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__erl_safe_pos", Stbl, nil)
    end,
    Pfx = case ((not (Spos =:= nil orelse Spos =:= [])) andalso maps:is_key(PosKey, Spos)) of
        true -> "-type ";
        false -> "%% -type "
    end,
    (Ann ++ Doc ++ Note ++ Pfx ++ Tatom ++ "(" ++ string_join(Tvars, ", ") ++ ") :: " ++ Rhs ++ ".\n\n").

%% Apply (import ...) to Erlang env
xar_erl_env_apply_import(Env, F, Stbl) ->
    case (not (al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F))))) of
        true -> Env;
        false ->
            Tm = string:lowercase(al_str(al_car(al_cdr(F)))),
            {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil, nil),
            Apfx = case al_truthy(HasAl) of
                true -> string:lowercase(al_str(Alias));
                false -> Tm
            end,
            Al1 = al_put(xar_erl_env_aliases(Env), Apfx, Tm),
            Uq0 = xar_erl_env_unqual(Env),
            Uq1 = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                true -> xar_env_add_only(Uq0, Tm, Onlys);
                false -> case al_truthy(HasAl) of
                    true -> Uq0;
                    false -> ExpAll = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__mod_exp_all_" ++ Tm), Stbl, nil)
                    end,
                    Exps = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__mod_exps_" ++ Tm), Stbl, nil)
                    end,
                    case ((not al_truthy(ExpAll)) andalso (not (Exps =:= nil orelse Exps =:= []))) of
                        true -> xar_env_add_keys(Uq0, Tm, maps:keys(Exps));
                        false ->
                            Defs = case (Stbl =:= nil orelse Stbl =:= []) of
                                true -> nil;
                                false -> maps:get(("__mod_defs_" ++ Tm), Stbl, nil)
                            end,
                            case (Defs =:= nil orelse Defs =:= []) of
                                true -> Uq0;
                                false -> xar_env_add_keys(Uq0, Tm, maps:keys(Defs))
                            end
                    end
                end
            end,
            xar_erl_env_with_mod(Env, xar_erl_env_curmod(Env), Al1, Uq1)
    end.

%% Top-level walk collecting records, type specs, functions, and stray expressions with positional docblocks and recursive `pos-pfx` keys.
xar_erl_render_forms_loop(Forms, Env, Stbl, Docs, DocPfx, PosPfx, Idx, Annotate, RecAcc, TypeAcc, FnAcc, TopAcc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, RecAcc, TypeAcc, FnAcc, TopAcc};
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            Nidx = al_wrap((Idx + 1)),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true ->
                    xar_erl_render_forms_loop(
                        Rem,
                        Env,
                        Stbl,
                        Docs,
                        DocPfx,
                        PosPfx,
                        Nidx,
                        Annotate,
                        RecAcc,
                        TypeAcc,
                        FnAcc,
                        al_cons(F, TopAcc)
                    );
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    Doc = xar_render_docblock_for(F, Docs, DocPfx, Idx, "erl"),
                    case ((Flen >= 3) andalso
                        ((((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                            ((Hn =:= "defmacro") andalso is_atom(al_car(al_cdr(F)))))) of
                        true -> Code = xar_erl_render_defun(
                            F,
                            xar_str_eq2(Hn, "def-", "defun-local"),
                            (Hn =:= "defmacro"),
                            Env,
                            Stbl,
                            Doc,
                            Annotate
                        ),
                        xar_erl_render_forms_loop(
                            Rem,
                            Env,
                            Stbl,
                            Docs,
                            DocPfx,
                            PosPfx,
                            Nidx,
                            Annotate,
                            RecAcc,
                            TypeAcc,
                            al_cons(Code, FnAcc),
                            TopAcc
                        );
                        false -> case (al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) andalso
                            (Flen >= 2) andalso
                            (is_atom(al_car(al_cdr(F))) orelse
                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                            true -> {values, Rdecl, Hcode, Funs2} = xar_erl_render_struct(F, Env, Stbl, Doc, Annotate),
                            Env2 = xar_erl_env_make(
                                xar_erl_env_rmap(Env),
                                xar_erl_env_used(Env),
                                xar_erl_env_kw(Env),
                                xar_erl_env_curmod(Env),
                                xar_erl_env_aliases(Env),
                                xar_erl_env_unqual(Env),
                                Funs2,
                                xar_erl_env_vars(Env)
                            ),
                            xar_erl_render_forms_loop(
                                Rem,
                                Env2,
                                Stbl,
                                Docs,
                                DocPfx,
                                PosPfx,
                                Nidx,
                                Annotate,
                                al_cons(Rdecl, RecAcc),
                                TypeAcc,
                                case (al_len(Hcode) =:= 0) of
                                    true -> FnAcc;
                                    false -> al_cons(Hcode, FnAcc)
                                end,
                                TopAcc
                            );
                            false -> case ((Hn =:= "data") andalso
                                (Flen >= 2) andalso
                                (is_atom(al_car(al_cdr(F))) orelse
                                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                true -> Tdecl = xar_erl_render_data(F, Env, Stbl, Doc, Annotate),
                                xar_erl_render_forms_loop(
                                    Rem,
                                    Env,
                                    Stbl,
                                    Docs,
                                    DocPfx,
                                    PosPfx,
                                    Nidx,
                                    Annotate,
                                    RecAcc,
                                    al_cons(Tdecl, TypeAcc),
                                    FnAcc,
                                    TopAcc
                                );
                                false -> case ((Hn =:= "type") andalso
                                    (Flen >= 3) andalso
                                    (is_atom(al_car(al_cdr(F))) orelse
                                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                    true -> Tdecl_1 = xar_erl_render_type_alias(F, Env, Stbl, Doc, Annotate, (PosPfx ++ al_str(Idx))),
                                    xar_erl_render_forms_loop(
                                        Rem,
                                        Env,
                                        Stbl,
                                        Docs,
                                        DocPfx,
                                        PosPfx,
                                        Nidx,
                                        Annotate,
                                        RecAcc,
                                        al_cons(Tdecl_1, TypeAcc),
                                        FnAcc,
                                        TopAcc
                                    );
                                    false -> case al_truthy(xar_t21a_newtype_form_p(F)) of
                                        true -> Tdecl_2 = xar_t21a_render_erl_decl(F, Env, Stbl, Doc, Annotate, (PosPfx ++ al_str(Idx))),
                                        xar_erl_render_forms_loop(
                                            Rem,
                                            Env,
                                            Stbl,
                                            Docs,
                                            DocPfx,
                                            PosPfx,
                                            Nidx,
                                            Annotate,
                                            RecAcc,
                                            al_cons(Tdecl_2, TypeAcc),
                                            FnAcc,
                                            TopAcc
                                        );
                                        false -> case ((Hn =:= "defvar") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                            true -> Raw = al_str(al_car(al_cdr(F))),
                                            Kw = xar_erl_env_kw(Env),
                                            Cm = xar_erl_env_curmod(Env),
                                            Vfn = xar_erl_flat_fn_name(Raw, Cm, Kw, Stbl),
                                            Init = case (Flen >= 3) of
                                                true -> al_car(al_cdr(al_cdr(F)));
                                                false -> nil
                                            end,
                                            Ann = case al_truthy(Annotate) of
                                                true -> xar_erl_annotate_line(F);
                                                false -> ""
                                            end,
                                            {values, Istr, _U} = xar_erl_expr(Init, Env, Stbl, true, 1),
                                            Code_1 = (Ann ++ Vfn ++ "() ->\n    " ++ Istr ++ ".\n\n"),
                                            xar_erl_render_forms_loop(
                                                Rem,
                                                Env,
                                                Stbl,
                                                Docs,
                                                DocPfx,
                                                PosPfx,
                                                Nidx,
                                                Annotate,
                                                RecAcc,
                                                TypeAcc,
                                                al_cons(Code_1, FnAcc),
                                                TopAcc
                                            );
                                            false -> case al_truthy(xar_trait_form_p(F)) of
                                                true -> Tdecl_3 = xar_erl_render_trait(F, Env, Stbl, Doc, Annotate),
                                                xar_erl_render_forms_loop(
                                                    Rem,
                                                    Env,
                                                    Stbl,
                                                    Docs,
                                                    DocPfx,
                                                    PosPfx,
                                                    Nidx,
                                                    Annotate,
                                                    RecAcc,
                                                    al_cons(Tdecl_3, TypeAcc),
                                                    FnAcc,
                                                    TopAcc
                                                );
                                                false -> case al_truthy(xar_impl_form_p(F)) of
                                                    true -> Code_2 = xar_erl_render_impl(F, Env, Stbl, Doc, Annotate),
                                                    xar_erl_render_forms_loop(
                                                        Rem,
                                                        Env,
                                                        Stbl,
                                                        Docs,
                                                        DocPfx,
                                                        PosPfx,
                                                        Nidx,
                                                        Annotate,
                                                        RecAcc,
                                                        TypeAcc,
                                                        al_cons(Code_2, FnAcc),
                                                        TopAcc
                                                    );
                                                    false -> case (Hn =:= "export") of
                                                        true -> xar_erl_render_forms_loop(
                                                            Rem,
                                                            Env,
                                                            Stbl,
                                                            Docs,
                                                            DocPfx,
                                                            PosPfx,
                                                            Nidx,
                                                            Annotate,
                                                            RecAcc,
                                                            TypeAcc,
                                                            FnAcc,
                                                            TopAcc
                                                        );
                                                        false -> case (Hn =:= "extern-c") of
                                                            true -> Code_3 = (Doc ++ xar_render_extern_c(F, xar_env_empty_s("erl", Stbl), "erl")),
                                                            xar_erl_render_forms_loop(
                                                                Rem,
                                                                Env,
                                                                Stbl,
                                                                Docs,
                                                                DocPfx,
                                                                PosPfx,
                                                                Nidx,
                                                                Annotate,
                                                                RecAcc,
                                                                TypeAcc,
                                                                al_cons(Code_3, FnAcc),
                                                                TopAcc
                                                            );
                                                            false -> case (Hn =:= "export-c") of
                                                                true -> Code_4 = (Doc ++ xar_render_export_c(F, xar_env_empty_s("erl", Stbl), "erl")),
                                                                xar_erl_render_forms_loop(
                                                                    Rem,
                                                                    Env,
                                                                    Stbl,
                                                                    Docs,
                                                                    DocPfx,
                                                                    PosPfx,
                                                                    Nidx,
                                                                    Annotate,
                                                                    RecAcc,
                                                                    TypeAcc,
                                                                    al_cons(Code_4, FnAcc),
                                                                    TopAcc
                                                                );
                                                                false -> case (Hn =:= "import") of
                                                                    true -> Env2_1 = xar_erl_env_apply_import(Env, F, Stbl),
                                                                    xar_erl_render_forms_loop(
                                                                        Rem,
                                                                        Env2_1,
                                                                        Stbl,
                                                                        Docs,
                                                                        DocPfx,
                                                                        PosPfx,
                                                                        Nidx,
                                                                        Annotate,
                                                                        RecAcc,
                                                                        TypeAcc,
                                                                        FnAcc,
                                                                        TopAcc
                                                                    );
                                                                    false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                                                        true -> Mraw = al_str(al_car(al_cdr(F))),
                                                                        Mlow = string:lowercase(Mraw),
                                                                        Cpfx = case (DocPfx =:= "t:") of
                                                                            true -> ("m:" ++ al_str(Idx) ++ ":");
                                                                            false -> ""
                                                                        end,
                                                                        Pcpfx = case (PosPfx =:= "t:") of
                                                                            true -> ("m:" ++ al_str(Idx) ++ ":");
                                                                            false -> (PosPfx ++ al_str(Idx) ++ ":")
                                                                        end,
                                                                        Mhdr = (Doc ++ "% module " ++ xar_sanitize_comment(Mraw, nil) ++ "\n\n"),
                                                                        Menv = xar_erl_env_with_mod(Env, Mlow, #{}, #{}),
                                                                        {values, R1, T1, F1, Top1} = xar_erl_render_forms_loop(
                                                                            al_cdr(al_cdr(F)),
                                                                            Menv,
                                                                            Stbl,
                                                                            Docs,
                                                                            Cpfx,
                                                                            Pcpfx,
                                                                            0,
                                                                            Annotate,
                                                                            RecAcc,
                                                                            TypeAcc,
                                                                            al_cons(Mhdr, FnAcc),
                                                                            TopAcc
                                                                        ),
                                                                        xar_erl_render_forms_loop(Rem, Env, Stbl, Docs, DocPfx, PosPfx, Nidx, Annotate, R1, T1, F1, Top1);
                                                                        false -> xar_erl_render_forms_loop(
                                                                            Rem,
                                                                            Env,
                                                                            Stbl,
                                                                            Docs,
                                                                            DocPfx,
                                                                            PosPfx,
                                                                            Nidx,
                                                                            Annotate,
                                                                            RecAcc,
                                                                            TypeAcc,
                                                                            FnAcc,
                                                                            al_cons(F, TopAcc)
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

%% Scan rendered Erlang code for referenced `al_*` helpers and close transitive helper dependencies (`al_assert` -> `al_truthy`, `al_f64` -> `al_int`).
xar_erl_helpers_used(Body) ->
    U0 = xar_list_to_set(xar_helpers_used_loop(xar_erl_helper_names(), Body, nil)),
    U1 = case maps:is_key("al_assert", U0) of
        true -> al_put(U0, "al_truthy", true);
        false -> U0
    end,
    U2 = case maps:is_key("al_f64", U1) of
        true -> al_put(U1, "al_int", true);
        false -> U1
    end,
    U2.

%% Emit minimal Erlang definitions for only the `al_*` Alien semantics helper functions referenced in the rendered module.
xar_erl_render_helpers(Body) ->
    Used = xar_erl_helpers_used(Body),
    case al_null(maps:keys(Used)) of
        true -> "";
        false ->
            ("%% Alien semantics helpers\n\n" ++ xar_cge_m_prelude(
    Used,
    ("al_truthy")("al_truthy(nil) -> false;\n", "al_truthy(false) -> false;\n", "al_truthy(_) -> true.\n\n"),
    ("al_assert")("al_assert(Cond, Kind) ->\n", "    case al_truthy(Cond) of\n", "        true -> ok;\n", "        false -> erlang:error({contract_failed, Kind})\n", "    end.\n\n"),
    ("al_div")("al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n", "    Q = A div B,\n", "    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of\n", "        true -> Q - 1;\n", "        false -> Q\n", "    end;\n", "al_div(A, B) when is_float(A), is_float(B) ->\n", "    A / B.\n\n"),
    ("al_mod")("al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n", "    M = A rem B,\n", "    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of\n", "        true -> M + B;\n", "        false -> M\n", "    end.\n\n"),
    ("al_wrap")("al_wrap(X) when is_integer(X) ->\n", "    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).\n\n"),
    ("al_equal")("al_equal(A, B) -> A =:= B.\n\n"),
    ("al_eq")("al_eq(A, B) -> A =:= B.\n\n"),
    ("al_vec")("al_vec(Xs) -> {al_vec, Xs}.\n\n"),
    ("al_at")("al_at(nil, _) -> nil;\n", "al_at({al_vec, L}, I) ->\n", "    Len = length(L),\n", "    K = case I < 0 of true -> Len + I; false -> I end,\n", "    lists:nth(K + 1, L);\n", "al_at(L, I) when is_list(L) ->\n", "    Len = length(L),\n", "    K = case I < 0 of true -> Len + I; false -> I end,\n", "    lists:nth(K + 1, L).\n\n"),
    ("al_map_get_or")("al_map_get_or(M, K, D) when is_map(M) ->\n", "    case maps:find(K, M) of\n", "        {ok, V} -> V;\n", "        error -> D\n", "    end;\n", "al_map_get_or(_, _, _) -> erlang:error(badarg).\n\n"),
    ("al_map_fold")("al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->\n", "    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);\n", "al_map_fold(_, _, _) -> erlang:error(badarg).\n\n"),
    ("al_vec_get_or")("al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->\n", "    Len = length(L),\n", "    K = case I < 0 of true -> Len + I; false -> I end,\n", "    case K >= 0 andalso K < Len of\n", "        true -> lists:nth(K + 1, L);\n", "        false -> D\n", "    end;\n", "al_vec_get_or(_, _, _) -> erlang:error(badarg).\n\n"),
    ("al_list_head_or")("al_list_head_or(nil, D) -> D;\n", "al_list_head_or([], D) -> D;\n", "al_list_head_or([H | _], _) -> H;\n", "al_list_head_or(_, _) -> erlang:error(badarg).\n\n"),
    ("al_try_parse_lisp")("al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);\n", "al_try_parse_lisp(_) -> erlang:error(badarg).\n\n"),
    ("al_put")("al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);\n", "al_put({al_vec, L}, I, V) ->\n", "    Len = length(L),\n", "    K = case I < 0 of true -> Len + I; false -> I end,\n", "    {Prefix, [_ | Suffix]} = lists:split(K, L),\n", "    {al_vec, Prefix ++ [V | Suffix]}.\n\n"),
    ("al_len")("al_len(nil) -> 0;\n", "al_len({al_vec, L}) -> length(L);\n", "al_len(M) when is_map(M) -> map_size(M);\n", "al_len(L) when is_list(L) -> length(L);\n", "al_len(B) when is_binary(B) -> byte_size(B).\n\n"),
    ("al_sub")("al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};\n", "al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).\n\n"),
    ("al_nth")("al_nth(I, L) when is_list(L), I >= 0 ->\n", "    case I < length(L) of\n", "        true -> lists:nth(I + 1, L);\n", "        false -> nil\n", "    end;\n", "al_nth(_, _) -> nil.\n\n"),
    ("al_cons")("al_cons(H, nil) -> [H];\n", "al_cons(H, T) -> [H | T].\n\n"),
    ("al_car")("al_car([H | _]) -> H;\n", "al_car(_) -> nil.\n\n"),
    ("al_cdr")("al_cdr([_ | T]) -> T;\n", "al_cdr(_) -> nil.\n\n"),
    ("al_str")("al_str(X) when is_integer(X) -> integer_to_list(X);\n", "al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);\n", "al_str(X) when is_atom(X) -> atom_to_list(X);\n", "al_str(X) when is_list(X) -> X;\n", "al_str(X) -> lists:flatten(io_lib:format(\"~p\", [X])).\n\n"),
    ("al_int")("al_int(X) when is_integer(X) -> X;\n", "al_int(X) when is_float(X) -> trunc(X);\n", "al_int(S) when is_list(S) ->\n", "    case string:to_integer(string:trim(S, leading)) of\n", "        {N, _} when is_integer(N) -> N;\n", "        _ -> 0\n", "    end.\n\n"),
    ("al_f64")("al_f64(X) when is_float(X) -> X;\n", "al_f64(X) when is_integer(X) ->\n", "    try float(X)\n", "    catch\n", "        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;\n", "        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end\n", "    end;\n", "al_f64(S) when is_list(S) ->\n", "    case string:to_float(S) of\n", "        {F, _} when is_float(F) -> F;\n", "        _ -> al_f64(al_int(S))\n", "    end.\n\n"),
    ("al_f64_trunc")("al_f64_trunc(X) when X == 0.0 -> X;\n", "al_f64_trunc(X) when X < 0.0 -> math:ceil(X);\n", "al_f64_trunc(X) -> math:floor(X).\n\n"),
    ("al_sym")("al_sym(S) when is_list(S) -> list_to_atom(S);\n", "al_sym(A) when is_atom(A) -> A.\n\n"),
    ("al_vec_sum")("al_vec_sum({al_vec, L}) -> lists:sum(L);\n", "al_vec_sum(L) when is_list(L) -> lists:sum(L).\n\n"),
    ("al_apply")("al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).\n\n"),
    ("al_future")("al_future(Thunk) ->\n", "    Ref = make_ref(),\n", "    Parent = self(),\n", "    spawn(fun() -> Parent ! {Ref, Thunk()} end),\n", "    {al_future, Ref}.\n\n"),
    ("al_force")("al_force({al_future, Ref}) ->\n", "    receive {Ref, Val} -> Val end.\n\n"),
    ("al_try")("al_try(Thunk) ->\n", "    try {al_vec, [ok, Thunk()]}\n", "    catch _:Reason -> {al_vec, [err, Reason]}\n", "    end.\n\n"),
    ("al_while")("al_while(Cond, Body) ->\n", "    case Cond() of\n", "        true -> Body(), al_while(Cond, Body);\n", "        false -> nil\n", "    end.\n\n"),
    ("al_pairp")("al_pairp([_ | _]) -> true;\n", "al_pairp(_) -> false.\n\n"),
    ("al_null")("al_null(nil) -> true;\n", "al_null([]) -> true;\n", "al_null(_) -> false.\n\n"),
    ("al_vecp")("al_vecp({al_vec, _}) -> true;\n", "al_vecp(_) -> false.\n\n"),
    ("al_futurep")("al_futurep({al_future, _}) -> true;\n", "al_futurep(_) -> false.\n\n")
))
    end.

%% Render the parameter types of a trait method header for an Erlang callback comment.
% -spec xar_erl_trait_ptys(any(), any(), any(), any(), xar_strlist()) -> string().
xar_erl_trait_ptys(Params, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, _Ps, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            xar_erl_trait_ptys(
                al_cdr(Params),
                Env,
                Stbl,
                Tpset,
                al_cons(case al_truthy(HasTy) of
                    true -> xar_erl_render_type(Ty, Env, Stbl, Tpset);
                    false -> "any()"
                end, Acc)
            )
    end.

%% Emit one `-callback` comment per trait method, the Erlang reading of the contract each impl meets.
% -spec xar_erl_trait_callbacks(any(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_erl_trait_callbacks(Ms, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            xar_erl_trait_callbacks(
                al_cdr(Ms),
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(("% -callback " ++ xar_erl_flat_fn_name(Mraw, xar_erl_env_curmod(Env), Kw, Stbl) ++ "(" ++ xar_erl_trait_ptys(Params, Env, Stbl, Tpset, nil) ++ ") -> " ++ case al_truthy(HasRet) of
                    true -> xar_erl_render_type(Ret, Env, Stbl, Tpset);
                    false -> "any()"
                end ++ ".\n"), Acc)
            )
    end.

%% Render a Wave-T9C trait in Erlang: a commented callback block with supertrait and default notes,
%% since the dispatch itself is resolved before any Erlang code exists.
xar_erl_render_trait(F, Env, Stbl, Doc, Annotate) ->
    case al_truthy(xar_t15_trait_p(F)) of
        true -> xar_t15_erl_render_trait(F, Env, Stbl, Doc, Annotate);
        false ->
            {values, Traw, Tyvar} = xar_trait_hdr(F),
            Kw = xar_erl_env_kw(Env),
            Cm = xar_erl_env_curmod(Env),
            Tkey = xar_resolve_trait_key_raw(Traw, Cm, xar_erl_env_aliases(Env), xar_erl_env_unqual(Env), Stbl),
            Tbase = al_map_get_or(Stbl, ("__trait_pascal_" ++ Tkey), xar_trait_key_base(Tkey, Stbl)),
            Tname = case ((not (Cm =:= nil orelse Cm =:= [])) andalso (not al_truthy(xar_erl_is_single_mod_p(Cm, Stbl)))) of
                true -> (xar_erl_mod_atom(Cm, Kw) ++ "__" ++ Tbase);
                false -> Tbase
            end,
            Tpset = case (Tyvar =:= "") of
                true -> nil;
                false -> xar_tparam_strs_to_set([Tyvar], #{})
            end,
            StblTp = xar_stbl_with_tpset(Stbl, Tpset),
            Ann = case al_truthy(Annotate) of
                true -> xar_erl_annotate_line(F);
                false -> ""
            end,
            (Doc ++ Ann ++ "% " ++ xar_sanitize_comment(xar_trait_note(Tname), nil) ++ "\n" ++ xar_t18b_trait_eff_comment(F, "% ") ++ xar_erl_trait_supers_note(F, Tname, Stbl) ++ xar_erl_trait_callbacks(xar_trait_methods(F), Env, StblTp, Kw, Tpset, nil) ++ xar_erl_trait_defaults_note(F, Kw, Stbl) ++ "\n")
    end.

%% Comment recording a trait's supertraits: every impl of the trait also implements each of them.
% -spec xar_erl_trait_supers_note(any(), string(), any()) -> string().
xar_erl_trait_supers_note(F, Tname, Stbl) ->
    Sups = xar_map_list(
        xar_trait_super_raws(F),
        fun(R) -> al_map_get_or(Stbl, ("__trait_pascal_" ++ string:lowercase(R)), R) end
    ),
    case (Sups =:= nil orelse Sups =:= []) of
        true -> "";
        false -> ("% Supertraits: " ++ string_join(Sups, ", ") ++ " (every " ++ Tname ++ " impl also implements each).\n")
    end.

%% Comment marking a trait's default methods as optional callbacks and naming the shared default
%% function an impl that omits one falls back to.
% -spec xar_erl_trait_defaults_note(any(), any(), any()) -> string().
xar_erl_trait_defaults_note(F, Kw, Stbl) ->
    Ds = xar_trait_defaults(F),
    case (Ds =:= nil orelse Ds =:= []) of
        true -> "";
        false ->
            {values, Traw, _Tv} = xar_trait_hdr(F),
            Tlow = string:lowercase(Traw),
            Arity = fun(D) -> al_str(xar_proper_list_len(xar_strip_rest_marker(al_car(al_cdr(al_cdr(D))), nil))) end,
            Opts = xar_map_list(
                Ds,
                fun(D_1) -> (xar_erl_flat_fn_name(al_str(al_car(al_cdr(D_1))), nil, Kw, Stbl) ++ "/" ++ Arity(D_1)) end
            ),
            Dfl = xar_map_list(
                Ds,
                fun(D_2) -> (xar_erl_flat_fn_name(
                    al_str(xar_trait_default_ref(F, string:lowercase(al_str(al_car(al_cdr(D_2)))))),
                    nil,
                    Kw,
                    Stbl
                ) ++ "/" ++ Arity(D_2)) end
            ),
            ("% -optional_callbacks([" ++ string_join(Opts, ", ") ++ "]).\n" ++ "% Defaults: an impl omitting a method falls back to " ++ string_join(Dfl, ", ") ++ ".\n")
    end.

%% Append an Erlang first-element guard on `{al_vec, L}` containers so `(vec i64 4)` and
%% `(f64-vec 4)` stay disjoint regardless of impl declaration order.
% -spec xar_erl_vec_elem_guard(string(), string(), string()) -> string().
xar_erl_vec_elem_guard(Base, Vn, Elem) ->
    case (Elem =:= "f64") of
        true -> (Base ++ ", (element(2, " ++ Vn ++ ") =:= [] orelse is_float(hd(element(2, " ++ Vn ++ "))))");
        false -> case (Elem =:= "i64") of
            true -> (Base ++ ", (element(2, " ++ Vn ++ ") =:= [] orelse is_integer(hd(element(2, " ++ Vn ++ "))))");
            false -> case (Elem =:= "bool") of
                true -> (Base ++ ", (element(2, " ++ Vn ++ ") =:= [] orelse is_boolean(hd(element(2, " ++ Vn ++ "))) orelse hd(element(2, " ++ Vn ++ ")) =:= nil)");
                false -> case (Elem =:= "str") of
                    true -> (Base ++ ", (element(2, " ++ Vn ++ ") =:= [] orelse is_list(hd(element(2, " ++ Vn ++ "))))");
                    false -> Base
                end
            end
        end
    end.

%% Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
%% ADT key in `stbl` using Erlang's module scope, aliases, and unqualified imports.
% -spec xar_erl_impl_resolve_tkey(string(), any(), any()) -> any().
xar_erl_impl_resolve_tkey(Tlab, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (al_len(Tlab) =:= 0)) of
        true -> nil;
        false ->
            N = al_len(Tlab),
            Sl = xar_last_slash_loop(Tlab, 0, N, -1),
            case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                true ->
                    Pfx = string:lowercase(al_sub(Tlab, 0, Sl)),
                    Meml = string:lowercase(al_sub(Tlab, al_wrap((Sl + 1)), N)),
                    Al = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_erl_env_aliases(Env)
                    end,
                    Tm = case (Al =:= nil orelse Al =:= []) of
                        true -> Pfx;
                        false -> al_map_get_or(Al, Pfx, Pfx)
                    end,
                    Qk = (Tm ++ "/" ++ Meml),
                    case (maps:is_key(("__is_struct_" ++ Qk), Stbl) orelse maps:is_key(("__adt_vraws_" ++ Qk), Stbl)) of
                        true -> Qk;
                        false -> nil
                    end;
                false ->
                    Cm = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_erl_env_curmod(Env)
                    end,
                    Uq = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_erl_env_unqual(Env)
                    end,
                    Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                        true -> nil;
                        false -> maps:get(Tlab, Uq, nil)
                    end,
                    Ck = case (Cm =:= nil orelse Cm =:= []) of
                        true -> nil;
                        false -> (Cm ++ "/" ++ Tlab)
                    end,
                    Uk = case (Tm_1 =:= nil orelse Tm_1 =:= []) of
                        true -> nil;
                        false -> (Tm_1 ++ "/" ++ Tlab)
                    end,
                    case ((not (Ck =:= nil orelse Ck =:= [])) andalso
                        (maps:is_key(("__is_struct_" ++ Ck), Stbl) orelse maps:is_key(("__adt_vraws_" ++ Ck), Stbl))) of
                        true -> Ck;
                        false -> case ((not (Uk =:= nil orelse Uk =:= [])) andalso
                            (maps:is_key(("__is_struct_" ++ Uk), Stbl) orelse maps:is_key(("__adt_vraws_" ++ Uk), Stbl))) of
                            true -> Uk;
                            false -> case (maps:is_key(("__is_struct_" ++ Tlab), Stbl) orelse maps:is_key(("__adt_vraws_" ++ Tlab), Stbl)) of
                                true -> Tlab;
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Build `element(1, X) =:= <tag>` disjuncts for every variant of an Erlang ADT tuple guard.
% -spec xar_erl_adt_tag_checks(any(), string(), any(), any()) -> any().
xar_erl_adt_tag_checks(Vraws, Vn, Kw, Acc) ->
    case (not (is_list(Vraws) andalso Vraws =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Tag = xar_erl_adt_tag(al_car(Vraws), Kw),
            xar_erl_adt_tag_checks(
                al_cdr(Vraws),
                Vn,
                Kw,
                al_cons(("element(1, " ++ Vn ++ ") =:= " ++ Tag), Acc)
            )
    end.

%% Compute the Erlang record atom for a resolved struct key (`point` or `m/point`).
% -spec xar_erl_struct_key_atom(string(), any(), any()) -> string().
xar_erl_struct_key_atom(Tkey, Kw, Stbl) ->
    Sl = xar_last_slash_loop(Tkey, 0, al_len(Tkey), -1),
    case ((Sl > 0) andalso
        (al_wrap((Sl + 1)) < al_len(Tkey)) andalso
        al_truthy(xar_mod_has_type_p(al_sub(Tkey, 0, Sl), al_sub(Tkey, al_wrap((Sl + 1)), al_len(Tkey)), Stbl))) of
        true -> xar_erl_flat_fn_name(al_sub(Tkey, al_wrap((Sl + 1)), al_len(Tkey)), al_sub(Tkey, 0, Sl), Kw, Stbl);
        false -> xar_erl_flat_fn_name(Tkey, nil, Kw, Stbl)
    end.

%% Erlang guard testing one impl's concrete type (including primitives, nil-inclusive booleans,
%% non-boolean symbols, structs, ADTs, `{al_vec, L}` vectors, and length-indexed vectors), or `""`
%% when the type has no cheap guard and becomes the catch-all.
% -spec xar_erl_type_guard(any(), string(), any(), any()) -> string().
xar_erl_type_guard(Ty, Vn, Env, Stbl) ->
    Tlab = xar_ty_head_label(Ty),
    Vlen = xar_ty_sized_len(Ty),
    Elem = xar_ty_elem_head(Ty),
    Kw = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_erl_env_kw(Env)
    end,
    Tkey = xar_erl_impl_resolve_tkey(Tlab, Env, Stbl),
    Vraws = case (Tkey =:= nil orelse Tkey =:= []) of
        true -> nil;
        false -> maps:get(("__adt_vraws_" ++ Tkey), Stbl, nil)
    end,
    IsStruct = ((not (Tkey =:= nil orelse Tkey =:= [])) andalso maps:is_key(("__is_struct_" ++ Tkey), Stbl)),
    case al_truthy(xar_str_eq2(Tlab, "i64", "int")) of
        true -> ("is_integer(" ++ Vn ++ ")");
        false -> case al_truthy(xar_str_eq2(Tlab, "num", "number")) of
            true -> ("is_number(" ++ Vn ++ ")");
            false -> case (Tlab =:= "f64") of
                true -> ("is_float(" ++ Vn ++ ")");
                false -> case (Tlab =:= "bool") of
                    true -> ("(is_boolean(" ++ Vn ++ ") orelse " ++ Vn ++ " =:= nil)");
                    false -> case ((Tlab =:= "f64-vec") orelse (Tlab =:= "f32-vec")) of
                        true -> Base = ("is_tuple(" ++ Vn ++ "), tuple_size(" ++ Vn ++ ") =:= 2, element(1, " ++ Vn ++ ") =:= al_vec, is_list(element(2, " ++ Vn ++ "))"),
                        Lchk = case (Vlen >= 0) of
                            true -> (", length(element(2, " ++ Vn ++ ")) =:= " ++ al_str(Vlen));
                            false -> ""
                        end,
                        xar_erl_vec_elem_guard((Base ++ Lchk), Vn, "f64");
                        false -> case ((Tlab =:= "i64-vec") orelse (Tlab =:= "i32-vec") orelse (Tlab =:= "u8-vec")) of
                            true -> Base_1 = ("is_tuple(" ++ Vn ++ "), tuple_size(" ++ Vn ++ ") =:= 2, element(1, " ++ Vn ++ ") =:= al_vec, is_list(element(2, " ++ Vn ++ "))"),
                            Lchk_1 = case (Vlen >= 0) of
                                true -> (", length(element(2, " ++ Vn ++ ")) =:= " ++ al_str(Vlen));
                                false -> ""
                            end,
                            xar_erl_vec_elem_guard((Base_1 ++ Lchk_1), Vn, "i64");
                            false -> case ((Tlab =:= "vec") orelse (Tlab =:= "pvec")) of
                                true -> Base_2 = ("is_tuple(" ++ Vn ++ "), tuple_size(" ++ Vn ++ ") =:= 2, element(1, " ++ Vn ++ ") =:= al_vec, is_list(element(2, " ++ Vn ++ "))"),
                                Lchk_2 = case (Vlen >= 0) of
                                    true -> (", length(element(2, " ++ Vn ++ ")) =:= " ++ al_str(Vlen));
                                    false -> ""
                                end,
                                xar_erl_vec_elem_guard((Base_2 ++ Lchk_2), Vn, Elem);
                                false -> case ((Tlab =:= "str") orelse (Tlab =:= "list")) of
                                    true -> ("is_list(" ++ Vn ++ ")");
                                    false -> case (Tlab =:= "sym") of
                                        true -> ("is_atom(" ++ Vn ++ ") andalso not is_boolean(" ++ Vn ++ ") andalso " ++ Vn ++ " =/= nil");
                                        false -> case (Tlab =:= "map") of
                                            true -> ("is_map(" ++ Vn ++ ")");
                                            false -> case al_truthy(IsStruct) of
                                                true -> Rname = xar_erl_struct_key_atom(Tkey, Kw, Stbl),
                                                ("is_tuple(" ++ Vn ++ "), tuple_size(" ++ Vn ++ ") >= 1, element(1, " ++ Vn ++ ") =:= " ++ Rname);
                                                false -> case (not (Vraws =:= nil orelse Vraws =:= [])) of
                                                    true -> Chks = xar_erl_adt_tag_checks(Vraws, Vn, Kw, nil),
                                                    case (Chks =:= nil orelse Chks =:= []) of
                                                        true -> "";
                                                        false -> case al_null(al_cdr(Chks)) of
                                                            true -> ("is_tuple(" ++ Vn ++ "), tuple_size(" ++ Vn ++ ") >= 1, " ++ al_car(Chks));
                                                            false -> ("is_tuple(" ++ Vn ++ "), tuple_size(" ++ Vn ++ ") >= 1, (" ++ string_join(Chks, " orelse ") ++ ")")
                                                        end
                                                    end;
                                                    false -> ""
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

%% Split Erlang impl records into those with a guard and those without, resolving each impl's target
%% type in its own module scope so the unguarded catch-all lands last.
% -spec xar_erl_split_guarded(any(), string(), any(), any(), any(), any()) -> any().
xar_erl_split_guarded(Recs, Vn, Env, Stbl, AccG, AccU) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> {values, lists:reverse(AccG), lists:reverse(AccU)};
        false ->
            Rec = al_car(Recs),
            Ienv = xar_erl_env_with_mod(Env, xar_impl_rec_mod(Rec), xar_impl_rec_al(Rec), xar_impl_rec_uq(Rec)),
            {values, _Tr, Ty} = xar_impl_hdr(xar_impl_rec_form(Rec)),
            case (al_len(xar_erl_type_guard(Ty, Vn, Ienv, Stbl)) =:= 0) of
                true -> xar_erl_split_guarded(al_cdr(Recs), Vn, Env, Stbl, AccG, al_cons(Rec, AccU));
                false -> xar_erl_split_guarded(al_cdr(Recs), Vn, Env, Stbl, al_cons(Rec, AccG), AccU)
            end
    end.

%% Order Erlang dispatch impl records: every guarded clause first (a `num` impl after the `int`/`i64`/`f64`
%% impls it subsumes), then the single catch-all clause.
% -spec xar_erl_order_impls(any(), string(), any(), any()) -> any().
xar_erl_order_impls(Recs, Vn, Env, Stbl) ->
    {values, G, U} = xar_erl_split_guarded(Recs, Vn, Env, Stbl, nil, nil),
    G2 = xar_num_impls_last(
        G,
        fun(R) -> {values, _Tr, Ty} = xar_impl_hdr(xar_impl_rec_form(R)),
            xar_ty_head_label(Ty) end
    ),
    case (U =:= nil orelse U =:= []) of
        true -> G2;
        false -> xar_append_fast(G2, [al_car(U)])
    end.

%% Erlang variable names of a parameter list, the arguments a dispatch clause threads through.
% -spec xar_erl_param_vars(any(), xar_strlist()) -> xar_strlist().
xar_erl_param_vars(Params, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, Psym, _Ht, _Ty} = xar_split_typed_item(al_car(Params)),
            xar_erl_param_vars(al_cdr(Params), al_cons(xar_erl_var_base(al_str(Psym)), Acc))
    end.

%% Emit the guarded clauses of an Erlang trait-method dispatcher, resolving each impl record's guard
%% and helper function in that impl's own module scope.
% -spec xar_erl_dispatch_clauses(string(), string(), string(), any(), xar_strlist(), string(), any(), any(), any(), xar_strlist()) -> string().
xar_erl_dispatch_clauses(Nm, Tkey, Mlow, Recs, Vars, Vn, Env, Kw, Stbl, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Rec = al_car(Recs),
            F = xar_impl_rec_form(Rec),
            Imod = xar_impl_rec_mod(Rec),
            Ienv = xar_erl_env_with_mod(Env, Imod, xar_impl_rec_al(Rec), xar_impl_rec_uq(Rec)),
            {values, _Traw, Ty} = xar_impl_hdr(F),
            Last = al_null(al_cdr(Recs)),
            G = case al_truthy(Last) of
                true -> "";
                false -> xar_erl_type_guard(Ty, Vn, Ienv, Stbl)
            end,
            Call = (xar_erl_flat_fn_name((xar_impl_base_raw_in(Tkey, Imod, Ty) ++ "-" ++ Mlow), Imod, Kw, Stbl) ++ "(" ++ string_join(Vars, ", ") ++ ")"),
            Head = (Nm ++ "(" ++ string_join(Vars, ", ") ++ ")" ++ case (al_len(G) =:= 0) of
    true -> "";
    false -> (" when " ++ G)
end ++ " ->\n    " ++ Call ++ case al_truthy(Last) of
    true -> ".\n\n";
    false -> ";\n"
end),
            xar_erl_dispatch_clauses(Nm, Tkey, Mlow, al_cdr(Recs), Vars, Vn, Env, Kw, Stbl, al_cons(Head, Acc))
    end.

%% Render the Erlang dispatchers of a trait's multi-impl methods under the trait's declaring module.
% -spec xar_erl_trait_dispatchers(any(), string(), any(), any(), any(), xar_strlist()) -> string().
xar_erl_trait_dispatchers(Mlows, Tkey, Recs, Env, Stbl, Acc) ->
    case (Mlows =:= nil orelse Mlows =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Mlow = al_car(Mlows),
            Tmod = xar_trait_key_mod(Tkey, Stbl),
            Kw = xar_erl_env_kw(Env),
            Defs = xar_filter(Recs, fun(R) -> xar_impl_has_member_p(xar_impl_rec_form(R), Mlow) end),
            xar_erl_trait_dispatchers(
                al_cdr(Mlows),
                Tkey,
                Recs,
                Env,
                Stbl,
                case ((Defs =:= nil orelse Defs =:= []) orelse
                    al_null(al_cdr(Defs)) orelse
                    (not al_truthy(xar_trait_owns_method_p(Tkey, Mlow, Stbl)))) of
                    true -> Acc;
                    false ->
                        D = al_car(xar_filter(
                    xar_impl_members(xar_impl_rec_form(al_car(Defs))),
                    fun(M) -> (string:lowercase(xar_impl_member_name(M)) =:= Mlow) end
                )),
                        {values, Params, _Hr, _Rt} = xar_def_sig_parts(D),
                        Vars = xar_erl_param_vars(Params, nil),
                        Didx = xar_trait_dispatch_idx(Mlow, xar_trait_form_of(Tkey, Stbl)),
                        Vn = case ((Didx < 0) orelse (Didx >= xar_proper_list_len(Vars))) of
                            true -> "";
                            false -> al_nth(Didx, Vars)
                        end,
                        Ordered = case (Vn =:= "") of
                            true -> [al_car(Defs)];
                            false -> xar_erl_order_impls(Defs, Vn, Env, Stbl)
                        end,
                        al_cons(("% " ++ xar_sanitize_comment(
                    ("Alien resolves trait method " ++ Mlow ++ " statically; this view dispatches on the implementing argument."),
                    nil
                ) ++ "\n" ++ xar_erl_dispatch_clauses(
                    xar_erl_flat_fn_name(Mlow, Tmod, Kw, Stbl),
                    Tkey,
                    Mlow,
                    Ordered,
                    Vars,
                    case (Vn =:= "") of
                        true ->
                            case (Vars =:= nil orelse Vars =:= []) of
                                true -> "X";
                                false -> al_car(Vars)
                            end;
                        false -> Vn
                    end,
                    Env,
                    Kw,
                    Stbl,
                    nil
                )), Acc)
                end
            )
    end.

%% Render every definition one impl expands to with the ordinary Erlang function renderer.
% -spec xar_erl_render_impl_defs(any(), any(), any(), any(), xar_strlist()) -> string().
xar_erl_render_impl_defs(Ds, Env, Stbl, Annotate, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_erl_render_impl_defs(
                al_cdr(Ds),
                Env,
                Stbl,
                Annotate,
                al_cons(xar_erl_render_defun(
                    al_car(Ds),
                    nil,
                    nil,
                    Env,
                    Stbl,
                    "",
                    case al_truthy(Annotate) of
                        true ->
                            (not al_truthy(xar_erl_stub_def_p(al_car(Ds), Stbl)));
                        false -> nil
                    end
                ), Acc)
            )
    end.

%% True when an expanded impl member is a synthesized default stub (named after one of its impl's
%% inherited defaults), which `--annotate` must not present as user source.
% -spec xar_erl_stub_def_p(any(), any()) -> boolean().
xar_erl_stub_def_p(D, Stbl) ->
    Nm = string:lowercase(xar_impl_member_name(D)),
    al_map_get_or(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, ("__stub_def_" ++ Nm), nil).

%% Render a Wave-T9C impl in Erlang: the per-impl functions in their own module plus, at the trait's
%% last impl, the monomorphic forwarders under the trait's declaring module.
xar_erl_render_impl(F, Env, Stbl, Doc, Annotate) ->
    case al_truthy(xar_t15_impl_p(F, Env, Stbl)) of
        true ->
            Cm = xar_erl_env_curmod(Env),
            Tkey = xar_resolve_trait_key_raw(
                al_str(xar_t15_impl_trait(F)),
                Cm,
                xar_erl_env_aliases(Env),
                xar_erl_env_unqual(Env),
                Stbl
            ),
            Recs = xar_trait_impl_recs(Tkey, Stbl),
            Ddisp = case al_truthy(xar_impl_is_last_rec_p(F, Cm, Recs)) of
                true -> xar_t18b_erl_dyn_dispatchers(Tkey, Recs, Env, Stbl);
                false -> ""
            end,
            (xar_t15_erl_render_impl(F, Env, Stbl, Doc, Annotate) ++ Ddisp);
        false ->
            {values, Traw, Ty} = xar_impl_hdr(F),
            Cm_1 = xar_erl_env_curmod(Env),
            Kw = xar_erl_env_kw(Env),
            Tkey_1 = xar_resolve_trait_key_raw(Traw, Cm_1, xar_erl_env_aliases(Env), xar_erl_env_unqual(Env), Stbl),
            Tmod = xar_trait_key_mod(Tkey_1, Stbl),
            Tbase = al_map_get_or(Stbl, ("__trait_pascal_" ++ Tkey_1), xar_trait_key_base(Tkey_1, Stbl)),
            Tname = case ((not (Tmod =:= nil orelse Tmod =:= [])) andalso
                (not al_truthy(xar_erl_is_single_mod_p(Tmod, Stbl)))) of
                true -> (xar_erl_mod_atom(Tmod, Kw) ++ "__" ++ Tbase);
                false -> Tbase
            end,
            Recs_1 = xar_trait_impl_recs(Tkey_1, Stbl),
            Impls = xar_trait_impls(Tkey_1, Stbl),
            IsLast = xar_impl_is_last_rec_p(F, Cm_1, Recs_1),
            Ann = case al_truthy(Annotate) of
                true -> xar_erl_annotate_line(F);
                false -> ""
            end,
            Mems = xar_impl_renamed_members_in(F, Tkey_1, Cm_1),
            Fwds = case al_truthy(IsLast) of
                true -> xar_trait_forwarder_defs(Tkey_1, Stbl);
                false -> nil
            end,
            FwdEnv = xar_erl_env_with_mod(Env, Tmod, xar_erl_env_aliases(Env), xar_erl_env_unqual(Env)),
            Disp = case al_truthy(IsLast) of
                true ->
                    xar_erl_trait_dispatchers(
                        xar_trait_method_lows(xar_trait_form_of(Tkey_1, Stbl), Impls),
                        Tkey_1,
                        Recs_1,
                        Env,
                        Stbl,
                        nil
                    );
                false -> ""
            end,
            Ddisp_1 = case al_truthy(IsLast) of
                true -> xar_t18b_erl_dyn_dispatchers(Tkey_1, Recs_1, Env, Stbl);
                false -> ""
            end,
            (Doc ++ Ann ++ "% " ++ xar_sanitize_comment(("Alien impl (" ++ Tname ++ " " ++ xar_ty_expr_label(Ty) ++ ")"), nil) ++ "\n" ++ xar_erl_render_impl_defs(Mems, Env, Stbl, Annotate, nil) ++ xar_erl_render_impl_defs(Fwds, FwdEnv, Stbl, Annotate, nil) ++ Disp ++ Ddisp_1)
    end.

%% Full Erlang rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling,
%% single-module naming, records, functions, `al_toplevel/0`, and selective (and checked `num`) helpers.
xar_render_erl_program_docs(Forms0, Annotate, Cases, Docs) ->
    R = begin
        % with-arena
        {values, Forms, Info} = xar_t11_prepare(Forms0, "erl"),
        Stats = xar_prescan_with_cases(Forms, Cases),
        Df = al_at(Stats, 0),
        St = al_at(Stats, 1),
        Ef = al_at(Stats, 2),
        Kw = xar_erl_build_mangle(Forms, al_at(Stats, 7)),
        Smod = xar_erl_single_mod(Forms),
        Stbl0 = al_put(al_at(Stats, 7), "__kw_erl", Kw),
        Stbl = case (Smod =:= nil orelse Smod =:= []) of
            true -> Stbl0;
            false -> al_put(Stbl0, "__erl_single_mod", Smod)
        end,
        ModName = case (Smod =:= nil orelse Smod =:= []) of
            true -> "alien_mod";
            false -> xar_erl_mod_atom(Smod, Kw)
        end,
        Eff = xar_format_effects(Stats),
        Banner = ("% [Alien pure view (erlang) | " ++ al_str(Df) ++ " fns, " ++ al_str(St) ++ " structs | " ++ al_str(Ef) ++ " effectful]\n" ++ case (Eff =:= nil orelse Eff =:= []) of
    true -> "";
    false -> ("% effects: " ++ Eff ++ "\n")
end),
        {values, Funs, Vars, Exps} = xar_erl_collect_funs_loop(Forms, nil, xar_mod_ctx_empty(nil), Kw, Stbl, #{}, #{}, nil, #{}),
        Env0 = xar_erl_env_make(#{}, #{}, Kw, nil, #{}, #{}, Funs, Vars),
        {values, TaEntries, TaSeen} = xar_erl_collect_type_aliases_loop(Forms, Env0, Stbl, "t:", 0, xar_erl_builtin_type_set(), #{}, nil),
        SafeKeys = xar_erl_compute_safe_types(TaEntries, Stbl, TaSeen),
        {values, SafePos, ExpTypes} = xar_erl_finalize_safe_types(TaEntries, SafeKeys, #{}, nil),
        Stbl2 = al_put(Stbl, "__erl_safe_pos", SafePos),
        {values, RecAcc, TypeAcc, FnAcc, TopAcc} = xar_erl_render_forms_loop(Forms, Env0, Stbl2, Docs, "t:", "t:", 0, Annotate, nil, nil, nil, nil),
        TopExprs = lists:reverse(TopAcc),
        TopFn = case (TopExprs =:= nil orelse TopExprs =:= []) of
            true -> "";
            false ->
                {values, Tb, _U} = xar_erl_render_body(TopExprs, Env0, Stbl2, true, 1),
                ("al_toplevel() ->\n    " ++ Tb ++ ".\n\n")
        end,
        ExpsAll = case (TopExprs =:= nil orelse TopExprs =:= []) of
            true -> Exps;
            false -> xar_append_fast(Exps, ["al_toplevel/0"])
        end,
        ExpTypeLine = case (ExpTypes =:= nil orelse ExpTypes =:= []) of
            true -> "";
            false -> ("-export_type([" ++ string_join(ExpTypes, ", ") ++ "]).\n")
        end,
        ModHdr = ("-module(" ++ ModName ++ ").\n" ++ case (ExpsAll =:= nil orelse ExpsAll =:= []) of
    true -> "-export([]).\n";
    false -> ("-export([" ++ string_join(ExpsAll, ", ") ++ "]).\n")
end ++ ExpTypeLine ++ "\n"),
        RecStr = bytes_concat(lists:reverse(RecAcc)),
        TypeStr = bytes_concat(lists:reverse(TypeAcc)),
        FnStr = (bytes_concat(lists:reverse(FnAcc)) ++ TopFn),
        HelperStr = (xar_erl_render_helpers(FnStr) ++ xar_t11_erl_num_helpers(Info) ++ xar_t21_erl_prelude(FnStr)),
        Out = xar_go_fix_utf8((Banner ++ ModHdr ++ RecStr ++ TypeStr ++ FnStr ++ HelperStr)),
        al_vec([Out, Df, St, Ef, xar_count_lines(Out)])
    end,
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3), al_at(R, 4)}.

%% Render parsed Alien forms to Erlang without raw-source docblocks.
xar_render_erl_program(Forms, Annotate, Cases) ->
    xar_render_erl_program_docs(Forms, Annotate, Cases, #{}).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
    end.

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

al_equal(A, B) -> A =:= B.

al_eq(A, B) -> A =:= B.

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

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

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

al_f64_trunc(X) when X == 0.0 -> X;
al_f64_trunc(X) when X < 0.0 -> math:ceil(X);
al_f64_trunc(X) -> math:floor(X).

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_vec_sum({al_vec, L}) -> lists:sum(L);
al_vec_sum(L) when is_list(L) -> lists:sum(L).

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_future(Thunk) ->
    Ref = make_ref(),
    Parent = self(),
    spawn(fun() -> Parent ! {Ref, Thunk()} end),
    {al_future, Ref}.

al_force({al_future, Ref}) ->
    receive {Ref, Val} -> Val end.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_while(Cond, Body) ->
    case Cond() of
        true -> Body(), al_while(Cond, Body);
        false -> nil
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

al_futurep({al_future, _}) -> true;
al_futurep(_) -> false.

